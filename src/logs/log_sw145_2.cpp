// logs.dll: light map viewer, face selection by mouse and keys, texture preview.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct c_Matrix {
    float m[16];
};

struct s_D3DTex {
    int _00[2];
    char m_name[32];            // +0x08
    char *m_28;                 // +0x28
    char *m_2c;                 // +0x2c
    char *m_30;                 // +0x30
    int _34;
    char *m_38;                 // +0x38

    const char *Name() { return m_name; }
};

struct s_Name {
    s_Name *m_next;             // +0x00
    int _04;
    char m_name[4];             // +0x08

    const char *Name() { return m_name; }
};

struct s_NameList {
    int _00[2];
    s_Name *m_first;            // +0x08
};

struct s_Mat {
    int _00[6];
    s_NameList *m_18;           // +0x18
    int _1c[4];
    s_D3DTex *m_2c;             // +0x2c
};

struct s_LM_face {
    unsigned int m_0;           // +0x00
    int _04;
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int _10[55];
    int m_ec;                   // +0xec
    int _f0[18];
    s_Mat *m_138;               // +0x138
    int _13c[11];
};

struct s_Item;
struct s_UWpatch;

struct s_ItemIter {
    int m_state;                // +0x00
    unsigned int m_idx;         // +0x04
    unsigned int m_flags;       // +0x08
};

struct s_ItemList {
    unsigned int m_n;           // +0x00
    s_LM_face *m_arr;           // +0x04
};

struct s_LMG_app {
    HWND m_hwnd;                // +0x00
    int _04[0x6c / 4 - 1];
    s_ItemList *m_6c;           // +0x6c
    s_ItemList *m_70;           // +0x70
};

struct s_LMV_app {
    HWND m_hwnd;                // +0x00
    int _04[10];
    unsigned int m_2c;          // +0x2c
    int _30[6];
    float m_48;                 // +0x48
    float m_4c;                 // +0x4c
    int _50[3];
    c_Matrix m_5c;              // +0x5c
    void *m_9c;                 // +0x9c
};

struct s_LMbits {
    int _00[2];
    void *m_bits;               // +0x08
    int m_size;                 // +0x0c
    int m_w;                    // +0x10
    int m_h;                    // +0x14
};

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    int m_10;                   // +0x10
    int m_id;                   // +0x14
    unsigned char *m_data;      // +0x18
    void Delete(); // 0x10084910
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;

s_LM_tex *LOG_10086f30(s_D3DTex *t); // 0x10086f30
// the callers push a second argument which the function does not read
typedef s_LM_tex *(*t_LOG_10086f30)(s_D3DTex *t, s_NameList *l);

s_Item *LOG_10086980(s_ItemIter *it); // 0x10086980
int LOG_100887d0(s_UWpatch *f); // 0x100887d0
void LOG_10088600(); // 0x10088600
void LOG_1008b760(); // 0x1008b760
int LOG_1008b220(s_Item *f, const c_Matrix *m, POINT *p); // 0x1008b220
void LOG_1007a150(void **a, void **b, s_UWpatch *faces, int n); // 0x1007a150
int LOG_10079ea0(void *a, s_UWpatch *faces, int n); // 0x10079ea0
void INI_release(void *p); // 0x10068950

s_Item *LOG_10086880(s_ItemIter *it, unsigned int flags); // 0x10086880

#define FIRST(it, f) ((s_LM_face *)LOG_10086880(it, f))
#define NEXT(it) ((s_LM_face *)LOG_10086980(it))

// FUNCTION: LOGS 0x10086880
s_Item *LOG_10086880(s_ItemIter *it, unsigned int flags)
{
    if (!(g_10372930->m_2c & 1))
        flags &= ~1;
    if (!(g_10372930->m_2c & 2))
        flags &= ~2;
    s_LM_face *r = 0;
    it->m_flags = flags;
    if (flags & 0x11) {
        s_ItemList *l = g_10372924->m_6c;
        s_LM_face *p = l->m_arr;
        unsigned int i = 0;
        if (l->m_n > 0) {
            while (1) {
                if ((flags & 0x10) ||
                    (((flags & 4) || !(p->m_0 & 0x100)) &&
                     (!(flags & 0x20) || !(p->m_0 & 0x100)) &&
                     (!(flags & 8) || (p->m_0 & 0x10)))) {
                    r = p;
                    it->m_idx = i + 1;
                    it->m_state = 0;
                    break;
                }
                p++;
                i++;
                if (i >= l->m_n)
                    break;
            }
        }
    }
    if ((flags & 0x12) && !r && (g_10372930->m_2c & 2)) {
        s_ItemList *l = g_10372924->m_70;
        s_LM_face *p = l->m_arr;
        unsigned int i = 0;
        if (l->m_n > 0) {
            while (1) {
                if ((flags & 0x10) ||
                    (((flags & 4) || !(p->m_0 & 0x100)) &&
                     (!(flags & 0x20) || !(p->m_0 & 0x100)) &&
                     (!(flags & 8) || (p->m_0 & 0x10)))) {
                    it->m_idx = i + 1;
                    it->m_state = 1;
                    r = p;
                    break;
                }
                p++;
                i++;
                if (i >= l->m_n)
                    break;
            }
        }
    }
    return (s_Item *)r;
}

