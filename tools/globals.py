"""Writes src/<module>/<prefix>_globals.cpp: one definition for every g_XXXXXXXX the sources declare extern.

Usage: .venv/Scripts/python tools/globals.py logs        (needs build/logs/*.obj of a full build)

Name and type come from the undefined symbols of the object files, so the definition links whatever the
declaration in the source looks like. Sizes: the declared dimensions, or for `[]` up to the next global.
Structs held by value are written as an opaque block of the right size until they move to a shared header.
Initial values are the ones in the original. A global that lies inside another one, or that files declare
with different types, is reported; --fix rewrites those externs in the sources to the winning declaration plus
a macro that gives the file its own view of it (same code, one symbol).
--alias writes the definitions even when many lie inside others and leaves the sources alone: linkdata.py then
gives every such name its address when linking (game.dll).
"""
import bisect
import collections
import csv
import ctypes
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import MODULE_FILES, ROOT, Obj, annotations  # noqa: E402
from pe import PE  # noqa: E402

PREFIX = {"logs": "log", "game": "gam"}
PRIM = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "short": 2, "unsigned short": 2, "int": 4, "unsigned int": 4,
        "long": 4, "unsigned long": 4, "float": 4, "double": 8, "__int64": 8, "unsigned __int64": 8}
KNOWN = {"tagRECT": 16, "_GUID": 16, "HWND__": 4, "HINSTANCE__": 4, "HMENU__": 4, "HBITMAP__": 4, "HFONT__": 4, "HHOOK__": 4, "HDC__": 4,
         "_RTL_CRITICAL_SECTION": 24, "WSAData": 400, "tagPOINT": 8, "_iobuf": 32, "_LARGE_INTEGER": 8, "_OVERLAPPED": 20, "HKEY__": 4,
         "HICON__": 4, "tagOFNA": 76, "HMIXER__": 4, "HBRUSH__": 4, "tagSIZE": 8, "_SYSTEMTIME": 16, "_FILETIME": 8, "tagMSG": 28, "_IMAGELIST": 4, "_MEMORYSTATUS": 32}

# structs that no file spells out completely, or that some file makes too long
STRUCT = {"s_SNDbuf": 0x48, "s_REN_VideoOpt": 0x40, "INP_Mouse": 0x108, "s_UTXT_init_languages": 0x350, "s_SdbFind": 0xc,
          "s_GAM_splashTri": 24, "tagTVITEMA": 40, "_parsed_buffer_t": 0x218, "s_ED_snapState": 0x68}


def undefined(path):
    """Names of the undefined external symbols of an object file."""
    d = open(path, "rb").read()
    sym, n = struct.unpack_from("<II", d, 8)
    text = sym + 18 * n
    i = 0
    while i < n:
        r = d[sym + 18 * i:sym + 18 * i + 18]
        value, sec, _, cls, aux = struct.unpack_from("<IhHBB", r, 8)
        if sec == 0 and cls == 2 and value == 0:
            if r[:4] == b"\0\0\0\0":
                o = text + struct.unpack_from("<I", r, 4)[0]
                yield d[o:d.index(b"\0", o)].decode("latin1")
            else:
                yield r[:8].rstrip(b"\0").decode("latin1")
        i += 1 + aux


def undecorate(name):
    buf = ctypes.create_string_buffer(4096)
    ctypes.windll.dbghelp.UnDecorateSymbolName(name.encode(), buf, 4096, 0)
    return buf.value.decode()


