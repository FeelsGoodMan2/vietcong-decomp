// logs.dll: report of one exception record chain in the unhandled exception file. See log_sw97_4.cpp.
#include <windows.h>
#include <string.h>

// IMAGEHLP_MODULE of the old imagehlp.h
struct s_IMAGEHLP_MODULE {
    DWORD SizeOfStruct;         // +0x00
    DWORD BaseOfImage;          // +0x04
    DWORD ImageSize;            // +0x08
    DWORD TimeDateStamp;        // +0x0c
    DWORD CheckSum;             // +0x10
    DWORD NumSyms;              // +0x14
    DWORD SymType;              // +0x18
    char ModuleName[32];        // +0x1c
    char ImageName[256];        // +0x3c
    char LoadedImageName[256];  // +0x13c
};

extern "C" {
__declspec(dllimport) BOOL __stdcall SymInitialize(HANDLE hProcess, LPSTR UserSearchPath, BOOL fInvadeProcess);
__declspec(dllimport) DWORD __stdcall SymGetModuleBase(HANDLE hProcess, DWORD dwAddr);
__declspec(dllimport) BOOL __stdcall SymGetModuleInfo(HANDLE hProcess, DWORD dwAddr, s_IMAGEHLP_MODULE *ModuleInfo);
}

extern HANDLE g_110cbaf4;
extern char g_110ce6ec[260];
extern char g_102411a0[8];      // empty string

void LOG_10139e30(void *f, char *fmt, ...); // 0x10139e30
int LOG_1013a780(void *f, void *a, unsigned long addr); // 0x1013a780

static __forceinline void WriteBuf(HANDLE h, char *s, int len)
{
    DWORD n = 0;
    WriteFile(h, s, len, &n, 0);
}

static __forceinline void NewLine(HANDLE h)
{
    char nl[2];
    nl[0] = 0xd;
    nl[1] = 0xa;
    WriteBuf(h, nl, 2);
}

// s is evaluated twice, as in the original
#define WRITELN(s) \
    if (g_110cbaf4 != INVALID_HANDLE_VALUE) { \
        WriteBuf(g_110cbaf4, s, strlen(s)); \
        NewLine(g_110cbaf4); \
    }

static __forceinline char *ExceptionName(DWORD code)
{
    switch (code) {
    case EXCEPTION_BREAKPOINT: return "Exception Breakpoint";
    case EXCEPTION_DATATYPE_MISALIGNMENT: return "Datatype Misalignment";
    case EXCEPTION_SINGLE_STEP: return "Single Step";
    case EXCEPTION_IN_PAGE_ERROR: return "In Page Error";
    case EXCEPTION_ACCESS_VIOLATION: return "Access Violation";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "Illegal Instruction";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "Array Bounds Exceeded";
    case EXCEPTION_FLT_DENORMAL_OPERAND: return "Float Denormal Operant";
    case EXCEPTION_INVALID_DISPOSITION: return "Invalid Disposition";
    case EXCEPTION_NONCONTINUABLE_EXCEPTION: return "Noncontinuable Exception";
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: return "Float Divide By Zero";
    case EXCEPTION_FLT_INEXACT_RESULT: return "Float Inexact Result";
    case EXCEPTION_FLT_INVALID_OPERATION: return "Float Invalid Operation";
    case EXCEPTION_FLT_OVERFLOW: return "Float Overflow";
    case EXCEPTION_FLT_STACK_CHECK: return "Float Stack Check";
    case EXCEPTION_FLT_UNDERFLOW: return "Float Underflow";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "Integer Divide By Zero";
    case EXCEPTION_INT_OVERFLOW: return "Integer Overflow";
    case EXCEPTION_PRIV_INSTRUCTION: return "Priv Instruction";
    case EXCEPTION_STACK_OVERFLOW: return "Stack Overflow";
    default: return "Unknown exception code";
    }
}

// FUNCTION: LOGS 0x1013a8e0
void LOG_1013a8e0(void *f, EXCEPTION_RECORD *r, int a)
{
    if (a) {
        WRITELN("- additional info ----------------");
    } else {
        HANDLE proc = GetCurrentProcess();
        DWORD addr = (DWORD)r->ExceptionAddress;
        if (SymInitialize(proc, "sex_g_path", TRUE)) {
            s_IMAGEHLP_MODULE mod;
            memset(&mod, 0, sizeof(mod));
            mod.SizeOfStruct = sizeof(mod);
            DWORD base = SymGetModuleBase(proc, addr);
            LOG_10139e30(f, "Module base: 0x%08X", base);
            LOG_10139e30(f, "Address: 0x%08X", addr);
            if (SymGetModuleInfo(proc, addr, &mod)) {
                char path[260];
                int len = strlen(g_110ce6ec);
                memcpy(path, g_110ce6ec, len);
                path[len] = '\\';
                strcpy(&path[len + 1], mod.ImageName);
                len = strlen(path);
                while (len && path[len] != '.')
                    len--;
                path[len++] = '.';
                path[len++] = 'm';
                path[len++] = 'a';
                path[len++] = 'p';
                path[len] = 0;
                if (LOG_1013a780(path, f, addr - base + 0x10000000)) {
                    LOG_10139e30(f, "Image name: %s", mod.ImageName);
                    LOG_10139e30(f, "Map file: %s", path);
                    goto type;
                } else {
                    WRITELN("Sym system failed");
                }
            } else {
                WRITELN("SymGetModuleInfo failed");
            }
        } else {
            WRITELN("SymInitialize failed");
        }
    }
    LOG_10139e30(f, "Address: 0x%08X", r->ExceptionAddress);
    LOG_1013a780(0, f, (DWORD)r->ExceptionAddress);
type:
    WRITELN(g_102411a0);
    WRITELN("- type -----------");
    WRITELN(ExceptionName(r->ExceptionCode));
    if (r->NumberParameters && r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        switch (r->ExceptionInformation[0]) {
        case 1:
            WRITELN(g_102411a0);
            WRITELN("- reason ---------");
            LOG_10139e30(f, "Write: 0x%08X", r->ExceptionInformation[1]);
            break;
        case 0:
            WRITELN(g_102411a0);
            WRITELN("- reason ---------");
            LOG_10139e30(f, "Read: 0x%08X", r->ExceptionInformation[1]);
            break;
        }
    }
    if (r->ExceptionFlags & EXCEPTION_NONCONTINUABLE) {
        WRITELN("Exception is noncontinuable");
    }
    if (r->ExceptionRecord)
        LOG_1013a8e0(f, r->ExceptionRecord, a + 1);
}
