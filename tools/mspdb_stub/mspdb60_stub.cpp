// Fail-fast stand-in for MSPDB60.DLL.
//
// VC6 SP5 cl/c1/c1xx/c2/link statically import these symbols but only call
// them for debug info / minimal rebuild (/Zi, /Gm, /DEBUG). Every stub prints
// its name and terminates the process, so a successful build proves none of
// them ran. Signatures only need to reproduce the decorated export names.
// Build: tools\mspdb_stub\build.cmd <output-dir>
#include <windows.h>

static void fail(const char *name)
{
    DWORD n;
    HANDLE h = GetStdHandle(STD_ERROR_HANDLE);
    WriteFile(h, "mspdb60 stub called: ", 21, &n, NULL);
    WriteFile(h, name, lstrlenA(name), &n, NULL);
    WriteFile(h, "\r\n", 2, &n, NULL);
    ExitProcess(99);
}

extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID) { return TRUE; }

#define EXP extern "C" __declspec(dllexport)
#define STUB(name) { fail(#name); return 0; }

// plain C exports
EXP int __cdecl ILModGetIL()                 STUB(ILModGetIL)
EXP int __cdecl ILModGetILVer()              STUB(ILModGetILVer)
EXP int __cdecl ILModRelease()               STUB(ILModRelease)
EXP int __cdecl ILStoreGetILMod()            STUB(ILStoreGetILMod)
EXP int __cdecl ILStoreOpen()                STUB(ILStoreOpen)
EXP int __cdecl ILStoreRelease()             STUB(ILStoreRelease)
EXP int __cdecl PDBClose()                   STUB(PDBClose)
EXP int __cdecl PDBCommit()                  STUB(PDBCommit)
EXP int __cdecl PDBExportValidateInterface() STUB(PDBExportValidateInterface)
EXP int __cdecl PDBOpen()                    STUB(PDBOpen)
EXP int __cdecl PDBOpenStream()              STUB(PDBOpenStream)
EXP int __cdecl PDBQueryLastError()          STUB(PDBQueryLastError)
// The compiler uses this checksum for object file contents, so it is real:
// reflected CRC-32 (poly 0xEDB88320) without pre/post inversion, as in
// microsoft-pdb langapi/shared/crc32.h.
EXP unsigned long __cdecl SigForPbCb(const unsigned char *pb, size_t cb, unsigned long sig)
{
    static unsigned long table[256];
    static int init;
    if (!init) {
        for (unsigned long i = 0; i < 256; i++) {
            unsigned long c = i;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? (c >> 1) ^ 0xEDB88320UL : c >> 1;
            table[i] = c;
        }
        init = 1;
    }
    while (cb-- > 0)
        sig = (sig >> 8) ^ table[(sig & 0xff) ^ *pb++];
    return sig;
}
EXP int __cdecl StreamAppend()               STUB(StreamAppend)
EXP int __cdecl StreamQueryCb()              STUB(StreamQueryCb)
EXP int __cdecl StreamRead()                 STUB(StreamRead)
EXP int __cdecl StreamRelease()              STUB(StreamRelease)
EXP int __cdecl StreamReplace()              STUB(StreamReplace)
EXP int __cdecl TruncStFromSz()              STUB(TruncStFromSz)
EXP int __cdecl TypesQueryTiForCVRecordEx()  STUB(TypesQueryTiForCVRecordEx)

// __stdcall C exports (_name@argbytes)
EXP int __stdcall MREDrvFFilesOutOfDate(int, int)              STUB(MREDrvFFilesOutOfDate)
EXP int __stdcall MREDrvFRelease(int)                          STUB(MREDrvFRelease)
EXP int __stdcall MREDrvFSuccessfulCompile(int, int, int, int) STUB(MREDrvFSuccessfulCompile)
EXP int __stdcall MREDrvFUpdateTargetFile(int, int, int)       STUB(MREDrvFUpdateTargetFile)
EXP int __stdcall MREDrvOneTimeInit(int)                       STUB(MREDrvOneTimeInit)
EXP int __stdcall MREFClose(int, int)                          STUB(MREFClose)
EXP int __stdcall MREFOpenByName(int, int, int, int, int, int) STUB(MREFOpenByName)
EXP int __stdcall MREQueryMreDrv(int, int)                     STUB(MREQueryMreDrv)

// C++ static members
struct MreToPdb;
struct __declspec(dllexport) MREngine {
    static int __stdcall FOpen(MREngine **, MreToPdb *, int, int);
};
struct __declspec(dllexport) PDB {
    static int __cdecl OpenEx(char *, char *, unsigned long, long, long *, char[], PDB **);
    static int __cdecl OpenValidate3(const char *, const char *, long *, char[], char[],
                                     unsigned long *, unsigned long *, PDB **);
};
struct __declspec(dllexport) ILStore { static int __cdecl open(PDB *, int, ILStore **); };
struct __declspec(dllexport) NameMap { static int __cdecl open(PDB *, int, NameMap **); };

int __stdcall MREngine::FOpen(MREngine **, MreToPdb *, int, int) STUB(MREngine::FOpen)
int PDB::OpenEx(char *, char *, unsigned long, long, long *, char[], PDB **) STUB(PDB::OpenEx)
int PDB::OpenValidate3(const char *, const char *, long *, char[], char[],
                       unsigned long *, unsigned long *, PDB **) STUB(PDB::OpenValidate3)
int ILStore::open(PDB *, int, ILStore **) STUB(ILStore::open)
int NameMap::open(PDB *, int, NameMap **) STUB(NameMap::open)
