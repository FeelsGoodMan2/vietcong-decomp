// logs.dll physics: small intersection helpers (segment and sphere against sphere and face), axis-angle matrix
#include "log_phs.h"

extern "C" double __cdecl fabs(double);

bool LOG_100d8040(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r, float *t0, float *t1); // 0x100d8040
float LOG_100dc890(c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dc890

static __forceinline c_Vector3 SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 t;
    t.x = a.x - b.x;
    t.y = a.y - b.y;
    t.z = a.z - b.z;
    return t;
}
static __forceinline c_Vector3 AddV(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 t;
    t.x = a.x + b.x;
    t.y = a.y + b.y;
    t.z = a.z + b.z;
    return t;
}
static __forceinline c_Vector3 MulV(const c_Vector3 &a, float f)
{
    c_Vector3 t;
    t.x = a.x * f;
    t.y = a.y * f;
    t.z = a.z * f;
    return t;
}
static __forceinline c_Vector3 NegV(const c_Vector3 &a)
{
    c_Vector3 t;
    t.x = -a.x;
    t.y = -a.y;
    t.z = -a.z;
    return t;
}
static __forceinline float DotV(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

static __forceinline float DotBy(c_Vector3 a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

// sphere against sphere: hit = point between the two, hitN = way from pos to the other one
// STUB: LOGS 0x100db1a0 complete; x87 store of the distance, scheduling
int LOG_100db1a0(c_Vector3 *pos, float r, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 d = SubV(*pos, *pos2);
    float d2 = d.z * d.z + d.y * d.y + d.x * d.x;

    if (d2 < 0.000001f)
        return 1;

    float rr = r + r2;
    if (rr * rr >= d2) {
        if (hit) {
            float l = (float)sqrt(d2);
            float f = (r - (rr - l) * 0.5f) / l;
            *hit = AddV(MulV(d, f), *pos);
        }
        if (hitN)
            *hitN = NegV(d);
        return 1;
    }

    return 0;
}

// segment a-b against the triangle tri with the normal n
// STUB: LOGS 0x100dc320 complete; frame 0x54 vs 0x40, FLT_MAX kept on the x87 stack in the original
float LOG_100dc320(c_Vector3 *a, c_Vector3 *b, c_Vector3 *tri, c_Vector3 *n, int f, int g)
{
    float best = 3.40282347e+38f;
    c_Vector3 dir = SubV(*b, *a);
    if (DotV(*n, dir) == 0.0f)
        return best;
    c_Vector3 d = SubV(*a, tri[0]);
    float t = -((d.x * n->x + d.z * n->z + d.y * n->y) / DotV(dir, *n));
    c_Vector3 p = AddV(MulV(dir, t), *a);
    c_Vector3 e = SubV(tri[1], tri[0]);
    c_Vector3 nv = *n;
    c_Vector3 c;
    c.x = e.y * nv.z - e.z * nv.y;
    c.y = e.z * nv.x - e.x * nv.z;
    c.z = e.x * nv.y - e.y * nv.x;
    if (DotV(SubV(p, tri[0]), c) < 0.0f)
        return best;
    c_Vector3 e2 = SubV(tri[2], tri[1]);
    c_Vector3 c2 = e2.Cross(*n);
    c_Vector3 d2 = p.Sub(tri[1]);
    if (DotV(c2, d2) < 0.0f)
        return best;
    if (p.Sub(tri[2]).Dot(tri[0].Sub(tri[2]).Cross(*n)) < 0.0f)
        return best;
    if (f)
        *(c_Vector3 *)f = p;
    if (g)
        *(c_Vector3 *)g = *n;
    return t;
}

// STUB: LOGS 0x100dc6f0 complete; x87 load order of the dot product
float LOG_100dc6f0(c_Vector3 *pos, c_Vector3 *dir, s_PHS_face *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN)
{
    if (!(DotBy(*dir, *n) < 0.0f))
        return 1.0f;
    c_Vector3 end = AddV(*dir, *pos);
    return LOG_100dc320(pos, &end, (c_Vector3 *)f, n, (int)hit, (int)hitN);
}

// STUB: LOGS 0x100dc7c0 complete; x87 load order of the dot product
float LOG_100dc7c0(s_PHS_face *f, c_Vector3 *n, c_Vector3 *dir, s_sphere *s, c_Vector3 *hit, c_Vector3 *hitN)
{
    if (!(DotBy(*dir, *n) < 0.0f))
        return 1.0f;
    c_Vector3 end = SubV(s->m_pos, *dir);
    return LOG_100dc320(&s->m_pos, &end, (c_Vector3 *)f, n, (int)hit, (int)hitN);
}

// moving point against a sphere
// STUB: LOGS 0x100dc890 complete; compare of t0 and t1 scheduled differently
float LOG_100dc890(c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 d = SubV(*pos, *pos2);
    if (d.x * dir->x + d.z * dir->z + d.y * dir->y < 0.0f) {
        float t0, t1;
        if (LOG_100d8040(pos, dir, pos2, r2, &t0, &t1)) {
            float t = t0 < 0.0f ? 1.0f : t0;
            if (t1 < 0.0f)
                t1 = 1.0f;
            if (t1 < t)
                t = t1;
            if (t < 1.0f) {
                c_Vector3 h = AddV(MulV(*dir, t), *pos);
                if (hit)
                    *hit = h;
                if (hitN)
                    *hitN = SubV(h, *pos2);
                return t;
            }
        }
    }
    return 1.0f;
}

// FUNCTION: LOGS 0x100dca20
float LOG_100dca20(c_Vector3 *pos, float r, c_Vector3 *dir, s_sphere *s, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 d = SubV(s->m_pos, *pos);
    if (!(d.x * dir->x + d.z * dir->z + d.y * dir->y < 0.0f))
        return 1.0f;
    c_Vector3 nd = NegV(*dir);
    return LOG_100dc890(&s->m_pos, &nd, pos, r, hit, hitN);
}

// rotation matrix for a rotation vector (axis * angle)
// FUNCTION: LOGS 0x100dcb50
c_Matrix *LOG_100dcb50(c_Vector3 *ang, c_Matrix *m)
{
    memset(m, 0, sizeof(c_Matrix));
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 1.0f;
    float len = (float)sqrt(ang->x * ang->x + ang->y * ang->y + ang->z * ang->z);
    if (len > 0.0f) {
        float a = -len;
        float c = (float)cos(a);
        float s = (float)sin(a);
        float t = 1.0f - c;
        float inv = 1.0f / len;
        float x = inv * ang->x;
        float y = inv * ang->y;
        float z = inv * ang->z;
        m->m[15] = 1.0f;
        m->m[0] = x * x * t + c;
        float xy = y * x * t;
        float zs = z * s;
        m->m[1] = zs + xy;
        float xz = z * x * t;
        float ys = y * s;
        m->m[2] = xz - ys;
        m->m[4] = xy - zs;
        m->m[5] = y * y * t + c;
        float yz = z * y * t;
        float xs = x * s;
        m->m[6] = xs + yz;
        m->m[8] = ys + xz;
        m->m[9] = yz - xs;
        m->m[10] = z * z * t + c;
    }
    return m;
}
