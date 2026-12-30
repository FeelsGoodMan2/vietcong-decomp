// Swarm 78: editor undo, turning the collected transform into a command.
#include <windows.h>
#include <math.h>

struct s_ED_v3 { float x, y, z; };

struct s_ED_cmd {
    int m_size;                     // +0x00
    s_ED_cmd *m_next;               // +0x04
    s_ED_cmd *m_prev;               // +0x08
    int m_type;                     // +0x0c
    int m_time;                     // +0x10
    s_ED_v3 m_14;                   // +0x14
    s_ED_v3 m_20;                   // +0x20
};

extern HANDLE g_1077774c;
extern int g_1025324c;
extern unsigned int g_1054eee8;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern s_ED_cmd *g_1054ef00;
extern s_ED_v3 g_106a27d0;

class c_ED_undoMove {
public:
    void Flush();                                   // 0x10066480
    int m_0;
    s_ED_v3 m_4;
};

static inline void ED_FreeCmd(s_ED_cmd *c)
{
    if (c)
        HeapFree(g_1077774c, 0, c);
}

static inline s_ED_cmd *ED_NewCmd(int size, int type)
{
    s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, size);
    c->m_size = size;
    c->m_type = type;
    return c;
}

static __forceinline void ED_PushCmd(s_ED_cmd *c)
{
    s_ED_cmd *p = g_1054ef00;
    if (p) {
        while (p) {
            s_ED_cmd *next = p->m_next;
            ED_FreeCmd(p);
            p = next;
        }
        g_1054ef00 = 0;
    }
    c->m_time = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_next = c;
        c->m_prev = g_1054eefc;
        c->m_next = 0;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_next = 0;
        c->m_prev = 0;
    }
    g_1054eee8 |= 3;
}

// FUNCTION: GAME 0x10066480
void c_ED_undoMove::Flush()
{
    s_ED_cmd *c;
    switch (m_0) {
    case 1:
    case 2:
    case 3:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x20, 0x14);
            c->m_14 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 4:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x20, 0x15);
            c->m_14 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 7:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x20, 0x55);
            c->m_14 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 8:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x20, 0x56);
            c->m_14 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 6:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x2c, 0x13);
            c->m_14 = g_106a27d0;
            c->m_20 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 9:
        if ((float)fabs(m_4.x) > 1e-7f || (float)fabs(m_4.y) > 1e-7f || (float)fabs(m_4.z) > 1e-7f) {
            c = ED_NewCmd(0x2c, 0x6b);
            c->m_14 = g_106a27d0;
            c->m_20 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    case 5:
        if (*(int *)&m_4.x != 0x3f800000 || *(int *)&m_4.y != 0x3f800000 || *(int *)&m_4.z != 0x3f800000) {
            c = ED_NewCmd(0x20, 0x16);
            c->m_14 = m_4;
            ED_PushCmd(c);
            return;
        }
        break;
    }
}
