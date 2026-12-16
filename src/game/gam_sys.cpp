// game.dll - thin Win32 / CRT wrappers.
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>

struct s_GAM_listItem {
    unsigned char _00[0x3c];
    int m_3c;                       // +0x3c
};

class c_GAM_list {
public:
    int Set3c(unsigned int i, int v);               // 0x10021ce0

    unsigned long _00;
    s_GAM_listItem **m_items;       // +0x04
    unsigned long _08;
    unsigned int m_count;           // +0x0c
};

// FUNCTION: GAME 0x10021ce0
int c_GAM_list::Set3c(unsigned int i, int v)
{
    if (i >= m_count)
        return 0;
    m_items[i]->m_3c = v;
    return 1;
}

// FUNCTION: GAME 0x10022f90
HANDLE GAM_CreateFile(const char *name)
{
    HANDLE h = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, 0, NULL);
    return h == INVALID_HANDLE_VALUE ? NULL : h;
}

// FUNCTION: GAME 0x10023000
BOOL GAM_CloseHandle(HANDLE h) { return CloseHandle(h); }

// FUNCTION: GAME 0x10023130
void *GAM_Alloc(unsigned int n) { return operator new(n); }

// FUNCTION: GAME 0x10023140
void GAM_Free(void *p)
{
    if (p)
        operator delete(p);
}

// FUNCTION: GAME 0x10023370
int GAM_sprintf(char *buf, const char *fmt, ...)
{
    return vsprintf(buf, fmt, (va_list)(&fmt + 1));
}

int GAM_10022010(int a, int b);                     // 0x10022010
int GAM_10021e80(int a, int b, int c);              // 0x10021e80
int GAM_10021ef0(int a, int b, int c, int d);       // 0x10021ef0

// FUNCTION: GAME 0x100233d0
int GAM_100233d0(int a, int b) { return GAM_10022010(a, b); }

// FUNCTION: GAME 0x10023540
int GAM_10023540(int a, int b, int c) { return GAM_10021e80(a, b, c); }

// FUNCTION: GAME 0x10023560
int GAM_10023560(int a, int b, int c, int d) { return GAM_10021ef0(a, b, c, d); }

// FUNCTION: GAME 0x100236d0
HANDLE GAM_CreateEvent() { return CreateEventA(NULL, TRUE, FALSE, NULL); }

// FUNCTION: GAME 0x100238e0
HKEY GAM_RegCreate(const char *key)
{
    if (!key)
        return NULL;
    HKEY h;
    return RegCreateKeyA(HKEY_LOCAL_MACHINE, key, &h) == ERROR_SUCCESS ? h : NULL;
}

// FUNCTION: GAME 0x10023910
HKEY GAM_RegOpen(const char *key)
{
    HKEY h;
    return RegOpenKeyA(HKEY_LOCAL_MACHINE, key, &h) == ERROR_SUCCESS ? h : NULL;
}

// FUNCTION: GAME 0x10023940
LONG GAM_RegClose(HKEY h) { return RegCloseKey(h); }

// FUNCTION: GAME 0x10023990
int GAM_wcslen(const unsigned short *s)
{
    int n = 0;
    if (!s)
        return 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}
