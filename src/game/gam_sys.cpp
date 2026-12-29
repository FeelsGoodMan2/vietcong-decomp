// game.dll - thin Win32 / CRT wrappers.
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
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

static inline unsigned int GAM_WLen(unsigned short *ws)
{
    unsigned int n = 0;
    if (ws)
        while (ws[n])
            n++;
    return n;
}

// STUB: GAME 0x100233f0 register allocation (ws kept in esi)
int GAM_100233f0(int *out, unsigned short *ws)
{
    char *buf = (char *)operator new(GAM_WLen(ws) + 1);
    if (buf) {
        if (!ws) {
            *buf = 0;
        } else {
            char *d = buf - 1;
            unsigned short *s = ws - 1;
            unsigned short c;
            do {
                c = *++s;
                ++d;
                if (c & 0xff00)
                    *d = '?';
                else
                    *d = (char)c;
            } while (c);
        }
    }
    int r = GAM_10022010((int)&ws, (int)buf);
    operator delete(buf);
    *out = (int)ws;
    return r;
}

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

int GAM_10023cb0(int a, int b, int c);    // 0x10023cb0 (in gam_sml1.cpp: must not be inlined)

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
    ~c_GAM_224320();                                // 0x10023ea0

    unsigned char _000[0x24c];
    void *m_24c;                      // +0x24c
    int m_250;                      // +0x250
    int m_254;                      // +0x254
};

// FUNCTION: GAME 0x10023ea0
c_GAM_224320::~c_GAM_224320()
{
    operator delete(m_24c);
}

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

// called, not inlined, by GAM_SetSlotVal below
#pragma auto_inline(off)
// FUNCTION: GAME 0x10112070
void c_GAM_cb::Call(int a)
{
    if (m_fn)
        m_fn(a);
}
#pragma auto_inline(on)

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

// GLOBAL: GAME 0x10723318
int g_10723318[0x41];

// FUNCTION: GAME 0x10112700
void GAM_10112700() { memset(g_10723318, 0, sizeof(g_10723318)); }

// GLOBAL: GAME 0x107620f8
int g_107620f8;

// FUNCTION: GAME 0x10112730
void GAM_10112730() { g_107620f8 = 0; }

// GLOBAL: GAME 0x10776d20
int g_10776d20[0xc0];
// GLOBAL: GAME 0x10777020
int g_10777020;

// FUNCTION: GAME 0x10112740
void GAM_10112740()
{
    memset(g_10776d20, 0, sizeof(g_10776d20));
    g_10777020 = 0;
}

// GLOBAL: GAME 0x1020963c
int g_1020963c[1];
// GLOBAL: GAME 0x1071d8c0
int g_1071d8c0[1];

// FUNCTION: GAME 0x10112a30
void GAM_10112a30(int i) { g_1071d8c0[i] = g_1020963c[i]; }

// FUNCTION: GAME 0x10112a50
int GAM_10112a50(int i, int mode)
{
    float v;
    if (!mode) {
        v = (((float *)g_1071d8c0)[i] + 1.0f) * 0.5f;
        if (v > 1.0f)
            v = 1.0f;
    } else {
        v = ((float *)g_1071d8c0)[i] * 0.7f;
        if (v > 1.0f)
            v = 1.0f;
    }
    return (int)(v * 255.0f) << 24;
}

// GLOBAL: GAME 0x1075ca54
float g_1075ca54;
// GLOBAL: GAME 0x10768548
unsigned short g_10768548[1];
// GLOBAL: GAME 0x10763368
int g_10763368;

// FUNCTION: GAME 0x10115ef0
void GAM_10115ef0()
{
    g_1075ca54 = 0.0f;
    g_10768548[0] = 0;
    g_10763368 = 0;
}

// FUNCTION: GAME 0x10115f10
void GAM_10115f10(const unsigned short *s)
{
    wcscpy(g_10768548, s);
    g_10763368 = 0;
    g_1075ca54 = 4.0f;
}

// FUNCTION: GAME 0x10115f40
void GAM_10115f40(int v)
{
    g_10763368 = v;
    g_1075ca54 = 4.0f;
}

// GLOBAL: GAME 0x107687a0
int g_107687a0;
// GLOBAL: GAME 0x1071dae0
int g_1071dae0;

// FUNCTION: GAME 0x10118040
int GAM_10118040() { return g_107687a0 != 0; }

// FUNCTION: GAME 0x10118050
int GAM_10118050()
{
    if (g_1071dae0 || g_107687a0)
        return 1;
    return 0;
}

#include "sc_types.h"

// GLOBAL: GAME 0x10770e88
s_SC_MP_hud g_10770e88;

// FUNCTION: GAME 0x1011aa00
void GAM_1011aa00(const s_SC_MP_hud *p) { g_10770e88 = *p; }

// FUNCTION: GAME 0x1011aa20
void GAM_1011aa20(s_SC_MP_hud *p) { *p = g_10770e88; }

class c_GAM_pair2 {
public:
    void Clear();                                   // 0x1011bbb0

    int m_00, m_04;
};

// FUNCTION: GAME 0x1011bbb0
void c_GAM_pair2::Clear()
{
    m_00 = 0;
    m_04 = 0;
}

// GLOBAL: GAME 0x10777430
int g_10777430;
// GLOBAL: GAME 0x10777434
int g_10777434;
// GLOBAL: GAME 0x10777438
int g_10777438;

// FUNCTION: GAME 0x1011df20
void GAM_1011df20()
{
    GAM_SAV_Extend(&g_10777430, 4);
    GAM_SAV_Extend(&g_10777434, 4);
    GAM_SAV_Extend(&g_10777438, 4);
}

// GLOBAL: GAME 0x10777340
int g_10777340;

// FUNCTION: GAME 0x1011e890
void SC_HUD_DisableRadar(int v) { g_10777340 = v; }

// GLOBAL: GAME 0x1075cda4
int g_1075cda4;
// GLOBAL: GAME 0x1075cda0
int g_1075cda0;

// FUNCTION: GAME 0x1011ed30
void GAM_1011ed30() { g_1075cda4 = 3; }

// FUNCTION: GAME 0x1011ed40
int GAM_1011ed40() { return g_1075cda0 != 0; }

// GLOBAL: GAME 0x1077735c
float g_1077735c[6];

// FUNCTION: GAME 0x1011ed50
void GAM_1011ed50(unsigned int i)
{
    if (i < 6)
        g_1077735c[i] = 2.0f;
}

// GLOBAL: GAME 0x10209684
float g_10209684;
// GLOBAL: GAME 0x10770e80
float g_10770e80;
// GLOBAL: GAME 0x10768540
float g_10768540;

// FUNCTION: GAME 0x1011ed70
void GAM_1011ed70() { g_10770e80 = g_10209684 * 0.5f; }

// FUNCTION: GAME 0x1011ed90
void GAM_1011ed90() { g_10768540 = g_10209684 * 0.5f; }

// GLOBAL: GAME 0x10209734
int g_10209734;
// GLOBAL: GAME 0x10770e84
int g_10770e84;

// FUNCTION: GAME 0x10122e50
void GAM_10122e50() { g_10770e84 = g_10209734; }

// GLOBAL: GAME 0x1075cde0
s_SC_MP_hud g_1075cde0;

// FUNCTION: GAME 0x101259c0
void SC_MP_HUD_SetTabInfo(const s_SC_MP_hud *p) { g_1075cde0 = *p; }

// GLOBAL: GAME 0x10776914
int g_10776914;
// GLOBAL: GAME 0x1076874c
int g_1076874c;
// GLOBAL: GAME 0x10776d1c
int g_10776d1c;
// GLOBAL: GAME 0x10768544
int g_10768544;

// FUNCTION: GAME 0x10125dd0
void SC_MP_HUD_SelectPl(int a, int b)
{
    g_10776914 = a;
    g_1076874c = b;
}

// FUNCTION: GAME 0x10125df0
void SC_HUD_RadarShowPlayer(int a, int b)
{
    g_10776d1c = a;
    g_10768544 = b;
}

class c_GAM_740f28 {
public:
    void Func_101b4b30();                           // 0x101b4b30
};

// GLOBAL: GAME 0x10740f28
c_GAM_740f28 g_10740f28;

// FUNCTION: GAME 0x101264b0
void GAM_101264b0() { g_10740f28.Func_101b4b30(); }

class c_GAM_104 {
public:
    void Clear();                                   // 0x10126d30

    int v[0x41];
};

// FUNCTION: GAME 0x10126d30
void c_GAM_104::Clear() { memset(this, 0, sizeof(*this)); }

// GLOBAL: GAME 0x1075c278
float g_1075c278;
// GLOBAL: GAME 0x10777d30
int g_10777d30;

// FUNCTION: GAME 0x10127160
int GAM_10127160()
{
    if (g_1075c278 > 0.0f && !g_10777d30)
        return 1;
    return 0;
}

// GLOBAL: GAME 0x10209624
float g_10209624;

// FUNCTION: GAME 0x10127190
void GAM_10127190() { g_10209624 = -1.0f; }

class c_GAM_setters {
public:
    void Set00(int v);            // 0x10127b70
    void Set04(int v);            // 0x10127b80
    void Set0c(int v);            // 0x10127b90
    void Set10(int v);            // 0x10127ba0
    void Set18(int v);            // 0x10127bb0
    void Set1c(int v);            // 0x10127bc0
    void Set38(int v);            // 0x10127bf0
    void Set3c(int v);            // 0x10127c00
    void Set4c(int v);            // 0x10127c10
    void Set50(int v);            // 0x10127c20
    void Set20(int a, int b);                       // 0x10127bd0

    int m_00;                    // +0x00
    int m_04;                    // +0x04
    unsigned char _08[0x4];
    int m_0c;                    // +0x0c
    int m_10;                    // +0x10
    unsigned char _14[0x4];
    int m_18;                    // +0x18
    int m_1c;                    // +0x1c
    int m_20;                    // +0x20
    int m_24;                    // +0x24
    unsigned char _28[0x10];
    int m_38;                    // +0x38
    int m_3c;                    // +0x3c
    unsigned char _40[0xc];
    int m_4c;                    // +0x4c
    int m_50;                    // +0x50
};

// FUNCTION: GAME 0x10127b70
void c_GAM_setters::Set00(int v) { m_00 = v; }

// FUNCTION: GAME 0x10127b80
void c_GAM_setters::Set04(int v) { m_04 = v; }

// FUNCTION: GAME 0x10127b90
void c_GAM_setters::Set0c(int v) { m_0c = v; }

// FUNCTION: GAME 0x10127ba0
void c_GAM_setters::Set10(int v) { m_10 = v; }

// FUNCTION: GAME 0x10127bb0
void c_GAM_setters::Set18(int v) { m_18 = v; }

// FUNCTION: GAME 0x10127bc0
void c_GAM_setters::Set1c(int v) { m_1c = v; }

// FUNCTION: GAME 0x10127bf0
void c_GAM_setters::Set38(int v) { m_38 = v; }

// FUNCTION: GAME 0x10127c00
void c_GAM_setters::Set3c(int v) { m_3c = v; }

// FUNCTION: GAME 0x10127c10
void c_GAM_setters::Set4c(int v) { m_4c = v; }

// FUNCTION: GAME 0x10127c20
void c_GAM_setters::Set50(int v) { m_50 = v; }

// FUNCTION: GAME 0x10127bd0
void c_GAM_setters::Set20(int a, int b)
{
    m_20 = a;
    m_24 = b;
}

class c_GAM_range2 {
public:
    int InRange();                                  // 0x101281f0

    unsigned char _00[0xc];
    float m_0c;                     // +0x0c
    float m_10;                     // +0x10
};

// FUNCTION: GAME 0x101281f0
int c_GAM_range2::InRange()
{
    if (!(m_10 < m_0c))
        return 1;
    return 0;
}

class c_GAM_bufs {
public:
    void Free();                                    // 0x10128280

    unsigned char _00[0x40];
    void *m_40;                     // +0x40
    unsigned long _44;
    void *m_48;                     // +0x48
};

// FUNCTION: GAME 0x10128280
void c_GAM_bufs::Free()
{
    if (m_48)
        operator delete(m_48);
    if (m_40)
        operator delete(m_40);
}

// GLOBAL: GAME 0x1077816c
float g_1077816c;

static inline double GAM_FRand() { return rand() * (1.0f / 32767.0f); }

// FUNCTION: GAME 0x10128a10
void GAM_10128a10() { g_1077816c = (float)(rand() * (1.0f / 32767.0f)) * 20.0f; }

class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
    void Toggle08();                                // 0x10128ca0

    unsigned long _00;
    int m_04;                       // +0x04
    int m_08;                       // +0x08
};

// FUNCTION: GAME 0x10128c80
void c_GAM_cam::SetMode(int m)
{
    if (m != m_04) {
        COM_SPO_CameraTeleported();
        m_04 = m;
    }
}

// FUNCTION: GAME 0x10128ca0
void c_GAM_cam::Toggle08() { m_08 = !m_08; }

struct s_GAM_5c {
    unsigned char _00[0x14];
    float m_14;                     // +0x14
};

class c_GAM_313f0 {
public:
    float Get5c14();                                // 0x101313f0

    unsigned char _00[0x5c];
    s_GAM_5c *m_5c;                 // +0x5c
};

// FUNCTION: GAME 0x101313f0
float c_GAM_313f0::Get5c14() { return m_5c->m_14; }

class c_GAM_34300 {
public:
    void Set0c(int v);                              // 0x10134300
    int Get0c();                                    // 0x10134310
    int *Ptr14();                                   // 0x10134320

    unsigned char _00[0xc];
    int m_0c;                       // +0x0c
    unsigned long _10;
    int m_14;                       // +0x14
};

// FUNCTION: GAME 0x10134300
void c_GAM_34300::Set0c(int v) { m_0c = v; }

// FUNCTION: GAME 0x10134310
int c_GAM_34300::Get0c() { return m_0c; }

// FUNCTION: GAME 0x10134320
int *c_GAM_34300::Ptr14() { return &m_14; }

class c_GAM_d28b {
public:
    void Func_10135ba0();                           // 0x10135ba0
    void Init();                                    // 0x10135cc0
    void Set288(int a, int b);                      // 0x10135ce0
    void Clear228();                                // 0x101361a0
    void Func_10136670(int a);                      // 0x10136670

    int m_00;                       // +0x00
    unsigned long _04;
    int m_08;                       // +0x08
    float m_0c;                     // +0x0c
    int m_10;                       // +0x10
    unsigned char _14[0xc];
    int m_20;                       // +0x20
    unsigned char _24[0x204];
    int m_228;                      // +0x228
    unsigned char _22c[0xc];
    int m_238;                      // +0x238
    unsigned char _23c[0x4c];
    int m_288;                      // +0x288
    int m_28c;                      // +0x28c
};

// FUNCTION: GAME 0x10135ba0
void c_GAM_d28b::Func_10135ba0()
{
    if (m_00 == 1)
        m_238 = 1;
    else
        m_20 = 0;
}

// FUNCTION: GAME 0x10135cc0
void c_GAM_d28b::Init()
{
    m_08 = 2;
    m_0c = -1.0f;
    m_10 = 0;
    m_20 = 1;
}

// FUNCTION: GAME 0x10135ce0
void c_GAM_d28b::Set288(int a, int b)
{
    m_288 = a;
    m_28c = b;
}

// FUNCTION: GAME 0x101361a0
void c_GAM_d28b::Clear228() { m_228 = 0; }

// GLOBAL: GAME 0x10778448
int g_10778448;
// GLOBAL: GAME 0x1077844c
int g_1077844c;

// FUNCTION: GAME 0x101368b0
void GAM_101368b0() { g_1077844c = g_10778448 = 0; }

struct s_GAM_f2 {
    float a, b;
};

// GLOBAL: GAME 0x10209f80
s_GAM_f2 g_10209f80[1];
// GLOBAL: GAME 0x10779100
float g_10779100;
// GLOBAL: GAME 0x10779104
float g_10779104;

// FUNCTION: GAME 0x10139af0
void GAM_10139af0(int i)
{
    g_10779100 = g_10209f80[i].a;
    g_10779104 = g_10209f80[i].b;
}

class c_GAM_3b800 {
public:
    void Clear04();                                 // 0x1013b800

    unsigned long _00;
    int m_04;                       // +0x04
};

// FUNCTION: GAME 0x1013b800
void c_GAM_3b800::Clear04() { m_04 = 0; }

// GLOBAL: GAME 0x107943c8
int g_107943c8;
// GLOBAL: GAME 0x1079ca30
int g_1079ca30[0xc];
// GLOBAL: GAME 0x10797ddc
int g_10797ddc;
// GLOBAL: GAME 0x10796808
int g_10796808;

// FUNCTION: GAME 0x1013cc40
void GAM_1013cc40() { g_107943c8 = 0; }

// FUNCTION: GAME 0x1013cc50
void GAM_1013cc50() { memset(g_1079ca30, 0, sizeof(g_1079ca30)); }

// FUNCTION: GAME 0x1013cc70
void GAM_1013cc70() { g_10797ddc = 0; }

// FUNCTION: GAME 0x1013cc80
void GAM_1013cc80() { g_10796808 = 0; }

class c_GAM_d9e0 {
public:
    void Start(int v);                              // 0x1013d9e0
    void Func_1013d160();                           // 0x1013d160

    int m_00;
    unsigned char _04[0x10];
    int m_14;                       // +0x14
};

// FUNCTION: GAME 0x1013d9e0
void c_GAM_d9e0::Start(int v)
{
    m_14 = v;
    m_00 = 0;
    Func_1013d160();
}

// GLOBAL: GAME 0x107792a8
int g_mpClassLimits[40];

// FUNCTION: GAME 0x1013e2d0
void GAM_MP_ResetClassLimits() { memset(g_mpClassLimits, 0xff, sizeof(g_mpClassLimits)); }

// FUNCTION: GAME 0x1013e2f0
void GAM_MP_SRV_SetClassLimits(unsigned int i, int v)
{
    if (i >= 40)
        COM_message("GAM_MP_SRV_SetClassLimits(%d) out of range", i);
    else
        g_mpClassLimits[i] = v;
}

// GLOBAL: GAME 0x107967f8
int g_107967f8;
// GLOBAL: GAME 0x107967f0
int g_107967f0;
// GLOBAL: GAME 0x107967f4
int g_107967f4;

// FUNCTION: GAME 0x1013e340
void SC_MP_SRV_SetForceSide(int v) { g_107967f8 = v; }

// FUNCTION: GAME 0x1013e730
void SC_MP_AllowStPwD(int v) { g_107967f0 = v; }

// FUNCTION: GAME 0x1013e740
void SC_MP_AllowFriendlyFireOFF(int v) { g_107967f4 = v; }

// GLOBAL: GAME 0x107c0f58
int g_107c0f58;

struct s_GAM_e350 {
    void Set(int v);                                // 0x1013e350

    int m_00;
    int m_04;
    int m_08;
    char m_0c;
};

// FUNCTION: GAME 0x1013e350
void s_GAM_e350::Set(int v)
{
    if (g_107c0f58 == 8) {
        m_08 = 0;
        m_0c = 0;
        m_00 = 1;
        m_04 = v;
    }
}

// GLOBAL: GAME 0x107969d8
int g_107969d8[0x1ea];
// GLOBAL: GAME 0x107942f8
int g_107942f8[0xe];

// FUNCTION: GAME 0x1013e750
void GAM_1013e750()
{
    memset(g_107969d8, 0, sizeof(g_107969d8));
    memset(g_107942f8, 0, sizeof(g_107942f8));
}

struct s_GAM_f620 {
    void Set20(int a, int b, int c);                // 0x1013f620

    unsigned char _00[0x20];
    int m_20, m_24, m_28;
};

// FUNCTION: GAME 0x1013f620
void s_GAM_f620::Set20(int a, int b, int c)
{
    m_20 = a;
    m_24 = b;
    m_28 = c;
}

class c_GAM_49320 {
public:
    float Cur();                                    // 0x10149320
    void Init();                                    // 0x101493b0

    unsigned char _000[0x654];
    float m_654[5];                 // +0x654
    int m_668;                      // +0x668
};

// FUNCTION: GAME 0x10149320
float c_GAM_49320::Cur()
{
    float v = m_654[m_668];
    if (v <= 0.001f)
        return 1.0f;
    return v;
}

struct s_GAM_493b0 {
    void Init();                                    // 0x101493b0

    int m_00;
    int m_04;
    unsigned char _08[0x80];
    int m_88;                       // +0x88
    int m_8c;                       // +0x8c
};

// FUNCTION: GAME 0x101493b0
void s_GAM_493b0::Init()
{
    m_00 = 0;
    m_04 = 25;
    m_8c = 0;
    m_88 = 0;
}

// GLOBAL: GAME 0x107aeccc
int g_107aeccc;

// FUNCTION: GAME 0x1014b120
void GAM_1014b120() { g_107aeccc = 0; }

class c_GAM_79dfc8 {
public:
    void Func_10149350();                           // 0x10149350
};

