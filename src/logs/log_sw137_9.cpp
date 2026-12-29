// logs.dll: geometry: sphere along a ray.
#include <math.h>

struct c_Vector3 { float x, y, z; };

static inline c_Vector3 SubG(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float DotG(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static __forceinline c_Vector3 Twice(const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = v.x + v.x;
    r.y = v.y + v.y;
    r.z = v.z + v.z;
    return r;
}

// FUNCTION: LOGS 0x100d8040
bool LOG_100d8040(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r, float *t0, float *t1)
{
    c_Vector3 w = SubG(*p, *c);
    float a = DotG(*d, *d);
    if (a < 1.0e-6f)
        return false;
    float b = DotG(Twice(*d), w);
    float disc = b * b - (w.x * w.x + w.y * w.y + w.z * w.z - r * r) * a * 4.0f;
    if (disc < 0.0f)
        return false;
    float s = (float)sqrt(disc);
    *t0 = (s - b) / (a + a);
    *t1 = (-b - s) / (a + a);
    return true;
}
