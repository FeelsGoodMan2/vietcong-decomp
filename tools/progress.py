"""Compute decompilation progress and draw the README progress images.

Source files mark functions with reccmp-style annotations placed directly
above the definition:

    // FUNCTION: PDCS 0x10001030      decompiled, expected to match
    // STUB: PDCS 0x10001290          placeholder / work in progress

Totals come from data/<module>/functions.csv. Functions of kind "lib"
(statically linked CRT), "data" (jump tables) and "gen" (made by the compiler,
see tools/markkinds.py) are excluded from the game-code totals.
Match results come from data/<module>/compare.csv (tools/compare.py --write).

Writes docs/progress-summary.svg (summary card) and docs/progress.svg
(code map, modules, work in progress).

Usage: python tools/progress.py [--check]
  --check  fail if the images are out of date (used by CI)
"""
import csv
import os
import re
import sys
from html import escape

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODULES = [  # (key, file, description)
    ("pdcs", "pdcs.dll", "Faked I3D driver"),
    ("pd3d8", "pd3d8.dll", "Direct3D 8 renderer"),
    ("logs", "logs.dll", "Engine"),
    ("game", "game.dll", "Game logic & editor"),
    ("launcher", "vietcong_old.exe", "Launcher"),
]
ANNOT = re.compile(r"//\s*(FUNCTION|STUB):\s*(\w+)\s+(0x[0-9a-fA-F]+)")
CHUNK = 2048  # bytes of consecutive game code per square in the code map

# GitHub dark palette
BG, BORDER, PANEL = "#0d1117", "#30363d", "#161b22"
TEXT, MUTED, EMPTY = "#e6edf3", "#8b949e", "#262c36"
GREEN, ORANGE = "#3fb950", "#d29922"
FONT = "-apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif"
MONO = "ui-monospace,SFMono-Regular,Consolas,'Liberation Mono',monospace"


# ---------------------------------------------------------------- data
def load_functions(mod):
    with open(os.path.join(ROOT, "data", mod, "functions.csv"), newline="") as f:
        return {int(r["address"], 16): r for r in csv.DictReader(f)}


def load_compare(mod):
    path = os.path.join(ROOT, "data", mod, "compare.csv")
    if not os.path.exists(path):
        return {}
    with open(path, newline="") as f:
        return {int(r["address"], 16): (r["name"], float(r["match"])) for r in csv.DictReader(f)}


def scan_sources():
    found = {}  # (module, addr) -> FUNCTION | STUB
    for d, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if fn.endswith((".c", ".cpp", ".h", ".hpp")):
                with open(os.path.join(d, fn), encoding="utf-8", errors="replace") as f:
                    for m in ANNOT.finditer(f.read()):
                        found[(m.group(2).lower(), int(m.group(3), 16))] = m.group(1)
    return found


def collect():
    annots = scan_sources()
    mods = []
    for key, fname, desc in MODULES:
        funcs = load_functions(key)
        cmp_ = load_compare(key)
        fl = []
        for a in sorted(funcs):
            r = funcs[a]
            if r["kind"] in ("lib", "data", "gen"):
                continue
            kind = annots.get((key, a))
            name, pct = cmp_.get(a, (r["name"], None))
            fl.append(dict(addr=a, size=int(r["size"]), name=name or f"FUN_{a:08x}",
                           done=kind is not None, match=kind == "FUNCTION" and pct == 100.0, pct=pct))
        mods.append(dict(key=key, file=fname, desc=desc, funcs=fl))
    return mods


def stats(funcs):
    s = dict(n=len(funcs), bytes=sum(f["size"] for f in funcs))
    done = [f for f in funcs if f["done"]]
    match = [f for f in funcs if f["match"]]
    s.update(done=len(done), done_bytes=sum(f["size"] for f in done),
             match=len(match), match_bytes=sum(f["size"] for f in match))
    measured = [f["pct"] for f in done if f["pct"] is not None]
    s["avg"] = sum(measured) / len(measured) if measured else None
    return s


