// logs.dll: physics engine, whether a wheel on the ground is far enough from the direction of its axle.
#include <math.h>
#include "log_phs.h"

// log_phs.h declares M_100c8b80(c_PHS_obj *, float) as void; the original takes the wheel number and returns 0 or 1
class fs_worldB : public fs_world {
public:
    int M_100c8b80(c_PHS_obj *o, int wheel);
};

extern float g_10f4c480;
c_Vector3 operator*(float k, const c_Vector3 &a); // 0x1002e470

static __forceinline c_Vector3 AddV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 XForm(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[3] * v.x + m.m[11] * v.z + m.m[7] * v.y + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[0] * v.x + m.m[8] * v.z + m.m[4] * v.y + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[9] * v.z + m.m[5] * v.y + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[10] * v.z + m.m[6] * v.y + m.m[14]) * w;
    return r;
}

// STUB: LOGS 0x100c8b80 frame 0x1a4 vs 0x164 (matrix slot sharing), rest same shape
int fs_worldB::M_100c8b80(c_PHS_obj *o, int wheel)
{
    c_Matrix mm = o->m_do->m_nod->M_100087b0();
    c_Vector3 d = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), mm).Sub(LOG_10012a70(o->m_23c[wheel], mm));
    c_Vector3 v = o->m_90.Add(g_10f4c480 * *(c_Vector3 *)&m_30);
    if (o->m_258[wheel] > o->m_25c[wheel]) {
        c_Matrix m = o->m_do->m_nod->GetMatC();
        c_Vector3 ax = o->m_248[wheel];
        c_Vector3 pw = XForm(o->m_23c[wheel], m);
        c_Vector3 axle;
        axle = LOG_10012a70(AddV(ax, o->m_23c[wheel]), m).Sub(pw);
        c_Vector3 arm;
        arm = o->m_24c[wheel].Sub(LOG_10012a70(o->m_23c[wheel], m)).Add(o->m_25c[wheel] * axle);
        axle.Normalize();
        arm.Normalize();
        if ((float)fabs(axle.Dot(arm)) < 0.9f)
            return 1;
    }
    return 0;
}
