// logs.dll: physics engine, way of a sphere until it hits a triangle.
#include <math.h>
#include "log_phs.h"

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470
float LOG_100d8170(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r); // 0x100d8170

// the sphere passes the edge s on the outside, too far away to touch it
static __forceinline bool Passes(const c_Vector3 &pos, const c_Vector3 &v, const c_Vector3 &s, float rr)
{
    float t = V_Dot(V_SubR(pos, v), s);
    return t < 0.0f && !(V_DotR(s, s) * rr > t * t);
}

// Part of the way dir that the sphere (pos, r) can go before it touches the triangle, 1 = all of it.
// n: unit normal; hit: point of the triangle it touches; hitN: normal there (n, or for an edge or corner the way to the centre).
// STUB: LOGS 0x100d8260 complete; registers, stack layout and scheduling
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, s_PHS_face *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN)
{
    float dn = V_Dot(*n, *dir);
    if ((float)fabs(dn) < 0.000001f)
        return 1.0f;
    float dist = V_Dot(V_SubR(*pos, f->m_v[0]), *n);
    if (-r > dist)
        return 1.0f;
    if (dist > r && !(r - dn > dist))
        return 1.0f;

    float rr = r * r;
    c_Vector3 e[3];             // edges
    c_Vector3 s[3];             // normals of the planes through an edge along dir, pointing inwards
    e[0] = V_SubR(f->m_v[1], f->m_v[0]);
    s[0] = V_Cross(*dir, e[0]);
    if (Passes(*pos, f->m_v[0], s[0], rr))
        return 1.0f;
    e[1] = V_SubR(f->m_v[2], f->m_v[1]);
    s[1] = V_Cross(*dir, e[1]);
    if (Passes(*pos, f->m_v[1], s[1], rr))
        return 1.0f;
    e[2] = V_SubR(f->m_v[0], f->m_v[2]);
    s[2] = V_Cross(*dir, e[2]);
    if (Passes(*pos, f->m_v[2], s[2], rr))
        return 1.0f;

    c_Vector3 q; // point of the sphere next to the plane, or where the sphere already cuts it
    if (dist < r)
        q = V_SubR(*pos, V_Mul(*n, dist));
    else
        q = V_SubR(*pos, V_Mul(*n, r));
    int i;
    for (i = 0; i < 3; i++) {
        if (V_DotR(V_Sub(q, f->m_v[i]), s[i]) < 0.0f)
            break;
    }
    float t;
    if (i == 3) {
        c_Vector3 p;
        if (dist > r) {
            t = V_DotR(V_Sub(q, f->m_v[0]), V_Make(-n->x, -n->y, -n->z)) / dn;
            p = V_AddR(q, V_Mul(*dir, t));
            if (!(t < 1.0f))
                return 1.0f;
        } else {
            t = 0;
            p = q;
        }
        if (hit)
            *hit = p;
        if (hitN)
            *hitN = *n;
        return t;
    }

    // outside of edge i: the point q of the edge that the sphere touches first
    c_Vector3 *ei = &e[i];
    float ee = V_Dot(*ei, *ei);
    if (ee < 0.000001f)
        return 1.0f;
    c_Vector3 *vi = &f->m_v[i];
    float k = -(V_DotR(V_Sub(*vi, *pos), *ei) / ee);
    q = V_AddR(V_Mul(*ei, k), *vi);
    if (q.Sub(*pos).Dot(V_Sub(q, *pos)) > rr) {
        c_Vector3 across = dir->Sub(LOG_1002e470(dir->Dot(*ei) / ee, *ei)).Neg();
        t = LOG_100d8170(&q, &across, pos, r);
        if (t > 1.0f)
            return 1.0f;
        q = q.Add(LOG_1002e470(t, across.Add(*dir)));
        k = ei->Dot(q.Sub(*vi)) / ee;
    }
    if (k < 0.0f)
        q = *vi;
    else if (k > 1.0f)
        q = vi->Add(*ei);
    if (q.Sub(*pos).Dot(q.Sub(*pos)) > rr) {
        t = LOG_100d8170(&q, &dir->Neg(), pos, r);
        if (t > 1.0f)
            return 1.0f;
        if (!(t < 1.0f))
            return 1.0f;
    } else {
        t = 0;
    }
    c_Vector3 nrm = pos->Add(LOG_1002e470(t, *dir)).Sub(q);
    if (!(dir->Dot(nrm) < 0.0f))
        return 1.0f;
    if (hit)
        *hit = q;
    if (hitN)
        *hitN = nrm;
    return t;
}
