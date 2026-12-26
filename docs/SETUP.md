# Toolchain setup

## Target compiler

The Rich header of every DLL shows:

| Rich header | Meaning | Note |
|---|---|---|
| prodid `0x0b` / `0x0a`, build **8966** | C++ / C compiler | game code |
| prodid `0x04`, build **8447** | `link.exe` 6.00.8447 | |
| build 8047 / 8168 / 7299 / 1735 | | precompiled LIBC, MASM, cvtres – irrelevant for us |

The build number in `@comp.id` is written by the backend `c2.dll`. Build 8966 is **Visual C++ 6.0 Professional/Enterprise + Service Pack 5, without the Processor Pack**. The DLLs date from January 2004, before SP6 was released.

| File | Version | Source |
|---|---|---|
| `CL.EXE` | 12.00.8804 | SP5 |
| `C1.DLL` | 12.00.8867 | SP5 |
| `C1XX.DLL` | 12.00.8964 | SP5 |
| `C2.DLL` | **12.00.8966** | SP5, file `os\system\msvcep.dll` (the installer copies it as `c2.dll` for Pro/Ent) |
| `LINK.EXE` | 6.00.8447 | SP5 |

Pitfalls:
- The **Processor Pack** (`vcpp5.exe`) replaces `c2.dll` with 13.00.9044, which writes prodid `0x31`/9044 – wrong.
- **SP6** contains no `c2.dll` and changes the frontend (`c1xx` 12.00.9782) – do not use.
- SP5 `c1xx` combined with the CD's `c2.dll` fails with `C1900: Il mismatch`.
- The **Standard Edition** ships `c2.dll` 11.99.8966 without the optimizer.

A byte-for-byte match is possible **only** with this compiler. Modern MSVC (VS 2022) generates different code.

### Assembly (without the installer, which hangs on Windows 11)

1. Copy `VC98` from CD1 of VS6 Pro/Enterprise to `G:\tools\vc6\VC98` (headers and libraries).
2. Do not run `vs6sp5.exe` (Microsoft-signed, SHA-256 `10a83404…e6a604`). Carve the embedded CAB out of it, expand it, then extract the whole `VS6sp51.cab`…`VS6sp510.cab` chain with `extrac32 /Y /A /E /L <dest> VS6sp51.cab`.
3. Copy SP5's `vc98\` over `VC98` and copy `os\system\msvcep.dll` as `VC98\BIN\C2.DLL`.
4. Verify: `powershell -File tools\vc6_selftest.ps1` must print `@comp.id = 0x000b2306` (prodid 0x0b, build 8966).

Set `VC6_DIR` to use a different `VC98` directory.

### Verified build binaries (`G:\tools\vc6sp5-bin`)

`tools/build.ps1` executes only these files (override with `VC6_BIN`):
- `cl.exe`, `c1.dll`, `c1xx.dll`, `link.exe` from SP5's `vc98\bin`, and `c2.dll` = SP5's `os\system\msvcep.dll`. All are byte-identical to the contents of the signed `vs6sp5.exe`.
- `MSPDB60.DLL`: our own stand-in from `tools/mspdb_stub` (`build.cmd <dest>`, built with VS 2022). It implements only `SigForPbCb` (CRC-32), which the compiler needs for `.obj` contents. All other functions are for debug info and minimal rebuild; calling any of them terminates the process with a message, so a successful build proves they were not used.

Headers and libraries are taken from `VC6_DIR`.

### Compiler flags

`/O2 /G6 /MT` (verified on `pdcs.dll`, 32/32 functions):
- `/O2`: no frame pointer; functions are COMDATs aligned to 16 bytes with `nop` padding.
- `/G6`: Pentium Pro scheduling. Without it the instruction order differs.
- `/MT`: static multithreaded LIBCMT (TLS imports).
- `/GX` (`game.dll`, `logs.dll`): C++ exception frames (`push -1; push handler; mov eax, fs:[0]`) around `new X(...)` and locals with destructors.

Other findings:
- Functions from `logs.dll` are called through the import table, so declare them `__declspec(dllimport)`.
- A named return variable (`S_vector r; r.x = …; return r;`) produces different code than `return S_vector(…)`: VC6 does not do NRVO.

## Analysis

- **Ghidra 12.2** from the official release (<https://github.com/NationalSecurityAgency/ghidra/releases>), SHA-256 `2c2cd776…a7be67`. Unpacked locally in `G:\tools\ghidra_12.2_PUBLIC` (set `GHIDRA_DIR` for another path). Requires JDK 21+.
  - `powershell -File tools\ghidra_import.ps1` imports all modules into `ghidra/vietcong.gpr` (gitignored) and runs auto-analysis. Mangled exports are demangled automatically.
  - `tools/ghidra_scripts/ExportDecompiled.java` dumps Ghidra's pseudo-C of a module as reference material; `tools/pseudo.py ADDR` prints one function from it. Export (from cmd in the repo root, `logs` likewise):
    `G:\tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat ghidra vietcong -process game.dll -noanalysis -readOnly -scriptPath tools\ghidra_scripts -postScript ExportDecompiled.java G:\vietcong-decomp\build\ghidra\game.c`
  - `tools/ghidra_types.py game|logs` collects our structs, signatures and globals (layouts from `cl /Z7`, seconds) and `ImportTypes.java` applies them before the export, so that the pseudo-C shows our names; nothing is saved in the project. Run it again after some batches (one module at a time, under a minute), adding
    `-postScript ImportTypes.java G:\vietcong-decomp\build\ghidra\game.types.txt` in front of `-postScript ExportDecompiled.java` in the command above. Struct layouts are merged from all files that declare the name: where files disagree, the field most of them use wins, so check a surprising name in `dump.py`. `K_0_5` is the float constant 0.5, `v3c_Name` the virtual at +0x3c.
  - Start the GUI with `G:\tools\ghidra_12.2_PUBLIC\ghidraRun.bat` → *File → Open Project* → `ghidra/vietcong.gpr`.
- **dumpbin** from VS 2022 is enough for disassembly; `tools/find_functions.py` uses it.

## Python environment

```powershell
python -m venv .venv
.venv\Scripts\python -m pip install "reccmp @ git+https://github.com/isledecomp/reccmp@12fa753924f6e05faa02980abe2978f169889155"
```

The venv provides `capstone` for `tools/compare.py -v` and the reccmp tools.

## Verifying matches

- **Now:** `tools/compare.py` compares every annotated function in the compiled `.obj` files with the original, masking relocated bytes. `--write` saves per-function results to `data/<module>/compare.csv`, which `tools/progress.py` reads.
- **Later:** [reccmp](https://github.com/isledecomp/reccmp) (from the LEGO Island decomp) for whole linked DLLs. `reccmp-project.yml` (in git) defines the targets `PDCS`, `PD3D8`, `LOGS`, `GAME` and `LAUNCHER`; paths to the originals go into `reccmp-user.yml` (gitignored), created by:

```powershell
.venv\Scripts\reccmp-project detect --search-path orig
```
