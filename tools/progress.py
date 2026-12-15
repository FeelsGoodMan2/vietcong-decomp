"""Compute decompilation progress and update README.md / docs/PROGRESS.md.

Source files mark functions with reccmp-style annotations placed directly
above the definition:

    // FUNCTION: PDCS 0x10001030      decompiled, expected to match
    // STUB: PDCS 0x10001290          placeholder / work in progress

Totals come from data/<module>/functions.csv. Functions of kind "lib"
(statically linked CRT) are excluded from the game-code totals.
If data/<module>/reccmp.json exists (output of reccmp --json), functions
reported with 100 % match are counted as "matching".

Usage: python tools/progress.py [--check]
"""
import csv
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODULES = ["pdcs", "pd3d8", "logs", "game", "launcher"]
ANNOT = re.compile(r"//\s*(FUNCTION|STUB):\s*(\w+)\s+(0x[0-9a-fA-F]+)")
BEGIN, END = "<!-- PROGRESS:BEGIN -->", "<!-- PROGRESS:END -->"


def load_functions(mod):
    path = os.path.join(ROOT, "data", mod, "functions.csv")
    with open(path, newline="") as f:
        return {int(r["address"], 16): r for r in csv.DictReader(f)}


def scan_sources():
    found = {}  # (module, addr) -> kind
    for d, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if not fn.endswith((".c", ".cpp", ".h", ".hpp")):
                continue
            with open(os.path.join(d, fn), encoding="utf-8", errors="replace") as f:
                for m in ANNOT.finditer(f.read()):
                    found[(m.group(2).lower(), int(m.group(3), 16))] = m.group(1)
    return found


def load_matching(mod):
    path = os.path.join(ROOT, "data", mod, "reccmp.json")
    if not os.path.exists(path):
        return None
    with open(path) as f:
        rep = json.load(f)
    out = set()
    for e in rep.get("data", []):
        if e.get("matching", 0) >= 1.0:
            out.add(int(str(e["address"]), 16))
    return out


def bar(pct, width=20):
    n = round(pct / 100 * width)
    return "█" * n + "░" * (width - n)


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    annots = scan_sources()
    rows = []
    tot = dict(funcs=0, bytes=0, done=0, done_bytes=0, stub=0)
    for mod in MODULES:
        funcs = load_functions(mod)
        game = {a: r for a, r in funcs.items() if r["kind"] != "lib"}
        nbytes = sum(int(r["size"]) for r in game.values())
        done = [a for a in game if annots.get((mod, a)) == "FUNCTION"]
        stub = [a for a in game if annots.get((mod, a)) == "STUB"]
        done_bytes = sum(int(game[a]["size"]) for a in done)
        matching = load_matching(mod)
        match_txt = "–" if matching is None else str(len(matching & set(game)))
        pct = 100 * done_bytes / nbytes if nbytes else 0
        rows.append(f"| `{mod}` | {len(game)} | {nbytes:,} | {len(done)} | {len(stub)} | {match_txt} "
                    f"| {pct:.2f} % `{bar(pct)}` |")
        tot["funcs"] += len(game)
        tot["bytes"] += nbytes
        tot["done"] += len(done)
        tot["done_bytes"] += done_bytes
        tot["stub"] += len(stub)
    pct = 100 * tot["done_bytes"] / tot["bytes"]
    table = "\n".join([
        "| Modul | Funkce | Bajtů kódu | Hotovo | Rozpracováno (STUB) | 100% match (reccmp) | Progress (bajty) |",
        "|---|---:|---:|---:|---:|---:|---|",
        *rows,
        f"| **Celkem** | **{tot['funcs']}** | **{tot['bytes']:,}** | **{tot['done']}** | **{tot['stub']}** | | "
        f"**{pct:.2f} %** `{bar(pct)}` |",
        "",
        "_Počítá se jen kód hry, staticky linkovaná CRT (LIBC) je vynechaná. "
        "Generováno `python tools/progress.py`._",
    ])

    changed = False
    readme = os.path.join(ROOT, "README.md")
    with open(readme, encoding="utf-8") as f:
        text = f.read()
    new = re.sub(re.escape(BEGIN) + ".*?" + re.escape(END), BEGIN + "\n" + table + "\n" + END, text, flags=re.S)
    if new != text:
        changed = True
        if "--check" not in sys.argv:
            with open(readme, "w", encoding="utf-8", newline="\n") as f:
                f.write(new)
    print(table)
    if "--check" in sys.argv and changed:
        sys.exit("README progress table is out of date: run python tools/progress.py")


if __name__ == "__main__":
    main()
