"""Places the globals of a module at the distances they have in the original.

Usage: .venv/Scripts/python tools/layout.py logs build/logs/log_globals.obj build/link/trial/layout.obj

The sources declare every global on its own, but the original reaches many of them through one base pointer
(BF_Init fills 0x50 bytes at 10241040, which are nine globals here). The compiler is free to put separate globals
anywhere, so the object with the definitions is rewritten: each g_XXXXXXXX gets its original offset inside one of
three sections (constants, initialised, zero). Link the result in place of the compiled object.
"""
import os
import re
import struct
import sys

from compare import ROOT
from pe import PE


def areas(pe):
    """[name, start, end, characteristics] of the original data: constants, values, zero filled part"""
    area = []
    for s in pe.sections:
        a = pe.image_base + s.va
        if s.name == ".rdata":
            area.append([b".rdata", a, a + s.raw_size, 0x40600040])
        elif s.name == ".data":
            # .data is split behind its last byte that is not zero, not where the file's part ends: that is rounded up to
            # a page, and an array lying across it would be cut in two, with the data of the C library in between
            mid = (a + len(pe.read(s.va, s.raw_size).rstrip(b"\0")) + 7) & ~7
            area += [[b".data", a, mid, 0xC0600040], [b".bss", mid, a + s.vsize, 0xC0600080]]
    return area


def main():
    mod, src, dst = sys.argv[1:4]
    d = open(src, "rb").read()
    pe = PE(os.path.join(ROOT, "orig", mod + ".dll"))
    _, nsec, stamp, symptr, nsym, opt, flags = struct.unpack_from("<HHIIIHH", d, 0)
    secs = []
    for i in range(nsec):
        name, vs, va, size, raw, rel, _, nrel, _, ch = struct.unpack_from("<8sIIIIIIHHI", d, 20 + opt + 40 * i)
        data = None if ch & 0x80 else bytearray(d[raw:raw + size])
        secs.append([name, size, data, [struct.unpack_from("<IIH", d, rel + 10 * k) for k in range(nrel)], ch])
    syms = [bytearray(d[symptr + 18 * i:symptr + 18 * i + 18]) for i in range(nsym)]
    strings = d[symptr + 18 * nsym:]

    def label(s):
        if s[:4] == b"\0\0\0\0":
            o = struct.unpack_from("<I", s, 4)[0]
            return strings[o:strings.index(b"\0", o)].decode()
        return bytes(s[:8]).rstrip(b"\0").decode()

    area = areas(pe)
    new = [[n, end - a, None if ch & 0x80 else bytearray(end - a), [], ch] for n, a, end, ch in area]

    i, items, starts = 0, [], {}
    while i < nsym:
        s = syms[i]
        value, sec, _, cls, aux = struct.unpack_from("<IhHBB", s, 8)
        if sec > 0:
            starts.setdefault(sec, set()).add(value)
        m = re.match(r"_?\??g_([0-9a-f]{8})(?:@|$)", label(s))
        if m and cls == 2 and (sec > 0 or sec == 0 and value):
            items.append((int(m[1], 16), i, sec, value))
        i += 1 + aux
    moved = with_value = 0
    for a, i, sec, value in sorted(items):
        k = next((k for k, (_, lo, hi, _) in enumerate(area) if lo <= a < hi), None)
        if k is None:
            print("%08x is outside the data sections: %s" % (a, label(syms[i])))
            continue
        off = a - area[k][1]
        if sec > 0 and secs[sec - 1][2] is not None:
            old = secs[sec - 1]
            end = min([v for v in starts[sec] if v > value] + [old[1]])
            data, rel = old[2][value:end], [r for r in old[3] if value <= r[0] < end]
            if any(data) or rel:
                if new[k][2] is None:
                    print("%08x has a value but lies in the zero part: %s" % (a, label(syms[i])))
                    continue
                data = data[:len(new[k][2]) - off]
                keep = bytes(data).rstrip(b"\0") if not rel else bytes(data)
                last = max([r[0] - value + 4 for r in rel] + [len(keep.rstrip(b"\0"))])
                new[k][2][off:off + last] = data[:last]
                new[k][3] += [(r[0] - value + off, r[1], r[2]) for r in rel]
                with_value += 1
        struct.pack_into("<Ih", syms[i], 8, off, nsec + k + 1)
        moved += 1
    secs += new

    head = struct.pack("<HHIIIHH", 0x14c, len(secs), stamp, 0, nsym, 0, flags)
    pos, table, body = 20 + 40 * len(secs), b"", b""
    for name, size, data, rel, ch in secs:
        raw = pos + len(body) if data else 0
        body += bytes(data or b"")
        r = pos + len(body) if rel else 0
        body += b"".join(struct.pack("<IIH", *x) for x in rel)
        table += struct.pack("<8sIIIIIIHHI", name, 0, 0, size, raw, r, 0, len(rel), 0, ch)
    head = head[:8] + struct.pack("<I", pos + len(body)) + head[12:]
    with open(dst, "wb") as f:
        f.write(head + table + body + b"".join(map(bytes, syms)) + strings)
    print("%d globals at their original distances, %d with a value" % (moved, with_value))


if __name__ == "__main__":
    main()
