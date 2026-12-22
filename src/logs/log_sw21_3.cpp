// logs.dll: lightmap generator (LMG), face groups, progress dialog, cell lists.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vector2 {
public:
    float x, y;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_Matrix {
public:
    float m[16];
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

struct s_LM_vert {
    float m_0;
    c_Vector2 m_uv;             // +0x04
    c_Vector2 m_e1;             // +0x0c
    c_Vector2 m_e2;             // +0x14
};

struct s_LM_face {
    int _00[56];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[11];
    c_Vector2 m_uv[3];          // +0x11c
    int _134[6];
    s_LM_vert *m_14c;           // +0x14c
    int _150[2];
    class c_LM_page *m_page;    // +0x158
};

class c_LM_page {
public:
    int m_0;
    int m_refs;                 // +0x04
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    unsigned int m_n;           // +0x10
    s_LM_vert **m_arr;          // +0x14
    c_LM_page *m_prev;          // +0x18
    c_LM_page *m_next;          // +0x1c

    ~c_LM_page(); // 0x10071890
    int CalcSize(); // 0x100718f0
    int Add(s_LM_face *f); // 0x10071a40
};

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    int m_10;                   // +0x10
    int m_id;                   // +0x14
    void *m_data;               // +0x18
    s_LM_tex() { memset(this, 0, sizeof(*this)); }
    ~s_LM_tex(); // 0x100848b0
};

struct s_LM_arr {
    void *m_p;                  // +0x00
    int m_n;                    // +0x04
    void Clear(); // 0x10071ba0
};

struct s_LMG_app {
    int _00[2];
    c_LM_page *m_page;          // +0x08
    c_LM_page *m_pageLast;      // +0x0c
    s_LM_tex *m_tex;            // +0x10
    s_LM_tex *m_texLast;        // +0x14
    int _18[13];
    unsigned long m_flags;      // +0x4c
    int _50[5];
    unsigned int m_nObj;        // +0x64
    struct s_LM_obj *m_obj;     // +0x68
    struct s_LM_faces *m_6c;    // +0x6c
    class c_LM_70 *m_70;        // +0x70
    int _74[2];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    unsigned int m_pos1;        // +0x84
    unsigned int m_pos2;        // +0x88
    int m_8c;                   // +0x8c
    int _90[28];
    HWND m_dlg;                 // +0x100
    int _104[1035];
    struct s_LM_list *m_1130;   // +0x1130
};

extern s_LMG_app *g_10372924;

inline float RoundF(float f)
{
    return (float)(int)(f > 0.0f ? f + 0.5f : f - 0.5f);
}

void LOG_1006ecb0(s_LM_face *f, s_LM_face **arr, unsigned int n); // 0x1006ecb0

struct s_LM_group {
    int m_0;
    unsigned int m_n;           // +0x04
    s_LM_face **m_f;            // +0x08
    int m_c;
};

class c_LM_groups {
public:
    unsigned int m_n;           // +0x00
    int m_4;
    s_LM_group *m_g;            // +0x08

    void Round(); // 0x1006ef10
};

// FUNCTION: LOGS 0x1006ef10
void c_LM_groups::Round()
{
    s_LM_group *g = m_g;
    for (unsigned int k = 0; k < m_n; k++) {
        unsigned int i;
        for (i = 0; i < g->m_n; i++) {
            if (g->m_f[i]->m_group == -1)
                continue;
            s_LM_face *f = g->m_f[i];
            f->m_uv[1].x += f->m_uv[0].x;
            f->m_uv[1].y += f->m_uv[0].y;
            f->m_uv[2].x += f->m_uv[0].x;
            f->m_uv[2].y += f->m_uv[0].y;
        }
        for (i = 0; i < g->m_n; i++) {
            if (g->m_f[i]->m_group == -1)
                continue;
            LOG_1006ecb0(g->m_f[i], g->m_f, g->m_n);
        }
        for (i = 0; i < g->m_n; i++) {
            if (g->m_f[i]->m_group == -1)
                continue;
            s_LM_face *f = g->m_f[i];
            f->m_uv[1].x -= f->m_uv[0].x;
            f->m_uv[1].y -= f->m_uv[0].y;
            f->m_uv[2].x -= f->m_uv[0].x;
            f->m_uv[2].y -= f->m_uv[0].y;
        }
        g++;
    }
}

struct s_LM_f060 {
    int m_0;
    void *m_4;
};

class c_LM_f060 {
public:
    int _00[3];
    unsigned int m_n;           // +0x0c
    s_LM_f060 *m_a;             // +0x10
    void *m_b;                  // +0x14

    void Release(); // 0x1006f060
};

// FUNCTION: LOGS 0x1006f060
void c_LM_f060::Release()
{
    if (m_n) {
        for (unsigned int i = 0; i < m_n; i++)
            BES_FREE(m_a->m_4);
        BES_FREE(m_a);
        BES_FREE(m_b);
    }
    m_b = 0;
    m_a = 0;
    m_n = 0;
}

struct s_LM_f0e0 {
    int m_0, m_4;
    void *m_8;
    void *m_c;
};

