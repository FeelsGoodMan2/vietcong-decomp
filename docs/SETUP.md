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

- **Ghidra** (oficiální release z <https://github.com/NationalSecurityAgency/ghidra/releases>), Java 21+ už je nainstalovaná. Ghidra projekty patří do `ghidra/`, který je v `.gitignore`.
- **dumpbin** z VS 2022 stačí na disassembly. Používá ho `tools/find_functions.py`.

## Ověřování shody: reccmp

[reccmp](https://github.com/isledecomp/reccmp) (z LEGO Island decompu) porovná každou funkci rekompilované binárky s originálem podle anotací ve zdrojácích:

```cpp
// FUNCTION: PDCS 0x10001030
extern "C" PDCS_driver *I3D_CreateDriver(const void *init) { ... }
```

Napojení reccmp přijde, až bude fungovat build s VC6. Jeho JSON výstup se ukládá do `data/<modul>/reccmp.json`, odkud ho čte `tools/progress.py`.
