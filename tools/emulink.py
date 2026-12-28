"""What tools/emutest.py knows about a module: addresses and signatures of symbols, class layouts of the
sources, the recompiled .obj linked against the original addresses, and the stack balance of a function.
"""
import csv
import glob
import os
import re
import struct
from collections import defaultdict, namedtuple

from capstone import x86

from checkrefs import GLOBAL, RefObj
from compare import MODULE_FILES, OPER_CODES, ROOT, annotations, mangled_prefixes
from emux86 import M32, R32, md
from pe import PE

OWN = 0x20000000                # where the recompiled .obj is linked
IMPORT = 0x7f000000             # fake addresses of imported functions
UNRESOLVED = 0x7e000000         # fake addresses of symbols without a known address

# n: number of dwords on the stack; mask: valid bits; size: dwords of the pointed-to object (0 unknown);
# out: the callee may write there; text: char pointer
Param = namedtuple("Param", "n mask size out text")
# ret: v(oid) i(nteger) f(loat) p(ointer to a hidden result); convention: A cdecl, G stdcall, E thiscall, I fastcall
Sig = namedtuple("Sig", "convention ret ret_mask params variadic")
VALUE = Param(1, M32, 0, False, False)

# Arguments (dwords) of the imported C functions, all __stdcall; from the @N names in the import libraries.
WIN32 = {name: n for n, names in {
    0: "CoUninitialize CreatePopupMenu DSOUND.dll#12 GetACP GetCommandLineA GetCurrentProcess GetCurrentProcessId "
        "GetCurrentThreadId GetCursor GetEnvironmentStrings GetEnvironmentStringsW GetFocus GetLastError GetOEMCP "
        "GetProcessHeap GetTickCount GetVersion ReleaseCapture TlsAlloc WSACreateEvent WSOCK32.dll#111 WSOCK32.dll#116 "
        "timeGetTime",
    1: "ChooseColorA ClipCursor CloseHandle CreateBrushIndirect CreateCompatibleDC CreateFontIndirectA CreateSolidBrush "
        "CryptDestroyHash DSOUND.dll#9 DeleteCriticalSection DeleteDC DeleteFileA DeleteObject DestroyCursor DestroyIcon "
        "DestroyMenu DestroyWindow DispatchMessageA DrawMenuBar EnterCriticalSection ExitProcess FindClose "
        "FlushFileBuffers FreeEnvironmentStringsA FreeEnvironmentStringsW FreeLibrary GetCursorPos GetDC GetDlgCtrlID "
        "GetFileAttributesA GetFileType GetKeyState GetLocalTime GetMenu GetMenuItemCount GetModuleHandleA "
        "GetOpenFileNameA GetParent GetSaveFileNameA GetStartupInfoA GetStdHandle GetStockObject GetSysColor "
        "GetSystemMetrics GetSystemTime GetSystemTimeAsFileTime GetTimeZoneInformation GetVersionExA GlobalFree "
        "GlobalMemoryStatus HeapDestroy ImageList_Destroy InitializeCriticalSection InterlockedDecrement "
        "InterlockedIncrement IsBadCodePtr IsWindow LeaveCriticalSection LoadLibraryA LockResource OutputDebugStringA "
        "PostQuitMessage QueryPerformanceCounter QueryPerformanceFrequency RegCloseKey RegisterClassA RegisterClassExA "
        "ReleaseMutex RemoveDirectoryA ResetEvent SetActiveWindow SetCapture SetCurrentDirectoryA SetCurrentDirectoryW "
        "SetCursor SetEndOfFile SetEvent SetFocus SetForegroundWindow SetHandleCount SetLastError "
        "SetUnhandledExceptionFilter ShowCursor Sleep TlsFree TlsGetValue TranslateMessage UnhookWindowsHookEx "
        "UpdateWindow WSACloseEvent WSAResetEvent WSASetEvent WSOCK32.dll#11 WSOCK32.dll#12 WSOCK32.dll#15 WSOCK32.dll#3 "
        "WSOCK32.dll#52 WSOCK32.dll#8 WSOCK32.dll#9 lstrlenA mixerClose",
    2: "BeginPaint ClientToScreen CoInitializeEx CompareFileTime CreateDirectoryA CryptReleaseContext EnableWindow "
        "EndDialog EndPaint FileTimeToLocalFileTime FileTimeToSystemTime FindFirstFileA FindNextFileA GetCPInfo "
        "GetClientRect GetComputerNameA GetCurrentDirectoryA GetCurrentDirectoryW GetDeviceCaps GetDlgItem GetFileSize "
        "GetMenuItemID GetProcAddress GetSubMenu GetTextMetricsA GetUserNameA GetWindowLongA GetWindowRect "
        "GetWindowsDirectoryA GlobalAlloc IsBadReadPtr IsBadWritePtr IsDlgButtonChecked KillTimer LoadCursorA LoadIconA "
        "LoadMenuA LoadResource MoveFileA ReleaseDC ScreenToClient SelectObject SetBkColor SetBkMode SetCursorPos "
        "SetEnvironmentVariableA SetFileAttributesA SetParent SetStdHandle SetTextColor SetWindowTextA SetWindowTextW "
        "Shell_NotifyIconW ShowWindow SymGetModuleBase SystemTimeToFileTime TerminateProcess TlsSetValue UnregisterClassA "
        "WSOCK32.dll#115 WSOCK32.dll#151 WSOCK32.dll#22 WaitForSingleObject WinExec",
    3: "CheckDlgButton CheckMenuItem CreateCompatibleBitmap CreateMutexA CreatePen DSOUND.dll#11 DSOUND.dll#2 "
        "DSOUND.dll#7 DeleteMenu EnableMenuItem FillRect FindResourceA GetEnvironmentVariableA GetFileAttributesExA "
        "GetFileAttributesExW GetMenuState GetModuleFileNameA GetObjectA GetPixel GetUpdateRect GetWindowTextA HeapAlloc "
        "HeapCreate HeapFree HeapSize ImageList_Add InvalidateRect LineTo RegCreateKeyA RegOpenKeyA SetDlgItemTextA "
        "SetDlgItemTextW SetWindowLongA SymGetModuleInfo SymInitialize VirtualFree WSAEnumNetworkEvents WSAEventSelect "
        "WSOCK32.dll#10 WSOCK32.dll#2 WSOCK32.dll#23 WSOCK32.dll#4 WSOCK32.dll#6 mixerGetControlDetailsA "
        "mixerGetLineControlsA mixerGetLineInfoA mixerSetControlDetails",
    4: "AppendMenuA CallNextHookEx CheckRadioButton CreateEventA CryptHashData DefWindowProcA GetCharABCWidthsA "
        "GetCharABCWidthsW GetDlgItemInt GetDlgItemTextA GetFileTime GetFullPathNameA GetFullPathNameW GetStringTypeW "
        "HeapReAlloc InsertMenuItemA MessageBoxA MoveToEx PostMessageA RaiseException RtlUnwind SendMessageA "
        "SetDlgItemInt SetFilePointer SetMenuItemInfoA SetPixel SetTimer SetWindowsHookExA UnDecorateSymbolName "
        "VirtualAlloc WSOCK32.dll#16 WSOCK32.dll#19 WaitForMultipleObjects",
    5: "CallWindowProcA CoCreateInstance DirectInput8Create CreateBitmap CreateDialogIndirectParamA CreateDialogParamA CryptAcquireContextA "
        "CryptCreateHash CryptGetHashParam DialogBoxParamA DrawTextA DrawTextW Ellipse GetStringTypeA ImageList_Create "
        "MsgWaitForMultipleObjects PeekMessageA ReadFile Rectangle RegOpenKeyExA SendDlgItemMessageA SetRect TextOutA "
        "WSAStringToAddressA WSAWaitForMultipleEvents WSOCK32.dll#18 WSOCK32.dll#21 WriteFile mixerOpen",
    6: "CompareStringA CompareStringW CreateDIBSection CreateThread LCMapStringA LCMapStringW LoadImageA MoveWindow "
        "MultiByteToWideChar RegQueryValueExA RegSetValueExA SHGetValueA SHSetValueA WSASocketA WSOCK32.dll#17 "
        "WSOCK32.dll#20",
    7: "CreateFileA CreateFileW SetDIBits SetWindowPos TrackPopupMenu WSARecv WSASend",
    8: "WideCharToMultiByte",
    9: "RegCreateKeyExA",
    11: "StretchBlt",
    12: "CreateWindowExA SetDIBitsToDevice",
    13: "CreateToolbarEx StretchDIBits",
}.items() for name in names.split()}
# __cdecl functions of the C runtime and of the ogg and vorbis libraries
ORDINALS = {"%s#%s" % (dll, o): name for dll, names in {     # imported by number
    "WSOCK32.dll": "2 bind 3 closesocket 4 connect 6 getsockname 8 htonl 9 htons 10 inet_addr 11 inet_ntoa 12 ioctlsocket "
                   "15 ntohs 16 recv 17 recvfrom 18 select 19 send 20 sendto 21 setsockopt 22 shutdown 23 socket "
                   "52 gethostbyname 111 WSAGetLastError 115 WSAStartup 116 WSACleanup 151 __WSAFDIsSet",
    "DSOUND.dll": "2 DirectSoundEnumerateA 7 DirectSoundCaptureEnumerateA 9 GetDeviceID 11 DirectSoundCreate8 "
                  "12 DirectSoundCaptureCreate8",
}.items() for o, name in re.findall(r"(\d+) (\w+)", names)}
CRT = {name: n for n, names in {
    0: "rand clock _errno", 1: "ogg_page_eos ogg_page_serialno ogg_sync_clear ogg_sync_init vorbis_comment_clear vorbis_comment_init "
       "vorbis_info_clear vorbis_info_init free malloc fclose ftell rewind fgetc atexit exit _findclose getenv time srand fflush _exit",
    2: "ogg_stream_init ogg_stream_packetout ogg_stream_pagein ogg_sync_buffer ogg_sync_pageout ogg_sync_wrote "
       "vorbis_block_init vorbis_synthesis vorbis_synthesis_blockin vorbis_synthesis_init vorbis_synthesis_pcmout "
       "vorbis_synthesis_read fopen _findfirst _findnext calloc realloc fputc fputs _mkdir remove", 3: "vorbis_synthesis_headerin fseek fgets setvbuf",
    4: "fread fwrite qsort"}.items() for name in names.split()}
