// logs.dll: exception report lines, system info, high resolution timing.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

extern "C" {
__declspec(dllimport) DWORD __stdcall UnDecorateSymbolName(LPCSTR name, LPSTR out, DWORD len, DWORD flags);
}

extern HANDLE g_110cbaf4;

int LOG_1013a630(char *name, int a2, int a3, int a4, int a5); // 0x1013a630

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

// STUB: LOGS 0x10139e30 original copies varargs with inline asm, ours uses vsprintf
void LOG_10139e30(void *f, char *fmt, ...)
{
    char buf[128];
    va_list va;
    va_start(va, fmt);
    vsprintf(buf, fmt, va);
    va_end(va);
    WRITELN(buf);
}

// FUNCTION: LOGS 0x1013a780
int LOG_1013a780(void *f, void *a, unsigned long addr)
{
    char line[0x400];
    char name[0x400];
    if (LOG_1013a630((char *)f, (int)a, addr, (int)line, sizeof(line))) {
        int i = 0;
        while (line[i] && line[i] != ' ')
            i++;
        i++;
        char *p = &line[i];
        while (line[i] && line[i] != ' ')
            i++;
        line[i] = 0;
        UnDecorateSymbolName(p, name, sizeof(name), 0);
        WRITELN(name);
        return 1;
    }
    if (!f) {
        WRITELN("Unrecognized function");
    }
    return 0;
}
