"""Write a module definition file listing the exports of a PE DLL.

Usage: python tools/make_def.py orig/logs.dll build/link/logs.def
"""
import os
import struct
import sys


def exports(path):
    d = open(path, "rb").read()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec, optsize = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
    secs = [struct.unpack_from("<4I", d, pe + 24 + optsize + 40 * i + 8) for i in range(nsec)]

    def off(rva):
        for vsize, va, rawsize, raw in secs:
            if va <= rva < va + max(vsize, rawsize):
                return rva - va + raw
        raise ValueError(hex(rva))

    e = off(struct.unpack_from("<I", d, pe + 24 + 96)[0])
    count, names = struct.unpack_from("<I", d, e + 24)[0], struct.unpack_from("<I", d, e + 32)[0]
    for i in range(count):
        p = off(struct.unpack_from("<I", d, off(names) + 4 * i)[0])
        yield d[p:d.index(b"\0", p)].decode()


if __name__ == "__main__":
    src, dst = sys.argv[1:3]
    with open(dst, "w") as f:
        f.write("LIBRARY %s\nEXPORTS\n" % os.path.splitext(os.path.basename(src))[0])
        f.writelines("    %s\n" % n for n in exports(src))
