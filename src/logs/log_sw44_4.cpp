// logs.dll: physics engine, line against the box of an object, test whether an object comes to rest.
#include <float.h>
#include <math.h>
#include "log_phs.h"

float LOG_100d7c90(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e); // 0x100d7c90
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470
float COL_ColMat_GetPhsFriction(unsigned long m); // 0x10040130

extern float g_1017cad0;        // friction of the last rest test

__forceinline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 SubR(const c_Vector3 &a, const c_Vector3 &b)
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

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Len(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }

inline void Normalize(c_Vector3 *a)
{
    float l = Len(*a);
    if (l > 0.0f) {
        l = 1.0f / l;
        a->x *= l;
        a->y *= l;
        a->z *= l;
    }
}

inline void PHS_MulTo(c_Vector3 *r, const c_Vector3 *v, const c_Matrix *m)
{
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    r->x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r->y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r->z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
}

inline float F(float a) { return a; }

// a strictly inside of lo..hi
inline bool Inside(const c_Vector3 &a, const c_Vector3 &lo, const c_Vector3 &hi)
{
    return a.x < hi.x && a.x > lo.x && a.y < hi.y && a.y > lo.y && a.z < hi.z && a.z > lo.z;
}

// rotation (euler angles), scale and position as a matrix, inline copy of LOG_10006b60
__forceinline void PHS_Euler(float *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m[0] = cz * cy * sx;
    m[1] = -nz * cy * sx;
    m[2] = ny * sx;
    m[3] = 0;
    m[4] = (ny * nx * cz + nz * cx) * sy;
    float t = nz * ny;
    m[5] = cz * cx * sy - nx * sy * t;
    m[6] = -nx * cy * sy;
    m[7] = 0;
    m[8] = nz * nx * sz - ny * cz * cx * sz;
    m[9] = (cx * t + nx * cz) * sz;
    m[10] = cy * cx * sz;
    m[11] = 0;
    m[12] = px;
    m[13] = py;
    m[14] = pz;
    m[15] = 1.0f;
}

// c_LogNode::GetMat with the matrix of a node that has a parent built inline
__forceinline c_Matrix GetMatE(c_LogNode *n)
{
    if (!(n->m_flags & 2) && ((n->m_flags & 4) || (n->m_parent && n->m_parent->M_10008790()))) {
        for (unsigned int i = 0; i < n->m_num; i++)
            *n->m_childFlags[i] |= 4;
        n->m_flags &= ~4;
        if (n->m_parent) {
            c_Matrix t;
            if (n->m_trs) {
                PHS_Euler(t.m, n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z);
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), t);
            } else {
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), *n->m_local);
            }
        } else {
            if (n->m_trs)
                LOG_10006b60(&n->m_mat, n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z);
            else
                n->m_mat = *n->m_local;
        }
    }
    return n->m_mat;
}

// inverse with the back substitution (LOG_100250a0) inline
__forceinline void PHS_BackSubst(float *a, int *idx, float *b)
{
    int i, j, ii = -1;
    float sum;
    for (i = 0; i < 4; i++) {
        int ip = idx[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0) {
            for (j = ii; j <= i - 1; j++)
                sum -= a[i * 4 + j] * b[j];
        } else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++)
            sum -= a[i * 4 + j] * b[j];
        b[i] = sum / a[i * 4 + i];
    }
}

