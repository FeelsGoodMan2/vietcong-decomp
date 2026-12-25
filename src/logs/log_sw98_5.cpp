// logs.dll: physics engine, turning of a vehicle around the point its axles aim at.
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

// second force point of o as a vector: direction from the centre times strength
__forceinline c_Vector3 Force1(c_PHS_obj *o, const c_Matrix &m)
{
    c_Vector3 f = LOG_10012a70(o->m_force[1], m).Sub(LOG_10012a70(o->m_centerAll, m));
    f.Normalize();
    f.Scale(o->m_forceVal[1]);
    return f;
}

// moves the second force point towards v, by no more than one step allows (that times rate if it is too much)
__forceinline c_Vector3 Towards(c_PHS_obj *o, const c_Matrix &m, c_Vector3 v, float rate)
{
    c_Vector3 f;
    if (o->m_nForce > 1)
        f = Force1(o, m);
    else
        V_Put(&f, 0, 0, 0);
    c_Vector3 d = v.Sub(f);
    float len = d.Length();
    float lim = o->m_8c / o->m_mass * g_10f4c480;
    if (len > lim && len > 0.0f)
        d.Scale(lim * rate / len);
    return f.Add(d);
}

// Turning (axis times speed) of a vehicle that drives around the point where the axles of two wheels on the ground meet, see
// M_100cc570; kept in the second force point. A pair whose axles meet on the positive side of both ends the search.
// STUB: LOGS 0x100caa10 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100caa10(c_PHS_obj *o)
{
    c_Vector3 vel = o->m_90;
    c_Vector3 res;
    V_Put(&res, 0, 0, 0);
    c_Matrix m = o->m_do->m_nod->GetMatC();
    // grows with the speed from m_2bc to m_2b8 at m_2c0
    float rate;
    if (o->m_2c0 < -0.000001f || o->m_2c0 > 0.000001f)
        rate = (o->m_2b8 - o->m_2bc) / o->m_2c0 * V_LenR(vel) + o->m_2bc;
    else
        rate = (o->m_2b8 - o->m_2bc) * V_LenR(vel) + o->m_2bc;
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
                c_Vector3 q1 = V_AddR(V_Mul(dj, t), pj);
                c_Vector3 mid = V_Mul(V_AddR(q1, q0), 0.5f);
                c_Vector3 n = V_Cross(V_SubR(pi, mid), V_SubR(pj, mid));
                float nn = V_DotR(n, n);
                if (nn < 0.000001f)
                    continue;
                // r: from the turning point to the centre, in the plane with the normal n
                c_Vector3 c = V_PointC(o->m_centerAll, m);
                c_Vector3 r = V_SubR(V_SubR(c, V_Mul(n, V_DotR(V_SubR(c, mid), n) / nn)), mid);
                c_Vector3 turn;
                if (V_DotR(V_Cross(r, n), vel) < 0.0f)
                    turn = V_Make(-n.x, -n.y, -n.z);
                else
                    turn = n;
                c_Vector3 up = V_Add(o->m_250[i], o->m_250[j]);
                if (V_DotR(up, turn) < 0.0f)
                    turn = up.Neg();
                else
                    turn = up;
                turn.Normalize();
                if (V_DotR(r, r) < 0.000001f)
                    continue;
                float speed = vel.Length();
                turn.Scale(speed / r.Length());
                turn = Towards(o, m, turn, rate);
                return turn;
            } else if (s < -0.001f && t < -0.001f) {
                c_Vector3 q[2];
                q[0] = pi.Add(LOG_1002e470(s, di));
                q[1] = pj.Add(LOG_1002e470(t, dj));
                c_Vector3 mid = q[0].Add(q[1]).Div(2.0f);
                c_Vector3 n = pi.Sub(mid).Cross(pj.Sub(mid));
                if (n.Dot(n) < 0.000001f)
                    continue;
                c_Vector3 c = LOG_10012a70(o->m_centerAll, m);
                float f = n.Dot(c.Sub(mid));
                c_Vector3 r = c.Sub(LOG_1002e470(f / n.Dot(n), n)).Sub(mid);
                if (r.Cross(n).Dot(vel) < 0.0f)
                    res = n.Neg();
                else
                    res = n;
                c_Vector3 up = o->m_250[i].Add(o->m_250[j]);
                if (up.Dot(res) < 0.0f)
                    res = up.Neg();
                else
                    res = up;
                res.Normalize();
                if (r.Dot(r) < 0.000001f)
                    continue;
                float speed = vel.Length();
                res.Scale(speed / r.Length());
                res = Towards(o, m, res, rate);
            }
        }
    }
    if (res.Length() < 0.01f) {
        for (i = 0; i < o->m_nWheel; i++) {
            if (M_100c6cd0(o, i)) {
                res = Towards(o, m, res, rate);
                break;
            }
        }
        if (i == o->m_nWheel && o->m_nForce > 1)
            res = Force1(o, m);
    }
    return res;
}
