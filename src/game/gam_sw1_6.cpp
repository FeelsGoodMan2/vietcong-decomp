// Spline curve: nearest point and second derivative.
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

struct s_SPL_seg { c_Vector3 m_00, m_0c, m_18, m_24; };
class c_SPL_curveS {
public:
    int Nearest(c_Vector3 *p, c_Vector3 *out);
    int Accel(float t, c_Vector3 *out);
    int GetPos(unsigned int i, c_Vector3 *v, int mode); // 0x10020ec0
    int m_00;
    s_SPL_seg **m_04;
    int m_08;
    unsigned int m_0c;
};
// STUB: GAME 0x10020a60 extra by-value vector copies and spilled this in the original
int c_SPL_curveS::Nearest(c_Vector3 *p, c_Vector3 *out)
{
    float best = 1000000000.0f;
    c_Vector3 bp, q, v, d;
    unsigned int n;
    switch (m_00) {
    case 0:
        return 0;
    case 1:
        GetPos(0, out, 5);
        return 1;
    }
    n = m_0c;
    for (unsigned int i = 0; i < n; i++) {
        d = V_SubV(m_04[i]->m_18, m_04[i]->m_00);
        CALC_NearestPointLineSegment(p, &m_04[i]->m_00, &d, &q);
        v = q;
        float l = V_Dist(v, *p);
        if (l < best) {
            best = l;
            bp = v;
        }
    }
    *out = bp;
    return 1;
}
// STUB: GAME 0x10020bf0 esi popped early, stack offsets shift
int c_SPL_curveS::Accel(float t, c_Vector3 *out)
{
    unsigned int i = (unsigned int)floor(t);
    if (i >= m_0c)
        return 0;
    float u = t - (float)i;
    *out = V_Add(V_Add(V_Add(V_Mul(m_04[i]->m_00, 12.0f * u - 6.0f), V_Mul(m_04[i]->m_0c, 6.0f * u - 4.0f)),
        V_Mul(m_04[i]->m_18, 6.0f - 12.0f * u)), V_Mul(m_04[i]->m_24, 6.0f * u - 2.0f));
    return m_0c != 0;
}