class Image:
    def __init__(self, mod):
        self.pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
        self.base = self.pe.image_base
        self.rel, self.target = set(), set()
        o, n = self.pe.dirs[5]
        end = o + n
        while o < end:
            page, size = struct.unpack("<II", self.pe.read(o, 8))
            if not size:
                break
            for w in struct.unpack("<%dH" % ((size - 8) // 2), self.pe.read(o + 8, size - 8)):
                if w >> 12 == 3:
                    self.rel.add(self.base + page + (w & 0xfff))
                    self.target.add(struct.unpack("<I", self.pe.read(page + (w & 0xfff), 4))[0])
            o += size

    def read(self, a, n):
        # behind the file's part of a section there are zeros, not the next section of the file
        for x in self.pe.sections:
            if x.va <= a - self.base < x.va + max(x.vsize, x.raw_size):
                n_file = max(0, min(n, x.va + x.raw_size - (a - self.base)))
                return (n_file and self.pe.read(a - self.base, n_file) or b"").ljust(n, b"\0")
        return bytes(n)


def fix(src, plan, shown):
    for p in src:
        todo = plan.get(os.path.splitext(os.path.basename(p))[0].lower())
        if not todo:
            continue
        t = open(p, encoding="utf-8", newline="").read()
        nl = "\r\n" if "\r\n" in t else "\n"
        seen, told, new, last = set(), set(), [], 0
        for m in re.finditer(r"^([ \t]*)extern\b([^;{}/]*);([^\r\n]*)", t, flags=re.M):
            parts = re.split(r",(?![^(]*\))", m[2])
            names = [re.search(r"\bg_([0-9a-f]{8})\b", x) for x in parts]
            if not any(n and int(n[1], 16) in todo for n in names):
                continue
            lead = re.match(r"\s*((?:const\s+)?(?:struct\s+|class\s+)?(?:unsigned\s+)?\w+(?:\s+const)?)\b", parts[0])
            keep, macros = [], []
            for k, (x, n) in enumerate(zip(parts, names)):
                x = x.strip() if not k else lead[1] + " " + x.strip()
                a = int(n[1], 16) if n else None
                if a not in todo:
                    keep.append(x)
                    continue
                if a in seen:
                    continue
                seen.add(a)
                owner, off = todo[a]
                g = "g_%08x" % a
                y = re.search(r"\b" + g + r"\s*((?:\[[^\]]*\]\s*)*)", x)
                rest = re.findall(r"\[[^\]]*\]", y[1])
                whole = rest and rest[0].strip("[] ")          # an array of known size stays an array
                star = "(*)" + "".join(rest) if whole else "*" if len(rest) < 2 else "(*)" + "".join(rest[1:])
                cast = " ".join((x[:y.start()] + star + x[y.end():]).split())
                where = "&g_%08x" % owner if not off else "((char *)&g_%08x + 0x%x)" % (owner, off)
                if owner not in told:
                    told.add(owner)
                    macros.append(shown[owner])
                macros.append("#define %s (%s(%s)%s)" % (g, "" if rest and not whole else "*", cast, where))
            text = [m[1] + "extern " + x + ";" + (m[3] if not k else "") for k, x in enumerate(keep)] + macros
            if not keep and m[3].strip() and text:
                text[-1] += " " + m[3].strip()
            new.append(t[last:m.start()] + nl.join(text))
            last = m.end()
        for a in set(todo) - seen:
            print("%s: extern of %08x not found" % (os.path.basename(p), a))
        open(p, "w", encoding="utf-8", newline="").write("".join(new) + t[last:])


def main():
    mod = sys.argv[1]
    img = Image(mod)
    src = [p for p in glob.glob(os.path.join(ROOT, "src", mod, "**", "*.*"), recursive=True) if p.endswith((".cpp", ".h", ".c"))]
    own = os.path.join(ROOT, "src", mod, PREFIX[mod] + "_globals.cpp")
    users = collections.defaultdict(lambda: collections.defaultdict(set))
    defined = set()
    for o in glob.glob(os.path.join(ROOT, "build", mod, "*.obj")):
        for s in undefined(o):
            m = re.match(r"(?:\?|_)g_([0-9a-f]{8})(?:@|$)", s)
            if m:
                users[int(m[1], 16)][s].add(os.path.basename(o)[:-4])
    if "--alias" not in sys.argv:           # written by hand in another file, like the tables of log_dinput.cpp
        for o in glob.glob(os.path.join(ROOT, "build", mod, "*.obj")):
            if os.path.basename(o)[:-4] != PREFIX[mod] + "_globals":
                for n, _, sec, _ in Obj(o).symbols:
                    m = re.match(r"(?:\?|_)g_([0-9a-f]{8})(?:@|$)", n)
                    if m and sec > 0 and n in users.get(int(m[1], 16), {}):
                        users.pop(int(m[1], 16))
    dims, ctext, macro = {}, {}, {}
    for p in src:
        t = open(p, encoding="utf-8", errors="replace").read()
        for n, v in re.findall(r"#define\s+(\w+)\s+\(?(\w+)\)?\s*(?://.*|/\*.*)?$", t, flags=re.M) + re.findall(r"\b([A-Z]\w+)\s*=\s*(\d+)\b", t):
            if re.match(r"(\d+|0x[0-9a-fA-F]+)$", v) and not re.match(r"0\d", v):
                macro.setdefault(n, int(v, 0))
    for p in src:
        if os.path.basename(p) == os.path.basename(own):
            continue
        t = re.sub(r"//[^\n]*|/\*.*?\*/", "", open(p, encoding="utf-8", errors="replace").read(), flags=re.S)
        for m in re.finditer(r"\bextern\b([^;{]*?\bg_[0-9a-f]{8}\b[^;]*);", t):
            for g in re.finditer(r"\bg_([0-9a-f]{8})((?:\s*\[[^\]]*\])*)(?!\w)", m[1]):
                a, d = int(g[1], 16), re.findall(r"\[([^\]]*)\]", g[2])
                ctext.setdefault(a, " ".join(m[1].split()))
                if d:
                    try:
                        v = [int(eval(x, {}, macro)) if x.strip() else 0 for x in d]
                    except Exception:
                        print("%08x dimension not understood: %s" % (a, d))
                        v = [0] * len(d)
                    old = dims.get(a)
                    dims[a] = v if not old or v[0] > old[0] else old
    size = dict(KNOWN, **STRUCT)
    for line in open(os.path.join(ROOT, "build", "ghidra", mod + ".types.txt"), encoding="utf-8"):
        if line.startswith("S|"):
            _, n, s = line.strip().split("|")
            size.setdefault(n, int(s))
    adr = sorted(users)
    notes = {x[1]: x[2] for x in annotations(mod)}
    out, forward, opaque, funcs = [], set(), {}, {}
    plan, shown, blobs, refs = collections.defaultdict(dict), {}, {}, set()
    ends = sorted(img.target | set(adr))

    def blob(v):
        """Data that only another global points to: a block of words, up to the next address anything refers to."""
        if v not in blobs:
            blobs[v] = None
            n = min(ends[bisect.bisect_right(ends, v)] - v, 0x4000)
            data = img.read(v, n + 3 & ~3)
            w = []
            for o in range(0, len(data), 4):
                x = struct.unpack_from("<I", data, o)[0]
                w.append(pointer(v + o, x) if v + o in img.rel else "0x%x" % x if x > 9 else str(x))
            while len(w) > 1 and w[-1] == "0":
                w.pop()
            blobs[v] = "int d_%08x[%d] = {\n" % (v, len(data) // 4) + "".join("    " + ", ".join(w[x:x + 12]) + ",\n" for x in range(0, len(w), 12)) + "};\n"

    def pointer(at, v):
        if v in notes:
            funcs[v] = 1
            return "(int)&F_%08x" % v
        if v in users and v in shown or v in later(v):
            refs.add(v)
            return "(int)&g_%08x" % v
        raw = img.read(v, 200).split(b"\0")[0]
        if raw and all(32 <= c < 127 or c in (9, 10, 13) for c in raw) and len(raw) > 2:
            return '(int)"%s"' % raw.decode().replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t").replace("\r", "\\r")
        if img.pe.section_of(v - img.base).is_code:
            print("%08x: pointer to code %08x that is not written" % (at, v))
            return "0"
        blob(v)
        return "(int)d_%08x" % v

    def later(v):
        return users if v in users else ()
    count = collections.Counter()
    end = 0
    for i, a in enumerate(adr):
        syms = users[a]
        if len(syms) > 1:
            print("%08x several types: %s" % (a, "; ".join("%s [%s]" % (undecorate(s), " ".join(sorted(syms[s])[:4])) for s in syms)))
            count["several types"] += 1
        def rank(x):                                          # a struct held by value wins, then the bigger one, then the vote
            m = re.match(r"(?:class|struct|union) (\w+) g_\w+$", undecorate(x)) if x[0] == "?" else None
            return size.get(m[1], 4) if m else 0, len(syms[x])
        s = max(syms, key=rank)
        text = undecorate(s) if s[0] == "?" else ctext[a]
        if a < end:
            print("%08x lies inside %08x: %s [%s]" % (a, outer, text, " ".join(sorted(syms[s])[:6])))
            count["inside another one"] += 1
            for x in syms:
                for o in syms[x]:
                    plan[o][a] = (outer, a - outer)
            continue
        gap = (adr[i + 1] if i + 1 < len(adr) else a + 4) - a
        ro = img.pe.section_of(a - img.base).name == ".rdata"
        name = "g_%08x" % a
        fp = re.match(r"(.*?)\((__\w+) ?\*\*? ?(?:const )?" + name + r"(?:\[\w*\])?\)(\(.*\))$", text)
        d = dims.get(a)
        if d is not None and s[0] == "?" and not re.search(r"\*(?: const)?\)? " + name + r"|\* ?(?:const )?" + name, text):
            d = None                                         # only another file sees an array here
        if fp:
            ty, isize, kind = text, 4, "fp"
            decl = "%s(%s *%s%%s)%s" % (fp[1], fp[2], name, fp[3])
        else:
            left, right = re.match(r"(.*?)\s*" + name + r"(.*)$", text).groups()
            if d is not None and s[0] == "?":
                m = re.match(r"(.*?)\(\*( const)?$", left)
                if m:
                    left = m[1].strip()                      # T (* g)[3] is an array of rows
                else:
                    left = re.sub(r"\s*\*( const)?$", "", left)
            elif d is None and right:
                left, right = left, right
            kind = "ptr" if left.rstrip().endswith(("*", "* const")) or "(*" in left else "val"
            b = re.sub(r"\b(const|struct|class|union|volatile|extern)\b", "", left).strip()
            isize = 4 if kind == "ptr" else PRIM.get(b) or size.get(b)
            if kind == "val" and b not in PRIM:
                kind = "obj"
            if isize is None:
                print("%08x size of %s unknown" % (a, text))
                isize = gap
            decl = "%s%s%s%%s%s" % (left, "" if left.endswith("*") else " ", name, right if "(*" in left else "")
        rows = 1
        if d is not None:
            for x in d[1:]:
                rows *= x
            n = d[0] or max(1, -(-gap // (isize * rows)))
            if not d[0] and kind == "obj" and gap % (isize * rows):
                n = max(1, gap // (isize * rows))
            if not d[0] and kind in ("ptr", "fp") and any(img.read(a, 4)):
                k = 0                                        # a table of pointers ends at the first other value
                while k < n and (a + 4 * k in img.rel or not any(img.read(a + 4 * k, 4))):
                    k += 1
                n = k or n
            total = n * rows * isize
        else:
            n, total = None, isize
        for k, x in re.findall(r"\b(struct|class|union) (\w+)", text):
            if x not in KNOWN:
                forward.add((k, x))
        if kind == "obj" and b not in KNOWN:
            opaque[b] = max(opaque.get(b, 0), isize)
        dtext = "" if n is None else "[%d]" % n + "".join("[%d]" % x for x in d[1:])
        shown[a] = ("extern " + decl.replace("%s", "" if n is None else "[]" + "".join("[%d]" % x for x in d[1:])) + ";").replace("  ", " ")
        for x in syms:
            if x != s:
                for o in syms[x]:
                    plan[o][a] = (a, 0)
        data = img.read(a, total)
        init = ""
        if any(data):
            count["with a value"] += 1

            def word(o):
                v = struct.unpack_from("<I", data, o)[0]
                if a + o in img.rel:
                    return pointer(a + o, v)
                return "0x%x" % v if v > 9 else str(v)

            def item(o):
                if kind == "val" and isize == 4 and a + o in img.rel:
                    return word(o)                           # declared as a number, but the original holds an address
                if kind in ("ptr", "fp"):
                    v = word(o)
                    t = re.sub(r"\bg_\w{8}", "", decl.replace("%s", "")) if kind == "ptr" else "%s(%s *)%s" % fp.groups()
                    return "0" if v == "0" else "(%s)%s" % (t.strip(), re.sub(r"^\(int\)", "", v))
                if kind == "obj":
                    if b == "_GUID":
                        g = struct.unpack_from("<IHH8B", data, o)
                        return "{ 0x%08x, 0x%04x, 0x%04x, { %s } }" % (*g[:3], ", ".join("0x%02x" % x for x in g[3:]))
                    return "{ { %s } }" % ", ".join(word(o + x) for x in range(0, isize & ~3, 4))
                if b == "float":
                    v = struct.unpack_from("<f", data, o)[0]
                    t = "%.9g" % v
                    return (t if re.search("[.en]", t) else t + ".0") + "f"
                if b == "double":
                    t = "%.17g" % struct.unpack_from("<d", data, o)[0]
                    return t if re.search("[.en]", t) else t + ".0"
                v = int.from_bytes(data[o:o + isize], "little", signed="unsigned" not in b)
                if v == -0x80000000:
                    return "(int)0x80000000"
                return str(v) if abs(v) < 256 else ("0x%x" % v if v > 0 else str(v))

            def nest(o, ds, step):
                if not ds:
                    return item(o)
                step //= ds[0]
                xs = [nest(o + step * x, ds[1:], step) for x in range(ds[0])]
                while len(xs) > 1 and not any(data[o + step * (len(xs) - 1):o + step * len(xs)]):
                    xs.pop()
                if len(ds) > 1 or kind == "obj" or len(xs) > 12:
                    w = 12 if len(ds) == 1 and kind != "obj" else 1
                    return "{\n" + "".join("    " + ", ".join(xs[x:x + w]) + ",\n" for x in range(0, len(xs), w)) + "}"
                return "{ " + ", ".join(xs) + " }"
            if d == [0] and b == "char" and re.match(rb"[\t\r\n -~]+\0+$", data):
                init = ' = "%s"' % data.rstrip(b"\0").decode().replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\r", "\\r")
            else:
                init = " = " + nest(0, [n] + d[1:] if d is not None else [], total)
        elif ro or " const " in decl or decl.startswith("const "):
            init = " = { 0 }" if d is not None or kind == "obj" else " = 0"
        c = 'extern "C" ' if s[0] == "_" and '"C"' not in decl else "extern " if "const" in decl and init else ""
        out.append((c + decl.replace("%s", dtext) + init + ";").replace("  ", " ") + "\n")
        count["defined"] += 1
        end, outer = a + total, a
        if a + total > a + gap:
            count["reach over the next one"] += 1
            print("%08x %s size %x reaches over %08x" % (a, text, total, adr[i + 1]))
    if count["inside another one"] > 20 and "--alias" not in sys.argv:                       # one wrong size would rewrite hundreds of files
        sys.exit("%d globals inside another one: check the sizes above (declare arrays as g_X[]); nothing written" % count["inside another one"])
    with open(own, "w", encoding="utf-8", newline="\n") as w:
        w.write("// Definitions of the globals that the other files declare extern, with the initial values of the original.\n"
                "// Written by tools/globals.py; do not edit. Structs held by value are opaque blocks of the right size here.\n"
                "#include <stdio.h>\n#include <winsock2.h>\n#include <windows.h>\n\n")
        for k, x in sorted(forward, key=lambda x: x[1]):
            w.write("%s %s%s;\n" % (k, x, " { public: int m[%d]; }" % (-(-opaque[x] // 4)) if x in opaque else ""))
        for v in sorted(funcs):
            w.write("extern int F_%08x; // %s\n" % (v, notes[v]))
        w.write("\n")
        for b in sorted(blobs):
            w.write(blobs[b][:blobs[b].index(" =")].replace("int", "extern int", 1) + ";\n")
        for b in sorted(blobs):
            w.write(blobs[b])
        w.write("\n")
        for v in sorted(refs):
            w.write((shown.get(v) or "extern int g_%08x;" % v) + "\n")
            if v not in shown:
                print("%08x is pointed to but lies inside another one" % v)
        w.writelines(out)
    print(", ".join("%d %s" % (n, k) for k, n in count.items()))
    if "--fix" in sys.argv:
        fix(src, plan, shown)


if __name__ == "__main__":
    main()
