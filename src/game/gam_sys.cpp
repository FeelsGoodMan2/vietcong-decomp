// game.dll - thin Win32 / CRT wrappers.
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "logs.h"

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

int GAM_101d573f(const char *s, const char *fmt, va_list ap); // 0x101d573f

// FUNCTION: GAME 0x10023390
int GAM_sscanf(const char *s, const char *fmt, ...) { return GAM_101d573f(s, fmt, (va_list)(&fmt + 1)); }

// FUNCTION: GAME 0x100233b0
int GAM_vsprintf(char *buf, const char *fmt, va_list ap) { return vsprintf(buf, fmt, ap); }

int GAM_100222b0(int a, int b, int c, int d);    // 0x100222b0

// FUNCTION: GAME 0x10023af0
int GAM_10023af0(int a, int b, int c, int d) { return GAM_100222b0(a, b, c, d); }

int GAM_10022420(int a, int b, int c, int d, int e);    // 0x10022420

// FUNCTION: GAME 0x10023b10
int GAM_10023b10(int a, int b, int c, int d, int e) { return GAM_10022420(a, b, c, d, e); }

int GAM_10022550(int a, int b, int c, int d);    // 0x10022550

// FUNCTION: GAME 0x10023b40
int GAM_10023b40(int a, int b, int c, int d) { return GAM_10022550(a, b, c, d); }

int GAM_10022600(int a, int b, int c);    // 0x10022600

// FUNCTION: GAME 0x10023b60
int GAM_10023b60(int a, int b, int c) { return GAM_10022600(a, b, c); }

int GAM_10022700(int a, int b, int c, int d);    // 0x10022700

// FUNCTION: GAME 0x10023b80
int GAM_10023b80(int a, int b, int c, int d) { return GAM_10022700(a, b, c, d); }

int GAM_100227f0(int a, int b);    // 0x100227f0

// FUNCTION: GAME 0x10023ba0
int GAM_10023ba0(int a, int b) { return GAM_100227f0(a, b); }

int GAM_100229e0(int a, int b, int c);    // 0x100229e0

// FUNCTION: GAME 0x10023bc0
int GAM_10023bc0(int a, int b, int c) { return GAM_100229e0(a, b, c); }

int GAM_10022af0(int a, int b, int c);    // 0x10022af0

// FUNCTION: GAME 0x10023c40
int GAM_10023c40(int a, int b, int c) { return GAM_10022af0(a, b, c); }

int GAM_10022ba0(int a, int b, int c);    // 0x10022ba0

// FUNCTION: GAME 0x10023c70
int GAM_10023c70(int a, int b, int c) { return GAM_10022ba0(a, b, c); }

int GAM_10022cb0(int a, int b);    // 0x10022cb0

// FUNCTION: GAME 0x10023c90
int GAM_10023c90(int a, int b) { return GAM_10022cb0(a, b); }

int GAM_10022d90(int a, int b, int c);    // 0x10022d90

// FUNCTION: GAME 0x10023cb0
int GAM_10023cb0(int a, int b, int c) { return GAM_10022d90(a, b, c); }

int GAM_10022e90(int a);    // 0x10022e90

// FUNCTION: GAME 0x10023cd0
int GAM_10023cd0(int a) { return GAM_10022e90(a); }

// FUNCTION: GAME 0x10023c60
int GAM_Delete(void *p)
{
    operator delete(p);
    return 0;
}

// FUNCTION: GAME 0x10023ce0
unsigned int GAM_Random(unsigned int n) { return (unsigned int)(rand() * n) >> 15; }

// FUNCTION: GAME 0x10023cf0
float GAM_fsqrt(float x)
{
    float r;
    __asm {
        fld x
        fsqrt
        fstp r
    }
    return r;
}

// FUNCTION: GAME 0x10023d10
float GAM_fsin(float x)
{
    float r;
    __asm {
        fld x
        fsin
        fstp r
    }
    return r;
}

// FUNCTION: GAME 0x10023d30
float GAM_fcos(float x)
{
    float r;
    __asm {
        fld x
        fcos
        fstp r
    }
    return r;
}

class c_GAM_224320 {
public:
    c_GAM_224320();                                 // 0x10023eb0

    unsigned char _000[0x24c];
    int m_24c;                      // +0x24c
    int m_250;                      // +0x250
    int m_254;                      // +0x254
};

// FUNCTION: GAME 0x10023eb0
c_GAM_224320::c_GAM_224320()
{
    m_250 = 0;
    m_254 = 0;
    m_24c = 0;
}

// FUNCTION: GAME 0x100896b0
int GAM_100896b0(unsigned long magic) { return 0; }

// GLOBAL: GAME 0x1071cbac
extern int g_1071cbac;
// GLOBAL: GAME 0x1071c228
int g_1071c228;

