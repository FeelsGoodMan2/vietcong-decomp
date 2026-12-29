// Frame timer, player creation message, spectator camera colours.
#include <windows.h>
#include <stdlib.h>

struct s_GAM_Init112 { int _00[2]; unsigned int m_8; };
struct c_GAM_ply8 {
    unsigned char _00[0xcc];
    unsigned int m_cc;
};
class c_GAM_49320 {
public:
    float Cur();                                    // 0x10149320
    int m_0;
};
class c_GAM_replayShot {
public:
    void Shot();                                    // 0x101493d0
    int m_0;
};
#define VS(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
class c_GAM_drv7 {
public:
    VS(a) VS(b) VS(c)
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void SetFrameTime(float t);             // +0x90
};
extern s_GAM_Init112 g_107776f0;
extern void *g_10778468;                            // second counter hook
extern int g_10777d28;
extern int g_1020da7c;
extern __int64 g_10777730, g_10779148;
extern double g_10778460;                           // counter frequency
extern float g_10778334, g_10778f8c, g_10778f94, g_10777714, g_1077927c, g_10778160, g_102198d4, g_10777b78;
extern c_GAM_49320 g_107ae320;
extern int g_107aecc0, g_107ae98c, g_10778144, g_10777fd8, g_10779150, g_10777fe0, g_10777858;
extern unsigned int g_10777d30;
extern c_GAM_ply8 *g_1080d458;
extern c_GAM_replayShot g_1079dfc8;
extern unsigned int g_1079dfcc;
extern c_GAM_drv7 *g_1077748c;

typedef int (__stdcall *t_GAM_counter)(__int64 *now);
typedef int (__stdcall *t_GAM_hook)(__int64 *now, void **self);

static __forceinline int TMR_ReadCounter(void *p)
{
    int ok;
    __asm {
        mov eax, offset g_10777d28
        mov eax, [eax + 0x2b8]
        and eax, 0x800
        je plain
        mov ecx, 0xc1f24313
        mov edx, 0x73023341
        mov esi, 0x40a76093
    plain:
        push p
        mov eax, offset g_107776f0
        mov eax, [eax + 8]
        sub eax, 0xcb3445fa
        call eax
        mov ok, eax
    }
    return ok;
}

static __forceinline void TMR_CallHook(void *hook, void *p)
{
    __asm {
        push ecx
        push ecx
        lea eax, hook
        push eax
        push p
        call hook
        test eax, eax
        pop ecx
        pop ecx
    }
}

// STUB: GAME 0x1012aca0 asm timer calls written; stack slots of their two pointer arguments are swapped
void GAM_1012aca0()
{
    __int64 now;
    int ok;
    __int64 d;
    for (;;) {
        // the counter function is stored with an offset (copy protection of the original)
        ok = TMR_ReadCounter(&now);
        if (g_10778468 && g_1020da7c != 2)
            TMR_CallHook(g_10778468, &now);
        g_10778334 = (float)((now - g_10777730) / g_10778460);
        g_10777730 = now;
        d = now - g_10779148;
        if (!(g_10778f8c > 0.0f && d / g_10778460 < 1.0f / g_10778f8c))
            break;
    }
    g_10779148 = now;
    g_10777714 = (float)(d / g_10778460);
    g_1077927c -= g_10777714;
    g_10777714 *= g_107aecc0 != 2 ? g_10778f94 : g_107ae320.Cur();
    g_10778160 = g_10777714;
    if (g_10778144 || g_10777fd8 || !g_10779150 || (g_107aecc0 == 2 && g_107ae98c))
        g_10777714 = 0.0f;
    if (g_10777fe0 & 0x800) {
        if (ok) {
            switch (rand() % 4) {
            case 0:
                g_102198d4 *= 4.87f;
                break;
            case 1:
                if (g_1080d458)
                    g_1080d458->m_cc |= 0x40;
                break;
            }
        }
        g_10777fe0 &= ~0x800;
    }
    if (g_10777714 > 0.1) {
        g_1077927c = 10.0f;
        g_10777714 = 0.1f;
    }
    g_10777b78 = g_10777714;
    if (g_10777858 == 2 && g_10777d30 == 3)
        g_10777714 = 0.0f;
    if (g_1079dfc8.m_0) {
        float t = 1.0f / g_1079dfcc;
        g_10777714 = t;
        g_10778160 = t;
        g_1079dfc8.Shot();
    }
    g_1077748c->SetFrameTime(g_10777714);
}

// ---- player creation message ---------------------------------------------
#pragma pack(push, 1)
struct s_GAM_msgCreate112 {
    unsigned char m_0;
    unsigned int m_1;
    char m_5[0x20];
    char m_25[0x40];
    char m_65[0x20];
    unsigned int m_85[20];
    unsigned int m_d5;                              // number of equipment pairs
    char m_d9[2][2][0x40];
    unsigned int m_1d9, m_1dd, m_1e1, m_1e5, m_1e9, m_1ed;
};
#pragma pack(pop)
void GAM_BitGet(unsigned char *buf, unsigned int *pos, unsigned char *dst, unsigned int n); // 0x1014b240

inline void GAM_GetStr(unsigned char *m, unsigned int *pos, char *p)
{
    unsigned char c;
    do {
        c = 0;
        GAM_BitGet(m, pos, &c, 7);
        *p++ = c;
    } while (c);
}
inline unsigned int GAM_GetNum(unsigned char *m, unsigned int *pos, unsigned int bits)
{
    unsigned int v = 0;
    GAM_BitGet(m, pos, (unsigned char *)&v, bits);
    return v;
}