// GLOBAL: GAME 0x1079dfc8
c_GAM_79dfc8 g_1079dfc8;

// FUNCTION: GAME 0x1014b140
void GAM_1014b140() { g_1079dfc8.Func_10149350(); }

// GLOBAL: GAME 0x107c03b0
int g_107c03b0;
// GLOBAL: GAME 0x107c06b4
int g_107c06b4;

// FUNCTION: GAME 0x1014b150
void GAM_1014b150() { g_107c06b4 = g_107c03b0 = 0; }

// FUNCTION: GAME 0x1014b320
unsigned int GAM_BitsToBytes(unsigned int n)
{
    if (n & 7)
        return (n >> 3) + 1;
    return n >> 3;
}

void GAM_1014b240(int a, int b, char *out, int c); // 0x1014b240

// FUNCTION: GAME 0x1014b370
char GAM_1014b370(int a, int b, int c)
{
    char r = 0;
    GAM_1014b240(a, b, &r, c);
    return r;
}

// GLOBAL: GAME 0x1020da7c
int g_1020da7c;

// FUNCTION: GAME 0x1014b580
void GAM_1014b580(int v) { g_1020da7c = v; }

struct s_GAM_cfc34 {
    unsigned char _00[0x8c];
    int m_8c;                       // +0x8c
};

struct s_GAM_cfc34e {
    unsigned char _00[0x70];
    s_GAM_cfc34 *m_70;              // +0x70
};

// GLOBAL: GAME 0x107cfc2c
unsigned int g_107cfc2c;
// GLOBAL: GAME 0x107cfc34
s_GAM_cfc34e **g_107cfc34;

// FUNCTION: GAME 0x10160930
int GAM_10160930(unsigned int i)
{
    if (i >= g_107cfc2c)
        return 0;
    s_GAM_cfc34 *p = g_107cfc34[i]->m_70;
    if (!p)
        return 0;
    return p->m_8c;
}

#pragma pack(push, 1)
struct s_GAM_msg5 {
    char m_type;
    int m_val;
};
#pragma pack(pop)

// GLOBAL: GAME 0x107bdc88
s_GAM_msg5 g_107bdc88;

int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

// FUNCTION: GAME 0x10161b00
int GAM_10161b00(int v)
{
    g_107bdc88.m_type = 0x3b;
    g_107bdc88.m_val = v;
    return GAM_1014b800(2, &g_107bdc88, 5, 1, 0);
}

// FUNCTION: GAME 0x10162300
void GNET_PROPS_Set_PcSide() { COM_message("GNET_PROPS_Set_PcSide"); }

class c_GAM_6d0f0 {
public:
    int Func_1016d0f0();                            // 0x1016d0f0

    int m_00;
    int m_04;                       // +0x04  0 all, 1 recorded, 2 downloaded: the title
    int _08[3];
    int m_14;                       // +0x14  title when m_04 is 0
    int _18[8];
    int *m_38;                      // +0x38  start of every page
    int *m_3c;                      // +0x3c  number of every page
    unsigned int m_40;              // +0x40
    unsigned int m_44;              // +0x44  current page
    int _48;
    int m_4c;                       // +0x4c
    int _50[3];
    int m_5c[5];                    // +0x5c  what the caller gets
    int m_70;                       // +0x70
    int _74;
    int m_78;                       // +0x78
    int m_7c;                       // +0x7c
    int m_80;                       // +0x80
};

// FUNCTION: GAME 0x1016d0f0
int c_GAM_6d0f0::Func_1016d0f0()
{
    switch (m_04) {
    case 0:
        m_70 = m_14;
        break;
    case 1:
        m_70 = (int)WTXT_Get(0x464);
        break;
    case 2:
        m_70 = (int)WTXT_Get(0x465);
        break;
    }
    if (m_44 < m_40) {
        if (m_3c)
            m_80 = m_3c[m_44];
        else
            m_80 = 0;
        m_78 = m_4c - m_80;
        m_7c = m_38[m_44];
    } else {
        m_80 = 0;
        m_78 = 0;
        m_7c = 0;
    }
    return (int)m_5c;
}

class c_GAM_6d580 {
public:
    int Func_1016d580();                            // 0x1016d580

    unsigned char _00[0xc];
    c_GAM_6d0f0 *m_0c;              // +0x0c
};

// FUNCTION: GAME 0x1016d580
int c_GAM_6d580::Func_1016d580()
{
    if (!m_0c)
        return 0;
    return m_0c->Func_1016d0f0();
}

// FUNCTION: GAME 0x1016e880
int GAM_1016e880(const unsigned char *s, int *out)
{
    if (*s >= 'n' && *s <= 'p') {
        *out = 2;
        return 0;
    }
    return 5;
}

struct s_GAM_1c7 {
    void Init(int v);                               // 0x1016e9e0

    int m_00;
    int m_04;
    int _08[5];
};

// FUNCTION: GAME 0x1016e9e0
void s_GAM_1c7::Init(int v)
{
    memset(this, 0, sizeof(*this));
    m_04 = v;
}

class c_GAM_plx {
public:
    void Inc334();                                  // 0x1016fc00
    void Clear6c0(int unused);                      // 0x101782e0
    int Get6b8(int *out);                           // 0x10178cd0

    unsigned char _000[0x334];
    int m_334;                      // +0x334
    unsigned char _338[0x380];
    int m_6b8;                      // +0x6b8
    int m_6bc;                      // +0x6bc
    int m_6c0;                      // +0x6c0
};

// FUNCTION: GAME 0x1016fc00
void c_GAM_plx::Inc334() { m_334++; }

// FUNCTION: GAME 0x101782e0
void c_GAM_plx::Clear6c0(int unused) { m_6c0 = 0; }

// FUNCTION: GAME 0x10178cd0
int c_GAM_plx::Get6b8(int *out)
{
    *out = m_6b8;
    return m_6bc;
}

// GLOBAL: GAME 0x107ae990
char g_107ae990;

// FUNCTION: GAME 0x101c0060
void SC_MP_SetSpectatorCameras(char v) { g_107ae990 = v; }

class c_GAM_776d20 {
public:
    int Func_101274b0(int a);                       // 0x101274b0
    int Func_101275b0(int a);                       // 0x101275b0
    int Func_10127680(int a, int b);                // 0x10127680
};

#define g_776d20obj ((c_GAM_776d20 *)g_10776d20)

// FUNCTION: GAME 0x101c01c0
int SC_MP_FpvMapSign_Load(int a) { return g_776d20obj->Func_101274b0(a); }

// FUNCTION: GAME 0x101c01d0
int SC_MP_FpvMapSign_Unload(int a) { return g_776d20obj->Func_101275b0(a); }

// FUNCTION: GAME 0x101c01e0
int SC_MP_FpvMapSign_Set(int a, int b) { return g_776d20obj->Func_10127680(a, b); }

// GLOBAL: GAME 0x1077811c
int g_1077811c;

// FUNCTION: GAME 0x101c0240
void SC_Set_RadioMan_RunDist(int v) { g_1077811c = v; }

// GLOBAL: GAME 0x10812678
int g_10812678[0x51c0];

// FUNCTION: GAME 0x101c1de0
void GAM_101c1de0() { memset(g_10812678, 0, sizeof(g_10812678)); }

class c_GAM_c2480 {
public:
    float Get();                                    // 0x101c2480
    float Func_10128cb0();                          // 0x10128cb0

    unsigned char _00[0x10];
    int m_10;                       // +0x10
};

// FUNCTION: GAME 0x101c2480
float c_GAM_c2480::Get()
{
    if (m_10)
        return Func_10128cb0();
    return 1.0f;
}

struct s_GAM_sav8 {
    void Extend();                                  // 0x101c2910
    void Get(char *buf, unsigned long &pos);        // 0x101c2930

    int m_00;
    int m_04;
};

// FUNCTION: GAME 0x101c2910
void s_GAM_sav8::Extend()
{
    GAM_SAV_Extend(&m_00, 4);
    GAM_SAV_Extend(&m_04, 4);
}

// GLOBAL: GAME 0x10826d80
int g_10826d80[0x1349];

// FUNCTION: GAME 0x101c2970
void GAM_101c2970() { memset(g_10826d80, 0, sizeof(g_10826d80)); }

struct s_GAM_c5770 {
    int Check();                                    // 0x101c5770

    unsigned int m_00;
};

// FUNCTION: GAME 0x101c5770
int s_GAM_c5770::Check()
{
    if (m_00 != 50)
        return m_00 <= 52;
    return 0;
}

struct s_GAM_c7950i {
    unsigned char _00[0x74];
    int m_74;                       // +0x74
};

struct s_GAM_c7950 {
    int Check();                                    // 0x101c7950

    s_GAM_c7950i *m_00;
    unsigned char _04[0xbc];
    unsigned int m_c0;              // +0xc0
    unsigned char _c4[0x20];
    int m_e4;                       // +0xe4
};

// FUNCTION: GAME 0x101c7950
int s_GAM_c7950::Check()
{
    if (m_00->m_74 != 12)
        return m_e4;
    return m_c0 >= 2;
}

struct s_GAM_cd420 {
    float Calc(float a);                            // 0x101cd420

    unsigned char _00[0x14];
    float m_14;                     // +0x14
    float m_18;                     // +0x18
};

// FUNCTION: GAME 0x101cd420
float s_GAM_cd420::Calc(float a) { return (float)pow(m_18, a * 0.1f) * m_14; }

struct s_GAM_cf730 {
    void Clear();                                   // 0x101cf730
    void Activate(int v);                           // 0x101cf700

    unsigned char _00[0xa4];
    int m_a4;                       // +0xa4
};

// FUNCTION: GAME 0x101cf730
void s_GAM_cf730::Clear() { m_a4 = 0; }

class c_GAM_ca890 {
public:
    int Func_101ca890(int a, int b, int c, int d);  // 0x101ca890
};

struct s_GAM_d07d0 {
    int Func_101d07d0();                            // 0x101d07d0

    unsigned char _00[0xa8];
    c_GAM_ca890 *m_a8;              // +0xa8
};

// FUNCTION: GAME 0x101d07d0
int s_GAM_d07d0::Func_101d07d0() { return m_a8->Func_101ca890(1, 0, 0, 0); }

struct s_GAM_n78 {
    s_GAM_n78 *m_parent;            // +0x00
    unsigned char _04[0x54];
    unsigned int m_58;              // +0x58
    unsigned char _5c[0x1c];
    int m_78;                       // +0x78
};

// FUNCTION: GAME 0x101d07f0
s_GAM_n78 *GAM_FindN78(s_GAM_n78 *p)
{
    while (!p->m_78) {
        if (p->m_58 & 8)
            return NULL;
        p = p->m_parent;
    }
    return p;
}

struct s_GAM_v3 {
    int x, y, z;
};

class c_GAM_iface {
public:
    virtual void Vpad0(); // +0x0
    virtual void Vpad1(); // +0x4
    virtual void Vpad2(); // +0x8
    virtual void Vpad3(); // +0xc
    virtual void Vpad4(); // +0x10
    virtual void Vpad5(); // +0x14
    virtual void Vpad6(); // +0x18
    virtual void Vpad7(); // +0x1c
    virtual void Vpad8(); // +0x20
    virtual void Vpad9(); // +0x24
    virtual void Vpad10(); // +0x28
    virtual void Vpad11(); // +0x2c
    virtual void Vpad12(); // +0x30
    virtual void Vpad13(); // +0x34
    virtual void Vpad14(); // +0x38
    virtual unsigned int GetWidth(); // +0x3c
    virtual unsigned int GetHeight(); // +0x40
    virtual void Vpad17(); // +0x44
    virtual void Vpad18(); // +0x48
    virtual void SetTitle(char *s); // +0x4c
    virtual void Vpad20(); // +0x50
    virtual void Vpad21(); // +0x54
    virtual void Vpad22(); // +0x58
    virtual void Vpad23(); // +0x5c
    virtual HWND V24(); // +0x60
    virtual HINSTANCE V25(); // +0x64
    virtual void Vpad26(); // +0x68
    virtual void Vpad27(); // +0x6c
    virtual s_GAM_v3 *V28(); // +0x70
    virtual void Vpad29(); // +0x74
    virtual void Vpad30(); // +0x78
    virtual void Vpad31(); // +0x7c
    virtual void Vpad32(); // +0x80
    virtual void Vpad33(); // +0x84
    virtual void Vpad34(); // +0x88
    virtual void Vpad35(); // +0x8c
    virtual void Vpad36(); // +0x90
    virtual void Vpad37(); // +0x94
    virtual void Vpad38(); // +0x98
    virtual void Vpad39(); // +0x9c
    virtual void Vpad40(); // +0xa0
    virtual void Vpad41(); // +0xa4
    virtual void Vpad42(); // +0xa8
    virtual void Vpad43(); // +0xac
    virtual void Vpad44(); // +0xb0
    virtual void Vpad45(); // +0xb4
    virtual void Vpad46(); // +0xb8
    virtual void Vpad47(); // +0xbc
    virtual void Vpad48(); // +0xc0
    virtual void Vpad49(); // +0xc4
    virtual void Vpad50(); // +0xc8
    virtual void Vpad51(); // +0xcc
    virtual void Vpad52(); // +0xd0
    virtual void Vpad53(); // +0xd4
    virtual void Vpad54(); // +0xd8
    virtual void Vpad55(); // +0xdc
    virtual void Vpad56(); // +0xe0
    virtual void Vpad57(); // +0xe4
    virtual void Vpad58(); // +0xe8
    virtual void Vpad59(); // +0xec
    virtual int V60(int a, int b, int c); // +0xf0
    virtual void Vpad61(); // +0xf4
    virtual void Vpad62(); // +0xf8
    virtual void Vpad63(); // +0xfc
    virtual int V64(int a, int b, int c); // +0x100
    virtual void Vpad65(); // +0x104
    virtual void Vpad66(); // +0x108
    virtual void Vpad67(); // +0x10c
    virtual void Vpad68(); // +0x110
    virtual void Vpad69(); // +0x114
    virtual void Vpad70(); // +0x118
    virtual void Vpad71(); // +0x11c
    virtual void Vpad72(); // +0x120
    virtual void Vpad73(); // +0x124
    virtual void Vpad74(); // +0x128
    virtual void Vpad75(); // +0x12c
    virtual void Vpad76(); // +0x130
    virtual void Vpad77(); // +0x134
    virtual void Vpad78(); // +0x138
    virtual void Vpad79(); // +0x13c
    virtual void Vpad80(); // +0x140
    virtual void Vpad81(); // +0x144
    virtual void Vpad82(); // +0x148
    virtual void Vpad83(); // +0x14c
    virtual void Vpad84(); // +0x150
    virtual void Vpad85(); // +0x154
    virtual void Vpad86(); // +0x158
    virtual void Vpad87(); // +0x15c
    virtual void Vpad88(); // +0x160
    virtual void Vpad89(); // +0x164
    virtual void Vpad90(); // +0x168
    virtual void Vpad91(); // +0x16c
    virtual void Vpad92(); // +0x170
    virtual void Vpad93(); // +0x174
    virtual void Vpad94(); // +0x178
    virtual void Vpad95(); // +0x17c
    virtual void Vpad96(); // +0x180
    virtual void Vpad97(); // +0x184
    virtual void Vpad98(); // +0x188
    virtual void Vpad99(); // +0x18c
    virtual void Vpad100(); // +0x190
    virtual int LoadTex(const char *name, int a, int b); // +0x194
    virtual void Vpad102(); // +0x198
    virtual void V103(int a); // +0x19c
    virtual void Vpad104(); // +0x1a0
    virtual void Vpad105(); // +0x1a4
    virtual void Vpad106(); // +0x1a8
    virtual void Vpad107(); // +0x1ac
    virtual void Vpad108(); // +0x1b0
    virtual void Vpad109(); // +0x1b4
    virtual void Vpad110(); // +0x1b8
    virtual void Vpad111(); // +0x1bc
    virtual void Vpad112(); // +0x1c0
    virtual void Vpad113(); // +0x1c4
    virtual void Vpad114(); // +0x1c8
    virtual void Vpad115(); // +0x1cc
    virtual void Vpad116(); // +0x1d0
    virtual void Vpad117(); // +0x1d4
    virtual void Vpad118(); // +0x1d8
    virtual void Vpad119(); // +0x1dc
    virtual void Vpad120(); // +0x1e0
    virtual void Vpad121(); // +0x1e4
    virtual void Vpad122(); // +0x1e8
    virtual void V123(int a); // +0x1ec
    virtual void Vpad124(); // +0x1f0
    virtual void Vpad125(); // +0x1f4
    virtual void Vpad126(); // +0x1f8
    virtual void LoadTexDB(const char *name); // +0x1fc
    virtual void ClearTexDB(); // +0x200
    virtual void Vpad129(); // +0x204
    virtual void Vpad130(); // +0x208
    virtual void Vpad131(); // +0x20c
    virtual void Vpad132(); // +0x210
    virtual void Vpad133(); // +0x214
    virtual void Vpad134(); // +0x218
    virtual void Vpad135(); // +0x21c
    virtual void Vpad136(); // +0x220
    virtual void Vpad137(); // +0x224
    virtual void Vpad138(); // +0x228
    virtual void Vpad139(); // +0x22c
    virtual void V140(char *name, int a, int b); // +0x230
    virtual void Vpad141(); // +0x234
    virtual void Vpad142(); // +0x238
    virtual void Vpad143(); // +0x23c
    virtual void Vpad144(); // +0x240
    virtual void Vpad145(); // +0x244
    virtual void Vpad146(); // +0x248
    virtual void Vpad147(); // +0x24c
    virtual void Vpad148(); // +0x250
    virtual void Vpad149(); // +0x254
    virtual void Vpad150(); // +0x258
    virtual void Vpad151(); // +0x25c
    virtual void Vpad152(); // +0x260
    virtual void Vpad153(); // +0x264
    virtual void Vpad154(); // +0x268
    virtual void Vpad155(); // +0x26c
    virtual void Vpad156(); // +0x270
    virtual void Vpad157(); // +0x274
    virtual void Vpad158(); // +0x278
    virtual void Vpad159(); // +0x27c
    virtual void Vpad160(); // +0x280
    virtual void Vpad161(); // +0x284
    virtual void V162(int *v); // +0x288
};

// GLOBAL: GAME 0x1077748c
c_GAM_iface *g_1077748c;
// GLOBAL: GAME 0x107792a4
int g_107792a4;

// FUNCTION: GAME 0x1013bd30
void GAM_1013bd30()
{
    g_107792a4 = 10;
    g_1077748c->V123(0);
}

// FUNCTION: GAME 0x101b9620
int SC_Fnt_GetWidth(int a, int b) { return g_1077748c->V60(0, b, a); }

// FUNCTION: GAME 0x101b9670
int SC_Fnt_GetWidthW(int a, int b) { return g_1077748c->V64(0, b, a); }

// FUNCTION: GAME 0x101bf180
void SC_GetCameraPos(s_GAM_v3 *out) { *out = *g_1077748c->V28(); }

// GLOBAL: GAME 0x1082ceb8
int g_1082ceb8;

// FUNCTION: GAME 0x101ce1c0
void GAM_101ce1c0()
{
    if (g_1082ceb8) {
        if (g_1077748c)
            g_1077748c->V103(g_1082ceb8);
        g_1082ceb8 = 0;
    }
}

