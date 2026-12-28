# Vietcong decomp – agent entry

Matching decompilation of Vietcong 1.60: C++ that MSVC6 SP5 compiles to the original bytes. This file routes; content lives in the files it points at.

## Where things live

| For | Read |
|---|---|
| Layout, modules, annotation format | [README.md](README.md) |
| Toolchain (MSVC6 SP5 at `G:\tools\vc6sp5-bin`) | [docs/SETUP.md](docs/SETUP.md) |
| Getting a DIFF to MATCH | [docs/MATCHING.md](docs/MATCHING.md) |
| Decompiled code / function lists | `src/<module>/`, `data/<module>/functions.csv` |
| What is stubbed and why | `grep -rn "STUB:" src` |

## Rules

- Never commit game binaries (`orig/` is gitignored) or download/run untrusted binaries.
- The repo is public. Use the existing git identity; keep personal names/emails out of commits.
- Every commit that changes annotations must also refresh `data/` and `docs/*.svg` (see loop), or CI's README check fails.
- If a function does not match after 1–2 real attempts, mark it `// STUB: GAME 0x... <one-line reason>` and move on.
- Skip: scalar deleting dtors (`test [esp+8],1` + `operator delete`), SEH funclets, atexit initialisers,
  virtual calls on classes nobody has mapped yet.

## Loop (game.dll; other modules work the same, with `VC_MODULE=logs` set for find.py and cdump.py)

```sh
powershell -NoProfile -ExecutionPolicy Bypass -File tools/build.ps1 game 2>&1 | grep -iE " error"
.venv/Scripts/python.exe tools/compare.py game | grep 0xADDR                          # MATCH / DIFF %
.venv/Scripts/python.exe tools/compare.py game -v --only 0xADDR | grep "≠" | grep -v "\* "   # differing lines
.venv/Scripts/python.exe tools/dump.py ADDR...                                        # annotated disassembly: args/locals, callee signatures, strings
.venv/Scripts/python.exe tools/cdump.py ADDR                                          # plain disassembly
.venv/Scripts/python.exe tools/pseudo.py ADDR                                         # Ghidra pseudo-C: only for the logic of big functions
.venv/Scripts/python.exe tools/find.py todo|scan|names ...                            # pick work, resolve imports/strings
.venv/Scripts/python.exe tools/emutest.py game 0xADDR                                 # run original and ours on the same inputs: does a STUB behave the same? (--all)
.venv/Scripts/python.exe tools/permute.py FILE 0xADDR                                 # try hand-marked statement orders
.venv/Scripts/python.exe tools/autopermute.py game --min 90                           # finish near-miss stubs on the CPU; then --apply
.venv/Scripts/python.exe tools/checkconst.py game                                     # wrong float constants and strings in stubs
.venv/Scripts/python.exe tools/flagtest.py game                                       # which stubs get closer with other compiler flags (6 min)
```

Before committing: `checkrefs.py game` (constants, globals and callees that compare.py masks; must say `0 wrong`), `compare.py game --write`, `python -I tools/progress.py`, then `git add src data docs`.