class c_LM_f0e0 {
public:
    unsigned int m_n;           // +0x00
    int m_4;
    s_LM_f0e0 *m_a;             // +0x08

    void Release(); // 0x1006f0e0
};

// FUNCTION: LOGS 0x1006f0e0
void c_LM_f0e0::Release()
{
    s_LM_f0e0 *p = m_a;
    if (p) {
        for (unsigned int i = 0; i < m_n; i++) {
            BES_FREE(p->m_8);
            BES_FREE(p->m_c);
        }
        BES_FREE(m_a);
    }
    m_a = 0;
    m_n = 0;
}

// FUNCTION: LOGS 0x1006f160
BOOL CALLBACK LOG_1006f160(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        if (g_10372924->m_8c) {
            if (g_10372924->m_flags & 0x1000000)
                CheckDlgButton(dlg, 0x419, 1);
            else
                CheckDlgButton(dlg, 0x419, 0);
            return 0;
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x419:
            if (IsDlgButtonChecked(dlg, 0x419)) {
                if (!(g_10372924->m_flags & 0x1000000))
                    g_10372924->m_flags |= 0x800000;
                g_10372924->m_flags |= 0x1000000;
            } else {
                if (g_10372924->m_flags & 0x1000000)
                    g_10372924->m_flags |= 0x800000;
                g_10372924->m_flags &= ~0x1000000;
            }
            return 0;
        case 1:
            g_10372924->m_flags &= ~0x80;
            g_10372924->m_flags |= 2;
            return 0;
        case 2:
            g_10372924->m_flags &= ~0x80;
            break;
        }
        break;
    case WM_CLOSE:
        g_10372924->m_flags &= ~0x80;
        break;
    }
    return 0;
}

void LOG_1006f270(); // 0x1006f270
void COM_fpu_set(); // 0x101397d0

// FUNCTION: LOGS 0x1006f590
void LOG_1006f590()
{
    MSG m;
    if (g_10372924->m_flags & 0x80)
        return;
    do {
        while (PeekMessageA(&m, 0, 0, 0, 1)) {
            if (m.message == WM_KEYDOWN) {
                if ((char)m.wParam == 0x1b) {
                    if (!(g_10372924->m_flags & 0x40000000))
                        LOG_1006f270();
                    else
                        g_10372924->m_flags |= 2;
                }
                if (m.wParam == 'N') {
                    if (g_10372924->m_flags & 0x1000000)
                        g_10372924->m_flags &= ~0x1000000;
                    else
                        g_10372924->m_flags |= 0x1000000;
                }
            }
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
    } while (g_10372924->m_flags & 0x80);
    COM_fpu_set();
}

extern char g_102411a0[];

// FUNCTION: LOGS 0x1006f660
void LOG_1006f660(char *s)
{
    if (!g_10372924->m_dlg)
        return;
    if (s)
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, s);
    else
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, g_102411a0);
}

// FUNCTION: LOGS 0x1006f6a0
void LOG_1006f6a0(int bar, unsigned int n)
{
    if (!g_10372924->m_dlg)
        return;
    int id;
    if (!n)
        n = 1;
    switch (bar) {
    default:
        id = 0x478;
        g_10372924->m_prog2 = 32000.0f / n;
        break;
    case 1:
        id = 0x477;
        g_10372924->m_prog1 = 32000.0f / n;
        break;
    }
    HWND h = GetDlgItem(g_10372924->m_dlg, id);
    SendMessageA(h, 0x401, 0, 32000 << 16);
}

// FUNCTION: LOGS 0x1006f740
void LOG_1006f740(int bar, unsigned int n)
{
    if (!g_10372924->m_dlg)
        return;
    int id;
    int pos;
    switch (bar) {
    default:
        g_10372924->m_pos2 = n;
        id = 0x478;
        pos = (int)(n * g_10372924->m_prog2);
        break;
    case 1:
        id = 0x477;
        g_10372924->m_pos1 = n;
        pos = (int)(n * g_10372924->m_prog1);
        break;
    }
    HWND h = GetDlgItem(g_10372924->m_dlg, id);
    SendMessageA(h, 0x402, pos, 0);
}

struct s_LM_arrT {
    void *m_p;
    int m_n;
    void Free()
    {
        BES_FREE(m_p);
        m_n = 0;
    }
};

struct s_LM_list {
    struct s_LM_cell *m_first;  // +0x00
    s_LM_cell *m_last;          // +0x04
    int m_n;                    // +0x08

    s_LM_cell *New(); // 0x1006f970
};

struct s_LM_cell {
    s_LM_arrT m_a[6];           // +0x00
    s_LM_cell *m_prev;          // +0x30
    s_LM_cell *m_next;          // +0x34
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
    unsigned int m_n;           // +0x50
    unsigned int m_cap;         // +0x54
    int m_n2;                   // +0x58
    unsigned long **m_e;        // +0x5c
    s_LM_list *m_list;          // +0x60

    s_LM_cell() { memset(this, 0, sizeof(*this)); }
    void Add(unsigned long *e); // 0x1006f7e0
    void Unlink(); // 0x1006f870
    void Delete(); // 0x1006f9c0
};

