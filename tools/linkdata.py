"""Gives every global of a module its original place when linking, whatever name or type a file uses for it.

Usage: .venv/Scripts/python tools/linkdata.py game build/link/game/layout0.obj build/link/game/o.rsp build/link/game/o2.rsp build/link/game/data

layout0.obj comes from layout.py (the definitions of globals.py at their original distances). The files declare many globals
with different types, or a member of a struct as a global of its own, and 544 are defined next to the code. This
adds every such name to the data object at its address, and copies the objects that hold definitions or private
copies to the output folder, with the symbol turned into a reference. Start values come from the definition in the source.
"""
import collections
import os
import re
import struct
import sys

from compare import ROOT
from emulink import Module
from layout import areas
from pe import PE
from vtables import extend

G = re.compile(r"^_?\??g_([0-9a-f]{8})(?:@@.*)?$")
NAMED = re.compile(r"^_?\??(g_\w+)(?:@@[23].*)?$")     # address from its GLOBAL note


class Obj:
    def __init__(self, path):
        self.d = bytearray(open(path, "rb").read())
        self.load()

    def load(self):
        d = self.d
        _, self.nsec, _, self.ptr, self.n, opt, _ = struct.unpack_from("<HHIIIHH", d, 0)
        self.hdr = 20 + opt
        self.strings = self.ptr + 18 * self.n
        self.syms = []
        i = 0
        while i < self.n:
            o = self.ptr + 18 * i
            value, sec, _, cls, aux = struct.unpack_from("<IhHBB", d, o + 8)
            self.syms.append((o, self.name(o), value, sec, cls, i))
            i += 1 + aux
        self.byindex = {i: name for _, name, _, _, _, i in self.syms}

    def name(self, o):
        d = self.d
        if d[o:o + 4] == b"\0\0\0\0":
            s = self.strings + struct.unpack_from("<I", d, o + 4)[0]
            return bytes(d[s:d.index(b"\0", s)]).decode("latin-1")
        return bytes(d[o:o + 8]).rstrip(b"\0").decode("latin-1")

    def section(self, k):
        return struct.unpack_from("<8sIIIIIIHHI", self.d, self.hdr + 40 * (k - 1))

    def content(self, value, sec):
        """Bytes and relocations of the definition at value, up to the next symbol of the section."""
        _, _, _, size, raw, rel, _, nrel, _, ch = self.section(sec)
        end = min([v for _, _, v, s, _, _ in self.syms if s == sec and v > value] + [size])
        if ch & 0x80:
            return b"", []
        r = [struct.unpack_from("<IIH", self.d, rel + 10 * k) for k in range(nrel)]
        return bytes(self.d[raw + value:raw + end]), [(a - value, i, t) for a, i, t in r if value <= a < end]


def comdats(o):
    """name -> (symbol offset, section, contents) of the vtables and inline functions of an object"""
    where = {i: (name, value, sec) for _, name, value, sec, _, i in o.syms}
    for off, name, value, sec, cls, _ in o.syms:
        if cls != 2 or sec <= 0 or name.startswith(("__real@", "??_C@")) or not o.section(sec)[9] & 0x1000:
            continue
        code, rel = o.content(value, sec)
        refs = []
        for a, i, t in rel:
            n, v, k = where[i]
            if n.startswith(("$SG", "??_C@")) and k > 0:
                n = o.content(v, k)[0].split(b"\0")[0]
            elif k == sec:
                n = v - value
            refs.append((a, t, n))
        yield name, (off, sec, (code, repr(refs)))


def split(objects, module):
    """Makes vtables and inline functions with the same name but different contents private to their object. The files
    describe a class only as far as they need it, and the linker would silently take one description for all."""
    all_ = collections.defaultdict(dict)
    for base, o in objects.items():
        for name, x in comdats(o):
            all_[name][base] = x
    home = {s: module.stem(module.notes[a][2]) for a, s in module.symbol.items()}
    wanted = {name for o in objects.values() for _, name, value, sec, cls, _ in o.syms if sec == 0 and not value}
    n = 0
    changed = set()
    for name, places in all_.items():
        if len({x[2] for x in places.values()}) < 2:
            continue
        n += 1
        keep = [b for b in places if home.get(name) == os.path.splitext(b)[0].lower()]     # the annotated one
        if not keep and name in wanted:
            keep = sorted(places)[:1]
            print("%s: other files use the version of %s" % (name, keep[0]))
        for base, (off, sec, _) in places.items():
            if base in keep:                                    # stays visible for the other files
                continue
            d = objects[base].d
            d[off + 16] = 3
            c = objects[base].hdr + 40 * (sec - 1) + 36
            struct.pack_into("<I", d, c, struct.unpack_from("<I", d, c)[0] & ~0x1000)
            changed.add(base)
    print("%d vtables and inline functions with several versions made private" % n)
    return changed


