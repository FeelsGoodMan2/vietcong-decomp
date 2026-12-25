// logs.dll: physics engine, an object with an own drag per axis turns into the direction it wants to point in (a weather vane).
#include <math.h>
#include "log_phs.h"

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

// log_phs.h has some fields as int that hold floats
#define DENSITY(o) (*(float *)&(o)->m_39c)
#define F400(o) (*(float *)&(o)->m_400)
#define F404(o) (*(float *)&(o)->m_404)

// slows down the turning around every force point; e is the drag, never more than what stops it within the step
#define SLOW(v, e) \
    { \
        float x = e; \
        if (x * g_10f4c480 > v) \
            x = v / g_10f4c480; \
        if (!(v > 0.0f)) \
            x = 0.0f; \
        o->m_forceVal[i] -= x * g_10f4c480; \
    }

// With m_3b4: turns the object's third axis towards the direction m_3b8 and makes the sounds of both ends; all turning gets slower.
// STUB: LOGS 0x100d3090 complete; registers, stack layout and scheduling
void fs_world::M_100d3090(c_PHS_obj *o)
{
    int i;
    if (o->m_3b4 == 1) {
        c_Matrix m = o->m_do->m_nod->GetMatC();
        c_Vector3 c = V_PointC(o->m_centerAll, m);
        c_Vector3 az = *(c_Vector3 *)&o->m_rot[6];
        c_Vector3 pz = V_PointC(V_AddR(az, o->m_centerAll), m);
        c_Vector3 dir = o->m_3b8;
        c_Vector3 ax = *(c_Vector3 *)&o->m_rot[0];
        c_Vector3 dx = V_SubR(V_PointC(V_AddR(ax, o->m_centerAll), m), c);
        c_Vector3 ay = *(c_Vector3 *)&o->m_rot[3];
        c_Vector3 dy = V_SubR(V_PointC(V_AddR(ay, o->m_centerAll), m), c);
        c_Vector3 dz = V_SubR(pz, c);
        V_Norm(&dir);
        dz.Normalize();
        float cs = dir.Dot(dz);
        float angle;
        if (!(cs < 1.0f))
            angle = 0;
        else if (!(cs > -1.0f))
            angle = 3.14159274f;
        else
            angle = (float)acos(cs);
        c_Vector3 axis = dir.Cross(dz);
        if (axis.Length() > 0.001f) {
            axis.Normalize();
            c_Vector3 t = dz.Cross(axis);
            dx.Normalize();
            dy.Normalize();
            // the way to go, split along the axes of the object
            c_Vector3 tx = LOG_1002e470(t.Dot(dx), dx);
            c_Vector3 ty = LOG_1002e470(t.Dot(dy), dy);
            c_Vector3 tz = t.Sub(tx).Sub(ty);
            c_Vector3 f = LOG_1002e470((angle * F400(o) * 0.318309873f + o->m_3f4.x) * o->m_3f4.y, tx).Add(LOG_1002e470(o->m_3f4.z, ty)).Add(LOG_1002e470(1.0f, tz));
            AddMomentum(o, &f, &pz, g_10f4c480);
            f = f.Neg();
            AddMomentum(o, &f, &c, g_10f4c480);
        }
        for (i = 0; i < o->m_nForce; i++) {
            float v = o->m_forceVal[i];
            SLOW(v, ((float)fabs(cs) * F404(o) + o->m_3a4) * (v * v) * DENSITY(o) / (o->m_8c * 3.0f) + 0.15f);
        }
        c_Vector3 p1 = c.Add(LOG_1002e470(o->m_radiusAll, *(c_Vector3 *)&o->m_rot[0]));
        c_Vector3 p2 = c.Sub(LOG_1002e470(o->m_radiusAll, *(c_Vector3 *)&o->m_rot[0]));
        M_100cf8d0(o, &p1, 0, 8, 0);
        M_100cf8d0(o, &p2, 0, 0, 8);
    } else {
        for (i = 0; i < o->m_nForce; i++) {
            float v = o->m_forceVal[i];
            SLOW(v, v * v * o->m_3a4 * DENSITY(o) / (o->m_8c * 3.0f) + 0.05f);
        }
    }
}
