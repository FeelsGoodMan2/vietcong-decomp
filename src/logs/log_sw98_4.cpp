// logs.dll: physics engine, the way to the point a vehicle turns around.
#include <math.h>
#include "log_phs.h"

class c_COM_ColMat {
public:
    int _000[132];
    unsigned int m_210;         // +0x210  2 = no grip for wheels
};

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

#define GRAVITY (*(c_Vector3 *)&m_30)
#define WHEELMAT(o, i) ((c_COM_ColMat *)(o)->m_29c[i])

// Is the wheel on the ground? Works out more than it needs, as M_100c6cd0.
__forceinline bool fs_world::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    return o->m_258[wheel] > o->m_25c[wheel];
}

// Vector from mid to the centre of o, projected along n into the plane at mid.
// normal: gets the mean direction of the contact normals of the wheels i and j, on the side of n.
__forceinline c_Vector3 ToCentre(c_PHS_obj *o, const c_Matrix &m, c_Vector3 mid, c_Vector3 n, int i, int j, c_Vector3 *normal)
{
    c_Vector3 c = LOG_10012a70(o->m_centerAll, m);
    float f = n.Dot(c.Sub(mid));
    c_Vector3 r = c.Sub(LOG_1002e470(f / n.Dot(n), n)).Sub(mid);
    if (normal) {
        *normal = n;
        c_Vector3 sum = o->m_250[i].Add(o->m_250[j]);
        if (sum.Dot(n) < 0.0f)
            *normal = sum.Neg();
        else
            *normal = sum;
    }
    return r;
}

// Vector from the centre of o to the point it turns around: where the axles of two wheels on the ground come closest to each other.
// A pair whose axles meet on the positive side of both ends the search, of the others the last one counts. With parallel axles
// it is a point 1000 axle lengths away. a gets the normal of the ground under the two wheels (left alone if there is no pair).
// STUB: LOGS 0x100cc570 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100cc570(c_PHS_obj *o, c_Vector3 *a)
{
    c_Vector3 vel = o->m_90;
    c_Vector3 res;
    V_Put(&res, 0, 0, 0);
    c_Matrix m = o->m_do->m_nod->GetMatC();
    int i;
    for (i = 0; i < o->m_nWheel; i++) {
        if (V_LenR(vel) < 0.001f || !WHEELMAT(o, i) || (WHEELMAT(o, i)->m_210 & 2) || !OnGround(o, i))
            continue;
        for (int j = i + 1; j < o->m_nWheel; j++) {
            if (!WHEELMAT(o, j) || (WHEELMAT(o, j)->m_210 & 2) || !OnGround(o, j))
                continue;
            c_Vector3 pi = V_PointC(o->m_244[i], m);
            c_Vector3 di = V_SubR(V_PointC(V_Add(o->m_244[i], o->m_248[i]), m), pi);
            c_Vector3 pj = V_PointC(o->m_244[j], m);
            c_Vector3 dj = V_SubR(V_PointC(V_Add(o->m_244[j], o->m_248[j]), m), pj);
            // nearest points pi + s * di and pj + t * dj
            float aa = V_DotR(di, di);
            float ab = V_DotR(dj, di);
            float bb = V_DotR(dj, dj);
            c_Vector3 e = V_SubR(pj, pi);
            float ea = V_DotR(e, di);
            float eb = V_DotR(e, dj);
            float det = -bb * aa - -ab * ab;
            if (!(fabs(det) > 0.00001))
                continue;
            float s = (-bb * ea - -ab * eb) / det;
            float t = (eb * aa - ea * ab) / det;
            if (s > 0.0f && t > 0.0f) {
                c_Vector3 q0 = V_AddR(V_Mul(di, s), pi);
                c_Vector3 q1 = pj.Add(LOG_1002e470(t, dj));
                c_Vector3 mid = q0.Add(q1).Div(2.0f);
                c_Vector3 n = pi.Sub(mid).Cross(pj.Sub(mid));
                if (n.Dot(n) < 0.000001f)
                    continue;
                return ToCentre(o, m, mid, n, i, j, a).Neg();
            } else {
                c_Vector3 q[2];
                q[0] = pi.Add(LOG_1002e470(s, di));
                q[1] = pj.Add(LOG_1002e470(t, dj));
                c_Vector3 mid = q[0].Add(q[1]).Div(2.0f);
                c_Vector3 n = pi.Sub(mid).Cross(pj.Sub(mid));
                if (n.Dot(n) < 0.000001f)
                    continue;
                res = ToCentre(o, m, mid, n, i, j, a).Neg();
            }
        }
    }
    if (res.Length() < 0.01f) {
        for (i = 0; i < o->m_nWheel; i++) {
            if (M_100c6cd0(o, i)) {
                res = LOG_1002e470(-1000.0f, LOG_10012a70(o->m_23c[i].Add(o->m_248[i]), m).Sub(LOG_10012a70(o->m_23c[i], m)));
                break;
            }
        }
    }
    return res;
}
