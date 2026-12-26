// logs.dll: physics engine: objects of a cell in a box or sphere, bounds of a moved box, sound info, sphere against sphere.
#include "log_phs.h"
#include <float.h>

struct s_NOD;
bool LOG_100dcae0(c_Vector3 *min1, c_Vector3 *max1, c_Vector3 *min2, c_Vector3 *max2); // 0x100dcae0
bool LOG_100d8040(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r, float *t0, float *t1); // 0x100d8040

class c_PHS_engine : public fs_world {
public:
    ulong M_100d4820(c_PHS_cell *c, c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f); // 0x100d4820
    int M_100d5990(c_PHS_cell *c, s_sphere *s, float r); // 0x100d5990
    void M_100d6740(c_PHS_obj *o, ulong i, c_Vector3 *v, float *a, float *b); // 0x100d6740
    int M_100d66a0(c_PHS_obj *o, c_PHS_cell *c); // 0x100d66a0
};

static inline c_Vector3 SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: LOGS 0x100d4820 x87 sum order in point*matrix, registers
ulong c_PHS_engine::M_100d4820(c_PHS_cell *c, c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f)
{
    if (c && n > 0) {
        ulong num = 0;
        for (int i = 0; i < 8; i++) {
            num += M_100d4820(c->Child(i), a, b, out + num, n - num, f);
            if (num >= n)
                return num;
        }
        for (c_PHS_obj *o = c->m_first; o; o = o->m_next) {
            c_Matrix m = o->m_do->m_nod->GetMat();
            c_Vector3 p = PHS_MulCoord(o->m_centerAll, m);
            c_Vector3 mn, mx;
            mn.x = p.x - o->m_radiusAll;
            mn.y = p.y - o->m_radiusAll;
            mn.z = p.z - o->m_radiusAll;
            mx.x = p.x + o->m_radiusAll;
            mx.y = p.y + o->m_radiusAll;
            mx.z = p.z + o->m_radiusAll;
            if (f & 4) {
                if (o->m_mass > 0.0001f)
                    continue;
            } else if (f & 2) {
                if (!(o->m_flags & 0x10))
                    continue;
            } else {
                if (!(o->m_mass > 0.0001f) && (f & 1))
                    continue;
            }
            if (LOG_100dcae0(a, b, &mn, &mx) == true) {
                out[num] = (s_NOD *)o->m_do->m_4;
                num++;
                if (num >= n)
                    return num;
            }
        }
        return num;
    }
    return 0;
}

// STUB: LOGS 0x100d4be0 x87 sum order in point*matrix, order of the corner stores
void LOG_100d4be0(c_Vector3 *a, c_Vector3 *b, c_Matrix *m, c_Vector3 *mn, c_Vector3 *mx)
{
    c_Vector3 v[8], t[8];
    v[0] = *a;
    v[1].x = b->x; v[1].y = a->y; v[1].z = a->z;
    v[2].x = b->x; v[2].y = b->y; v[2].z = a->z;
    v[3].x = a->x; v[3].y = b->y; v[3].z = a->z;
    v[4].x = a->x; v[4].y = a->y; v[4].z = b->z;
    v[5].x = b->x; v[5].y = a->y; v[5].z = b->z;
    v[6].x = b->x; v[6].y = b->y; v[6].z = b->z;
    v[7].x = a->x; v[7].y = b->y; v[7].z = b->z;
    int i;
    // the last corner is not transformed
    for (i = 0; i < 7; i++)
    {
        c_Vector3 q = PHS_MulCoordP(v[i], *m);
        t[i] = q;
    }
    *mn = t[0];
    *mx = t[0];
    for (i = 1; i < 7; i++) {
        if (t[i].x < mn->x)
            mn->x = t[i].x;
        if (t[i].y < mn->y)
            mn->y = t[i].y;
        if (t[i].z < mn->z)
            mn->z = t[i].z;
        if (t[i].x > mx->x)
            mx->x = t[i].x;
        if (t[i].y > mx->y)
            mx->y = t[i].y;
        if (t[i].z > mx->z)
            mx->z = t[i].z;
    }
}

// STUB: LOGS 0x100d5990 x87 sum order in point*matrix, registers
int c_PHS_engine::M_100d5990(c_PHS_cell *c, s_sphere *s, float r)
{
    if (c) {
        for (int i = 0; i < 8; i++)
            if (M_100d5990(c->Child(i), s, r))
                return 1;
        for (c_PHS_obj *o = c->m_first; o; o = o->m_next) {
            if (o->m_flags & 1)
                continue;
            if (o->m_5)
                continue;
            if (!(o->m_mass < 0.00001f))
                continue;
            c_Matrix m = o->m_do->m_nod->GetMat();
            c_Vector3 p = PHS_MulCoord(o->m_center, m);
            c_Vector3 d = SubV(p, s->m_pos);
            if (r * r + (r + r + o->m_radius) * o->m_radius < d.Dot(d))
                continue;
            if (SphereHitsFaces(o, s, r) == true)
                return 1;
        }
    }
    return 0;
}