// FUNCTION: GAME 0x10022fc0
HANDLE GAM_OpenFile(const char *name, unsigned char mode)
{
    DWORD access = 0;
    if (mode & 1)
        access = GENERIC_READ;
    if (mode & 2)
        access |= GENERIC_WRITE;
    HANDLE h = CreateFileA(name, access, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    return h == INVALID_HANDLE_VALUE ? NULL : h;
}

// FUNCTION: GAME 0x10023010
int GAM_DeleteFile(const char *name)
{
    const char *w = name;
    const char *v;
    if (!DeleteFileA(w)) {
        switch (GetLastError()) {
        case ERROR_FILE_NOT_FOUND:
            return 14;
        default:
            v = w;
        case ERROR_ACCESS_DENIED:
            return 255;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10023040
int GAM_ReadFile(HANDLE h, void *buf, DWORD n)
{
    DWORD got;
    if (!ReadFile(h, buf, n, &got, NULL))
        return 3;
    return ((got == n) - 1) & 13;
}

// FUNCTION: GAME 0x10023080
int GAM_WriteFile(HANDLE h, const void *buf, DWORD n)
{
    DWORD put;
    if (WriteFile(h, buf, n, &put, NULL) && put == n)
        return 0;
    GetLastError();
    return 3;
}

// FUNCTION: GAME 0x10023180
void GAM_ZeroMem(void *p, unsigned int n)
{
    __asm {
        xor eax, eax
        mov edi, p
        or edi, edi
        je done
        mov ebx, n
        mov ecx, ebx
        shr ecx, 2
        rep stosd
        and ebx, 3
        je done
        mov ecx, ebx
        rep stosb
done:
    }
}

// FUNCTION: GAME 0x100231b0
void GAM_CopyMem(void *dst, const void *src, unsigned int n)
{
    __asm {
        mov edi, dst
        or edi, edi
        je done
        mov esi, src
        or esi, esi
        je done
        mov ebx, n
        mov ecx, ebx
        shr ecx, 2
        rep movsd
        shr ebx, 1
        jae skip1
        movsb
skip1:
        shr ebx, 1
        jae done
        movsw
done:
    }
}

// FUNCTION: GAME 0x10023340
int GAM_StrLen(const char *s)
{
    int n;
    __asm {
        xor eax, eax
        mov n, eax
        mov edi, s
        or edi, edi
        je done
        mov ecx, 0xffffffff
        repne scasb
        mov n, 0xfffffffe
        sub n, ecx
done:
    }
    return n;
}

// FUNCTION: GAME 0x10023150
void GAM_FillMem(void *p, int elsz, unsigned int count, int value)
{
    __asm {
        mov edi, p
        or edi, edi
        je done
        mov ecx, count
        mov eax, value
        cmp elsz, 4
        je fill4
        cmp elsz, 2
        je fill2
        rep stosb
        jmp done
fill4:
        rep stosd
        jmp done
fill2:
        rep stosw
done:
    }
}

// FUNCTION: GAME 0x100231e0
void GAM_MoveMemBack(void *dst, const void *src, unsigned int n)
{
    __asm {
        pushf
        mov edi, dst
        or edi, edi
        je done
        add edi, n
        dec edi
        mov esi, src
        or esi, esi
        je done
        add esi, n
        dec esi
        mov ecx, n
        std
        rep movsb
done:
        popf
    }
}

// FUNCTION: GAME 0x10023210
int GAM_StrCpy(char *dst, const char *src)
{
    int n;
    __asm {
        mov n, 0
        mov edi, dst
        or edi, edi
        je done
        mov ebx, edi
        mov esi, src
        or esi, esi
        jne copy
        mov byte ptr [edi], 0
        jmp done
copy:
        mov al, [esi]
        mov [edi], al
        inc esi
        inc edi
        or al, al
        jne copy
        sub edi, ebx
        dec edi
        mov n, edi
done:
    }
    return n;
}

// FUNCTION: GAME 0x10023580
int GAM_StrUpr(char *s)
{
    int n;
    __asm {
        mov n, 0
        mov edi, s
        or edi, edi
        je done
        mov ecx, 0xffffffff
next:
        mov al, [edi]
        cmp al, 0x61
        jb skip
        cmp al, 0x7a
        ja skip
        sub byte ptr [edi], 0x20
skip:
        inc edi
        inc ecx
        or al, al
        jne next
        mov n, ecx
done:
    }
    return n;
}

// FUNCTION: GAME 0x10023610
int GAM_StrLwr(char *s)
{
    int n;
    __asm {
        mov n, 0
        mov edi, s
        or edi, edi
        je done
        mov ecx, 0xffffffff
next:
        mov al, [edi]
        cmp al, 0x41
        jb skip
        cmp al, 0x5a
        ja skip
        add byte ptr [edi], 0x20
skip:
        inc edi
        inc ecx
        or al, al
        jne next
        mov n, ecx
done:
    }
    return n;
}

// FUNCTION: GAME 0x10023650
int GAM_Wait(HANDLE h, DWORD ms)
{
    if (h != INVALID_HANDLE_VALUE) {
        if (ms == (DWORD)-1)
            ms = INFINITE;
        DWORD r = WaitForSingleObject(h, ms);
        if (r != WAIT_OBJECT_0)
            return (r != WAIT_TIMEOUT) + 2;
    }
    return 0;
}

// FUNCTION: GAME 0x10023690
int GAM_SetEvent(HANDLE h, int set)
{
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    if (set)
        return SetEvent(h) ? 0 : 3;
    return ResetEvent(h) ? 0 : 3;
}

// FUNCTION: GAME 0x100236e0
int GAM_CloseEvent(HANDLE h)
{
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    if (!h)
        return 3;
    return CloseHandle(h) ? 0 : 3;
}

static inline int GAM_WLen(const unsigned short *s)
{
    int n = 0;
    if (s)
        for (const unsigned short *p = s; *p; p++)
            n++;
    return n;
}

// STUB: GAME 0x100237c0 first wcslen test uses cx instead of imm 0
int GAM_RegSetWStr(HKEY k, const char *name, const unsigned short *str)
{
    DWORD empty = 0;
    if (!name)
        return 5;
    if (!str)
        str = (const unsigned short *)&empty;
    int n = 0;
    if (str) {
        if (*str) {
            const unsigned short *p = str;
            do {
                p++;
                n++;
            } while (*p);
        }
    }
    return RegSetValueExA(k, name, 0, REG_EXPAND_SZ, (const BYTE *)str, n * 2 + 2) ? 0xff : 0;
}

// FUNCTION: GAME 0x10023820
int GAM_RegSetDword(HKEY k, const char *name, DWORD v)
{
    if (!name)
        return 5;
    DWORD d = v;
    return RegSetValueExA(k, name, 0, REG_DWORD, (BYTE *)&d, 4) ? 0xff : 0;
}

// FUNCTION: GAME 0x10023860
int GAM_RegSetBin(HKEY k, const char *name, const BYTE *data, DWORD len)
{
    if (!name || !data)
        return 5;
    return RegSetValueExA(k, name, 0, REG_BINARY, data, len) ? 0xff : 0;
}

// FUNCTION: GAME 0x100238a0
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len)
{
    DWORD type;
    DWORD l = len;
    return RegQueryValueExA(k, name, 0, &type, data, &l) ? 0xff : 0;
}

// FUNCTION: GAME 0x10023950
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src)
{
    int n = -1;
    if (!dst)
        return 0;
    if (!src) {
        *dst = 0;
        return 0;
    }
    unsigned short c;
    do {
        n++;
        c = src[n];
        dst[n] = c;
    } while (c);
    return n;
}

// FUNCTION: GAME 0x100239b0
int GAM_StrToWcs(unsigned short *dst, const char *src)
{
    int n = -1;
    if (!dst)
        return 0;
    if (!src) {
        *dst = 0;
        return 0;
    }
    unsigned char c;
    do {
        n++;
        c = src[n];
        dst[n] = c;
    } while (c);
    return n;
}

// FUNCTION: GAME 0x100239f0
int GAM_WcsToStr(char *dst, const unsigned short *src)
{
    int n = -1;
    if (!dst)
        return 0;
    if (!src) {
        *dst = 0;
        return 0;
    }
    unsigned short c;
    do {
        n++;
        c = src[n];
        if (c & 0xff00)
            dst[n] = '?';
        else
            dst[n] = (char)c;
    } while (c);
    return n;
}

// FUNCTION: GAME 0x10023d50
float GAM_Trunc(float x)
{
    int old;
    int cw;
    float r;
    __asm {
        wait
        fnstcw word ptr cw
        mov ebx, cw
        mov old, ebx
        or cw, 0xc00
        fldcw word ptr cw
        fld x
        frndint
        fstp r
        fldcw word ptr old
    }
    return r;
}

// FUNCTION: GAME 0x10023d80
int GAM_Round(float x)
{
    int old;
    int cw;
    int r;
    __asm {
        wait
        fnstcw word ptr cw
        mov ebx, cw
        mov old, ebx
        and cw, 0xf3ff
        fldcw word ptr cw
        fld x
        fistp r
        fldcw word ptr old
    }
    return r;
}

void GAM_100eacf0(int a);                           // 0x100eacf0

// GLOBAL: GAME 0x1071bb88
int g_1071bb88;
// GLOBAL: GAME 0x1071bb64
unsigned long g_1071bb64;

void GAM_100e3e50();                                // 0x100e3e50

// FUNCTION: GAME 0x100e6830
void GAM_100e6830(int a)
{
    switch (g_1071bb88) {
    case 2:
        GAM_100eacf0(a);
    }
    GAM_100e3e50();
    if (g_1071bb64 != (unsigned long)-1)
        SNDS_Player_RenderFrame(g_1071bb64);
}

// GLOBAL: GAME 0x1071c270
int g_1071c270;
// GLOBAL: GAME 0x1071c890
int g_1071c890;

// FUNCTION: GAME 0x10102370
int *GAM_10102370(int i)
{
    if (!g_1071cbac)
        return NULL;
    if (!i)
        return &g_1071c270;
    return i == 1 ? &g_1071c890 : NULL;
}

class c_GAM_4f50 {
public:
    c_GAM_4f50(int a, int b);                       // 0x10104f50

    int m_00, m_04, m_08, m_0c;
    int m_10;
    int m_14, m_18, m_1c, m_20;
    int m_24, m_28;
};

// FUNCTION: GAME 0x10104f50
c_GAM_4f50::c_GAM_4f50(int a, int b)
{
    m_00 = 0;
    m_04 = 0;
    m_08 = 0;
    m_0c = 0;
    m_14 = 0;
    m_18 = 0;
    m_1c = 0;
    m_20 = 0;
    m_24 = b;
    m_28 = a;
}

struct s_GAM_ent20 {
    unsigned char _00[0x14];
};

class c_GAM_5110 {
public:
    int Get(unsigned int i, s_GAM_ent20 **out);     // 0x10105110

    unsigned int m_num;             // +0x00
    s_GAM_ent20 *m_items;           // +0x04
    unsigned char _08[0x14];
    int m_1c;                       // +0x1c
};

// FUNCTION: GAME 0x10105110
int c_GAM_5110::Get(unsigned int i, s_GAM_ent20 **out)
{
    m_1c = 0;
    if (i < m_num && m_items) {
        *out = &m_items[i];
        return 1;
    }
    return 0;
}

struct s_GAM_dwnld {
    void Exit();                                    // 0x101120b0

    int m_00;
    unsigned char _04[0x8];
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    unsigned long _14;
    int m_18;                       // +0x18
};

// FUNCTION: GAME 0x101120b0
void s_GAM_dwnld::Exit()
{
    if (m_18) {
        DWNLD_Exit();
        m_18 = 0;
    }
    m_0c = 0;
    m_00 = 0;
    m_10 = 0;
}

struct s_GAM_ent4c {
    int m_id;
    unsigned char _04[0x48];
};

// GLOBAL: GAME 0x1071d06c
unsigned int g_1071d06c;
// GLOBAL: GAME 0x1071d0bc
s_GAM_ent4c g_1071d0bc[1];

// FUNCTION: GAME 0x10118d80
int GAM_10118d80(int id)
{
    for (unsigned int i = 0; i < g_1071d06c; i++)
        if (g_1071d0bc[i].m_id == id)
            return 1;
    return 0;
}


// FUNCTION: GAME 0x101263f0
int GAM_PlaySound5(unsigned long id)
{
    return SNDS_PlaySound(0, id, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
}

class c_GAM_plx2 {
public:
    void Inc334();                                  // 0x1016fc00
    void Dec334();                                  // 0x1016fc10

    unsigned char _000[0xdbc];
    int m_dbc;                      // +0xdbc
};

// FUNCTION: GAME 0x101297b0
void GAM_101297b0(c_GAM_plx2 *p, int inc)
{
    if (inc) {
        p->m_dbc++;
        p->Inc334();
    } else {
        p->m_dbc--;
        p->Dec334();
    }
}

class c_GAM_pick2 {
public:
    int Pick();                                     // 0x10111430

    unsigned char _00[0x8];
    int m_08;                       // +0x08
    unsigned long _0c;
    int m_10;                       // +0x10
};

// FUNCTION: GAME 0x10111430
int c_GAM_pick2::Pick()
{
    if (m_08 != m_10)
        COM_message("A sakra!");
    if (rand() % 2)
        return m_08;
    return m_10;
}

// GLOBAL: GAME 0x107687a4
void *g_107687a4;
// GLOBAL: GAME 0x10768794
int g_10768794;
// GLOBAL: GAME 0x10768790
int g_10768790;

// FUNCTION: GAME 0x1011aa40
void GAM_1011aa40()
{
    if (g_107687a0) {
        if (g_107687a4) {
            HeapFree(g_heap, 0, g_107687a4);
            g_107687a4 = NULL;
        }
        g_107687a0 = 0;
        g_10768794 = 0;
        g_10768790 = 0;
    }
}

// FUNCTION: GAME 0x1011df50
void GAM_1011df50(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&g_10777430, buf, pos, 4);
    GAM_SAV_Get(&g_10777434, buf, pos, 4);
    GAM_SAV_Get(&g_10777438, buf, pos, 4);
}

struct s_GAM_e770 {
    void Extend();                                  // 0x1011e770

    int m_00;
    int m_04[3];
    int m_10[3];
    int m_1c;
    int m_20;
    int m_24;
};

// FUNCTION: GAME 0x1011e770
void s_GAM_e770::Extend()
{
    GAM_SAV_Extend(&m_00, 4);
    GAM_SAV_Extend(m_04, 0xc);
    GAM_SAV_Extend(m_10, 0xc);
    GAM_SAV_Extend(&m_1c, 4);
    GAM_SAV_Extend(&m_20, 4);
    GAM_SAV_Extend(&m_24, 4);
}

// GLOBAL: GAME 0x107632e0
int g_107632e0;
// GLOBAL: GAME 0x107632e4
int g_107632e4;
// GLOBAL: GAME 0x107632e8
int g_107632e8;
// GLOBAL: GAME 0x1075ce1c
int g_1075ce1c;

// FUNCTION: GAME 0x10125e10
void SC_HUD_RadarShowPos(const int *v, int b)
{
    if (v) {
        g_107632e0 = v[0];
        g_107632e4 = v[1];
        g_107632e8 = v[2];
    }
    g_1075ce1c = b;
}

// GLOBAL: GAME 0x107632ec
unsigned int g_107632ec;
// GLOBAL: GAME 0x10776470
unsigned char g_10776470[160];

// FUNCTION: GAME 0x101263b0
void SC_MP_SetIconHUD(const void *src, unsigned int n)
{
    if (n > 10)
        n = 10;
    g_107632ec = n;
    memcpy(g_10776470, src, n * 16);
}

// FUNCTION: GAME 0x10126840
int GAM_10126840(int *arr, unsigned int *n)
{
    if (!arr) {
        *n = 10;
        return 0;
    }
    if (*n < 10)
        return 0;
    *n = 10;
    for (unsigned int i = 0; i < 10; i++)
        arr[i] = i;
    return 1;
}

struct s_GAM_mat16 {
    void RotX(float a);                             // 0x101cffc0

    float m[16];
};

// FUNCTION: GAME 0x101313b0
s_GAM_mat16 GAM_Identity()
{
    s_GAM_mat16 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i * 5] = 1.0f;
    return r;
}

// FUNCTION: GAME 0x10136670
void c_GAM_d28b::Func_10136670(int a)
{
    if (m_00 != 1 && m_08 == 0) {
        m_08 = 2;
        if (a) {
            m_0c = -1.0f;
            m_10 = 0;
        } else {
            m_0c = 5.0f;
            m_10 = 0;
        }
    }
}

struct s_GAM_tr8c {
    unsigned char _00[0x10];
    unsigned int m_10;              // +0x10
};

struct s_GAM_tr74 {
    unsigned char _00[0x8c];
    s_GAM_tr8c *m_8c;               // +0x8c
};

struct s_GAM_tree6 {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_tree6 **m_kids;           // +0x6c
    unsigned long _70;
    s_GAM_tr74 *m_74;               // +0x74
};

// FUNCTION: GAME 0x101394c0
void GAM_101394c0(s_GAM_tree6 *p)
{
    if (p->m_74 && p->m_74->m_8c)
        p->m_74->m_8c->m_10 |= 0x20;
    for (unsigned int i = 0; i < p->m_num; i++)
        GAM_101394c0(p->m_kids[i]);
}

// GLOBAL: GAME 0x107782c0
s_GAM_v3 g_107782c0[7];
// GLOBAL: GAME 0x1077912c
int g_1077912c;
// GLOBAL: GAME 0x10779120
s_GAM_v3 g_10779120;
// GLOBAL: GAME 0x10779130
float g_10779130;

// FUNCTION: GAME 0x10139b10
void GAM_10139b10(int i)
{
    g_1077912c = i;
    g_10779120 = g_107782c0[i];
    g_10779130 = 0.0001f;
}

struct s_GAM_ent40 {
    int m_id;
    unsigned long _04;
    int m_08;
    unsigned char _0c[0x34];
};

// GLOBAL: GAME 0x107bf21c
s_GAM_ent40 g_107bf21c[1];

// FUNCTION: GAME 0x10142950
int GAM_10142950(int id)
{
    for (unsigned int i = 0; i < (unsigned int)g_107bf210; i++)
        if (g_107bf21c[i].m_id == id)
            return g_107bf21c[i].m_08;
    return 0;
}

class c_GAM_idset {
public:
    int Remove(int v);                              // 0x1014ada0
    void Replace(int v, int w);                     // 0x1014ade0
    int Has(int v);                                 // 0x1014ae10

    unsigned int m_num;
    int m_ids[1];
};

// FUNCTION: GAME 0x1014ada0
int c_GAM_idset::Remove(int v)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_ids[i] == v) {
            m_num--;
            m_ids[i] = m_ids[m_num];
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1014ade0
void c_GAM_idset::Replace(int v, int w)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_ids[i] == v) {
            m_ids[i] = w;
            return;
        }
    }
}

// FUNCTION: GAME 0x1014ae10
int c_GAM_idset::Has(int v)
{
    for (unsigned int i = 0; i < m_num; i++)
        if (m_ids[i] == v)
            return 1;
    return 0;
}

class c_GAM_ae40 {
public:
    void Set(int i, unsigned int v);                // 0x1014ae40
    void Set2(int i, unsigned int v);               // 0x1014ae80

    unsigned char _00[0x14];
    float m_14[29];                 // +0x14
    float m_88;                     // +0x88
    float m_8c;                     // +0x8c
};

// FUNCTION: GAME 0x1014ae40
void c_GAM_ae40::Set(int i, unsigned int v) { m_14[i] = (v + m_88) * m_8c; }

// FUNCTION: GAME 0x1014ae80
void c_GAM_ae40::Set2(int i, unsigned int v) { m_14[i + 20] = (v + m_88) * m_8c; }

// FUNCTION: GAME 0x1014b3a0
float GAM_1014b3a0(int a, int b)
{
    GAM_1014b240(a, b, (char *)&b, 0x20);
    return *(float *)&b;
}

// FUNCTION: GAME 0x1014b3f0
float GAM_ByteToAngle(int b)
{
    float f = (float)(b & 0xff) * 0.00390625f;
    return f * 6.2831855f;
}

// FUNCTION: GAME 0x1014b340
int GAM_1014b340(int a, int b, int c)
{
    int r = 0;
    GAM_1014b240(a, b, (char *)&r, c);
    return r;
}

struct s_GAM_ent40b {
    unsigned long _00;
    int m_id;
    unsigned char _08[0x20];
    float m_28;                     // +0x28
    unsigned char _2c[0x14];
};

// GLOBAL: GAME 0x107bf218
extern s_GAM_ent40b g_107bf218[];

// FUNCTION: GAME 0x1014b610
s_GAM_ent40b *GAM_1014b610(int id)
{
    for (unsigned int i = 0; i < (unsigned int)g_107bf210; i++)
        if (g_107bf218[i].m_id == id)
            return &g_107bf218[i];
    return NULL;
}

void GAM_10160760(s_GAM_tree6 *p);                  // 0x10160760

// FUNCTION: GAME 0x10160960
void GAM_10160960(s_GAM_tree6 *p)
{
    if (((s_GAM_tr74 *)p)->m_8c)
        GAM_10160760(p);
    for (unsigned int i = 0; i < p->m_num; i++)
        GAM_10160960(p->m_kids[i]);
}

// FUNCTION: GAME 0x101609a0
void GAM_101609a0(s_GAM_tree6 *p)
{
    s_GAM_tr8c *d = ((s_GAM_tr74 *)p)->m_8c;
    if (d && (d->m_10 & 4))
        GAM_10160760(p);
    for (unsigned int i = 0; i < p->m_num; i++)
        GAM_101609a0(p->m_kids[i]);
}

#pragma pack(push, 1)
struct s_GAM_msg13 {
    char m_type;
    int m_01;
    int m_05;
    int m_09;
};
struct s_GAM_msg3 {
    char m_type;
    unsigned short m_01;
};
#pragma pack(pop)

// GLOBAL: GAME 0x107ae9a0
s_GAM_msg13 g_107ae9a0;

// FUNCTION: GAME 0x101611c0
int GAM_101611c0(int a, int b, int c)
{
    g_107ae9a0.m_type = 0x2b;
    g_107ae9a0.m_01 = a;
    g_107ae9a0.m_09 = b;
    g_107ae9a0.m_05 = c;
    return GAM_1014b800(2, &g_107ae9a0, 13, 0, 0);
}

