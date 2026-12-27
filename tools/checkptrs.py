"""Finds pointers in global tables that are written as plain numbers.

Usage: .venv/Scripts/python tools/checkptrs.py orig/logs.dll build/link/trial/logs.dll build/link/trial/logs.map

The relocation list of the original names every word that is an address. The same word of the same global must be
relocated in our DLL too; if it is not, the source has the address of the original as a number, which is wrong once linked.
"""
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE  # noqa: E402


def relocs(p):
    s = next(s for s in p.sections if s.name == ".reloc")
    d, i, out = p.data[s.raw_off:s.raw_off + s.raw_size], 0, set()
    while i + 8 <= len(d):
        page, size = struct.unpack_from("<II", d, i)
        if size < 8:
            break
        out |= {p.image_base + page + (e & 0xfff) for e in struct.unpack_from("<%dH" % ((size - 8) // 2), d, i + 8) if e >> 12 == 3}
        i += size
    return out


def main():
    orig, ours = PE(sys.argv[1]), PE(sys.argv[2])
    ro, rn = relocs(orig), relocs(ours)
    pos, named = {}, {}
    mod = os.path.splitext(os.path.basename(sys.argv[1]))[0]
    for f in glob.glob(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "src", mod, "*.*")):
        text = open(f, encoding="utf-8", errors="replace").read()
        for m in re.finditer(r"// GLOBAL: \w+ 0x([0-9a-f]{8})[^\n]*\n(?:\s*//[^\n]*\n)*[^\n]*?(\w+)\s*(?:\[[^\]\n]*\]\s*)*[=;(]", text):
            named[m[2]] = int(m[1], 16)
    for l in open(sys.argv[3], errors="replace"):
        m = re.match(r"\s+000\d:[0-9a-f]{8}\s+_?\??g_([0-9a-f]{8})\S*\s+([0-9a-f]{8})\s", l)
        if m:
            pos[int(m[1], 16)] = int(m[2], 16)
        m = re.match(r"\s+000\d:[0-9a-f]{8}\s+[?_]*(\w+?)(?:@@\S*)?\s+([0-9a-f]{8})\s", l)
        if m and m[1] in named:
            pos[named[m[1]]] = int(m[2], 16)
    starts, bad, word = sorted(pos), 0, lambda p, a: struct.unpack("<I", p.read(a - p.image_base, 4) or bytes(4))[0]
    for i, a in enumerate(starts):
        s = next(s for s in orig.sections if s.va <= a - orig.image_base < s.va + s.vsize)
        end = min([orig.image_base + s.va + s.vsize] + starts[i + 1:i + 2])
        sites = [x for x in ro if a <= x < end]
        plain = [x for x in sites if pos[a] + x - a not in rn and word(ours, pos[a] + x - a)]
        if plain:
            bad += 1
            print("g_%08x: %d of %d pointers are plain numbers, first +0x%x = %08x" % (a, len(plain), len(sites), min(plain) - a, word(orig, min(plain))))
    print("%d globals checked, %d with plain numbers" % (len(starts), bad))


if __name__ == "__main__":
    main()
