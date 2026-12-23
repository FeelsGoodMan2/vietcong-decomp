// logs.dll: physics engine, objects in a sphere or hit by a line, line against the faces and spheres of an object.
#include <float.h>
#include "log_phs.h"

float LOG_100d7c90(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e); // 0x100d7c90
float LOG_100d8170(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r); // 0x100d8170

extern c_LogNode *g_10f1d710[1000];

struct c_COM_ColMat {
    int _000[132];
    unsigned int m_210;         // +0x210
};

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

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline c_Vector3 Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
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

inline float DistSq(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 d = Sub(a, b);
    return d.Dot(d);
}

// NotRelated with from = 0
inline bool TreeNotRelated(fs_world *w, c_PHS_obj *o, c_PHS_obj *other)
{
    if (o && other) {
        while (o->m_parent)
            o = o->m_parent;
        if (o == other)
            return false;
        for (int i = 0; i < o->m_nChild; i++)
            if (!w->NotRelated(o->m_child[i], other, o))
                return false;
    }
    return true;
}

inline float Sqr(float a) { return a * a; }

// Bounding spheres of the objects without faces near a point, except those of the tree of o.
// FUNCTION: LOGS 0x100b4550
int fs_world::GetSpheresNear(c_PHS_obj *o, c_Vector3 *pos, float r, s_sphere *out, c_PHS_obj **objs)
{
    int k = 0;
    s_sphere s;
    s.m_pos = *pos;
    s.m_r = r;
    unsigned int i, n = ObjectsInSphere(&s, g_10f1d710, 1000, 0);
    for (i = 0; i < n; i++) {
        if (g_10f1d710[i]->m_phs->m_obj->m_nFace)
            continue;
        if (!TreeNotRelated(this, o, g_10f1d710[i]->m_phs->m_obj))
            continue;
        if ((o->m_flags & 1) && (g_10f1d710[i]->m_phs->m_obj->m_flags & 1))
            continue;
        out[k].m_pos = PHS_MulCoord(g_10f1d710[i]->m_phs->m_obj->m_centerAll, c_Matrix(g_10f1d710[i]->m_phs->m_obj->m_do->m_nod->RefMat()));
        out[k].m_r = g_10f1d710[i]->m_phs->m_obj->m_radiusAll;
        objs[k] = g_10f1d710[i]->m_phs->m_obj;
        k++;
    }
    return k;
}

// flags: 1 = only objects with a mass, 2 = only objects with flag 0x10
// STUB: LOGS 0x100ba070 fcomp st(1) instead of fcompp and registers of the sphere copy
int fs_world::CellInSphere(c_PHS_cell *cell, s_sphere *s, c_LogNode **out, unsigned int max, int flags)
{
    unsigned int n = 0;
    if (!cell || max <= 0)
        return 0;
    for (int i = 0; i < 8; i++) {
        n += CellInSphere(cell->Child(i), s, out + n, max - n, flags);
        if (n >= max)
            return n;
    }
    for (c_PHS_obj *o = cell->m_first; o; o = o->m_next) {
        if (flags & 2) {
            if (!(o->m_flags & 0x10))
                continue;
        } else if (!(o->m_mass > 0.0001f) && (flags & 1))
            continue;
        c_Matrix m = o->m_do->m_nod->GetMat();
        c_Vector3 c = PHS_MulCoordP(o->m_center, m);
        float r = s->m_r;
        if (r * r + (s->m_r + s->m_r + o->m_radius) * o->m_radius >= DistSq(c, s->m_pos)) {
            out[n++] = (c_LogNode *)o->m_do->m_4;
            if (n >= max)
                return n;
        }
    }
    return n;
}

