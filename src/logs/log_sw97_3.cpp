// logs.dll: physics, intersection of two collision triangles.
#include <windows.h>
#include <math.h>
#include "log_phs.h"

static inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// STUB: LOGS 0x100d76a0 x87 operand order and stack slots in the dot products (emutest OK 54/54)
int LOG_100d76a0(s_PHS_face *f, c_Vector3 *n, s_PHS_face *g, c_Vector3 *gn, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 pf[5];
    c_Vector3 pg[5];
    int k = 0;
    int i, j;
    for (i = 0, j = 2; i < 3; j = i, i++) {
        c_Vector3 *p = &f->m_v[j];
        float d = Dot(Sub(f->m_v[i], *p), *gn);
        if (d < -0.00001f || d > 0.00001f) {
            float t = Dot(Sub(g->m_v[0], *p), *gn) / d;
            if (t > 0.0f && t < 1.0f)
                pf[k++] = Add(*p, Mul(Sub(f->m_v[i], *p), t));
        }
    }
    if (!k)
        return 0;
    k = 0;
    for (i = 0, j = 2; i < 3; j = i, i++) {
        c_Vector3 *p = &g->m_v[j];
        float d = Dot(Sub(g->m_v[i], *p), *n);
        if (d < -0.00001f || d > 0.00001f) {
            float t = Dot(Sub(f->m_v[0], *p), *n) / d;
            if (t > 0.0f && t < 1.0f)
                pg[k++] = Add(*p, Mul(Sub(g->m_v[i], *p), t));
        }
    }
    if (!k)
        return 0;
    c_Vector3 dir = Sub(pf[1], pf[0]);
    if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < 0.000001f)
        return 0;
    float a, b;
    double ay = fabs(dir.y);
    if (fabs(dir.x) > ay) {
        if (fabs(dir.x) > fabs(dir.z)) {
            a = (pg[0].x - pf[0].x) / dir.x;
            b = (pg[1].x - pf[0].x) / dir.x;
        } else {
            a = (pg[0].z - pf[0].z) / dir.z;
            b = (pg[1].z - pf[0].z) / dir.z;
        }
    } else if (fabs(dir.z) < ay) {
        a = (pg[0].y - pf[0].y) / dir.y;
        b = (pg[1].y - pf[0].y) / dir.y;
    } else {
        a = (pg[0].z - pf[0].z) / dir.z;
        b = (pg[1].z - pf[0].z) / dir.z;
    }
    if ((a < 0.0f && b < 0.0f) || (a > 1.0f && b > 1.0f))
        return 0;
    c_Vector3 s, e;
    if (a < b) {
        s = a > 0.0f ? pg[0] : pf[0];
        e = b < 1.0f ? pg[1] : pf[1];
    } else {
        s = b > 0.0f ? pg[1] : pf[0];
        e = a < 1.0f ? pg[0] : pf[1];
    }
    if (hit)
        *hit = s;
    if (hitN)
        *hitN = e;
    return 1;
}
