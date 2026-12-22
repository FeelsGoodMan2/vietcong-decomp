"""Compact, annotated disassembly of original functions, made for writing the C++.

  - one line per basic block; the block's address (last 4 digits) is the label jumps refer to
  - stack operands are resolved: [A1] is the first stack argument, [L10] a local 0x10 below the return
    address, whatever esp is at that point ({?} = unknown callee cleanup, offsets after it may be off)
  - imports by name, switch tables as SWITCH reg label label ...
  - a legend at the end: signature of every callee, type of every known global, strings and constants
    (f = as float, d = as double)

Usage: [VC_MODULE=logs] .venv/Scripts/python tools/dump.py ADDR...        (default module: game)
"""
import csv
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
from compare import ANNOT, MODULE_FILES, ROOT  # noqa: E402
from pe import PE  # noqa: E402

LIBS = os.path.join(os.environ.get("VC6_DIR", r"G:\tools\vc6\VC98"), "LIB")
MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
CODE = r"0x[0-9a-f]{8}"


class Module:
    def __init__(self, mod):
        self.pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
        self.base = self.pe.image_base
        rows = list(csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))))
        self.size = {int(r["address"], 16): int(r["size"]) for r in rows}
        self.name = {int(r["address"], 16): r["name"] for r in rows if r["name"]}
        self.pops = {}

    def read(self, a, n):
        return self.pe.read(a - self.base, n) or b""

    def ret(self, a):
        """Bytes of arguments the function removes (ret n)."""
        if a not in self.pops:
            n = 0
            for _, _, m, o in MD.disasm_lite(self.read(a, self.size.get(a, 0)), a):
                if m == "ret":
                    n = int(o, 16) if o else 0
            self.pops[a] = n
        return self.pops[a]


def stdcall_sizes():
    out = {}
    for lib in ("kernel32", "user32", "gdi32", "advapi32", "ws2_32", "wsock32", "winmm", "ole32", "comdlg32", "shell32", "comctl32"):
        try:
            data = open(os.path.join(LIBS, lib + ".lib"), "rb").read()
        except OSError:
            continue
        for n, k in re.findall(rb"\0_(\w+)@(\d+)(?=\0)", data):
            out[n.decode()] = int(k)
    return out


def signatures(mod):
    """Address -> declaration or definition line, and global address -> extern line, from src/<mod>."""
    sig, glo = {}, {}
    for f in glob.glob(os.path.join(ROOT, "src", mod, "**", "*.*"), recursive=True):
        lines, cls = open(f, encoding="utf-8", errors="replace").read().split("\n"), ""
        for i, line in enumerate(lines):
            m = re.match(r"(?:class|struct) (\w+)[^;]*$", line)
            if m:
                cls = m[1]
            elif line.startswith("}"):
                cls = ""
            m = ANNOT.match(line)
            if m and i + 1 < len(lines):
                sig[int(m[3], 16)] = lines[i + 1].strip()
                continue
            m = re.match(r"\s*((?:[\w:]+[\s*&]+)+~?\w+\(.*\).*;)\s*// (%s)\b" % CODE, line)
            if m:
                sig.setdefault(int(m[2], 16), (cls + ":: " if cls and line[0] == " " else "") + m[1])
            m = re.match(r"extern (.*\bg_([0-9a-f]{8})\b.*);", line)
            if m:
                glo.setdefault(int(m[2], 16), m[1])
    return sig, glo


