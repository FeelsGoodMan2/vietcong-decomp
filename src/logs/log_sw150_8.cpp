// logs.dll: lightmap unwrapping, building one island from a face group.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

static inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}

struct s_UWpatch {
    int _00[14];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[67];
};

struct s_UWtri {
    ulong m_flags;              // +0x00
    ulong m_idx[3];             // +0x04
    int m_adj[3];               // +0x10
    s_UWpatch *m_patch;         // +0x1c
    c_Vector3 m_normal;         // +0x20
};

struct s_UWvert {
    c_Vector3 m_p;              // +0x00
    int m_n;                    // +0x0c
};

struct s_UWitem {
    int m_idx;                  // +0x00
    int m_adj[3];               // +0x04
};

struct s_UWgroup {
    int m_n;                    // +0x00
    s_UWitem *m_items;          // +0x04
};

int LOG_1011f6d0(c_Vector3 *a, c_Vector3 *b); // 0x1011f6d0

class c_UWisland {
public:
    int m_00;                   // +0x00
    ulong m_nTris;              // +0x04
    s_UWtri *m_tris;            // +0x08
    int _0c[2];
    ulong m_nVerts;             // +0x14
    s_UWvert *m_verts;          // +0x18

    void InitGroup(s_UWpatch *p, s_UWgroup *g); // 0x1011f710
};

// same test as LOG_1011f6d0, inlined at two of the three places
static __forceinline int UW_Same(c_Vector3 *a, c_Vector3 *b)
{
    return (float)(fabs(a->x - b->x) + fabs(a->y - b->y) + fabs(a->z - b->z)) < 0.0001f;
}

// STUB: LOGS 0x1011f710 register allocation, x87 order
void c_UWisland::InitGroup(s_UWpatch *p, s_UWgroup *g)
{
    m_nTris = g->m_n;
    s_UWitem *item = g->m_items;
    m_tris = new s_UWtri[g->m_n];
    memset(m_tris, 0, g->m_n * sizeof(s_UWtri));
    c_Vector3 *verts = new c_Vector3[m_nTris * 3];
    ulong nv = 0;
    for (int i = 0; i < g->m_n; i++, item++) {
        s_UWtri *t = &m_tris[i];
        int idx = item->m_idx;
        s_UWpatch *q = &p[idx];
        c_Vector3 a = q->m_pos + q->m_e1;
        c_Vector3 b = q->m_pos + q->m_e2;
        ulong k;
        for (k = 0; k < nv; k++)
            if (UW_Same(&q->m_pos, &verts[k]))
                break;
        if (k >= nv) {
            verts[nv] = q->m_pos;
            nv++;
            k = nv - 1;
        }
        t->m_idx[0] = k;
        for (k = 0; k < nv; k++)
            if (UW_Same(&a, &verts[k]))
                break;
        if (k >= nv) {
            verts[nv] = a;
            nv++;
            k = nv - 1;
        }
        t->m_idx[1] = k;
        for (k = 0; k < nv; k++)
            if (LOG_1011f6d0(&b, &verts[k]))
                break;
        if (k >= nv) {
            verts[nv] = b;
            nv++;
            k = nv - 1;
        }
        t->m_idx[2] = k;
        t->m_patch = (s_UWpatch *)idx;
        if (item->m_adj[0] < 0)
            m_tris[i].m_adj[0] = -1;
        else
            m_tris[i].m_adj[0] = item->m_adj[0];
        if (item->m_adj[1] < 0)
            m_tris[i].m_adj[1] = -1;
        else
            m_tris[i].m_adj[1] = item->m_adj[1];
        if (item->m_adj[2] < 0)
            m_tris[i].m_adj[2] = -1;
        else
            m_tris[i].m_adj[2] = item->m_adj[2];
    }
    ulong n;
    for (n = 0; n < m_nTris; n++) {
        for (ulong j = 0; j < 3; j++) {
            int adj = m_tris[n].m_adj[j];
            if (adj != -1) {
                for (ulong m = 0; m < m_nTris; m++) {
                    if (adj == (int)m_tris[m].m_patch) {
                        m_tris[n].m_adj[j] = m;
                        break;
                    }
                }
            }
        }
    }
    for (n = 0; n < m_nTris; n++)
        m_tris[n].m_patch = &p[(int)m_tris[n].m_patch];
    m_nVerts = nv;
    m_verts = new s_UWvert[nv];
    for (n = 0; n < nv; n++)
        m_verts[n].m_p = verts[n];
    delete[] verts;
}