// FUNCTION: GAME 0x10102360
int *GAM_10102360() { return g_1071cbac ? &g_1071c228 : NULL; }

extern HANDLE g_heap;

class c_GAM_heapBuf {
public:
    void Free();                                    // 0x10102610

    void *m_00;
};

// FUNCTION: GAME 0x10102610
void c_GAM_heapBuf::Free()
{
    if (m_00) {
        HeapFree(g_heap, 0, m_00);
        m_00 = NULL;
    }
}

class c_GAM_cursor {
public:
    int Next();                                     // 0x10102630
    unsigned int Get04();                           // 0x10102d30
    unsigned int Get0c();                           // 0x10102d40

    unsigned long _00;
    unsigned int m_04;              // +0x04
    unsigned long _08;
    unsigned int m_0c;              // +0x0c
};

// FUNCTION: GAME 0x10102630
int c_GAM_cursor::Next()
{
    unsigned int n = m_0c + 1;
    if (n < m_04) {
        m_0c = n;
        return 0;
    }
    return 13;
}

// FUNCTION: GAME 0x10102d30
unsigned int c_GAM_cursor::Get04() { return m_04; }

// FUNCTION: GAME 0x10102d40
unsigned int c_GAM_cursor::Get0c() { return m_0c; }

class c_GAM_reset1c {
public:
    int Reset();                                    // 0x10105100

    int m_00;
    unsigned char _04[0x18];
    int m_1c;                       // +0x1c
};

// FUNCTION: GAME 0x10105100
int c_GAM_reset1c::Reset()
{
    int r = m_00;
    m_1c = 0;
    return r;
}

class c_GAM_10109950 {
public:
    void Func_10109950(int a);                      // 0x10109950
    void Func_1010ab50();                           // 0x1010ab50
};

class c_GAM_101056c0 {
public:
    int Func_101056c0();                            // 0x101056c0

    unsigned char _00[0x24];
    c_GAM_10109950 *m_24;           // +0x24
};

// FUNCTION: GAME 0x101056c0
int c_GAM_101056c0::Func_101056c0()
{
    if (m_24) {
        m_24->Func_10109950(0);
        m_24->Func_1010ab50();
    }
    return 0;
}

class c_GAM_10110a70 {
public:
    int Func_10110a70(int a, int c, int d);         // 0x10110a70
};

// FUNCTION: GAME 0x10110a50
int GAM_10110a50(int a, c_GAM_10110a70 *b, int c, int d) { return b->Func_10110a70(a, c, d); }

class c_GAM_sndPl {
public:
    void Destroy();                                 // 0x10110d60

    unsigned char _00[0xc];
    unsigned long m_0c;             // +0x0c
    int m_10;                       // +0x10
};

// FUNCTION: GAME 0x10110d60
void c_GAM_sndPl::Destroy()
{
    SNDS_Player_Destroy(m_0c);
    GAM_10023cb0(m_10, 1, 0);
}

// GLOBAL: GAME 0x1071d030
int g_1071d030;

// FUNCTION: GAME 0x101112a0
void GAM_101112a0() { g_1071d030 = 0; }

class c_GAM_hradba {
public:
    int GetPath(char *buf);                         // 0x10111470

    int m_00;
};

// FUNCTION: GAME 0x10111470
int c_GAM_hradba::GetPath(char *buf)
{
    if (!m_00)
        return 0;
    sprintf(buf, "hradba\\versions\\HradBa%05d.cbf", m_00);
    return 1;
}

class c_GAM_cb {
public:
    void Call(int a);                               // 0x10112070
    void Set08(int v);                              // 0x101120e0
    int Step();                                     // 0x101120f0
    int Ready();                                    // 0x10112110

    int m_00;
    unsigned long _04;
    int m_08;                       // +0x08
    union {
        void (*m_fn)(int);          // +0x0c
        float m_f;
    };
};

// FUNCTION: GAME 0x10112070
void c_GAM_cb::Call(int a)
{
    if (m_fn)
        m_fn(a);
}

// FUNCTION: GAME 0x101120e0
void c_GAM_cb::Set08(int v) { m_08 = v; }

// FUNCTION: GAME 0x101120f0
int c_GAM_cb::Step()
{
    switch (m_00) {
    case 0:
        m_00 = 1;
    case 1:
        m_f = 0.1f;
        return 1;
    }
    return 0;
}

// GLOBAL: GAME 0x107bddf8
int g_107bddf8;
// GLOBAL: GAME 0x107bf210
int g_107bf210;

// FUNCTION: GAME 0x10112110
int c_GAM_cb::Ready()
{
    if (m_08 && !g_107bddf8 && !g_107bf210)
        return 1;
    return 0;
}
