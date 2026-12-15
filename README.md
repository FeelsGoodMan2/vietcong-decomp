# Vietcong (2003) – matching decompilation

Cílem je rekonstruovat C++ zdrojáky hry **Vietcong 1.60** (Pterodon / Illusion Softworks) tak, aby po kompilaci původním kompilátorem (MSVC 6.0 SP5 + Processor Pack) vznikl kód shodný s originálem byte po bytu.

> Repo obsahuje jen náš kód a nástroje. Žádné binárky ani data hry: k práci potřebuješ vlastní kopii hry (viz [`orig/README.md`](orig/README.md)).

## Progress

<!-- PROGRESS:BEGIN -->
| Modul | Funkce | Bajtů kódu | Dekompilováno | Rozpracováno (STUB) | Ověřená shoda | Progress (bajty) |
|---|---:|---:|---:|---:|---:|---|
| `pdcs` | 88 | 8,774 | 32 | 0 | 32 | 8.07 % `██░░░░░░░░░░░░░░░░░░` |
| `pd3d8` | 347 | 110,333 | 0 | 0 | – | 0.00 % `░░░░░░░░░░░░░░░░░░░░` |
| `logs` | 3238 | 1,344,152 | 0 | 0 | – | 0.00 % `░░░░░░░░░░░░░░░░░░░░` |
| `game` | 4188 | 1,887,627 | 0 | 0 | – | 0.00 % `░░░░░░░░░░░░░░░░░░░░` |
| `launcher` | 308 | 73,214 | 0 | 0 | – | 0.00 % `░░░░░░░░░░░░░░░░░░░░` |
| **Celkem** | **8169** | **3,424,100** | **32** | **0** | | **0.02 %** `░░░░░░░░░░░░░░░░░░░░` |

_Počítá se jen kód hry, staticky linkovaná CRT (LIBC) je vynechaná. Generováno `python tools/progress.py`._
<!-- PROGRESS:END -->

„Dekompilováno“ = funkce s anotací `// FUNCTION:` ve zdrojácích. „Ověřená shoda“ = funkce, kterou `tools/compare.py` po překladu původním kompilátorem potvrdil jako bajtově shodnou s originálem.

## Moduly

| Modul | Soubor | Popis |
|---|---|---|
| `pdcs` | `pdcs.dll` | malý I3D driver, **pilotní modul** |
| `pd3d8` | `pd3d8.dll` | Direct3D 8 renderer (I3D driver) |
| `logs` | `logs.dll` | engine: scény, BES, I3D wrapper, sound, … (1121 exportů) |
| `game` | `game.dll` | herní logika, AI, editor (189 exportů) |
| `launcher` | `vietcong_old.exe` | spouštěč. Původní `vietcong.exe` má navíc sekce ochrany proti kopírování (`.nwpf`, `.tcavmg`). |

Všechny moduly jsou z 25. 1. 2004 a byly přeložené stejným toolchainem (viz [`docs/SETUP.md`](docs/SETUP.md)).

## Struktura

```
orig/          původní binárky (gitignored)
src/<modul>/   dekompilovaný kód
include/       sdílené hlavičky (rozhraní logs.dll, I3D, …)
data/<modul>/  functions.csv – seznam funkcí originálu (adresa, velikost, jméno, druh)
tools/         analytické skripty (Python 3, bez závislostí)
docs/          dokumentace
```

## Workflow

1. Vyber si funkci z `data/<modul>/functions.csv` (`kind` = `export`/`code`/`orphan`, ne `lib`).
2. Napiš ji do `src/<modul>/…` a nad definici dej anotaci:
   ```cpp
   // FUNCTION: PDCS 0x10001030
   ```
   Rozpracovanou funkci označ `// STUB: PDCS 0x…`, globální proměnné `// GLOBAL: PDCS 0x…`.
3. Přelož ji: `powershell -File tools\build.ps1 pdcs`.
4. Porovnej ji s originálem: `.venv\Scripts\python tools\compare.py pdcs -v --write`.
5. Spusť `python tools/progress.py`, který aktualizuje tabulku výše, a commitni.

Seznam funkcí přegeneruješ příkazem `python tools/find_functions.py <modul>`. Používá k tomu dumpbin z VS 2022.

## Postup projektu

Milníky a úkoly se trackují v [Issues](../../issues) a [Milestones](../../milestones).
