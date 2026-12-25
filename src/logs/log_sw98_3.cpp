// logs.dll: physics engine, one time step of a vehicle on its wheels.
#include <math.h>
#include "log_phs.h"

typedef struct s_EFF s_EFF;

// log_phs.h declares M_100c8b80 as void (o, float) and M_100c9020 as void (o, float)
class fs_worldC : public fs_world {
public:
    int M_100c8b80(c_PHS_obj *o, int wheel); // 0x100c8b80
    c_Vector3 M_100c9020(c_PHS_obj *o); // 0x100c9020
};

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470
s_EFF *PTC_Create_Static(ulong k, float x, float y, float z, float a, float b); // 0x100df020

#define GRAVITY (*(c_Vector3 *)&m_30)

// Is the wheel on the ground? Works out more than it needs, as M_100c6cd0.
__forceinline bool fs_world::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    return o->m_258[wheel] > o->m_25c[wheel];
}

// Moves the speed of a vehicle with at least one wheel on the ground on by one step and gives the way in d. Its turning becomes one
// force point again (and a second one for sliding down a slope). Puts it to sleep when it stands on three wheels and hardly
// moves; makes the dust of rolling and slipping wheels.
// STUB: LOGS 0x100c93e0 complete; registers, stack layout and scheduling
void fs_world::M_100c93e0(c_PHS_obj *o, float t, c_Vector3 *d)
{
    if (o->m_nWheel <= 0)
        return;
    int i;
    for (i = 0; i < o->m_nWheel; i++)
        if (OnGround(o, i))
            break;
    if (i == o->m_nWheel)
        return;

    float dt = g_10f4c480;
    c_Vector3 acc = M_100c6f20(o);
    c_Vector3 turn = M_100c7210(o);
    c_Vector3 slide = M_100caa10(o);
    int k;
    for (k = 0; k < o->m_nWheel; k++)
        if (((fs_worldC *)this)->M_100c8b80(o, k))
            break;
    if (k == o->m_nWheel) {
        if (o->m_nForce > 0) {
            c_Matrix m = o->m_do->m_nod->GetMat();
            c_Vector3 c = V_PointC(o->m_centerAll, m);
            turn = V_SubR(V_PointC(o->m_force[0], m), c);
            V_Norm(&turn);
            V_Scale(&turn, o->m_forceVal[0]);
        } else {
            V_Put(&turn, 0, 0, 0);
        }
    }
    V_Inc(&turn, ((fs_worldC *)this)->M_100c9020(o));
    M_100c8560(o);

    if (V_LenR(o->m_90) < 0.001f) {
        V_Put(d, 0, 0, 0);
    } else {
        c_Vector3 a = V_Add(acc, GRAVITY);
        *d = V_AddR(V_Mul(o->m_90, dt), V_Mul(a, dt * dt * 0.5f));
    }

    o->m_nForce = 0;
    o->AddForceW(turn, V_LenR(turn));
    float sq = V_DotR(slide, slide);
    float len = (float)sqrt(sq);
    if (len > 0.01f) {
        c_Vector3 across = V_SubR(o->m_90, V_Mul(slide, V_DotR(slide, o->m_90) / sq));
        if (V_LenR(across) > 0.01f)
            o->AddForceW(slide, len);
    }

    for (k = 0; k < o->m_nWheel; k++)
        o->m_244[k] = V_AddR(V_Mul(o->m_240[k], o->m_254[k]), o->m_23c[k]);

    // asleep? not while a motor runs
    {
        int n = 0;
        c_Vector3 pts[20];
        for (i = 0; i < o->m_nWheel; i++) {
            if (o->m_2a4[i] == 1 && o->m_27c[i] != 0.0f)
                goto awake;
            if (OnGround(o, i)) {
                pts[n] = o->m_24c[i];
                n++;
            }
        }
        if (n > 2) {
            c_Vector3 down = V_Mul(GRAVITY, V_Dot(acc, GRAVITY) / V_Dot(GRAVITY, GRAVITY));
            c_Vector3 across = V_SubR(acc, down);
            c_Vector3 fall = V_AddR(GRAVITY, down);
            if (V_LenR(o->m_90) < 0.05f && V_LenR(across) * g_10f4c480 < 0.05f && V_LenR(fall) * g_10f4c480 < 0.05f) {
                Stop(o);
                for (k = 0; k < o->m_nWheel; k++)
                    o->m_274[k] = 0;
            }
        }
    }
awake:
    if (!o->m_4)
        V_Inc(&o->m_90, V_Mul(V_Add(acc, GRAVITY), dt));

    g_10f4c480 = dt;
    int onGround = 0;
    for (i = 0; i < o->m_nWheel; i++)
        if (OnGround(o, i))
            onGround++;
    if (onGround == 0)
        o->m_364 += dt;
    else
        o->m_364 = 0;

    c_Matrix m;
    m = o->m_do->m_nod->M_100087b0();
    for (i = 0; i < o->m_nWheel; i++) {
        if (!OnGround(o, i))
            continue;
        c_Vector3 b = V_Add(o->m_23c[i], o->m_240[i]);
        c_Vector3 dir = LOG_10012a70(b, m).Sub(LOG_10012a70(o->m_23c[i], m));
        dir.Normalize();
        c_Vector3 p = o->m_24c[i].Add(V_Mul(dir, o->m_270[i]));
        float slip = M_100cf3d0(o, i);
        s_PHS_wheelx *w = &o->m_298[i];
        // two effects of the ground: from the speed lo on with size0, up to size1 at the speed hi
        ulong effRoll = w->_00[0];
        ulong effSlip = w->_00[1];
        float size0 = *(float *)&w->_00[2];
        float size1 = *(float *)&w->_00[3];
        float lo = w->m_18 * *(float *)&w->_00[4];
        float hi = w->m_1c * *(float *)&w->_00[5];
        float speed = (float)fabs(o->m_274[i] * o->m_270[i]);
        if (!(speed < lo)) {
            if (!(speed < hi)) {
                PTC_Create_Static(effRoll, p.x, p.y, p.z, size1, 1.0f);
            } else {
                float range = hi - lo;
                if (range < -0.000001f || range > 0.000001f)
                    PTC_Create_Static(effRoll, p.x, p.y, p.z, (size1 - size0) / range * (speed - lo) + size0, 1.0f);
            }
        }
        if (slip > 2.0f) {
            if (slip > size1)
                slip = size1;
            PTC_Create_Static(effSlip, p.x, p.y, p.z, (size1 - size0) * 0.5f * (slip - 2.0f) + size0, 1.0f);
        }
    }
}
