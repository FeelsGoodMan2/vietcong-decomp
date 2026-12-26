"""Collects the structs, functions and globals of src/<module> for Ghidra (tools/ghidra_scripts/ImportTypes.java).

Usage: .venv/Scripts/python tools/ghidra_types.py game|logs     -> build/ghidra/<module>.types.txt

Every file is compiled with /Z7, so the struct layouts come from the compiler (CodeView records). Files
declare the same struct with different known fields: the definitions are merged offset by offset, a real
name wins over m_XX, and fields called _00 (padding) are dropped.
Type codes: v i1 u1 i2 u2 i4 u4 i8 f4 f8, *T pointer, [n]T array, @name struct, ?n unknown n bytes.
"""
import collections
import concurrent.futures as cf
import glob
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import ROOT  # noqa: E402
from dump import MD, Module, signatures  # noqa: E402

BIN = os.environ.get("VC6_BIN", r"G:\tools\vc6sp5-bin")
VC = os.environ.get("VC6_DIR", r"G:\tools\vc6\VC98")
PRIM = {0x03: "v", 0x10: "i1", 0x20: "u1", 0x70: "i1", 0x68: "i1", 0x69: "u1", 0x11: "i2", 0x21: "u2", 0x71: "u2", 0x72: "i2", 0x73: "u2",
        0x12: "i4", 0x22: "u4", 0x74: "i4", 0x75: "u4", 0x13: "i8", 0x23: "i8", 0x76: "i8", 0x77: "i8", 0x40: "f4", 0x41: "f8", 0x30: "i1", 0x08: "i4"}
WORDS = {"void": "v", "char": "i1", "signed char": "i1", "unsigned char": "u1", "uchar": "u1", "BYTE": "u1", "bool": "i1", "short": "i2", "unsigned short": "u2",
         "ushort": "u2", "WORD": "u2", "int": "i4", "long": "i4", "BOOL": "i4", "LONG": "i4", "unsigned": "u4", "unsigned int": "u4", "unsigned long": "u4",
         "uint": "u4", "ulong": "u4", "UINT": "u4", "DWORD": "u4", "size_t": "u4", "float": "f4", "double": "f8", "__int64": "i8",
         "LPSTR": "*i1", "LPCSTR": "*i1", "LPVOID": "*v", "FILE": "v"}


def compile_debug(mod, path, out):
    obj = os.path.join(out, os.path.splitext(os.path.basename(path))[0] + ".obj")
    env = dict(os.environ, PATH=BIN + ";" + os.environ["PATH"], INCLUDE=os.path.join(ROOT, "include") + ";" + os.path.join(VC, "INCLUDE"))
    subprocess.run([os.path.join(BIN, "cl.exe"), "/nologo", "/c", "/MT", "/Od", "/GX", "/Z7", "/D", "WIN32", "/D", "NDEBUG", "/D", "_WINDOWS",
                    "/Fo" + obj, path], env=env, capture_output=True)
    return obj if os.path.exists(obj) else None


def numeric(d, i):
    v = struct.unpack_from("<H", d, i)[0]
    if v < 0x8000:
        return v, i + 2
    f = {0x8000: "<b", 0x8001: "<h", 0x8002: "<H", 0x8003: "<i", 0x8004: "<I"}[v]
    return struct.unpack_from(f, d, i + 2)[0], i + 2 + struct.calcsize(f)


def pstr(d, i):
    return d[i + 1:i + 1 + d[i]].decode("latin1"), i + 1 + d[i]


