// logs.dll: ray against one side of an axis aligned box (used by log_sw94_4.cpp).
#include <math.h>
#include "log_phs.h"

struct s_Ray94 {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
};

static __forceinline c_Vector3 RS_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 RS_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 RS_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float RS_Dot(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// the point p is on the inner side of the edge from q to r of a face with the normal n
#define RS_SIDE(q, r) RS_Dot(*n, RS_Cross(RS_Sub(q, p), RS_Sub(q, r)))

// Does the ray hit the rectangle with the opposite corners a and b and the normal n (one of the axes)? hit: point in its plane.
// STUB: LOGS 0x10074110 complete; registers, stack slots and x87 scheduling
int LOG_10074110(c_Vector3 *a, c_Vector3 *b, c_Vector3 *n, s_Ray94 *ray, c_Vector3 *hit)
{
    c_Vector3 p0 = *a;
    float d = RS_Dot(*n, ray->m_dir);
    if (d == 0.0f)
        return 0;
    float t = -(RS_Dot(*n, RS_Sub(ray->m_pos, *a)) / d);
    if (t < 0.0f)
        return 0;
    c_Vector3 p;
    p.x = t * ray->m_dir.x + ray->m_pos.x;
    p.y = t * ray->m_dir.y + ray->m_pos.y;
    p.z = t * ray->m_dir.z + ray->m_pos.z;
    if (hit)
        *hit = p;

    // the two axes of the rectangle
    c_Vector3 u, v;
    if (n->x != 0.0f) {
        u.x = 0.0f;
        u.y = 1.0f;
        u.z = 0.0f;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
    } else if (n->y != 0.0f) {
        u.x = 0.0f;
        u.y = 0.0f;
        u.z = 1.0f;
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    } else if (n->z != 0.0f) {
        u.x = 1.0f;
        u.y = 0.0f;
        u.z = 0.0f;
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
    }
    c_Vector3 diag;
    diag.x = b->x - a->x;
    diag.y = b->y - a->y;
    diag.z = b->z - a->z;
    c_Vector3 du, dv;
    du.x = u.x * diag.x;
    du.y = u.y * diag.y;
    du.z = u.z * diag.z;
    c_Vector3 c1 = RS_Add(du, *a);
    dv.x = v.x * diag.x;
    dv.y = v.y * diag.y;
    dv.z = v.z * diag.z;
    c_Vector3 c2 = RS_Add(dv, *a);

    // triangle a, c1, c2
    if (!(RS_SIDE(p0, c1) < 0.0f) && !(RS_SIDE(c1, c2) < 0.0f) && !(RS_SIDE(c2, p0) < 0.0f))
        return 1;

    // triangle b, b - du, b - dv
    c_Vector3 q = *b;
    c_Vector3 e = RS_Sub(*b, du);
    c_Vector3 f = RS_Sub(*b, dv);
    if (RS_SIDE(q, e) < 0.0f)
        return 0;
    c_Vector3 e1 = RS_Sub(e, p);
    if (RS_Dot(*n, e1.Cross(RS_Sub(e, f))) < 0.0f)
        return 0;
    c_Vector3 f1 = f.Sub(p);
    if (f1.Cross(f.Sub(q)).Dot(*n) < 0.0f)
        return 0;
    return 1;
}
