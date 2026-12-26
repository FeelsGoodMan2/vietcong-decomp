// logs.dll: CALC_* geometry helpers, second part (callers of the first).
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

void LOG_10027380(s_CalcBSphData **d, unsigned int n, c_Vector3 *p, float *out); // 0x10027380
float LOG_100275b0(s_sphere *s, unsigned int n, c_Vector3 *p); // 0x100275b0
int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00
int CALC_PointInsideFace(c_Vector3 *p, c_Vector3 *v, c_Vector3 *n); // 0x10028000
float COM_hlp_SetZero2Pi(float a); // 0x101395d0
float COM_hlp_GetAnglesDiff(float a, float b); // 0x10139600
float LOG_100d7c90(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e); // 0x100d7c90

// FUNCTION: LOGS 0x10027450
void Calculate_BSphere_points(s_CalcBSphData **d, unsigned long n, unsigned long iter, c_Vector3 *out, float *rad)
{
    float r, best, last;
    c_Vector3 q;
    float k = 0.5f;
    c_Vector3 c(0.0f, 0.0f, 0.0f);
    LOG_10027380(d, n, &c, &r);
    best = r;
    *out = c;
    while (iter-- > 0) {
        q = c;
        last = r;
        LOG_10027380(d, n, &q, &r);
        if (r < best) {
            best = r;
            *out = c;
            if (r * 4.0f == last)
                break;
        }
        c.x += (q.x - c.x) * k;
        c.y += (q.y - c.y) * k;
        c.z += (q.z - c.z) * k;
        k *= 0.5f;
    }
    *rad = (float)sqrt(best);
}

// FUNCTION: LOGS 0x10027690
void Calculate_BSphere_spheres(s_sphere *s, unsigned long n, unsigned long iter, s_sphere *out)
{
    float k = 0.5f;
    if (n == 1) {
        *out = *s;
        return;
    }
    s_sphere c = *s;
    float best = 0.0f;
    while (iter-- > 0) {
        s_sphere q = c;
        float r = LOG_100275b0(s, n, &q.m_pos);
        if (r < best || best == 0.0f) {
            best = r;
            *out = c;
        }
        c.m_pos.x += (q.m_pos.x - c.m_pos.x) * k;
        c.m_pos.y += (q.m_pos.y - c.m_pos.y) * k;
        c.m_pos.z += (q.m_pos.z - c.m_pos.z) * k;
        k *= 0.5;
    }
    out->m_r = best;
}

// FUNCTION: LOGS 0x100278a0
int CALC_InterPlanePlane(s_plane *a, s_plane *b, c_Vector3 *dir, c_Vector3 *pos)
{
    float q = V_Dot(a->m_n, a->m_n);
    float k2 = V_Dot(b->m_n, b->m_n);
    float v = k2;
    float w = V_Dot(a->m_n, b->m_n);
    float ab = w;
    float k = 1.0f / (v * q - ((ab * ab)));
    float ka = k * (((v * a->m_d) - b->m_d * ab));
    *pos = a->m_n * ka + b->m_n * ((b->m_d * q - (ab * a->m_d)) * k);
    *dir = V_Cross(a->m_n, b->m_n);
    return 1;
}

// FUNCTION: LOGS 0x10027e00
int CALC_InterLineGlobe(c_Vector3 &o, c_Vector3 &d, s_sphere *s)
{
    float l = (float)sqrt(V_Dot(d, d));
    c_Vector3 n = d / l;
    return CALC_InterLineGlobeOpt(o, n, l, s, 0);
}

// FUNCTION: LOGS 0x10028590
int CALC_NearestLineLine(c_Vector3 *a0, c_Vector3 *a1, c_Vector3 *b0, c_Vector3 *b1, float *s, float *t)
{
    c_Vector3 b = *b1 - *b0;
    c_Vector3 a = *a1 - *a0;
    c_Vector3 w = *a0 - *b0;
    float v = a.z;
    float wb = w.z * b.z + w.x * b.x + w.y * b.y;
    float ab = a.x * b.x + a.y * b.y + (v * b.z);
    float bb = b.x * b.x + (b.y * b.y + b.z * b.z);
    float D = bb * (a.x * a.x + a.y * a.y + a.z * a.z) - ab * ab;
    if (0.00000001 > fabs(D))
        return 0;
    *s = (wb * ab - (w.x * a.x + w.y * a.y + a.z * w.z) * bb) / D;
    *t = (ab * *s + wb) / bb;
    return 1;
}

