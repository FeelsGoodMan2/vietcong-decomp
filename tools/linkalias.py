"""Joins names of the same original function for the linker: files call it under another name or signature.

Usage: .venv/Scripts/python tools/linkalias.py logs build/link/trial/link.txt build/link/trial/alias.obj

Every unresolved symbol whose original address has a definition becomes a weak external of that definition.
Pairs where the call itself would go wrong (other calling convention, number of argument dwords, or
float result) are printed and left unresolved: those declarations have to be fixed in the sources.
"""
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
    bad, seen = [], set()
    pairs = [("_DirectInput8Create@20", "_DirectInput8Create")]   # imported by its undecorated name (libs/dinput8.def)
    for line in open(log, errors="replace"):
        x = re.match(r"(\S+?)\.obj : error LNK2001: unresolved external symbol (.*)", line)
        if not x:
            continue
        s = re.search(r"\((\S+)\)$", x[2])
        s = s[1] if s else x[2].strip()
        p = paths.get(x[1].lower())
        a = m.resolve(s, p) if p and not re.match(r"_?\??g_[0-9a-f]{8}", s) else None
        if a is None:                                           # LOG_10012340, M_10012340, F_10012340
            g = re.match(r"_?\??\w*?_([0-9a-f]{8})(?:@|$)", s)
            a = int(g[1], 16) if g and not re.match(r"_?\??g_", s) else None
        if a not in m.notes:
            continue
        d = m.symbol.get(a)
        if s == pairs[0][0]:
            continue
        if not d or d == s or s in seen:
            continue
        c, f = shape(s, size), shape(d, size)
        why = ""
        if c and f:
            if c[0] == f[0] == "__cdecl" and empty(mod, a):       # reads no argument, so any number of them is right
                c = f
            if c[0] != f[0]:
                why = "%s, defined %s" % (c[0], f[0])
            elif c[1] != f[1] and not (f[0] == "__cdecl" and (f[3] or c[3] or c[1] > f[1])):
                why = "%d argument dwords, defined %d" % (c[1], f[1])
            elif "f" in (c[2], f[2]) and c[2] != f[2]:
                why = "result %s, defined %s" % (c[2], f[2])
            elif c[2] in "iq" and f[2] == "v":
                why = "uses a result, defined void"
        elif s[0] == "?" and d[0] == "?" and not s.startswith("?F_"):   # F_: address in tools/globals.py
            why = "not understood"
        if why:
            bad.append("%08x %s\n    %s  [%s]\n    %s  [%s]" % (a, why, undecorate(s), x[1], undecorate(d), os.path.basename(m.notes[a][2])))
        else:
            seen.add(s)
            pairs.append((s, d))
    objects(out, pairs)
    print("%d names joined, %d declarations to fix" % (len(pairs), len(set(bad))))
    print("\n".join(sorted(set(bad))))


if __name__ == "__main__":
    main()
