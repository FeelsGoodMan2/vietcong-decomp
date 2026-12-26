// logs.dll: light map generator, splitting a cell of the octree into eight.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_110cb9f0;
extern char g_102411a0[];

struct s_LM_cell;

struct s_LM_arr2 {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Add(void *e); // 0x10072800
};

struct s_LM_refs {
    s_LM_arr2 m_a[6];
};

struct s_LM_vec {
    float x, y, z;
};

struct s_LM_tri;

struct s_LM_cell {
    s_LM_arr2 m_side[6];        // +0x00
    s_LM_cell *m_prev;          // +0x30
    s_LM_cell *m_next;          // +0x34
    s_LM_vec m_min;             // +0x38
    s_LM_vec m_max;             // +0x44
    unsigned int m_n;           // +0x50
    int m_54;
    unsigned int m_nSpec;       // +0x58
    s_LM_tri **m_f;             // +0x5c

    void Add(unsigned long *e); // 0x1006f7e0
    void Unlink(); // 0x1006f870
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    unsigned int m_n;           // +0x08
    s_LM_cell *New(); // 0x1006f970
};

struct s_LMG_app {
    int _00[19];
    unsigned long m_flags;      // +0x4c
    unsigned int m_50;          // +0x50
    int m_54;                   // +0x54
    int _58[42];
    HWND m_dlg;                 // +0x100
    int _104[11];
    char m_text[0x1000];        // +0x130
    s_LM_list *m_1130;          // +0x1130
};

extern s_LMG_app *g_10372924;

void LOG_1006f590(); // 0x1006f590
int LOG_1006fa90(s_LM_tri *t, s_LM_cell *c); // 0x1006fa90
void LOG_1006ff20(s_LM_cell *a, s_LM_cell *p, unsigned char axis); // 0x1006ff20
void LOG_10070550(s_LM_refs *r, unsigned char what); // 0x10070550
void LOG_10070640(s_LM_cell *c, int level); // 0x10070640

static __forceinline void Append(s_LM_arr2 &a, void *e)
{
    unsigned int n = a.m_n + 1;
    void **p = (void **)HeapAlloc(g_110cb9f0, 0, n * 4);
    if (a.m_n) {
        memcpy(p, a.m_p, a.m_n * 4);
        if (a.m_p) {
            HeapFree(g_110cb9f0, 0, a.m_p);
            a.m_p = 0;
        }
    }
    p[a.m_n] = e;
    a.m_p = p;
    a.m_n = n;
}

static __forceinline s_LM_cell *Child(s_LM_cell *c, const s_LM_vec &mn, const s_LM_vec &mx)
{
    s_LM_cell *n = g_10372924->m_1130->New();
    n->m_min = mn;
    n->m_max = mx;
    s_LM_tri **f = c->m_f;
    for (unsigned int i = 0; i < c->m_n; i++, f++)
        if (LOG_1006fa90(*f, n))
            n->Add((unsigned long *)*f);
    return n;
}

static __forceinline s_LM_vec Vec(float x, float y, float z)
{
    s_LM_vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static __forceinline void Status(const char *s)
{
    if (g_10372924->m_dlg)
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, s ? s : g_102411a0);
}

