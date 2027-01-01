// logs.dll: geometry: segment through a plane, ray against a triangle.
#include <float.h>

struct c_Vec3 {
    float x, y, z;
    c_Vec3 operator-(c_Vec3 b); // 0x10010ec0
    c_Vec3 Cross(c_Vec3 b); // 0x10012930
};

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    float Dot(c_Vector3 b); // 0x10029920
};

int LOG_100d7160(c_Vec3 *a, c_Vec3 *p, c_Vec3 *n); // 0x100d7160

static inline c_Vec3 SubQ(const c_Vec3 &a, c_Vec3 b)
{
    c_Vec3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float DotQ(const c_Vec3 &a, const c_Vec3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline c_Vec3 AlongQ(const c_Vec3 &d, float t, const c_Vec3 &a)
{
    c_Vec3 r;
    r.x = d.x * t + a.x;
    r.y = d.y * t + a.y;
    r.z = d.z * t + a.z;
    return r;
}

static inline c_Vec3 CrossQ(const c_Vec3 &a, c_Vec3 b)
{
    c_Vec3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float LOG_DotV(c_Vec3 a, const c_Vec3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static __forceinline c_Vec3 LOG_Mul(const c_Vec3 &d, float t)
{
    c_Vec3 r;
    r.x = d.x * t;
    r.y = d.y * t;
    r.z = d.z * t;
    return r;
}

static __forceinline c_Vec3 LOG_AddV(const c_Vec3 &d, const c_Vec3 &a)
{
    c_Vec3 r;
    r.x = d.x + a.x;
    r.y = d.y + a.y;
    r.z = d.z + a.z;
    return r;
}

// FUNCTION: LOGS 0x100d71e0
int LOG_100d71e0(c_Vec3 *a, c_Vec3 *b, c_Vec3 *c, c_Vec3 *d, c_Vec3 *hit, float *t)
{
    float s = LOG_DotV(*a - *c, *d);
    int sa;
    if (s > 0.0f)
        sa = 1;
    else
        sa = s < 0.0f ? 2 : 3;
    s = LOG_DotV(*b - *c, *d);
    int sb;
    if (s > 0.0f)
        sb = 1;
    else
        sb = s < 0.0f ? 2 : 3;
    if (sa & sb)
        return 0;
    if (hit) {
        c_Vec3 dir = SubQ(*b, *a);
        float k = -(DotQ(SubQ(*a, *c), *d) / DotQ(dir, *d));
        *hit = LOG_AddV(LOG_Mul(dir, k), *a);
        if (t)
            *t = k;
    } else if (t) {
        c_Vec3 dir = SubQ(*b, *a);
        *t = -(DotQ(SubQ(*a, *c), *d) / DotQ(dir, *d));
    }
    return 1;
}

// STUB: LOGS 0x100d7c90 vector temporaries of the inlined parts
float LOG_100d7c90(c_Vec3 *pos, c_Vec3 *dir, c_Vec3 *tri, c_Vec3 *n, c_Vec3 *hit)
{
    float den = DotQ(*n, *dir);
    if (den != 0.0f) {
        float t = -(DotQ(SubQ(*pos, tri[0]), *n) / den);
        c_Vec3 p = AlongQ(*dir, t, *pos);
        c_Vec3 c0 = CrossQ(SubQ(tri[1], tri[0]), *n);
        if (DotQ(p - tri[0], c0) < 0.0f)
            return FLT_MAX;
        c_Vec3 c1 = CrossQ(SubQ(tri[2], tri[1]), *n);
        c_Vec3 w = p - tri[1];
        if (((c_Vector3 *)&c1)->Dot(*(c_Vector3 *)&w) < 0.0f)
            return FLT_MAX;
        c_Vec3 c2 = (tri[0] - tri[2]).Cross(*n);
        if (LOG_100d7160(&p, &tri[2], &c2) != 2) {
            if (hit)
                *hit = p;
            return t;
        }
    }
    return FLT_MAX;
}