// FUNCTION: GAME 0x10161200
int GNET_SRV_SendBurning(s_GAM_msg3 *msg, unsigned int n)
{
    msg->m_type = 0x2c;
    if (n > 0xffff)
        COM_message("GNET_SRV_SendBurning() error");
    msg->m_01 = (unsigned short)n;
    return GAM_1014b800(2, msg, n, 0, 0);
}

struct s_GAM_2a8e {
    unsigned long _00;
    int m_04;
};

// GLOBAL: GAME 0x106ad2a8
s_GAM_2a8e **g_106ad2a8;
// GLOBAL: GAME 0x107aed48
s_GAM_msg5 g_107aed48;

int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

// FUNCTION: GAME 0x10161860
int GAM_10161860(int to, int i)
{
    g_107aed48.m_type = 0x35;
    g_107aed48.m_val = g_106ad2a8[i]->m_04;
    return GAM_1014b640(to, &g_107aed48, 5, 1, 0);
}

// FUNCTION: GAME 0x10161a90
int GAM_10161a90(int to, int i)
{
    g_107aed48.m_type = 0x38;
    g_107aed48.m_val = g_106ad2a8[i]->m_04;
    return GAM_1014b640(to, &g_107aed48, 5, 1, 0);
}

#pragma pack(push, 1)
struct s_GAM_msg10 {
    char m_type;
    int m_01;
    int m_05;
    char m_09;
};
struct s_GAM_msg25 {
    int v[6];
    char c;
};
struct s_GAM_msg2 {
    char m_type;
    char m_01;
};
struct s_GAM_msg1 {
    char m_type;
};
#pragma pack(pop)

// GLOBAL: GAME 0x107c0bc0
s_GAM_msg10 g_107c0bc0;

// FUNCTION: GAME 0x10161ad0
int GAM_10161ad0(int v)
{
    g_107c0bc0.m_type = 0x36;
    g_107c0bc0.m_05 = v;
    g_107c0bc0.m_01 = 0;
    return GAM_1014b800(2, &g_107c0bc0, 10, 1, 0);
}

// GLOBAL: GAME 0x1079e0ac
unsigned int g_1079e0ac;
// GLOBAL: GAME 0x107aef00
s_GAM_msg25 g_107aef00[32];

// FUNCTION: GAME 0x10161c20
void GNET_EXPL_AddToLaterBuffer(const s_GAM_msg25 *m)
{
    if (g_1079e0ac < 32) {
        g_107aef00[g_1079e0ac] = *m;
        g_1079e0ac++;
    } else
        COM_message("GNET_EXPL_AddToLaterBuffer() failed");
}

// GLOBAL: GAME 0x107ad078
s_GAM_msg5 g_107ad078;

// FUNCTION: GAME 0x10163170
int GAM_10163170(int to, int v)
{
    g_107ad078.m_type = 0x1b;
    g_107ad078.m_val = v;
    return GAM_1014b640(to, &g_107ad078, 5, 1, 0);
}

// FUNCTION: GAME 0x10163d50
int GAM_10163d50(const int *to, const int *v)
{
    g_107bdc88.m_type = 0x12;
    g_107bdc88.m_val = *v;
    return GAM_1014b640(*to, &g_107bdc88, 5, 1, 0);
}

// GLOBAL: GAME 0x107ae99c
s_GAM_msg1 g_107ae99c;
// GLOBAL: GAME 0x107bddf4
int g_107bddf4;

void GAM_10164110();                                // 0x10164110

// FUNCTION: GAME 0x101640e0
void GAM_101640e0()
{
    g_107ae99c.m_type = 0x26;
    GAM_1014b800(2, &g_107ae99c, 1, 1, 0);
    if (g_107bddf4)
        GAM_10164110();
}

// GLOBAL: GAME 0x107ad07e
s_GAM_msg2 g_107ad07e;

// FUNCTION: GAME 0x10164b10
int GAM_10164b10(int to, char v)
{
    g_107ad07e.m_type = 0x52;
    g_107ad07e.m_01 = v;
    return GAM_1014b640(to, &g_107ad07e, 2, 0, 0);
}

// GLOBAL: GAME 0x107aedbd
s_GAM_msg3 g_107aedbd;

// FUNCTION: GAME 0x10165620
int GAM_10165620(unsigned short v)
{
    g_107aedbd.m_type = 0x40;
    g_107aedbd.m_01 = v;
    return GAM_1014b800(2, &g_107aedbd, 3, 1, 0);
}

// FUNCTION: GAME 0x10165de0
int GAM_10165de0(int to, int v)
{
    g_107bdc88.m_type = 0x4f;
    g_107bdc88.m_val = v;
    return GAM_1014b640(to, &g_107bdc88, 5, 1, 0);
}

struct s_GAM_net10c {
    unsigned char _00[0x10c];
    int *m_10c;                     // +0x10c
};

// FUNCTION: GAME 0x10163130
int GAM_10163130(s_GAM_net10c *to, s_GAM_net10c *who)
{
    g_107bdc88.m_type = 0x1e;
    g_107bdc88.m_val = *who->m_10c;
    return GAM_1014b640(*to->m_10c, &g_107bdc88, 5, 1, 0);
}

// FUNCTION: GAME 0x10163d80
int GAM_10163d80(const int *to, const int *v)
{
    g_107bdc88.m_type = 0x24;
    if (v)
        g_107bdc88.m_val = *v;
    else
        g_107bdc88.m_val = 0;
    return GAM_1014b640(*to, &g_107bdc88, 5, 1, 0);
}

#pragma pack(push, 1)
struct s_GAM_msg9 {
    char m_type;
    int m_01;
    int m_05;
};
struct s_GAM_msg3b {
    char m_type;
    char m_01;
    char m_02;
};
#pragma pack(pop)

// GLOBAL: GAME 0x107c0c10
s_GAM_msg9 g_107c0c10;

// FUNCTION: GAME 0x10165570
int GAM_10165570(int to, int a, int b)
{
    g_107c0c10.m_type = 0x2f;
    g_107c0c10.m_01 = a;
    g_107c0c10.m_05 = b;
    return GAM_1014b640(to, &g_107c0c10, 9, 1, 0);
}

// FUNCTION: GAME 0x101655b0
int GAM_101655b0(int a, int b)
{
    g_107c0c10.m_type = 0x30;
    g_107c0c10.m_01 = a;
    g_107c0c10.m_05 = b;
    return GAM_1014b800(2, &g_107c0c10, 9, 1, 0);
}

// GLOBAL: GAME 0x1079ca84
s_GAM_msg3b g_1079ca84;

// FUNCTION: GAME 0x101655e0
int GAM_101655e0(int to, float f, char c)
{
    g_1079ca84.m_type = 0x4e;
    g_1079ca84.m_01 = (char)(f * 10.0f);
    g_1079ca84.m_02 = c;
    return GAM_1014b640(to, &g_1079ca84, 3, 1, 0);
}

// FUNCTION: GAME 0x10165da0
int GAM_10165da0(int to, const int *v)
{
    s_GAM_msg9 m;
    m.m_01 = v[0];
    m.m_type = 0x53;
    m.m_05 = v[1];
    return GAM_1014b640(to, &m, 9, 1, 0);
}

class c_GAM_7bdcd4 {
public:
    void Func_1014f1e0(int a, int b);               // 0x1014f1e0
};

class c_GAM_797de0 {
public:
    void Func_1013ef90(int a);                      // 0x1013ef90
};

// GLOBAL: GAME 0x107bdcd4
c_GAM_7bdcd4 g_107bdcd4;
// GLOBAL: GAME 0x10797de0
c_GAM_797de0 g_10797de0;
// GLOBAL: GAME 0x10777f84
int g_10777f84;
// GLOBAL: GAME 0x10777f88
int g_10777f88;

// FUNCTION: GAME 0x10169340
void GAM_10169340(int a, int b)
{
    g_10777f84 = a;
    g_10777f88 = b;
    g_107bdcd4.Func_1014f1e0(a, b);
    g_10797de0.Func_1013ef90(2);
}

// GLOBAL: GAME 0x107bdcd8
int g_107bdcd8[0x994];
// GLOBAL: GAME 0x107c0f40
int g_107c0f40[0x1f];
// GLOBAL: GAME 0x1020da78
int g_1020da78[0x47];
// GLOBAL: GAME 0x10777858
extern int g_10777858;

// FUNCTION: GAME 0x1016b320
void GAM_1016b320()
{
    memset(g_107bdcd8, 0, sizeof(g_107bdcd8));
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
    memset(g_1020da78, 0, sizeof(g_1020da78));
    g_10777858 = 2;
}

struct s_GAM_slot220 {
    int m_00, m_04, m_08, m_0c, m_10;
    unsigned char _14[0x1fc];
    int m_210;                      // +0x210
    float m_214;                    // +0x214
    int m_218;                      // +0x218
    unsigned long _21c;
};

// GLOBAL: GAME 0x107ad084
s_GAM_slot220 g_107ad084[3];

// FUNCTION: GAME 0x1014b070
void GAM_1014b070()
{
    int i = 0;
    int n = 3;
    do {
        g_107ad084[i].m_00 = 0;
        g_107ad084[i].m_04 = 0;
        g_107ad084[i].m_08 = 0;
        g_107ad084[i].m_0c = 0;
        g_107ad084[i].m_210 = 0x400;
        g_107ad084[i].m_218 = 0;
        g_107ad084[i].m_214 = 10240.0f;
        i++;
    } while (--n);
}

// FUNCTION: GAME 0x1016d660
int GAM_1016d660(int *out)
{
    for (unsigned int i = 0; i < 3; i++) {
        if (g_107ad084[i].m_08) {
            if (out)
                *out = i;
            return 1;
        }
    }
    return 0;
}

class c_GAM_2d28 {
public:
    void Set(int i, unsigned int v);                // 0x1016daf0

    unsigned char _000[0x264];
    float m_264;                    // +0x264
    float m_268;                    // +0x268
    unsigned char _26c[0x2abc];
    float m_2d28[1];                // +0x2d28
};

// FUNCTION: GAME 0x1016daf0
void c_GAM_2d28::Set(int i, unsigned int v) { m_2d28[i] = (v + m_264) * m_268; }

class c_GAM_c84d0 {
public:
    void Func_100c84d0();                           // 0x100c84d0
};

struct s_GAM_side28 {
    unsigned char *m_00;
    unsigned char _04[0x18];
};

// GLOBAL: GAME 0x106ae090
s_GAM_side28 g_106ae090[1];

// FUNCTION: GAME 0x101bcbe0
void SC_Ai_ClearCheckPoints(int side, int grp)
{
    ((c_GAM_c84d0 *)(g_106ae090[side].m_00 + grp * 0x920 + 0x20))->Func_100c84d0();
}

// FUNCTION: GAME 0x101c2930
void s_GAM_sav8::Get(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(&m_04, buf, pos, 4);
}

// FUNCTION: GAME 0x101cf700
void s_GAM_cf730::Activate(int v)
{
    if (m_a4 && m_a4 != v)
        COM_message("c_GAM_mwp::Activate() failed");
    else
        m_a4 = v;
}

// FUNCTION: GAME 0x101cffc0
void s_GAM_mat16::RotX(float a)
{
    float c = (float)cos(a);
    memset(this, 0, sizeof(*this));
    m[15] = 1.0f;
    m[0] = 1.0f;
    float s = (float)sin(a);
    m[5] = c;
    m[6] = -s;
    m[9] = s;
    m[10] = c;
}

struct s_GAM_phsNode {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_phsNode **m_kids;         // +0x6c
    unsigned char _70[0x1c];
    c_PHS_do *m_8c;                 // +0x8c
};

// FUNCTION: GAME 0x101d0810
void GAM_PhsTeleported(s_GAM_phsNode *p)
{
    if (p->m_8c)
        PHS_ObjectIsTeleported(p->m_8c);
    for (unsigned int i = 0; i < p->m_num; i++)
        GAM_PhsTeleported(p->m_kids[i]);
}

class c_GAM_d14e0 {
public:
    void Func_101d14e0(int a, int b, int c);        // 0x101d14e0
    void Func_101d1e00(int id, s_GAM_v3 *v);        // 0x101d1e00
};

// GLOBAL: GAME 0x1082ed64
unsigned int g_1082ed64;
// GLOBAL: GAME 0x1082cab8
c_GAM_d14e0 *g_1082cab8[1];

// FUNCTION: GAME 0x101d14a0
void GAM_101d14a0(int a, int b, int c)
{
    for (unsigned int i = 0; i < g_1082ed64; i++)
        g_1082cab8[i]->Func_101d14e0(a, b, c);
}

// GLOBAL: GAME 0x1082ed68
unsigned int g_1082ed68;
// GLOBAL: GAME 0x1082ed6c
int *g_1082ed6c;

void GAM_101d42c0(int a, int b, int c, int d, int e); // 0x101d42c0

// FUNCTION: GAME 0x101d4460
void GAM_101d4460(int e)
{
    while (g_1082ed68 > 0)
        GAM_101d42c0(*g_1082ed6c, 0, 0, 0, e);
}

// FUNCTION: GAME 0x10021fb0
int GAM_StripComments(char *dst, const char *src, char *inComment)
{
    int n;
    __asm {
        mov esi, src
        mov edi, dst
        mov ebx, inComment
        mov ecx, edi
    next:
        lodsb
        or al, al
        je finish
        or byte ptr [ebx], 0
        je outside
        cmp al, 0x2a
        jne next
        cmp byte ptr [esi], 0x2f
        jne next
        mov byte ptr [ebx], 0
        inc esi
        jmp next
    outside:
        cmp al, 0x2f
        jne store
        cmp byte ptr [esi], 0x2f
        je lineComment
        cmp byte ptr [esi], 0x2a
        jne store
        mov byte ptr [ebx], 1
        inc esi
        jmp next
    store:
        stosb
        jmp next
    lineComment:
        xor eax, eax
    finish:
        mov n, edi
        sub n, ecx
        stosb
    }
    return n;
}

// FUNCTION: GAME 0x100220c0
int GAM_GetFileName(char *dst, const char *path)
{
    int n = 0;
    __asm {
        mov edi, dst
        or edi, edi
        je done
        xor ebx, ebx
        mov byte ptr [edi], bl
        mov esi, path
        or esi, esi
        je done
    scan:
        mov al, byte ptr [esi]
        inc esi
        cmp al, 0x5c
        jne notSlash
        mov ebx, esi
    notSlash:
        or al, al
        jne scan
        or ebx, ebx
        jne haveStart
        mov ebx, path
    haveStart:
        mov ecx, esi
        sub ecx, ebx
        mov eax, ecx
        dec eax
        mov n, eax
        mov esi, ebx
        rep movsb
    done:
    }
    return n;
}

// STUB: GAME 0x100232e0 loop shape differs
int GAM_WcsCmp(const unsigned short *a, const unsigned short *b)
{
    unsigned int i = 0;
    if (a[0] == b[0]) {
        while (a[i] && b[i]) {
            i++;
            if (a[i] != b[i])
                break;
        }
    }
    if (b[i] == a[i] && b[i] == 0)
        return 0;
    return (b[i] < a[i]) ? 1 : 2;
}

// STUB: GAME 0x100235c0 register allocation differs
int GAM_WcsUprCpy(unsigned short *dst, const unsigned short *src)
{
    unsigned short *d = dst;
    int n = 0;
    if (!src) {
        *d = 0;
        return 0;
    }
    if (*src) {
        int off = (char *)src - (char *)d;
        do {
            unsigned int c = *(unsigned short *)((char *)d + off);
            if (c >= 'a' && c <= 'z')
                c -= 0x20;
            *d = (unsigned short)c;
            d++;
            n++;
        } while (*(unsigned short *)((char *)d + off));
    }
    *d = 0;
    return n;
}

// FUNCTION: GAME 0x10023710
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out)
{
    DWORD type;
    DWORD sz = 0;
    if (RegQueryValueExA(k, name, 0, &type, NULL, &sz))
        return 0xff;
    *out = sz;
    return 0;
}

struct s_GAM_mutexVal {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    HANDLE m_08;                    // +0x08
};

static __forceinline void GAM_Store(int v, int *d)
{
    *d = v;
}

static __forceinline int GAM_Unlock(int h)
{
    if (h == -1)
        return 0;
    return ReleaseMutex((HANDLE)h) ? 0 : 3;
}

// FUNCTION: GAME 0x10023be0
int GAM_MutexRead(s_GAM_mutexVal *m, int *out)
{
    if (m->m_08 != INVALID_HANDLE_VALUE) {
        DWORD r = WaitForSingleObject(m->m_08, INFINITE);
        if (r)
            return (r != WAIT_TIMEOUT) + 2;
    }
    GAM_Store(m->m_00, out);
    return GAM_Unlock((int)m->m_08);
}

// GLOBAL: GAME 0x106abb90
int g_cursorSaved;
// GLOBAL: GAME 0x106abb94
POINT g_cursorPos;
// GLOBAL: GAME 0x106abb9c
int g_cursorHidden;

// FUNCTION: GAME 0x10037700
void GAM_CursorSave(int hide)
{
    if (!g_cursorSaved) {
        g_cursorSaved = 1;
        GetCursorPos(&g_cursorPos);
        if (hide == 1 && !g_cursorHidden) {
            ShowCursor(FALSE);
            g_cursorHidden = 1;
        }
    }
}

// FUNCTION: GAME 0x10037750
void GAM_CursorRestore()
{
    if (g_cursorSaved == 1) {
        g_cursorSaved = 0;
        SetCursorPos(g_cursorPos.x, g_cursorPos.y);
        if (g_cursorHidden == 1) {
            ShowCursor(TRUE);
            g_cursorHidden = 0;
        }
    }
}

// GLOBAL: GAME 0x10230270
int g_10230270;
// GLOBAL: GAME 0x10230274
void *g_10230274;
// GLOBAL: GAME 0x10230278
void *g_10230278;

// FUNCTION: GAME 0x100373c0
void GAM_100373c0()
{
    if (g_10230270 > 0) {
        if (g_10230274) {
            HeapFree(g_heap, 0, g_10230274);
            g_10230274 = NULL;
        }
        if (g_10230278) {
            HeapFree(g_heap, 0, g_10230278);
            g_10230278 = NULL;
        }
    }
}

// GLOBAL: GAME 0x1022eae8
int g_1022eae8;
// GLOBAL: GAME 0x1022eaec
void *g_1022eaec;
// GLOBAL: GAME 0x1022eaf0
void *g_1022eaf0;

// FUNCTION: GAME 0x10037430
void GAM_10037430()
{
    if (g_1022eae8 > 0) {
        if (g_1022eaec) {
            HeapFree(g_heap, 0, g_1022eaec);
            g_1022eaec = NULL;
        }
        if (g_1022eaf0) {
            HeapFree(g_heap, 0, g_1022eaf0);
            g_1022eaf0 = NULL;
        }
    }
}


// GLOBAL: GAME 0x1071d084
s_GAM_ent4c g_1071d084[1];

// FUNCTION: GAME 0x10118ea0
int GAM_IsKnownId(unsigned int id)
{
    if (!id)
        return 1;
    if (id & 0xf0000000)
        return 1;
    for (unsigned int i = 0; i < g_1071d06c; i++)
        if (g_1071d084[i].m_id == (int)id)
            return 1;
    return 0;
}

// GLOBAL: GAME 0x1072341c
unsigned int g_1072341c;
// GLOBAL: GAME 0x107632f0
int g_107632f0[30];

// FUNCTION: GAME 0x1011bd70
void SC_SetObjectivesNoSound(unsigned int n, const void *src)
{
    if (n > 15)
        n = 15;
    g_1072341c = n;
    memcpy(g_107632f0, src, n * 8);
    g_10763368 = 0x84c;
    g_1075ca54 = 4.0f;
}

// STUB: GAME 0x1011e020 value copied through ecx before the stores
void GAM_1011e020(int a, float b)
{
    if ((float)fabs(b) < 0.05f) {
        int v = a;
        g_10777430 = v;
        g_10777438 = a;
    } else {
        g_10777430 = a;
        *(float *)&g_10777434 = 1.0f / b;
    }
}

void GAM_101665c0(void *buf, int a, int b);         // 0x101665c0

#pragma pack(push, 1)
struct s_GAM_msg46 {
    char m_type;
    float m_01, m_05, m_09;
    int m_0d, m_11, m_15;
};
struct s_GAM_msg6 {
    char m_type;
    char m_01;
    int m_02;
};
struct s_GAM_msg10b {
    char m_type;
    char m_01;
    int m_02;
    int m_06;
};
#pragma pack(pop)

// GLOBAL: GAME 0x1079ca90
s_GAM_msg46 g_1079ca90;

// FUNCTION: GAME 0x10161b30
int GAM_10161b30(int to, float *v, int a, int b, int c)
{
    g_1079ca90.m_type = 0x46;
    g_1079ca90.m_01 = v[0];
    g_1079ca90.m_05 = v[1];
    g_1079ca90.m_09 = v[2];
    g_1079ca90.m_0d = a;
    g_1079ca90.m_11 = b;
    g_1079ca90.m_15 = c;
    return GAM_1014b640(to, &g_1079ca90, 0x19, 1, 0);
}


