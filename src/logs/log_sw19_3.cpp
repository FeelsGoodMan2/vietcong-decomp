// logs.dll: CALC_PointInsideFace.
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

inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

// FUNCTION: LOGS 0x10028000
int CALC_PointInsideFace(c_Vector3 *p, c_Vector3 *v, c_Vector3 *n)
{
    c_Vector3 a, b;
    a = *p - v[0];
    b = v[2] - v[0];
    if (V_Dot(V_Cross(a, b), *n) > 0.0f)
        return 0;
    a = *p - v[2];
    b = v[1] - v[2];
    if (V_Dot(V_Cross(a, b), *n) > 0.0f)
        return 0;
    a = *p - v[1];
    b = v[0] - v[1];
    if (V_Dot(V_Cross(a, b), *n) > 0.0f)
        return 0;
    return 1;
}
