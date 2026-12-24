// logs.dll: the waypoint grid, built from all waypoints.
#include <windows.h>
#include <string.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[4][4];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c

    void GetMatrix(c_Matrix *out); // 0x100087b0
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
};

inline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

inline c_Vector3 PosWorld(c_POS *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return MatPos(&p->m_mat);
}

class c_COM_WP {
public:
    c_Vector3 m_pos;            // +0x00
    unsigned long m_c;          // +0x0c
    int m_block;                // +0x10
    s_NOD *m_nod;               // +0x14
    int _18[8];

    inline c_Vector3 &GetPos()
    {
        if (m_c & 4) {
            m_pos = PosWorld(m_nod->m_pos);
            m_c &= ~4;
        }
        return m_pos;
    }
};

extern c_COM_WP g_110a6508[];
extern int g_110a5138;
extern HANDLE g_110cb9f0;

struct s_WPHcell {
    int m_n;                    // +0x00
    short *m_id;                // +0x04
};

class c_WPH {
public:
    float m_minx, m_maxx;       // +0x00
    float m_miny, m_maxy;       // +0x08
    float m_size;               // +0x10
    float m_inv;                // +0x14
    int m_nx, m_ny;             // +0x18
    int m_n;                    // +0x20
    s_WPHcell *m_cell;          // +0x24

    void Build(); // 0x101330f0

    inline s_WPHcell *Cell(float x, float y)
    {
        if (g_110a5138 && !(x < m_minx) && !(x > m_maxx) && !(y < m_miny) && !(y > m_maxy)) {
            int iy = (int)((y - m_miny) * m_inv);
            int ix = (int)((x - m_minx) * m_inv);
            return &m_cell[iy * m_nx + ix];
        }
        return 0;
    }
};

// STUB: LOGS 0x101330f0 complete logic; second MatPos copy not inlined like the original, registers differ; emutest OK
void c_WPH::Build()
{
    if (!g_110a5138)
        return;
    m_minx = FLT_MAX;
    m_miny = FLT_MAX;
    m_maxx = -FLT_MAX;
    m_maxy = -FLT_MAX;
    int i;
    for (i = 0; i < g_110a5138; i++) {
        if (g_110a6508[i].m_nod) {
            c_Vector3 p = g_110a6508[i].GetPos();
            if (p.x < m_minx)
                m_minx = p.x;
            if (p.x > m_maxx)
                m_maxx = p.x;
            if (p.y < m_miny)
                m_miny = p.y;
            if (p.y > m_maxy)
                m_maxy = p.y;
        }
    }
    m_size = 10.0f;
    m_inv = 0.1f;
    m_nx = 1 - (int)((m_maxx - m_minx) * -0.1f);
    m_ny = 1 - (int)((m_maxy - m_miny) * -0.1f);
    m_n = m_nx * m_ny;
    m_cell = (s_WPHcell *)HeapAlloc(g_110cb9f0, 0, m_n * sizeof(s_WPHcell));
    memset(m_cell, 0, m_n * sizeof(s_WPHcell));
    for (i = 0; i < g_110a5138; i++) {
        if (g_110a6508[i].m_nod) {
            float x = g_110a6508[i].GetPos().x;
            float y = g_110a6508[i].GetPos().y;
            Cell(x, y)->m_n++;
        }
    }
    for (i = 0; i < m_n; i++) {
        if (m_cell[i].m_n) {
            m_cell[i].m_id = (short *)HeapAlloc(g_110cb9f0, 0, m_cell[i].m_n * 2);
            memset(m_cell[i].m_id, 0, m_cell[i].m_n * 2);
            m_cell[i].m_n = 0;
        }
    }
    for (i = 0; i < g_110a5138; i++) {
        if (g_110a6508[i].m_nod) {
            float x = g_110a6508[i].GetPos().x;
            float y = g_110a6508[i].GetPos().y;
            s_WPHcell *c = Cell(x, y);
            c->m_id[c->m_n] = (short)i;
            c->m_n++;
        }
    }
}
