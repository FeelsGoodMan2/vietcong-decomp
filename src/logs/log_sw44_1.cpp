// logs.dll: physics engine, simple get and set functions of an object.
#include "log_phs.h"

// inline copy of LOG_10005de0
__forceinline c_Vector3 MulPtr(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

// inline copies of c_LogNode::ToWorld
__forceinline c_Vector3 ToWorldI(c_LogNode *n, c_Vector3 v)
{
    n->M_100087b0();
    return MulPtr(v, &n->m_mat);
}

inline c_Vector3 ToWorldC(c_LogNode *n, c_Vector3 v)
{
    n->M_100087b0();
    return LOG_10005de0(v, &n->m_mat);
}

// 0x1000c550
inline void CalcPlane(s_PHS_colface *f)
{
    float ax = f->m_v[1].x - f->m_v[0].x;
    float ay = f->m_v[1].y - f->m_v[0].y;
    float az = f->m_v[1].z - f->m_v[0].z;
    float bx = f->m_v[0].x - f->m_v[2].x;
    float by = f->m_v[0].y - f->m_v[2].y;
    float bz = f->m_v[0].z - f->m_v[2].z;
    f->m_n.x = bz * ay - by * az;
    f->m_n.y = bx * az - bz * ax;
    f->m_n.z = by * ax - bx * ay;
    f->m_n.Normalize();
    f->m_d = f->m_n.x * f->m_v[0].x + f->m_n.y * f->m_v[0].y + f->m_n.z * f->m_v[0].z;
}

inline void SetRotX(c_LogNode *n, float f) { n->m_trs->m_rot.x = f; n->m_flags |= 4; }
inline void SetRotY(c_LogNode *n, float f) { n->m_trs->m_rot.y = f; n->m_flags |= 4; }
inline void SetRotZ(c_LogNode *n, float f) { n->m_trs->m_rot.z = f; n->m_flags |= 4; }
inline void SetPosX(c_LogNode *n, float f) { n->m_trs->m_pos.x = f; n->m_flags |= 4; }
inline void SetPosY(c_LogNode *n, float f) { n->m_trs->m_pos.y = f; n->m_flags |= 4; }
inline void SetPosZ(c_LogNode *n, float f) { n->m_trs->m_pos.z = f; n->m_flags |= 4; }

// Handles of the child objects; false and the needed number if the buffer is too small.
// FUNCTION: LOGS 0x100c31b0
bool fs_world::GetChildren(c_PHS_obj *o, c_PHS_do **out, ulong *n)
{
    if (*n < (ulong)o->m_nChild) {
        *n = o->m_nChild;
        return false;
    }
    *n = o->m_nChild;
    for (int i = 0; i < o->m_nChild; i++)
        out[i] = o->m_child[i]->m_do;
    return true;
}

// Object space corners (three per face) and material of every face.
// FUNCTION: LOGS 0x100c3220
bool fs_world::GetObjFaces(c_PHS_obj *o, c_Vector3 *v, c_COM_ColMat **mat, ulong *n)
{
    if ((ulong)o->m_nFace > *n) {
        *n = o->m_nFace;
        return false;
    }
    for (int i = 0; i < o->m_nFace; i++) {
        v[i * 3] = o->m_vert[o->m_tri[i].m_v[0]];
        v[i * 3 + 1] = o->m_vert[o->m_tri[i].m_v[1]];
        v[i * 3 + 2] = o->m_vert[o->m_tri[i].m_v[2]];
        mat[i] = o->m_faceMat ? o->m_faceMat[i] : o->m_mat;
    }
    *n = o->m_nFace;
    return true;
}

// World space collision sphere of an object without faces.
// FUNCTION: LOGS 0x100c3300
int fs_world::GetColSphere(c_PHS_obj *o, s_sphere *s, c_COM_ColMat **mat)
{
    if (o->m_nFace)
        return 0;
    s->m_pos = ToWorldI(o->m_do->m_nod, o->m_sph.m_pos);
    s->m_r = o->m_sph.m_r;
    if (mat)
        *mat = o->m_mat;
    return 1;
}

// FUNCTION: LOGS 0x100c3820
bool fs_world::SetNetInfo(c_PHS_obj *o, s_PHS_netinfo *p)
{
    if (o->m_4 != p->m_rest) {
        if (o->m_4)
            Wake(o);
        else
            Stop(o);
    }
    SetRotX(o->m_do->m_nod, p->m_rot[0]);
    SetRotY(o->m_do->m_nod, p->m_rot[1]);
    SetRotZ(o->m_do->m_nod, p->m_rot[2]);
    SetPosX(o->m_do->m_nod, p->m_pos[0]);
    SetPosY(o->m_do->m_nod, p->m_pos[1]);
    SetPosZ(o->m_do->m_nod, p->m_pos[2]);
    if (!o->m_4) {
        o->m_90.x = p->m_vel[0];
        o->m_90.y = p->m_vel[1];
        o->m_90.z = p->m_vel[2];
        o->m_nForce = (int)p->m_nForce;
        int k = 0;
        for (int i = 0; i < o->m_nForce; i++) {
            o->m_forceVal[i] = p->m_force[k++];
            o->m_force[i].x = p->m_force[k++];
            o->m_force[i].y = p->m_force[k++];
            o->m_force[i].z = p->m_force[k++];
        }
    }
    Relist(o);
    UpdateFaces(o, true);
    return true;
}

// State between a (t = 0) and b (t = 1): place interpolated, motion from b. b is changed.
// FUNCTION: LOGS 0x100c3a20
bool fs_world::SetNetInfo2(c_PHS_obj *o, s_PHS_netinfo *a, s_PHS_netinfo *b, float t)
{
    if (o->m_4 != b->m_rest) {
        if (o->m_4)
            Wake(o);
        else
            Stop(o);
    }
    float *p = a->m_rot;
    float *q = b->m_rot;
    for (int j = 0; j < 6; j++)
        q[j] = (q[j] - p[j]) * t + p[j];
    SetRotX(o->m_do->m_nod, q[0]);
    SetRotY(o->m_do->m_nod, q[1]);
    SetRotZ(o->m_do->m_nod, q[2]);
    SetPosX(o->m_do->m_nod, q[3]);
    SetPosY(o->m_do->m_nod, q[4]);
    SetPosZ(o->m_do->m_nod, q[5]);
    if (!o->m_4) {
        o->m_90.x = q[6];
        o->m_90.y = q[7];
        o->m_90.z = q[8];
        o->m_nForce = (int)q[9];
        int k = 10;
        for (int i = 0; i < o->m_nForce; i++) {
            o->m_forceVal[i] = q[k++];
            o->m_force[i].x = q[k++];
            o->m_force[i].y = q[k++];
            o->m_force[i].z = q[k++];
        }
    }
    Relist(o);
    return true;
}

// FUNCTION: LOGS 0x100c3c50
bool fs_world::SetRest(c_PHS_obj *o, bool rest)
{
    bool *p = (bool *)&o->m_4;
    if (*p != rest) {
        if (*p)
            Wake(o);
        else
            Stop(o);
    }
    return *p;
}

// World space face i and its material.
// FUNCTION: LOGS 0x100c47b0
bool fs_world::GetColFace(c_PHS_obj *o, int i, s_PHS_colface *f, c_COM_ColMat **mat)
{
    if (i < 0 || i > o->m_nFace)
        return false;
    if (f) {
        f->m_v[0] = ToWorldC(o->m_do->m_nod, o->m_vert[o->m_tri[i].m_v[0]]);
        f->m_v[1] = ToWorldI(o->m_do->m_nod, o->m_vert[o->m_tri[i].m_v[1]]);
        f->m_v[2] = ToWorldI(o->m_do->m_nod, o->m_vert[o->m_tri[i].m_v[2]]);
        CalcPlane(f);
    }
    if (mat) {
        if (o->m_faceMat)
            *mat = o->m_faceMat[i];
        else
            *mat = o->m_mat;
    }
    return true;
}

// Same for the second face set.
// FUNCTION: LOGS 0x100c4af0
bool fs_world::GetColTri3(c_PHS_obj *o, int i, s_PHS_colface *f, c_COM_ColMat **mat)
{
    if (i < 0 || i > o->m_nTri3)
        return false;
    if (f) {
        f->m_v[0] = ToWorldC(o->m_do->m_nod, o->m_tri3[i].m_v[0]);
        f->m_v[1] = ToWorldI(o->m_do->m_nod, o->m_tri3[i].m_v[1]);
        f->m_v[2] = ToWorldI(o->m_do->m_nod, o->m_tri3[i].m_v[2]);
        CalcPlane(f);
    }
    if (mat) {
        if (o->m_tri3Mat)
            *mat = o->m_tri3Mat[i];
        else
            *mat = o->m_mat;
    }
    return true;
}

// Object space sphere i of the second sphere set.
// FUNCTION: LOGS 0x100c4e20
bool fs_world::GetColSph(c_PHS_obj *o, int i, s_sphere *s, c_COM_ColMat **mat)
{
    if (i < 0 || i > o->m_nSph)
        return false;
    if (s)
        *s = o->m_sphs[i];
    if (mat) {
        if (o->m_tri3Mat)
            *mat = o->m_tri3Mat[i];
        else
            *mat = o->m_mat;
    }
    return true;
}