class c_GAM_client {
public:
    void Send1f(char v);                            // 0x10163310

    int m_00;
};

// FUNCTION: GAME 0x10163310
void c_GAM_client::Send1f(char v)
{
    COM_EXCP_SetProc(0, 0x80f9c1);
    COM_EXCP_SetProc(1, (unsigned long)this);
    g_107ad07e.m_type = 0x1f;
    g_107ad07e.m_01 = v;
    COM_EXCP_SetProc(0, 0x80f9c2);
    GAM_1014b640(m_00, &g_107ad07e, 2, 1, 0);
    COM_EXCP_SetProc(0, 0x80f9c3);
}


// FUNCTION: GAME 0x10166440
void GAM_10166440(int to, char a, char b, int send, int local)
{
    g_1079ca84.m_type = 0x57;
    g_1079ca84.m_01 = a;
    g_1079ca84.m_02 = b;
    if (send)
        GAM_1014b800(to, &g_1079ca84, 3, 1, 0);
    if (local)
        GAM_101665c0(&g_1079ca84, 1, 0);
}

// GLOBAL: GAME 0x107aedc0
s_GAM_msg6 g_107aedc0;

// FUNCTION: GAME 0x101664a0
void GAM_101664a0(int to, char a, int b)
{
    g_107aedc0.m_type = 0x57;
    g_107aedc0.m_01 = a;
    g_107aedc0.m_02 = b;
    GAM_1014b800(to, &g_107aedc0, 6, 1, 0);
    GAM_101665c0(&g_107aedc0, 1, 0);
}

// GLOBAL: GAME 0x107ad7e0
s_GAM_msg10b g_107ad7e0;

// FUNCTION: GAME 0x101664f0
void GAM_101664f0(int to, char a, int b, int c, int remote)
{
    g_107ad7e0.m_type = 0x57;
    g_107ad7e0.m_01 = a;
    g_107ad7e0.m_02 = b;
    g_107ad7e0.m_06 = c;
    GAM_1014b800(to, &g_107ad7e0, 10, 1, 0);
    if (!remote)
        GAM_101665c0(&g_107ad7e0, 1, 0);
}

// GLOBAL: GAME 0x107c0fa0
int *g_107c0fa0;

// FUNCTION: GAME 0x10165e10
void GAM_10165e10(int id, float d)
{
    if (g_107c0fa0 && *g_107c0fa0 == id)
        return;
    for (unsigned int i = 0; i < (unsigned int)g_107bf210; i++) {
        if (g_107bf218[i].m_id == id) {
            g_107bf218[i].m_28 += d;
            if (g_107bf218[i].m_28 < -1.0f)
                g_107bf218[i].m_28 = -1.0f;
            return;
        }
    }
}

struct s_GAM_pl20 {
    int m_00;
    unsigned char _04[0xc];
    int m_10;                       // +0x10
    unsigned char _14[0xc];
    unsigned int m_20;              // +0x20
    unsigned char _24[0xe8];
    int m_10c;                      // +0x10c
    int m_110;                      // +0x110
    float m_114;                    // +0x114
};

// FUNCTION: GAME 0x10165150
void SC_MP_RecoverPlayer(s_GAM_pl20 *p)
{
    if (p && p->m_20 >= 3) {
        int id = p->m_00;
        g_107bdc88.m_type = 0xd;
        g_107bdc88.m_val = id;
        GAM_1014b800(2, &g_107bdc88, 5, 1, 0);
        p->m_10c = 1;
        p->m_110 = 3;
        p->m_114 = 0.1f;
    }
}

extern int g_1020da80;
void GAM_1016b4b0(int a, int b);                    // 0x1016b4b0

class c_GAM_7793b0 {
public:
    void Func_1014a470();                           // 0x1014a470
};

// GLOBAL: GAME 0x107793b0
extern c_GAM_7793b0 g_107793b0;

// FUNCTION: GAME 0x1016b980
void GAM_1016b980()
{
    if (g_107c0fa0 && *g_107c0fa0) {
        g_107ad07e.m_type = 0x65;
        g_107ad07e.m_01 = 1;
        GAM_1014b640(*g_107c0fa0, &g_107ad07e, 2, 1, 0);
    } else if (g_1020da80) {
        GAM_1016b4b0(0, 1);
    }
}

// FUNCTION: GAME 0x1016b9d0
void GAM_1016b9d0()
{
    if (g_107c0fa0 && *g_107c0fa0) {
        g_107ad07e.m_type = 0x6a;
        g_107ad07e.m_01 = 1;
        GAM_1014b640(*g_107c0fa0, &g_107ad07e, 2, 1, 0);
    } else if (g_1020da80) {
        g_107793b0.Func_1014a470();
    }
}

extern int g_1071d050;

// FUNCTION: GAME 0x1016d690
void GAM_1016d690(int to, int b)
{
    if (b) {
        g_107bdc88.m_type = (char)0x82;
        g_107bdc88.m_val = g_1071d050;
        GAM_1014b800(to, &g_107bdc88, 5, 1, 0);
    } else {
        g_107ad07e.m_type = 0x4d;
        g_107ad07e.m_01 = 7;
        GAM_1014b800(to, &g_107ad07e, 2, 1, 0);
    }
}

struct s_GAM_hit {
    int m_id;
    float m_time;
    char m_c;
};

class c_GAM_hits {
public:
    void Add(int id, char c);                       // 0x1016bc50

    unsigned int m_count;
    s_GAM_hit m_e[64];
};

// FUNCTION: GAME 0x1016bc50
void c_GAM_hits::Add(int id, char c)
{
    if (m_count < 64) {
        unsigned int i;
        for (i = 0; i < m_count; i++)
            if (m_e[i].m_id == id)
                break;
        if (i == m_count) {
            m_e[m_count].m_id = id;
            m_e[m_count].m_time = 15.0f;
            m_e[m_count].m_c = c;
            m_count++;
        }
    }
}

// FUNCTION: GAME 0x101b9690
void SC_GetScreenRes(float *w, float *h)
{
    if (w)
        *w = (float)g_1077748c->GetWidth();
    if (h)
        *h = (float)g_1077748c->GetHeight();
}

struct s_GAM_cp4 {
    int m[4];
};

class c_GAM_grp920 {
public:
    int Func_100c7c70(int a, int b, int c, int d, int e); // 0x100c7c70
};

class c_GAM_PLAY_group_ai {
public:
    void CP_Add(const s_GAM_cp4 *cp);               // 0x100c84e0
};

// FUNCTION: GAME 0x101bcc10
void SC_Ai_AddCheckPoint(int side, int grp, float *pos, int d)
{
    s_GAM_cp4 cp;
    cp.m[1] = *(int *)&pos[0];
    cp.m[2] = *(int *)&pos[1];
    cp.m[3] = *(int *)&pos[2];
    cp.m[0] = d;
    ((c_GAM_PLAY_group_ai *)(g_106ae090[side].m_00 + grp * 0x920 + 0x20))->CP_Add(&cp);
}

// FUNCTION: GAME 0x101bcca0
int SC_Ai_SetPlFollow(int side, int grp, int a, int b, int c, int d, int e)
{
    return ((c_GAM_grp920 *)(g_106ae090[side].m_00 + grp * 0x920))->Func_100c7c70(a, b, c, d, e);
}

class c_GAM_player;
extern c_GAM_player *g_curPlayer;

struct s_GAM_plId {
    unsigned char _00[8];
    int m_08;
};

// FUNCTION: GAME 0x101d11a0
void GAM_101d11a0()
{
    int id;
    if (g_curPlayer)
        id = ((s_GAM_plId *)g_curPlayer)->m_08;
    else
        id = -1;
    s_GAM_v3 *v = g_1077748c->V28();
    for (unsigned int i = 0; i < g_1082ed64; i++)
        g_1082cab8[i]->Func_101d1e00(id, v);
}

void GAM_1013beb0(int a, int b);                    // 0x1013beb0
void GAM_100e64c0();                                // 0x100e64c0

// GLOBAL: GAME 0x1077846c
int g_1077846c;
// GLOBAL: GAME 0x10778340
char g_10778340[0x100];

class c_GAM_36120 {
public:
    void Reset();                                   // 0x10136120

    int m_00;
    int m_04;
    unsigned char _08[0x34];
    int m_3c;
    unsigned char _40[0x20];
    int m_60[0x72];
    unsigned char _228[0x14c];
    char m_374;
};

// FUNCTION: GAME 0x10136120
void c_GAM_36120::Reset()
{
    GAM_1013beb0(1, 0);
    memset(m_60, 0, sizeof(m_60));
    m_04 = 9;
    m_00 = 1;
    m_3c = 0;
    m_374 = 0;
    if (g_10777858 == 8) {
        GAM_100e64c0();
        g_10777858 = g_1077846c;
        COM_SndExt_PlayPlayers();
        sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
        g_1077748c->SetTitle(g_10778340);
    }
}

// GLOBAL: GAME 0x1080d5e0
int g_1080d5e0[64];
// GLOBAL: GAME 0x107c0f4c
int g_107c0f4c;

// FUNCTION: GAME 0x101627f0
void GAM_101627f0(int i)
{
    g_107c0c10.m_01 = i;
    g_107c0c10.m_05 = g_1080d5e0[i];
    g_107c0c10.m_type = 0x5a;
    if (!g_1020da80) {
        if (g_107c0fa0)
            GAM_1014b640(*g_107c0fa0, &g_107c0c10, 9, 1, 0);
        else
            GAM_1014b640(g_107c0f4c, &g_107c0c10, 9, 1, 0);
    } else {
        GAM_1014b800(2, &g_107c0c10, 9, 1, 0);
    }
}

struct s_GAM_mpPl;
extern s_GAM_mpPl *g_107ae9c8[64];
void GAM_10119f10(int a);                           // 0x10119f10

// FUNCTION: GAME 0x101651b0
void SC_MP_RecoverAllNoAiPlayers()
{
    GAM_10119f10(1);
    for (unsigned int i = 0; i < 64; i++) {
        s_GAM_pl20 *p = (s_GAM_pl20 *)g_107ae9c8[i];
        if (p && p->m_20 >= 3 && p->m_10 != 2) {
            int id = p->m_00;
            g_107bdc88.m_type = 0xd;
            g_107bdc88.m_val = id;
            GAM_1014b800(2, &g_107bdc88, 5, 1, 0);
            p->m_10c = 1;
            p->m_110 = 3;
            p->m_114 = 0.1f;
        }
    }
}

void GAM_1013eab0(int to, unsigned int a, unsigned int b, int c); // 0x1013eab0

// STUB: GAME 0x10165410 arg load order / branch layout
void GNET_SendComCo(int to, unsigned int a, unsigned int b, int c)
{
    if (b <= 15 && a <= 15) {
        GAM_1013eab0(to, a, b, c);
        g_107ad07e.m_type = 1;
        g_107ad07e.m_01 = (char)((((char)c << 3) + (char)a) << 4) + (char)b;
        GAM_1014b640(to, &g_107ad07e, 2, 1, 0);
    } else {
        COM_message("GNET_SendComCo() error %d , %d", a, b);
    }
}

#pragma pack(push, 1)
struct s_GAM_msgStr {
    char m_type;
    char m_01;
    unsigned char m_len;
    char m_str[0x100];
};
#pragma pack(pop)

// GLOBAL: GAME 0x107c104c
s_GAM_msgStr g_107c104c;

// FUNCTION: GAME 0x10166550
void GAM_10166550(int to, char a, char *s)
{
    g_107c104c.m_01 = a;
    g_107c104c.m_type = 0x57;
    g_107c104c.m_len = (unsigned char)strlen(s);
    strcpy(g_107c104c.m_str, s);
    GAM_1014b800(to, &g_107c104c, g_107c104c.m_len + 3, 1, 0);
}

// FUNCTION: GAME 0x10169e00
int GAM_10169e00(void *a, int b, int c)
{
    int s[4];
    memset(s, 0, sizeof(s));
    s[2] = b;
    s[3] = c;
    s[0] = 0x10;
    unsigned int r = NET_GetClientAddress((void *)g_1020da80, a, (s_NetAddress *)s);
    if (r == 0 || r == 0x10b || r == 0xa)
        return 1;
    return 0;
}

// GLOBAL: GAME 0x107bdd4c
char g_107bdd4c[0x80];
void GAM_1014ec40(int to, int a);                   // 0x1014ec40

// FUNCTION: GAME 0x1016d6f0
void GAM_1016d6f0(int to, int on)
{
    if (on) {
        unsigned int n = strlen(g_107bdd4c) + 1;
        g_107c104c.m_len = (unsigned char)n;
        g_107c104c.m_type = (char)0x88;
        g_107c104c.m_01 = 1;
        memcpy(g_107c104c.m_str, g_107bdd4c, n);
        GAM_1014b800(to, &g_107c104c, n + 3, 1, 0);
        GAM_1014ec40(to, 0);
    } else {
        g_107c104c.m_type = (char)0x88;
        g_107c104c.m_01 = 0;
        GAM_1014b800(to, &g_107c104c, 2, 1, 0);
    }
}

struct s_GAM_d14e0_info {
    int m_00;
    int m_04;
    int m_08;
    unsigned char _0c[8];
    int m_14;
    c_Vector3 m_18;
    c_Vector3 m_24;
};

#pragma pack(push, 1)
struct s_GAM_msg29 {
    char m_type;
    int m_00;
    int m_04;
    int m_14;
    int m_08;
    c_Vector3 m_18;
    c_Vector3 m_24;
};
#pragma pack(pop)

// FUNCTION: GAME 0x101d1400
void GAM_101d1400(int to)
{
    for (unsigned int i = 0; i < g_1082ed64; i++) {
        s_GAM_d14e0_info *e = (s_GAM_d14e0_info *)g_1082cab8[i];
        s_GAM_msg29 m;
        m.m_type = 0x2e;
        m.m_00 = e->m_00;
        m.m_04 = e->m_04;
        m.m_14 = e->m_14;
        m.m_08 = e->m_08;
        m.m_18 = e->m_18;
        m.m_24 = e->m_24;
        GAM_1014b800(to, &m, 0x29, 1, 0);
    }
}

static inline int GAM_FileSeek(HANDLE h, LONG off, DWORD mode, DWORD *pos)
{
    DWORD r = SetFilePointer(h, off, NULL, mode);
    if (r == 0xffffffff)
        return 3;
    if (pos)
        *pos = r;
    return 0;
}

// FUNCTION: GAME 0x100230c0
int GAM_FileSize(HANDLE h, DWORD *size)
{
    DWORD cur, end;
    if (GAM_FileSeek(h, 0, FILE_CURRENT, &cur))
        return 3;
    if (GAM_FileSeek(h, 0, FILE_END, &end))
        return 3;
    if (GAM_FileSeek(h, cur, FILE_BEGIN, NULL))
        return 3;
    *size = end;
    return 0;
}

// FUNCTION: GAME 0x10023a40
void GAM_GetSysTime(int *out)
{
    SYSTEMTIME t;
    GetSystemTime(&t);
    out[0] = t.wYear;
    out[1] = t.wMonth;
    out[2] = t.wDay;
    out[3] = t.wHour;
    out[4] = t.wMinute;
    out[5] = t.wSecond;
}

struct s_REN_spwiz {
    float r, r2;
    float s, s2;
    float t;
};

class c_GAM_spwiz {
public:
    void Apply();                                   // 0x100d9ca0
    void Reset();                                   // 0x100d9970
    void ResetOff();                                // 0x100d99e0

    int m_00;
    float m_04;
    float m_08;
    float m_0c;
    float m_10;
    float m_14;
    unsigned long _18;
    int m_1c;
    int m_20;
    unsigned long _24;
    int m_28;

    void ResetCommon(s_REN_spwiz *sw)
    {
        m_04 = 1.0f;
        m_08 = 1.0f;
        m_0c = 1.0f;
        m_10 = 1.0f;
        m_14 = 1.0f;
        sw->r = 1.0f;
        sw->r2 = 1.0f;
        sw->s = 1.0f;
        sw->s2 = 1.0f;
        m_20 = 0;
        m_28 = 0;
        m_00 = 1;
        REN_SetSpWiz(sw);
    }
};

// FUNCTION: GAME 0x100d9970
void c_GAM_spwiz::Reset()
{
    s_REN_spwiz sw;
    ResetCommon(&sw);
    int v = m_1c;
    if (g_1077748c)
        g_1077748c->V162(&v);
}

// FUNCTION: GAME 0x100d99e0
void c_GAM_spwiz::ResetOff()
{
    s_REN_spwiz sw;
    ResetCommon(&sw);
    int v = m_1c;
    if (g_1077748c)
        g_1077748c->V162(&v);
    m_00 = 0;
}

// FUNCTION: GAME 0x100d9ca0
void c_GAM_spwiz::Apply()
{
    s_REN_spwiz sw;
    sw.r = m_08;
    sw.r2 = sw.r * sw.r;
    sw.s = m_0c;
    sw.s2 = sw.s * sw.s;
    REN_SetSpWiz(&sw);
    int v = m_1c;
    if (g_1077748c)
        g_1077748c->V162(&v);
}

class c_GAM_replayShot {
public:
    void Shot();                                    // 0x101493d0

    unsigned long _00[2];
    char m_name[0x80];              // +0x08
    int m_88;                       // +0x88
    unsigned int m_8c;              // +0x8c
};

// FUNCTION: GAME 0x101493d0
void c_GAM_replayShot::Shot()
{
    char buf[0x100];
    if (m_8c > 0) {
        sprintf(buf, "replay\\bmp\\%s_%02d_%04d.bmp", m_name, m_88, m_8c);
        COM_CreateDirForFile(buf);
        g_1077748c->V140(buf, 0, 0);
    }
    m_8c++;
}

struct s_GAM_snd4c {
    void Stop(int a, int b);                        // 0x10118c30
    void Load(char *buf, unsigned long &pos);      // 0x10118a60
    void Save();                                    // 0x10118930
    unsigned char _00[0x14];
    int m_14;
    unsigned long _18;
    int m_1c;
    unsigned char _20[0x18];
    float m_38;
    float m_3c;
    int m_40;
    int m_44;
    unsigned long _48;
};

// GLOBAL: GAME 0x1071d078
s_GAM_snd4c g_1071d078[1];
// GLOBAL: GAME 0x10775d00
s_GAM_snd4c g_10775d00[1];
// GLOBAL: GAME 0x10770d54
unsigned int g_10770d54;
extern int g_10768760;

// FUNCTION: GAME 0x10119f10
void GAM_StopSpeech(int all)
{
    unsigned int i;
    for (i = 0; i < g_10770d54; i++)
        g_10775d00[i].Stop(1, 1);
    g_10770d54 = 0;
    if (all) {
        for (i = 0; i < g_1071d06c; i++)
            g_1071d078[i].Stop(1, 1);
        g_1071d06c = 0;
    }
}

// FUNCTION: GAME 0x1011a1c0
void GAM_ResetSpeech()
{
    unsigned int i;
    for (i = 0; i < g_1071d06c; i++)
        g_1071d078[i].Stop(0, 1);
    g_1071d06c = 0;
    for (i = 0; i < g_10770d54; i++)
        g_10775d00[i].Stop(0, 1);
    g_10770d54 = 0;
    memset(&g_10768760, 0, 11 * 4);
}

// FUNCTION: GAME 0x10118db0
float SC_RadioGetWillTalk()
{
    float best = 0.0f;
    int i;
    for (i = 0; g_1071d06c > i; i++) {
        s_GAM_snd4c *e = &g_1071d078[i];
        if (!e->m_44 && !e->m_40 && best < e->m_38)
            best = e->m_38;
    }
    for (i = 0; g_10770d54 > i; i++) {
        s_GAM_snd4c *e = &g_10775d00[i];
        if (!e->m_44 && !e->m_40) {
            if (best < (e->m_38 + e->m_3c))
                best = (e->m_3c + e->m_38);
        }
    }
    return best;
}

// FUNCTION: GAME 0x10118e30
float GAM_SpeechMaxTimeId(int id)
{
    float best = 0.0f;
    unsigned int i;
    for (i = 0; i < g_1071d06c; i++) {
        s_GAM_snd4c *e = &g_1071d078[i];
        if (e->m_44 == id && best < e->m_38)
            best = e->m_38;
    }
    for (i = 0; i < g_10770d54; i++) {
        s_GAM_snd4c *e = &g_10775d00[i];
        if (e->m_44 == id) {
            float t = e->m_38 + e->m_3c;
            if (best < t)
                best = t;
        }
    }
    return best;
}

