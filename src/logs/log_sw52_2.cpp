// logs.dll: physics engine, creation of objects.
#include "log_phs.h"

int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

extern int g_10f4c4a8; // number of used entries of g_10f1e6b8
extern int g_10f1e6b8[]; // reference counters of the mesh arrays, 0 = free

inline c_Vector3 Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline void Link(c_PHS_cell *c, c_PHS_obj *o)
{
    o->m_next = c->m_first;
    if (c->m_first)
        c->m_first->m_prev = o;
    c->m_first = o;
    o->m_cell = c;
}

// Links o into the deepest cell that contains the box a-b, missing cells are created.
__forceinline void PHS_LinkDeep(c_PHS_obj *o, c_PHS_cell *root, const unsigned int &depth, c_Vector3 &a, c_Vector3 &b, c_Vector3 &lo, c_Vector3 &hi)
{
    c_PHS_cell *cell = root;
    for (unsigned int j = 1; j < depth; j++) {
        int k = PHS_CellOf(&a, &b, &lo, &hi);
        c_Vector3 mid = Mul(Add(hi, lo), 0.5f);
        switch (k) {
        case 0:
            hi = mid;
            break;
        case 1:
            lo.x = mid.x;
            hi.y = mid.y;
            hi.z = mid.z;
            break;
        case 2:
            lo.x = mid.x;
            lo.y = mid.y;
            hi.z = mid.z;
            break;
        case 3:
            lo.y = mid.y;
            hi.x = mid.x;
            hi.z = mid.z;
            break;
        case 4:
            lo.z = mid.z;
            hi.x = mid.x;
            hi.y = mid.y;
            break;
        case 5:
            lo.x = mid.x;
            lo.z = mid.z;
            hi.y = mid.y;
            break;
        case 6:
            lo = mid;
            break;
        case 7:
            lo.y = mid.y;
            lo.z = mid.z;
            hi.x = mid.x;
            break;
        default:
            Link(cell, o);
            return;
        }
        cell = cell->Add(k);
    }
    Link(cell, o);
}

// Adds a new object to the list of all objects and to its octree cell.
#define PHS_INSERT(o) \
    o->m_allNext = m_all; \
    if (m_all) \
        m_all->m_allPrev = o; \
    m_all = o; \
    if (!m_root) \
        m_root = new c_PHS_cell; \
    c_Vector3 lo, hi, a, b; \
    c_Vector3 c = PHS_MulCoordP(o->m_center, o->m_do->m_nod->GetMatT()); \
    lo.x = m_box.x0; \
    lo.y = m_box.y0; \
    lo.z = m_box.z0; \
    hi.x = m_box.x1; \
    hi.y = m_box.y1; \
    hi.z = m_box.z1; \
    a.x = c.x - o->m_radius; \
    a.y = c.y - o->m_radius; \
    a.z = c.z - o->m_radius; \
    b.x = c.x + o->m_radius; \
    b.y = c.y + o->m_radius; \
    b.z = c.z + o->m_radius; \
    if (m_depth > 0 && a.x <= hi.x && b.x >= lo.x && a.y <= hi.y && b.y >= lo.y && a.z <= hi.z && b.z >= lo.z) { \
        PHS_LinkDeep(o, m_root, m_depth, a, b, lo, hi); \
    } else { \
        o->m_next = m_outside; \
        if (m_outside) \
            m_outside->m_prev = o; \
        m_outside = o; \
    }

// STUB: LOGS 0x100ade30 fld order of w, tail merge of switch cases 0 and 1, which copy of the merged list link code is kept
c_PHS_obj *fs_world::Create(c_PHS_do *d, int nExt, s_PHS_face **ext, float mass, float f, c_Vector3 *center, int flags, c_COM_ColMat *mat, int nFace,
                            c_Vector3 *corners, c_COM_ColMat **faceMat, int nTri3, c_Vector3 *tri3, c_COM_ColMat **tri3Mat, int nSph, s_sphere *sph,
                            s_sphere *own, float dens, int q, float r, float t, c_Vector3 *u, bool s)
{
    int i;
    for (i = 0; i < g_10f4c4a8; i++)
        if (!g_10f1e6b8[i])
            break;
    if (i == g_10f4c4a8)
        g_10f4c4a8++;
    c_PHS_obj *o = new c_PHS_obj(d, nExt, ext, 0, 0, 0, mass, f, center, flags, mat, nFace, corners, faceMat, nTri3, tri3, tri3Mat, nSph, sph,
                                 &g_10f1e6b8[i], own, dens, q, r, t, u, s);
    if (!(flags & 2)) {
        PHS_INSERT(o)
    }
    return o;
}

// STUB: LOGS 0x100ae450 fld order in the point * matrix sums, which copy of the merged list link code is kept
c_PHS_obj *fs_world::CreateCopy(c_PHS_do *d, c_PHS_obj *from, int flags, int a4)
{
    c_PHS_obj *o = new c_PHS_obj(d, from, flags, a4);
    if (!(flags & 2)) {
        PHS_INSERT(o)
    }
    return o;
}