inline int Plane(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t)
{
    c_Vector3 *n = &p->m_n;
    float k = d->x * n->x + d->y * n->y + d->z * n->z;
    if (k == 0.0f)
        return 0;
    *t = (p->m_d - o->x * p->m_n.x - o->y * p->m_n.y - p->m_n.z * o->z) / k;
    return 1;
}

inline int PlaneFront(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t)
{
    c_Vector3 *n = &p->m_n;
    float k = d->x * n->x + d->y * n->y + d->z * n->z;
    if (k <= 0.0f)
        return 0;
    *t = (p->m_d - o->x * p->m_n.x - o->y * p->m_n.y - o->z * p->m_n.z) / k;
    return 1;
}

// STUB: LOGS 0x10029e10 lea of the plane is scheduled after the first fmul
int CALC_InterLineCface(c_Vector3 *o, c_Vector3 *d, c_cface *f, float *t, float *max)
{
    float k;
    if (Plane(o, d, &f->m_plane, &k)) {
        *t = k;
        if (k >= 0.0f && k <= 1.0f && (!max || k < *max)) {
            c_Vector3 q = *o + *d * (k + 0.0f);
            return CALC_PointInsideFace(&q, &f->m_v[0], &f->m_plane.m_n);
        }
    }
    return 0;
}

// STUB: LOGS 0x10029f20 lea of the plane is scheduled after the first fmul
int CALC_InterLineCfaceFront(c_Vector3 *o, c_Vector3 *d, c_cface *f, float *t, float *max)
{
    float k;
    if (PlaneFront(o, d, &f->m_plane, &k)) {
        *t = k;
        if (k >= 0.0f && k <= 1.0f && (!max || k < *max)) {
            c_Vector3 q = *o + *d * (k + 0.0f);
            return CALC_PointInsideFace(&q, &f->m_v[0], &f->m_plane.m_n);
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1002a4f0
int LOG_1002a4f0(s_xy *v, s_xy *p)
{
    c_Vector3 t[3];
    c_Vector3 n;
    c_Vector3 q;
    q.x = p->x;
    q.y = p->y;
    q.z = 0;
    for (int i = 0; i < 3; i++) {
        t[i].x = v[i].x;
        t[i].y = v[i].y;
        t[i].z = 0;
    }
    n.x = 0;
    n.y = 0;
    n.z = -1.0f;
    if ((v[1].x - v[0].x) * (v[0].y - v[2].y) - (v[1].y - v[0].y) * (v[0].x - v[2].x) >= 0.0f)
        n.z = 1.0f;
    return CALC_PointInsideFace(&q, t, &n);
}

struct s_uvhit {
    float u, v;                 // +0x00
    int m_n;                    // +0x08
    int m_a[1];                 // +0x0c
};

// FUNCTION: LOGS 0x1002a5a0
void LOG_1002a5a0(s_uvhit *h)
{
    if ((float)fabs(h->u) < 0.001f) {
        h->m_a[h->m_n] = 13;
        h->m_n++;
    }
    if ((float)fabs(h->u - 1.0f) < 0.001f) {
        h->m_a[h->m_n] = 11;
        h->m_n++;
    }
    if ((float)fabs(h->v) < 0.001f) {
        h->m_a[h->m_n] = 10;
        h->m_n++;
    }
    if ((float)fabs(h->v - 1.0f) < 0.001f) {
        h->m_a[h->m_n] = 12;
        h->m_n++;
    }
}

// FUNCTION: LOGS 0x1002af30
void LOG_1002af30(s_xy *v, s_xy *p, float *s, float *t)
{
    float ax = v[0].x - v[1].x;
    float ay = v[0].y - v[1].y;
    float bx = v[2].x - v[1].x;
    float by = v[2].y - v[1].y;
    float cx = p->x - v[1].x;
    float cy = p->y - v[1].y;
    float k, l;
    if ((float)fabs(ax) < (float)fabs(bx)) {
        k = (cx * by / bx - cy) / (ax * by / bx - ay);
        l = (cx - k * ax) / bx;
    } else {
        l = (cx * ay / ax - cy) / (bx * ay / ax - by);
        k = (cx - l * bx) / ax;
    }
    *s = k;
    *t = l;
}

// FUNCTION: LOGS 0x1002b350
float COM_InterpolateAngles(float a, float b, float k)
{
    a = COM_hlp_SetZero2Pi(a);
    b = COM_hlp_SetZero2Pi(b);
    return COM_hlp_GetAnglesDiff(a, b) * k + a;
}

// FUNCTION: LOGS 0x1002b3b0
float COM_COL_RayFace(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e)
{
    return LOG_100d7c90(a, b, c, d, e);
}