class Types:
    """The .debug$T records of one object file."""

    def __init__(self, path):
        d = open(path, "rb").read()
        self.rec = []
        for k in range(struct.unpack_from("<H", d, 2)[0]):
            name, _, _, size, raw = struct.unpack_from("<8sIIII", d, 20 + 40 * k)
            if name == b".debug$T":
                i, end = raw + 4, raw + size
                while i + 4 <= end:
                    n = struct.unpack_from("<H", d, i)[0]
                    self.rec.append(d[i + 2:i + 2 + n])
                    i += 2 + n

    def get(self, t):
        return self.rec[t - 0x1000] if 0x1000 <= t < 0x1000 + len(self.rec) else None

    def struct_head(self, r):
        """(field list, size, name) of a class, struct or union record."""
        leaf, _, prop, fields = struct.unpack_from("<HHHI", r, 0)
        size, i = numeric(r, 18 if leaf != 0x1006 else 10)
        return (None if prop & 0x80 else fields), size, pstr(r, i)[0]

    def code(self, t):
        """(type code, size)"""
        if t < 0x1000:
            c = PRIM.get(t & 0xff, "?4" if t else "v")
            return ("*" + c, 4) if t & 0x700 else (c, int(c[1]) if c != "v" else 0)
        r = self.get(t)
        if r is None:
            return "?4", 4
        leaf = struct.unpack_from("<H", r)[0]
        if leaf == 0x1001:
            return self.code(struct.unpack_from("<I", r, 2)[0])
        if leaf == 0x1002:
            return "*" + self.code(struct.unpack_from("<I", r, 2)[0])[0], 4
        if leaf == 0x1003:
            e, s = self.code(struct.unpack_from("<I", r, 2)[0])
            n = numeric(r, 10)[0]
            return ("[%d]%s" % (n // s, e) if s else "?%d" % n), n
        if leaf in (0x1004, 0x1005):
            _, size, name = self.struct_head(r)
            return "@" + name, size
        if leaf == 0x1006:
            size = self.struct_head(r)[1]
            return "?%d" % size, size
        if leaf == 0x1007:
            return "i4", 4
        return "v", 0                                      # functions: void *

    def fields(self, t):
        """[(offset, code, size, name)] with the members of base classes, and {vtable offset: method}."""
        out, virt = [], {}
        r = self.get(t)
        i = 2
        while r and i < len(r):
            if r[i] >= 0xf0:
                i += r[i] & 15
                continue
            leaf = struct.unpack_from("<H", r, i)[0]
            if leaf == 0x1400:                             # base class
                base = struct.unpack_from("<I", r, i + 4)[0]
                off, i = numeric(r, i + 8)
                b = self.get(base)
                if b:
                    fl = self.struct_head(b)[0]
                    if fl is None:                         # forward reference: find the definition
                        fl = self.by_name().get(self.struct_head(b)[2], (None,))[0]
                    if fl:
                        f, v = self.fields(fl)
                        out += [(o + off, c, s, n) for o, c, s, n in f]
                        if not off:
                            virt.update(v)
            elif leaf == 0x1405:
                ty = struct.unpack_from("<I", r, i + 4)[0]
                off, i = numeric(r, i + 8)
                name, i = pstr(r, i)
                b = self.get(ty)
                if not (b and b[:2] == b"\x05\x12"):       # bit fields share an int
                    out.append((off, *self.code(ty), name))
                else:
                    out.append((off, "u4", 4, "bits_%x" % off))
            elif leaf == 0x1409:
                out.append((0, "vt", 4, "vtbl"))
                i += 8
            elif leaf == 0x140b:
                attr = struct.unpack_from("<H", r, i + 2)[0]
                i += 8
                if attr >> 2 & 7 in (4, 6):
                    slot = struct.unpack_from("<I", r, i)[0]
                    name, i = pstr(r, i + 4)
                    virt[slot] = name
                else:
                    i = pstr(r, i)[1]
            elif leaf == 0x1407:                           # overloads, count list name
                i = pstr(r, i + 8)[1]
            elif leaf == 0x1406:
                i = pstr(r, i + 8)[1]
            elif leaf == 0x1408:
                i = pstr(r, i + 8)[1]
            elif leaf == 0x1403:
                i = pstr(r, numeric(r, i + 4)[1])[1]
            elif leaf == 0x1404:                           # continued list
                f, v = self.fields(struct.unpack_from("<I", r, i + 4)[0])
                out += f
                virt.update(v)
                i += 8
            else:
                break
        return out, virt

    def by_name(self):
        if not hasattr(self, "names"):
            self.names = {}
            for r in self.rec:
                if struct.unpack_from("<H", r)[0] in (0x1004, 0x1005):
                    fl, size, name = self.struct_head(r)
                    if fl:
                        self.names[name] = fl, size
        return self.names


def dull(name):
    return bool(re.match(r"m_[0-9a-f]+$|f_?[0-9a-f]+$|a\d+$|bits_", name))


def merge(defs, embedded):
    """One layout from all definitions of a name: [(fields, size)] -> (size, fields)."""
    sizes = collections.Counter(s for _, s in defs)
    size = max(sizes) if not embedded else max(sizes, key=lambda s: (sizes[s], s))
    votes, sz = collections.Counter(), {}
    for fields, _ in defs:
        for off, code, s, name in set(fields):
            if name.startswith("_") or not s or off + s > size:
                continue
            votes[off, code, name] += 1
            sz[off, code, name] = s

    def rank(k):
        code = k[1]
        return (not dull(k[2]) and 3 * votes[k] + 3 or votes[k]) + (2 if "@" in code else 1 if code == "vt" or code[0] == "*" else 0), -k[0]
    out, used = [], set()
    for k in sorted(votes, key=rank, reverse=True):
        span = range(k[0], k[0] + sz[k])
        if not used.intersection(span):
            used.update(span)
            out.append((k[0], k[1], sz[k], k[2]))
    return size, sorted(out)


class Names:
    def __init__(self, structs):
        self.structs = structs

    def parse(self, text):
        """C declaration of one parameter, global or return value -> (code, name)."""
        text = re.sub(r"\b(const|volatile|struct|class|enum|register|static|inline|extern|__cdecl|__stdcall|__fastcall|WINAPI|CALLBACK|APIENTRY|virtual)\b|=.*|/\*.*?\*/", " ", text).strip()
        m = re.search(r"\(\s*(?:\w+::)?\*\s*(\w*)[^)]*\)", text)
        if m:                                               # function pointer
            return "*v", m[1]
        dims = [int(x, 0) for x in re.findall(r"\[(\w+)\]", text) if re.match(r"\d|0x", x)]
        some = "[" in text
        text = re.sub(r"\[.*", "", text)
        stars = text.count("*") + text.count("&")
        w = re.sub(r"[*&]", " * ", text).split()
        base, name = [x for x in w if x != "*"], ""
        after = w[len(w) - w[::-1].index("*"):] if "*" in w else []
        if after:
            name, base = after[-1], [x for x in w[:w.index("*")]]
        elif len(base) > 1 and " ".join(base) not in WORDS:
            name, base = base[-1], base[:-1]
        b = " ".join(base)
        code = WORDS.get(b) or WORDS.get(re.sub(r" int$", "", b)) or ("@" + b if b in self.structs else "?4" if not stars else "v")
        code = "*" * stars + code
        for n in reversed(dims):
            code = "[%d]%s" % (n, code)
        return code, name, some and not dims

    def split(self, args):
        out, depth, cur = [], 0, ""
        for c in args:
            depth += (c in "(<") - (c in ")>")
            if c == "," and not depth:
                out.append(cur)
                cur = ""
            else:
                cur += c
        return [x for x in out + [cur] if x.strip()]


def constants(info):
    """Float constants in read-only data that x87 instructions load: address -> f4 or f8."""
    out = {}
    ro = [(info.base + x.va, info.base + x.va + x.vsize) for x in info.pe.sections if x.name.startswith(".rdata")]
    for a, n in info.size.items():
        for _, _, m, o in MD.disasm_lite(info.read(a, n), a):
            k = m[0] == "f" and re.match(r"(d|q)word ptr \[0x([0-9a-f]+)\]$", o)
            if k and not m.startswith(("fi", "fst")) and any(lo <= int(k[2], 16) < hi for lo, hi in ro):
                out[int(k[2], 16)] = "f4" if k[1] == "d" else "f8"
    return out


def main():
    mod = sys.argv[1]
    out = os.path.join(ROOT, "build", "ghidra", "z7_" + mod)
    os.makedirs(out, exist_ok=True)
    src = glob.glob(os.path.join(ROOT, "src", mod, "*.cpp"))
    with cf.ThreadPoolExecutor(6) as ex:
        objs = [o for o in ex.map(lambda p: compile_debug(mod, p, out), src) if o]
    defs, embedded, slots = collections.defaultdict(list), set(), collections.defaultdict(collections.Counter)
    for o in objs:
        t = Types(o)
        for name, (fl, size) in t.by_name().items():
            if name.startswith(("_", "$", "tag")) or not re.match(r"\w+$", name):
                continue
            f, v = t.fields(fl)
            defs[name].append((f, size))
            for x in f:
                m = re.match(r"(?:\[\d+\])*@(\w+)", x[1])
                if m:
                    embedded.add(m[1])
            for k, n in v.items():
                slots[name][k, n] += 1 + 5 * (not re.match(r"_?[vVfF]_?\w{0,3}$|_", n))
    names = Names(defs)
    sig, glo = signatures(mod)
    info = Module(mod)
    count = collections.Counter()
    with open(os.path.join(ROOT, "build", "ghidra", mod + ".types.txt"), "w", encoding="utf-8") as w:
        for name in sorted(defs):
            size, fields = merge(defs[name], name in embedded)
            v = {}
            for (k, n), _ in sorted(slots[name].items(), key=lambda x: x[1]):
                v[k] = n
            w.write("S|%s|%d\n" % (name, max(size, 1)))
            count["structs"] += 1
            for off, code, s, n in fields:
                w.write("F|%d|%s|%d|%s\n" % (off, code, s, n))
                count["fields"] += 1
            for k in sorted(v):
                n = v[k].replace("~", "dtor_")               # always with the offset; placeholders like V7 only have that
                w.write("V|%d|%s\n" % (k, "v%x" % k + ("" if re.match(r"_?[a-zA-Z]?_?[0-9a-fA-F]{0,3}$", n) else "_" + n)))
                count["virtuals"] += 1
        for a, line in sorted(sig.items()):
            line = re.sub(r"//.*", "", re.sub(r'extern "C"|__declspec\(\w+\)', " ", line)).strip()
            own = re.match(r"(\w+):: (?=.*\()", line)         # declared inside class own
            if own:
                line = line[own.end():]
            i, depth = line.find("("), 0                    # keep the text up to the parenthesis that closes the arguments
            for j in range(max(i, 0), len(line)):
                depth += (line[j] == "(") - (line[j] == ")")
                if not depth:
                    line = line[:j + 1]
                    break
            m = re.match(r"(.*?)((?:\w+::\s*)*)(~?\w+|operator\s*[^\s(]+)\s*\((.*)\)$", line)
            if not m or a not in info.size:
                count["functions not understood"] += 1
                continue
            cls = m[2].replace(":", " ").split() or ([own[1]] if own else [])
            fn = re.sub(r"\W", "_", m[3])
            conv = "stdcall" if re.search("__stdcall|WINAPI|CALLBACK|APIENTRY", m[1]) else "fastcall" if "__fastcall" in m[1] else \
                "thiscall" if cls and not re.search(r"\bstatic\b", m[1]) else "cdecl"
            if conv == "cdecl" and info.ret(a):
                conv = "stdcall"
            ret = names.parse(m[1] + " x")[0] if m[1].strip() else "v"
            args = names.split(m[4])
            var = bool(args) and args[-1].strip() == "..."
            if var:
                args.pop()
                conv = "cdecl"
            pr = []
            for i, x in enumerate(args):
                if x.strip() == "void":
                    continue
                p = names.parse(x)
                pr.append("%s %s" % (re.sub(r"^\[\d+\]", "*", p[0]) if not p[-1] else "*" + p[0], p[1] or "a%d" % (i + 1)))
            w.write("P|%x|%s|%s|%s|%s|%d|%s\n" % (a, conv, cls[-1] if cls else "", fn, ret, var, ",".join(pr)))
            count["functions"] += 1
        for a, line in sorted(glo.items()):
            p = names.parse(line)
            w.write("G|%x|%s|g_%08x\n" % (a, p[0], a))
            count["globals"] += 1
        for a, c in sorted(constants(info).items()):
            x = struct.unpack("<f" if c == "f4" else "<d", info.read(a, int(c[1])))[0]
            w.write("G|%x|%s|K_%.9g\n" % (a, c, x))         # the label is the value
            count["float constants"] += 1
    print(len(objs), "of", len(src), "files;", ", ".join("%d %s" % (n, k) for k, n in count.items()))


main()
