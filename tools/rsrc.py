"""Copies the resources (dialogs, menus, icons, ...) of an original module into the one we built.

Usage: .venv/Scripts/python tools/rsrc.py orig/logs.dll build/link/trial/logs.dll

The resources are game data: they are read from orig/ at build time and never go into the repo.
"""
import ctypes
import struct
import sys
from ctypes import wintypes as w

from pe import PE


def resources(path):
    p = PE(path)
    base = p.dirs[2][0]

    def walk(o, key):
        named, ids = struct.unpack("<HH", p.read(base + o + 12, 4))
        for i in range(named + ids):
            name, off = struct.unpack("<II", p.read(base + o + 16 + 8 * i, 8))
            if name >> 31:
                q = base + (name & 0x7fffffff)
                name = p.read(q + 2, 2 * struct.unpack("<H", p.read(q, 2))[0]).decode("utf-16le")
            if off >> 31:
                yield from walk(off & 0x7fffffff, key + [name])
            else:
                rva, size = struct.unpack("<II", p.read(base + off, 8))
                yield key + [name], p.read(rva, size)
    return list(walk(0, [])) if base else []


def main():
    src, dst = sys.argv[1:3]
    k = ctypes.WinDLL("kernel32", use_last_error=True)
    k.BeginUpdateResourceW.restype = w.HANDLE
    k.BeginUpdateResourceW.argtypes = [w.LPCWSTR, w.BOOL]
    k.UpdateResourceW.argtypes = [w.HANDLE, ctypes.c_void_p, ctypes.c_void_p, w.WORD, ctypes.c_void_p, w.DWORD]
    k.EndUpdateResourceW.argtypes = [w.HANDLE, w.BOOL]
    keep = []

    def ident(x):                                               # MAKEINTRESOURCE or a string
        if isinstance(x, int):
            return x
        keep.append(ctypes.create_unicode_buffer(x))
        return ctypes.addressof(keep[-1])
    items = resources(src)
    h = k.BeginUpdateResourceW(dst, True)
    if not h:
        raise ctypes.WinError(ctypes.get_last_error())
    for (kind, name, lang), data in items:
        if not k.UpdateResourceW(h, ident(kind), ident(name), lang, data, len(data)):
            raise ctypes.WinError(ctypes.get_last_error())
    if not k.EndUpdateResourceW(h, False):
        raise ctypes.WinError(ctypes.get_last_error())
    a, b = ({tuple(map(str, key)): data for key, data in r} for r in (items, resources(dst)))
    print("%d resources copied, %s" % (len(b), "all equal" if a == b else "DIFFERENT"))


if __name__ == "__main__":
    main()
