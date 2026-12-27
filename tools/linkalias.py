"""Joins names of the same original function for the linker: files call it under another name or signature.

Usage: .venv/Scripts/python tools/linkalias.py logs build/link/trial/link.txt build/link/trial/alias.obj

Every unresolved symbol whose original address has a definition becomes a weak external of that definition.
Pairs where the call itself would go wrong (other calling convention, number of argument dwords, or
float result, a result that a caller of the original reads but the definition does not give) are printed and left unresolved: those declarations have to be fixed in the sources.
"""
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import ROOT  # noqa: E402
from emulink import Module  # noqa: E402
from globals import KNOWN, STRUCT, undecorate  # noqa: E402
import functools  # noqa: E402
import glob  # noqa: E402
from pe import PE  # noqa: E402

SMALL = {"char", "signed char", "unsigned char", "bool", "short", "unsigned short", "int", "unsigned int", "long", "unsigned long", "float"}


def sizes(mod):
    out = dict(KNOWN, **STRUCT)
    types = os.path.join(ROOT, "build", "ghidra", mod + ".types.txt")
    for line in open(types, encoding="utf-8") if os.path.exists(types) else ():
        if line.startswith("S|"):
            _, n, s = line.strip().split("|")
            out.setdefault(n, int(s))
    return out


def split(args):
    out, depth, cur = [], 0, ""
    for c in args:
        depth += (c in "(<") - (c in ")>")
        if c == "," and not depth:
            out.append(cur)
            cur = ""
        else:
            cur += c
    return [x.strip() for x in out + [cur] if x.strip()]


def shape(sym, size):
    """(convention, argument dwords, result kind, variadic) of a decorated function name, None if unknown."""
    if sym[0] != "?":
        return None
    u = re.sub(r"\b(public|private|protected): |\b(virtual|static) |\bconst\b", "", undecorate(sym)).strip()
    m = re.match(r"(.*?)\s*\b(__cdecl|__stdcall|__thiscall|__fastcall)\s+([^(]*?(?:operator\(\))?)\((.*)\)\s*$", u)
    if not m:
        return None
    n, var = 0, False
    for x in split(m[4]):
        x = re.sub(r"\b(struct|class|union|enum)\s+", "", x).strip()
        if x == "void":
            continue
        if x == "...":
            var = True
        elif x[-1] in "*&" or "(__" in x or "*" in x or x in SMALL:
            n += 1
        elif x in ("double", "__int64", "unsigned __int64"):
            n += 2
        elif x in size:
            n += (size[x] + 3) // 4
        else:
            return None
    r = re.sub(r"\b(struct|class|union|enum)\s+", "", m[1]).strip()
    kind = "f" if r in ("float", "double") else "v" if r == "void" or "~" in m[3] else "i"
    if r and r[-1] not in "*&" and r not in SMALL and r not in ("void", "double", "__int64", "unsigned __int64") and "(" not in r:
        n += 1                                                  # result through a hidden pointer
    if r in ("__int64", "unsigned __int64"):
        kind = "q"
    return m[2], n, kind, var


@functools.lru_cache(None)
def called(path):
    """Names an object calls directly; for all others it only takes the address."""
    d = open(path, "rb").read()
    nsec, _, symptr, nsym, opt = struct.unpack_from("<HIIIH", d, 2)
    out = set()
    for i in range(nsec):
        rel, nrel = struct.unpack_from("<I4xH", d, 20 + opt + 40 * i + 24)
        for k in range(nrel):
            _, s, t = struct.unpack_from("<IIH", d, rel + 10 * k)
            if t == 0x14:
                r = d[symptr + 18 * s:symptr + 18 * s + 8]
                o = symptr + 18 * nsym + struct.unpack_from("<I", r, 4)[0]
                out.add((d[o:d.index(b"\0", o)] if r[:4] == b"\0\0\0\0" else r.rstrip(b"\0")).decode("latin-1"))
    return out


