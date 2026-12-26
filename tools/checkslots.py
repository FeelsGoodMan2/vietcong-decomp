"""Find wrong virtual slots, globals and callees in functions that do NOT match (checkrefs.py covers the matching ones).

For each such function the sets of `call [reg+slot]` offsets, g_XXXXXXXX globals and direct callees are compared with
the original. Register allocation and statement order do not matter, so a difference is a wrong declaration, missing
logic, or an inlining difference.

Usage: .venv/Scripts/python tools/checkslots.py <module> [slot|global|call]...     default: slot
"""
import bisect
import csv
import glob
import os
import re
import sys

import capstone

sys.path.insert(0, os.path.dirname(__file__))
from checkrefs import GLOBAL, RefObj, expected  # noqa: E402
from compare import MODULE_FILES, ROOT, annotations, mangled_prefixes  # noqa: E402
from pe import PE  # noqa: E402

SLOT = re.compile(r"^dword ptr \[e(?:[abcd]x|[sd]i|bp)(?: \+ (0x[0-9a-f]+|\d+))?\]$")
MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
MD.skipdata = True


def slots(code, skip=()):
    out = set()
    for a, size, mn, op in MD.disasm_lite(code, 0):
        m = mn == "call" and SLOT.match(op)
        if m and not any(a <= s < a + size for s in skip):
            out.add(int(m[1] or "0", 0))
    return out


def main():
    mod, kinds = sys.argv[1], sys.argv[2:] or ["slot"]
    pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
    base = pe.image_base
    starts = {int(r["address"], 16): int(r["size"]) for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv")))}
    match = {int(r[0], 16) for r in csv.reader(open(os.path.join(ROOT, "data", mod, "compare.csv")))
             if r and r[0].startswith("0x") and r[-1] == "100.00"}
    objs = {os.path.splitext(os.path.basename(p))[0].lower(): p for p in glob.glob(os.path.join(ROOT, "build", mod, "*.obj"))}
    cache, bad, n = {}, 0, 0
    names = {}
    todo = [x for x in annotations(mod)]
    for _, addr, name, _, _ in todo:
        names.setdefault(addr, name)
    for kind, addr, name, path, line in todo:
        stem = os.path.splitext(os.path.basename(path))[0].lower()
        if addr in match or addr not in starts or stem not in objs:
            continue
        if stem not in cache:
            cache = {stem: RefObj(objs[stem])}
        o = cache[stem]
        pre = mangled_prefixes(name)
        size = starts[addr]
        orig = pe.read(addr - base, size)
        ocall, oglob = set(), set()
        for a, sz, mn, op in MD.disasm_lite(orig, addr):
            if mn == "call" and op.startswith("0x"):
                ocall.add(int(op, 16))
            oglob |= {int(h, 16) for h in re.findall(r"0x1[01][0-9a-f]{6}", op)}
        best = None
        for sym in o.symbols:
            sname, value, sec, typ = sym
            if not (sec > 0 and typ & 0x20 and any(sname.startswith(p) for p in pre)):
                continue
            s = o.sections[sec - 1]
            code = o.data[s["ptr"] + value:s["ptr"] + s["size"]]
            refs = list(o.refs(sec, value))
            msg = []
            if "slot" in kinds:
                a, b = slots(orig), slots(code, [r[0] for r in refs])
                if a != b:
                    msg.append("slot: original only %s, ours only %s" % (sorted(map(hex, a - b)), sorted(map(hex, b - a))))
            if "global" in kinds:
                g = {int(GLOBAL.match(r[3][0])[1], 16) for r in refs if GLOBAL.match(r[3][0])}
                near = [x for x in g if not any(x <= y < x + 0x400 for y in oglob)]
                if near:
                    msg.append("global: ours only %s" % " ".join("%08x" % x for x in sorted(near)))
            if "call" in kinds:
                want = [(r[3][0], expected(r[3][0], path)) for r in refs if r[1] == 0x14]
                wrong = {c for c, e in want if e and not set(e) & ocall}
                if wrong:
                    msg.append("call: ours only %s" % " ".join(sorted(wrong)))
            if best is None or len(msg) < len(best):
                best = msg
        n += best is not None
        if best:
            bad += 1
            print("0x%08x %s %s (%s:%d)" % (addr, name, "; ".join(best), os.path.basename(path), line))
    print("%d functions that do not match checked, %d with differences" % (n, bad))


if __name__ == "__main__":
    main()