def main():
    mod, src, rsp, rsp2, out = sys.argv[1:6]
    pe = PE(os.path.join(ROOT, "orig", mod + ".dll"))
    lay = Obj(src)
    module = Module(mod)
    # the three sections layout.py added are the last ones
    area = [(lo, hi) for _, lo, hi, _ in areas(pe)]
    first = lay.nsec - len(area) + 1
    have = {name: (sec, value) for _, name, value, sec, cls, _ in lay.syms if cls == 2 and sec > 0 and G.match(name)}
    os.makedirs(out, exist_ok=True)
    extra, count, undefined = {}, collections.Counter(), collections.defaultdict(set)
    lines = []
    paths = [p.strip().strip('"') for p in open(rsp).read().split("\n") if p.strip()]
    objects = {os.path.basename(p): Obj(p) for p in paths}
    changed = extend(objects, module)
    changed |= split(objects, module)
    for path in paths:
        base = os.path.basename(path)
        o = objects[base]
        todo = []
        for off, name, value, sec, cls, i in o.syms:
            m, q = G.match(name), NAMED.match(name)
            a = int(m[1], 16) if m else module.globals.get(q[1]) if q else None
            if not a or cls not in (2, 3):
                continue
            if not m:
                count["named ones"] += 1
            k = next((k for k, (lo, hi) in enumerate(area) if lo <= a < hi), None)
            if k is None:
                print("%s: %s is outside the data sections" % (base, name))
                continue
            if sec > 0 or sec == 0 and value and cls == 2:
                data, rel = o.content(value, sec) if sec > 0 else (b"", [])
                if rel:
                    count["with pointers, left in place"] += 1
                    print("%s: %s holds pointers, stays in its file" % (base, name))
                    continue
                if any(data):
                    if k == len(area) - 1:
                        print("%s: %s has a value but lies in the zero part" % (base, name))
                    else:
                        _, _, _, size, raw, _, _, _, _, _ = lay.section(first + k)
                        p = raw + a - area[k][0]
                        keep = data.rstrip(b"\0")
                        old = bytes(lay.d[p:p + len(keep)])
                        if any(old) and old != keep:
                            print("%s: %s start value differs from the other definition" % (base, name))
                        lay.d[p:p + len(keep)] = keep
                        count["values moved"] += 1
                todo.append((off, cls))
                new = name if cls == 2 else "?g_%08x@@3HA" % a
                if cls == 3:
                    todo[-1] = (off, cls, new)
                extra[new] = (first + k, a - area[k][0])
            elif sec == 0:
                extra[name] = (first + k, a - area[k][0])
        if todo or base in changed:
            for t in todo:
                if len(t) == 3:
                    size = struct.unpack_from("<I", o.d, o.strings)[0]
                    o.d[o.strings + size:] = t[2].encode() + b"\0"
                    struct.pack_into("<I", o.d, o.strings, len(o.d) - o.strings)
                    struct.pack_into("<II", o.d, t[0], 0, size)
                    count["private copies joined"] += 1
                else:
                    count["definitions moved"] += 1
                struct.pack_into("<IhHB", o.d, t[0] + 8, 0, 0, 0, 2)
            path = os.path.join(out, base).replace("/", "\\")
            open(path.replace("\\", "/"), "wb").write(o.d)
        lines.append(path)
    add, strings, n = b"", bytearray(lay.d[lay.strings:]), 0
    for name, (sec, value) in sorted(extra.items()):
        if name in have:
            continue
        add += struct.pack("<IIIhHBB", 0, len(strings), value, sec, 0, 2, 0)
        strings += name.encode("latin-1") + b"\0"
        n += 1
    struct.pack_into("<I", strings, 0, len(strings))
    struct.pack_into("<I", lay.d, 12, lay.n + n)
    dst = os.path.join(os.path.dirname(rsp2), "layout.obj")
    open(dst, "wb").write(bytes(lay.d[:lay.strings]) + add + bytes(strings))
    open(rsp2, "w").write("\n".join(lines) + "\n")
    print("%d names added to the data; %s" % (n, ", ".join("%d %s" % (v, k) for k, v in count.items())))


if __name__ == "__main__":
    main()