@functools.lru_cache(None)
def results(mod):
    """Functions whose result some caller in the original reads (eax before it is written again)."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    pe, out, A = image(mod), {}, {"eax", "ax", "al", "ah"}
    for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))):
        a, n = int(r["address"], 16), int(r["size"])
        o = pe.off(a - pe.image_base)
        ins = list(md.disasm(pe.data[o:o + n], a)) if o is not None else []
        ix = {i.address: k for k, i in enumerate(ins)}
        for k, i in enumerate(ins):
            if i.mnemonic != "call" or not i.op_str.startswith("0x") or int(i.op_str, 16) in out:
                continue
            seen, todo = set(), [k + 1]
            while todo:
                j = todo.pop()
                if j in seen or j >= len(ins):
                    continue
                seen.add(j)
                x = ins[j]
                rd, wr = ({x.reg_name(q) for q in s} & A for s in x.regs_access())
                clear = x.mnemonic == "xor" and x.op_str == "eax, eax" or x.op_str.replace(" ", "") == "eax,0xffffffff" and x.mnemonic == "or"
                if rd and not clear and x.mnemonic != "call":
                    out[int(i.op_str, 16)] = x.address
                    break
                if wr or clear or x.mnemonic in ("call", "ret"):
                    continue
                if x.mnemonic[0] == "j" and x.op_str.startswith("0x"):
                    todo += [ix[int(x.op_str, 16)]] if int(x.op_str, 16) in ix else []
                    if x.mnemonic == "jmp":
                        continue
                todo.append(j + 1)
    return out


@functools.lru_cache(None)
def imports(mod):
    """Imported C++ function name -> its decorated names in the original's import table."""
    pe, out = image(mod), {}
    text = lambda rva: pe.data[pe.off(rva):pe.data.index(b"\0", pe.off(rva))].decode("latin-1")
    d = pe.off(pe.dirs[1][0])
    while True:
        ilt, _, _, dll, iat = struct.unpack_from("<5I", pe.data, d)
        if not dll:
            return out
        d, p = d + 20, pe.off(ilt or iat)
        while True:
            v = struct.unpack_from("<I", pe.data, p)[0]
            p += 4
            if not v:
                break
            x = None if v >> 31 else text(v + 2)
            if x and re.match(r"\?\w+@@Y", x):
                out.setdefault(x[1:x.index("@")], []).append(x)


def imported(mod, s, size):
    """The original's import that declaration s means: same name, convention and argument dwords.
    Between overloads the argument types decide (class or struct does not matter)."""
    c = shape(s, size)
    fits = []
    for d in imports(mod).get(s[1:s.index("@")], []) if c and "@" in s else []:
        f = shape(d, size)
        if f and c[0] == f[0] and c[1] == f[1] and ("f" in (c[2], f[2])) <= (c[2] == f[2]) and (f[2] != "v" or c[2] == "v"):
            fits.append(d)
    args = lambda x: re.sub(r"\b(struct|class|const) ?|\b_(?=[a-z])", "", undecorate(x)).split("(", 1)[1]
    exact = [d for d in fits if args(d) == args(s)]
    return (exact or fits)[0] if len(exact or fits) == 1 else None


def virtual(m, mod, s, stem):
    """Original address of a virtual method or destructor that is only named in a vtable or deleting destructor."""
    o, pe = m.obj(stem), image(mod)
    word = lambda a: struct.unpack("<I", pe.read(a - pe.image_base, 4))[0]
    lo, hi = m.text

    def table(cls):
        sym = "??_7%s@@6B@" % cls
        a = m.local[stem].get(sym) or next(iter(m.known.get(sym, ())), None)
        g = re.search(r"_w(8[0-9a-f]{3})$", cls)                 # c_GAM_w8804: named after its table
        a = a or (0x101e0000 + int(g[1], 16) if g and mod == "game" else None)
        if a is None:                                            # what its constructor or destructor stores
            rdata = m.sections[".rdata"]
            for f, (_, name, path) in m.notes.items():
                if name in (cls + "::" + cls, cls + "::~" + cls) and m.stem(path) == stem:
                    found = [int(i.op_str.split(", ")[1], 16) for i in md().disasm(pe.read(f - pe.image_base, m.size[f]), f)
                             if i.mnemonic == "mov" and re.match(r"dword ptr \[e\w\w\], 0x\w{8}$", i.op_str)]
                    found = [q for q in found if rdata[0] <= q < rdata[1] and lo <= word(q) < hi]
                    if found:
                        a = found[0 if "~" in name else -1]
        return a if a and lo <= word(a) < hi else None
    d = re.match(r"\?\?1(\w+)@@", s)
    if d:
        a = table(d[1])
        for i in md().disasm(pe.read(word(a) - pe.image_base, 40), word(a)) if a else ():
            if i.mnemonic == "call":
                a = int(i.op_str, 16)
                jump = pe.read(a - pe.image_base, 5)
                return a + 5 + struct.unpack("<i", jump[1:])[0] if jump[:1] == b"\xe9" else a
        return None
    for sym in o.symbols:
        t = re.match(r"\?\?_7(\w+)@@6B@", sym[0])
        if t and sym[2] > 0:
            for off, kind, add, r in o.refs(sym[2], sym[1]):
                if r[0] == s and table(t[1]):
                    return word(table(t[1]) + off)


