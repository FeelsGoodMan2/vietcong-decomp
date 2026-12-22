// logs.dll: CALC_* geometry helpers (angles, bounding spheres, line/plane/sphere tests).
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    c_Vector3 operator/(float f) const { float k = 1.0f / f; c_Vector3 r; r.x = x * k; r.y = y * k; r.z = z * k; return r; }
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    float LengthSq() const { return x * x + y * y + z * z; }
    void Normalize() { float k = 1.0f / Length(); x *= k; y *= k; z *= k; }
    void Normalize0() { float l = Length(); if (l > 0.0f) { float k = 1.0f / l; x *= k; y *= k; z *= k; } }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct s_CalcBSphData {
    c_Vector3 *m_p;             // +0x00
    unsigned int m_stride;      // +0x04
    unsigned int m_n;           // +0x08
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_plane;            // +0x24
};

struct s_xy {
    float x, y;
};

inline float Sqr(float a) { return a * a; }
inline float LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

inline float V_Dot(c_Vector3 a, c_Vector3 b) // 0x1002b390
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

#define NORM(v) { float l = 1.0f / (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); v.x *= l; v.y *= l; v.z *= l; }
#define NORM0(v) { float l = (float)sqrt(v.x * v.x + v.z * v.z + v.y * v.y); if (l > 0.0f) { l = 1.0f / l; v.x *= l; v.y *= l; v.z *= l; } }

inline float ACos(float a) { return (float)acos(a); }

// STUB: LOGS 0x10027200 tail of the acos clamp is duplicated differently
float CALC_3D_Angle(c_Vector3 a, c_Vector3 b)
{
    NORM(a);
    NORM(b);
    float f = a.x * b.x + a.y * b.y + a.z * b.z;
    if (f > 1.0f) {
        f = 1.0f;
        return ACos(f);
    }
    if (f < -1.0f) {
        f = -1.0f;
        return ACos(f);
    }
    return ACos(f);
}

