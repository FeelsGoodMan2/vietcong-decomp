// logs.dll: sneak body collision: rotation about an axis through a point, moving and turning a sphere until it is free.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void Normalize(); // 0x10012990
    float Dot(c_Vector3 b); // 0x10029920
    __forceinline c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    __forceinline c_Vector3 operator+(const c_Vector3 &b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    __forceinline c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    __forceinline void operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; }
    __forceinline void Neg() { c_Vector3 r; r.x = -x; r.y = -y; r.z = -z; *this = r; }
    __forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    __forceinline float LengthSq() const { return x * x + y * y + z * z; }
    __forceinline void Scale(float k) { x *= k; y *= k; z *= k; }
    __forceinline void NormalizeI() { float l = Length(); if (l > 0.0f) Scale(1.0f / l); }
    __forceinline void ScaleR(float &k) { x *= k; y *= k; z *= k; }
    __forceinline void NormalizeR() { float l = Length(); if (l > 0.0f) { l = 1.0f / l; ScaleR(l); } }
};

struct c_Matrix {
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_colFace {              // 0x4c bytes
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    int _30[7];
};

struct s_colObj {
    int _00[13];
    int m_nSph;                 // +0x34
    s_sphere *m_sph;            // +0x38
};

static __forceinline float V_Dot(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

static __forceinline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

class c_LogMat4 {
public:
    float m[16];
    void Identity(); // 0x1002e4c0
    c_LogMat4 &Mul(float *b); // 0x1004c980
    __forceinline void IdentityI()
    {
        memset(this, 0, sizeof(*this));
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
    __forceinline void Translate(float x, float y, float z)
    {
        c_LogMat4 t;
        t.Identity();
        t.Identity();
        t.m[12] = x;
        t.m[13] = y;
        t.m[14] = z;
        Mul(t.m);
    }
};

extern int g_10ff7d38;
extern int g_10ff7d3c;
extern c_Vector3 g_10ff7d40;
extern int g_10ff7d4c;
extern int g_10ff7d58;
extern int g_10ff7d6c;
extern int g_10ff7d70;
extern void *g_10ff7d78;
extern void *g_10ff7d7c;
extern void *g_10ff7d80;
extern void *g_10ff7d88;
extern s_colFace *g_10ff7d94;

int LOG_100da690(void *a, void *b, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *dir); // 0x100da690
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, s_colFace *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8260
float LOG_100d8ea0(c_Vector3 *pos, float r, c_Vector3 *dir, s_sphere *s, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8ea0
float LOG_1010bfe0(c_Vector3 *pos, float r, c_Vector3 *c, c_Vector3 *axis, float len, c_Vector3 *hit, c_Vector3 *hitN); // 0x1010bfe0

static __forceinline void M_AxisRot(c_Matrix *out, const c_Vector3 *axis, float angle)
{
    float co = (float)cos(angle);
    memset(out, 0, sizeof(c_Matrix));
    float si = (float)sin(angle);
    float t = 1.0f - co;
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    out->m[0] = x * x * t + co;
    out->m[1] = y * x * t + z * si;
    out->m[2] = z * x * t - y * si;
    out->m[4] = y * x * t - z * si;
    out->m[5] = y * y * t + co;
    out->m[6] = z * y * t + x * si;
    out->m[8] = z * x * t + y * si;
    out->m[9] = z * y * t - x * si;
    out->m[10] = z * z * t + co;
    out->m[15] = 1.0f;
}

struct c_Matrix4 {
    float m[4][4];
};

static __forceinline c_Matrix4 M_Mul(const c_Matrix4 &a, const c_Matrix4 &b)
{
    c_Matrix4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
            {
                float t = b.m[k][j];
                r.m[i][j] += t * a.m[i][k];
            }
    return r;
}

// rotation by -angle about the axis through c
// FUNCTION: LOGS 0x1010a600
void LOG_1010a600(c_Matrix *out, c_Vector3 *c, c_Vector3 *axis, float angle)
{
    c_LogMat4 m, m2;
    c_Matrix rot;
    m.IdentityI();
    m.Translate(-c->x, -c->y, -c->z);
    M_AxisRot(&rot, axis, -angle);
    m2.IdentityI();
    m2.Translate(c->x, c->y, c->z);
    *(c_Matrix4 *)&m = M_Mul(*(c_Matrix4 *)&m, *(c_Matrix4 *)&rot);
    *(c_Matrix4 *)out = M_Mul(*(c_Matrix4 *)&m, *(c_Matrix4 *)&m2);
}

// moves the sphere along dir until the first face or sphere of the collected set, returns the fraction made
// FUNCTION: LOGS 0x1010b9a0
float LOG_1010b9a0(c_Vector3 *pos, float r, c_Vector3 *dir, c_Vector3 *hit, c_Vector3 *hitN)
{
    float best = 1.0f;
    c_Vector3 p, pn;
    g_10ff7d94 = 0;
    g_10ff7d38 = -1;
    g_10ff7d6c = -1;
    int i;
    for (i = 0; i < g_10ff7d58; i++) {
        LOG_100da690(((s_colFace **)g_10ff7d78)[i], &((s_colFace **)g_10ff7d78)[i]->m_n, pos, r, &p, &pn);
        float t = LOG_100d8260(pos, r, dir, ((s_colFace **)g_10ff7d78)[i], &((s_colFace **)g_10ff7d78)[i]->m_n, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = ((s_colFace **)g_10ff7d78)[i];
            g_10ff7d40 = p;
            g_10ff7d38 = -1;
            g_10ff7d6c = -1;
        }
    }
    for (i = 0; i < g_10ff7d70; i++) {
        for (int k = 0; k < ((s_colObj **)g_10ff7d7c)[i]->m_nSph; k++) {
            s_sphere *s = &((s_colObj **)g_10ff7d7c)[i]->m_sph[k];
            float t = LOG_100d8ea0(pos, r, dir, s, s->m_r, &p, &pn);
            if (t < best) {
                best = t;
                if (hit)
                    *hit = p;
                if (hitN)
                    *hitN = pn;
                g_10ff7d94 = 0;
                g_10ff7d38 = -1;
                g_10ff7d6c = -1;
            }
        }
    }
    for (i = 0; i < g_10ff7d3c; i++) {
        s_colFace *f = &((s_colFace *)g_10ff7d80)[i];
        float t = LOG_100d8260(pos, r, dir, f, &f->m_n, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = &((s_colFace *)g_10ff7d80)[i];
            g_10ff7d40 = p;
            g_10ff7d38 = i;
            g_10ff7d6c = -1;
        }
    }
    for (int j = 0; j < g_10ff7d4c; j++) {
        s_sphere *s = &((s_sphere *)g_10ff7d88)[j];
        float t = LOG_100d8ea0(pos, r, dir, s, s->m_r, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = 0;
            g_10ff7d38 = -1;
            g_10ff7d6c = j;
        }
    }
    *pos = *pos + V_Mul(best, *dir);
    return best;
}

// moves the sphere by v, sliding along what it hits; 1 = still moving after n steps
// FUNCTION: LOGS 0x1010bdb0
int LOG_1010bdb0(s_sphere *s, c_Vector3 *v, int n)
{
    c_Vector3 cur = *v;
    int i = 1;
    while (i <= n) {
        c_Vector3 hit;
        i++;
        float t = LOG_1010b9a0(&s->m_pos, s->m_r, &cur, &hit, 0);
        if (t == 1.0f)
            return 0;
        c_Vector3 rest = cur * (1.0f - t);
        c_Vector3 nrm = s->m_pos - hit;
        nrm.NormalizeR();
        c_Vector3 off = nrm * 0.001f;
        c_Vector3 slide = rest - nrm * (V_DotR(rest, nrm) / nrm.LengthSq());
        cur = slide + off;
        if (cur.LengthSq() <= 1.00000011e-06f)
            return 0;
    }
    return 1;
}

// turns the sphere about the axis through c by ang; 0 = turned completely
static __forceinline float V_DotY(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.z * b.z + a.y * b.y;
}

// FUNCTION: LOGS 0x1010c460
int LOG_1010c460(s_sphere *s, c_Vector3 *c, c_Vector3 *axis, float ang, int n)
{
    c_Vector3 d = s->m_pos - *c;
    c_Vector3 p = V_Mul(V_Dot(d, *axis) / V_Dot(*axis, *axis), *axis);
    float len = (d - p).Length();
    if (len < 9.99999997e-07f)
        return 1;
    float eps = 0.001f / len;
    int i = 1;
    c_Vector3 ax = *axis;
    float rest = ang;
    while (1) {
        if (i > n)
            return 1;
        c_Vector3 hit;
        i++;
        rest = rest - LOG_1010bfe0(&s->m_pos, s->m_r, c, &ax, rest, &hit, 0);
        if (rest <= eps)
            return 0;
        ax = s->m_pos - hit;
        ax.NormalizeR();
        if (V_DotY(ax, *axis) < 0.0f)
            ax.Neg();
    }
}

// way that brings the sphere behind all planes through o and to the distance of the radii; 0 = found
// FUNCTION: LOGS 0x1010c6f0
int LOG_1010c6f0(s_sphere *s, s_sphere *o, c_Vector3 *n, int cnt, c_Vector3 *out, int steps)
{
    c_Vector3 p = s->m_pos;
    while (1) {
        int i = 1;
        if (steps < i)
            return i;
        int j;
        for (j = 0; j < cnt; j++)
            if (V_Dot(p - o->m_pos, n[j]) < 0.0f)
                break;
        if (j != cnt) {
            p = p + V_Mul(0.001f - V_DotR(p - o->m_pos, n[j]), n[j]);
        } else {
            c_Vector3 d = o->m_pos - p;
            float k = 1.0f - (s->m_r + o->m_r) / d.Length();
            float R = s->m_r + o->m_r;
            *out = (p + d * (1.0f - R / d.Length())) - s->m_pos;
            return 0;
        }
    }
}
