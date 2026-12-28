"""Compare the float constants and strings of unfinished functions (STUB) with the original.

checkrefs.py proves the constants of matching functions only. A stub whose code is said to be complete
must use the same ones: a value that only one side has is a wrong digit, a lost branch or a wrong string.

Usage: .venv/Scripts/python tools/checkconst.py <module> [--all]
Prints functions where both sides have a value of their own (most likely a typo), with --all every one.
"""
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
import compare as C  # noqa: E402
from checkrefs import RefObj  # noqa: E402
from pe import PE  # noqa: E402

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
MD.detail = True


def text_at(pe, rva):
    b = pe.read(rva, 200) or b""
    b = b.split(b"\0")[0]
    return b.decode("latin1") if len(b) > 2 and all(31 < c < 256 or c in (9, 10, 13) for c in b) else None


def original(pe, addr, size, lo, hi):
    """Counter of ("f"/"d", value) and set of strings used by the original."""
    num, strs = set(), set()
    for i in MD.disasm(pe.read(addr - pe.image_base, size), addr):
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_MEM and not op.mem.base and not op.mem.index and i.mnemonic[0] == "f":
                a = op.mem.disp & 0xffffffff
                if lo <= a < hi and op.size in (4, 8):
                    num.add(struct.unpack("<f" if op.size == 4 else "<d", pe.read(a - pe.image_base, op.size))[0])
            elif op.type == capstone.x86.X86_OP_IMM:
                a = op.imm & 0xffffffff
                if pe.image_base + 0x1000 < a < pe.image_base + 0x2000000 and i.mnemonic in ("push", "mov"):
                    s = text_at(pe, a - pe.image_base)
                    if s:
                        strs.add(s)
    return num, strs


def ours(o, value, sec):
    num, strs = set(), set()
    for off, rtype, addend, sym in o.refs(sec, value):
        if rtype != 6 or sym[2] <= 0:
            continue
        if sym[0].startswith("__real@"):
            n = int(sym[0].split("@")[1])
            b = o.contents(sym)[:n]
            if n in (4, 8):
                num.add(struct.unpack("<f" if n == 4 else "<d", b)[0])
        elif sym[0].startswith(("??_C@", "$SG")):
            s = o.contents(sym).split(b"\0")[0].decode("latin1")
            if len(s) > 2:
                strs.add(s)
    return num, strs


def main():
    mod = sys.argv[1]
    pe = PE(os.path.join(C.ROOT, "orig", C.MODULE_FILES[mod]))
    rd = [s for s in pe.sections if s.name.strip("\0") == ".rdata"][0]
    lo, hi = pe.image_base + rd.va, pe.image_base + rd.va + rd.raw_size
    size = {int(r["address"], 16): int(r["size"]) for r in
            csv.DictReader(open(os.path.join(C.ROOT, "data", mod, "functions.csv")))}
    n = collections.Counter()
    for kind, addr, name, path, _ in sorted(C.annotations(mod), key=lambda a: a[1]):
        obj = os.path.join(C.ROOT, "build", mod, os.path.basename(path)[:-4] + ".obj")
        if kind != "STUB" or addr not in size or not os.path.exists(obj):
            continue
        o, pre = RefObj(obj), C.mangled_prefixes(name)
        a = original(pe, addr, size[addr], lo, hi)
        best = None
        for sym, value, sec, typ in o.symbols:
            if sec > 0 and typ & 0x20 and any(sym.startswith(p) for p in pre):
                b = ours(o, value, sec)
                bad = sum(len(x ^ y) for x, y in zip(a, b))
                if best is None or bad < best[0]:
                    best = bad, b
        n["stubs"] += 1
        if not best or not best[0]:
            continue
        n["different"] += 1
        for label, x, y in zip(("number", "string"), a, best[1]):
            if x ^ y and (x - y and y - x or "--all" in sys.argv):
                n[label] += 1
                f = (lambda v: "%.9g" % v) if label == "number" else (lambda v: repr(v[:60]))
                print("0x%08x %-34s %s orig {%s} ours {%s}" % (addr, name[:34], label, ", ".join(map(f, sorted(x - y))),
                                                               ", ".join(map(f, sorted(y - x)))))
    print(dict(n))


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    main()
