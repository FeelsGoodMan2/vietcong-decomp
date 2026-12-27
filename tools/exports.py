"""Writes the .def file of a module: every export of the original, by ordinal, bound to our definition at that address.

Usage: .venv/Scripts/python tools/exports.py logs build/link/trial/logs.def

Prints the exports that have no definition yet. Data exports are bound to g_XXXXXXXX.
"""
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import MODULE_FILES, ROOT  # noqa: E402
from emulink import Module  # noqa: E402
from globals import undecorate, undefined  # noqa: E402,F401
from linkalias import objects  # noqa: E402
from pe import PE  # noqa: E402
import glob  # noqa: E402


def defined(path):
    """External symbols an object file defines."""
    d = open(path, "rb").read()
    sym, n = struct.unpack_from("<II", d, 8)
    text, i = sym + 18 * n, 0
    while i < n:
        r = d[sym + 18 * i:sym + 18 * i + 18]
        _, sec, _, cls, aux = struct.unpack_from("<IhHBB", r, 8)
        if sec > 0 and cls == 2:
            if r[:4] == b"\0\0\0\0":
                o = text + struct.unpack_from("<I", r, 4)[0]
                yield d[o:d.index(b"\0", o)].decode("latin1")
            else:
                yield r[:8].rstrip(b"\0").decode("latin1")
        i += 1 + aux


def main():
    mod, out = sys.argv[1:3]
    stubs = sys.argv[3] if len(sys.argv) > 3 else None    # the _missing.cpp of linkalias.py: export its "not written" functions
    pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
    m = Module(mod)
    have = set()
    for o in glob.glob(os.path.join(ROOT, "build", mod, "*.obj")):
        have.update(defined(o))
    data = {}
    for s in have:
        g = re.match(r"_?\??g_([0-9a-f]{8})(?:@|$)", s)
        if g:
            data[int(g[1], 16)] = s
    d = pe.dirs[0][0]
    base, nf, nn, af, an, ao = struct.unpack("<6I", pe.read(d + 16, 24))
    names = collections.defaultdict(list)
    for i in range(nn):
        names[struct.unpack("<H", pe.read(ao + 2 * i, 2))[0]].append(pe.cstr(pe.u32(an + 4 * i)))
    count, lines, missing = collections.Counter(), [], []
    pairs = []

    def rename(n, symbol):
        """link.exe cuts a decorated name in front of `=` at @@: such a name becomes a weak external in <out>_alias.obj."""
        if n[0] != "?":
            return "%s=%s" % (n, symbol.removeprefix("_"))
        pairs.append((n, symbol))
        return n
    for i in range(nf):
        a = pe.u32(af + 4 * i)
        if not a:
            continue
        a += pe.image_base
        for n in names.get(i, []):
            plain = n if n[0] == "?" else "_" + n
            if plain in have:
                t = n
                count["same name"] += 1
            elif a in m.notes and m.symbol.get(a) in have:
                t = rename(n, m.symbol[a])
                count["other name"] += 1
                if n[0] == "?":
                    count["of these decorated differently"] += 1
            elif a in data:
                t = rename(n, data[a])
                count["data"] += 1
            else:
                missing.append("%08x %s" % (a, undecorate(n) if n[0] == "?" else n))
                if stubs:
                    text = open(stubs).read()
                    if "not_written_%08x" % a not in text:
                        open(stubs, "a").write('extern "C" __declspec(naked) void not_written_%08x() { __asm push 0x%08x __asm call not_written }\n' % (a, a))
                    lines.append("    %s @%d" % (rename(n, "_not_written_%08x" % a), base + i))
                continue
            lines.append("    %s @%d%s" % (t, base + i, "" if a in m.notes or plain in have and a not in data else " DATA"))
    objects(os.path.splitext(out)[0] + "_alias.obj", pairs)
    with open(out, "w", newline="\r\n") as w:
        w.write("LIBRARY %s\nEXPORTS\n" % MODULE_FILES[mod] + "\n".join(lines) + "\n")
    print("%d exports, %d without a definition;" % (len(lines) + (0 if stubs else len(missing)), len(missing)), ", ".join("%d %s" % (n, k) for k, n in count.items()))
    print("\n".join(missing))


if __name__ == "__main__":
    main()