__forceinline c_Matrix PHS_InverseI(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        PHS_BackSubst(m.m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

// Line a..b (world space) against the box of o widened by r.
// STUB: LOGS 0x100bd0f0 stack slots of three locals and scheduling in the inlined Euler matrix
bool fs_world::LineHitsBox(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, float r)
{
    c_Vector3 hi = o->m_max;
    c_Vector3 lo = o->m_min;
    if (r != 0.0f) {
        float ex = r / F(o->m_do->m_nod->m_trs->m_scale.x);
        float ey = r / F(o->m_do->m_nod->m_trs->m_scale.y);
        float ez = r / F(o->m_do->m_nod->m_trs->m_scale.z);
        lo.x -= ex;
        lo.y -= ey;
        lo.z -= ez;
        hi.x += ex;
        hi.y += ey;
        hi.z += ez;
    }
    c_Matrix inv;
    inv = PHS_InverseI(GetMatE(o->m_do->m_nod));
    c_Vector3 p, q, d;
    PHS_MulTo(&p, a, &inv);
    PHS_MulTo(&q, b, &inv);
    d = SubR(q, p);
    float t, u;
    if (Inside(p, lo, hi))
        return true;
    if (Inside(q, lo, hi))
        return true;
    if (p.x > hi.x && q.x > hi.x)
        return false;
    if (p.x < lo.x && q.x < lo.x)
        return false;
    if (p.y > hi.y && q.y > hi.y)
        return false;
    if (p.y < lo.y && q.y < lo.y)
        return false;
    if (p.z > hi.z && q.z > hi.z)
        return false;
    if (p.z < lo.z && q.z < lo.z)
        return false;
    if (d.x < -1e-6f || d.x > 1e-6f) {
        if (p.x > hi.x || q.x > hi.x) {
            t = (hi.x - p.x) / d.x;
            u = d.y * t + p.y;
            if (u <= hi.y && u >= lo.y) {
                u = d.z * t + p.z;
                if (u <= hi.z && u >= lo.z)
                    return true;
            }
        }
        if (p.x < lo.x || q.x < lo.x) {
            t = (lo.x - p.x) / d.x;
            u = d.y * t + p.y;
            if (u <= hi.y && u >= lo.y) {
                u = d.z * t + p.z;
                if (u <= hi.z && u >= lo.z)
                    return true;
            }
        }
    }
    if (d.y < -1e-6f || d.y > 1e-6f) {
        if (p.y > hi.y || q.y > hi.y) {
            t = (hi.y - p.y) / d.y;
            u = d.x * t + p.x;
            if (u <= hi.x && u >= lo.x) {
                u = d.z * t + p.z;
                if (u <= hi.z && u >= lo.z)
                    return true;
            }
        }
        if (p.y < lo.y || q.y < lo.y) {
            t = (lo.y - p.y) / d.y;
            u = d.x * t + p.x;
            if (u <= hi.x && u >= lo.x) {
                u = d.z * t + p.z;
                if (u <= hi.z && u >= lo.z)
                    return true;
            }
        }
    }
    if (d.z < -1e-6f || d.z > 1e-6f) {
        if (p.z > hi.z || q.z > hi.z) {
            t = (hi.z - p.z) / d.z;
            u = d.x * t + p.x;
            if (u <= hi.x && u >= lo.x) {
                u = d.y * t + p.y;
                if (u <= hi.y && u >= lo.y)
                    return true;
            }
        }
        if (p.z < lo.z || q.z < lo.z) {
            t = (lo.z - p.z) / d.z;
            u = d.x * t + p.x;
            if (u <= hi.x && u >= lo.x) {
                u = d.y * t + p.y;
                if (u <= hi.y && u >= lo.y)
                    return true;
            }
        }
    }
    return false;
}

inline c_Vector3 MulK(float f, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

// point times matrix, variant of PHS_MulCoord with another term order
inline c_Vector3 MulPP(const c_Vector3 &vv, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    const c_Vector3 *v = &vv;
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r.y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r.z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
    return r;
}

// gravity vector of fs_world
#define GRAV (*(c_Vector3 *)&m_30)

// clears rest if the corner at c of the triangle a, b, c is flat (cosine above 0.999, either direction)
#define PHS_FLAT(a, b, c) \
    { \
        c_Vector3 u = Sub(a, c); \
        c_Vector3 w = Sub(b, c); \
        f = Len(u) * Len(w); \
        if (f > 1e-6f) \
            if ((float)fabs(Dot(u, w) / f) > 0.999f) \
                rest = false; \
    }

// contact points of c_PHS_obj (at most 3, m_234 is their number) and their distances from the centre
#define PT(o) ((o)->m_204)
#define DIST(o) ((o)->m_228)

// Contact at p with normal n: applies friction to the speed and decides whether the object comes to rest there.
// An object with faces needs three contact points (collected over several calls) with the centre above them.
// STUB: LOGS 0x100c1b60 x87 order of the lengths in two corner tests, one jump, one point * matrix sum
bool fs_world::RestTest(c_PHS_obj *o, c_Vector3 p, c_Vector3 n, float dt, ulong *mats, int soft)
{
    if (dt < 0.03333f)
        dt = 0.03333f;
    float nn = Dot(n, n);
    if (nn < 1e-6f)
        return false;
    if (!o)
        return false;
    bool still = false;
    bool rest = false;
    float f = 0.8f;            // friction, later a length or a time
    if (mats)
        f = COL_ColMat_GetPhsFriction(mats[1]) + COL_ColMat_GetPhsFriction(mats[0]);
    g_1017cad0 = f;
    if (soft)
        f *= 1.0f / 3;
    c_Vector3 gn = MulK(Dot(GRAV, n) / nn, n);
    c_Vector3 vn = MulK(Dot(o->m_90, n) / nn, n);
    c_Vector3 vt = SubR(o->m_90, vn);
    float l = Len(vt);
    float l2 = l - Len(gn) / Len(GRAV) * f * dt;
    if (l2 < 0.0f) {
        o->m_90 = vn;
        still = true;
    } else if (l > 1e-6f) {
        float k = l2 / l;
        o->m_90 = Add(Mul(vt, k), vn);
        if (k < 0.05f)
            still = true;
    }
    if (o->m_nFace > 0) {
        c_Vector3 c = MulPP(o->m_centerAll, o->m_do->m_nod->GetMatC());
        int i, j;
        if (o->m_234 == 3)
            DIST(o)[0] = FLT_MAX;
        for (i = 0; i < o->m_234; i++) {
            if (fabs(Len(Sub(PT(o)[i], c)) - DIST(o)[i]) > 0.005f) {
                for (j = i + 1; j < o->m_234; j++) {
                    PT(o)[j - 1] = PT(o)[j];
                    DIST(o)[j - 1] = DIST(o)[j];
                }
                o->m_234--;
                i--;
            }
        }
        if (o->m_234 < 3) {
            PT(o)[o->m_234] = p;
            DIST(o)[o->m_234] = Len(Sub(p, c));
            for (i = 0; i < o->m_234; i++)
                if (Len(Sub(PT(o)[i], PT(o)[o->m_234])) < 0.001f)
                    break;
            if (i == o->m_234)
                o->m_234++;
        }
        if (o->m_234 == 3) {
            c_Vector3 fn = Cross(Sub(PT(o)[2], PT(o)[0]), Sub(PT(o)[1], PT(o)[0]));
            Normalize(&fn);
            rest = true;
            PHS_FLAT(PT(o)[2], PT(o)[1], PT(o)[0])
            PHS_FLAT(PT(o)[0], PT(o)[2], PT(o)[1])
            PHS_FLAT(PT(o)[0], PT(o)[1], PT(o)[2])
            if (rest) {
                // centre of the contact triangle, seen from c in the plane of the triangle
                c_Vector3 e = Sub(Mul(Add(Add(PT(o)[0], PT(o)[1]), PT(o)[2]), 1.0f / 3), c);
                e = Sub(e, Mul(fn, Dot(e, fn)));
                float el = e.Length();
                float r = o->m_radiusAll * 0.01f;
                if (r < 0.01f)
                    r = 0.01f;
                if (el > r) {
                    e.Scale(r / el);
                    c_Vector3 s = c.Add(e);
                    c_Vector3 gd = LOG_1002e470(o->m_radiusAll / GRAV.Length(), GRAV);
                    float t = LOG_100d7c90(&s, &gd, PT(o), &fn, 0);
                    if (t >= 0.0f && t <= 1.0f && still == true)
                        rest = true;
                    else
                        rest = false;
                } else
                    rest = true;
            }
        } else
            rest = false;
    } else {
        f = dt;
        float gl = GRAV.Length();
        float vd = o->m_90.Dot(GRAV.Div(gl));
        float q = vd * vd + gl * 0.002f;
        if (q >= 0.0f) {
            // time until the object is 0.001 below its place
            q = (float)sqrt(q);
            float t1 = (q - vd) / gl;
            float t2 = (-vd - q) / gl;
            if (t1 < 0.0f)
                t1 = FLT_MAX;
            if (t2 < 0.0f)
                t2 = FLT_MAX;
            f = t1 < t2 ? t1 : t2;
            if (f > 0.05f)
                f = 0.05f;
            if (f < dt)
                f = dt;
        }
        c_Vector3 e = LOG_10029940(o->m_90, f).Add(LOG_10029940(GRAV, f * f * 0.5f));
        if (still == true && e.Dot(GRAV) >= 0.0f)
            rest = true;
    }
    if (o->m_nWheel <= 0 && rest == true)
        Stop(o);
    return *(bool *)&o->m_4;
}