// FUNCTION: LOGS 0x10086a90
void LOG_10086a90()
{
    c_Matrix m = g_10372930->m_5c;
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(g_10372930->m_hwnd, &p);
    s_LMV_app *app = g_10372930;
    p.x -= (int)app->m_48;
    p.y = (int)app->m_4c - p.y;
    s_ItemIter it;
    int first = 1;
    for (s_LM_face *f = FIRST(&it, 3); f; f = NEXT(&it)) {
        if (LOG_1008b220((s_Item *)f, &m, &p)) {
            if (first && (GetKeyState('A') & 0x8000)) {
                int y = 0;
                HDC dc = GetDC(0);
                for (s_Name *n = f->m_138->m_18->m_first; n; n = n->m_next, y += 0x20) {
                    const char *s = n->Name();
                    if (s)
                        TextOutA(dc, 0, y, s, strlen(s));
                    else
                        TextOutA(dc, 0, y, "unnamed node", 12);
                }
                ReleaseDC(0, dc);
                break;
            }
            if (GetKeyState(VK_CONTROL) & 0x8000)
                f->m_0 &= ~0x10;
            else if (GetKeyState(VK_SHIFT) & 0x8000)
                f->m_0 |= 0x10;
            else if (f->m_0 & 0x10)
                f->m_0 &= ~0x10;
            else
                f->m_0 |= 0x10;
            first = 0;
        }
    }
    LOG_1008b760();
}

static inline const char *LMV_Str(const char *s)
{
    return s ? s : "- no tex -";
}

// STUB: LOGS 0x100870c0 register allocation and shrink wrapping
void LOG_100870c0()
{
    s_ItemList *l = g_10372924->m_70;
    s_LM_face *f = l->m_arr;
    char *buf = new char[0x1000];
    unsigned int i;
    for (i = 0; i < g_10372924->m_70->m_n; i++)
        if (f->m_0 & 0x10)
            break;
    if (i >= g_10372924->m_70->m_n) {
        delete buf;
        return;
    }
    s_LM_tex *tex = ((t_LOG_10086f30)LOG_10086f30)(f->m_138->m_2c, f->m_138->m_18);
    const char *alfa = tex ? "alfa" : "no alfa";
    s_D3DTex *t = f->m_138->m_2c;
    sprintf(buf, "Tex:    %s\nRefl:   %s\nRefl2:  %s\nDetTex: %s\nLMTex:  %s\nTexture has %s", LMV_Str(t->Name()),
            LMV_Str(t->m_2c), LMV_Str(t->m_30), LMV_Str(t->m_28), LMV_Str(t->m_38), alfa);
    MessageBoxA(g_10372930->m_hwnd, buf, "Texture info", 0);
    tex->Delete();
    delete buf;
}

static __forceinline void LOG_ShowAlpha(s_LM_tex *t)
{
    if (!t) {
        MessageBoxA(g_10372924->m_hwnd, "No alpha channel.", "Info", 0);
        return;
    }
    HDC dc = GetDC(0);
    int left = GetSystemMetrics(SM_CXSCREEN) - (int)t->m_w - 1;
    unsigned char *d = t->m_data;
    for (int y = 0; (float)y < t->m_h; y++) {
        for (int x = 0; (float)x < t->m_w; d++, x++) {
            unsigned int c = *d;
            SetPixel(dc, x + left, y, ((c << 8 | c) << 8) | c);
        }
    }
    ReleaseDC(0, dc);
}

// FUNCTION: LOGS 0x100871d0
void LOG_100871d0()
{
    s_ItemList *l = g_10372924->m_70;
    s_LM_face *f = l->m_arr;
    for (unsigned int i = 0; i < l->m_n; f++, i++) {
        if (f->m_0 & 0x10) {
            s_LM_tex *tex = ((t_LOG_10086f30)LOG_10086f30)(f->m_138->m_2c, f->m_138->m_18);
            LOG_ShowAlpha(tex);
            tex->Delete();
            return;
        }
    }
}

static inline s_LM_face *LMV_FirstSelected(s_ItemIter *it)
{
    for (s_LM_face *p = FIRST(it, 1); p; p = NEXT(it))
        if (p->m_0 & 0x10)
            return p;
    return 0;
}