// FUNCTION: GAME 0x10159030
int GAM_10159030(unsigned char *m, s_GAM_msgCreate112 *out)
{
    unsigned int pos = 0;
    unsigned char c = 0;
    GAM_BitGet(m, &pos, &c, 8);
    out->m_0 = c;
    out->m_1 = GAM_GetNum(m, &pos, 0x20);
    GAM_GetStr(m, &pos, out->m_5);
    GAM_GetStr(m, &pos, out->m_25);
    GAM_GetStr(m, &pos, out->m_65);
    for (int i = 0; i < 20; i++)
        out->m_85[i] = GAM_GetNum(m, &pos, 8);
    out->m_d5 = GAM_GetNum(m, &pos, 2);
    for (unsigned int k = 0; k < out->m_d5; k++) {
        GAM_GetStr(m, &pos, out->m_d9[k][0]);
        GAM_GetStr(m, &pos, out->m_d9[k][1]);
    }
    out->m_1d9 = GAM_GetNum(m, &pos, 3);
    out->m_1dd = GAM_GetNum(m, &pos, 4);
    out->m_1e1 = GAM_GetNum(m, &pos, 8);
    out->m_1e5 = GAM_GetNum(m, &pos, 6);
    out->m_1e9 = GAM_GetNum(m, &pos, 6);
    out->m_1ed = GAM_GetNum(m, &pos, 0xd);
    if (pos & 7)
        return (pos >> 3) + 1;
    return pos >> 3;
}

// ---- spectator camera colours --------------------------------------------
struct _parsed_buffer_t { int _00[0x86]; };
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *p, char *name);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *p);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *p, int i, char *out, int len);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *p, const char *group, const char *key, int n,
                                                      char *out, int len);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *p);
extern int g_1022eae8;                              // number of entries
extern int *g_1022eaec;                             // letter of each
extern unsigned long *g_1022eaf0;                   // colour of each
extern HANDLE g_1077774c;

__forceinline void ED_FreeSpec()
{
    if (g_1022eaec) {
        HeapFree(g_1077774c, 0, g_1022eaec);
        g_1022eaec = 0;
    }
    if (g_1022eaf0) {
        HeapFree(g_1077774c, 0, g_1022eaf0);
        g_1022eaf0 = 0;
    }
}

__forceinline int ED_ResizeSpec(int n)
{
    if (n == g_1022eae8)
        return 1;
    if (n < 0)
        return 0;
    if (n == 0) {
        if (g_1022eae8 > 0)
            ED_FreeSpec();
        return 1;
    }
    int *a = (int *)HeapAlloc(g_1077774c, 0, n * 4);
    if (!a)
        return 0;
    unsigned long *b = (unsigned long *)HeapAlloc(g_1077774c, 0, n * 4);
    if (!b) {
        HeapFree(g_1077774c, 0, a);
        return 0;
    }
    if (g_1022eae8 > 0)
        ED_FreeSpec();
    g_1022eae8 = n;
    g_1022eaec = a;
    g_1022eaf0 = b;
    return 1;
}

inline int ED_SpecColor(_parsed_buffer_t *pb, char *group, int k, char *val)
{
    if (!COM_IFB_GetGroupKeyNthParam(pb, group, "color", k, val, 0x31))
        return 0xff;
    return atoi(val);
}

class c_ED_specList {
public:
    int m_n;
    int *m_char;
    unsigned long *m_col;

    __forceinline void Free()
    {
        if (m_char) {
            HeapFree(g_1077774c, 0, m_char);
            m_char = 0;
        }
        if (m_col) {
            HeapFree(g_1077774c, 0, m_col);
            m_col = 0;
        }
    }

    __forceinline int Resize(int n)
    {
        if (m_n == n)
            return 1;
        if (n < 0)
            return 0;
        if (n == 0) {
            if (m_n > 0)
                Free();
            return 1;
        }
        int *a = (int *)HeapAlloc(g_1077774c, 0, n * 4);
        if (!a)
            return 0;
        unsigned long *b = (unsigned long *)HeapAlloc(g_1077774c, 0, n * 4);
        if (!b) {
            HeapFree(g_1077774c, 0, a);
            return 0;
        }
        if (m_n > 0)
            Free();
        m_n = n;
        m_char = a;
        m_col = b;
        return 1;
    }

    __forceinline int Load(char *file)
    {
        _parsed_buffer_t pb;
        if (!COM_IFB_Init(&pb, file))
            return 0;
        int n = COM_IFB_GetNumGroups(&pb);
        if (!Resize(n)) {
            COM_IFB_Release(&pb);
            return 0;
        }
        for (int i = 0; i < n; i++) {
            char name[0x80];
            char val[0x34];
            COM_IFB_GetNthGroup(&pb, i, name, 0x7f);
            if (COM_IFB_GetGroupKeyNthParam(&pb, name, "char", 0, val, 0x31)) {
                m_char[i] = val[0];
                int r = ED_SpecColor(&pb, name, 0, val);
                int g = ED_SpecColor(&pb, name, 1, val);
                int b = ED_SpecColor(&pb, name, 2, val);
                m_col[i] = ((((r | 0x4400) << 8) | g) << 8) | b;
            }
        }
        COM_IFB_Release(&pb);
        return 1;
    }
};

// FUNCTION: GAME 0x10069170
void ED_LoadSpecColors()
{
    ((c_ED_specList *)&g_1022eae8)->Load("dev\\editor\\spec_camera.ini");
}
