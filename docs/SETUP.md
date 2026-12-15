# Setup toolchainu

## Cílový kompilátor

Rich header všech DLL ukazuje:

| Nástroj | Verze | Poznámka |
|---|---|---|
| `cl.exe` (C++) | 12.00.**8966** | Visual C++ 6.0 SP5 + Processor Pack, herní kód |
| `cl.exe` (C) | 12.00.8047 / 8168 | předkompilovaná LIBC a ostatní knihovny |
| `link.exe` | 6.00.**8447** | VC6 SP5 linker |
| `ml.exe` | 6.13.7299 | MASM (CRT) |

Byte-for-byte shoda je možná **jen** s tímto kompilátorem. Moderní MSVC (VS 2022) generuje jiný kód.

### Postup

1. Nainstaluj Visual C++ 6.0 z vlastního média (nebo MSDN). Stačí komponenta VC++, bez IDE pluginů.
2. Nainstaluj **Service Pack 5** a **Processor Pack** (`vcpp5.exe`). Ověř si to: `cl.exe` bez argumentů musí vypsat `Version 12.00.8966`.
3. Nastav proměnnou `VC6_DIR` na adresář `VC98` (např. `C:\Program Files (x86)\Microsoft Visual Studio\VC98`).

Pro rychlé ladění jednotlivých funkcí jde použít [decomp.me](https://decomp.me) s platformou *Windows (x86)* a kompilátorem *MSVC 6.0 SP5 + PP*. Neposílej tam ale velké kusy kódu hry.

## Analýza

- **Ghidra 12.2** z oficiálního releasu (<https://github.com/NationalSecurityAgency/ghidra/releases>), SHA-256 `2c2cd776…a7be67`. Lokálně je rozbalená v `G:\tools\ghidra_12.2_PUBLIC` (jinou cestu nastavíš proměnnou `GHIDRA_DIR`). Potřebuje JDK 21+.
  - `powershell -File tools\ghidra_import.ps1` naimportuje všechny moduly do `ghidra/vietcong.gpr` (gitignored) a pustí auto-analýzu. Mangled exporty se při tom samy demanglují.
  - GUI spustíš přes `G:\tools\ghidra_12.2_PUBLIC\ghidraRun.bat` → *File → Open Project* → `ghidra/vietcong.gpr`.
- **dumpbin** z VS 2022 stačí na disassembly. Používá ho `tools/find_functions.py`.

## Python prostředí a reccmp

```powershell
python -m venv .venv
.venv\Scripts\python -m pip install "reccmp @ git+https://github.com/isledecomp/reccmp@12fa753924f6e05faa02980abe2978f169889155"
```

`reccmp-project.yml` (v gitu) definuje targety `PDCS`, `PD3D8`, `LOGS`, `GAME` a `LAUNCHER`. Cesty k originálům patří do `reccmp-user.yml` (gitignored), který vytvoří:

```powershell
.venv\Scripts\reccmp-project detect --search-path orig
```

## Ověřování shody: reccmp

[reccmp](https://github.com/isledecomp/reccmp) (z LEGO Island decompu) porovná každou funkci rekompilované binárky s originálem podle anotací ve zdrojácích:

```cpp
// FUNCTION: PDCS 0x10001030
extern "C" PDCS_driver *I3D_CreateDriver(const void *init) { ... }
```

Napojení reccmp přijde, až bude fungovat build s VC6. Jeho JSON výstup se ukládá do `data/<modul>/reccmp.json`, odkud ho čte `tools/progress.py`.