// marks the faces of one group (n = -1: faces without a group), clearing the old selection
static inline void LMV_SelectGroup(int n)
{
    s_ItemIter it1;
    s_ItemIter it2;
    s_LM_face *a = FIRST(&it1, 1);
    s_LM_face *b = FIRST(&it2, 0xb);
    for (; b; b = NEXT(&it2))
        b->m_0 &= ~0x10;
    for (; a; a = NEXT(&it1))
        if (a->m_ec == n)
            a->m_0 |= 0x10;
}

// STUB: LOGS 0x10087300 register allocation in the face walk
void LOG_10087300()
{
    s_ItemIter it;
    s_LM_face *f = LMV_FirstSelected(&it);
    if (!f)
        return;

    s_LM_face *p = g_10372924->m_6c->m_arr;
    for (unsigned int i = 0; i < g_10372924->m_6c->m_n; i++, p++)
        p->m_ec = -2;

    {
        s_ItemIter it2;
        for (s_LM_face *a = FIRST(&it2, 0xb); a; a = NEXT(&it2))
            a->m_0 &= ~0x10;
    }

    unsigned int k = it.m_idx - 1;
    while (k && f[-1].m_8 == f->m_8 && f[-1].m_c == f->m_c) {
        k--;
        f--;
    }

    int count = 1;
    unsigned int j = k + 1;
    s_LM_face *q = f + 1;
    while (1) {
        if (j >= g_10372924->m_6c->m_n)
            break;
        if (q->m_8 != f->m_8 || q->m_c != f->m_c)
            break;
        count++;
        j++;
        q++;
    }

    void *x;
    void *y;
    LOG_1007a150(&x, &y, (s_UWpatch *)f, count);
    LOG_10079ea0(x, (s_UWpatch *)f, count);
    INI_release(x);
    LMV_SelectGroup(0);
    LOG_1008b760();
    LOG_1008b760();
}

// FUNCTION: LOGS 0x100874a0
void LOG_100874a0()
{
    s_ItemIter it;
    s_LM_face *f = LMV_FirstSelected(&it);
    if (!f)
        return;

    {
        s_ItemIter it2;
        for (s_LM_face *a = FIRST(&it2, 0xb); a; a = NEXT(&it2))
            a->m_0 &= ~0x10;
    }

    unsigned int k = it.m_idx - 1;
    while (k && f[-1].m_8 == f->m_8 && f[-1].m_c == f->m_c) {
        k--;
        f--;
    }

    unsigned int count = 1;
    unsigned int j = k + 1;
    s_LM_face *q = f + 1;
    while (j < g_10372924->m_6c->m_n) {
        if (*(__int64 *)&q->m_8 != *(__int64 *)&f->m_8)
            break;
        count++;
        q++;
        j++;
    }

    for (unsigned int i = 0; i < count; i++, f++)
        f->m_0 |= 0x10;

    LOG_1008b760();
}

// FUNCTION: LOGS 0x10088570
void LOG_10088570(void *p)
{
    HDC dc = GetDC(g_10372930->m_hwnd);
    s_LMbits *b = (s_LMbits *)p;
    BITMAPINFO bmi;
    BITMAPINFOHEADER &bi = bmi.bmiHeader;
    bi.biSizeImage = b->m_size;
    bi.biBitCount = 24;
    bi.biClrImportant = 0;
    bi.biClrUsed = 0;
    bi.biCompression = 0;
    bi.biPlanes = 1;
    bi.biSize = 0x28;
    bi.biWidth = b->m_w;
    bi.biHeight = b->m_h;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    SetDIBitsToDevice(dc, 0, 0, b->m_w, b->m_h, 0, 0, 0, b->m_h, b->m_bits, &bmi, 0);
    ReleaseDC(g_10372930->m_hwnd, dc);
}

// FUNCTION: LOGS 0x100889e0
void LOG_100889e0()
{
    if (!(g_10372930->m_2c & 0x80))
        return;
    int mode;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        mode = 1;
    else
        mode = ((unsigned short)GetKeyState(VK_CONTROL) >> 14) & 2;
    s_ItemIter it;
    for (s_LM_face *f = FIRST(&it, 3); f; f = NEXT(&it)) {
        if (LOG_100887d0((s_UWpatch *)f)) {
            switch (mode) {
            case 0:
                if (f->m_0 & 0x10)
                    f->m_0 &= ~0x10;
                else
                    f->m_0 |= 0x10;
                break;
            case 1:
                f->m_0 |= 0x10;
                break;
            case 2:
                f->m_0 &= ~0x10;
                break;
            }
        }
    }
    if (g_10372930->m_2c & 0x80) {
        LOG_10088600();
        ClipCursor(0);
        g_10372930->m_2c &= ~0x80;
        LOG_10088570(g_10372930->m_9c);
    }
    LOG_1008b760();
}