def one_line(path, s):
    """class c_GAM_x { public: int Get(); };  // 0x10012340"""
    g = re.match(r"\?(\w+)@(\w+)@@", s)
    f = re.match(r"\?(\w+)@@Y", s)
    if f:                                                       # a declaration over two lines
        x = re.search(r"^\w[^;{}()]*\b%s\([^;{}]*\);[ \t]*// 0x([0-9a-fA-F]{8})\b" % f[1], open(path, encoding="utf-8", errors="replace").read(), re.M)
        return int(x[1], 16) if x else None
    for line in open(path, encoding="utf-8", errors="replace") if g else ():
        x = re.match(r"\s*(?:class|struct) %s\b.*[ *&]%s\(.*\b0x([0-9a-fA-F]{8})\b" % (g[2], g[1]), line)
        if x:
            return int(x[1], 16)


def library(m, mod, a, s):
    """Name of a C library function or of the import that a jump goes to."""
    code = image(mod).read(a - image(mod).image_base, 6) or b""
    if code[:2] == b"\xff\x25":
        n = m.imports.get(m.iat.get(struct.unpack_from("<I", code, 2)[0]))
        tail = re.search(r"@\d+$", s)
        return n and (n if n[0] == "?" else "_" + n + (tail[0] if tail else ""))
    for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))):
        if int(r["address"], 16) == a:
            return r["name"] if r["kind"] == "lib" else None


@functools.lru_cache(None)
def md():
    import capstone
    return capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def objects(path, pairs):
    """A COFF object with nothing but weak externals."""
    names, text, syms = {}, b"", b""

    def name(s):
        nonlocal text
        if s not in names:
            names[s] = len(text) + 4
            text += s.encode() + b"\0"
        return struct.pack("<II", 0, names[s])
    count = 0
    for a, b in pairs:
        syms += name(b) + struct.pack("<IhHBB", 0, 0, 0, 2, 0)
        syms += name(a) + struct.pack("<IhHBB", 0, 0, 0, 105, 1)
        syms += struct.pack("<II10x", count, 3)                # SEARCH_ALIAS
        count += 3
    with open(path, "wb") as f:
        f.write(struct.pack("<HHIIIHH", 0x14c, 0, 0, 20, count, 0, 0) + syms + struct.pack("<I", len(text) + 4) + text)


def empty(mod, a):
    """The original is just `ret` or `xor eax, eax; ret`."""
    code = image(mod).read(a - image(mod).image_base, 3)
    return code[:1] == b"\xc3" or code == b"\x33\xc0\xc3"


@functools.lru_cache(None)
def image(mod):
    return PE(os.path.join(ROOT, "orig", mod + ".dll"))