// FUNCTION: GAME 0x1011bcf0
void SC_SetObjectives(unsigned int n, void *src)
{
    if (n > 15)
        n = 15;
    g_1072341c = n;
    memcpy(g_107632f0, src, n * 8);
    g_10763368 = 0x84c;
    g_1075ca54 = 4.0f;
    SNDS_PlaySound(0, 0x2ad1, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
}

// GLOBAL: GAME 0x1075cdb0
unsigned int g_1075cdb0;
// GLOBAL: GAME 0x1075cdb4
unsigned int g_1075cdb4;

class c_GAM_dlgQ {
public:
    void Init(int a);                               // 0x1011e8a0
};

void GAM_1010af50(int *buf, int *n);                // 0x1010af50

// FUNCTION: GAME 0x1011eb80
void GAM_DlgQPrev()
{
    int n;
    int buf[100];
    n = 100;
    GAM_1010af50(buf, &n);
    if (!g_1075cda0)
        ((c_GAM_dlgQ *)&g_1075cda0)->Init(1);
    if (g_1075cda0 && (unsigned int)g_1075cda4 > 0 && (unsigned int)g_1075cda4 <= 2
        && g_1075cdb0 > 0) {
        SNDS_PlaySound(0, 0x784, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
        g_1075cdb0--;
    }
}

// FUNCTION: GAME 0x1011ec20
void GAM_DlgQNext()
{
    if (!g_1075cda0)
        ((c_GAM_dlgQ *)&g_1075cda0)->Init(1);
    if (g_1075cda0 && (unsigned int)g_1075cda4 > 0 && (unsigned int)g_1075cda4 <= 2
        && g_1075cdb0 < g_1075cdb4 - 1) {
        SNDS_PlaySound(0, 0x785, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
        g_1075cdb0++;
    }
}

extern int g_10768770;
extern int g_10768778;

// FUNCTION: GAME 0x1011a8f0
void HUD_SPCH_RadioEnd()
{
    if (!g_10768770)
        COM_message("HUD_SPCH_RadioEnd() error");
    int i;
    for (i = g_10770d54 - 1; i != -1; i--)
        if (g_10775d00[i].m_14 == g_10768770)
            break;
    g_10775d00[i].m_1c = 1;
    g_10768770 = 0;
    g_10768778 = 0;
}

struct s_GAM_cmpXf {
    unsigned char _00[0x14];
    float m_14;
};

struct s_GAM_cmpObj {
    unsigned char _00[0x5c];
    s_GAM_cmpXf *m_5c;
    unsigned long _60;
    unsigned int m_64;
};

struct s_GAM_cmpNod {
    unsigned long _00;
    s_GAM_cmpObj *m_04;
};

class c_GAM_fpv_compas {
public:
    void Set(s_NOD *root);                          // 0x1011bac0

    s_GAM_cmpNod *m_00;
    s_NOD *m_04;
    float m_08;
    float m_0c;
};

// FUNCTION: GAME 0x1011bac0
void c_GAM_fpv_compas::Set(s_NOD *root)
{
    if (!m_00) {
        m_00 = (s_GAM_cmpNod *)BES_GetNod(root, "Strelka");
        if (!m_00) {
            OSI_Set("c_GAM_fpv_compas::Set() failed");
            return;
        }
        m_04 = BES_GetNod(root, "sipka");
        m_08 = 0;
        m_0c = 0;
    }
    s_GAM_cmpObj *o = m_00->m_04;
    o->m_5c->m_14 = -m_08;
    o->m_64 |= 4;
}

unsigned short *GAM_101d7632(unsigned short *s);    // 0x101d7632

class c_GAM_txt3 {
public:
    void Set(unsigned long *ids);                   // 0x1011e500
    void SetU(unsigned long *ids)
    {
        if (ids) {
            for (unsigned int i = 0; i < 3; i++) {
                m_04[i] = ids[i];
                if (ids[i])
                    m_10[i] = GAM_101d7632(WTXT_Get(ids[i]));
                else
                    m_10[i] = NULL;
            }
            m_1c = 0;
            m_20 = 0;
            *(float *)&m_24 = 0.0f;
            m_00 = 1;
        } else {
            m_00 = 0;
        }
    }

    int m_00;
    unsigned long m_04[3];
    unsigned short *m_10[3];
    int m_1c, m_20, m_24;
};

// FUNCTION: GAME 0x1011e500
void c_GAM_txt3::Set(unsigned long *ids)
{
    if (ids) {
        for (int i = 0; i < 3; i++) {
            m_04[i] = ids[i];
            if (ids[i])
                m_10[i] = GAM_101d7632(WTXT_Get(ids[i]));
            else
                m_10[i] = NULL;
        }
        m_1c = 0;
        m_20 = 0;
        m_24 = 0;
        m_00 = 1;
    } else {
        m_00 = 0;
    }
}

extern c_GAM_txt3 g_10770e58;

// FUNCTION: GAME 0x1011e810
void SC_ShowMovieInfo(unsigned long *ids) { g_10770e58.SetU(ids); }

// GLOBAL: GAME 0x10797dd0
HWND g_10797dd0;
// GLOBAL: GAME 0x10795fd0
int g_10795fd0[0x180];
// GLOBAL: GAME 0x1079ca70
int g_1079ca70;

BOOL CALLBACK GAM_10140090(HWND, UINT, WPARAM, LPARAM); // 0x10140090
void GAM_1013ff50();                                // 0x1013ff50

// FUNCTION: GAME 0x10140ac0
void GAM_OpenDedicated()
{
    if (!g_10797dd0) {
        memset(g_10795fd0, 0, sizeof(g_10795fd0));
        CreateDialogParamA(g_1077748c->V25(), "IDD_GAM_DEDICATED", g_1077748c->V24(), GAM_10140090,
                           (LPARAM)GAM_1013ff50);
        ShowWindow(g_10797dd0, SW_SHOW);
        SetFocus(g_10797dd0);
        g_1079ca70 = 1;
    }
}

// GLOBAL: GAME 0x107778f8
int g_107778f8;
// GLOBAL: GAME 0x107778fc
int g_107778fc;

// FUNCTION: GAME 0x1012e3e0
void GAM_1012e3e0()
{
    g_107778f8 = 2;
    g_107778fc = 0;
}

class c_GAM_ev12 {
public:
    void Set(int a, int b);                         // 0x10112090
    void OnHttp(int a, int *m);                     // 0x10112310

    int m_00;
    int m_04x;
    int m_08;
    int m_0c;
    int m_10;
};

// FUNCTION: GAME 0x10112090
void c_GAM_ev12::Set(int a, int b)
{
    m_0c = b;
    m_10 = a;
    m_00 = 1;
    m_08 = 0;
}

struct s_GAM_animEvt {
    int v[10];
};

// GLOBAL: GAME 0x1022cfa0
s_GAM_animEvt g_1022cfa0;
extern HWND g_104f59b0;
BOOL CALLBACK GAM_10085b30(HWND, UINT, WPARAM, LPARAM); // 0x10085b30

// FUNCTION: GAME 0x10085e00
int GAM_EditAnimEvent(s_GAM_animEvt *e)
{
    g_1022cfa0 = *e;
    if (DialogBoxParamA(g_1077748c->V25(), "IDD_ED_ANIMED_EVENTPROPS", g_104f59b0, GAM_10085b30, 0)) {
        *e = g_1022cfa0;
        return 1;
    }
    return 0;
}

class c_GNET_replay {
public:
    int IsMsgForMain(char *msg, int len);           // 0x1016a400
};

// FUNCTION: GAME 0x1016a400
int c_GNET_replay::IsMsgForMain(char *msg, int len)
{
    if (len == 4)
        return 1;
    switch ((unsigned char)*msg) {
    case 2: case 8: case 14: case 16: case 22: case 24: case 29: case 35: case 39: case 41: case 42:
    case 43: case 44: case 49: case 51: case 52: case 54: case 55: case 57: case 58: case 59:
    case 63: case 64: case 65: case 68: case 71: case 73: case 77: case 81: case 84: case 85:
    case 87: case 92: case 93: case 94: case 95: case 99: case 100: case 102: case 103: case 105:
    case 107: case 110: case 111: case 112: case 128: case 130: case 131: case 134: case 136:
        return 0;
    case 4: case 5: case 6: case 9: case 10: case 12: case 13: case 17: case 19: case 21: case 26:
    case 28: case 32: case 33: case 37: case 38: case 46: case 48: case 61: case 67: case 69:
    case 76: case 80: case 90: case 91: case 97: case 109: case 121: case 123: case 125: case 127:
    case 137: case 138: case 139: case 140:
        return 1;
    default:
        COM_message("c_GNET_replay::IsMsgForMain() : unknown message: %d", *msg);
        return 1;
    }
}

// FUNCTION: GAME 0x10036f10
void GAM_LoadTexDBs()
{
    unsigned char ff[0x10];
    g_1077748c->ClearTexDB();
    g_1077748c->LoadTexDB("dev\\TexDB.dat");
    char *n = BF_FindFirstFile("dev\\texdb_*.dat", 0, (s_BF_FindFile *)ff);
    while (n) {
        g_1077748c->LoadTexDB(n);
        n = BF_FindNextFile((s_BF_FindFile *)ff);
    }
}

// GLOBAL: GAME 0x1071dad0
int g_1071dad0;
// GLOBAL: GAME 0x1071dad4
int g_1071dad4;
// GLOBAL: GAME 0x1071dae4
void *g_1071dae4;
extern int g_107cfc58;

struct s_GAM_netMode {
    int m_00;
};
extern s_GAM_netMode g_10777d28;
void GAM_10117b30(int type, int v);                 // 0x10117b30

// FUNCTION: GAME 0x101186e0
void GAM_101186e0(int v)
{
    if (g_1071dad0) {
        if (g_1071dae4) {
            HeapFree(g_heap, 0, g_1071dae4);
            g_1071dae4 = NULL;
        }
        g_1071dae0 = 0;
        g_1071dad4 = 0;
        g_1071dad0 = 0;
        return;
    }
    if (!g_10777d28.m_00) {
        GAM_10117b30(5, v);
        return;
    }
    if (v && g_107cfc58)
        GAM_10117b30(10, v);
}


// FUNCTION: GAME 0x10112310
void c_GAM_ev12::OnHttp(int a, int *m)
{
    switch (m_00) {
    case 2:
        switch (m[0]) {
        case 1:
            m_00 = 3;
            m_04x = 0;
            return;
        case 2:
            OSI_Set("downloading info http: %d/%d", m[3], m[2]);
            return;
        case 3:
            m_00 = 3;
            m_04x = 1;
            return;
        }
        break;
    case 4:
        switch (m[0]) {
        case 1:
            m_00 = 5;
            m_04x = 0;
            return;
        case 2:
            OSI_Set("downloading version http: %d/%d", m[3], m[2]);
            return;
        case 3:
            m_00 = 5;
            m_04x = 1;
            return;
        }
        break;
    }
}

struct s_GAM_srv90 {
    unsigned char m_flags;
    unsigned char _01[0x8b];
    int m_8c;
};

class c_GAM_srvList {
public:
    void Collect(int *out, unsigned int *cnt);      // 0x10117aa0

    unsigned char _00[0x10];
    unsigned int m_10;
    s_GAM_srv90 *m_14;
};

// FUNCTION: GAME 0x10117aa0
void c_GAM_srvList::Collect(int *out, unsigned int *cnt)
{
    unsigned int n = 0;
    unsigned int i;
    for (i = 0; i < m_10; i++) {
        if (m_14[i].m_flags & 2) {
            out[n++] = m_14[i].m_8c;
            if (n == *cnt)
                return;
        }
    }
    if (!n) {
        for (i = 0; i < m_10; i++) {
            if (m_14[i].m_flags & 1) {
                out[n++] = m_14[i].m_8c;
                if (n == *cnt)
                    return;
            }
        }
    }
    *cnt = n;
}

// GLOBAL: GAME 0x106b454c
int g_106b454c;
// GLOBAL: GAME 0x10762afc
unsigned int g_10762afc;
// GLOBAL: GAME 0x1071d880
int g_1071d880[16];

// FUNCTION: GAME 0x1011bdc0
void SC_ShowHelp(int *ids, unsigned int n, float t)
{
    if (!g_106b454c) {
        g_10762afc = 0;
        g_10209624 = -1.0f;
        return;
    }
    if (n <= 16)
        g_10762afc = n;
    else
        g_10762afc = n = 16;
    if (n) {
        memcpy(g_1071d880, ids, n * 4);
        SNDS_PlaySound(0, 0x2ad2, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
    }
    g_10209624 = t;
}

struct s_GAM_optDef {
    int _00;
    int _04;
    char m_08[0xc];
    int m_14;
};

struct s_GAM_optEnt {
    int _00;
    int _04;
    int m_type;
    int m_def;
    int m_10;
    int m_14;
};

extern s_GAM_optDef g_102065d0[];

class c_GAM_optPanel {
public:
    void Func_10100520(unsigned int i, int a, int b, int v); // 0x10100520
    void Func_10100680(unsigned int i, char *name, int k, int v); // 0x10100680
    void Refresh();                                 // 0x101004a0

    unsigned char _00[0x118];
    unsigned int m_118;
    unsigned char _11c[8];
    s_GAM_optEnt *m_124;
    unsigned char _128[0x14];
    char *m_13c;
};

// FUNCTION: GAME 0x101004a0
void c_GAM_optPanel::Refresh()
{
    for (unsigned int i = 0; i < m_118; i++) {
        s_GAM_optDef *d = &g_102065d0[m_124[i].m_def];
        s_GAM_optEnt *e = &m_124[i];
        switch (e->m_type) {
        case 1:
            Func_10100520(i, e->m_14, e->m_10, *(int *)(m_13c + d->m_14));
            break;
        case 2:
            Func_10100680(i, d->m_08, 2, *(int *)(m_13c + d->m_14));
            break;
        }
    }
}

struct s_GAM_rnd80 {
    float m_00;
    float m_04;
    unsigned char _08[0xec];
};

extern s_GAM_rnd80 g_10797e78[80];

// FUNCTION: GAME 0x1013cbb0
void GAM_RandomizeSlots()
{
    int n = 80;
    float *f = &g_10797e78[0].m_04;
    do {
        srand(timeGetTime());
        f[-1] = (rand() * 3.0518509e-05f) + rand() + 1234.0f;
        f[0] = (rand() * 3.0518509e-05f) * 2.0f + 0.3f;
        f += sizeof(s_GAM_rnd80) / 4;
    } while (--n);
}

// FUNCTION: GAME 0x1011df90
void GAM_SetFadeRate(int on, float t)
{
    if ((float)fabs(t) < 0.05f) {
        if (on) {
            *(float *)&g_10777438 = 1.0f;
            *(float *)&g_10777430 = 1.0f;
            *(float *)&g_10777434 = 0.0f;
        } else {
            *(float *)&g_10777438 = 0.0f;
            *(float *)&g_10777430 = 0.0f;
            *(float *)&g_10777434 = 0.0f;
        }
        return;
    }
    *(float *)&g_10777430 = 1.0f;
    *(float *)&g_10777434 = 1.0f / (t + 1e-7f);
    if (!on)
        *(float *)&g_10777430 = 0.0f;
}

#define FADE_TGT (*(float *)&g_10777430)
#define FADE_RATE (*(float *)&g_10777434)
#define FADE_CUR (*(float *)&g_10777438)

// FUNCTION: GAME 0x1011e060
void GAM_FadeTick(float dt)
{
    if (FADE_RATE != 0.0f && FADE_TGT != FADE_CUR) {
        if (FADE_CUR < FADE_TGT) {
            FADE_CUR += FADE_RATE * dt;
            if (FADE_CUR > FADE_TGT) {
                FADE_CUR = FADE_TGT;
                FADE_RATE = 0.0f;
            }
        } else {
            FADE_CUR -= FADE_RATE * dt;
            if (FADE_CUR < FADE_TGT) {
                FADE_CUR = FADE_TGT;
                FADE_RATE = 0.0f;
            }
        }
    }
}

struct s_GAM_netId {
    unsigned char _00[8];
    int m_08;
    int m_0c;
    int m_10;
};

struct s_GAM_aiPl {
    unsigned char _00[0xf4];
    s_GAM_netId *m_f4;
};

struct s_GAM_plRef {
    unsigned char _00[0x10c];
    int m_10c;
};

extern int g_10779294;
extern int g_10777350;
extern int g_10777354;
extern int g_10777324;
s_GAM_plRef *GAM_PL_FindByNetId(unsigned int id);   // 0x1018ec80

// FUNCTION: GAME 0x10125e50
void GAM_SaveScriptState()
{
    int id;
    s_GAM_aiPl *p = (s_GAM_aiPl *)g_10776d1c;
    if (p && p->m_f4)
        id = (((p->m_f4->m_08 << 8) + p->m_f4->m_0c) << 16) + p->m_f4->m_10;
    else
        id = -1;
    GAM_SAV_Extend(&id, 4);
    GAM_SAV_Extend(&g_10768544, 4);
    GAM_SAV_Extend(&g_107632e0, 0xc);
    GAM_SAV_Extend(&g_1075ce1c, 4);
    GAM_SAV_Extend(&g_10779294, 4);
    GAM_SAV_Extend(&g_10777350, 4);
    GAM_SAV_Extend(&g_10777354, 4);
    GAM_SAV_Extend(&g_10777324, 4);
    id = 0;
    GAM_SAV_Extend(&id, 4);
    GAM_SAV_Extend(g_10723318, 0x104);
}

// FUNCTION: GAME 0x10125f00
void GAM_LoadScriptState(char *buf, unsigned long &pos)
{
    int id;
    s_GAM_plRef *p;
    GAM_SAV_Get(&id, buf, pos, 4);
    if (id != -1 && (p = GAM_PL_FindByNetId(id)) != 0)
        g_10776d1c = p->m_10c;
    else
        g_10776d1c = 0;
    GAM_SAV_Get(&g_10768544, buf, pos, 4);
    GAM_SAV_Get(&g_107632e0, buf, pos, 0xc);
    GAM_SAV_Get(&g_1075ce1c, buf, pos, 4);
    GAM_SAV_Get(&g_10779294, buf, pos, 4);
    GAM_SAV_Get(&g_10777350, buf, pos, 4);
    GAM_SAV_Get(&g_10777354, buf, pos, 4);
    GAM_SAV_Get(&g_10777324, buf, pos, 4);
    GAM_SAV_Get(&id, buf, pos, 4);
    GAM_SAV_Get(g_10723318, buf, pos, 0x104);
}

struct s_GAM_threat {
    int *m_ent;
    int m_id;
    int m_type;
    float m_t;
    float m_v;
};

class c_GAM_threatList {
public:
    void Add(int *ent, int type, float t, float v); // 0x101271a0
    void Tick(float dt);                            // 0x10127260
    int Check(struct s_GAM_mpPl *self, int type);   // 0x10127300

    unsigned int m_count;
    s_GAM_threat m_e[128];
};

// FUNCTION: GAME 0x101271a0
void c_GAM_threatList::Add(int *ent, int type, float t, float v)
{
    for (unsigned int i = 0; i < m_count; i++) {
        if (m_e[i].m_ent == ent) {
            if (m_e[i].m_type == 1) {
                if (type == 1) {
                    m_e[i].m_t = t;
                    m_e[i].m_v = v;
                    return;
                }
            } else if (type != 1) {
                m_e[i].m_type = type;
                m_e[i].m_t = t;
                m_e[i].m_v = v;
                return;
            }
        }
    }
    if (m_count < 128) {
        m_e[m_count].m_ent = ent;
        m_e[m_count].m_id = *ent;
        m_e[m_count].m_type = type;
        m_e[m_count].m_t = t;
        m_e[m_count].m_v = v;
        m_count++;
    }
}

struct s_GAM_mpHp {
    int _00;
    int _04;
    float m_08;
    float m_0c;
};

struct s_GAM_mpPlSt {
    int m_00;
    unsigned char _04[0x2cc];
    s_GAM_mpHp *m_2d0;
};

struct s_GAM_mpPl {
    unsigned char _00[0x14];
    int m_14;
    unsigned char _18[0xdc];
    s_GAM_mpPlSt *m_f4;
};

s_GAM_mpPl *GAM_MpPl_1014b590(int id);             // 0x1014b590

// FUNCTION: GAME 0x10127260
void c_GAM_threatList::Tick(float dt)
{
    for (unsigned int i = 0; i < m_count; i++) {
        s_GAM_mpPl *p = GAM_MpPl_1014b590(m_e[i].m_id);
        if (p && p->m_f4 && p->m_f4->m_00 == 1)
            m_e[i].m_t -= dt;
        else
            m_e[i].m_t = -1.0f;
        if (m_e[i].m_t < 0.0f) {
            m_count--;
            m_e[i] = m_e[m_count];
            i--;
        }
    }
}

// FUNCTION: GAME 0x10127300
int c_GAM_threatList::Check(s_GAM_mpPl *self, int type)
{
    for (unsigned int i = 0; i < m_count; i++) {
        s_GAM_threat *e = &m_e[i];
        if (e->m_type != type)
            continue;
        s_GAM_mpPl *p = GAM_MpPl_1014b590(e->m_id);
        if (!p || p == self || p->m_14 != self->m_14)
            continue;
        switch (type) {
        case 2:
            if (p->m_f4 && p->m_f4->m_00 == 1
                && p->m_f4->m_2d0->m_08 < p->m_f4->m_2d0->m_0c)
                return 1;
            break;
        case 3:
            if (p->m_f4 && p->m_f4->m_00 == 1)
                return 1;
            break;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10128a70
void GAM_InitTracerOffs()
{
    ((float *)g_107782c0)[0] = -0.33f;
    ((float *)g_107782c0)[1] = 0.86f;
    ((float *)g_107782c0)[2] = 0.68f;
    ((float *)g_107782c0)[3] = -1.01f;
    ((float *)g_107782c0)[4] = 0.04f;
    ((float *)g_107782c0)[5] = 0.23f;
    ((float *)g_107782c0)[6] = -1.35f;
    ((float *)g_107782c0)[7] = -0.15f;
    ((float *)g_107782c0)[8] = 0.3f;
    ((float *)g_107782c0)[9] = -0.81f;
    ((float *)g_107782c0)[10] = -0.12f;
    ((float *)g_107782c0)[11] = 0.22f;
    ((float *)g_107782c0)[12] = -1.66f;
    ((float *)g_107782c0)[13] = 1.14f;
    ((float *)g_107782c0)[14] = -0.05f;
    ((float *)g_107782c0)[15] = -0.56f;
    ((float *)g_107782c0)[16] = -0.18f;
    ((float *)g_107782c0)[17] = 0.2f;
    ((float *)g_107782c0)[18] = -1.39f;
    ((float *)g_107782c0)[19] = -0.54f;
    ((float *)g_107782c0)[20] = 0.51f;
}

class c_GAM_typer {
public:
    void Tick(float dt);                            // 0x1011e570

    int m_state;
    unsigned long m_txt[3];
    unsigned int m_len[3];
    int m_line;
    unsigned int m_pos;
    float m_t;
};

// FUNCTION: GAME 0x1011e570
void c_GAM_typer::Tick(float dt)
{
    if (m_state != 1)
        return;
    m_t += dt;
    if (m_t > 0.1f) {
        m_t -= 0.05f;
        if (m_txt[m_line] && WTXT_Get(m_txt[m_line])[m_pos] > 0x20)
            SNDS_PlaySound(0, 0x2ad0, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
        m_pos++;
        if (m_pos > m_len[m_line]) {
            int l = m_line + 1;
            m_pos = 0;
            m_t = -0.5f;
            m_line = l;
            if (l == 3)
                m_state = 2;
        }
    }
}

// GLOBAL: GAME 0x10778174
HINSTANCE g_10778174;
// GLOBAL: GAME 0x10777968
void *g_10777968;
// GLOBAL: GAME 0x107776ec
unsigned int g_107776ec;

int GAM_1001f580(HINSTANCE h, int a, void **data, unsigned int *count); // 0x1001f580
int GAM_1001fed0(void *p);                          // 0x1001fed0
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6

// FUNCTION: GAME 0x10128b50
BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
    g_heap = GetProcessHeap();
    switch (reason) {
    case DLL_PROCESS_ATTACH: {
        void *data;
        unsigned int count;
        g_10778174 = hinst;
        if (!GAM_1001f580(hinst, 0, &data, &count)) {
            g_107776ec = count * 4;
            g_10777968 = GAM_101d5acf(g_107776ec);
            memcpy(g_10777968, data, g_107776ec);
            GAM_1001fed0(data);
        }
        break;
    }
    case DLL_PROCESS_DETACH:
        if (g_10777968) {
            GAM_101d59e6(g_10777968);
            g_10777968 = 0;
        }
        g_107776ec = 0;
        OutputDebugStringA("Game.dll: Leaks check\n");
        break;
    }
    return TRUE;
}

extern unsigned char g_10210e30[0x48];

class c_GAM_saveObj {
public:
    void Save();                                    // 0x10136490
    void Load(char *buf, unsigned long &pos);       // 0x10136560

    int m_00;
};

#define SOFS(o) ((char *)this + (o))

// FUNCTION: GAME 0x10136490
void c_GAM_saveObj::Save()
{
    int v = m_00 + 0x10000;
    GAM_SAV_Extend(&v, 4);
    GAM_SAV_Extend(SOFS(0x04), 4);
    GAM_SAV_Extend(SOFS(0x08), 4);
    GAM_SAV_Extend(SOFS(0x0c), 4);
    GAM_SAV_Extend(SOFS(0x10), 4);
    GAM_SAV_Extend(SOFS(0x14), 4);
    GAM_SAV_Extend(SOFS(0x18), 4);
    GAM_SAV_Extend(SOFS(0x1c), 4);
    GAM_SAV_Extend(SOFS(0x20), 4);
    GAM_SAV_Extend(SOFS(0x290), 4);
    GAM_SAV_Extend(SOFS(0x298), 4);
    GAM_SAV_Extend(SOFS(0x29c), 4);
    GAM_SAV_Extend(SOFS(0x2a0), 4);
    GAM_SAV_Extend(SOFS(0x2a4), 4);
    GAM_SAV_Extend(SOFS(0x35c), 4);
    GAM_SAV_Extend(SOFS(0x3f4), 4);
    GAM_SAV_Extend(g_10210e30, 0x48);
}

// FUNCTION: GAME 0x10136560
void c_GAM_saveObj::Load(char *buf, unsigned long &pos)
{
    unsigned int v;
    GAM_SAV_Get(&v, buf, pos, 4);
    m_00 = v & 0xff;
    unsigned int ver = v >> 16;
    GAM_SAV_Get(SOFS(0x04), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x08), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x0c), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x10), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x14), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x18), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x1c), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x20), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x290), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x298), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x29c), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x2a0), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x2a4), buf, pos, 4);
    GAM_SAV_Get(SOFS(0x35c), buf, pos, 4);
    if (ver >= 1) {
        GAM_SAV_Get(SOFS(0x3f4), buf, pos, 4);
        GAM_SAV_Get(g_10210e30, buf, pos, 0x48);
    }
}

