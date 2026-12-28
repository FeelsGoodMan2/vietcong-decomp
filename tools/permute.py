"""Try source variants of one function and rank them against the original bytes.

Mark places inside the function (or its inline helpers) with whole-line markers:
  //P<  statements, one per line, or groups separated by a line `//-`   //P>   every order is tried
  //A<  variant 1   //|   variant 2 ...                                 //A>   one is chosen

Usage: .venv/Scripts/python tools/permute.py <file.cpp> <0xADDR> [max variants, default 200] [--apply]
Prints the best variants (score 0 = match). --apply writes a matching variant back and drops the markers.
Variants beyond the maximum are sampled at random (fixed seed). About 400 variants take 5 s.
"""
import concurrent.futures as cf
import difflib
import itertools
import math
import os
import random
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
import compare as C  # noqa: E402
from pe import PE  # noqa: E402

BIN = os.environ.get("VC6_BIN", r"G:\tools\vc6sp5-bin")
VC = os.environ.get("VC6_DIR", r"G:\tools\vc6\VC98")
MARK = r"(?m)^[ \t]*//(P<|P>|A<|A>)[^\n]*\n"


def isolate(text, addr):
    """Drop the bodies of the other annotated functions; returns (source, function name, module)."""
    parts = re.split(r"(?m)^(?=// (?:FUNCTION|STUB): \w+ 0x)", text)
    out, name, mod = [parts[0]], None, None
    for p in parts[1:]:
        m = re.match(r"// \w+: (\w+) (0x[0-9a-fA-F]+)", p)
        if int(m[2], 16) == addr:
            mod = m[1].lower()
            line = next(x for x in p.split("\n") if not x.startswith("//"))
            name = [n for n in C.DEFN.findall(line) if n not in C.NOT_NAMES][0]
            out.append(p)
        elif "\n{\n" not in p or "\n}\n" not in p:  # one-line definition: keep it
            out.append(p)
        else:
            i = p.index("\n}\n") + 3
            sig = p[p.index("\n") + 1:p.index("\n{")]
            out.append((sig + ";\n" if "::" not in sig else "") + p[i:])
    if not name:
        sys.exit("address not annotated in this file")
    return "".join(out), name, mod


def split(text):
    tok, seq, k = re.split(MARK, text), [], 0
    while k < len(tok):
        if tok[k] == "P<":
            body = tok[k + 1]
            seq.append(("P", re.split(r"(?m)^[ \t]*//-[^\n]*\n", body) if re.search(r"(?m)^[ \t]*//-", body)
                        else [x + "\n" for x in body.split("\n") if x.strip()]))
            k += 3
        elif tok[k] == "A<":
            seq.append(("A", re.split(r"(?m)^[ \t]*//\|[^\n]*\n", tok[k + 1])))
            k += 3
        else:
            seq.append(tok[k])
            k += 1
    return seq


def variants(seq, limit):
    """Lists of the chosen texts, one per marker."""
    marks = [x for x in seq if isinstance(x, tuple)]
    total = math.prod(math.factorial(len(c)) if k == "P" else len(c) for k, c in marks)
    print("variants:", total)
    if total <= limit:
        for ch in itertools.product(*[list(itertools.permutations(c)) if k == "P" else c for k, c in marks]):
            yield ["".join(v) if k == "P" else v for (k, _), v in zip(marks, ch)]
        return
    r, seen = random.Random(1), set()
    for _ in range(limit * 3):
        ch = ["".join(r.sample(c, len(c))) if k == "P" else r.choice(c) for k, c in marks]
        if tuple(ch) not in seen:
            seen.add(tuple(ch))
            yield ch
        if len(seen) >= limit:
            return


def build(seq, chosen):
    it = iter(chosen)
    return "".join(x if isinstance(x, str) else next(it) for x in seq)


def main():
    args = [a for a in sys.argv[1:] if a != "--apply"]
    path, addr, limit = args[0], int(args[1], 16), int(args[2]) if len(args) > 2 else 200
    original = open(path, encoding="utf-8").read()
    text, name, mod = isolate(original, addr)
    seq = split(text)
    pe = PE(os.path.join(C.ROOT, "orig", C.MODULE_FILES[mod]))
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(path))))
    env = dict(os.environ, PATH=BIN + ";" + os.environ["PATH"], INCLUDE=os.path.dirname(os.path.abspath(path)) + ";" + root + r"\include;" + VC + r"\INCLUDE")
    flags = "/nologo /c /MT /W3 /O2 /DWIN32 /DNDEBUG /D_WINDOWS".split() + ({"game": ["/GX", "/Ob2"], "logs": ["/GX"]}.get(mod, []))
    if "_gb_" not in os.path.basename(path):  # same rule as tools/build.ps1
        flags.append("/G6")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def lines(code, masked):
        code = bytearray(code)
        for i in masked:
            if i < len(code):
                code[i] = 0
        return [m if m[0] == "j" else m + " " + o for _, _, m, o in md.disasm_lite(bytes(code), 0)]

    def score(tmp, j, chosen):
        base = os.path.join(tmp, str(j))
        with open(base + ".cpp", "w", encoding="utf-8") as f:
            f.write(build(seq, chosen))
        r = subprocess.run([os.path.join(BIN, "cl.exe"), *flags, "/Fo" + base + ".obj", base + ".cpp"],
                           env=env, capture_output=True, text=True)
        if r.returncode:
            return 9999, 9999, r.stdout[-300:]
        best = (9998, 0, "function not found")
        for _, code, relocs in C.Obj(base + ".obj").functions(C.mangled_prefixes(name)):
            masked = {off + k for off, _ in relocs for k in range(4)}
            orig = pe.read(addr - pe.image_base, len(code)) or b""
            diff = sum(i not in masked and code[i:i + 1] != orig[i:i + 1] for i in range(len(code)))
            ratio = difflib.SequenceMatcher(None, lines(orig, masked), lines(code, masked), autojunk=False).ratio()
            best = min(best, (int(1000 * (1 - ratio)) + 1 if diff else 0, diff, ""))
        return best

    results = []
    with tempfile.TemporaryDirectory() as tmp, cf.ThreadPoolExecutor(6) as ex:
        jobs = {ex.submit(score, tmp, j, c): c for j, c in enumerate(variants(seq, limit))}
        for f in cf.as_completed(jobs):
            results.append((f.result(), jobs[f]))
            if results[-1][0][0] == 0:
                for g in jobs:
                    g.cancel()
                break
    results.sort(key=lambda r: r[0][:2])
    for s, chosen in results[:2]:
        print(f"=== score {s[0]}, {s[1]} bytes differ {s[2]}")
        print("----\n".join(chosen))
    if "--apply" in sys.argv and results[0][0][0] == 0:
        done = original  # other functions of the file may hold markers of their own: replace only these blocks
        blocks = re.finditer(r"(?ms)^[ \t]*//([PA])<.*?//\1>[^\n]*\n", text)
        for block, chosen in zip(blocks, results[0][1]):
            done = done.replace(block.group(0), chosen, 1)
        open(path, "w", encoding="utf-8", newline="\n").write(done)
        print("applied")


if __name__ == "__main__":
    main()