SCALARS = {"char": 1, "bool": 1, "BYTE": 1, "byte": 1, "short": 2, "WORD": 2, "wchar_t": 2, "WCHAR": 2, "int": 4, "long": 4,
           "unsigned": 4, "signed": 4, "float": 4, "double": 8, "__int64": 8, "DWORD": 4, "UINT": 4, "LONG": 4, "BOOL": 4, "HANDLE": 4,
           "HWND": 4, "HINSTANCE": 4, "HMODULE": 4, "HDC": 4, "HBITMAP": 4, "HFONT": 4, "HMENU": 4, "LPVOID": 4, "LPSTR": 4,
           "LPCSTR": 4, "FILE": 32, "RECT": 16, "POINT": 8, "SIZE": 8, "FILETIME": 8, "SYSTEMTIME": 16, "LPARAM": 4, "WPARAM": 4,
           "LRESULT": 4, "HRESULT": 4, "size_t": 4, "COLORREF": 4, "SOCKET": 4, "enum": 4, "CRITICAL_SECTION": 24,
           "LARGE_INTEGER": 8, "GUID": 16, "MSG": 28, "HCURSOR": 4, "HICON": 4, "HBRUSH": 4, "HGDIOBJ": 4, "HKEY": 4, "__int16": 2}


# ---------------------------------------------------------------- class layouts from the sources
class Types:
    """Sizes and virtual methods of the classes that one source file sees."""
    cache = {}

    def __init__(self, path):
        self.size, self.virtuals = {}, {}
        self.seen = set()
        self.load(path)

    @classmethod
    def of(cls, path):
        if path not in cls.cache:
            cls.cache[path] = cls(path)
        return cls.cache[path]

    def load(self, path):
        if path in self.seen or not os.path.exists(path):
            return
        self.seen.add(path)
        text = open(path, encoding="utf-8", errors="replace").read()
        text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
        for name in re.findall(r'#\s*include\s*"([^"]+)"', text):
            for folder in (os.path.dirname(path), os.path.join(ROOT, "include")):
                self.load(os.path.join(folder, name))
        pack = 8
        head = re.compile(r"#pragma\s+pack\s*\(([^)]*)\)|\b(class|struct|union)\s+(?:__declspec\(\w+\)\s*)?(\w+)"
                          r"\s*(?::\s*(?:public\s+|private\s+)?(\w+)\s*)?\{")
        for m in head.finditer(text):
            if m[2] is None:
                pack = int((re.findall(r"\d+", m[1]) or [8])[0])
                continue
            depth, i = 1, m.end()
            while depth and i < len(text):
                depth += {"{": 1, "}": -1}.get(text[i], 0)
                i += 1
            self.layout(m[3], m[4], text[m.end():i - 1], pack, m[2] == "union")

    def layout(self, name, base, body, pack, union):
        while re.search(r"\{[^{}]*\}", body):       # method bodies; a nested class makes the size unknown
            body = re.sub(r"\b(class|struct|union|enum)\b[^;{}()]*\{[^{}]*\}", " ?nested ", body)
            body = re.sub(r"\{[^{}]*\}", ";", body)
        virtuals = list(self.virtuals.get(base, []))
        size, align = (self.size.get(base) if base else 0), 1
        vptr = False
        for s in re.split(r";|\b(?:public|private|protected)\s*:", body):
            s = " ".join(s.split())
            if not s or s.startswith(("typedef", "friend", "static", "enum", "#")):
                continue
            if "(" in s and not re.search(r"\(\s*(?:__\w+\s*)?\*", s):
                m = re.match(r"virtual (.*?)(~?\w+)\s*\((.*)\)", s)
                if m:
                    vptr = True
                    key = "~" if m[2][0] == "~" else m[2]
                    slot = (key, "" if key == "~" else m[3], m[1])
                    at = [i for i, v in enumerate(virtuals) if v[0] == key]
                    if at:
                        virtuals[at[0]] = slot
                    else:
                        virtuals.append(slot)
                continue
            if size is None:
                continue
            m = re.match(r"(?:const |volatile |unsigned |signed |class |struct |enum )*(\w+)\s*(.*)", s)
            for d in split_commas(m[2]) if m else ["?"]:
                pointer = "*" in d or "&" in d or m and re.match(r"(LP|P)[A-Z]+$", m[1])
                n = 4 if pointer else self.size.get(m[1], SCALARS.get(m[1])) if m else None
                if m and not m[2]:
                    n = 4                           # `unsigned m_x`
                count = 1
                for dim in re.findall(r"\[([^\]]*)\]", d):
                    try:
                        count *= int(eval(dim, {"__builtins__": {}}))
                    except Exception:               # a named constant
                        n = None
                if n is None or "?" in s or ":" in d:
                    size = None
                    break
                a = min(pack, 4 if pointer else self.align.get(m[1], min(n, 8)) if m[1] in self.size else min(n, 8))
                align = max(align, a)
                if union:
                    size = max(size, n * count)
                else:
                    size = (size + a - 1) // a * a + n * count
        if size is not None:
            if vptr and not self.virtuals.get(base):
                size, align = size + 4, max(align, 4)
            self.size[name] = (size + align - 1) // align * align
            self.align[name] = align
        self.virtuals[name] = virtuals

    align = defaultdict(lambda: 4)

    def param(self, text):
        """Param of one parameter as written in the source."""
        text = text.split("=")[0]
        const = "const" in text
        words = re.findall(r"\w+|[*&\[]", text)
        words = [w for w in words if w not in ("const", "struct", "class", "enum", "unsigned", "signed")] or ["int"]
        depth = sum(w in "*&[" for w in words)
        return self.make(words[0], depth, const)

    def make(self, name, depth, const):
        size = SCALARS.get(name) or self.size.get(name)
        if depth:
            if depth > 1:
                size = 4
            text = depth == 1 and name in ("char", "wchar_t")
            size = 0 if name == "void" or text else (size or 0) + 3 >> 2
            return Param(1, M32, size, not const and not text and 0 < size, text)
        size = size or 4
        return Param(size + 3 >> 2, {1: 0xff, 2: 0xffff}.get(size, M32), 0, False, False)


