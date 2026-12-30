// logs.dll: report file for an unhandled exception.
#include <windows.h>
#include <string.h>

extern HANDLE g_110cbaf4;

void LOG_10139e30(void *f, char *fmt, ...); // 0x10139e30
int LOG_1013a780(void *f, void *a, unsigned long addr); // 0x1013a780
void LOG_1013a8e0(void *f, EXCEPTION_RECORD *r, int a); // 0x1013a8e0

static __forceinline void Out(HANDLE h, const void *p, DWORD len)
{
    DWORD n = 0;
    WriteFile(h, p, len, &n, 0);
}

static __forceinline void NewLine(HANDLE h)
{
    char nl[2];
    nl[0] = 0xd;
    nl[1] = 0xa;
    Out(h, nl, 2);
}

static __forceinline void WriteLine(char *s)
{
    if (g_110cbaf4 != INVALID_HANDLE_VALUE) {
        Out(g_110cbaf4, s, strlen(s));
        NewLine(g_110cbaf4);
    }
}

// FUNCTION: LOGS 0x1013b3a0
int LOG_1013b3a0(EXCEPTION_POINTERS *ep, char *name)
{
    if (!ep)
        return 1;
    EXCEPTION_RECORD *r = ep->ExceptionRecord;
    CONTEXT *c = ep->ContextRecord;
    HANDLE h = CreateFileA(name, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE) {
        h = CreateFileA(name, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
                        FILE_ATTRIBUTE_NORMAL, 0);
    } else {
        LONG high = 0;
        SetFilePointer(h, 0, &high, FILE_END);
        char nl1[2];
        nl1[0] = 0xd;
        nl1[1] = 0xa;
        DWORD n1 = 0;
        WriteFile(h, nl1, 2, &n1, 0);
        char nl2[2];
        nl2[0] = 0xd;
        nl2[1] = 0xa;
        DWORD n2 = 0;
        WriteFile(h, nl2, 2, &n2, 0);
    }
    g_110cbaf4 = h;
    if (h != INVALID_HANDLE_VALUE) {
        WriteLine(" Unhandeled Exception");
        WriteLine("======================");
        WriteLine(" ");
        WriteLine(" ");
        WriteLine(" ");
        WriteLine("- Caused in ----------------------");
    }
    LOG_1013a8e0(0, r, 0);
    unsigned long ret = *(unsigned long *)c->Esp;
    WriteLine(" ");
    WriteLine("- Called from (maybe) ------------");
    LOG_1013a780(0, 0, ret);
    WriteLine(" ");
    WriteLine("- Registers ----------------------");
    WriteLine(" ");
    LOG_10139e30(0, "EAX=%08x CS=%08x EIP=%08x EFL=%08x", c->Eax, c->SegCs, c->Eip, c->EFlags);
    LOG_10139e30(0, "EBX=%08x SS=%08x ESP=%08x EBP=%08x", c->Ebx, c->SegSs, c->Esp, c->Ebp);
    LOG_10139e30(0, "ECX=%08x DS=%08x ESI=%08x  FS=%08x", c->Ecx, c->SegDs, c->Esi, c->SegFs);
    LOG_10139e30(0, "EDX=%08x ES=%08x EDI=%08x  GS=%08x", c->Edx, c->SegEs, c->Edi, c->SegGs);
    WriteLine(" ");
    if (g_110cbaf4 != INVALID_HANDLE_VALUE) {
        WriteLine("----------------------------------");
        if (g_110cbaf4 != INVALID_HANDLE_VALUE)
            CloseHandle(g_110cbaf4);
    }
    return 1;
}
