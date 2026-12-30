// logs.dll: intersection of a line with the two triangles of a height map square.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(const c_Vector3 &b) const
    {
        c_Vector3 r;
        r.x = x - b.x;
        r.y = y - b.y;
        r.z = z - b.z;
        return r;
    }
};

struct s_Zmap {
    int _00[10];
    int m_n;                    // +0x28
};

int LOG_10033990(s_Zmap *z, int cx, int cy, int x, int y, float *out); // 0x10033990
float LOG_100dc320(c_Vector3 *a, c_Vector3 *b, c_Vector3 *tri, c_Vector3 *n, int f, int g); // 0x100dc320

static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void Normalize(c_Vector3 &v)
{
    float l = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (l > 0.0f) {
        float inv = 1.0f / l;
        v.x = v.x * inv;
        v.y = v.y * inv;
        v.z = v.z * inv;
    }
}

static __forceinline float TriHit(c_Vector3 *a, c_Vector3 *b, const c_Vector3 &p0, const c_Vector3 &p1, const c_Vector3 &p2)
{
    c_Vector3 u = p1 - p0;
    c_Vector3 v = p2 - p0;
    c_Vector3 tri[3];
    tri[0] = p0;
    tri[1] = p1;
    tri[2] = p2;
    c_Vector3 n;
    n = Cross(v, u);
    Normalize(n);
    return LOG_100dc320(a, b, tri, &n, 0, 0);
}

static __forceinline float TriHit2(c_Vector3 *a, c_Vector3 *b, const c_Vector3 &p0, const c_Vector3 &p1, const c_Vector3 &p2, c_Vector3 &n)
{
    c_Vector3 u = p1 - p0;
    c_Vector3 v = p2 - p0;
    c_Vector3 tri[3];
    tri[0] = p0;
    tri[1] = p1;
    tri[2] = p2;
    n = Cross(v, u);
    Normalize(n);
    return LOG_100dc320(a, b, tri, &n, 0, 0);
}

// FUNCTION: LOGS 0x10033e70
float LOG_10033e70(s_Zmap *z, float x, float y, c_Vector3 *a, c_Vector3 *b)
{
    int cx = (int)(x / (float)z->m_n);
    int ix = (int)(x - (float)(z->m_n * cx));
    int cy = (int)(y / (float)z->m_n);
    int iy = (int)(y - (float)(z->m_n * cy));
    c_Vector3 p1;
    p1.x = x;
    p1.y = y;
    if (!LOG_10033990(z, cx, cy, ix, iy, &p1.z))
        return 0.0f;
    c_Vector3 p2;
    p2.x = x + 1.0f;
    p2.y = y;
    if (!LOG_10033990(z, cx, cy, ix + 1, iy, &p2.z))
        return 0.0f;
    c_Vector3 p3;
    p3.x = x + 1.0f;
    p3.y = y + 1.0f;
    if (!LOG_10033990(z, cx, cy, ix + 1, iy + 1, &p3.z))
        return 0.0f;
    c_Vector3 p4;
    p4.x = x;
    p4.y = y + 1.0f;
    if (!LOG_10033990(z, cx, cy, ix, iy + 1, &p4.z))
        return 0.0f;
    c_Vector3 norm;
    float t1 = TriHit2(a, b, p1, p2, p3, norm);
    float t2 = TriHit2(a, b, p1, p3, p4, norm);
    return t1 < t2 ? t1 : t2;
}
