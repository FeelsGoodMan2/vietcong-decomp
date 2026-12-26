// logs.dll: physics engine, floating settings of an object and search for an object in the octree.
#include "log_phs.h"

struct s_PHS_floatObj {
    char _00[0x3b4];
    unsigned char m_3b4;        // +0x3b4
    c_Vector3 m_3b8;            // +0x3b8
    c_Vector3 m_3c4;            // +0x3c4
    c_Vector3 m_3d0;            // +0x3d0
    c_Vector3 m_3dc;            // +0x3dc
    int m_3e8, m_3ec, m_3f0, m_3f4, m_3f8, m_3fc, m_400, m_404;
};

class c_PHS_engine {
public:
    void M_100d3c30(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, int i30, int i34, int i38, int i3c, int i40, int i44, int i48, int i4c); // 0x100d3c30
    int M_100d66a0(c_PHS_obj *o, c_PHS_cell *c); // 0x100d66a0
};

// FUNCTION: LOGS 0x100d3c30
void c_PHS_engine::M_100d3c30(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, int i30, int i34, int i38, int i3c, int i40, int i44, int i48, int i4c)
{
    s_PHS_floatObj *f = (s_PHS_floatObj *)o;
    f->m_3b4 = 1;
    f->m_3b8 = *a;
    f->m_3c4 = *b;
    f->m_3d0 = *c;
    f->m_3dc = *d;
    f->m_3e8 = i30;
    f->m_3ec = i34;
    f->m_3f0 = i38;
    f->m_3f4 = i3c;
    f->m_3f8 = i40;
    f->m_3fc = i44;
    f->m_400 = i48;
    f->m_404 = i4c;
}

// FUNCTION: LOGS 0x100d66a0
int c_PHS_engine::M_100d66a0(c_PHS_obj *o, c_PHS_cell *c)
{
    for (c_PHS_obj *p = c->m_first; p; p = p->m_next)
        if (p == o)
            return 1;
    for (int i = 0; i < 8; i++) {
        if (c->m_child && (c->m_mask & (1 << i))) {
            int k = 0;
            int idx = 0;
            for (; k < i; k++)
                idx += (c->m_mask & (1 << k)) >> k;
            c_PHS_cell *s = c->m_child[idx];
            if (s && M_100d66a0(o, s))
                return 1;
        }
    }
    return 0;
}
