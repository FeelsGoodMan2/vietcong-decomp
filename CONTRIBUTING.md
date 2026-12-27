# Contributing

Help is welcome: matching a function, naming things, better types, tools and documentation.

## Before you start

- You need your own copy of Vietcong 1.60 ([orig/README.md](orig/README.md)) and Visual C++ 6.0 SP5 ([docs/SETUP.md](docs/SETUP.md)).
- **Never commit or attach game binaries, game data or the compiler**, not even in an issue.
- Write the code from the original binary. Do not paste leaked source code, SDK sources or code whose license does not allow it.

## Matching a function

1. Pick one: `grep -rn "STUB:" src` lists functions that are written but not byte-identical yet, each with the reason.
2. Read [docs/MATCHING.md](docs/MATCHING.md): it collects the patterns that made earlier functions match.
3. Build and compare (`game` stands for any module):
   ```sh
   powershell -NoProfile -ExecutionPolicy Bypass -File tools/build.ps1 game
   .venv/Scripts/python.exe tools/compare.py game -v --only 0xADDR
   ```
4. When it matches, change `// STUB: GAME 0x... reason` to `// FUNCTION: GAME 0x...`.
   When it does not, leave the stub with complete logic and say in the reason what still differs.

Correct behaviour comes before a better match: no inline assembly, no byte blobs, no invented code that only moves the percentage.

## Before a pull request

```sh
.venv/Scripts/python.exe tools/compare.py game --write     # no function may lose its match
.venv/Scripts/python.exe tools/checkrefs.py game           # must say "0 wrong"
.venv/Scripts/python.exe -I tools/progress.py              # redraws the progress images
```

Commit `data/` and `docs/*.svg` together with the sources, otherwise the check on GitHub fails.
By contributing you agree that your own original work is under the [MIT license](LICENSE). [NOTICE.md](NOTICE.md) says what the license does not cover.
