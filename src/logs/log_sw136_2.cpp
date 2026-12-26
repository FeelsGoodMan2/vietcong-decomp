// logs.dll: sneak body: free angles of its joints and the smoothed look direction.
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

void LOG_1010a500(c_Matrix *out, const c_Vector3 *axis, float angle); // 0x1010a500
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70

static __forceinline c_Vector3 V_CrossB(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}

static __forceinline c_Vector3 V_CrossC(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline c_Vector3 V_CrossD(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

class c_COM_sneak {
public:
    char m_0;                   // +0x00  valid
    s_sphere m_sph[3];          // +0x04
    float m_lim[3][2];          // +0x34
    int m_4c;                   // +0x4c
    int m_50;                   // +0x50
    char m_54;                  // +0x54
    c_Vector3 m_58;             // +0x58
    c_Vector3 m_64;             // +0x64
    c_Vector3 m_70;             // +0x70
    char m_7c;                  // +0x7c
    c_Vector3 m_80;             // +0x80
    c_Vector3 m_8c;             // +0x8c

    float M_1010e740(int i);
    float M_1010e9f0(int i);
    void M_1010ec90(float a, float b);
};

static __forceinline float V_Angle(const c_Vector3 &a, const c_Vector3 &b)
{
    float c = V_DotR(a, b) / (a.Length() * b.Length());
    if (c <= -1.0f)
        return 3.14159274f;
    if (c >= 1.0f)
        return 0.0f;
    return (float)acos(c);
}

// FUNCTION: LOGS 0x1010e740
float c_COM_sneak::M_1010e740(int i)
{
    c_Vector3 a = m_sph[1].m_pos - m_sph[0].m_pos;
    c_Vector3 b = m_sph[2].m_pos - m_sph[0].m_pos;
    c_Vector3 cr = V_Cross(m_80, a);
    float ang = V_Angle(a, b);
    float r;
    if (V_DotR(cr, b) >= 0.0f) {
        r = 6.28318548f - (ang + m_lim[0][0]);
    } else {
        r = ang - m_lim[0][0];
        if (r < 0.0f)
            r = 0.0f;
    }
    if (i > 0) {
        c_Vector3 d = m_sph[i].m_pos - m_sph[0].m_pos;
        c_Vector3 z(0.0f, 0.0f, -1.0f);
        float r2 = V_Angle(d, z) - m_lim[i][0];
        if (r2 < 0.0f)
            r2 = 0.0f;
        if (r2 < r)
            return r2;
    }
    return r;
}

// FUNCTION: LOGS 0x1010e9f0
float c_COM_sneak::M_1010e9f0(int i)
{
    c_Vector3 a = m_sph[1].m_pos - m_sph[0].m_pos;
    c_Vector3 b = m_sph[2].m_pos - m_sph[0].m_pos;
    c_Vector3 cr = V_Cross(m_80, a);
    float ang = V_Angle(a, b);
    float r;
    if (V_DotR(cr, b) <= 0.0f) {
        r = 6.28318548f - (ang + m_lim[0][1]);
    } else {
        r = ang - m_lim[0][1];
        if (r < 0.0f)
            r = 0.0f;
    }
    if (i > 0) {
        c_Vector3 d = m_sph[i].m_pos - m_sph[0].m_pos;
        c_Vector3 z(0.0f, 0.0f, 1.0f);
        float r2 = V_Angle(d, z) - m_lim[i][1];
        if (r2 < 0.0f)
            r2 = 0.0f;
        if (r2 < r)
            return r2;
    }
    return r;
}

// turns the smoothed direction m_8c towards m_70 by at most a * b
// STUB: LOGS 0x1010ec90 x87 operand order of one normalize
void c_COM_sneak::M_1010ec90(float a, float b)
{
    if (!m_7c) {
        m_8c = m_70;
        m_7c = 1;
        return;
    }
    if ((m_70 - m_8c).LengthSq() < 9.99999997e-07f)
        return;
    c_Vector3 up(0.0f, 0.0f, 1.0f);
    c_Vector3 t = V_Cross(m_70, up);
    m_8c = m_8c - V_Mul(V_DotR(t, m_8c) / t.LengthSq(), t);
    m_8c.NormalizeI();
    c_Vector3 ax = V_Cross(m_70, m_8c);
    float l = ax.Length();
    if (l > 0.0f) {
        l = 1.0f / l;
        ax.x = l * ax.x;
        ax.y = l * ax.y;
        ax.z = l * ax.z;
    }
    c_Matrix m;
    LOG_1010a500(&m, &ax, a * b);
    c_Vector3 v;
    v = LOG_10012a70(m_8c, m);
    if (v.Dot(V_CrossB(ax, m_70)) < 0.0f)
        m_8c = m_70;
    else
        m_8c = v;
}
