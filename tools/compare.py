"""Compare decompiled functions (from build/<module>/*.obj) with the original binary.

For every `// FUNCTION: <MOD> 0x<addr>` (or `// STUB:`) annotation in src/<module>,
the function defined right below it is looked up in the compiled .obj files
(/O2 => one COMDAT section per function), and its bytes are compared with the
original at <addr>. Bytes covered by relocations (addresses of globals, call
targets) are masked out on both sides.

Usage: .venv/Scripts/python tools/compare.py <module> [-v] [--only 0xADDR] [--write]
  -v       print a side-by-side disassembly for functions that differ
  --write  save per-function results to data/<module>/compare.csv
"""
import argparse
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from pe import PE  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODULE_FILES = {"pdcs": "pdcs.dll", "pd3d8": "pd3d8.dll", "logs": "logs.dll",
                "game": "game.dll", "launcher": "vietcong_old.exe"}
ANNOT = re.compile(r"^\s*//\s*(FUNCTION|STUB):\s*(\w+)\s+(0x[0-9a-fA-F]+)")
DEFN = re.compile(r"([A-Za-z_~][\w]*(?:::[A-Za-z_~][\w]*)*)\s*\(")
OPER = re.compile(r"([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)::operator\s*([^\w\s(]+|\(\))\s*\(")
# MSVC operator name codes (the part after the leading '?')
OPER_CODES = {"=": "4", "==": "8", "!=": "9", "[]": "A", "->": "C", "*": "D", "++": "E",
              "--": "F", "-": "G", "+": "H", "&": "I", "/": "K", "%": "L", "<": "M",
              "<=": "N", ">": "O", ">=": "P", "()": "R", "*=": "X", "+=": "Y", "-=": "Z",
              "/=": "_0"}
NOT_NAMES = {"if", "while", "for", "switch", "return", "sizeof", "WINAPI", "__stdcall",
             "__cdecl", "__fastcall", "__thiscall", "CALLBACK", "APIENTRY"}


# ---------------------------------------------------------------- sources
def annotations(module):
    """Yield (kind, addr, name, file, line) for each annotated function."""
    for path in glob.glob(os.path.join(ROOT, "src", module, "**", "*.*"), recursive=True):
        if not path.endswith((".c", ".cpp", ".h", ".hpp")):
            continue
        lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
        for i, line in enumerate(lines):
            m = ANNOT.match(line)
            if not m or m.group(2).lower() != module:
                continue
            for j in range(i + 1, min(i + 12, len(lines))):
                if ANNOT.match(lines[j]) or lines[j].strip().startswith("//"):
                    continue
                op = OPER.search(lines[j])
                names = [op.group(1) + "::operator" + op.group(2)] if op else \
                    [n for n in DEFN.findall(lines[j]) if n not in NOT_NAMES]
                if names:
                    yield m.group(1), int(m.group(3), 16), names[0], path, i + 1
                    break


def mangled_prefixes(name):
    parts = name.split("::")
    if len(parts) == 1:
        return ["?%s@@" % name, "_%s" % name]
    *scope, func = parts
    cls = scope[-1]
    scope_m = "@".join(reversed(scope)) + "@@"
    if func.startswith("operator"):
        code = OPER_CODES.get(func[len("operator"):])
        return ["??%s%s" % (code, scope_m)] if code else []
    if func == cls:
        return ["??0" + scope_m]
    if func == "~" + cls:
        return ["??1" + scope_m]
    return ["?%s@%s" % (func, scope_m)]


