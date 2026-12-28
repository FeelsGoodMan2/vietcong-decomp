"""Compile every unfinished function with other compiler flags and report where that helps.

Code from another library inside a DLL (GameSpy, Speex, mpilib in logs.dll) was built with other
flags and can never match with ours, however the source is written. Nothing in build/ or src/ changes.

Usage: .venv/Scripts/python tools/flagtest.py <module> [--jobs 6]
Prints per flag set: stubs that become equal, matched functions that stay equal, and the stubs whose
instructions get clearly closer.
"""
import argparse
import collections
import csv
import multiprocessing as mp
import os
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
import compare as C  # noqa: E402
from pe import PE  # noqa: E402
from permute import BIN, VC  # noqa: E402

BASE = {"game": "/O2 /G6 /GX /Ob2", "logs": "/O2 /G6 /GX"}
SETS = {
    "game": {"no G6": "/O2 /GX /Ob2", "G5": "/O2 /G5 /GX /Ob2", "Ob1": "/O2 /G6 /GX /Ob1", "Ob1 no G6": "/O2 /GX /Ob1",
             "no GX": "/O2 /G6 /Ob2", "Op": "/O2 /Op /G6 /GX /Ob2", "Oy-": "/O2 /Oy- /G6 /GX /Ob2",
             "O1": "/O1 /G6 /GX /Ob2", "Oa": "/O2 /Oa /G6 /GX /Ob2", "Ow": "/O2 /Ow /G6 /GX /Ob2",
             "Oi-": "/O2 /Oi- /G6 /GX /Ob2", "GR": "/O2 /GR /G6 /GX /Ob2", "Od": "/Od /GX"},
}
SETS["logs"] = {k: v.replace(" /Ob2", "") for k, v in SETS["game"].items() if not k.startswith("Ob1")}
SETS["logs"]["Ob2"] = "/O2 /G6 /GX /Ob2"
SETS["logs"]["Ob2 no G6"] = "/O2 /GX /Ob2"


MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def lines(code, masked):
    code = bytearray(code)
    for i in masked:
        if 0 <= i < len(code):
            code[i] = 0
    out = [m if m[0] == "j" else m + " " + o for _, _, m, o in MD.disasm_lite(bytes(code), 0)]
    while out and out[-1].startswith("nop"):
        out.pop()
    return out

def run(job):
    """{address: similarity, 1.0 = equal bytes}"""
    mod, path, label, flags, tmp, todo, size = job
    pe = PE(os.path.join(C.ROOT, "orig", C.MODULE_FILES[mod]))
    env = dict(os.environ, PATH=BIN + ";" + os.environ["PATH"])
    obj = os.path.join(tmp, "%s_%s.obj" % (os.path.basename(path), label.replace(" ", "_")))
    e = dict(env, INCLUDE=os.path.join(C.ROOT, "include") + ";" + os.path.dirname(path) + ";" + VC + r"\INCLUDE")
    subprocess.run([os.path.join(BIN, "cl.exe"), "/nologo", "/c", "/MT", "/W0", "/DWIN32", "/DNDEBUG", "/D_WINDOWS",
                    *flags.split(), "/Fo" + obj, path], env=e, capture_output=True)
    if not os.path.exists(obj):
        return label, {}
    o, res = C.Obj(obj), {}
    for kind, addr, name in todo:
        for _, code, relocs in o.functions(C.mangled_prefixes(name)):
            masked = {off + k for off, _ in relocs for k in range(4)}
            orig = pe.read(addr - pe.image_base, len(code)) or b""
            if len(orig) == len(code) and all(i in masked or code[i] == orig[i] for i in range(len(code))):
                r = 1.0
            elif kind != "STUB":
                r = 0.0
            else:
                want = lines(pe.read(addr - pe.image_base, size.get(addr, len(code))), masked if len(orig) == len(code) else ())
                # addresses differ through relocations: compare without them
                clean = [[x if "0x10" not in x and "[0]" not in x else x.split(" ")[0] for x in q]
                         for q in (want, lines(code, masked))]
                p, q = (collections.Counter(zip(x, x[1:])) for x in clean)  # pairs of neighbours: fast, order counts
                r = min(0.999, 2 * sum((p & q).values()) / max(1, sum(p.values()) + sum(q.values())))
            res[addr] = max(res.get(addr, 0), r)
    os.remove(obj)
    return label, res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args()
    size = {int(r["address"], 16): int(r["size"]) for r in
            csv.DictReader(open(os.path.join(C.ROOT, "data", a.module, "functions.csv")))}
    files = collections.defaultdict(list)
    for kind, addr, name, path, _ in C.annotations(a.module):
        files[path].append((kind, addr, name))
    files = {p: v for p, v in files.items() if any(k == "STUB" for k, _, _ in v)}
    sets = {"base": BASE[a.module], **SETS[a.module]}
    got = collections.defaultdict(dict)
    with tempfile.TemporaryDirectory() as tmp, mp.Pool(a.jobs) as pool:
        jobs = [(a.module, p, l, f, tmp, files[p], size) for p in files for l, f in sets.items()]
        for l, res in pool.imap_unordered(run, jobs, chunksize=4):
            got[l].update(res)
    info = {addr: (kind, name, os.path.basename(p)) for p, v in files.items() for kind, addr, name in v}
    base = got["base"]
    for l in sets:
        g = got[l]
        new = [x for x in g if g[x] == 1 and info[x][0] == "STUB" and base.get(x, 0) < 1]
        keep = sum(g[x] == 1 for x in g if info[x][0] != "STUB")
        better = sorted((x for x in g if info[x][0] == "STUB" and g[x] < 1 and g[x] > base.get(x, 0) + 0.04),
                        key=lambda x: base.get(x, 0) - g[x])
        print("== %-10s new matches %d, matched kept %d of %d, closer %d" % (l, len(new), keep, sum(i[0] != "STUB" for i in info.values()), len(better)))
        for x in new:
            print("   MATCH 0x%08x %s (%s)" % (x, info[x][1], info[x][2]))
        for x in better[:6] if l != "base" else ():
            print("   closer 0x%08x %.2f -> %.2f %s (%s)" % (x, base.get(x, 0), g[x], info[x][1], info[x][2]))


if __name__ == "__main__":
    main()
