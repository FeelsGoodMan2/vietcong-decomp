"""Check what compare.py masks out: the targets of relocations in matching functions.

For every function that matches byte for byte, each relocated operand is resolved in the
original and compared with the symbol the recompiled code uses:
  const   float/double constants and string literals: contents must be equal
  global  symbols named g_XXXXXXXX: the address must be equal
  call    functions annotated in src/ or declared with a trailing `// 0xADDR`: address must be equal
  label   jump table entries and other addresses inside the function: same offset (swapped switch cases)

Usage: .venv/Scripts/python tools/checkrefs.py <module>      exit code 1 if anything differs
"""
import csv
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from compare import MODULE_FILES, ROOT, Obj, annotations, mangled_prefixes  # noqa: E402
from pe import PE  # noqa: E402

DECL = re.compile(r"(~?[A-Za-z_]\w*)\s*\([^;]*;.*(?://|/\*).*?\b0x([0-9a-fA-F]{8})\b")
GLOBAL = re.compile(r"^[?_]*g_([0-9a-f]{8})(?:@|$)")


class RefObj(Obj):
    def __init__(self, path):
        super().__init__(path)
        d = self.data
        symoff, nsyms = struct.unpack_from("<II", d, 8)
        self.byidx = {}
        names = iter(self.symbols)
        i = 0
        while i < nsyms:
            self.byidx[i] = next(names)
            i += 1 + d[symoff + 18 * i + 17]

    def refs(self, sec, value):
        s = self.sections[sec - 1]
        for k in range(s["nrel"]):
            va, idx, rtype = struct.unpack_from("<IIH", self.data, s["relptr"] + 10 * k)
            if va >= value:
                addend = struct.unpack_from("<i", self.data, s["ptr"] + va)[0]
                yield va - value, rtype, addend, self.byidx[idx]

    def contents(self, sym):
        _, value, sec, _ = sym
        s = self.sections[sec - 1]
        if not s["ptr"]:  # uninitialised data
            return bytes(s["size"] - value)
        return self.data[s["ptr"] + value:s["ptr"] + s["size"]]


def declared(path, cache={}):
    """{bare name: addresses} from the `name(...); // 0xADDR` declarations of one source file."""
    if path not in cache:
        out = cache[path] = {}
        for line in open(path, encoding="utf-8", errors="replace"):
            m = DECL.search(line)
            if m:
                out.setdefault(m.group(1), set()).add(int(m.group(2), 16))
    return cache[path]


def expected(sym, path):
    """Addresses the called symbol may have; methods share bare names, so those use every file."""
    name = bare(sym)
    if not name:
        return None
    if "@@Y" in sym or sym.startswith("_"):
        return declared(path).get(name)
    out = set()
    for ext in ("cpp", "h"):
        for p in glob.glob(os.path.join(os.path.dirname(path), "*." + ext)):
            out |= declared(p).get(name, set())
    return out


def bare(sym):
    if sym.startswith("??"):
        return None
    m = re.match(r"\?(\w+)@|_(\w+)", sym)
    return m and (m.group(1) or m.group(2))


def main():
    mod = sys.argv[1]
    pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
    base = pe.image_base
    objs = [RefObj(p) for p in glob.glob(os.path.join(ROOT, "build", mod, "*.obj"))]
    notes = list(annotations(mod))
    known = {}  # mangled symbol -> annotated addresses
    for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))):
        if r["name"][:1] in ("?", "_"):  # exported, or a CRT function named by name_crt.py
            known.setdefault(r["name"], set()).add(int(r["address"], 16))
    funcs = []
    for kind, addr, name, path, line in notes:
        pre = mangled_prefixes(name)
        stem = os.path.splitext(os.path.basename(path))[0].lower()
        for o in objs:
            if os.path.splitext(os.path.basename(o.path))[0].lower() != stem:
                continue
            for sym in o.symbols:
                n, value, sec, typ = sym
                if sec > 0 and typ & 0x20 and any(n.startswith(p) for p in pre):
                    s = o.sections[sec - 1]
                    code = o.data[s["ptr"] + value:s["ptr"] + s["size"]]
                    refs = list(o.refs(sec, value))
                    mask = {off + j for off, *_ in refs for j in range(4)}
                    orig = pe.read(addr - base, len(code)) or b""
                    if len(orig) == len(code) and all(i in mask or code[i] == orig[i] for i in range(len(code))):
                        funcs.append((addr, name, path, line, o, orig, refs, sec, value))
                        known.setdefault(n, set()).add(addr)
    counts = {"const": 0, "global": 0, "call": 0, "label": 0}
    results = {}  # address -> messages of its best candidate (overloads can have equal bytes)
    for addr, name, path, line, o, orig, refs, fsec, fval in sorted(funcs, key=lambda f: f[0]):
        messages = []
        for off, rtype, addend, sym in refs:
            raw = struct.unpack_from("<I", orig, off)[0]
            if rtype == 0x14:
                target = (addr + off + 4 + raw - addend) & 0xffffffff
            elif rtype == 6:
                target = (raw - addend) & 0xffffffff
            else:
                continue
            n, val, sec, typ = sym
            g = GLOBAL.match(n)
            msg = None
            if n.startswith(("__real@", "??_C@", "$SG")) and sec > 0:
                kind = "const"
                want = o.contents(sym)
                if n.startswith("__real@"):
                    want = want[:int(n.split("@")[1])]
                elif n.startswith("$SG") and b"\0" in want:
                    want = want[:want.index(b"\0") + 1]
                got = pe.read(target - base, len(want)) or b""
                if got != want:
                    if n.startswith("__real@"):
                        f = "<f" if len(want) == 4 else "<d"
                        a = struct.unpack(f, want)[0]
                        b = struct.unpack(f, got)[0] if len(got) == len(want) else "?"
                        msg = f"{a!r}, original {b!r}"
                    else:
                        got = (pe.read(target - base, 80) or b"").split(b"\0")[0]
                        msg = f"{want[:-1]!r}, original {got!r}"
            elif g:
                kind = "global"
                if int(g.group(1), 16) != target:
                    msg = f"{n}, original {target:08x}"
            elif rtype == 6 and sec == fsec:
                kind = "label"
                if target != addr + val - fval:
                    msg = f"offset {val - fval:#x}, original {target - addr:#x}"
            elif n in known:
                kind = "call"
                if target not in known[n]:
                    msg = f"{n}, original {target:08x}"
            elif rtype == 0x14 and expected(n, path):
                kind = "call"
                if target not in expected(n, path):
                    msg = f"{n}, original {target:08x}"
            else:
                continue
            counts[kind] += 1
            if msg:
                messages.append(f"0x{addr:08x} {name} +{off:#x} {kind}: {msg} ({os.path.basename(path)}:{line})")
        if addr not in results or len(messages) < len(results[addr]):
            results[addr] = messages
    for messages in results.values():
        print(*messages, sep="\n", end="\n" if messages else "")
    bad = sum(map(len, results.values()))
    print(f"{len(results)} matching functions, checked {counts}, {bad} wrong")
    return bad > 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
