// logs.dll: light map generator, building the octree of the faces.
#include <windows.h>
#include <string.h>

struct s_LM_cell;

struct s_LM_face {
    unsigned char m_flags;      // +0x00  2, 8
    int _04[86];
    s_LM_cell **m_cells;        // +0x15c  the cells the face is listed in
    unsigned int m_nCells;      // +0x160
    int m_164;
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04
};

struct s_LM_vec {
    float x, y, z;
};

struct s_LM_list;

struct s_LM_cell {
    int _00[12];
    s_LM_cell *m_prev;          // +0x30
    s_LM_cell *m_next;          // +0x34
    s_LM_vec m_min;             // +0x38
    s_LM_vec m_max;             // +0x44
    unsigned int m_n;           // +0x50
    int m_54;
    unsigned int m_nSpec;       // +0x58
    s_LM_face **m_f;            // +0x5c
    s_LM_list *m_list;          // +0x60

    s_LM_cell() { memset(this, 0, sizeof(*this)); }
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    unsigned int m_n;           // +0x08

    s_LM_list()
    {
        m_first = 0;
        m_last = 0;
        m_n = 0;
    }
    void Add(s_LM_cell *c)
    {
        m_n++;
        if (m_first) {
            m_last->m_next = c;
            c->m_prev = m_last;
        } else
            m_first = c;
        m_last = c;
    }
};

struct s_LMG_app {
    int _00[19];
    unsigned long m_flags;      // +0x4c
    unsigned int m_50;          // +0x50
    int _54[6];
    s_LM_faces *m_6c;           // +0x6c
    s_LM_faces *m_70;           // +0x70
    int _74[2];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    unsigned int m_pos1;        // +0x84
    int _88[18];
    s_LM_vec m_min;             // +0xd0
    s_LM_vec m_max;             // +0xdc
    int _e8[6];
    HWND m_dlg;                 // +0x100
    int _104[1035];
    s_LM_list *m_1130;          // +0x1130
};

extern s_LMG_app *g_10372924;
extern HANDLE g_110cb9f0;
extern char g_102411a0[];

void LOG_1006f590(); // 0x1006f590
void LOG_10070640(s_LM_cell *c, int level); // 0x10070640

static inline void DlgStatus(const char *s)
{
    if (g_10372924->m_dlg)
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, s ? s : g_102411a0);
}

static inline void DlgRange(unsigned int n)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog1 = 32000.0f / (n ? n : 1);
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x401, 0, MAKELPARAM(0, 32000));
    }
}

static inline void DlgPos(unsigned int pos)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = pos;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x402, (int)(g_10372924->m_pos1 * g_10372924->m_prog1), 0);
    }
}

static inline void DlgReset()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 0;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x402, 0, 0);
    }
}

static inline void LM_AddCell(s_LM_face *f, s_LM_cell *c)
{
    unsigned int n = f->m_nCells + 1;
    s_LM_cell **a = (s_LM_cell **)HeapAlloc(g_110cb9f0, 0, n * 4);
    if (f->m_nCells) {
        memcpy(a, f->m_cells, f->m_nCells * 4);
        if (f->m_cells) {
            HeapFree(g_110cb9f0, 0, f->m_cells);
            f->m_cells = 0;
        }
    }
    a[f->m_nCells] = c;
    f->m_nCells = n;
    f->m_cells = a;
}

// STUB: LOGS 0x10071370 original uses a frame pointer, registers differ; emutest OK
int LOG_10071370()
{
    g_10372924->m_1130 = new s_LM_list;
    s_LM_list *list = g_10372924->m_1130;
    s_LM_cell *cell = new s_LM_cell;
    cell->m_list = list;
    list->Add(cell);
    cell->m_n = g_10372924->m_70->m_n + g_10372924->m_6c->m_n;
    cell->m_f = (s_LM_face **)HeapAlloc(g_110cb9f0, 0, cell->m_n * 4);
    unsigned int k = 0;
    unsigned int i;
    for (i = 0; i < g_10372924->m_70->m_n; i++, k++) {
        s_LM_face *f = &g_10372924->m_70->m_f[i];
        cell->m_f[k] = f;
        if (f->m_flags & 2)
            cell->m_nSpec++;
    }
    for (i = 0; i < g_10372924->m_6c->m_n; i++, k++) {
        s_LM_face *f = &g_10372924->m_6c->m_f[i];
        cell->m_f[k] = f;
        if (f->m_flags & 2)
            cell->m_nSpec++;
    }
    cell->m_min = g_10372924->m_min;
    cell->m_max = g_10372924->m_max;
    cell->m_min.x -= 1.0f;
    cell->m_min.y -= 1.0f;
    cell->m_min.z -= 1.0f;
    cell->m_max.x += 1.0f;
    cell->m_max.y += 1.0f;
    cell->m_max.z += 1.0f;
    DlgStatus("0 octans created");
    LOG_1006f590();
    g_10372924->m_50 = 0;
    LOG_10070640(cell, 0);
    s_LM_cell *c = g_10372924->m_1130->m_first;
    LOG_1006f590();
    if (g_10372924->m_flags & 2)
        return 0;
    g_10372924->m_flags |= 0x10;
    unsigned int done = 0;
    DlgRange(g_10372924->m_1130->m_n);
    DlgReset();
    g_10372924->m_50 = 0;
    for (; c; c = c->m_next) {
        s_LM_face **f = c->m_f;
        unsigned int kept = 0;
        for (i = 0; i < c->m_n; i++, f++) {
            s_LM_face *e = *f;
            if (e->m_flags & 2) {
                kept++;
                continue;
            }
            if (e->m_flags & 8)
                kept++;
            LM_AddCell(e, c);
        }
        if (kept != c->m_n) {
            s_LM_face **old = c->m_f;
            s_LM_face **a = (s_LM_face **)HeapAlloc(g_110cb9f0, 0, kept * 4);
            s_LM_face **p = a;
            unsigned int j;
            for (j = 0; j < c->m_n; j++, old++) {
                if ((*old)->m_flags & 0xa)
                    *p++ = *old;
            }
            if (c->m_f) {
                HeapFree(g_110cb9f0, 0, c->m_f);
                c->m_f = 0;
            }
            c->m_f = a;
            c->m_n = kept;
        }
        done++;
        if (++g_10372924->m_50 > 0x40) {
            DlgPos(done);
            LOG_1006f590();
            g_10372924->m_50 = 0;
        }
    }
    DlgStatus(g_102411a0);
    LOG_1006f590();
    DlgReset();
    g_10372924->m_flags &= ~0x10;
    return 1;
}
