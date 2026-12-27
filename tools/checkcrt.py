"""Checks the names of C library functions in data/<module>/functions.csv against the code in LIBCMT.LIB.

name_crt.py takes these names from our own objects and compare.py masks call targets, so a matching function
that calls tolower where the original calls toupper is not noticed by either. This compares the code itself.

Usage: .venv/Scripts/python tools/checkcrt.py <module>      exit code 1 if a name is wrong
"""
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import MODULE_FILES, ROOT  # noqa: E402
from pe import PE  # noqa: E402

LIB = r"G:\tools\vc6\VC98\LIB\LIBCMT.LIB"


def functions(d):
    """name, code, relocated offsets of every function in an object file"""
    n, _, psym, nsym, opt = struct.unpack_from("<HIIIH", d, 2)
    strs, i, syms = psym + 18 * nsym, 0, []
    while i < nsym:
        b = d[psym + 18 * i:psym + 18 * i + 18]
        v, s, t, _, aux = struct.unpack("<IhHBB", b[8:])
        if s > 0 and t == 0x20:
            o = strs + struct.unpack("<I", b[4:8])[0]
            syms.append((s, v, d[o:d.index(b"\0", o)] if b[:4] == b"\0\0\0\0" else b[:8].rstrip(b"\0")))
        i += 1 + aux
    syms.sort()
    for k, (s, v, nm) in enumerate(syms):
        h = struct.unpack_from("<8sIIIIIIHHI", d, 20 + opt + 40 * (s - 1))
        end = syms[k + 1][1] if k + 1 < len(syms) and syms[k + 1][0] == s and syms[k + 1][1] > v else h[3]
        rel = {struct.unpack_from("<I", d, h[5] + 10 * j)[0] + q - v for j in range(h[7]) for q in range(4)}
        yield nm.decode("latin1"), d[h[4] + v:h[4] + end], rel


def library():
    d, i, out = open(LIB, "rb").read(), 8, {}
    while i + 60 <= len(d):
        size = int(d[i + 48:i + 58])
        if d[i + 60:i + 62] == b"\x4c\x01":
            for nm, code, rel in functions(d[i + 60:i + 60 + size]):
                out.setdefault(nm, []).append((code.rstrip(b"\xcc\x90"), rel))
        i += 60 + size + (size & 1)
    return out


def main():
    mod = sys.argv[1]
    pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
    lib, good, bad, unknown = library(), 0, 0, []

    def same(addr, versions):
        for code, rel in versions:
            got = pe.read(addr - pe.image_base, len(code)) or b""
            if len(got) == len(code) and all(x == y or q in rel for q, (x, y) in enumerate(zip(code, got))):
                return True
        return False

    for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))):
        if r["kind"] != "lib" or not r["name"]:
            continue
        if r["name"] not in lib:
            unknown.append(r["name"])
            continue
        addr = int(r["address"], 16)
        if same(addr, lib[r["name"]]):
            good += 1
            continue
        bad += 1
        real = [k for k, v in lib.items() if len(v[0][0]) - len(v[0][1]) > 8 and same(addr, v[:1])]
        print("%08x is not %s%s" % (addr, r["name"], ", it is " + " or ".join(real[:4]) if real else ""))
    print("%d library names right, %d wrong, %d not in LIBCMT" % (good, bad, len(unknown)))
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