class Dumper:
    def __init__(self, mod):
        self.m = Module(mod)
        self.sig, self.glo = signatures(mod)
        self.std = stdcall_sizes()
        self.logs = Module("logs") if mod != "logs" else None
        self.exports = {n: a for a, n in self.logs.name.items()} if self.logs else {}
        self.imports = {}
        for rva, v in self.m.pe.imports().items():
            v = v if isinstance(v, str) else "!".join(map(str, v))
            self.imports[rva + self.m.base] = v.split("!")[-1]
        self.used = {}

    def string(self, a):
        b = self.m.read(a, 200).split(b"\0")[0]
        return b.decode("latin1") if b and all(32 <= c < 127 or c in (9, 10, 13) or c >= 0xc0 for c in b) else None

    def import_pops(self, name):
        if name in self.exports:
            return self.logs.ret(self.exports[name])
        if name.startswith("?"):
            return 0
        return self.std.get(name)

    def describe(self, g):
        if g in self.imports:
            return
        if g in self.m.size:
            text = " | ".join(x for x in (self.m.name.get(g, ""), self.sig.get(g, "")) if x)
            self.used[g] = text or "? ret %d" % self.m.ret(g)
            return
        s, b = self.string(g), self.m.read(g, 8)
        if g in self.glo:
            self.used[g] = "extern " + self.glo[g]
        elif s and (len(s) > 2 or re.match(r"[ -~]+$", s) and len(s) == 2):
            self.used[g] = repr(s)
        elif len(b) == 8 and any(b):
            self.used[g] = "f %.9g  d %.17g  x%08x" % (*struct.unpack("<f", b[:4]), *struct.unpack("<d", b), *struct.unpack("<I", b[:4])) \
                + ("  " + repr(s) if s else "")
        else:
            self.used[g] = "global"

    def dump(self, va):
        n = self.m.size.get(va, 64)
        ins = list(MD.disasm(self.m.read(va, n), va))
        labels = {int(i.op_str, 16) for i in ins if i.mnemonic[0] == "j" and i.op_str.startswith("0x")}
        tables = {}  # address of the jmp -> targets
        first = va + n
        for i in ins:
            t = re.search(r"\*4 \+ (%s)\]" % CODE, i.op_str)
            if i.mnemonic == "jmp" and t:
                t, out = int(t[1], 16), []
                while len(out) < 600:
                    w = struct.unpack("<I", self.m.read(t + 4 * len(out), 4).ljust(4, b"\0"))[0]
                    if not va <= w < va + n:
                        break
                    out.append(w)
                tables[i.address] = out
                labels |= set(out)
                if t > i.address:
                    first = min(first, t)
        depth, at, regs, out = 0, {}, {}, []
        for i in ins:
            if i.address >= first:
                break
            m, raw = i.mnemonic, i.op_str
            o = re.sub(r"(dword|xmmword) ptr ", "", raw).replace("byte ptr ", "b").replace("qword ptr ", "q").replace("word ptr ", "w")
            depth = at.get(i.address, depth)
            if i.address in labels:
                out.append("\n%04x: " % (i.address & 0xffff))

            def slot(x):
                k = int(x[3] or "0", 0) * (-1 if x[2] == "-" else 1) - depth
                idx = (x[1] or "").strip(" +")
                idx = idx + "+" if idx else ""
                return "[%sA%d%s]" % (idx, k // 4, "+%d" % (k % 4) if k % 4 else "") if k > 0 else "[%sL%x]" % (idx, -k)
            o = re.sub(r"\[esp( \+ [a-z]+(?:\*\d)?)?(?: ([+-]) (0x[0-9a-f]+|\d+))?\]", slot, o)
            for g in re.findall(CODE, o):
                g = int(g, 16)
                if m[0] != "j" and self.m.base + 0x1000 <= g < self.m.base + 0x2000000:
                    self.describe(g)
                    o = o.replace("[%#x]" % g, "<%s>" % self.imports[g]) if g in self.imports else o.replace("%#x" % g, "%x" % g)
            note = ""
            if m == "push":
                depth += 4
            elif m == "pop":
                depth -= 4
            elif m in ("add", "sub") and raw.startswith("esp, "):
                v = raw.split(", ")[1]
                if re.match(r"(0x)?[0-9a-f]+$", v):
                    depth += int(v, 0) * (1 if m == "sub" else -1)
            elif m == "call":
                if re.fullmatch(CODE, raw):
                    depth -= self.m.ret(int(raw, 16))
                else:
                    fn = o.strip("<>") if o[0] == "<" else regs.get(o)
                    k = self.import_pops(fn) if fn else None
                    note = "" if fn and o[0] == "<" else " <%s>" % fn if fn else ""
                    if k is None:
                        note += " {?}"
                    else:
                        depth -= k
            if m == "mov" and re.match(r"e\w\w, <", o):
                regs[o[:3]] = o[6:-1]
            elif re.match(r"e\w\w,", o) and m not in ("cmp", "test"):
                regs.pop(o[:3], None)
            if m[0] == "j" and raw.startswith("0x"):
                t = int(raw, 16)
                at.setdefault(t, depth)
                o = "%04x" % (t & 0xffff) if va <= t < va + n else "%x" % t
            if i.address in tables:
                for w in tables[i.address]:
                    at.setdefault(w, depth)
                m, o = "SWITCH", o.strip("[]").split("*")[0] + " " + " ".join("%04x" % (w & 0xffff) for w in tables[i.address])
            out.append((m + " " + o).strip() + note + "; ")
        head = " | ".join(x for x in (self.m.name.get(va, ""), self.sig.get(va, "")) if x)
        print("== %x size %d ret %d %s\n%s" % (va, n, self.m.ret(va), head, "".join(out)))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    d = Dumper(os.environ.get("VC_MODULE", "game"))
    for a in sys.argv[1:]:
        d.dump(int(a, 16))
    print("-- legend")
    for g in sorted(d.used):
        print("%x %s" % (g, d.used[g][:170]))


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    main()