def split_commas(s):
    return [x for x in s.split(",") if x.strip()] or [""]


# ---------------------------------------------------------------- decorated names
class Demangler:
    """Signature from the decorated name of a function (only what VC6 emits for these sources)."""
    BASIC = {"C": "char", "D": "char", "E": "char", "F": "short", "G": "short", "H": "int", "I": "int", "J": "int",
             "K": "int", "M": "float", "N": "double", "O": "double", "X": "void"}
    EXTENDED = {"J": "__int64", "K": "__int64", "N": "bool"}

    def __init__(self, sym, types):
        self.s, self.i, self.types, self.names, self.args = sym, 0, types, [], []

    def next(self):
        self.i += 1
        return self.s[self.i - 1]

    def name(self):
        """A qualified name up to its @@."""
        parts = []
        while self.s[self.i] != "@":
            if self.s[self.i].isdigit():
                parts.append(self.names[int(self.next())])
            else:
                j = self.s.index("@", self.i)
                parts.append(self.s[self.i:j])
                self.i = j + 1
                if len(self.names) < 10 and parts[-1] not in self.names:
                    self.names.append(parts[-1])
        self.i += 1
        return parts

    def type(self):
        """(name, pointer depth, const)"""
        c = self.next()
        if c == "_":
            return self.EXTENDED[self.next()], 0, False
        if c in self.BASIC:
            return self.BASIC[c], 0, False
        if c in "UVT":
            return self.name()[0], 0, False
        if c == "W":
            self.next()
            self.name()
            return "int", 0, False
        if c == "?":                    # class by value
            self.next()
            return self.type()
        if c in "PQRSA":
            cv = self.next()
            if cv.isdigit():            # pointer to a function
                self.next()
                self.type()
                self.params()
                return "void", 1, True
            if self.s[self.i] == "Y":   # pointer to an array
                self.i += 1
                for _ in range(self.number()):
                    self.number()
            name, depth, _ = self.type()
            return name, depth + 1, cv in "BD"
        raise ValueError(c)

    def number(self):
        c = self.next()
        if c.isdigit():
            return int(c) + 1
        v = 0
        while c != "@":
            v, c = v * 16 + ord(c) - 65, self.next()
        return v

    def params(self):
        """([(name, depth, const)], variadic) up to the end of the list and the Z after it."""
        out, back = [], self.args
        if self.s[self.i] == "X":
            self.i += 2
            return out, False
        while self.s[self.i] not in "@Z":
            if self.s[self.i].isdigit():
                out.append(back[int(self.next())])
                continue
            start = self.i
            out.append(self.type())
            if self.i - start > 1 and len(back) < 10:
                back.append(out[-1])
        variadic = self.next() == "Z"
        self.i += 1
        return out, variadic

    def signature(self):
        s = self.s
        if s.startswith("??"):
            self.i = 4 if s[2] == "_" else 3
        else:
            self.i = 1
            j = s.index("@")
            self.names.append(s[1:j])
            self.i = j + 1
        self.name()
        access = self.next()
        if access not in "YSCK":        # not static: const of this
            self.next()
        convention = self.next()
        if self.s[self.i] == "@":
            self.i += 1
            ret = ("void", 0, False)
            by_value = False
        else:
            by_value = self.s[self.i] == "?"
            ret = self.type()
        raw, variadic = self.params()
        params = [self.types.make(*p) for p in raw]
        r = self.types.make(*ret)
        if by_value or (ret[1] == 0 and r.n > 2):
            params.insert(0, Param(1, M32, r.n, True, False))
            return Sig(convention, "p", M32, params, variadic)
        kind = "i" if ret[1] else {"void": "v", "float": "f", "double": "f"}.get(ret[0], "i")
        if s[:3] in ("??0", "??4"):
            kind = "i"
        return Sig(convention, kind, r.mask, params, variadic)


