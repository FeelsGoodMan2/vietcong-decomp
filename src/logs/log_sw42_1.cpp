// logs.dll: physics engine, debug drawing of the octree, object tree test, world space faces.
#include <math.h>
#include "log_phs.h"

void PHS_RenderInit(); // 0x100a2b60
int LOG_100da690(c_Vector3 *tri, c_Vector3 *n, c_Vector3 *pos, float r, int c, int d); // 0x100da690

struct c_COM_ColMat {
    int _00[11];
    int m_2c;                   // +0x2c
};

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

inline void Normalize(c_Vector3 *v)
{
    float l = Len(v->x, v->y, v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

inline c_Vector3 MulCoordV(c_Vector3 v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[11] * v.z + m.m[7] * v.y + m.m[3] * v.x + m.m[15]);
    r.x = (m.m[8] * v.z + m.m[4] * v.y + m.m[0] * v.x + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[5] * v.y + m.m[1] * v.x + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[6] * v.y + m.m[2] * v.x + m.m[14]) * w;
    return r;
}

inline c_Vector3 MulPtr(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    return MulCoordV(v, *m);
}

// FUNCTION: LOGS 0x100b06b0
c_Vector3 c_LogNode::ToWorld(c_Vector3 v)
{
    M_100087b0();
    return MulPtr(v, &m_mat);
}

// FUNCTION: LOGS 0x100b07a0
void fs_world::DrawCell(c_PHS_cell *c, bool a, bool b)
{
    if (c) {
        for (c_PHS_obj *o = c->m_first; o; o = o->m_next)
            DrawObj(o, a, b);
        for (int i = 0; i < 8; i++)
            DrawCell(c->Child(i), a, b);
    }
}

// FUNCTION: LOGS 0x100b0840
void fs_world::Draw(bool a, bool b)
{
    PHS_RenderInit();
    c_PHS_obj *o;
    for (o = m_outside; o; o = o->m_next)
        DrawObj(o, a, b);
    c_PHS_cell *c = m_root;
    if (c) {
        for (o = c->m_first; o; o = o->m_next)
            DrawObj(o, a, b);
        for (int i = 0; i < 8; i++)
            DrawCell(c->Get(i), a, b);
    }
}

// false when "other" belongs to the same object tree as o; from: 0 = start at the root of the tree
// FUNCTION: LOGS 0x100b37f0
bool fs_world::NotRelated(c_PHS_obj *o, c_PHS_obj *other, c_PHS_obj *from)
{
    if (o && other) {
        if (!from) {
            while (o->m_parent)
                o = o->m_parent;
        }
        if (o == other)
            return false;
        for (int i = 0; i < o->m_nChild; i++)
            if (!NotRelated(o->m_child[i], other, o))
                return false;
    }
    return true;
}

// Copies the world space vertices into the faces and computes the normals.
// FUNCTION: LOGS 0x100b3c60
void fs_world::VertsToFaces(c_PHS_obj *o, bool tree)
{
    int i;
    if (tree) {
        while (o->m_parent)
            o = o->m_parent;
    }
    for (i = 0; i < o->m_nChild; i++)
        VertsToFaces(o->m_child[i], false);
    for (i = 0; i < o->m_nFace; i++) {
        o->m_face[i].m_v[0] = o->m_vertW[o->m_tri[i].m_v[0]];
        o->m_face[i].m_v[1] = o->m_vertW[o->m_tri[i].m_v[1]];
        o->m_face[i].m_v[2] = o->m_vertW[o->m_tri[i].m_v[2]];
        o->m_face[i].m_n = Cross(Sub(o->m_face[i].m_v[2], o->m_face[i].m_v[0]), Sub(o->m_face[i].m_v[1], o->m_face[i].m_v[0]));
        Normalize(&o->m_face[i].m_n);
    }
}

// Same after the vertices were transformed with the node matrix.
// FUNCTION: LOGS 0x100b3870
void fs_world::UpdateFaces(c_PHS_obj *o, bool tree)
{
    int i;
    if (tree) {
        while (o->m_parent)
            o = o->m_parent;
    }
    for (i = 0; i < o->m_nChild; i++)
        UpdateFaces(o->m_child[i], false);
    c_Matrix m = o->m_do->m_nod->GetMat();
    for (i = 0; i < o->m_nVert; i++)
        o->m_vertW[i] = PHS_MulCoordP(o->m_vert[i], m);
    for (i = 0; i < o->m_nFace; i++) {
        o->m_face[i].m_v[0] = o->m_vertW[o->m_tri[i].m_v[0]];
        o->m_face[i].m_v[1] = o->m_vertW[o->m_tri[i].m_v[1]];
        o->m_face[i].m_v[2] = o->m_vertW[o->m_tri[i].m_v[2]];
        o->m_face[i].m_n = Sub(o->m_face[i].m_v[2], o->m_face[i].m_v[0]).Cross(Sub(o->m_face[i].m_v[1], o->m_face[i].m_v[0]));
        o->m_face[i].m_n.Normalize();
    }
}

// flags: 1 = whole tree, 2 = only faces whose material has m_2c
// FUNCTION: LOGS 0x100b3e60
int fs_world::GetFaces(c_PHS_obj *o, s_PHS_face **out, int flags)
{
    int i;
    if (0 != (flags & 1)) {
        while (o->m_parent)
            o = o->m_parent;
    }
    int n;
    for (i = 0, n = 0; i < o->m_nChild; i++)
        n += GetFaces(o->m_child[i], out + n, flags & ~1);
    for (i = 0; i < o->m_nFace; i++)
        if (!(flags & 2) || o->m_face[i].m_mat->m_2c)
            out[n++] = &o->m_face[i];
    return n;
}

// FUNCTION: LOGS 0x100b3f20
int fs_world::GetFacesSphere(c_PHS_obj *o, c_Vector3 *pos, float r, s_PHS_face **out, int flags)
{
    int i;
    if (0 != (flags & 1)) {
        while (o->m_parent)
            o = o->m_parent;
    }
    int n;
    for (i = 0, n = 0; i < o->m_nChild; i++)
        n += GetFaces(o->m_child[i], out + n, flags & ~1);
    for (i = 0; i < o->m_nFace; i++)
        if (LOG_100da690(o->m_face[i].m_v, &o->m_face[i].m_n, pos, r, 0, 0)) {
            if (0 != (flags & 2)) {
                if (!o->m_face[i].m_mat->m_2c)
                    continue;
            }
            out[n++] = &o->m_face[i];
        }
    return n;
}
