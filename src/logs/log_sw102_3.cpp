// logs.dll: physics engine, does a sphere touch a triangle?
#include <math.h>
#include "log_phs.h"

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

// v: corners; n: normal, any length; hit: gets the point of the triangle next to pos, dir: the way there.
// STUB: LOGS 0x100da690 complete; registers, stack layout and scheduling
int LOG_100da690(c_Vector3 *v, c_Vector3 *n, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *dir)
{
    float nn = V_Dot(*n, *n);
    float t = -(V_Dot(V_SubR(*pos, v[0]), *n) / nn);
    float rest = r * r - t * t * nn; // squared radius of the circle in the plane
    if (rest < 0.0f)
        return 0;
    c_Vector3 q = V_AddR(V_Mul(*n, t), *pos);
    // normals of the edges, pointing inwards
    c_Vector3 s0 = V_Cross(V_SubR(v[1], v[0]), *n);
    c_Vector3 s1 = V_Cross(V_SubR(v[2], v[1]), *n);
    c_Vector3 s2 = V_Cross(V_SubR(v[0], v[2]), *n);
    c_Vector3 p;
    if (V_Dot(V_SubR(*pos, v[0]), s0) < 0.0f) {
        if (V_Dot(V_SubR(q, v[0]), V_SubR(v[1], v[0])) < 0.0f)
            p = v[0];
        else if (V_Dot(V_SubR(q, v[1]), V_SubR(v[1], v[0])) > 0.0f)
            p = v[1];
        else
            p = V_SubR(q, V_Mul(s0, V_Dot(V_SubR(q, v[0]), s0) / V_Dot(s0, s0)));
        c_Vector3 d = V_SubR(p, q);
        if (V_Dot(d, d) > rest)
            return 0;
    } else if (V_Dot(s1, pos->Sub(v[1])) < 0.0f) {
        if (v[2].Sub(v[1]).Dot(q.Sub(v[1])) < 0.0f)
            p = v[1];
        else if (v[2].Sub(v[1]).Dot(q.Sub(v[2])) > 0.0f)
            p = v[2];
        else
            p = q.Sub(LOG_1002e470(s1.Dot(q.Sub(v[1])) / s1.Dot(s1), s1));
        if (p.Sub(q).Dot(p.Sub(q)) > rest)
            return 0;
    } else if (s2.Dot(pos->Sub(v[2])) < 0.0f) {
        if (v[0].Sub(v[2]).Dot(q.Sub(v[2])) < 0.0f)
            p = v[2];
        else if (v[0].Sub(v[2]).Dot(q.Sub(v[0])) > 0.0f)
            p = v[0];
        else
            p = q.Sub(LOG_1002e470(s2.Dot(q.Sub(v[2])) / s2.Dot(s2), s2));
        if (p.Sub(q).Dot(p.Sub(q)) > rest)
            return 0;
    } else {
        p = q;
    }
    if (hit)
        *hit = p;
    if (dir)
        *dir = p.Sub(*pos);
    return 1;
}
