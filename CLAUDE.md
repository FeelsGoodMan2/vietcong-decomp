# Vietcong decomp – agent notes

Matching decompilation of Vietcong 1.60. Read `README.md` (layout, annotations) and `docs/SETUP.md` (toolchain) first.
This file is the working loop and the tricks that are not obvious from the code.

## Rules

- Never commit game binaries (`orig/` is gitignored) or download/run untrusted binaries.
- The repo is private. Use the existing git identity; keep personal names/emails out of commits.
- Every commit that changes annotations must also refresh `data/` and `docs/*.svg` (see loop), or CI's README check fails.
- If a function does not match after 1–2 real attempts, mark it `// STUB: GAME 0x... <one-line reason>` and move on.
- Skip: scalar deleting dtors (`test [esp+8],1` + `operator delete`), SEH funclets, atexit initialisers,
  functions with `fs:[0]` frames, virtual calls on classes nobody has mapped yet.

## Loop (game.dll; other modules work the same)

```sh
powershell -NoProfile -ExecutionPolicy Bypass -File tools/build.ps1 game 2>&1 | grep -iE " error"
.venv/Scripts/python.exe tools/compare.py game | grep 0xADDR                          # MATCH / DIFF %
.venv/Scripts/python.exe tools/compare.py game -v --only 0xADDR | grep "≠" | grep -v "\* "   # differing lines
.venv/Scripts/python.exe tools/cdump.py ADDR                                          # disassemble original
.venv/Scripts/python.exe tools/find.py todo|scan|names ...                            # pick work, resolve imports/strings
```

Before committing: `compare.py game --write`, `python -I tools/progress.py`, then `git add src data docs`.

## Source conventions

- Build is object-only: a class can be redeclared minimally (only the fields/methods used) in another TU.
- Calls resolve by an annotated declaration comment: `int Foo(int a); // 0x10001234`. CRT and logs.dll imports resolve automatically.
- Grep for `g_XXXXXXXX` before adding a `// GLOBAL:` – a duplicate definition breaks the build.
- Small same-TU callees get inlined (/Ob2). If the original calls them, put the caller in a different TU;
  if the original inlines them (e.g. `GetCurBatchMagazineId`), the caller must be in the same TU.
- MSVC6 `for` scope leaks: reusing `for (int i...)` twice in one function is an error.

## Matching tricks that worked

- Branch layout: swap if/else bodies (or test `!= 0` vs `== 0`) to flip `je`/`jne`.
- `!= 2` compiled as `mov; sub 2; je` → write `switch (x) { case 2: break; default: ... }`.
- Unsigned `x > 0` gives `jbe/ja`; plain `x` gives `je/jne`.
- Tail-merged switch blocks keep source case order; reorder the cases to match.
- `r = cond ? a : 0` gives `neg; sbb; and`.
- Store order follows statement order; when two loads come in the wrong registers, reorder the stores.
- Struct copy vs field-wise copy differ (c_Vector3). `v = f();` (assignment) copies through `eax`; `T v = f();` does not.
- Loop index that must stay in memory: reuse a variable whose address was taken
  (`i = 0x40; Save(&i, 4); for (i = 0; ...)`).
- A plain `while (cond) {...}` produces the rotated loop that keeps the condition value in `eax`.
- A float parameter makes MSVC cache an import pointer in a callee-saved register instead of the parameter.
- Dead argument slots are reused for locals by the compiler itself – just declare a local.
- Script-message functions (`COM_EXCP_SetProc` / `SCR_ExecScript` / `SCR_GetExecError` / `COM_message`) form
  big families: `memset` of the message vs partial init is visible in the asm; once one matches, siblings
  usually match on the first try.
- GUI node classes: non-EH destructors derive from `c_GAM_refObj` (virtual dtor at 0x10001660),
  its constructor is `c_GAM_refObj(p)` at 0x100012f0; the vtable store is emitted automatically.

## Known unsolved patterns (stubbed)

- eax/ecx swap in the `c_GAM_apiNode` accessor family (0x1001e6xx).
- Register swaps from MSVC's allocator (ebx/ebp, esi/edi) that no statement reorder fixed.
