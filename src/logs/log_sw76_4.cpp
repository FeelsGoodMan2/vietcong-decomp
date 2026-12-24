// logs.dll: physics engine, wheels of a vehicle and the sound of the surface under them.
#include <math.h>
#include "log_phs.h"

struct s_PHS_wheelMat {
    char _00[0xe74];
    int m_e74;                  // +0xe74
};

class fs_worldW : public fs_world {
public:
    int M_100c59a0(c_PHS_obj *o, int wheel); // 0x100c59a0
    void M_100cf8d0(c_PHS_obj *o, c_Vector3 *pos, c_Vector3 *v, ulong m0, ulong m1); // 0x100cf8d0
    void M_100ca5b0x(c_PHS_obj *o);
};

extern float g_10f4c480;
c_Vector3 operator*(float k, const c_Vector3 &a); // 0x1002e470

static __forceinline c_Vector3 XForm(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

// STUB: LOGS 0x100ca5b0 frame 0x148 vs 0x188 (one matrix slot more in the original), rest matches
void fs_world::M_100ca5b0(c_PHS_obj *o)
{
    for (int k = 0; k < o->m_nWheel; k++)
        ((fs_worldW *)this)->M_100c59a0(o, k);
    c_LogNode *nod = o->m_do->m_nod;
    c_Matrix m = nod->GetMat();
    c_Vector3 c;
    c = XForm(o->m_centerAll, m);
    int mat = 0;
    ulong best = 0;
    for (int i = 0; i < o->m_nWheel; i++) {
        if (!o->m_29c[i])
            continue;
        c_Matrix mm = o->m_do->m_nod->M_100087b0();
        c_Vector3 d = LOG_10012a70(o->m_23c[i].Add(o->m_240[i]), mm).Sub(LOG_10012a70(o->m_23c[i], mm));
        c_Vector3 v = o->m_90.Add(g_10f4c480 * *(c_Vector3 *)&m_30);
        if (o->m_258[i] > o->m_25c[i]) {
            ulong prior = m_matSnd[((s_PHS_wheelMat *)o->m_29c[i])->m_e74].m_prior;
            c_Vector3 p;
            p = LOG_10012a70(o->m_23c[i], m).Sub(c);
            if (p.Dot(o->m_90) > 0.0f)
                prior += 100000;
            if (prior >= best) {
                mat = ((s_PHS_wheelMat *)o->m_29c[i])->m_e74;
                best = prior;
            }
        }
    }
    if (mat)
        ((fs_worldW *)this)->M_100cf8d0(o, &c, 0, mat, 0);
}