// FUNCTION: LOGS 0x100bac40
int fs_world::CellHitLine(c_PHS_cell *c, c_Vector3 *p, c_Vector3 *d, c_LogNode **out, unsigned int max, int flags)
{
    unsigned int n = 0;
    if (!c || max <= 0)
        return 0;
    for (int i = 0; i < 8; i++) {
        n += CellHitLine(c->Child(i), p, d, out + n, max - n, flags);
        if (n >= max)
            return n;
    }
    for (c_PHS_obj *o = c->m_first; o; o = o->m_next) {
        if (flags & 2) {
            if (!(o->m_flags & 0x10))
                continue;
        } else if (!(o->m_mass > 0.0001f) && (flags & 1))
            continue;
        s_sphere s;
        c_Matrix m = o->m_do->m_nod->GetMat();
        s.m_pos = PHS_MulCoordP(o->m_center, m);
        s.m_r = o->m_radius;
        float t = LOG_100d8170(p, d, &s.m_pos, s.m_r);
        if (t >= 0.0f && t <= 1.0f) {
            out[n++] = (c_LogNode *)o->m_do->m_4;
            if (n >= max)
                return n;
        }
    }
    return n;
}

// Line p + d * t against the object space faces; flags 1 = without faces whose material has bit 4.
// FUNCTION: LOGS 0x100bb9d0
int fs_world::HitFaces(c_PHS_obj *o, c_Vector3 *p, c_Vector3 *d, int *idx, float *t, c_Vector3 *n, int flags)
{
    int k = -1;
    float best = FLT_MAX;
    for (int i = 0; i < o->m_nFace; i++) {
        if (flags == 1) {
            if (o->m_faceMat) {
                if (!(o->m_faceMat[i]->m_210 & 4))
                    goto test;
                continue;
            }
            if (o->m_mat->m_210 & 4)
                continue;
        }
    test:
        c_Vector3 v[3];
        v[0] = o->m_vert[o->m_tri[i].m_v[0]];
        v[1] = o->m_vert[o->m_tri[i].m_v[1]];
        v[2] = o->m_vert[o->m_tri[i].m_v[2]];
        c_Vector3 nn = Cross(Sub(v[2], v[0]), Sub(v[1], v[0]));
        float f = LOG_100d7c90(p, d, v, &nn, 0);
        if (f >= 0.0f && f < best) {
            best = f;
            if (f <= 1.0f) {
                k = i;
                *n = Neg(nn);
            }
        }
    }
    if (k != -1) {
        if (idx)
            *idx = k;
        if (t)
            *t = best;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x100bbbf0
int fs_world::HitTris(s_PHS_tri3 *tri, unsigned int num, c_Vector3 *p, c_Vector3 *d, int *idx, float *t, c_Vector3 *n)
{
    int k = -1;
    float best = FLT_MAX;
    for (unsigned int i = 0; i < num; i++) {
        c_Vector3 nn = Cross(Sub(tri[i].m_v[2], tri[i].m_v[0]), Sub(tri[i].m_v[1], tri[i].m_v[0]));
        float f = LOG_100d7c90(p, d, tri[i].m_v, &nn, 0);
        if (f >= 0.0f && f < best) {
            best = f;
            if (f <= 1.0f) {
                k = i;
                *n = Neg(nn);
            }
        }
    }
    if (k != -1) {
        if (idx)
            *idx = k;
        if (t)
            *t = best;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x100bbda0
int fs_world::HitSpheres(s_sphere *s, unsigned int num, c_Vector3 *p, c_Vector3 *d, float *t, c_Vector3 *n, int *idx)
{
    unsigned int i;
    int k;
    float best = FLT_MAX;
    for (i = 0, k = -1; i < num; i++) {
        float f = LOG_100d8170(p, d, &s[i].m_pos, s[i].m_r);
        if (f >= 0.0f && f < best) {
            best = f;
            k = i;
        }
    }
    if (k >= 0) {
        if (t)
            *t = best;
        if (idx)
            *idx = k;
        if (n)
            *n = Sub(s[k].m_pos, Add(*p, Mul(*d, best)));
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x100bbed0
void fs_world::GetSphereW(c_PHS_obj *o, s_sphere *s)
{
    s->m_pos = PHS_MulCoordP(o->m_center, o->m_do->m_nod->GetMat());
    s->m_r = o->m_radius;
}