def pct(a, b):
    return 100 * a / b if b else 0.0


# ---------------------------------------------------------------- svg helpers
def text(x, y, s, size=12, fill=TEXT, anchor="start", weight="normal", font=FONT):
    return (f'<text x="{x}" y="{y}" font-family="{font}" font-size="{size}" fill="{fill}" '
            f'text-anchor="{anchor}" font-weight="{weight}">{escape(s)}</text>')


def rect(x, y, w, h, fill, r=0):
    return f'<rect x="{x}" y="{y}" width="{w:.1f}" height="{h}" rx="{r}" fill="{fill}"/>'


def bar(x, y, w, h, green, orange):
    """Rounded progress bar: green fraction, then orange fraction (0..1)."""
    out = [rect(x, y, w, h, EMPTY, h / 2)]
    if green + orange > 0:
        out.append(rect(x, y, max(w * (green + orange), h), h, ORANGE, h / 2))
    if green > 0:
        out.append(rect(x, y, max(w * green, h), h, GREEN, h / 2))
    return "".join(out)


def svg(w, h, body):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">'
            f'{rect(0.5, 0.5, w - 1, h - 1, BG, 6)}'
            f'<rect x="0.5" y="0.5" width="{w - 1}" height="{h - 1}" rx="6" fill="none" stroke="{BORDER}"/>'
            + "".join(body) + "</svg>\n")


# ---------------------------------------------------------------- images
def summary_svg(mods):
    allf = [f for m in mods for f in m["funcs"]]
    s = stats(allf)
    complete = sum(1 for m in mods if all(f["match"] for f in m["funcs"]))
    w, h = 460, 260
    b = [text(22, 38, "Vietcong 1.60", 19, weight="600"),
         text(w - 22, 38, f"{pct(s['match_bytes'], s['bytes']):.2f}%", 19, anchor="end", weight="600"),
         bar(22, 54, w - 44, 8, s["match_bytes"] / s["bytes"],
             (s["done_bytes"] - s["match_bytes"]) / s["bytes"])]
    rows = [
        ("Decompiled", f"{pct(s['done_bytes'], s['bytes']):.2f}% ({s['done']:,} / {s['n']:,} fn)"),
        ("Matching functions", f"{s['match']:,} / {s['n']:,}"),
        ("Functions left to match", f"{s['n'] - s['match']:,}"),
        ("Accuracy, exact (by bytes)", f"{pct(s['match_bytes'], s['done_bytes']):.2f}%"),
        ("Accuracy, average (per function)", "–" if s["avg"] is None else f"{s['avg']:.2f}%"),
        ("Modules complete", f"{complete} / {len(mods)}"),
    ]
    for i, (k, v) in enumerate(rows):
        y = 96 + 24 * i
        b += [text(22, y, k, 13, MUTED), text(w - 22, y, v, 13, anchor="end")]
    b.append(text(22, h - 14, "matching code bytes of game code (CRT excluded)", 10, MUTED))
    return svg(w, h, b)


def chunks(funcs):
    """Group consecutive functions into ~CHUNK-byte squares; yield status."""
    cur, size = [], 0
    for f in funcs:
        cur.append(f)
        size += f["size"]
        if size >= CHUNK:
            yield cur
            cur, size = [], 0
    if cur:
        yield cur


def chunk_color(c):
    if all(f["match"] for f in c):
        return GREEN
    if any(f["done"] for f in c):
        return ORANGE
    return EMPTY


