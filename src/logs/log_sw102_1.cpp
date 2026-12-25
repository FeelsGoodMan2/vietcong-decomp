// logs.dll: physics engine, drag and buoyancy of an object in water or wind.
#include <math.h>
#include "log_phs.h"

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

#define GRAVITY (*(c_Vector3 *)&m_30)

// log_phs.h has some fields as int that hold floats
// density of the medium around the object
#define DENSITY(o) (*(float *)&(o)->m_39c)

// force along one axis: quadratic in the speed, with its sign
__forceinline float Drag(c_PHS_obj *o, float k, float speed, float mass)
{
    float r = (float)fabs(k * DENSITY(o) * speed * speed / mass);
    if (speed < 0.0f)
        r = -r;
    return r;
}

// volume of the part of the ball m_398 that is m_3a0 deep in the medium
#define CAP(o) (((o)->m_398 * 3.0f - (o)->m_3a0) * (o)->m_3a0 * (o)->m_3a0 * 3.14159274f * 0.333333343f)

// Acceleration of o by the medium around it, which moves with the speed m_3a8 (m_3a0 = how deep the object is in it).
// With m_3b4 and while moving there is one drag factor per object axis (m_3e8), otherwise only m_3a4.
// STUB: LOGS 0x100d2530 complete; registers, stack layout and scheduling
c_Vector3 fs_world::Accel(c_PHS_obj *o)
{
    float mass;
    if (o->m_massAll > 0.001f)
        mass = o->m_massAll;
    else
        mass = 0.05f;

    float k;
    if (o->m_3b4 == 1) {
        if (V_LenX(o->m_90) > 0.01f) {
            c_Matrix m = o->m_do->m_nod->GetMatC();
            c_Vector3 ax = *(c_Vector3 *)&o->m_rot[0];
            c_Vector3 d0 = V_SubR(V_PointC(V_AddR(ax, o->m_centerAll), m), V_PointC(o->m_centerAll, m));
            c_Vector3 ay = *(c_Vector3 *)&o->m_rot[3];
            c_Vector3 d1 = V_SubR(V_PointC(V_AddR(ay, o->m_centerAll), m), V_PointC(o->m_centerAll, m));
            c_Vector3 d2 = V_Cross(d0, d1);
            c_Vector3 v = o->m_90;
            V_Norm(&d0);
            d1.Normalize();
            d2.Normalize();
            v.Normalize();
            // three results the original does not use
            v.Dot(d2);
            v.Dot(d1);
            v.Dot(d0);
            v = o->m_3a8.Sub(o->m_90);
            float a0 = v.Dot(d0);
            float a1 = v.Dot(d1);
            float a2 = v.Dot(d2);
            float f0 = Drag(o, o->m_3e8.x, a0, mass);
            float f1 = Drag(o, o->m_3e8.y, a1, mass);
            float f2 = Drag(o, o->m_3e8.z, a2, mass);
            float vol = CAP(o);
            c_Vector3 sum = LOG_1002e470(f0, d0).Add(LOG_1002e470(f1, d1)).Add(LOG_1002e470(f2, d2));
            sum.Dot(v);
            v = LOG_1002e470(f0, d0).Add(LOG_1002e470(f1, d1)).Add(LOG_1002e470(f2, d2)).Sub(LOG_1002e470(vol * DENSITY(o) / o->m_mass, GRAVITY));
            return v;
        }
        k = o->m_3a4;
    } else {
        k = o->m_3a4;
    }

    c_Vector3 v = o->m_3a8.Sub(o->m_90);
    float f = v.Dot(v) * DENSITY(o) * k / (mass * 3.0f);
    float l = v.Length();
    // not more than what stops the relative motion within one step
    if (f * g_10f4c480 > l)
        f = l / g_10f4c480;
    if (l > 0.0f) {
        v.x /= l;
        v.y /= l;
        v.z /= l;
    } else {
        f = 0;
    }
    return LOG_1002e470(f, v).Add(LOG_1002e470(-(CAP(o) * DENSITY(o) / o->m_mass), GRAVITY));
}