// STUB: LOGS 0x100d62b0 x87 sum order in point*matrix, registers
int fs_world::M_100d62b0(c_PHS_cell *c, s_sphere *s)
{
    if (c) {
        for (int i = 0; i < 8; i++)
            if (M_100d62b0(c->Child(i), s) == 1)
                return 1;
        for (c_PHS_obj *o = c->m_first; o; o = o->m_next) {
            if (o->m_flags & 1)
                continue;
            if (o->m_5 && o->m_mass > 0.0001f)
                continue;
            c_Matrix m = o->m_do->m_nod->GetMat();
            c_Vector3 p = PHS_MulCoord(o->m_center, m);
            s_sphere sp = *s;
            c_Vector3 d = SubV(p, sp.m_pos);
            if (!(sp.m_r * sp.m_r + (s->m_r + s->m_r + o->m_radius) * o->m_radius < d.Dot(d)))
                return 1;
        }
    }
    return 0;
}

static inline int LOG_InCell(c_PHS_engine *e, c_PHS_obj *o, c_PHS_cell *c)
{
    for (c_PHS_obj *p = c->m_first; p; p = p->m_next)
        if (p == o)
            return 1;
    for (int i = 0; i < 8; i++) {
        c_PHS_cell *s = c->Child(i);
        if (s && e->M_100d66a0(o, s))
            return 1;
    }
    return 0;
}

static inline int LOG_InWorld(c_PHS_engine *e, c_PHS_obj *o)
{
    for (c_PHS_obj *p = e->m_all; p; p = p->m_allNext)
        if (p == o)
            return 1;
    c_PHS_cell *c = e->m_root;
    if (c && LOG_InCell(e, o, c))
        return 1;
    return 0;
}

// one of the five sound records of an object, from +0x2c4
struct s_PHS_sndinfo {
    ulong m_id;                 // +0x00
    c_Vector3 m_pos;            // +0x04
    int m_a, m_b;               // +0x10  really floats
    int _18[2];
};

// STUB: LOGS 0x100d6740 layout of the inlined search
void c_PHS_engine::M_100d6740(c_PHS_obj *o, ulong i, c_Vector3 *v, float *a, float *b)
{
    if (!o || !LOG_InWorld(this, o)) {
        if (v) {
            v->x = 1e20f;
            v->y = 1e20f;
            v->z = 1e20f;
        }
        if (a)
            *a = 0;
        if (b)
            *b = 0;
        return;
    }
    {
        s_PHS_sndinfo *q = (s_PHS_sndinfo *)((char *)o + 0x2c4);
        if (q[3].m_id == i) {
            if (v)
                *v = q[3].m_pos;
            if (a)
                *(int *)a = q[3].m_a;
            if (b)
                *(int *)b = q[3].m_b;
        } else if (q[0].m_id == i) {
            if (v)
                *v = q[0].m_pos;
            if (a)
                *(int *)a = q[0].m_a;
            if (b)
                *(int *)b = q[0].m_b;
        } else if (q[1].m_id == i) {
            if (v)
                *v = q[1].m_pos;
            if (a)
                *(int *)a = q[1].m_a;
            if (b)
                *(int *)b = q[1].m_b;
        } else if (q[2].m_id == i) {
            if (v)
                *v = q[2].m_pos;
            if (a)
                *(int *)a = q[2].m_a;
            if (b)
                *(int *)b = q[2].m_b;
        } else if (q[4].m_id == i) {
            if (v)
                *v = q[4].m_pos;
            if (a)
                *(int *)a = q[4].m_a;
            if (b)
                *(int *)b = q[4].m_b;
        } else {
            if (v)
                {
                    v->x = 1e20f;
                    v->y = 1e20f;
                    v->z = 1e20f;
                }
            if (a)
                *a = 0;
            if (b)
                *b = 0;
        }
    }
}

static inline c_Vector3 AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 MulV(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static inline c_Vector3 NegV(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

// STUB: LOGS 0x100d8ea0 stack slots of the vector temporaries
float LOG_100d8ea0(c_Vector3 *pos, float r, c_Vector3 *dir, s_sphere *s, float r2, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 d = SubV(s->m_pos, *pos);
    c_Vector3 n = d;
    if (!(d.x * dir->x + d.z * dir->z + d.y * dir->y > 0.0f))
        return 1.0f;
    float d2 = d.z * d.z + d.y * d.y + d.x * d.x;
    float rr = r + r2;
    if (d2 < rr * rr) {
        float len = (float)sqrt(d2);
        if (len > 0.0f) {
            float k = 1.0f / len;
            n.x = k * n.x;
            n.y = n.y * k;
            n.z = n.z * k;
        }
        if (hit)
            *hit = AddV(*pos, MulV(n, r));
        if (hitN)
            *hitN = NegV(n);
        return 0.0f;
    }
    float t0, t1;
    if (LOG_100d8040(pos, dir, &s->m_pos, rr, &t0, &t1)) {
        if ((t0 < 0.0f && t1 > 1.0f) || (t1 < 0.0f && t0 > 1.0f)) {
            t0 = 0.0f;
        } else {
            if (t0 < 0.0f || t0 > 1.0f)
                t0 = FLT_MAX;
            if (t1 < 0.0f || t1 > 1.0f)
                t1 = FLT_MAX;
            t0 = t0 < t1 ? t0 : t1;
            if (t0 < 0.0f || t0 > 1.0f)
                return t0;
        }
        c_Vector3 p = AddV(MulV(*dir, t0), *pos);
        n = SubV(s->m_pos, p);
        n.Normalize();
        if (hit)
            *hit = p.Add(MulV(n, r));
        if (hitN)
            *hitN = n.Neg();
        return t0;
    }
    return FLT_MAX;
}
