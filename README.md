# Vietcong (2003) – matching decompilation

The goal is to reconstruct the C++ source code of **Vietcong 1.60** (Pterodon / Illusion Softworks) so that compiling it with the original compiler (MSVC 6.0 SP5) produces code that is byte-for-byte identical to the original binaries.

> This repository contains only our code and tools: no game binaries and no game data. You need your own copy of the game (see [`orig/README.md`](orig/README.md)).

<p align="center"><img src="docs/progress-summary.svg" alt="Progress summary" width="460"></p>

**Status:** code is written for 7,632 of the 7,697 functions (nearly all of them outside the launcher), and 6,636 are byte-identical to the original. **1,061 functions are left to match** (the images show how many per module). What does not match yet is mostly the bigger functions, above all in `pd3d8.dll`. The launcher has only just been started. There is no playable build yet.

## Progress

<p align="center"><img src="docs/progress.svg" alt="Progress details" width="820"></p>

"Decompiled" = function annotated with `// FUNCTION:` or `// STUB:` in the sources. "Matching" = function that `tools/compare.py` confirmed byte-identical to the original after compiling with the original compiler. Both images are redrawn by `tools/progress.py`; CI fails when they are out of date.

## Modules

| Module | File | Description |
|---|---|---|
| `pdcs` | `pdcs.dll` | small "faked" I3D driver (no rendering, used by the dedicated server), **pilot module** |
| `pd3d8` | `pd3d8.dll` | Direct3D 8 renderer (I3D driver) |
| `logs` | `logs.dll` | engine: scenes, BES, I3D wrapper, sound, … (1121 exports) |
| `game` | `game.dll` | game logic, AI, editor (189 exports) |
| `launcher` | `vietcong_old.exe` | launcher. The shipped `vietcong.exe` additionally has copy-protection sections (`.nwpf`, `.tcavmg`). |

All modules are dated 2004-01-25 and were built with the same toolchain (see [`docs/SETUP.md`](docs/SETUP.md)).

## Layout

```
orig/           original binaries (gitignored)
src/<module>/   decompiled code
include/        shared headers (logs.dll interface, I3D, …)
data/<module>/  functions.csv – function list of the original (address, size, name, kind)
                compare.csv   – per-function match results from tools/compare.py
tools/          build, compare and analysis scripts
docs/           documentation
```

## Workflow

1. Pick a function from `data/<module>/functions.csv` (`kind` = `export`/`code`/`orphan`; not `lib`, `data` (jump tables) or `gen` (made by the compiler)).
2. Write it in `src/<module>/…` and put an annotation above the definition:
   ```cpp
   // FUNCTION: PDCS 0x10001030
   ```
   Mark work in progress with `// STUB: PDCS 0x…` and globals with `// GLOBAL: PDCS 0x…`.
3. Compile: `powershell -File tools\build.ps1 pdcs`.
4. Compare with the original: `.venv\Scripts\python tools\compare.py pdcs -v --write`.
5. Run `python tools/progress.py` to redraw the progress images, then commit.

`powershell -File tools\link.ps1 pdcs` links `pdcs` into a DLL, `build\link\pdcs.dll`. The other modules are not covered by this script yet.

Regenerate a function list with `python tools/find_functions.py <module>` (uses dumpbin from VS 2022).

`include/logs.h` declares everything logs.dll exports. It is generated from the decorated export names by `python tools/gen_logs_header.py` (uses undname from VS 2022); type layouts go in the hand-written `include/logs_types.h`.

## Project tracking

Milestones and tasks are tracked in [Issues](../../issues) and [Milestones](../../milestones).

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). A good start is a function marked `// STUB:` that is already close to a match.

Much of the code was written with the help of AI (Claude and Gemini). Every match is confirmed by comparing the compiled bytes with the original, not by the AI.

## License and legal

This is an unofficial fan project for preservation, study and interoperability. It is not affiliated with, authorised or endorsed by the developers, the publisher or the current rights holders of Vietcong.

- **What the [MIT license](LICENSE) covers:** the tools (`tools/`), the documentation (`docs/` and the `.md` files) and other original work of the contributors. See [NOTICE.md](NOTICE.md).
- **What it does not cover:** the reconstructed code in `src/` and `include/`, as far as it reproduces the original game or third-party libraries inside it. We claim no ownership of that and grant no rights to it.
- **Rights to the game:** Vietcong, its code, assets and trademarks belong to their respective owners.
- **No game files:** the repository contains no original binaries, assets or CD keys and no tools to bypass copy protection. You need your own legally obtained copy.
- **No money:** the project is not sold and takes no donations.
- **Rights holders:** if you have a concern, please open an issue. We will respond quickly and remove material on request.