// FUNCTION: LOGS 0x100272e0
float CALC_3D_AngleCos(c_Vector3 a, c_Vector3 b)
{
    NORM0(a);
    NORM0(b);
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x10027380
void LOG_10027380(s_CalcBSphData **d, unsigned int n, c_Vector3 *p, float *out)
{
    float max = 0.0f;
    c_Vector3 c;
    c.x = p->x;
    c.y = p->y;
    c.z = p->z;
    c_Vector3 *best = d[0]->m_p;
    for (unsigned int i = 0; i < n; i++) {
        c_Vector3 *v = d[i]->m_p;
        for (unsigned int j = 0; j < d[i]->m_n; j++) {
            float x = v->x - c.x;
            float y = v->y - c.y;
            float z = v->z - c.z;
            float l = x * x + y * y + z * z;
            if (l > max) {
                max = l;
                best = v;
            }
            v = (c_Vector3 *)((char *)v + d[i]->m_stride);
        }
    }
    *p = *best;
    *out = max;
}

// FUNCTION: LOGS 0x100275b0
float LOG_100275b0(s_sphere *s, unsigned int n, c_Vector3 *p)
{
    float max = 0.0f;
    s_sphere *best = (s_sphere *)p;
    while (n--) {
        float x = s[n].m_pos.x - p->x;
        float y = s[n].m_pos.y - p->y;
        float z = s[n].m_pos.z - p->z;
        float l = (float)sqrt(x * x + y * y + z * z) + s[n].m_r;
        if (l > max) {
            max = l;
            best = &s[n];
        }
    }
    float k = max - best->m_r;
    if (k != 0.0f) {
        k = max / k;
        s_sphere r;
        r.m_pos.x = (best->m_pos.x - p->x) * k;
        r.m_pos.y = (best->m_pos.y - p->y) * k;
        r.m_pos.z = (best->m_pos.z - p->z) * k;
        p->x += r.m_pos.x;
        p->y += r.m_pos.y;
        p->z += r.m_pos.z;
    }
    return max;
}

// STUB: LOGS 0x100277e0 load order of p
int CALC_InterLinePlane(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t)
{
    c_Vector3 *e = d;
    float k = p->m_n.x * e->x + p->m_n.y * e->y + p->m_n.z * e->z;
    if (k == 0.0f)
        return 0;
    *t = (p->m_d - o->x * p->m_n.x - o->y * p->m_n.y - o->z * p->m_n.z) / k;
    return 1;
}

// STUB: LOGS 0x10027840 load order of p
int CALC_InterLinePlaneFront(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t)
{
    float k = p->m_n.x * d->x + p->m_n.y * d->y + p->m_n.z * d->z;
    if (k <= 0.0f)
        return 0;
    *t = (p->m_d - o->x * p->m_n.x - o->y * p->m_n.y - o->z * p->m_n.z) / k;
    return 1;
}

// STUB: LOGS 0x10027aa0 y/z term order in the dot product
unsigned long CALC_InterLineSphere(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t)
{
    float a = LenSq(d.x, d.y, d.z);
    float b = 2.0f * (d.x * (o.x - s->m_pos.x) + d.y * (o.y - s->m_pos.y) + d.z * (o.z - s->m_pos.z));
    float c = Sqr(s->m_pos.x) + Sqr(s->m_pos.y) + Sqr(s->m_pos.z) + Sqr(o.x) + Sqr(o.y) + Sqr(o.z)
        - 2.0f * (s->m_pos.x * o.x + s->m_pos.y * o.y + s->m_pos.z * o.z) - Sqr(s->m_r);
    float D = Sqr(b) - 4.0f * a * c;
    if (D < 0.0f)
        return 0;
    if (D == 0.0f) {
        *t = -(b / (a + a));
        return 1;
    }
    float q = (float)sqrt(D);
    float k = 1.0f / (a + a);
    t[0] = (-b - q) * k;
    t[1] = (q - b) * k;
    return 2;
}

// FUNCTION: LOGS 0x10027c00
int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t)
{
    float k = (s->m_pos.x - o.x) * d.x + (s->m_pos.y - o.y) * d.y + (s->m_pos.z - o.z) * d.z;
    if (k < 0.0f)
        k = 0.0f;
    else if (k > len)
        k = len;
    c_Vector3 p = o + d * k;
    if (t)
        *t = k / len;
    c_Vector3 q = p - s->m_pos;
    float r = s->m_r;
    if (q.LengthSq() <= r * r)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10027d00
int CALC_InterLineGlobeOptAroundDist(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float dist)
{
    float k = (s->m_pos.x - o.x) * d.x + (s->m_pos.y - o.y) * d.y + (s->m_pos.z - o.z) * d.z;
    if (k < 0.0f)
        k = 0.0f;
    else if (k > len)
        k = len;
    c_Vector3 p = o + d * k;
    c_Vector3 c = s->m_pos;
    float x = p.x - c.x;
    float y = p.y - c.y;
    float z = p.z - c.z;
    float r = dist + s->m_r;
    if (x * x + y * y + z * z <= r * r)
        return 1;
    return 0;
}

// STUB: LOGS 0x10027eb0 layout of the by-value copies
int CALC_InterLineSegmentSphereFirst(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t)
{
    if (s->m_r == 0.0f)
        return 0;
    c_Vector3 p, v;
    p = o;
    v = d;
    c_Vector3 q = p - s->m_pos;
    float r = s->m_r;
    float a = v.x * v.x + v.y * v.y + v.z * v.z;
    c_Vector3 w = p - s->m_pos;
    float b = w.x * v.x + w.y * v.y + w.z * v.z;
    float D = b * b - (LenSq(q.x, q.y, q.z) - r * r) * a;
    if (D < 0.0f)
        return 0;
    float k = (D - b) / a;
    if (k < 0.0f)
        return 0;
    *t = k;
    return 1;
}

// FUNCTION: LOGS 0x100282b0
float CALC_DistPointPlane(c_Vector3 *p, c_Vector3 *q, c_Vector3 *n)
{
    return -((p->x - q->x) * n->x + (p->y - q->y) * n->y + (p->z - q->z) * n->z);
}

// STUB: LOGS 0x100282e0 operand order of one fmul
void CALC_NearestPointPlane(c_Vector3 *p, s_plane *pl, c_Vector3 *out)
{
    c_Vector3 *q = p;
    float k = pl->m_d - q->x * pl->m_n.x - q->y * pl->m_n.y - q->z * pl->m_n.z;
    *out = *p + pl->m_n * k;
}

// FUNCTION: LOGS 0x10028350
void CALC_NearestPointLine(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out)
{
    c_Vector3 n;
    n = *d;
    float k = 1.0f / (float)sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
    n.x *= k;
    n.y *= k;
    n.z *= k;
    k = (p->x - a->x) * n.x + (p->y - a->y) * n.y + (p->z - a->z) * n.z;
    c_Vector3 r;
    r.x = n.x * k;
    r.y = n.y * k;
    r.z = n.z * k;
    *out = *a + r;
}

// FUNCTION: LOGS 0x10028430
void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out)
{
    float l = Len(d->x, d->y, d->z);
    c_Vector3 n = *d / l;
    float k = (p->x - a->x) * n.x + (p->z - a->z) * n.z + (p->y - a->y) * n.y;
    if (k <= 0.0f) {
        *out = *a;
        return;
    }
    if (k >= l) {
        *out = *a + *d;
        return;
    }
    *out = *a + n * k;
}
