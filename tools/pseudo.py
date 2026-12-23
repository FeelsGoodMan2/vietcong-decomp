"""Prints Ghidra's pseudo-C of single functions: VC_MODULE=logs pseudo.py ADDR...

Reads build/ghidra/<module>.c; docs/SETUP.md (Analysis) says how to export it.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    path = os.path.join(ROOT, "build", "ghidra", os.environ.get("VC_MODULE", "game") + ".c")
    if not os.path.exists(path):
        sys.exit(f"{path} is missing, export it first (docs/SETUP.md, Analysis)")
    want = {int(a, 16) for a in sys.argv[1:]}
    if not want:
        sys.exit(__doc__)
    show = False
    found = set()
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = re.match(r"// ===== .* @ 0x([0-9a-f]+) size=\d+ =====", line)
            if m:
                addr = int(m[1], 16)
                show = addr in want
                found.add(addr)
            if show and line.strip():
                sys.stdout.write(line)
    for a in sorted(want - found):
        print(f"0x{a:08x}: no function starts here in Ghidra")


main()