// STUB: LOGS 0x10070640 register and stack slot allocation
void LOG_10070640(s_LM_cell *c, int level)
{
    if (g_10372924->m_flags & 2)
        return;
    while (c->m_nSpec > 1 && (unsigned int)level < (unsigned int)g_10372924->m_54) {
        float sx = c->m_max.x + c->m_min.x;
        float sy = c->m_max.y + c->m_min.y;
        float sz = c->m_max.z + c->m_min.z;
        float mx = sx * 0.5f;
        float my = sy * 0.5f;
        float mz = sz * 0.5f;

        s_LM_cell *c0 = Child(c, c->m_min, Vec(mx, my, mz));
        s_LM_cell *c1 = Child(c, Vec(mx, c->m_min.y, c->m_min.z), Vec(c->m_max.x, my, mz));
        s_LM_cell *c2 = Child(c, Vec(mx, c->m_min.y, mz), Vec(c->m_max.x, my, c->m_max.z));
        s_LM_cell *c3 = Child(c, Vec(c->m_min.x, c->m_min.y, mz), Vec(mx, my, c->m_max.z));
        s_LM_cell *c4 = Child(c, Vec(mx, my, mz), c->m_max);
        s_LM_cell *c5 = Child(c, Vec(c->m_min.x, my, mz), Vec(mx, c->m_max.y, c->m_max.z));
        s_LM_cell *c6 = Child(c, Vec(c->m_min.x, my, c->m_min.z), Vec(mx, c->m_max.y, mz));
        s_LM_cell *c7 = Child(c, Vec(mx, my, c->m_min.z), Vec(c->m_max.x, c->m_max.y, mz));

        if (g_10372924->m_50 > 0x40) {
            sprintf(g_10372924->m_text, "%d octans created", g_10372924->m_1130->m_n);
            Status(g_10372924->m_text);
            LOG_1006f590();
            if (g_10372924->m_flags & 2)
                return;
            g_10372924->m_50 = 0;
        }
        g_10372924->m_50++;

        if (c3) {
            Append(c3->m_side[1], c2);
            Append(c3->m_side[3], c0);
            Append(c3->m_side[5], c5);
            LOG_1006ff20(c3, c, 1);
            LOG_1006ff20(c3, c, 4);
            LOG_1006ff20(c3, c, 0x10);
        }
        if (c2) {
            Append(c2->m_side[0], c3);
            Append(c2->m_side[3], c1);
            Append(c2->m_side[5], c4);
            LOG_1006ff20(c2, c, 2);
            LOG_1006ff20(c2, c, 4);
            LOG_1006ff20(c2, c, 0x10);
        }
        if (c0) {
            Append(c0->m_side[1], c1);
            Append(c0->m_side[2], c3);
            Append(c0->m_side[5], c6);
            LOG_1006ff20(c0, c, 1);
            LOG_1006ff20(c0, c, 8);
            LOG_1006ff20(c0, c, 0x10);
        }
        if (c1) {
            Append(c1->m_side[0], c0);
            c1->m_side[2].Add(c2);
            c1->m_side[5].Add(c7);
            LOG_1006ff20(c1, c, 2);
            LOG_1006ff20(c1, c, 8);
            LOG_1006ff20(c1, c, 0x10);
        }
        if (c5) {
            c5->m_side[1].Add(c4);
            c5->m_side[3].Add(c6);
            c5->m_side[4].Add(c3);
            LOG_1006ff20(c5, c, 1);
            LOG_1006ff20(c5, c, 4);
            LOG_1006ff20(c5, c, 0x20);
        }
        if (c4) {
            c4->m_side[0].Add(c5);
            c4->m_side[3].Add(c7);
            c4->m_side[4].Add(c2);
            LOG_1006ff20(c4, c, 2);
            LOG_1006ff20(c4, c, 4);
            LOG_1006ff20(c4, c, 0x20);
        }
        if (c6) {
            c6->m_side[1].Add(c7);
            c6->m_side[2].Add(c5);
            c6->m_side[4].Add(c0);
            LOG_1006ff20(c6, c, 1);
            LOG_1006ff20(c6, c, 8);
            LOG_1006ff20(c6, c, 0x20);
        }
        if (c7) {
            c7->m_side[0].Add(c6);
            c7->m_side[2].Add(c4);
            c7->m_side[4].Add(c1);
            LOG_1006ff20(c7, c, 2);
            LOG_1006ff20(c7, c, 8);
            LOG_1006ff20(c7, c, 0x20);
        }
        LOG_10070550((s_LM_refs *)c, 1);
        LOG_10070550((s_LM_refs *)c, 2);
        LOG_10070550((s_LM_refs *)c, 4);
        LOG_10070550((s_LM_refs *)c, 8);
        LOG_10070550((s_LM_refs *)c, 0x10);
        LOG_10070550((s_LM_refs *)c, 0x20);
        c->Unlink();
        level++;
        if (c3)
            LOG_10070640(c3, level);
        if (c2)
            LOG_10070640(c2, level);
        if (c0)
            LOG_10070640(c0, level);
        if (c1)
            LOG_10070640(c1, level);
        if (c5)
            LOG_10070640(c5, level);
        if (c4)
            LOG_10070640(c4, level);
        if (c6)
            LOG_10070640(c6, level);
        if (!c7 || (g_10372924->m_flags & 2))
            return;
        c = c7;
    }
}
