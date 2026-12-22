"""Fill in the names of statically linked CRT functions in data/<module>/functions.csv.

A function that matches byte for byte calls the CRT at known places: the symbol in our .obj gives the
name, the original's call gives the address. Needs an up-to-date build.

Usage: .venv/Scripts/python tools/name_crt.py <module>
"""
import collections
import csv
import glob
import io
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from checkrefs import RefObj  # noqa: E402
from compare import MODULE_FILES, ROOT, annotations, mangled_prefixes  # noqa: E402
from pe import PE  # noqa: E402

mod = sys.argv[1]
pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
path = os.path.join(ROOT, "data", mod, "functions.csv")
rows = list(csv.DictReader(open(path, newline="")))
lib = {int(r["address"], 16): r for r in rows if r["kind"] == "lib"}
objs = {os.path.splitext(os.path.basename(p))[0].lower(): RefObj(p) for p in glob.glob(os.path.join(ROOT, "build", mod, "*.obj"))}
votes = collections.defaultdict(collections.Counter)
for _, addr, name, src, _ in annotations(mod):
    o = objs.get(os.path.splitext(os.path.basename(src))[0].lower())
    pre = mangled_prefixes(name)
    for n, value, sec, typ in o.symbols if o else []:
        if sec <= 0 or not typ & 0x20 or not any(n.startswith(p) for p in pre):
            continue
        s = o.sections[sec - 1]
        code = o.data[s["ptr"] + value:s["ptr"] + s["size"]]
        refs = list(o.refs(sec, value))
        mask = {off + j for off, *_ in refs for j in range(4)}
        orig = pe.read(addr - pe.image_base, len(code)) or b""
        if len(orig) != len(code) or any(i not in mask and code[i] != orig[i] for i in range(len(code))):
            continue
        for off, rtype, _, sym in refs:
            if rtype == 0x14 and sym[2] == 0:
                target = (addr + off + 4 + struct.unpack_from("<i", orig, off)[0]) & 0xffffffff
                if target in lib:
                    votes[target][sym[0]] += 1
for a, c in sorted(votes.items()):
    if len(c) > 1:
        print(f"{a:08x} ambiguous: {dict(c)}")
    if not lib[a]["name"]:
        plain = [n for n, _ in c.most_common() if n.startswith("_") and not n.startswith("_GUI_")]
        if plain:  # skip names made up in src/ (they are C++ or GUI_*)
            lib[a]["name"] = plain[0]
out = io.StringIO()
w = csv.DictWriter(out, rows[0].keys(), lineterminator="\n")
w.writeheader()
w.writerows(rows)
with open(path, "w", newline="") as f:
    f.write(out.getvalue())
print(len(votes), "CRT functions named")
