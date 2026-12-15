"""Print the @comp.id (compiler product id + build) of a COFF .obj file.

Usage: python tools/objinfo.py file.obj
"""
import struct
import sys

PRODID = {0x0A: "C (Utc12)", 0x0B: "C++ (Utc12)", 0x04: "Linker", 0x0E: "MASM", 0x01: "Import"}


def main(path):
    d = open(path, "rb").read()
    nsec, _, symoff, nsyms = struct.unpack_from("<HIII", d, 2)
    strtab = symoff + 18 * nsyms
    i = 0
    while i < nsyms:
        o = symoff + 18 * i
        raw = d[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            soff = struct.unpack_from("<I", raw, 4)[0]
            name = d[strtab + soff:d.index(b"\0", strtab + soff)].decode()
        else:
            name = raw.rstrip(b"\0").decode(errors="replace")
        value = struct.unpack_from("<I", d, o + 8)[0]
        naux = d[o + 17]
        if name == "@comp.id":
            pid, build = value >> 16, value & 0xFFFF
            print(f"@comp.id = {value:#010x}  prodid={pid:#04x} {PRODID.get(pid, '?')}  build={build}")
            return
        i += 1 + naux
    print("no @comp.id symbol")


if __name__ == "__main__":
    main(sys.argv[1])
