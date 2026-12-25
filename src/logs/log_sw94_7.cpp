// logs.dll: lightmapper, keeping the texture coordinates of a patch inside its 512 page.
#include <float.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_Uv94 {
    float u, v;
};

struct s_UWpatch {
    ulong m_flags;              // +0x00
    int _04[13];
    c_Vector3 m_38[3];          // +0x38
    c_Vector3 m_5c[3];          // +0x5c
    int _80[32];
    int m_100;                  // +0x100
    int _104[6];
    s_Uv94 m_uv0;               // +0x11c  first corner
    s_Uv94 m_uv1;               // +0x124  second corner relative to the first
    s_Uv94 m_uv2;               // +0x12c  third corner relative to the first
    int _134[13];
};

static __forceinline bool Finite94(float f)
{
    return f > -FLT_MAX && f < FLT_MAX;
}

static __forceinline void Clamp94(s_Uv94 p, s_Uv94 &r)
{
    if (p.u < 2.0f)
        r.u = 2.0f;
    if (p.v < 2.0f)
        r.v = 2.0f;
    if (r.u > 509.0f)
        r.u = 509.0f;
    if (r.v > 509.0f)
        r.v = 509.0f;
}

// Clamps the three corners of src to [2, 509] and copies the patch data to dst; 0 = not a number.
// STUB: LOGS 0x10078ef0 operand order of the sums; emutest OK
int LOG_10078ef0(s_UWpatch *src, s_UWpatch *dst)
{
    if (!Finite94(src->m_uv1.u) || !Finite94(src->m_uv1.v) || !Finite94(src->m_uv2.u) || !Finite94(src->m_uv2.v)
        || !Finite94(src->m_uv0.u) || !Finite94(src->m_uv0.v))
        return 0;

    if (src->m_uv0.u < 1.0f || src->m_uv0.v < 1.0f || src->m_uv0.u + src->m_uv1.u < 1.0f || src->m_uv0.v + src->m_uv1.v < 1.0f
        || src->m_uv0.u + src->m_uv2.u < 1.0f || src->m_uv0.v + src->m_uv2.v < 1.0f) {
        if (src->m_uv0.u < 1.0f)
            src->m_uv0.u = 1.0f;
        if (src->m_uv0.v < 1.0f)
            src->m_uv0.v = 1.0f;
        if (src->m_uv0.u + src->m_uv1.u < 1.0f)
            src->m_uv1.u = 1.0f - src->m_uv0.u - src->m_uv1.u + src->m_uv1.u;
        if (src->m_uv0.v + src->m_uv1.v < 1.0f)
            src->m_uv1.v = 1.0f - src->m_uv0.v - src->m_uv1.v + src->m_uv1.v;
        if (src->m_uv0.u + src->m_uv2.u < 1.0f)
            src->m_uv2.u = 1.0f - src->m_uv0.u - src->m_uv2.u + src->m_uv2.u;
        if (src->m_uv0.v + src->m_uv2.v < 1.0f)
            src->m_uv2.v = 1.0f - src->m_uv0.v - src->m_uv2.v + src->m_uv2.v;
    }

    s_Uv94 p0 = src->m_uv0;
    s_Uv94 c0 = src->m_uv0;
    s_Uv94 p1, p2;
    p1.u = src->m_uv0.u + src->m_uv1.u;
    p1.v = src->m_uv0.v + src->m_uv1.v;
    p2.u = src->m_uv0.u + src->m_uv2.u;
    p2.v = src->m_uv0.v + src->m_uv2.v;
    s_Uv94 c1 = p1;
    s_Uv94 c2 = p2;
    Clamp94(p0, c0);
    Clamp94(p1, c1);
    Clamp94(p2, c2);
    src->m_uv0 = c0;
    src->m_uv1.u = c1.u - c0.u;
    src->m_uv1.v = c1.v - c0.v;
    src->m_uv2.u = c2.u - c0.u;
    src->m_uv2.v = c2.v - c0.v;

    dst->m_flags = src->m_flags;
    dst->m_100 = src->m_100;
    dst->m_uv0 = src->m_uv0;
    dst->m_uv1 = src->m_uv1;
    dst->m_uv2 = src->m_uv2;
    dst->m_5c[0] = dst->m_38[0];
    dst->m_5c[1] = dst->m_38[1];
    dst->m_5c[2] = dst->m_38[2];
    return 1;
}
