"""Full virtual tables for the link. Used by linkdata.py.

Many files declare only the virtual destructor of a class, or its first few virtual methods. That is enough to match the
code, but the compiler then writes a table that is too short, and a call of a later slot jumps into whatever lies behind it.
The original address of each table is read from the constructors and destructors that store it. The table then gets all
slots of the original: slot 0 stays the deleting destructor of the file, the others are the functions at those addresses.
"""
import collections
import struct

from compare import annotations, mangled_prefixes


def tables(module, objects):
    """name of a vtable -> the original addresses in its slots. objects: stem -> linkdata.Obj"""
    pe, base = module.pe, module.base
    found = collections.defaultdict(collections.Counter)
    for _, addr, name, path, _ in annotations(module.mod):
        o = objects.get(module.stem(path))
        pre = mangled_prefixes(name)
        for _, n, value, sec, _, _ in o.syms if o else ():
            if sec <= 0 or not any(n.startswith(p) for p in pre):
                continue
            code, rel = o.content(value, sec)
            orig = pe.read(addr - base, len(code)) or b""
            for a, i, t in rel:
                s = o.byindex[i]
                # only where the bytes in front agree: the function itself need not match
                if t == 6 and s.startswith("??_7") and a >= 2 and orig[a - 2:a] == code[a - 2:a] and len(orig) >= a + 4:
                    found[s][struct.unpack_from("<I", orig, a)[0] - struct.unpack_from("<I", code, a)[0]] += 1
    start = {n: c.most_common(1)[0][0] for n, c in found.items()}
    lo, hi = module.text
    out = {}
    for n, a in start.items():
        s = []
        while not (s and a + 4 * len(s) in start.values()):
            w = struct.unpack("<I", pe.read(a + 4 * len(s) - base, 4))[0]
            if not lo <= w < hi:
                break
            s.append(w)
        out[n] = s
    return out


def extend(objects, module):
    """Gives the short tables of the objects all their slots; returns the names of the changed objects."""
    full = tables(module, {module.stem(b): o for b, o in objects.items()})
    wanted = {n for o in objects.values() for _, n, v, sec, _, _ in o.syms if sec == 0 and not v}
    changed, count = set(), 0
    for base, o in objects.items():
        new = []
        for off, name, value, sec, _, _ in o.syms:
            if not name.startswith("??_7") or sec <= 0:
                continue
            code, rel = o.content(value, sec)
            have, slots = len(code) // 4, full.get(name, [])
            if not slots:
                print("%s: %s has %d slots, original not found" % (base, name, have))
            if have >= len(slots):
                continue
            names = [module.symbol.get(w) for w in slots]
            if None in names[1:]:
                print("%s: %s slot %d is not written" % (base, name, names.index(None, 1)))
                continue
            if name in wanted:
                print("%s: %s is used by files without a table of their own" % (base, name))
            new.append((off, rel[0][1], names[1:], sec))
        if new:
            append(o, new)
            changed.add(base)
            count += len(new)
    print("%d short vtables completed" % count)
    return changed


def append(o, new):
    """Adds a section per table, private to the object, and moves the symbol of the table there."""
    d, nsec = o.d, o.nsec
    symbols = bytearray(d[o.ptr:o.strings])
    strings = bytearray(d[o.strings:])
    n, index, heads, bodies = o.n, {}, b"", []
    for off, first, names, sec in new:
        rel = [(0, first)]
        for k, s in enumerate(names, 1):
            if s not in index:
                index[s] = next((i for _, x, _, _, c, i in o.syms if x == s and c == 2), None)
                if index[s] is None:
                    index[s] = n
                    symbols += struct.pack("<IIIhHBB", 0, len(strings), 0, 0, 0x20, 2, 0)
                    strings += s.encode("latin-1") + b"\0"
                    n += 1
            rel.append((4 * k, index[s]))
        flags = o.hdr + 40 * (sec - 1) + 36             # the old section loses the name it was shared by
        struct.pack_into("<I", d, flags, struct.unpack_from("<I", d, flags)[0] & ~0x1000)
        nsec += 1
        struct.pack_into("<IhHB", symbols, off - o.ptr + 8, 0, nsec, 0, 3)
        bodies.append(b"".join(struct.pack("<IIH", a, i, 6) for a, i in rel))
    struct.pack_into("<I", strings, 0, len(strings))
    # everything behind the section headers moves by the size of the new headers
    move = 40 * len(new)
    head = bytearray(d[:o.hdr + 40 * o.nsec])
    for k in range(o.nsec):
        for field in (20, 24, 28):
            p = o.hdr + 40 * k + field
            q = struct.unpack_from("<I", head, p)[0]
            if q:
                struct.pack_into("<I", head, p, q + move)
    raw = bytearray(d[len(head):o.ptr])
    for (_, _, names, _), body in zip(new, bodies):
        size = 4 * (len(names) + 1)
        at = len(head) + move + len(raw)
        heads += struct.pack("<8sIIIIIIHHI", b".rdata", 0, 0, size, at, at + size, 0, len(body) // 10, 0, 0x40300040)
        raw += bytes(size) + body
    struct.pack_into("<H", head, 2, nsec)
    struct.pack_into("<II", head, 8, len(head) + move + len(raw), n)
    o.d[:] = head + heads + raw + symbols + strings
    o.load()