struct s_GAM_respawn {
    float m_t;
    int m_id;
};

// GLOBAL: GAME 0x107c09b8
s_GAM_respawn g_107c09b8[64];
// GLOBAL: GAME 0x1080099c
unsigned int g_1080099c;

struct s_GAM_mpPlR {
    int m_id;
    unsigned char _04[0x108];
    int m_10c;
    int m_110;
    float m_114;
};

// FUNCTION: GAME 0x101650a0
void GAM_QueueRespawn(s_GAM_mpPlR *pl, float t)
{
    if (t > 0.0f && g_1080099c < 64) {
        for (unsigned int i = 0; i < g_1080099c; i++) {
            if (g_107c09b8[i].m_id == pl->m_id) {
                g_107c09b8[i].m_t = t;
                return;
            }
        }
        g_107c09b8[g_1080099c].m_id = pl->m_id;
        g_107c09b8[g_1080099c].m_t = t;
        g_1080099c++;
        return;
    }
    int id = pl->m_id;
    g_107bdc88.m_type = 0xd;
    g_107bdc88.m_val = id;
    GAM_1014b800(2, &g_107bdc88, 5, 1, 0);
    pl->m_10c = 1;
    pl->m_110 = 3;
    pl->m_114 = 0.1f;
}

struct s_GAM_evt14 {
    int m_type;
    int m_old;
    int m_new;
    int _0c;
    int _10;
};

extern int g_1071d050;

struct s_GAM_slotTab {
    unsigned int m_num;             // +0x00
    int _04;
    s_GAM_ent40b m_ent[1];          // +0x08
};

// FUNCTION: GAME 0x101646f0
int GAM_SetSlotVal(int val, unsigned int id)
{
    s_GAM_slotTab *tab = (s_GAM_slotTab *)&g_107bf210;
    if (id < 0xffffffff) {
        unsigned int i;
        for (i = 0; i < tab->m_num; i++) {
            if (tab->m_ent[i]._00 == id) {
                s_GAM_evt14 e;
                e.m_type = 0x67;
                e.m_old = tab->m_ent[i].m_id;
                e.m_new = val;
                ((c_GAM_cb *)&g_1071d050)->Call((int)&e);
                g_107c0c10.m_type = (char)0x8a;
                g_107c0c10.m_01 = tab->m_ent[i].m_id;
                g_107c0c10.m_05 = val;
                GAM_1014b800(2, &g_107c0c10, 9, 1, 0);
                tab->m_ent[i].m_id = val;
                break;
            }
        }
        if (i == tab->m_num)
            return 0;
    }
    return 1;
}

#pragma pack(push, 1)
struct s_GAM_msg1d {
    char m_type;
    int m_id;
    short m_05;
    short m_07;
    short m_09;
    short m_0b;
};
#pragma pack(pop)

// GLOBAL: GAME 0x107c03a0
s_GAM_msg1d g_107c03a0;

class c_GAM_mpStats {
public:
    void Send(int rel, int all);                    // 0x101634e0

    int m_id;
    unsigned char _04[0x2d78];
    int m_2d7c;
    int m_2d80;
    int m_2d84;
    int m_2d88;
};

// FUNCTION: GAME 0x101634e0
void c_GAM_mpStats::Send(int rel, int all)
{
    g_107c03a0.m_type = 0x1d;
    g_107c03a0.m_id = m_id;
    g_107c03a0.m_05 = (short)m_2d80;
    g_107c03a0.m_07 = (short)m_2d84;
    g_107c03a0.m_09 = (short)m_2d7c;
    g_107c03a0.m_0b = (short)m_2d88;
    if (all) {
        if (rel)
            GAM_1014b800(2, &g_107c03a0, 0xd, 1, 0);
        else
            GAM_1014b800(2, &g_107c03a0, 0xd, 0, 0);
    } else {
        if (rel)
            GAM_1014b800(m_id, &g_107c03a0, 0xd, 1, 0);
        else
            GAM_1014b800(m_id, &g_107c03a0, 0xd, 0, 0);
    }
}

class c_GAM_pktBuf {
public:
    void Put(const void *data, unsigned int len, int a, int b, int c); // 0x1016a1c0

    char *m_buf;
    unsigned int m_used;
    unsigned int m_cap;
    unsigned int m_grow;
};

// FUNCTION: GAME 0x1016a1c0
void c_GAM_pktBuf::Put(const void *data, unsigned int len, int a, int b, int c)
{
    while (m_used + len + 0x10 > m_cap) {
        char *n = (char *)HeapAlloc(g_heap, 0, m_grow + m_cap);
        memcpy(n, m_buf, m_cap);
        if (m_buf) {
            HeapFree(g_heap, 0, m_buf);
            m_buf = 0;
        }
        m_cap += m_grow;
        m_buf = n;
    }
    *(int *)(m_buf + m_used) = c;
    m_used += 4;
    *(int *)(m_buf + m_used) = a;
    m_used += 4;
    *(int *)(m_buf + m_used) = b;
    m_used += 4;
    *(unsigned int *)(m_buf + m_used) = len;
    m_used += 4;
    memcpy(m_buf + m_used, data, len);
    m_used += len;
}

class c_GAM_demoRec {
public:
    int Close();                                    // 0x1016aa10

    unsigned char _00[0x10];
    c_GAM_pktBuf *m_10;
    FILE *m_14;
    unsigned char _18[0x50];
    unsigned int m_68;
    int _6c;
    void *m_70;
};

// FUNCTION: GAME 0x1016aa10
int c_GAM_demoRec::Close()
{
    if (m_10) {
        FILE *f = m_14;
        fwrite(&m_68, 1, 4, f);
        if (m_68)
            fwrite(m_70, 1, m_68 * 0x14, f);
        f = m_14;
        c_GAM_pktBuf *b = m_10;
        fwrite(&b->m_used, 1, 4, f);
        fwrite(b->m_buf, 1, b->m_used, f);
        fclose(m_14);
        b = m_10;
        if (b->m_buf) {
            HeapFree(g_heap, 0, b->m_buf);
            b->m_buf = 0;
        }
        b->m_used = 0;
        b->m_cap = 0;
        if (m_10) {
            HeapFree(g_heap, 0, m_10);
            m_10 = 0;
        }
        return 1;
    }
    return 0;
}

// GLOBAL: GAME 0x1080d590
OPENFILENAMEA g_1080d590;

static void GAM_InitSaveOfn(char *file, DWORD flags)
{
    memset(&g_1080d590, 0, sizeof(g_1080d590));
    g_1080d590.lStructSize = 0x4c;
    g_1080d590.hwndOwner = g_1077748c->V24();
    g_1080d590.hInstance = g_1077748c->V25();
    g_1080d590.lpstrFilter = "Ptero-Engine-II GameSaves (*.psg)\0*.psg\0";
    g_1080d590.lpstrCustomFilter = 0;
    g_1080d590.nMaxCustFilter = 0;
    g_1080d590.nFilterIndex = 1;
    g_1080d590.lpstrFile = file;
    g_1080d590.nMaxFile = 0x104;
    g_1080d590.lpstrFileTitle = 0;
    g_1080d590.nMaxFileTitle = 0;
    g_1080d590.lpstrInitialDir = "Saves";
    g_1080d590.lpstrTitle = 0;
    g_1080d590.Flags = flags;
    g_1080d590.nFileOffset = 0;
    g_1080d590.nFileExtension = 0;
    g_1080d590.lpstrDefExt = "psg";
    g_1080d590.lCustData = 0;
    g_1080d590.lpfnHook = 0;
    g_1080d590.lpTemplateName = 0;
}

// FUNCTION: GAME 0x101b7180
BOOL GAM_SaveDlgOpen(char *file)
{
    GAM_InitSaveOfn(file, 0x281008);
    BOOL r = GetOpenFileNameA(&g_1080d590);
    INP_Clear(1);
    return r;
}

// FUNCTION: GAME 0x101b7260
BOOL GAM_SaveDlgSave(char *file)
{
    GAM_InitSaveOfn(file, 0x280008);
    BOOL r = GetSaveFileNameA(&g_1080d590);
    INP_Clear(1);
    return r;
}

struct s_GAM_rcMsg {
    s_GAM_v3 m_a;
    s_GAM_v3 m_b;
};

class c_GAM_RenderControlScript {
public:
    void DoTick(float dt);

    int m_00;
};

// FUNCTION: GAME 0x100c4c30
void c_GAM_RenderControlScript::DoTick(float dt)
{
    if (m_00) {
        s_GAM_rcMsg m;
        m.m_a = *g_1077748c->V28();
        m.m_b = *(s_GAM_v3 *)((char *)g_1077748c->V28() + 0x24);
        COM_EXCP_SetProc(0, 0x9fbde);
        COM_EXCP_SetProc(7, 0x9fbde);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x9fbdf);
        COM_EXCP_SetProc(7, 0x9fbdf);
        if (!r)
            COM_message("c_GAM_RenderControlScript::DoTick : %s", SCR_GetExecError(m_00));
    }
}

struct s_GAM_spState {
    unsigned long m[0xb];
    void Get(char *buf, unsigned long &pos);       // 0x10126420
};

// STUB: GAME 0x10118830 ebx/ebp swapped between zero const and loop counter
void GAM_Speech_Load(char *buf, unsigned long &pos)
{
    for (unsigned int a = 0; a < g_1071d06c; a++)
        g_1071d078[a].Stop(0, 1);
    g_1071d06c = 0;
    for (unsigned int b = 0; b < g_10770d54; b++)
        g_10775d00[b].Stop(0, 1);
    memset(&g_10768760, 0, sizeof(s_GAM_spState));
    g_10770d54 = 0;
    ((s_GAM_spState *)&g_10768760)->Get(buf, pos);
    GAM_SAV_Get(&g_1071d06c, buf, pos, 4);
    for (unsigned int c = 0; c < g_1071d06c; c++)
        g_1071d078[c].Load(buf, pos);
    GAM_SAV_Get(&g_10770d54, buf, pos, 4);
    for (unsigned int d = 0; d < g_10770d54; d++)
        g_10775d00[d].Load(buf, pos);
}

// FUNCTION: GAME 0x10118760
void GAM_Speech_Save()
{
    char *st = (char *)&g_10768760;
    GAM_SAV_Extend(st + 0x00, 4);
    GAM_SAV_Extend(st + 0x04, 4);
    GAM_SAV_Extend(st + 0x08, 4);
    GAM_SAV_Extend(st + 0x10, 4);
    GAM_SAV_Extend(st + 0x14, 4);
    GAM_SAV_Extend(st + 0x1c, 4);
    GAM_SAV_Extend(st + 0x20, 4);
    GAM_SAV_Extend(st + 0x24, 4);
    GAM_SAV_Extend(st + 0x28, 4);
    GAM_SAV_Extend(&g_1071d06c, 4);
    for (unsigned int a = 0; a < g_1071d06c; a++)
        g_1071d078[a].Save();
    GAM_SAV_Extend(&g_10770d54, 4);
    for (unsigned int b = 0; b < g_10770d54; b++)
        g_10775d00[b].Save();
}

struct s_GAM_hbMsg {
    int _00;
    int m_04;
    unsigned int m_08;
    void *m_0c;
    int m_10;
};

// FUNCTION: GAME 0x10111b60
void GAM_HB_CB_MsgToSrv(s_GAM_hbMsg *m)
{
    unsigned char local[0x80];
    unsigned int len = m->m_08;
    unsigned char *buf;
    if (len < 0x80)
        buf = local;
    else
        buf = (unsigned char *)HeapAlloc(g_heap, 0, len + 5);
    buf[0] = 0x84;
    *(unsigned int *)(buf + 1) = len;
    memcpy(buf + 5, m->m_0c, len);
    int to = m->m_04;
    if (!to) {
        if (!g_107c0fa0 || !(to = *g_107c0fa0)) {
            if (!(to = g_107c0f4c))
                COM_message("GAM_HB_CB_MsgToSrv() failed");
        }
    }
    GAM_1014b640(to, buf, len + 5, m->m_10, 0);
    if (buf != local && buf)
        HeapFree(g_heap, 0, buf);
}

struct s_GAM_clsPl {
    int m_00;
    unsigned char _04[0x2f64];
    int m_2f68;
    int m_2f6c;
};

struct s_GAM_mpPl;
extern s_GAM_mpPl *g_107ae9c8[64];

inline s_GAM_clsPl *GAM_ClsFind(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && ((s_GAM_clsPl *)g_107ae9c8[i])->m_00 == id)
            return (s_GAM_clsPl *)g_107ae9c8[i];
    return 0;
}

// FUNCTION: GAME 0x101633a0
int GNET_SRV_CB_ClassReq(int from, unsigned char *msg)
{
    unsigned int cls = msg[1];
    s_GAM_clsPl *p = GAM_ClsFind(from);
    if (!p) {
        g_107ae99c.m_type = 0x21;
        GAM_1014b800(from, &g_107ae99c, 1, 1, 0);
        return 2;
    }
    int o68 = p->m_2f68;
    int o6c = p->m_2f6c;
    p->m_2f68 = 0;
    p->m_2f6c = 0;
    if (cls == 0)
        COM_message("SRV: random class not supported yet");
    unsigned int cnt = 0;
    for (unsigned int i = 0; i < 64; i++) {
        s_GAM_clsPl *q = (s_GAM_clsPl *)g_107ae9c8[i];
        if (q && (q->m_2f68 == cls || q->m_2f6c == cls))
            cnt++;
    }
    p->m_2f68 = o68;
    if (cnt < (unsigned int)g_mpClassLimits[cls]) {
        p->m_2f6c = cls;
        g_107ad7e0.m_type = 0x20;
        g_107ad7e0.m_02 = from;
        g_107ad7e0.m_06 = cls;
        g_107ad7e0.m_01 = 0;
        GAM_1014b800(2, &g_107ad7e0, 10, 1, 0);
    } else {
        p->m_2f6c = o6c;
        g_107ae99c.m_type = 0x21;
        GAM_1014b800(from, &g_107ae99c, 1, 1, 0);
    }
    return 2;
}

struct s_GAM_speech {
    unsigned int m_n;
    int m_v[5];
};

#define GAM_SPEECH ((s_GAM_speech(*)[109])g_10812678)

// FUNCTION: GAME 0x101c1cd0
void GAM_LoadSpeech()
{
    unsigned long n;
    memset(g_10812678, 0, sizeof(g_10812678));
    void *ini = INI_read_file("ini\\speech.txt", "SP", "iii", &n, 0);
    unsigned int i = 0;

    if (i < n) {
        unsigned int *p = (unsigned int *)ini;
        do {
            unsigned int g = *p++;
            unsigned int e = *p++;
            if (g >= 0x20) {
                COM_message("ini\\speech.txt: group out of range: %d (max is %d)", g, 0x1f);
                p += 2;
            } else if (e >= 0x6d) {
                COM_message("ini\\speech.txt: event out of range: %d (max is %d)", e, 0x6c);
                p += 2;
            } else if (GAM_SPEECH[g][e].m_n == 5) {
                COM_message("ini\\speech.txt: group %d, event %d - too many variations (max is %d)", g, e,
                            GAM_SPEECH[g][e].m_n);
                p += 2;
            } else {
                GAM_SPEECH[g][e].m_v[GAM_SPEECH[g][e].m_n] = *p++;
                GAM_SPEECH[g][e].m_n++;
            }
        } while (++i < n);
    }

    INI_release(ini);
}