# ---------------------------------------------------------------- COFF
class Obj:
    def __init__(self, path):
        self.path = path
        d = self.data = open(path, "rb").read()
        _, nsec, _, symoff, nsyms, optsz, _ = struct.unpack_from("<HHIIIHH", d, 0)
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + 40 * i
            name = d[o:o + 8].rstrip(b"\0").decode(errors="replace")
            vsize, vaddr, rsize, rptr, relptr, lnptr, nrel, nln, chars = struct.unpack_from("<IIIIIIHHI", d, o + 8)
            self.sections.append(dict(name=name, size=rsize, ptr=rptr, relptr=relptr, nrel=nrel))
        strtab = symoff + 18 * nsyms
        self.symbols = []  # (name, value, secnum, type)
        i = 0
        while i < nsyms:
            o = symoff + 18 * i
            raw = d[o:o + 8]
            if raw[:4] == b"\0\0\0\0":
                so = strtab + struct.unpack_from("<I", raw, 4)[0]
                name = d[so:d.index(b"\0", so)].decode(errors="replace")
            else:
                name = raw.rstrip(b"\0").decode(errors="replace")
            value, sec, typ, cls, naux = struct.unpack_from("<IhHBB", d, o + 8)
            self.symbols.append((name, value, sec, typ))
            i += 1 + naux
        self.symnames = {}

    def functions(self, prefixes):
        """Every function symbol whose name starts with one of the prefixes (overloads share a prefix)."""
        out = []
        for name, value, sec, typ in self.symbols:
            if sec > 0 and (typ & 0x20) and any(name.startswith(p) for p in prefixes):
                s = self.sections[sec - 1]
                code = self.data[s["ptr"]:s["ptr"] + s["size"]]
                relocs = []
                for k in range(s["nrel"]):
                    va, symidx, rtype = struct.unpack_from("<IIH", self.data, s["relptr"] + 10 * k)
                    relocs.append((va - value, rtype))
                out.append((name, code[value:], relocs))
        return out

    def function(self, prefixes):
        found = self.functions(prefixes)
        return found[0] if found else None


# ---------------------------------------------------------------- compare
def disasm_lines(code, base, masked):
    try:
        import capstone
    except ImportError:
        return ["(install capstone or use .venv python for disassembly)"]
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for ins in md.disasm(bytes(code), base):
        off = ins.address - base
        mark = "*" if any(off <= m < off + ins.size for m in masked) else " "
        out.append(f"{off:5x}{mark} {ins.mnemonic} {ins.op_str}")
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("-v", action="store_true")
    ap.add_argument("--only")
    ap.add_argument("--write", action="store_true",
                    help="record per-function results in data/<module>/compare.csv (read by progress.py)")
    args = ap.parse_args()
    mod = args.module
    pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
    objs = [Obj(p) for p in glob.glob(os.path.join(ROOT, "build", mod, "*.obj"))]
    if not objs:
        sys.exit(f"no .obj in build/{mod}: run tools\\build.ps1 {mod} first")

    total = matched = 0
    results = []  # (addr, name, size, pct)
    for kind, addr, name, path, line in sorted(annotations(mod), key=lambda a: a[1]):
        if args.only and int(args.only, 16) != addr:
            continue
        total += 1
        cands = []
        for o in objs:
            cands.extend(o.functions(mangled_prefixes(name)))
        where = f"{os.path.relpath(path, ROOT)}:{line}"
        if not cands:
            print(f"0x{addr:08x} {name:40} NOT FOUND in .obj ({where})")
            continue
        # Overloads (e.g. several constructors) share a name prefix: score each candidate
        # against the original and keep the closest one.
        best = None
        for sym, code, relocs in cands:
            masked = set()
            for off, rtype in relocs:
                masked.update(range(off, off + 4))
            orig = pe.read(addr - pe.image_base, len(code)) or b""
            diff = [i for i in range(len(code)) if i not in masked and (i >= len(orig) or code[i] != orig[i])]
            key = len(diff) / max(len(code), 1)
            if best is None or key < best[0]:
                best = (key, sym, code, relocs, masked, diff)
        _, sym, code, relocs, masked, diff = best
        if not diff:
            matched += 1
            results.append((addr, name, len(code), 100.0))
            print(f"0x{addr:08x} {name:40} MATCH ({len(code)} B) {kind}")
        else:
            pct = 100 * (len(code) - len(diff)) / len(code)
            results.append((addr, name, len(code), pct))
            print(f"0x{addr:08x} {name:40} DIFF {pct:5.1f} % ({len(diff)} of {len(code)} B, first at +{diff[0]:#x}) {kind}")
            if args.v:
                a = disasm_lines(orig, addr, masked)
                b = disasm_lines(code, addr, masked)
                w = max([len(x) for x in a] + [10])
                print(f"    {'ORIGINAL':{w}} | RECOMPILED")
                for k in range(max(len(a), len(b))):
                    x = a[k] if k < len(a) else ""
                    y = b[k] if k < len(b) else ""
                    sep = "|" if x.split(None, 1)[-1:] == y.split(None, 1)[-1:] else "≠"
                    print(f"    {x:{w}} {sep} {y}")
    print(f"\n{matched}/{total} functions match")
    if args.write and not args.only:
        with open(os.path.join(ROOT, "data", mod, "compare.csv"), "w", newline="\n") as f:
            f.write("address,name,size,match\n")
            for a, n, size, pct in sorted(results):
                f.write(f"0x{a:08x},{n},{size},{pct:.2f}\n")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
