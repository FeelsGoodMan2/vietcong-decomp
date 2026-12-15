# Setup toolchainu

## Cílový kompilátor

Rich header všech DLL ukazuje:

| Rich header | Význam | Poznámka |
|---|---|---|
| prodid `0x0b` / `0x0a`, build **8966** | C++ / C kompilátor | herní kód |
| prodid `0x04`, build **8447** | `link.exe` 6.00.8447 | |
| build 8047 / 8168 / 7299 / 1735 | | předkompilovaná LIBC, MASM, cvtres. Pro nás nepodstatné |

Build v `@comp.id` zapisuje backend `c2.dll`. Build 8966 odpovídá **Visual C++ 6.0 Professional/Enterprise + Service Pack 5, bez Processor Packu**. DLL jsou z ledna 2004, tedy ještě před vydáním SP6.

| Soubor | Verze | Zdroj |
|---|---|---|
| `CL.EXE` | 12.00.8804 | SP5 |
| `C1.DLL` | 12.00.8867 | SP5 |
| `C1XX.DLL` | 12.00.8964 | SP5 |
| `C2.DLL` | **12.00.8966** | SP5, soubor `os\system\msvcep.dll` (instalátor ho kopíruje jako `c2.dll` pro Pro/Ent) |
| `LINK.EXE` | 6.00.8447 | SP5 |

Pozor na tyhle chyby:
- **Processor Pack** (`vcpp5.exe`) nahradí `c2.dll` verzí 13.00.9044, která zapisuje prodid `0x31`/9044. To je špatně.
- **SP6** `c2.dll` neobsahuje a mění frontend (`c1xx` 12.00.9782). Nepoužívat.
- Kombinace `c1xx` ze SP5 s `c2.dll` z CD skončí chybou `C1900: Il mismatch`.
- **Standard edice** má `c2.dll` 11.99.8966 bez optimalizací.

Byte-for-byte shoda je možná **jen** s tímto kompilátorem. Moderní MSVC (VS 2022) generuje jiný kód.

### Postup (bez instalátoru, který na Windows 11 zamrzá)

1. Zkopíruj `VC98` z CD1 VS6 Pro/Enterprise do `G:\tools\vc6\VC98` a přidej `COMMON\MSDEV98\BIN\MSPDB60.DLL` a `MSDIS110.DLL` do `VC98\BIN`.
2. `vs6sp5.exe` (podepsaný Microsoftem, SHA-256 `10a83404…e6a604`) nespouštěj. Vytáhni z něj vložený CAB, rozbal ho a pak rozbal celý řetěz `VS6sp51.cab`…`VS6sp510.cab` přes `extrac32 /Y /A /E /L <cíl> VS6sp51.cab`.
3. Přes `VC98` nakopíruj `vc98\` ze SP5 a jako `VC98\BIN\C2.DLL` zkopíruj `os\system\msvcep.dll`.
4. Ověř to: `powershell -File tools\vc6_selftest.ps1` musí vypsat `@comp.id = 0x000b2306` (prodid 0x0b, build 8966).

Cestu k jinému `VC98` nastavíš proměnnou `VC6_DIR`.

### Ověřené binárky pro build (`G:\tools\vc6sp5-bin`)

`tools/build.ps1` spouští jen tyhle soubory:
- `cl.exe`, `c1.dll`, `c1xx.dll`, `link.exe` z `vc98\bin` ze SP5 a `c2.dll` = SP5 `os\system\msvcep.dll`. Všechny jsou bajtově shodné s obsahem podepsaného `vs6sp5.exe`.
- `MSPDB60.DLL`: vlastní náhrada z `tools/mspdb_stub` (`build.cmd <cíl>`, překládá se VS 2022). Implementuje jen `SigForPbCb` (CRC-32), který kompilátor potřebuje pro obsah `.obj`. Ostatní funkce slouží pro debug info a minimal rebuild a při jejich zavolání proces skončí s hláškou. Úspěšný build tedy dokazuje, že se nevolaly.

Hlavičky a knihovny se berou z `VC6_DIR`.

### Přepínače kompilátoru

`/O2 /G6 /MT` (ověřeno na `pdcs.dll`, 32/32 funkcí):
- `/O2`: chybí frame pointer a funkce jsou jako COMDAT zarovnané na 16 B s výplní `nop`.
- `/G6`: plánování pro Pentium Pro. Bez něj se liší pořadí instrukcí.
- `/MT`: statická vícevláknová LIBCMT (importy TLS).

Další poznatky:
- Funkce z `logs.dll` se volají přes import, takže je potřeba je deklarovat s `__declspec(dllimport)`.
- Pojmenovaná návratová proměnná (`S_vector r; r.x = …; return r;`) dává jiný kód než `return S_vector(…)`, protože VC6 nedělá NRVO.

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
