"""Joins file-private copies of globals before linking.

Usage: .venv/Scripts/python tools/linkstatic.py build/logs build/link/trial/layout.obj build/link/trial/logs2.rsp build/link/trial/static

Some files declare a shared global `static` because the original only matches when the compiler knows that nobody else
writes it. Linked as is, every such file has its own copy (the script list 110a15cc was empty for SCR_ExecScript).
Each object with a static g_XXXXXXXX is copied to the output folder with that symbol turned into a reference to the
global of the same address in the layout object, and the response file is changed to use the copy.
"""
import glob
import os
import re
import struct
import sys

G = re.compile(r"^_?\??g_([0-9a-f]{8})(?:@@.*)?$")


def symbols(d):
    ptr, n = struct.unpack_from("<II", d, 8)
    strings = ptr + 18 * n
    i = 0
    while i < n:
        o = ptr + 18 * i
        if d[o:o + 4] == b"\0\0\0\0":
            s = strings + struct.unpack_from("<I", d, o + 4)[0]
            name = d[s:d.index(b"\0", s)].decode()
        else:
            name = bytes(d[o:o + 8]).rstrip(b"\0").decode()
        yield (o, name, *struct.unpack_from("<IhHBB", d, o + 8))
        i += 1 + d[o + 17]


def main():
    src, layout, rsp, out = sys.argv[1:5]
    shared = {}
    for _, name, _, sec, _, cls, _ in symbols(open(layout, "rb").read()):
        m = G.match(name)
        if m and cls == 2 and sec > 0:
            shared[m[1]] = name
    os.makedirs(out, exist_ok=True)
    text, private = open(rsp).read(), {}
    for path in sorted(glob.glob(os.path.join(src, "*.obj"))):
        base = os.path.basename(path)
        d = bytearray(open(path, "rb").read())
        todo = [(o, G.match(name)[1]) for o, name, _, sec, _, cls, _ in symbols(d) if cls == 3 and sec > 0 and G.match(name)]
        if base == "log_globals.obj" or not todo:
            continue
        for o, a in todo:
            if a not in shared:
                private.setdefault(a, []).append(base)
                continue
            ptr, n = struct.unpack_from("<II", d, 8)
            table = ptr + 18 * n
            size = struct.unpack_from("<I", d, table)[0]
            d[table + size:] = shared[a].encode() + b"\0"
            struct.pack_into("<I", d, table, len(d) - table)
            struct.pack_into("<IIIhHB", d, o, 0, size, 0, 0, 0, 2)
            print("%s: %s joined" % (base, shared[a]))
        open(os.path.join(out, base), "wb").write(d)
        new = re.sub(r"\S*[\\/]%s(?=\W|$)" % re.escape(base), lambda m: os.path.join(out, base).replace("/", "\\"), text)
        if new == text:
            sys.exit(base + " is not in the response file")
        text = new
    open(rsp, "w").write(text)
    for a, files in private.items():
        if len(files) > 1:
            sys.exit("g_%s is private in %s and has no shared definition" % (a, ", ".join(files)))
        print("g_%s only in %s" % (a, files[0]))


if __name__ == "__main__":
    main()