def demangle(sym, types):
    try:
        return Demangler(sym, types).signature()
    except (ValueError, IndexError, KeyError):
        return None


# ---------------------------------------------------------------- module
class Module:
    """The original DLL and everything that gives its addresses a name."""
    DECL = re.compile(r"^\s*(.*?)(~?\w+(?:::~?\w+)*|(?:\w+::)*operator\s*[^\w\s(]+)\s*\(([^;{]*)\)[^;(]*[;{].*?\b0x([0-9a-fA-F]{8})\b")

    GLOBAL_NOTE = re.compile(r"^// *GLOBAL: *(\w+) +0x([0-9a-fA-F]+).*\n[^\n;=(]*?(\w+)(?: *\[[^\]]*\])* *[;=(]", re.M)

    def __init__(self, mod):
        self.mod = mod
        self.pe = PE(os.path.join(ROOT, "orig", MODULE_FILES[mod]))
        self.base = base = self.pe.image_base
        self.sections = {s.name: (base + s.va, base + s.va + s.vsize) for s in self.pe.sections}
        self.text = self.sections[".text"]
        self.image_end = max(hi for _, hi in self.sections.values())
        self.iat = {}                       # address of the slot -> fake address of the function
        self.imports = {}                   # fake address -> name
        for i, (rva, name) in enumerate(sorted(self.pe.imports().items())):
            self.iat[base + rva] = IMPORT + 4 * i
            self.imports[IMPORT + 4 * i] = name.split("!")[1] if "!#" not in name else name.replace("!", "")
        self.slot, self.bare = {}, None         # name -> address of the slot; the same by undecorated name
        for a, t in self.iat.items():
            self.slot.setdefault(ORDINALS.get(self.imports[t], self.imports[t]), a)
        self.outputs = {}                   # (callee, argument) -> it only writes there, see emutest.py
        self.size, self.known = {}, defaultdict(set)    # function sizes; symbol -> addresses
        for r in csv.DictReader(open(os.path.join(ROOT, "data", mod, "functions.csv"))):
            self.size[int(r["address"], 16)] = int(r["size"])
            if r["name"][:1] in ("?", "_"):
                self.known[r["name"]].add(int(r["address"], 16))
        self.exports = dict(self.known)
        self.notes = {a: (kind, name, path) for kind, a, name, path, _ in annotations(mod)}
        self.objs, self.stems = {}, defaultdict(list)
        for a, (kind, name, path) in self.notes.items():
            self.stems[self.stem(path)].append(a)
        self.symbol = {}                    # annotated address -> its symbol in the .obj
        self.local = defaultdict(dict)      # stem -> {symbol: address} seen in matching functions
        for stem, addrs in self.stems.items():
            self.learn(stem, addrs)
        self.globals = {}                   # name of a variable with a GLOBAL note -> address
        for path in glob.glob(os.path.join(ROOT, "src", mod, "**", "*.[ch]*"), recursive=True):
            for m in self.GLOBAL_NOTE.finditer(open(path, encoding="utf-8", errors="replace").read()):
                if m[1] == mod.upper():
                    self.globals[m[3]] = int(m[2], 16)
        self.decls = {}
        self.ret_cache = {}

    @staticmethod
    def stem(path):
        return os.path.splitext(os.path.basename(path))[0].lower()

    def obj(self, stem):
        if stem not in self.objs:
            path = os.path.join(ROOT, "build", self.mod, stem + ".obj")
            self.objs[stem] = RefObj(path) if os.path.exists(path) else None
        return self.objs[stem]

    def learn(self, stem, addrs):
        """Find each annotated function in the .obj; a matching one tells the addresses of what it refers to."""
        o = self.obj(stem)
        if not o:
            return
        funcs = [s for s in o.symbols if s[2] > 0 and s[3] & 0x20]
        taken = set()       # overloads with equal code: the file has them in the same order as the notes
        for addr in addrs:
            prefixes = mangled_prefixes(self.notes[addr][1])
            best = None
            for sym in funcs:
                if not any(sym[0].startswith(p) for p in prefixes):
                    continue
                sec = o.sections[sym[2] - 1]
                code = o.data[sec["ptr"] + sym[1]:sec["ptr"] + sec["size"]]
                orig = self.pe.read(addr - self.base, len(code)) or b""
                refs = list(o.refs(sym[2], sym[1]))
                mask = {off + j for off, *_ in refs for j in range(4)}
                diff = sum(x != y for i, (x, y) in enumerate(zip(code, orig)) if i not in mask)
                score = (diff + abs(len(code) - self.size.get(addr, len(code)))) / (len(code) or 1)
                score += 1e-9 * (sym[0] in taken)
                if best is None or score < best[0]:
                    best = score, sym[0], orig, refs, diff
            if not best:
                continue
            self.symbol[addr] = best[1]
            taken.add(best[1])
            self.local[stem][best[1]] = addr
            self.known[best[1]].add(addr)
            if best[4]:
                continue
            for off, rtype, addend, sym in best[3]:
                raw = struct.unpack_from("<I", best[2], off)[0]
                target = (raw - addend + (addr + off + 4 if rtype == 0x14 else 0)) & M32
                if not sym[0].startswith(("$", "_$E", "__real@", "??_C@")):        # names used again in every file
                    self.local[stem].setdefault(sym[0], target)
                    self.known[sym[0]].add(target)

    def declarations(self, path):
        """{qualified name: [(address, parameter text)]} of the `name(...); // 0xADDR` lines of one file."""
        if path not in self.decls:
            out = self.decls[path] = defaultdict(list)
            cls = None
            for line in open(path, encoding="utf-8", errors="replace"):
                m = re.match(r"\s*(?:class|struct)\s+(?:__declspec\(\w+\)\s*)?(\w+)[^;]*$", line)
                if m:
                    cls = m[1]
                if line.startswith("}"):
                    cls = None
                m = self.DECL.match(line)
                if m and m[2] not in ("if", "while", "for", "switch", "return"):
                    inside = cls and line[:1].isspace() and "::" not in m[2]
                    out[(cls + "::" if inside else "") + m[2].replace(" ", "")].append((int(m[4], 16), m[3]))
        return self.decls[path]

    def variable(self, sym):
        """Address of a global variable, from its name or its note."""
        g = GLOBAL.match(sym)
        return int(g[1], 16) if g else self.globals.get(re.split("@@[23]", sym)[0].lstrip("?_").split("@")[0])

    def resolve(self, sym, path, called=()):
        """Original address of a symbol used in the source file `path`, or None."""
        variable = self.variable(sym)
        if variable:
            return variable
        if sym.startswith("__imp_"):
            name = sym[6:]
            near = self.slots_by_bare_name().get(source_name(name)) if name[0] == "?" else None
            if near and name not in self.slot:      # of several overloads the one with the same parameters
                name = max(near, key=lambda n: len(os.path.commonprefix([n[::-1], name[::-1]])))
            return self.slot.get(name) or self.slot.get(re.sub(r"^_|@\d+$", "", name))
        found = self.local[self.stem(path)].get(sym)
        if found:
            return found
        if sym[0] == "?" and len(self.exports.get(sym, ())) == 1:
            return next(iter(self.exports[sym]))
        name = source_name(sym)
        folder = os.path.dirname(path)
        if name and sym[:3] != "??_":
            headers = glob.glob(os.path.join(folder, "*.h"))
            others = [] if sym in self.known else glob.glob(os.path.join(folder, "*.cpp"))
            for files in ([path], headers, others):
                cands = {a: p for f in files for a, p in self.declarations(f).get(name, ())}
                if len(cands) > 1:
                    sig = demangle(sym, Types.of(path))
                    n = len(sig.params) - (sig.ret == "p") if sig else None
                    fit = {a: p for a, p in cands.items() if n == len(split_commas(p)) - (p.strip() in ("", "void"))}
                    cands = {a: p for a, p in (fit or cands).items() if a in called} or fit or cands
                    if sym.startswith("??4"):       # copying an object is not assigning a text
                        copy = re.search(r"@@Q\w{2}A[AB][VU]\w+@@A[AB]", sym) is not None
                        cands = {a: p for a, p in cands.items() if ("&" in p) == copy} or cands
                elif cands and sym.startswith("??0") and (sig := demangle(sym, Types.of(path))) \
                        and len(sig.params) != sum(q.strip() not in ("", "void") for q in split_commas(*cands.values())):
                    cands = {}          # only another constructor has an address
                if cands:
                    return next(iter(cands))
        addrs = self.known.get(sym, ())
        near = [a for a in addrs if a in called]
        return (near or sorted(addrs) or [None])[0]

    def slots_by_bare_name(self):
        """Decorated names of the imported functions: for declarations with a wrong type."""
        if self.bare is None:
            self.bare = defaultdict(list)
            for name in self.slot:
                self.bare[source_name(name)].append(name)
        return self.bare

    def pop(self, addr):
        """Bytes of arguments that the original function at addr removes."""
        if addr not in self.ret_cache:
            self.ret_cache[addr] = 0
            size = self.size.get(addr, 400)
            last = None
            for ins in md.disasm(self.pe.read(addr - self.base, size) or b"", addr):
                last = ins
                if ins.mnemonic == "ret":
                    self.ret_cache[addr] = ins.operands[0].imm if ins.operands else 0
                    break
            else:
                if last and last.mnemonic == "jmp" and last.operands[0].type == x86.X86_OP_IMM:
                    self.ret_cache[addr] = self.pop(last.operands[0].imm & M32)
        return self.ret_cache[addr]