def detail_svg(mods):
    w = 820
    label_w, grid_x = 170, 196
    sq, gap = 8, 2
    per_row = (w - grid_x - 22) // (sq + gap)
    b = []
    y = 34
    # --- code map
    counts = {GREEN: 0, ORANGE: 0, EMPTY: 0}
    rows = []
    for m in mods:
        cs = [chunk_color(c) for c in chunks(m["funcs"])]
        for c in cs:
            counts[c] += 1
        rows.append((m, cs))
    b.append(text(22, y, "Code map", 15, weight="600"))
    legend = [(GREEN, f"complete {counts[GREEN]}"), (ORANGE, f"in progress {counts[ORANGE]}"),
              (EMPTY, f"not started {counts[EMPTY]}")]
    lx = w - 22
    for color, label in reversed(legend):
        lx -= 7 * len(label)
        b += [rect(lx - 12, y - 8, 8, 8, color, 1), text(lx, y, label, 11, MUTED)]
        lx -= 24
    y += 18
    for m, cs in rows:
        b.append(text(22, y + 8, f"{m['file']}", 11, MUTED))
        for i, c in enumerate(cs):
            r, col = divmod(i, per_row)
            b.append(rect(grid_x + col * (sq + gap), y + r * (sq + gap), sq, sq, c, 1))
        y += ((len(cs) - 1) // per_row + 1) * (sq + gap) + 10
    b.append(text(22, y + 4, f"Each square is ~{CHUNK // 1024} KB of consecutive game code in address order "
                             f"(≈ link order).", 10, MUTED))
    # --- modules
    y += 34
    b += [text(22, y, "Modules", 15, weight="600"),
          text(w - 22, y, "matching / decompiled, by code bytes", 10, MUTED, "end")]
    bar_x, bar_w = 430, 300
    for m in mods:
        y += 24
        s = stats(m["funcs"])
        b += [text(22, y, m["file"], 13), text(150, y, m["desc"], 11, MUTED),
              text(bar_x - 14, y, f"{s['match']:,} of {s['n']:,} fn · {s['n'] - s['match']:,} left", 11, MUTED, "end"),
              bar(bar_x, y - 8, bar_w, 8, s["match_bytes"] / s["bytes"],
                  (s["done_bytes"] - s["match_bytes"]) / s["bytes"]),
              text(w - 22, y, f"{pct(s['match_bytes'], s['bytes']):.1f}%", 12, anchor="end", font=MONO)]
    # --- in progress
    y += 40
    b.append(text(22, y, "In progress", 15, weight="600"))
    wip = sorted(((m, f) for m in mods for f in m["funcs"] if f["done"] and not f["match"]),
                 key=lambda mf: -(mf[1]["pct"] or 0))
    if not wip:
        y += 24
        b.append(text(22, y, "Nothing – every decompiled function matches byte for byte.", 12, MUTED))
    for m, f in wip[:12]:
        y += 22
        p = f["pct"]
        b += [text(22, y, m["key"], 11, MUTED, font=MONO), text(90, y, f"0x{f['addr']:08x}", 11, MUTED, font=MONO),
              text(180, y, f["name"][:40], 12),
              bar(bar_x, y - 8, bar_w, 8, 0, (p or 0) / 100),
              text(w - 22, y, "not built" if p is None else f"{p:.1f}%", 12, anchor="end", font=MONO)]
    if len(wip) > 12:
        y += 22
        b.append(text(22, y, f"… and {len(wip) - 12} more", 11, MUTED))
    return svg(w, y + 26, b)


# ---------------------------------------------------------------- main
def main():
    sys.stdout.reconfigure(encoding="utf-8")
    mods = collect()
    outputs = {
        os.path.join(ROOT, "docs", "progress-summary.svg"): summary_svg(mods),
        os.path.join(ROOT, "docs", "progress.svg"): detail_svg(mods),
    }
    stale = []
    for path, content in outputs.items():
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != content:
            stale.append(os.path.relpath(path, ROOT))
            if "--check" not in sys.argv:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(content)
    for m in mods:
        s = stats(m["funcs"])
        print(f"{m['key']:9} {s['match']:5} / {s['done']:5} / {s['n']:5} fn   "
              f"{pct(s['match_bytes'], s['bytes']):6.2f} % matching bytes")
    if "--check" in sys.argv and stale:
        sys.exit("progress images are out of date (" + ", ".join(stale) + "): run python tools/progress.py")
    print("updated: " + (", ".join(stale) if stale else "nothing"))


if __name__ == "__main__":
    main()
