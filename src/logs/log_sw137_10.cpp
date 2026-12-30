// logs.dll: geometry: first point of a segment on a sphere, plane hit and polygon clipping.
#include <float.h>

struct c_Vector3 { float x, y, z; };

bool LOG_100d8040(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r, float *t0, float *t1); // 0x100d8040

// FUNCTION: LOGS 0x100d8170
float LOG_100d8170(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r)
{
    float t0, t1;
    if (LOG_100d8040(p, d, c, r, &t0, &t1)) {
        if ((t0 < 0.0f && t1 > 1.0f) || (t1 < 0.0f && t0 > 1.0f))
            return 0.0f;
        if (t0 < 0.0f || t0 > 1.0f)
            t0 = FLT_MAX;
        if (t1 < 0.0f || t1 > 1.0f)
            t1 = FLT_MAX;
        return t0 < t1 ? t0 : t1;
    }
    return FLT_MAX;
}

static inline c_Vector3 SubP(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float DotP(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline c_Vector3 AlongP(const c_Vector3 &d, float t, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = d.x * t + a.x;
    r.y = d.y * t + a.y;
    r.z = d.z * t + a.z;
    return r;
}

// keeps the part of a polygon on the back side of a plane
static __forceinline c_Vector3 MulC(const c_Vector3 &a, float t)
{
    c_Vector3 r;
    r.x = a.x * t;
    r.y = a.y * t;
    r.z = a.z * t;
    return r;
}

static __forceinline c_Vector3 AddC(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 SubPA(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

// FUNCTION: LOGS 0x100d9290
int LOG_100d9290(c_Vector3 *in, int n, c_Vector3 *point, c_Vector3 *normal, c_Vector3 *out, int *nOut)
{
    int count = 0;
    int j = n - 1;
    for (int i = 0; i < n; i++) {
        float dp = DotP(SubPA(in[j], *point), *normal);
        if (dp <= 0.00001f)
            out[count++] = in[j];
        float ed = DotP(SubPA(in[i], in[j]), *normal);
        if (ed != 0.0f) {
            float t = -(dp / ed);
            if (t > 0.0f && t < 1.0f)
                out[count++] = AddC(MulC(SubP(in[i], in[j]), t), in[j]);
        }
        j = i;
    }
    if (nOut)
        *nOut = count;
    return count;
}

// plane through v with normal n against the line a-b
// STUB: LOGS 0x100d74a0 vector temporaries, frame smaller than original
int LOG_100d74a0(c_Vector3 *a, c_Vector3 *b, c_Vector3 *v, c_Vector3 *n, c_Vector3 *hit, float *t)
{
    if (hit) {
        c_Vector3 d = SubP(*b, *a);
        float den = DotP(d, *n);
        if (den < -0.00001f || den > 0.00001f) {
            float s = -(DotP(SubP(*a, *v), *n) / den);
            *hit = AlongP(d, s, *a);
            if (t)
                *t = s;
            return 1;
        }
    } else if (t) {
        float den = DotP(SubP(*b, *a), *n);
        if (den < -0.00001f || den > 0.00001f) {
            *t = -(DotP(SubP(*a, *v), *n) / den);
            return 1;
        }
    }
    return 0;
}