// FUNCTION: LOGS 0x1006f7e0
void s_LM_cell::Add(unsigned long *e)
{
    unsigned int n = m_n + 1;
    unsigned long **a;
    if (n > m_cap) {
        m_cap += 256;
        a = (unsigned long **)BES_Alloc(m_cap * 4);
        if (*e & 2)
            m_n2++;
        if (m_n) {
            memcpy(a, m_e, m_n * 4);
            BES_FREE(m_e);
        }
    } else {
        a = m_e;
    }
    a[m_n] = e;
    m_n = n;
    m_e = a;
}

#define CELL_FREE() \
    m_a[0].Free(); \
    m_a[1].Free(); \
    m_a[2].Free(); \
    m_a[3].Free(); \
    m_a[4].Free(); \
    m_a[5].Free();

// FUNCTION: LOGS 0x1006f870
void s_LM_cell::Unlink()
{
    if (m_next)
        m_next->m_prev = m_prev;
    else
        m_list->m_last = m_prev;
    if (m_prev)
        m_prev->m_next = m_next;
    else
        m_list->m_first = m_next;
    CELL_FREE();
    m_list->m_n--;
    BES_FREE(m_e);
    m_n = 0;
    s_LM_cell *t = this;
    if (t)
        delete t;
}

// FUNCTION: LOGS 0x1006f970
s_LM_cell *s_LM_list::New()
{
    s_LM_cell *c = new s_LM_cell;
    c->m_list = this;
    m_n++;
    if (m_first) {
        m_last->m_next = c;
        c->m_prev = m_last;
        m_last = c;
    } else {
        m_first = c;
        m_last = c;
    }
    return c;
}

// FUNCTION: LOGS 0x1006f9c0
void s_LM_cell::Delete()
{
    CELL_FREE();
    BES_FREE(m_e);
    m_n = 0;
    s_LM_cell *t = this;
    if (t)
        delete t;
}

inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

struct s_LM_tri {
    int _00[14];
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
};

// FUNCTION: LOGS 0x1006fa90
int LOG_1006fa90(s_LM_tri *t, s_LM_cell *c)
{
    c_Vector3 a = t->m_v + t->m_e1;
    c_Vector3 b = t->m_v + t->m_e2;
    if (t->m_v.x < c->m_min.x && a.x < c->m_min.x && b.x < c->m_min.x)
        return 0;
    if (t->m_v.y < c->m_min.y && a.y < c->m_min.y && b.y < c->m_min.y)
        return 0;
    if (t->m_v.z < c->m_min.z && a.z < c->m_min.z && b.z < c->m_min.z)
        return 0;
    if (t->m_v.x > c->m_max.x && a.x > c->m_max.x && b.x > c->m_max.x)
        return 0;
    if (t->m_v.y > c->m_max.y && a.y > c->m_max.y && b.y > c->m_max.y)
        return 0;
    if (t->m_v.z > c->m_max.z && a.z > c->m_max.z && b.z > c->m_max.z)
        return 0;
    return 1;
}

// FUNCTION: LOGS 0x1006fc30
int LOG_1006fc30(float ax0, float ay0, float ax1, float ay1, float bx0, float by0, float bx1, float by1)
{
    if (ax0 == bx0 && ay0 == by0 && ax1 == bx1 && ay1 == by1)
        return 1;
    if (ax0 > bx0 && ax0 < bx1 && ay0 > by0 && ay0 < by1)
        return 1;
    if (ax1 > bx0 && ax1 < bx1 && ay0 > by0 && ay0 < by1)
        return 1;
    if (ax1 > bx0 && ax1 < bx1 && ay1 > by0 && ay1 < by1)
        return 1;
    if (ax0 > bx0 && ax0 < bx1 && ay1 > by0 && ay1 < by1)
        return 1;
    if (bx0 > ax0 && bx0 < ax1 && by0 > ay0 && by0 < ay1)
        return 1;
    if (bx1 > ax0 && bx1 < ax1 && by0 > ay0 && by0 < ay1)
        return 1;
    if (bx1 > ax0 && bx1 < ax1 && by1 > ay0 && by1 < ay1)
        return 1;
    if (bx0 > ax0 && bx0 < ax1 && by1 > ay0 && by1 < ay1)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x1006fe70
int LOG_1006fe70(s_LM_cell *a, s_LM_cell *b, unsigned char axis)
{
    if (!(axis & 3)) {
        if (!(axis & 0x30)) {
            if (!(axis & 0xc))
                return 0;
            return LOG_1006fc30(a->m_min.x, a->m_min.y, a->m_max.x, a->m_max.y, b->m_min.x, b->m_min.y, b->m_max.x, b->m_max.y);
        }
        return LOG_1006fc30(a->m_min.x, a->m_min.z, a->m_max.x, a->m_max.z, b->m_min.x, b->m_min.z, b->m_max.x, b->m_max.z);
    }
    return LOG_1006fc30(a->m_min.y, a->m_min.z, a->m_max.y, a->m_max.z, b->m_min.y, b->m_min.z, b->m_max.y, b->m_max.z);
}
