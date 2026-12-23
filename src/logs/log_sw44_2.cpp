// logs.dll: physics engine, kinetic state and place of an object, sphere tests, forces of an object tree.
#include <math.h>
#include "log_phs.h"

int LOG_100da690(c_Vector3 *tri, c_Vector3 *n, c_Vector3 *pos, float r, int c, int d); // 0x100da690
int LOG_100db1a0(c_Vector3 *pos, float r, c_Vector3 *pos2, float r2, int c, int d); // 0x100db1a0

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 AddR(const c_Vector3 &a, const c_Vector3 &b)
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

inline c_Vector3 Div(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x / f;
    r.y = a.y / f;
    r.z = a.z / f;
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

inline void Assign(c_Vector3 *a, c_Vector3 b) { *a = b; }
inline void GetRot(c_LogNode *n, float *x, float *y, float *z)
{
    *x = n->m_trs->m_rot.x;
    *y = n->m_trs->m_rot.y;
    *z = n->m_trs->m_rot.z;
}

inline c_Vector3 Vec(float x, float y, float z)
{
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

// inline copies of c_LogNode::SetRot, SetPos and c_LogNode::ToWorld
inline void SetRot(c_LogNode *n, float x, float y, float z)
{
    n->m_trs->m_rot.x = x;
    n->m_trs->m_rot.y = y;
    n->m_trs->m_rot.z = z;
    n->m_flags |= 4;
}

inline void SetPos(c_LogNode *n, float x, float y, float z)
{
    n->m_trs->m_pos.x = x;
    n->m_trs->m_pos.y = y;
    n->m_trs->m_pos.z = z;
    n->m_flags |= 4;
}

inline void AddTo(c_Vector3 *a, const c_Vector3 &b)
{
    a->x += b.x;
    a->y += b.y;
    a->z += b.z;
}
inline void GetMat(c_LogNode *n, c_Matrix *m) { *m = n->M_100087b0(); }
inline float GetScaleX(c_LogNode *n) { return n->m_trs->m_scale.x; }
inline float GetScaleY(c_LogNode *n) { return n->m_trs->m_scale.y; }
inline float GetScaleZ(c_LogNode *n) { return n->m_trs->m_scale.z; }
inline float GetRotX(c_LogNode *n) { return n->m_trs->m_rot.x; }
inline float GetRotY(c_LogNode *n) { return n->m_trs->m_rot.y; }
inline float GetRotZ(c_LogNode *n) { return n->m_trs->m_rot.z; }
inline float GetPosX(c_LogNode *n) { return n->m_trs->m_pos.x; }
inline float GetPosY(c_LogNode *n) { return n->m_trs->m_pos.y; }
inline float GetPosZ(c_LogNode *n) { return n->m_trs->m_pos.z; }

inline c_Vector3 ToWorldV(c_Vector3 v, c_LogNode *n)
{
    n->M_100087b0();
    return LOG_10005de0(v, &n->m_mat);
}

inline c_Vector3 ToWorld(c_LogNode *n, c_Vector3 v)
{
    n->M_100087b0();
    return LOG_10005de0(v, &n->m_mat);
}

inline c_Vector3 GetPosW(c_LogNode *n)
{
    n->M_100087b0();
    return LOG_10010810(&n->m_mat);
}

// inline copy of c_Matrix::Mul
inline c_Matrix &MatMul(c_Matrix *a, const c_Matrix &b)
{
    c_Matrix r;
    int i, j, k;
    memset(&r, 0, sizeof(r));
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            for (k = 0; k < 4; k++)
                r.m[i * 4 + j] += b.m[k * 4 + j] * a->m[i * 4 + k];
    return *a = r;
}

// same as PHS_MulCoord, other order of the terms
inline c_Vector3 MulVP(const c_Vector3 &v, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

// Sphere against the bounding sphere (object without faces) or the faces of an object.
// FUNCTION: LOGS 0x100bcb40
bool fs_world::SphereHitsFaces(c_PHS_obj *o, s_sphere *s, float r)
{
    if (!o->m_nFace) {
        c_Vector3 c = PHS_MulCoordP(o->m_centerAll, o->m_do->m_nod->GetMat());
        return LOG_100db1a0(&c, o->m_radiusAll, &s->m_pos, r, 0, 0) ? true : false;
    }
    for (int i = 0; i < o->m_nFace; i++)
        if (LOG_100da690(o->m_face[i].m_v, &o->m_face[i].m_n, &s->m_pos, r, 0, 0))
            return true;
    return false;
}

// Is the centre of the sphere inside the object space box widened by r?
// FUNCTION: LOGS 0x100bcdd0
bool fs_world::SphereInBox(c_PHS_obj *o, s_sphere *s, float r)
{
    c_Vector3 v = PHS_MulCoord(s->m_pos, PHS_Inverse(o->m_do->m_nod->RefMat()));
    int a0 = o->m_nVert, a0b = a0; int a1 = o->m_nVert, a1b = a1; int a2 = o->m_nVert, a2b = a2; int a3 = o->m_nVert, a3b = a3;
    float rx = r / GetScaleX(o->m_do->m_nod);
    float ry = r / GetScaleY(o->m_do->m_nod);
    float rz = r / GetScaleZ(o->m_do->m_nod);
    int b0 = o->m_nVert, b0b = b0; int b1 = o->m_nVert, b1b = b1; int b2 = o->m_nVert, b2b = b2; int b3 = o->m_nVert, b3b = b3;
    if (o->m_max.x + rx > v.x && v.x > o->m_min.x - rx && o->m_max.y + ry > v.y && o->m_min.y - ry < v.y && o->m_max.z + rz > v.z
        && o->m_min.z - rz < v.z)
        return true;
    return false;
}

// Sets the velocity and force point i (world space, relative to the centre) of an object and its children; from = 0 starts at the root.
// If there is no force point i one is added; clear removes the old ones first.
// FUNCTION: LOGS 0x100bdbf0
void fs_world::SetForceTree(c_PHS_obj *o, c_Vector3 *vel, c_Vector3 *p, float f, int i, bool clear, c_PHS_obj *from)
{
    if (!o)
        return;
    if (!from)
        while (o->m_parent)
            o = o->m_parent;
    o->m_90 = *vel;
    if (clear)
        o->m_nForce = 0;
    if (i >= 0 && o->m_nForce) {
        if (f > 0.0f) {
            c_Vector3 t = *p;
            if (i < o->m_nForce) {
                const c_Matrix &m = o->m_do->m_nod->GetMatC();
                c_Matrix inv;
                inv = PHS_Inverse(m);
                c_Vector3 v = LOG_10012a70(AddR(t, LOG_10012a70(o->m_centerAll, m)), inv);
                c_Vector3 d = LOG_10012a70(v, m).Sub(LOG_10012a70(o->m_centerAll, m));
                o->m_force[i] = v;
                o->m_forceVal[i] = f;
            }
        }
    } else if (f > 0.0f) {
        o->AddForceW(*p, f);
    }
    for (int j = 0; j < o->m_nChild; j++)
        SetForceTree(o->m_child[j], vel, p, f, i, clear, o);
}

// Momentum dir * f at the world position pos: changes the velocity and force point 0. Wakes the object.
// FUNCTION: LOGS 0x100c1660
void fs_world::AddMomentum(c_PHS_obj *o, c_Vector3 *dir, c_Vector3 *pos, float f)
{
    if (o->m_4 == 1)
        Wake(o);
    if (o->m_massAll < 1e-6f)
        return;
    if (o->m_3b4 == 1 && (*(float *)&o->m_39c < 100.0f || o->m_398 * 0.25f > o->m_3a0))
        return;
    c_Vector3 r;
    AddTo(&o->m_90, Div(Mul(*dir, f), o->m_massAll));
    c_Matrix m = o->m_do->m_nod->RefMatC();
    c_Vector3 c = PHS_MulCoordP(o->m_centerAll, m);
    c_Vector3 arm = Sub(*pos, c);
    c_Vector3 t;
    if (o->m_nForce && o->m_forceVal[0] != 0.0f) {
        r = Sub(LOG_10012a70(o->m_force[0], m), c);
        float l = r.x * r.x + r.y * r.y + r.z * r.z;
        if (l > 1e-6f) {
            r.Scale(o->m_forceVal[0] / (float)sqrt(l));
        } else {
            r.x = r.y = r.z = 0;
        }
    } else {
        r.x = r.y = r.z = 0;
    }
    t = LOG_10029940(dir->Cross(arm), f);
    if (o->m_8c > 1e-6f) {
        double k = o->m_8c;
        r.Inc(t.Div((float)k));
    }
    o->m_nForce = 1;
    o->SetForceW(r, r.Length(), 0);
}

// Centre, mass, velocity, force points (value and offset from the centre in world space) and M_100cc570 of an object.
// FUNCTION: LOGS 0x100c2a20
void fs_world::GetKinetics(c_PHS_obj *o, c_Vector3 *pos, float *mass, c_Vector3 *vel, int *num, float *f, c_Vector3 *p, c_Vector3 *acc)
{
    *pos = PHS_MulCoordP(o->m_centerAll, o->m_do->m_nod->GetMatC());
    *mass = o->m_massAll;
    *vel = o->m_90;
    *num = o->m_nForce;
    c_Vector3 c = PHS_MulCoordP(o->m_centerAll, o->m_do->m_nod->M_100087b0());
    for (int i = 0; i < o->m_nForce; i++) {
        int a0 = o->m_nVert;
        int a0b = a0;
        f[i] = o->m_forceVal[i];
        p[i] = LOG_10012a70(o->m_force[i], o->m_do->m_nod->M_100087b0()).Sub(c);
    }
    c_Vector3 t;
    Assign(acc, M_100cc570(o, &t));
}

// The position is not used.
// STUB: LOGS 0x100c2dd0 fld order in the first point * matrix sum (6 bytes)
void fs_world::SetKinetics(c_PHS_obj *o, c_Vector3 *pos, float mass, c_Vector3 *vel, int num, float *f, c_Vector3 *p)
{
    c_Vector3 c;
    float ms, r;
    o->m_mass = mass;
    o->GetSphere(&c, &ms, &r, -1);
    o->SetSphere(&c, ms, r, 0);
    o->m_90 = *vel;
    o->m_nForce = num;
    const c_Matrix &m = o->m_do->m_nod->GetMat();
    c_Matrix inv;
    inv = PHS_Inverse(m);
    for (int i = 0; i < o->m_nForce; i++) {
        int a0 = o->m_nVert, a0b = a0, a1 = o->m_nVert, a1b = a1, a2 = o->m_nVert, a2b = a2;
        o->m_forceVal[i] = f[i];
        o->m_force[i] = LOG_10012a70(MulVP(o->m_centerAll, m).Add(p[i]), inv);
    }
}

// FUNCTION: LOGS 0x100c3420
bool fs_world::GetNetInfo(c_PHS_obj *o, s_PHS_netinfo *p, ulong *size)
{
    ulong n = o->m_nForce * 16 + 0x25;
    if (*size < n) {
        *size = n;
        return false;
    }
    p->m_rest = o->m_4;
    if (o->m_6) {
        p->m_rot[0] = GetRotX(o->m_do->m_nod);
        p->m_rot[1] = GetRotY(o->m_do->m_nod);
        p->m_rot[2] = GetRotZ(o->m_do->m_nod);
        p->m_pos[0] = GetPosX(o->m_do->m_nod);
        p->m_pos[1] = GetPosY(o->m_do->m_nod);
        p->m_pos[2] = GetPosZ(o->m_do->m_nod);
    } else {
        c_Matrix m;
    GetMat(o->m_do->m_nod, &m);
        if (o->m_do->m_nod->m_parent)
            MatMul(&m, PHS_Inverse(o->m_do->m_nod->m_parent->RefMat()));
        float x, y, z, rx, ry, rz, sx, sy, sz;
        LOG_1000f570(&m, &rx, &ry, &rz, &sx, &sy, &sz, &x, &y, &z);
        p->m_rot[0] = rx;
        p->m_rot[1] = ry;
        p->m_rot[2] = rz;
        p->m_pos[0] = x;
        p->m_pos[1] = y;
        p->m_pos[2] = z;
    }
    if (!o->m_4) {
        p->m_vel[0] = o->m_90.x;
        p->m_vel[1] = o->m_90.y;
        p->m_vel[2] = o->m_90.z;
        p->m_nForce = (float)o->m_nForce;
        int k = 0;
        for (int i = 0; i < o->m_nForce; i++) {
            p->m_force[k++] = o->m_forceVal[i];
            p->m_force[k++] = o->m_force[i].x;
            p->m_force[k++] = o->m_force[i].y;
            p->m_force[k++] = o->m_force[i].z;
        }
    }
    *size = n;
    return true;
}

// Place of an object relative to its parent node: a, or between a (t = 0) and b (t = 1), the rotation through two axes.
// FUNCTION: LOGS 0x100c3d90
void fs_world::SetStatic(c_PHS_obj *o, s_PHS_static *a, s_PHS_static *b, float t)
{
    if (b) {
        c_Vector3 c, ax, ay, az, bx, by, bz;
        SetRot(o->m_do->m_nod, a->m_rot.x, a->m_rot.y, a->m_rot.z);
        SetPos(o->m_do->m_nod, a->m_pos.x, a->m_pos.y, a->m_pos.z);
        ax = Vec(1.0f, 0, 0);
        ay = Vec(0, 1.0f, 0);
        az = Vec(0, 0, 1.0f);
        c = GetPosW(o->m_do->m_nod);
        ax = Sub(ToWorld(o->m_do->m_nod, ax), c);
        ay = Sub(ToWorld(o->m_do->m_nod, ay), c);
        c_Vector3 a3 = Sub(ToWorld(o->m_do->m_nod, az), c); // not used
        SetRot(o->m_do->m_nod, b->m_rot.x, b->m_rot.y, b->m_rot.z);
        SetPos(o->m_do->m_nod, b->m_pos.x, b->m_pos.y, b->m_pos.z);
        bx = Vec(1.0f, 0, 0);
        by = Vec(0, 1.0f, 0);
        bz = Vec(0, 0, 1.0f);
        c = GetPosW(o->m_do->m_nod);
        bx = Sub(ToWorld(o->m_do->m_nod, bx), c);
        by = Sub(ToWorld(o->m_do->m_nod, by), c);
        ToWorldV(bz, o->m_do->m_nod); // not used
        c_Vector3 x = Add(Mul(Sub(bx, ax), t), ax);
        c_Vector3 y = Add(Mul(Sub(by, ay), t), ay);
        c_Vector3 z = Cross(x, y);
        y = Cross(z, x);
        x.Normalize();
        y.Normalize();
        z.Normalize();
        c_Matrix m;
        m.m[0] = x.x;
        m.m[1] = x.y;
        m.m[2] = x.z;
        m.m[3] = 0;
        m.m[4] = y.x;
        m.m[5] = y.y;
        m.m[6] = y.z;
        m.m[7] = 0;
        m.m[8] = z.x;
        m.m[9] = z.y;
        m.m[10] = z.z;
        m.m[11] = 0;
        m.m[12] = 0;
        m.m[13] = 0;
        m.m[14] = 0;
        m.m[15] = 1.0f;
        float rx, ry, rz, sx, sy, sz, px, py, pz;
        LOG_1000f570(&m, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
        o->m_do->m_nod->SetRot(rx, ry, rz);
        o->m_do->m_nod->SetPos((b->m_pos.x - a->m_pos.x) * t + a->m_pos.x, (b->m_pos.y - a->m_pos.y) * t + a->m_pos.y,
                               (b->m_pos.z - a->m_pos.z) * t + a->m_pos.z);
    } else {
        o->m_do->m_nod->SetRot(a->m_rot.x, a->m_rot.y, a->m_rot.z);
        o->m_do->m_nod->SetPos(a->m_pos.x, a->m_pos.y, a->m_pos.z);
    }
}

// FUNCTION: LOGS 0x100c44c0
void fs_world::GetStatic(c_PHS_obj *o, s_PHS_static *s)
{
    if (o->m_6) {
        c_Vector3 r;
        GetRot(o->m_do->m_nod, &r.x, &r.y, &r.z);
        s->m_rot = r;
        s->m_pos = o->m_do->m_nod->m_trs->m_pos;
        return;
    }
    c_Matrix m;
    GetMat(o->m_do->m_nod, &m);
    if (o->m_do->m_nod->m_parent) {
        m.Mul(PHS_Inverse(o->m_do->m_nod->m_parent->RefMat()));
    }
    float sx, sy, sz;
    LOG_1000f570(&m, &s->m_rot.x, &s->m_rot.y, &s->m_rot.z, &sx, &sy, &sz, &s->m_pos.x, &s->m_pos.y, &s->m_pos.z);
}
