// logs.dll physics: correction turning of a vehicle from the wheel normals
#include "log_phs.h"

extern "C" double __cdecl fabs(double);

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

class fs_worldC {
public:
    c_Vector3 M_100c9020(c_PHS_obj *o); // 0x100c9020

    bool OnGround(c_PHS_obj *o, int wheel);
};

static __forceinline c_Vector3 AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 t;
    t.x = b.x + a.x;
    t.y = b.y + a.y;
    t.z = b.z + a.z;
    return t;
}

// works out more than it needs, as the other inline copies
__forceinline bool fs_worldC::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 p = AddV(o->m_23c[wheel], o->m_240[wheel]);
    c_Vector3 dir = LOG_10012a70(p, m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, *(c_Vector3 *)((char *)this + 0x30)));
    return o->m_258[wheel] > o->m_25c[wheel];
}

static __forceinline c_Vector3 NormV(c_Vector3 v)
{
    float l = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (l > 0.0f) {
        float k = 1.0f / l;
        v.x = v.x * k;
        v.y = v.y * k;
        v.z = v.z * k;
    }
    return v;
}
static __forceinline c_Vector3 CrossV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 t;
    t.x = b.z * a.y - b.y * a.z;
    t.y = b.x * a.z - b.z * a.x;
    t.z = b.y * a.x - b.x * a.y;
    return t;
}
static __forceinline c_Vector3 MulV(const c_Vector3 &a, float f)
{
    c_Vector3 t;
    t.x = a.x * f;
    t.y = a.y * f;
    t.z = a.z * f;
    return t;
}

// STUB: LOGS 0x100c9020 complete; frame slots and scheduling
c_Vector3 fs_worldC::M_100c9020(c_PHS_obj *o)
{
    c_Vector3 sum;
    sum.x = 0;
    sum.y = 0;
    sum.z = 0;
    int cnt = 0;
    for (int i = 0; i < o->m_nWheel; i++) {
        if (OnGround(o, i)) {
            c_Vector3 w = o->m_250[i];
            sum.x += w.x;
            cnt++;
            sum.y += w.y;
            sum.z += w.z;
        }
    }
    if (!cnt)
        return sum;

    c_Vector3 neg;
    neg.x = -sum.x;
    neg.y = -sum.y;
    neg.z = -sum.z;
    float c = (float)cnt;
    sum.x = neg.x / c;
    sum.y = neg.y / c;
    sum.z = neg.z / c;
    sum = NormV(sum);
    c_Vector3 g = NormV(*(c_Vector3 *)((char *)this + 0x30));
    float dot = g.z * sum.z + g.y * sum.y + g.x * sum.x;
    if (fabs(dot) < 0.5f)
        dot = 1.0f;
    return MulV(CrossV(sum, g), (1.0f - dot) * 1.2f);
}
