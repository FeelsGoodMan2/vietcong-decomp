"""Mark the entries of data/<module>/functions.csv that nobody has to write.

find_functions.py also lists jump tables and code that the compiler makes by itself. This sets their kind:
  data  jump table (code addresses, often followed by index bytes) that was taken for code
  gen   made by the compiler or linker: deleting destructors, exception filters and handlers, import
        thunks, initialiser jumps; also blocks that belong to the function in front of them
progress.py leaves both out of the totals. Annotated functions are never marked. Run it again after find_functions.py.

Usage: .venv/Scripts/python tools/markkinds.py game logs
"""
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
import compare as C  # noqa: E402
from pe import PE  # noqa: E402

GEN = {  # checked by hand
    "game": {0x10020450,  # vector constructor iterator
             0x100c4a50,  # static array of 2048 objects with an empty constructor
             0x101158e4,  # second half of 0x10115700, reached by a computed jump
             0x10129957, 0x101395aa, 0x101395e1},  # code after a catch block
}
PATTERNS = [r"mov eax, (1|0x\w+);ret ?;?$",  # exception filter, or catch block returning its continuation
            r"mov esp, dword ptr \[ebp - 0x18\]",  # __except handler
            r"(sub ecx, \w+;)?jmp "]  # thunk
DELETING = r"test byte ptr \[esp \+ (8|0xc)\], 1"


def kind_of(mod, pe, row, lo, hi):
    a, n = int(row["address"], 16), int(row["size"])
    b = bytes(pe.read(a - pe.image_base, n))
    if row["kind"] == "orphan":
        return "data" if n >= 8 and all(lo <= struct.unpack_from("<I", b, k)[0] <= hi for k in (0, 4)) or \
            any(sum(lo <= struct.unpack_from("<I", b, k)[0] <= hi for k in range(o, n - 3, 4)) * 4 >= n * 0.6
                for o in range(4)) else None
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    s = ";".join(f"{i.mnemonic} {i.op_str}" for i in md.disasm(b, a))
    if a in GEN.get(mod, ()) or re.search(DELETING, s) or any(re.match(p, s) for p in PATTERNS):
        return "gen"
    return None


def main():
    for mod in sys.argv[1:]:
        pe = PE(os.path.join(C.ROOT, "orig", C.MODULE_FILES[mod]))
        path = os.path.join(C.ROOT, "data", mod, "functions.csv")
        raw = open(path, newline="").read()
        rows = list(csv.DictReader(raw.splitlines()))
        written = {a for _, a, *_ in C.annotations(mod)}
        code = [int(r["address"], 16) for r in rows]
        count = {"data": 0, "gen": 0}
        left = []
        for r in rows:
            if r["kind"] not in ("code", "orphan") or int(r["address"], 16) in written:
                continue
            k = kind_of(mod, pe, r, min(code), max(code))
            if k:
                raw = re.sub(r"(?m)^(%s,.*,)%s(?=\r?$)" % (r["address"], r["kind"]), r"\g<1>" + k, raw)
                count[k] += 1
            else:
                left.append(r["address"])
        with open(path, "w", newline="") as f:
            f.write(raw)
        print(f"{mod}: marked {count['data']} data, {count['gen']} gen; not written: {' '.join(left) or 'none'}")


if __name__ == "__main__":
    main()
