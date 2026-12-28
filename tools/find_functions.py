"""Build an initial function list for an original binary.

Uses dumpbin's linear disassembly plus PE metadata (exports, entry point,
relocations) to find function start addresses, then writes
data/<module>/functions.csv with: address,size,name,kind

kind = export | code (found via call / pointer) | orphan (code after padding
that nothing obviously references) | lib (statically linked CRT, best guess).
Afterwards run tools/markkinds.py, which adds the kinds data and gen.

Usage: python tools/find_functions.py <module> [orig/<file>]
"""
import csv
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from pe import PE  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODULES = {
    "pdcs": "pdcs.dll",
    "pd3d8": "pd3d8.dll",
    "logs": "logs.dll",
    "game": "game.dll",
    "launcher": "vietcong_old.exe",
    "vcded": "vcded.exe",
}

LINE = re.compile(r"^\s+([0-9A-F]{8}):\s+(\S+)\s*(.*)$")
HEX = re.compile(r"\b([0-9A-F]{8})h?\b")


def find_dumpbin():
    if os.environ.get("DUMPBIN"):
        return os.environ["DUMPBIN"]
    pats = [r"C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x86\dumpbin.exe",
            r"C:\Program Files (x86)\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx86\x86\dumpbin.exe"]
    for p in pats:
        hits = sorted(glob.glob(p))
        if hits:
            return hits[-1]
    sys.exit("dumpbin.exe not found; set DUMPBIN env var")


def disasm(path):
    out = subprocess.run([find_dumpbin(), "/nologo", "/disasm:nobytes", path],
                         capture_output=True, text=True, errors="replace").stdout
    insns = []
    for line in out.splitlines():
        m = LINE.match(line)
        if m:
            insns.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return insns


def main():
    mod = sys.argv[1]
    path = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "orig", MODULES[mod])
    pe = PE(path)
    base = pe.image_base
    # only the real .text section (vietcong.exe also has copy-protection code sections)
    text = [s for s in pe.sections if s.name == ".text"] or [s for s in pe.sections if s.is_code]
    lo = base + min(s.va for s in text)
    hi = base + max(s.va + s.vsize for s in text)
    in_text = lambda a: lo <= a < hi  # noqa: E731

    insns = disasm(path)
    addrs = [a for a, _, _ in insns]
    insn_set = set(addrs)

    names = {}
    starts = {}  # addr -> kind
    for rva, name in pe.exports():
        names[base + rva] = name
        starts[base + rva] = "export"
    entry = base + pe.entry_rva
    starts.setdefault(entry, "code")
    names.setdefault(entry, "_DllMainCRTStartup" if path.lower().endswith(".dll") else "entry")

    # direct calls and pointer-taking instructions (push/mov imm32 of a code address)
    for a, mn, ops in insns:
        if mn == "call":
            m = HEX.search(ops)
            if m and "ptr" not in ops:
                t = int(m.group(1), 16)
                if in_text(t):
                    starts.setdefault(t, "code")
        elif mn in ("push", "mov", "lea") and "ptr" not in ops.split(",")[-1]:
            for m in HEX.finditer(ops):
                t = int(m.group(1), 16)
                if in_text(t) and t in insn_set:
                    starts.setdefault(t, "code")

    # pointers to code stored in data sections (vtables, callback tables)
    data = pe.data
    for r in pe.relocs():
        sec = pe.section_of(r)
        if sec is None or sec.is_code:
            continue
        t = pe.u32(r)
        if in_text(t) and t in insn_set:
            starts.setdefault(t, "code")

    # orphans: first instruction after nop/int3 padding following a ret/jmp
    pad = {"nop", "int3"}
    for i in range(1, len(insns) - 1):
        a, mn, ops = insns[i]
        if mn in pad and insns[i + 1][1] not in pad and insns[i - 1][1] in pad | {"ret", "jmp"}:
            t = insns[i + 1][0]
            starts.setdefault(t, "orphan")

    order = sorted(s for s in starts if in_text(s))
    # function size: up to next start, minus trailing padding
    idx = {a: i for i, a in enumerate(addrs)}
    rows = []
    for k, a in enumerate(order):
        end = order[k + 1] if k + 1 < len(order) else hi
        # trim padding
        j = idx.get(end, len(insns)) - 1 if end in idx else None
        if j is not None:
            while j >= 0 and insns[j][1] in pad and insns[j][0] > a:
                end = insns[j][0]
                j -= 1
        rows.append([a, end - a, names.get(a, ""), starts[a]])

    # crude CRT detection: VC6 links LIBC objects after the game's objects and
    # the entry point lives in the CRT. Game code (/O2 + linker padding) is
    # 16-byte aligned with nop padding, while LIBC functions are packed back to
    # back. So walk back from the entry point while functions are contiguous:
    # that run, plus everything after the entry point, is marked "lib".
    # Refine later with Ghidra FID / signature matching.
    k = next((i for i, r in enumerate(rows) if r[0] == entry), None)
    if k is not None:
        while k > 0 and rows[k - 1][0] + rows[k - 1][1] == rows[k][0]:
            k -= 1
        for r in rows[k:]:
            if r[3] != "export":
                r[3] = "lib"

    outdir = os.path.join(ROOT, "data", mod)
    os.makedirs(outdir, exist_ok=True)
    with open(os.path.join(outdir, "functions.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "size", "name", "kind"])
        for a, size, name, kind in rows:
            w.writerow([f"0x{a:08x}", size, name, kind])
    counts = {}
    for r in rows:
        counts[r[3]] = counts.get(r[3], 0) + 1
    print(f"{mod}: {len(rows)} functions {counts}, text {hi - lo:#x} bytes")


if __name__ == "__main__":
    main()
