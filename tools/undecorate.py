"""Makes the linker import __stdcall functions under their plain name (as d3d8.lib and ddraw.lib of the SDK do).

Usage: .venv/Scripts/python tools/undecorate.py build/link/libs/d3d8.lib ...
"""
import struct
import sys

for path in sys.argv[1:]:
    d, i, n = bytearray(open(path, "rb").read()), 0, 0
    while True:
        i = d.find(b"\0\0\xff\xff", i)
        if i < 0:
            break
        if struct.unpack_from("<H", d, i + 6)[0] == 0x14c and b"@" in d[i + 20:i + 80]:
            t = struct.unpack_from("<H", d, i + 18)[0]
            struct.pack_into("<H", d, i + 18, t & 3 | 3 << 2)    # IMPORT_OBJECT_NAME_UNDECORATE
            n += 1
        i += 4
    open(path, "wb").write(d)
    print(path, n, "names")
