"""Turns the linker's list of unresolved and duplicate symbols into a work list, by original address.

Usage: .venv/Scripts/python tools/linklist.py logs build/link/trial/link.txt > build/link/trial/worklist.txt
Every unresolved symbol is looked up in the original (tools/emulink.py) and sorted into: global never defined,
global declared with several types, written function declared with another signature, function not written yet,
library function, import, unknown.
"""
import collections
import csv
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import ROOT  # noqa: E402
from emulink import IMPORT, Module  # noqa: E402


def main():
    mod, log = sys.argv[1:3]
    m = Module(mod)
    paths = {os.path.splitext(os.path.basename(p))[0].lower(): p for p in glob.glob(os.path.join(ROOT, "src", mod, "**", "*.c*"), recursive=True)}
    kind = {int(r["address"], 16): r["kind"] for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv")))}
    users, shown, twice = collections.defaultdict(set), {}, []
    for line in open(log, errors="replace"):
        x = re.match(r"(\S+?)\.obj : error LNK2001: unresolved external symbol (.*)", line)
        if x:
            sym = re.search(r"\((\S+)\)$", x[2])
            sym = sym[1] if sym else x[2].strip()
            users[sym].add(x[1].lower())
            shown[sym] = re.sub(r'^"|" \(\S+\)$', "", x[2])
        elif "LNK2005" in line:
            twice.append(re.sub(r"^(\S+) : error LNK2005: ", r"\1: ", line.strip()))
    where = collections.defaultdict(list)
    for sym, objs in users.items():
        a = None
        g = re.match(r"_?\??g_([0-9a-f]{8})(?:@|$)", sym)
        if g:
            a = int(g[1], 16)
        for o in sorted(objs):
            if a is None and o in paths:
                a = m.resolve(sym, paths[o])
        where[a, bool(g)].append(sym)
    groups = collections.defaultdict(list)
    for (a, g), syms in where.items():
        if a is None:
            for s in syms:
                groups["unknown address"].append((s, [s]))
        elif g or (a not in kind and a < IMPORT):
            groups["global with several types" if len(syms) > 1 else "global never defined"].append((a, syms))
        elif a >= IMPORT or a in m.iat:
            groups["import"].append((a, syms))
        elif a in m.notes:
            groups["written, but declared differently by the caller"].append((a, syms))
        elif kind.get(a) in ("lib", "orphan", "data", "gen"):
            groups["library function"].append((a, syms))
        else:
            groups["not written yet"].append((a, syms))
    print("%d unresolved symbols, %d duplicates" % (len(users), len(twice)))
    for k in sorted(groups):
        print("  %-50s %5d addresses, %5d symbols" % (k, len(groups[k]), sum(len(s) for _, s in groups[k])))
    for t in twice:
        print("duplicate:", t)
    for k in sorted(groups):
        print("\n==", k)
        for a, syms in sorted(groups[k], key=lambda x: str(x[0]) if isinstance(x[0], str) else "%08x" % x[0]):
            note = m.notes.get(a)
            print(("%08x" % a if isinstance(a, int) else "?"), "  defined: %s in %s" % (m.symbol.get(a, note[1]), os.path.basename(note[2])) if note else "")
            for s in sorted(syms):
                print("    %s   [%s]" % (shown[s], " ".join(sorted(users[s])[:6]) + (" +%d" % (len(users[s]) - 6) if len(users[s]) > 6 else "")))


main()
