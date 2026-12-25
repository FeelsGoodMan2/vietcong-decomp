// logs.dll: physics engine, turning of a vehicle by its wheels.
#include <math.h>
#include "log_phs.h"

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

#define GRAVITY (*(c_Vector3 *)&m_30)

// Is the wheel on the ground? Works out more than it needs, as M_100c6cd0.
__forceinline bool fs_world::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    return o->m_258[wheel] > o->m_25c[wheel];
}

// unit vector from the centre of o to its first force point
__forceinline c_Vector3 ForceDir(c_PHS_obj *o, const c_Matrix &m)
{
    c_Vector3 c = V_PointC(o->m_centerAll, m);
    c_Vector3 r = V_SubR(V_PointC(o->m_force[0], m), c);
    V_Norm(&r);
    return r;
}

// Turning force of o (axis times strength). With all wheels in the air the one it has; otherwise that one, slowed down, plus the
// springs, motors and brakes of the wheels on the ground, and the pull of the slope.
// STUB: LOGS 0x100c7210 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100c7210(c_PHS_obj *o)
{
    c_Vector3 res;
    V_Put(&res, 0, 0, 0);
    c_Matrix m = o->m_do->m_nod->GetMatC();
    int i;
    for (i = 0; i < o->m_nWheel; i++)
        if (OnGround(o, i))
            break;
    if (i == o->m_nWheel) {
        if (o->m_nForce > 0)
            res = V_Mul(ForceDir(o, m), o->m_forceVal[0]);
        return res;
    }

    if (o->m_nForce > 0) {
        float f;
        if (o->m_forceVal[0] > 0.0f)
            f = o->m_forceVal[0] - g_10f4c480 * o->m_268[0];
        else if (o->m_forceVal[0] < 0.0f)
            f = g_10f4c480 * o->m_268[0] + o->m_forceVal[0];
        else
            f = 0.0f;
        if (f * o->m_forceVal[0] < 0.0f)
            o->m_forceVal[0] = 0;
        else
            o->m_forceVal[0] = f;
        int k;
        for (k = 0; k < o->m_nWheel; k++)
            if (!(o->m_25c[k] > o->m_254[k]))
                break;
        if (k == o->m_nWheel) {
            f = o->m_forceVal[0] - o->m_8c / o->m_mass / o->m_nWheel * g_10f4c480;
            if (f > 0.0f)
                res = V_Mul(ForceDir(o, m), f);
        }
    }

    for (i = 0; i < o->m_nWheel; i++) {
        if (!OnGround(o, i))
            continue;
        // spring
        c_Vector3 f = V_Mul(V_Mul(M_100c69e0(o, i), 3.0f), g_10f4c480);
        float lim = o->m_264[i];
        float sq = V_DotR(f, f);
        if (lim * lim < sq && lim > 0.000001f)
            V_Scale(&f, lim / (float)sqrt(sq));
        c_Vector3 c = V_PointC(o->m_centerAll, m);
        c_Vector3 arm = V_SubR(V_PointC(o->m_23c[i], m), c);
        float len = V_LenR(arm);
        c_Vector3 turn = V_Cross(f, arm);
        turn.x /= len;
        turn.y /= len;
        turn.z /= len;
        V_Inc(&res, turn);
        // motor, brakes
        float k = (float)(log10(o->m_8c / o->m_mass) * 2.0f);
        f = V_Mul(V_Mul(M_100cde90(o, i), k), g_10f4c480);
        c_Vector3 b = V_AddR(o->m_240[i], o->m_23c[i]);
        turn = f.Cross(LOG_10012a70(b, m).Sub(LOG_10012a70(o->m_23c[i], m)));
        turn.Normalize();
        k = f.Length();
        turn.Scale(k / arm.Length());
        res.Inc(turn);
    }

    // slope: M_100cc570 gives the direction and puts a second one into acc
    c_Vector3 acc(0, 0, 0);
    c_Vector3 dir = M_100cc570(o, &acc);
    if (acc.Length() > 0.001f && dir.Dot(dir) > 0.000001f) {
        c_Vector3 axis = dir.Cross(acc);
        c_Vector3 down = dir.Cross(GRAVITY);
        c_Vector3 turn;
        if (axis.Dot(down) < 0.0f)
            turn = axis.Neg();
        else
            turn = axis;
        turn.Normalize();
        c_Vector3 w = LOG_1002e470(1.0f, M_100caa10(o));
        w.Scale(dir.Length());
        if (dir.Length() > 0.01f) {
            float t = (float)(w.Dot(w) * log10(o->m_8c / o->m_mass) * 4.0f);
            t = t / dir.Length() * g_10f4c480;
            turn.Scale(t / dir.Length());
            res.Inc(turn);
        }
    }

    // middle of the contact points: only worked out, never used (in the original too)
    bool any = false;
    c_Vector3 lo, hi;
    for (i = 0; i < o->m_nWheel; i++) {
        if (M_100c6cd0(o, i)) {
            if (!any) {
                lo = o->m_24c[i];
                hi = o->m_24c[i];
                any = true;
            } else {
                c_Vector3 *p = &o->m_24c[i];
                if (p->x < lo.x)
                    lo.x = p->x;
                else if (p->x > hi.x)
                    hi.x = p->x;
                if (p->y < lo.y)
                    lo.y = p->y;
                else if (p->y > hi.y)
                    hi.y = p->y;
                if (p->z < lo.z)
                    lo.z = p->z;
                else if (p->z > hi.z)
                    hi.z = p->z;
            }
        }
    }
    if (any == true) {
        c_Vector3 c = LOG_10012a70(o->m_centerAll, m);
        c_Vector3 mid = lo.Add(hi).Div(2.0f);
        c_Vector3 d = mid.Sub(c);
        if (d.Dot(d) > 0.000001f) {
            float l = d.Length();
            LOG_1002e470(-2.0f, LOG_10029940(GRAVITY, g_10f4c480).Cross(d)).Div(l);
        }
    }
    return res;
}