// FUNCTION: GAME 0x101b6d50
unsigned int GAM_ANM_ReadNumbers(char *name, unsigned int *out, unsigned int max, unsigned int limit)
{
    char num[0x10];
    void *f = BF_FileOpen(name, 0);
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_heap, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    unsigned int n = 0;
    unsigned int pos = 0;
    do {
        while ((buf[pos] < '0' || buf[pos] > '9') && pos < size - 1)
            pos++;
        if (pos > size - 1)
            break;
        unsigned int st = pos;
        while (buf[pos] >= '0' && buf[pos] <= '9' && pos < size)
            pos++;
        if (pos > st && pos - st < 0xf) {
            memcpy(num, buf + st, pos - st);
            num[pos - st] = 0;
            unsigned int v = atoi(num);
            out[n] = v;
            if (v < limit) {
                n++;
                if (n == max)
                    break;
            } else
                COM_message("GAM_ANM_ReadNumbers(%s) , nr %d out of limit", name, v);
        }
        pos++;
    } while (pos < size);
    if (buf)
        HeapFree(g_heap, 0, buf);
    return n;
}

// GLOBAL: GAME 0x101fddf4
float g_101fddf4 = 5.0f;

// FUNCTION: GAME 0x1008e490
BOOL CALLBACK ED_ValueDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[500];
    switch (msg) {
    case WM_INITDIALOG:
        sprintf(buf, "%f", g_101fddf4);
        SendDlgItemMessage(dlg, 0x41c, WM_SETTEXT, (WPARAM)buf, (LPARAM)buf);
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK: {
            GetWindowText(GetDlgItem(dlg, 0x41c), buf, 500);
            float f = (float)atof(buf);
            if (f < 0.001f) {
                COM_message("ERROR: value not valid! Insert value greater than 0.001");
                EndDialog(dlg, 0);
                return TRUE;
            }
            g_101fddf4 = f;
            EndDialog(dlg, 1);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(dlg, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

class c_GAM_strFile {
public:
    void Func_100861b0(char *name);                 // 0x100861b0
};

class c_GAM_stoName {
public:
    void SaveSto();

    char m_00[0x14c];
    c_GAM_strFile m_14c;
};

// FUNCTION: GAME 0x10086120
void c_GAM_stoName::SaveSto()
{
    char buf[0x200];
    strcpy(buf, m_00);
    COM_TXT_CutFilenameExtension(buf);
    strcat(buf, ".sto");
    m_14c.Func_100861b0(buf);
}

class c_GAM_smoothAng {
public:
    void Update(float a, float dt);

    unsigned char _00[8];
    float m_08;
    float m_0c;
    float m_10;
};

// FUNCTION: GAME 0x1011bb40
void c_GAM_smoothAng::Update(float a, float dt)
{
    a -= m_10;
    a = COM_hlp_SetZero2Pi(a);
    m_0c *= (float)pow(0.4f, dt);
    m_0c -= COM_hlp_GetAnglesDiff(a, m_08) * dt * 2.0f;
    m_08 = m_0c * dt + m_08;
    m_08 = COM_hlp_SetZero2Pi(m_08);
}

struct s_GAM_dirEnt {
    c_Vector3 m_pos;
    unsigned char _0c[4];
    float m_10;
    unsigned char _14[0xc];
};

class c_GAM_dirMask {
public:
    unsigned int GetMask(float x, float y, float z);

    unsigned char _00[0x324];
    unsigned int m_324;
    unsigned char _328[8];
    s_GAM_dirEnt m_330[1];
};

// FUNCTION: GAME 0x101a8e10
unsigned int c_GAM_dirMask::GetMask(float x, float y, float z)
{
    unsigned int mask = 0;
    unsigned int i = 0;
    if (m_324 > 0) {
        float *p = &m_330[0].m_10;
        do {
            if (*p < 0.0f)
                mask |= 1 << (int)(COM_hlp_SetZero2Pi(3.1415927f - (float)atan2(p[-4] - x, p[-3] - y)) * 5.092958f);
            i++;
            p += 8;
        } while (i < m_324);
    }
    return mask;
}

struct s_GAM_noiseEnt {
    int m_00;
    c_Vector3 m_04;
    float m_10;
};

class c_GAM_noises {
public:
    void Add(int id, c_Vector3 *pos);

    unsigned char _00[0x730];
    int m_730;
    unsigned int m_734;
    s_GAM_noiseEnt m_738[16];
};

// FUNCTION: GAME 0x100c87d0
void c_GAM_noises::Add(int id, c_Vector3 *pos)
{
    if (!m_730 || m_734 == 16)
        return;
    m_738[m_734].m_00 = id;
    m_738[m_734].m_04 = *pos;
    m_738[m_734].m_10 = (rand() * 6.1037019e-05f - 1.0f) * 0.5f + 1.5f;
    m_734++;
}

struct s_GAM_binNode {
    void *m_00;
    s_GAM_binNode *m_04;
    s_GAM_binNode *m_08;
};

struct s_GAM_binHdr {
    long m_00;
    unsigned int m_04;
    long m_08;
    long m_0c;
};

// FUNCTION: GAME 0x100562c0
s_GAM_binNode *GAM_ReadBinNode(long ofs, FILE *f)
{
    if (!ofs)
        return NULL;
    s_GAM_binHdr h;
    fseek(f, ofs, 0);
    fread(&h, 0x10, 1, f);
    s_GAM_binNode *n = (s_GAM_binNode *)HeapAlloc(g_heap, 0, 0xc);
    n->m_00 = HeapAlloc(g_heap, 0, h.m_04);
    fseek(f, h.m_00, 0);
    fread(n->m_00, h.m_04, 1, f);
    n->m_04 = GAM_ReadBinNode(h.m_08, f);
    n->m_08 = GAM_ReadBinNode(h.m_0c, f);
    return n;
}

// FUNCTION: GAME 0x10031040
int GAM_ListGetSel(HWND w, unsigned int i, int *out)
{
    int n = SendDlgItemMessage(w, 0x493, LB_GETSELCOUNT, 0, 0);
    if (n == -1 || i >= (unsigned int)n)
        return 0;
    int *b = (int *)HeapAlloc(g_heap, 0, n * 4);
    SendDlgItemMessage(w, 0x493, LB_GETSELITEMS, n, (LPARAM)b);
    int r = SendDlgItemMessage(w, 0x493, LB_GETITEMDATA, b[i], 0);
    if (out)
        *out = b[i];
    if (b)
        HeapFree(g_heap, 0, b);
    return r;
}

// GLOBAL: GAME 0x10225518
char g_10225518[MAX_PATH];

// FUNCTION: GAME 0x10037200
void GAM_ReloadTexDB()
{
    if (!g_10225518[0])
        return;
    int r = BF_UnloadBF(g_10225518);
    if (r)
        COM_message("BF_UnloadBF(%s) error %d", g_10225518, r);
    g_10225518[0] = 0;
    g_1077748c->ClearTexDB();
    g_1077748c->LoadTexDB("dev\\TexDB.dat");
    char ff[0x10];
    char *f = BF_FindFirstFile("dev\\texdb_*.dat", 0, (s_BF_FindFile *)ff);
    while (f) {
        g_1077748c->LoadTexDB(f);
        f = BF_FindNextFile((s_BF_FindFile *)ff);
    }
    COM_CSM_Release();
    COM_CSM_Init();
}

struct s_GAM_nodPair {
    s_NOD *m_00;
    s_NOD *m_04;
    char m_08[0x200];
};

// GLOBAL: GAME 0x106ab3b8
s_GAM_nodPair *g_106ab3b8;
// GLOBAL: GAME 0x106ab3bc
int g_106ab3bc;
// GLOBAL: GAME 0x106ab3c0
int g_106ab3c0;

// FUNCTION: GAME 0x100372e0
void GAM_NodPairs_Release()
{
    if (g_106ab3c0 <= 0)
        return;
    for (int i = 0; i < g_106ab3bc; i++) {
        if (g_106ab3b8[i].m_04) {
            BES_ReleaseNOD(g_106ab3b8[i].m_04);
            g_106ab3b8[i].m_04 = NULL;
        }
        if (g_106ab3b8[i].m_00) {
            BES_ReleaseNOD(g_106ab3b8[i].m_00);
            g_106ab3b8[i].m_00 = NULL;
        }
        g_106ab3b8[i].m_08[0] = 0;
    }
    g_106ab3bc = 0;
    if (g_106ab3b8) {
        HeapFree(g_heap, 0, g_106ab3b8);
    }
    g_106ab3b8 = NULL;
    g_106ab3c0 = 0;
}

extern char *g_1022fc68;
extern unsigned int g_102536e8;
// GLOBAL: GAME 0x1039398c
unsigned int g_1039398c;

// FUNCTION: GAME 0x1007c510
void GAM_WBuf_Append(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_heap, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_heap, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}

struct s_GAM_evItem {
    char m_name[0x10];
    int m_10;
    unsigned char _14[0x14];
};

// GLOBAL: GAME 0x1054bae4
int g_1054bae4;

class c_GAM_evList {
public:
    s_GAM_evItem *AddEvent();                       // 0x10085e60

    unsigned int m_num;
    s_GAM_evItem *m_items;
};

// FUNCTION: GAME 0x10085e60
s_GAM_evItem *c_GAM_evList::AddEvent()
{
    s_GAM_evItem *p = (s_GAM_evItem *)HeapAlloc(g_heap, 0, (m_num + 1) * sizeof(s_GAM_evItem));
    if (m_num > 0) {
        memcpy(p, m_items, m_num * sizeof(s_GAM_evItem));
        if (m_items) {
            HeapFree(g_heap, 0, m_items);
            m_items = NULL;
        }
    }
    s_GAM_evItem *it = &p[m_num];
    m_num++;
    m_items = p;
    memset(it, 0, sizeof(s_GAM_evItem));
    it->m_10 = g_1054bae4;
    strcpy(it->m_name, "Event");
    return it;
}

struct s_GAM_lstA {
    int _00;
    void *m_04;
    unsigned char _08[0x14];
    s_GAM_lstA *m_1c;
    int _20;
    void *m_24;
};

struct s_GAM_lstB {
    int _00[2];
    void *m_08;
    s_GAM_lstB *m_0c;
    int _10;
    void *m_14;
};

// FUNCTION: GAME 0x10093b40
int GAM_FreeLists(s_GAM_lstA **a, s_GAM_lstB **b)
{
    while (*a) {
        s_GAM_lstA *p = *a;
        *a = p->m_1c;
        if (p->m_04) {
            HeapFree(g_heap, 0, p->m_04);
            p->m_04 = NULL;
        }
        if (p->m_24) {
            HeapFree(g_heap, 0, p->m_24);
            p->m_24 = NULL;
        }
        if (p)
            HeapFree(g_heap, 0, p);
    }
    while (*b) {
        s_GAM_lstB *p = *b;
        *b = p->m_0c;
        if (p->m_08) {
            HeapFree(g_heap, 0, p->m_08);
            p->m_08 = NULL;
        }
        if (p->m_14) {
            HeapFree(g_heap, 0, p->m_14);
            p->m_14 = NULL;
        }
        if (p)
            HeapFree(g_heap, 0, p);
    }
    return 1;
}

// GLOBAL: GAME 0x102535dc
char g_102535dc[0x100];

class c_GAM_fileList {
public:
    void MakeTitle(unsigned int i);                 // 0x10067040
    void Add(char *name);                           // 0x10067140
    void RemoveUsed();                              // 0x10067230

    unsigned int m_num;             // +0x00
    unsigned char _04[0x40];
    char m_used[1000];              // +0x44
    char *m_names[1000];            // +0x42c
    char *m_titles[1000];           // +0x13cc
};

// FUNCTION: GAME 0x10067140
void c_GAM_fileList::Add(char *name)
{
    char buf[0x100];
    strcpy(buf, name);
    COM_TXT_ReleativeToDir(buf, g_102535dc);
    COM_TXT_ConvertToSmallCaseString(buf);
    for (unsigned int i = 0; i < m_num; i++)
        if (COM_TXT_strings_same(buf, m_names[i]))
            return;
    m_names[m_num] = (char *)HeapAlloc(g_heap, 0, 0x101);
    strcpy(m_names[m_num], buf);
    m_used[m_num] = 1;
    MakeTitle(m_num);
    m_num++;
}

// FUNCTION: GAME 0x10067230
void c_GAM_fileList::RemoveUsed()
{
    unsigned int left = m_num;
    unsigned int i;
    for (i = 0; i < m_num; i++) {
        if (m_used[i]) {
            if (m_names[i]) {
                HeapFree(g_heap, 0, m_names[i]);
                m_names[i] = NULL;
            }
            if (m_titles[i]) {
                HeapFree(g_heap, 0, m_titles[i]);
                m_titles[i] = NULL;
            }
            left--;
        }
    }
    m_num = 0;
    for (i = 0; m_num < left; i++) {
        if (m_names[i]) {
            m_names[m_num] = m_names[i];
            m_titles[m_num] = m_titles[i];
            if (i > m_num)
                m_names[i] = NULL;
            if (i > m_num)
                m_titles[i] = NULL;
            m_num++;
        }
    }
    for (i = 0; i < m_num; i++)
        m_used[i] = 0;
}

struct s_GAM_fakeEn2 {
    unsigned char _00[0x10];
    void *m_10;
};

struct s_GAM_grpTab {
    int m_00;
    int _04;
    void *m_08;
    void *m_0c;
    void *m_10;
};

class c_GAM_PLAY_group {
public:
    void Release();                                 // 0x100c7280

    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    void *m_10;
    unsigned char _14[0xc];
    int m_20;
    unsigned char _24[0x1c];
    int m_40;
    unsigned char _44[0x860];
    s_GAM_grpTab m_8a4[2];
    unsigned int m_8cc;
    s_GAM_fakeEn2 *m_8d0[16];
};

// FUNCTION: GAME 0x100c7280
void c_GAM_PLAY_group::Release()
{
    unsigned int i;
    unsigned int *np;
    m_20 = 0;
    m_40 = 0;
    np = &m_8cc;
    i = 0;
    if (*np > 0) {
        do {
            if (m_8d0[i]) {
                s_GAM_fakeEn2 *p = m_8d0[i];
                if (p->m_10) {
                    HeapFree(g_heap, 0, p->m_10);
                    p->m_10 = NULL;
                }
                if (p)
                    HeapFree(g_heap, 0, p);
                m_8d0[i] = NULL;
            }
            i++;
        } while (i < *np);
    }
    for (i = 0; i < 2; i++) {
        if (m_8a4[i].m_08) {
            HeapFree(g_heap, 0, m_8a4[i].m_08);
            m_8a4[i].m_08 = NULL;
        }
        if (m_8a4[i].m_0c) {
            HeapFree(g_heap, 0, m_8a4[i].m_0c);
            m_8a4[i].m_0c = NULL;
        }
        if (m_8a4[i].m_10) {
            HeapFree(g_heap, 0, m_8a4[i].m_10);
            m_8a4[i].m_10 = NULL;
        }
        m_8a4[i].m_00 = 0;
    }
    if (m_10) {
        HeapFree(g_heap, 0, m_10);
        m_10 = NULL;
    }
    m_0c = 0;
    m_08 = 0;
    m_00 = 0;
    m_04 = 0;
}

class c_GAM_tnode {
public:
    void Remove(void *child);                       // 0x10042730
};

#pragma pack(push, 1)
struct s_GAM_pkt83 {
    unsigned char m_type;
    unsigned int m_len;
    unsigned char m_data[0x7b];
};
#pragma pack(pop)

struct s_GAM_sendReq {
    int _00;
    int m_04;
    unsigned int m_08;
    void *m_0c;
    int m_10;
};

// FUNCTION: GAME 0x10111ab0
void GAM_NetSendRaw(s_GAM_sendReq *r)
{
    s_GAM_pkt83 loc;
    unsigned int n = r->m_08;
    int rel = r->m_10 != 0;
    s_GAM_pkt83 *p;
    if (n < 0x80)
        p = &loc;
    else
        p = (s_GAM_pkt83 *)HeapAlloc(g_heap, 0, n + 5);
    p->m_type = 0x83;
    p->m_len = n;
    memcpy(p->m_data, r->m_0c, n);
    GAM_1014b800(r->m_04, p, n + 5, rel, 0);
    if (p != &loc && p)
        HeapFree(g_heap, 0, p);
}

struct s_HUD_MenuR {
    int Open(int id, unsigned int cap);             // 0x10117360

    int m_00;
    unsigned int m_04;
    float m_08;
    float m_0c;
    unsigned int m_10;
    void *m_14;
    int m_18;
    int m_1c;
    unsigned char _20[0x98];
    int m_b8;
};

inline void GAM_HudMenuRelease(s_HUD_MenuR *m)
{
    if (m->m_14) {
        HeapFree(g_heap, 0, m->m_14);
        m->m_14 = NULL;
    }
    m->m_10 = 0;
    m->m_04 = 0;
    m->m_00 = 0;
    if (m->m_b8) {
        g_1077748c->V103(m->m_b8);
        m->m_b8 = 0;
    }
}

// GLOBAL: GAME 0x1075cd78
int g_1075cd78[9];
extern void *g_10723420;

// FUNCTION: GAME 0x10112870
void GAM_HudMenus_Release()
{
    for (unsigned int i = 0; i < 9; i++) {
        if (g_1075cd78[i]) {
            g_1077748c->V103(g_1075cd78[i]);
            g_1075cd78[i] = 0;
        }
    }
    GAM_HudMenuRelease((s_HUD_MenuR *)&g_1071dad0);
    GAM_HudMenuRelease((s_HUD_MenuR *)&g_10768790);
    g_10723420 = NULL;
}

// FUNCTION: GAME 0x10117360
int s_HUD_MenuR::Open(int id, unsigned int cap)
{
    if (m_00)
        return 0;
    if (!m_b8)
        m_b8 = g_1077748c->LoadTex("g\\textures\\hud\\THP_hudboxbig01.tga", 0x10, 0);
    m_00 = id;
    m_04 = cap;
    m_10 = 0;
    m_14 = HeapAlloc(g_heap, 0, cap * 0x90);
    m_08 = 100.0f;
    m_0c = 200.0f;
    m_1c = 0;
    m_18 = 0;
    SNDS_PlaySound(0, 0x1da, COM_SndCtrl_Create(g_1077748c->V28(), 1, 0), 1, 0, 0xc0002000, 0, 0);
    return 1;
}

struct s_GAM_kin1c {
    int m[7];
};

struct s_GAM_phsUser {
    int m_00;
    int m_04;
    unsigned char _08[8];
    s_GAM_kin1c m_10;
    s_GAM_kin1c m_2c;
};

struct s_GAM_phsDo {
    unsigned char _00[0xc];
    s_GAM_phsUser *m_0c;
};

struct s_GAM_phsNod {
    unsigned char _00[0x8c];
    s_GAM_phsDo *m_8c;
};

extern unsigned int g_107cfc2c;

// FUNCTION: GAME 0x101609f0
void GNET_NDO_Change(s_GAM_phsNod *o, s_GAM_phsNod *n)
{
    if (!g_107cfc2c || !n || !n->m_8c || n->m_8c->m_0c)
        return;
    n->m_8c->m_0c = (s_GAM_phsUser *)HeapAlloc(g_heap, 0, 0x48);
    if (o && o->m_8c && o->m_8c->m_0c)
        n->m_8c->m_0c->m_00 = o->m_8c->m_0c->m_00;
    else
        COM_message("GNET_NDO_Change() warning");
    PHS_GetObjectStatic((c_PHS_do *)n->m_8c, (s_PHS_do_static *)&n->m_8c->m_0c->m_10);
    n->m_8c->m_0c->m_10.m[0] = 0;
    n->m_8c->m_0c->m_2c = n->m_8c->m_0c->m_10;
    n->m_8c->m_0c->m_04 = 0;
    if (!g_1020da78[0]) {
        PHS_SetObjectGhostFlag((c_PHS_do *)n->m_8c, 1);
        PHS_SetObjectFrozenFlag((c_PHS_do *)n->m_8c, 1);
    }
}

extern unsigned int g_107cfc30;
extern void *g_107cfc38;

// FUNCTION: GAME 0x10160af0
void GNET_NDO_Init(s_GAM_tree6 *p)
{
    if (g_107cfc34) {
        HeapFree(g_heap, 0, g_107cfc34);
        g_107cfc34 = NULL;
    }
    if (g_107cfc38) {
        HeapFree(g_heap, 0, g_107cfc38);
        g_107cfc38 = NULL;
    }
    g_107cfc2c = 0;
    g_107cfc30 = 0;
    if (p) {
        if (g_10777d28.m_00 == 0)
            GAM_10160960(p);
        else
            GAM_101609a0(p);
    }
}