def main():
    mod, log, out = sys.argv[1:4]
    m, size = Module(mod), sizes(mod)
    paths = {os.path.splitext(os.path.basename(p))[0].lower(): p for p in glob.glob(os.path.join(ROOT, "src", mod, "**", "*.c*"), recursive=True)}
    bad, seen, missing = [], set(), set()
    pairs = [("_DirectInput8Create@20", "_DirectInput8Create")]   # imported by its undecorated name (libs/dinput8.def)
    for line in open(log, errors="replace"):
        x = re.match(r"(\S+?)\.obj : error LNK2001: unresolved external symbol (.*)", line)
        if not x:
            continue
        s = re.search(r"\((\S+)\)$", x[2])
        s = s[1] if s else x[2].strip()
        if s.startswith("__imp_?"):
            d = imported(mod, s[6:], size)
            if s not in seen:
                seen.add(s)
                if d:
                    pairs.append((s, "__imp_" + d))
                else:
                    bad.append("import %s  [%s]\n    original: %s" % (undecorate(s[6:]), x[1], " / ".join(undecorate(q) for q in imports(mod).get(s[7:s.index("@")], []))))
            continue
        if s == pairs[0][0]:
            continue
        p = paths.get(x[1].lower())
        a = m.resolve(s, p) if p and not re.match(r"_?\??g_[0-9a-f]{8}", s) else None
        if a is None:                                           # LOG_10012340, M_10012340, F_10012340
            g = re.match(r"_?\??\w*?_([0-9a-f]{8})(?:@|$)", s)
            a = int(g[1], 16) if g and not re.match(r"_?\??g_", s) else None
        if a not in m.notes and p and s not in seen:
            a = one_line(p, s) or (None if s.startswith("??1") else a)      # 0x of a destructor may be the deleting one
            if a is None and s[0] == "?":
                a = virtual(m, mod, s, x[1].lower())
            n = library(m, mod, a, s) if a and a not in m.notes else None
            if n:
                seen.add(s)
                pairs.append((s, n))
                continue
        if a not in m.notes:
            if a and m.text[0] <= a < m.text[1] and s not in seen:   # code nobody has written yet
                seen.add(s)
                pairs.append((s, "_not_written_%08x" % a))
                missing.add(a)
            continue
        d = m.symbol.get(a)
        if not d or d == s or s in seen:
            continue
        c, f = shape(s, size), shape(d, size)
        why = ""
        if c and f:
            if c[0] == f[0] == "__cdecl" and empty(mod, a):       # reads no argument, so any number of them is right
                c = f
            if (c[0], f[0]) == ("__thiscall", "__stdcall"):       # the callee ignores ecx
                c = (f[0],) + c[1:]
            if c[0] != f[0]:
                why = "%s, defined %s" % (c[0], f[0])
            elif c[1] != f[1] and not (f[0] == "__cdecl" and (f[3] or c[3] or c[1] > f[1])):
                why = "%d argument dwords, defined %d" % (c[1], f[1])
            elif "f" in (c[2], f[2]) and c[2] != f[2]:
                why = "result %s, defined %s" % (c[2], f[2])
            elif c[2] in "iq" and f[2] == "v" and a in results(mod):
                why = "uses a result, defined void"
        elif s[0] == "?" and d[0] == "?" and not s.startswith("?F_"):   # F_: address in tools/globals.py
            why = "not understood"
        obj = os.path.join(ROOT, "build", mod, x[1] + ".obj")
        if why and os.path.exists(obj) and s not in called(obj):   # only the address: whoever calls it knows the real shape
            why = ""
        if why:
            bad.append("%08x %s\n    %s  [%s]\n    %s  [%s]" % (a, why, undecorate(s), x[1], undecorate(d), os.path.basename(m.notes[a][2])))
        else:
            seen.add(s)
            pairs.append((s, d))
    objects(out, pairs)
    print("%d names joined, %d declarations to fix" % (len(pairs), len(set(bad))))
    print("\n".join(sorted(set(bad))))
    # not yet written functions say so when they are called
    with open(os.path.splitext(out)[0] + "_missing.cpp", "w") as f:
        f.write('#include <windows.h>\n#include <stdio.h>\nextern "C" void __cdecl not_written(unsigned int a)\n{\n    char s[64];\n'
                '    sprintf(s, "function %08x is not written yet", a);\n    MessageBoxA(0, s, "' + mod + '", MB_ICONERROR);\n    ExitProcess(3);\n}\n')
        for a in sorted(missing):
            f.write('extern "C" __declspec(naked) void not_written_%08x() { __asm push 0x%08x __asm call not_written }\n' % (a, a))
    print("%d functions not written yet: %s" % (len(missing), " ".join("%08x" % a for a in sorted(missing))))


if __name__ == "__main__":
    main()
