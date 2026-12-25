// logs.dll: physics engine, wheels: side slip of the wheels that are on the ground.
#include <windows.h>
#include "log_phs.h"

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

#define GRAVITY (*(c_Vector3 *)&m_30)

// Is the wheel on the ground? Works out more than it needs (as in log_sw57_4.cpp).
__forceinline bool fs_world::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    return o->m_258[wheel] > o->m_25c[wheel];
}

// Takes from the velocity of the object the part across each wheel that stands on the ground; the friction of the
// wheel gives some of it back.
// STUB: LOGS 0x100c8560 frame 0x1ac vs 0x194, two temporaries too many (emutest OK 31/32)
void fs_world::M_100c8560(c_PHS_obj *o)
{
    c_Matrix m = o->m_do->m_nod->GetMatC();
    for (int i = 0; i < o->m_nWheel; i++) {
        if (OnGround(o, i)) {
            c_Vector3 side = LOG_10012a70(V_AddV(o->m_240[i], o->m_23c[i]), m).Sub(V_PointV(o->m_23c[i], m));
            side.Normalize();
            c_Vector3 along = LOG_1002e470(o->m_90.Dot(side), side);
            c_Vector3 rest = o->m_90.Sub(along);
            float f = o->m_264[i];
            if (along.Dot(side) < 0 && along.Dot(along) > f * f && f > 0.000001f)
                along.Scale(f / along.Length());
            float g = o->m_264[i];
            if (along.Dot(side) < 0) {
                along.Inc(LOG_1002e470(g_10f4c480 * g, side));
                if (along.Dot(side) > 0) {
                    along.x = 0;
                    along.y = 0;
                    along.z = 0;
                }
            } else {
                along.Dec(LOG_1002e470(g_10f4c480 * g, side));
                if (along.Dot(side) < 0) {
                    along.x = 0;
                    along.y = 0;
                    along.z = 0;
                }
            }
            o->m_90 = along.Add(rest);
        }
    }
}
