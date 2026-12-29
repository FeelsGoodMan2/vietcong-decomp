// logs.dll: vector and matrix members.
#include "log_phs.h"

class c_LogMat4 {
public:
    float m[16];
    void Identity(); // 0x1002e4c0
};

class c_UWmap {
public:
    int m_0[9];
    c_UWmap(); // 0x1011f0f0
};

// FUNCTION: LOGS 0x100298c0
void c_Vector3::Inc(c_Vector3 b)
{
    x = b.x + x;
    y = b.y + y;
    z = b.z + z;
}

// FUNCTION: LOGS 0x10029920
float c_Vector3::Dot(c_Vector3 b)
{
    return x * b.x + y * b.y + z * b.z;
}

// FUNCTION: LOGS 0x1002b390
float V_Dot(c_Vector3 a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x1002e440
float c_Vector3::Length()
{
    float c = z, b = y, a = x;
    return (float)sqrt(a * a + b * b + c * c);
}

// FUNCTION: LOGS 0x1002e4c0
void c_LogMat4::Identity()
{
    memset(this, 0, sizeof(*this));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

// FUNCTION: LOGS 0x100b0690
void c_Vector3::Scale(float f)
{
    x = f * x;
    y = f * y;
    z = f * z;
}

static __forceinline c_Vector3 Diff(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline float Dot3(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x100d7160
int LOG_100d7160(c_Vector3 *a, c_Vector3 *p, c_Vector3 *n)
{
    float d = Dot3(Diff(*a, *p), *n);
    if (d > 0.0f)
        return 1;
    return d < 0.0f ? 2 : 3;
}

int LOG_100d71e0(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e, float *f); // 0x100d71e0

// FUNCTION: LOGS 0x100dcfa0
int COM_LinePlaneCollision(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, c_Vector3 *e, float *f)
{
    return LOG_100d71e0(a, b, c, d, e, f);
}

// FUNCTION: LOGS 0x1011f0f0
c_UWmap::c_UWmap()
{
    memset(m_0, 0, sizeof(m_0));
}
