"""Finds calls that the linker joined to the wrong function: files use one name for two functions of the original.

Usage: .venv/Scripts/python tools/checklink.py game build/link/game/game.dll build/link/game/game.map

For each written function, the functions it calls in the linked DLL are compared with the ones the original calls.
A call is reported when the original function never calls (or takes the address of) that target. Exit code 1 if any.
"""
import bisect
import collections
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from compare import ROOT  # noqa: E402
from emulink import Module  # noqa: E402
from linkdata import Obj  # noqa: E402
from pe import PE  # noqa: E402


def main():
    mod, dll, mapfile = sys.argv[1:4]
    m, ours = Module(mod), PE(dll)
    orig, base = m.pe, m.base
    objs = {m.stem(p): Obj(p) for p in glob.glob(os.path.join(ROOT, "build", mod, "*.obj"))}
    linked = {}                                     # (symbol, stem) -> address in our DLL
    for line in open(mapfile, errors="replace"):
        x = re.match(r"\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) .*?(\S+)\.obj$", line.rstrip())
        if x:
            linked[x[1], x[3].lower()] = int(x[2], 16)
    where, home = {}, {}                            # our address <-> original address
    for a, s in m.symbol.items():
        q = linked.get((s, m.stem(m.notes[a][2])))
        if q:
            home.setdefault(q, []).append(a)        # the linker keeps one of several equal functions
            where[a] = q
    starts = sorted(m.size)
    text = orig.read(m.text[0] - base, m.text[1] - m.text[0])
    jumps = {}                                      # a thunk is as good as its target

    def final(t):
        if t not in jumps:
            i = t - m.text[0]
            jumps[t] = t + 5 + struct.unpack_from("<i", text, i + 1)[0] if 0 <= i < len(text) - 5 and text[i] == 0xE9 else t
        return jumps[t]

    def body(t):
        """Code of a function without calls: the linker may take any of several equal ones"""
        c = orig.read(t - base, m.size.get(t, 0)) or b""
        return None if b"\xe8" in c else c.rstrip(b"\x90\xcc") or None
    bad, calls = collections.OrderedDict(), 0
    for a, q in sorted(where.items()):
        o = objs[m.stem(m.notes[a][2])]
        hit = next(((v, s) for _, n, v, s, _, _ in o.syms if n == m.symbol[a] and s > 0), None)
        if not hit:
            continue
        # up to the next known function: pieces split off by the tools still belong to this one
        i = bisect.bisect_right(starts, a)
        end = max(m.size.get(a, 0), min(starts[i] - a, 0x20000) if i < len(starts) else 0)
        code = text[a - m.text[0]:a - m.text[0] + end]
        want = set()
        for k in range(len(code) - 3):
            w = struct.unpack_from("<I", code, k)[0]
            for t in (w, (a + k + 4 + w) & 0xffffffff):
                if m.text[0] <= t < m.text[1]:
                    want |= {t, final(t)}
        for off, i, t in o.content(*hit)[1]:
            raw = ours.read(q + off - ours.image_base, 4)
            if not raw or t not in (6, 0x14):
                continue
            w = struct.unpack("<I", raw)[0]
            targets = home.get(w if t == 6 else (q + off + 4 + w) & 0xffffffff, [])
            if not targets or a in targets:
                continue
            target = targets[0]
            calls += 1
            if any(x in want or final(x) in want for x in targets) or body(target) and body(target) in {body(x) for x in want}:
                continue
            # where the code in front is the same, the original's own operand tells which one is right
            k = text[a - m.text[0] + off - 5:a - m.text[0] + off + 4]
            mine = ours.read(q + off - 5 - ours.image_base, 5)
            right = None
            if k[4:5] == mine[4:]:
                w = struct.unpack_from("<I", k, 5)[0]
                right = final(w if t == 6 else (a + off + 4 + w) & 0xffffffff)
            bad.setdefault((a, target, o.byindex[i]), right if right in m.notes else None)
    for (a, t, s), right in bad.items():
        good = "0x%08x %s" % (right, m.notes[right][1]) if right else "?"
        print("%s 0x%08x %s: %s goes to 0x%08x %s, original %s" % (m.stem(m.notes[a][2]), a, m.notes[a][1], s, t, m.notes[t][1], good))
    print("%d functions linked, %d calls checked, %d wrong" % (len(where), calls, len(bad)))
    return len(bad) > 0


if __name__ == "__main__":
    sys.exit(main())
