// logs.dll: sphere against edge and face tests of the collision code.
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
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    float LengthSq() const { return x * x + y * y + z * z; }
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 operator-() const; // 0x100298e0
    void Normalize(); // 0x10012990
    void Inc(c_Vector3 b); // 0x100298c0
    float Dot(c_Vector3 b); // 0x10029920
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_pl;               // +0x24
    int _34[3];
    unsigned short m_x0, m_x1;  // +0x40
    unsigned short m_y0, m_y1;  // +0x44
    unsigned short m_z0, m_z1;  // +0x48
};

int CALC_PointInsideFace(c_Vector3 *p, c_Vector3 *v, c_Vector3 *n); // 0x10028000
void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out); // 0x10028430
unsigned long CALC_InterLineSphere(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t); // 0x10027aa0

inline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

// b by value
inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline c_Vector3 V_CrossR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float V_Dot(c_Vector3 a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// moving sphere (centre c, movement m, radius r) against the edge o + u * d
// STUB: LOGS 0x10029990 instruction order of vector copies, fstp order
int CALC_MovSphereInterLineSeg(c_Vector3 &o, c_Vector3 &d, c_Vector3 &c, c_Vector3 &m, float r, c_Vector3 *pos, float *t, int *end)
{
    float nn, e, dd, D, g, s;
    c_Vector3 w = o - c;
    nn = V_Cross(d, m).LengthSq();
    if (nn == 0.0f)
        goto no;
    e = V_Dot(V_CrossR(m, w), d);
    dd = V_Dot(d, d);
    D = (nn * r * r - e * e) * dd;
    if (D < 0.0f)
        goto no;
    g = V_DotR(V_CrossR(d, w), V_Cross(d, m));
    s = (float)sqrt(D);
    if (-s > g) {
no:
        return 0;
    }
    float k = (g - s) / nn;
    float u = (k * V_Dot(d, m) - V_Dot(w, d)) / dd;
    if (u <= 0.0f) {
        *end = 1;
        *pos = o;
        *t = k + 1.0f;
        return 1;
    }
    if (u >= 1.0f) {
        *end = 1;
        *pos = d + o;
        *t = k + 1.0f;
        return 1;
    }
    *end = 0;
    *pos = V_Mul(u, d).Add(o);
    *t = k;
    return 1;
}

inline float V_PlaneDist(const s_plane *pl, const c_Vector3 *p)
{
    return pl->m_d - pl->m_n.x * p->x - p->y * pl->m_n.y - p->z * pl->m_n.z;
}

// FUNCTION: LOGS 0x1002b010
void CALC_NearestPointCface(c_cface *f, c_Vector3 *p, c_Vector3 *out, float *dist)
{
    c_Vector3 *w = p;
    float l;
    c_cface *v = f;
    c_Vector3 q;
    s_plane *pl = &v->m_pl;
    q = w->Add(V_Mul(V_PlaneDist(pl, w), pl->m_n));
    if (CALC_PointInsideFace(&q, v->m_v, &pl->m_n)) {
        if (out != 0)
            *out = q;
        if (dist)
            *dist = V_Dist(q, *w);
        return;
    }
    c_Vector3 d = v->m_v[1] - v->m_v[0];
    CALC_NearestPointLineSegment(w, &v->m_v[0], &d, &q);
    float min = V_DistSq(*w, q);
    c_Vector3 best = q;
    d = v->m_v[2] - v->m_v[0];
    CALC_NearestPointLineSegment(w, &v->m_v[0], &d, &q);
    l = V_DistSq(*w, q);
    if (l < min) {
        min = l;
        best = q;
    }
    d = v->m_v[2] - v->m_v[1];
    CALC_NearestPointLineSegment(w, &v->m_v[1], &d, &q);
    l = V_DistSq(*w, q);
    if (l < min) {
        min = l;
        best = q;
    }
    if (out)
        *out = best;
    if (dist)
        *dist = (float)sqrt(min);
}

inline void V_Scale(c_Vector3 &e, float k)
{
    e.x *= k;
    e.y *= k;
    e.z *= k;
}

inline float V_Dot3(float x, float y, float z, const c_Vector3 &n)
{
    return x * n.x + y * n.y + z * n.z;
}

inline float V_DistPlane(c_Vector3 *p, c_Vector3 *q, c_Vector3 *n)
{
    return -V_Dot3(p->x - q->x, p->y - q->y, p->z - q->z, *n);
}

static __forceinline float V_DistSqA(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// FUNCTION: LOGS 0x10028710
int CALC_InterCFaceSphere(c_cface *f, s_sphere *s)
{
    float h = V_DistPlane(&s->m_pos, &f->m_v[0], (&f->m_pl.m_n));
    if (s->m_r < (float)fabs(h))
        return 0;
    float r2 = s->m_r * s->m_r;
    if (V_DistSq(s->m_pos, f->m_v[0]) <= r2)
        return 1;
    float len, t;
    if (V_DistSq(s->m_pos, f->m_v[1]) <= r2)
        return 1;
    if (V_DistSq(s->m_pos, f->m_v[2]) <= r2)
        return 1;
    c_Vector3 e = f->m_v[1] - f->m_v[0];
    len = e.Length();
    V_Scale(e, 1.0f / len);
    float v = ((s->m_pos.x - f->m_v[0].x) * e.x + (s->m_pos.y - f->m_v[0].y) * e.y) + (s->m_pos.z - f->m_v[0].z) * e.z;
    t = v;
    if (t > 0.0f && t < len && V_DistSqA(f->m_v[0] + V_Mul(t, e), s->m_pos) <= r2)
        return 1;
    e = f->m_v[2] - f->m_v[0];
    len = e.Length();
    V_Scale(e, 1.0f / len);
    t = (s->m_pos.x - f->m_v[0].x) * e.x + (s->m_pos.z - f->m_v[0].z) * e.z + (s->m_pos.y - f->m_v[0].y) * e.y;
    if (t > 0.0f && t < len && V_DistSqA(f->m_v[0] + V_Mul(t, e), s->m_pos) <= r2)
        return 1;
    e = f->m_v[1] - f->m_v[2];
    len = e.Length();
    V_Scale(e, 1.0f / len);
    t = (s->m_pos.x - f->m_v[2].x) * e.x + (s->m_pos.y - f->m_v[2].y) * e.y + (s->m_pos.z - f->m_v[2].z) * e.z;
    if (t > 0.0f && t < len && V_DistSqA(f->m_v[2] + V_Mul(t, e), s->m_pos) <= r2)
        return 1;
    c_Vector3 p = s->m_pos + V_Mul(h, f->m_pl.m_n);
    return CALC_PointInsideFace(&p, f->m_v, &f->m_pl.m_n);
}