def source_name(sym):
    """class::name of a decorated name."""
    m = re.match(r"\?\?([01])(\w+)@@", sym)
    if m:
        return "%s::%s%s" % (m[2], "~" * (m[1] == "1"), m[2])
    m = re.match(r"\?(\w+)@(?:(\w+)@)?@", sym)
    if m:
        return (m[2] + "::" if m[2] else "") + m[1]
    m = re.match(r"\?\?(_?[0-9A-Z])(?:(\w+)@)?@", sym)
    for op, code in OPER_CODES.items():
        if m and code == m[1]:
            return (m[2] + "::" if m[2] else "") + "operator" + op
    return re.sub(r"@\d+$", "", sym[1:]) if sym[:1] == "_" else None


def import_signature(name, types):
    if name[:1] == "?":
        return demangle(name, types)
    if name in WIN32:
        return Sig("G", "i", M32, [VALUE] * WIN32[name], False)
    return c_signature("_" + name)


def c_signature(sym):
    """Signature of an undecorated C symbol, if known."""
    m = re.match(r"_(\w+)@(\d+)$", sym)
    if m:
        return Sig("G", "i", M32, [VALUE] * (int(m[2]) // 4), False)
    n = CRT.get(sym[1:])
    return None if n is None else Sig("A", "i", M32, [VALUE] * n, False)


# ---------------------------------------------------------------- the recompiled function
class Linked:
    """One .obj laid out at OWN with its relocations applied; annotated functions resolve to the original."""

    def __init__(self, module, addr):
        path = module.notes[addr][2]
        self.obj = o = module.obj(module.stem(path))
        self.symbol = module.symbol.get(addr) if o else None
        if not self.symbol:
            raise LookupError("not in build/%s/*.obj" % module.mod)
        self.start, self.data, self.names, self.unresolved = [], [], {}, {}
        at = OWN + 0x40
        for s in o.sections:
            self.start.append(at)
            at += (s["size"] + 0x3f) & ~0xf
        self.end = at
        own = {n: self.start[sec - 1] + v for n, v, sec, t in o.symbols if sec > 0}
        self.names = {a: n for n, a in own.items()}
        self.entry = own[self.symbol]
        sec = next(s[2] for s in o.symbols if s[0] == self.symbol and s[2] > 0) - 1
        self.stop = self.start[sec] + o.sections[sec]["size"]
        lo, hi = addr, addr + module.size[addr]
        called = {i.operands[0].imm & M32 for i in md.disasm(module.pe.read(lo - module.base, hi - lo), lo)
                  if i.mnemonic in ("call", "jmp") and i.operands[0].type == x86.X86_OP_IMM}
        self.symbols = {}                       # address -> symbol, for signatures
        cache = {}

        def address(sym):
            name, value, sec, typ = sym
            if name in cache:
                return cache[name]
            if name == self.symbol:                 # recursion
                a = addr
                self.symbols[a] = name
            elif name == "__except_list":           # fs:[0], absolute symbol of the C library
                a = 0
            elif sec > 0 and not typ & 0x20:
                a = module.variable(name) or self.start[sec - 1] + value
            else:
                a = module.resolve(name, path, called)
                if a is None and sec > 0:
                    a = own[name]
                if a is None:
                    a = UNRESOLVED + 4 * len(self.unresolved)
                    self.unresolved[a] = name
                self.symbols.setdefault(a, name)
            cache[name] = a
            return a
        for i, s in enumerate(o.sections):
            d = bytearray(o.data[s["ptr"]:s["ptr"] + s["size"]]) if s["ptr"] else bytearray(s["size"])
            self.data.append(d)
            if s["name"].startswith((".debug", ".drectve", ".xdata")):
                continue
            for k in range(s["nrel"]):
                va, idx, rtype = struct.unpack_from("<IIH", o.data, s["relptr"] + 10 * k)
                a = address(o.byidx[idx]) + struct.unpack_from("<I", d, va)[0]
                if rtype in (6, 0x14):
                    struct.pack_into("<I", d, va, (a - (self.start[i] + va + 4 if rtype == 0x14 else 0)) & M32)

    def read(self, a, n):
        """n bytes at a, or up to the end of the section; None outside."""
        lo, hi = 0, len(self.start)
        while hi - lo > 1:
            mid = (lo + hi) // 2
            lo, hi = (mid, hi) if self.start[mid] <= a else (lo, mid)
        return bytes(self.data[lo][a - self.start[lo]:a - self.start[lo] + n]) if a >= self.start[lo] else None


# ---------------------------------------------------------------- control flow and stack balance
class Flow:
    """Basic blocks of one function with their effect on esp, and the arguments its indirect calls remove."""

    def __init__(self, read, lo, hi, pop_of, guesses):
        """read(a, n) -> bytes; pop_of(call target) -> bytes or None; guesses(vtable offset) -> likely dwords"""
        self.read, self.lo, self.hi = read, lo, hi
        self.edges = set()                  # (address of the jump, taken or target)
        self.blocks = {}                    # start -> (effects, successors)
        self.iat_regs = defaultdict(set)    # register -> slots loaded into it
        self.sites = {}                     # address of an indirect call -> (popped dwords, pushed since the last call)
        self.cleanup = {}                   # address of a call -> dwords the caller removes after it
        self.calls = {}                     # address of a direct call -> target
        self.float_result = set()           # calls whose result is taken from the x87 stack
        self.solved = True
        todo = [lo]
        while todo:
            a = todo.pop()
            if a not in self.blocks and lo <= a < hi:
                self.blocks[a] = self.block(a, pop_of)
                todo += self.blocks[a][1]
        self.solve(pop_of, guesses)

    TAKES_FLOAT = re.compile(r"f(st|com|ucom|add|sub|mul|div|chs|abs|sqrt|xch|patan|i?st|isub|iadd|imul|idiv)")

    def block(self, a, pop_of):
        effects, site, last = [], None, None
        for ins in md.disasm(self.read(a, self.hi - a), a):
            m, o, after = ins.mnemonic, ins.operands, ins.address + ins.size
            reg = [ins.reg_name(p.reg) if p.type == x86.X86_OP_REG else None for p in o]
            if site and m[0] == "f" and m[:4] not in ("fnst", "fsts", "fldc"):
                if self.TAKES_FLOAT.match(m):
                    self.float_result.add(site)
                site = None
            if m in ("push", "pop"):
                effects.append((m, 4 if m == "push" else -4))
            elif m == "pushfd":
                effects.append(("push", 4))
            elif m == "popfd":
                effects.append(("pop", -4))
            elif m in ("add", "sub") and reg[0] == "esp" and o[1].type == x86.X86_OP_IMM:
                effects.append(("esp", -o[1].imm if m == "add" else o[1].imm))
                if last and m == "add":
                    self.cleanup.setdefault(last, o[1].imm // 4)
            elif m == "mov" and reg == ["ebp", "esp"]:
                effects.append(("save", 0))
            elif m == "leave" or m == "mov" and reg == ["esp", "ebp"]:
                effects.append(("restore", -4 if m == "leave" else 0))
            elif m == "lea" and reg[0] == "esp":
                base = ins.reg_name(o[1].mem.base)
                effects.append(("restore", -o[1].mem.disp) if base == "ebp" else ("esp", -o[1].mem.disp))
            elif reg[:1] == ["esp"]:
                effects.append(("unknown", 0))
            if m == "mov" and reg[0] and o[1].type == x86.X86_OP_MEM and not o[1].mem.base and not o[1].mem.index:
                self.iat_regs[reg[0]].add(o[1].mem.disp & M32)
            if m == "call":
                site = last = ins.address
                if o[0].type == x86.X86_OP_IMM:
                    self.calls[ins.address] = o[0].imm & M32
                effects.append(("call", ins.address, self.target(o[0], ins), o[0].mem.disp
                                if o[0].type == x86.X86_OP_MEM and o[0].mem.base else None))
            elif m == "ret":
                effects.append(("ret", 0))
                return effects, []
            elif m == "jmp":
                if o[0].type == x86.X86_OP_IMM:
                    t = o[0].imm & M32
                    if self.lo <= t < self.hi:
                        return effects, [t]
                    self.calls[ins.address] = t
                    return effects + [("tail", ins.address, t)], []
                if o[0].type == x86.X86_OP_MEM and o[0].mem.index:
                    table, targets = o[0].mem.disp & M32, []
                    while len(targets) < 1024:
                        raw = self.read(table + 4 * len(targets), 4)
                        t = struct.unpack("<I", raw)[0] if raw and len(raw) == 4 else 0
                        if not self.lo <= t < self.hi:
                            break
                        targets.append(t)
                    self.edges |= {(ins.address, t) for t in targets}
                    return effects, targets
                return effects + [("ret", 0)], []
            elif m[0] == "j":
                self.edges |= {(ins.address, 0), (ins.address, 1)}
                return effects, [after, o[0].imm & M32]
            if after in self.blocks:
                return effects, [after]
        return effects, []

    @staticmethod
    def target(o, ins):
        if o.type == x86.X86_OP_IMM:
            return o.imm & M32
        if o.type == x86.X86_OP_MEM and not o.mem.base and not o.mem.index:
            return "slot", o.mem.disp & M32
        return ("reg", ins.reg_name(o.reg)) if o.type == x86.X86_OP_REG else None

    def solve(self, pop_of, guesses):
        """Choose what each indirect call removes so that every path to a block, and to ret, has one depth."""
        options, choice, order = {}, {}, []

        def candidates(site, target, offset, pushed, depth):
            if isinstance(target, tuple) and target[0] == "reg":
                pops = {pop_of(("slot", s)) for s in self.iat_regs[target[1]]} - {None}
                if len(pops) == 1:
                    return [pops.pop() // 4]
            likely = [n for n in guesses(offset) if 4 * n <= depth] if offset is not None else []
            rest = [pushed] + list(range(pushed - 1, -1, -1)) + list(range(pushed + 1, 12))
            return likely + [n for n in rest if n not in likely and 4 * n <= depth]

        def walk():
            """None if the choices are consistent, else the sites on the path to the conflict."""
            depth_at = {self.lo: (0, 0, 0)}
            stack = [(self.lo, ())]
            done = set()
            while stack:
                a, path = stack.pop()
                if a in done or a not in self.blocks:
                    continue
                done.add(a)
                depth, saved, pushed = depth_at[a]
                for e in self.blocks[a][0]:
                    if e[0] == "call":
                        pop = pop_of(e[2])
                        if pop is None:
                            if e[1] not in options:
                                options[e[1]] = candidates(e[1], e[2], e[3], pushed, depth)
                                choice[e[1]] = 0
                                order.append(e[1])
                            opts = options[e[1]]
                            pop = 4 * opts[choice[e[1]]] if opts else 0
                            self.sites[e[1]] = pop // 4, min(pushed, self.cleanup.get(e[1], pushed))
                            path += (e[1],)
                        depth -= pop
                        pushed = 0
                    elif e[0] == "save":
                        saved = depth
                    elif e[0] == "restore":
                        depth = saved + e[1]
                    elif e[0] in ("ret", "tail"):
                        if depth:
                            return path
                    elif e[0] == "unknown":
                        self.solved = False
                        return None
                    else:
                        depth += e[1]
                        pushed = max(0, pushed + (1 if e[0] == "push" else -1 if e[0] == "pop" else 0))
                    if depth < 0:
                        return path
                for t in self.blocks[a][1]:
                    if t not in depth_at:
                        depth_at[t] = depth, saved, pushed
                        stack.append((t, path))
                    elif depth_at[t][0] != depth:
                        return path
            return None
        for _ in range(4000):
            path = walk()
            if path is None:
                return
            for site in reversed(path):             # next alternative of the nearest call on that path
                if choice[site] + 1 < len(options[site]):
                    choice[site] += 1
                    break
                choice[site] = 0
            else:
                break
            at = order.index(site)
            for s in order[at + 1:]:                # what was found later depends on it
                del options[s], choice[s]
            del order[at + 1:]
        self.solved = False
