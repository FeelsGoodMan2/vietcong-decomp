// logs.dll: settling a physics object at once and putting it to sleep.
#include "log_phs.h"

class c_PHS_engine : public fs_world {
public:
    void M_100d3d00(c_PHS_obj *o); // 0x100d3d00
};

static inline c_Vector3 V_Scaled(const c_Vector3 &v, float k)
{
    c_Vector3 r;
    r.x = v.x * k;
    r.y = v.y * k;
    r.z = v.z * k;
    return r;
}

static inline c_Vector3 V_Minus(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 V_Negated(const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

// STUB: LOGS 0x100d3d00 x87 scheduling and temporaries (frame 12 B smaller); emutest OK
void c_PHS_engine::M_100d3d00(c_PHS_obj *o)
{
    // gravity, scaled to the length 2
    c_Vector3 g = *(c_Vector3 *)&m_30;
    float k = 2.0f / (float)sqrt(g.x * g.x + g.y * g.y + g.z * g.z);
    g.x *= k;
    g.y *= k;
    g.z *= k;
    MoveObj(o, V_Scaled(g, 0.001f), 0, 0, 0, 0, 0);
    float angle = 1.5707964f;
    for (int i = 0; i < 80; i++) {
        c_Vector3 hit, n;
        int tries;
        for (tries = 5; MoveObj(o, g, &hit, &n, 0, 0, 0) >= 1.0f && tries > 0; tries--)
            ;
        if (tries <= 0)
            break;
        float l = (float)sqrt(n.z * n.z + n.y * n.y + n.x * n.x);
        if (l > 0.0f) {
            float s = 1.0f / l;
            n.x *= s;
            n.y *= s;
            n.z *= s;
        }
        MoveObj(o, V_Scaled(n, 0.03f), 0, 0, 0, 0, 0);
        o->m_nForce = 0;
        o->m_do->m_nod->UpdateC();
        c_Matrix m = o->m_do->m_nod->m_mat;
        c_Vector3 p = LOG_10012a70(o->m_centerAll, m);
        c_Vector3 r = V_Negated(V_Minus(hit, p));
        o->AddForceW(r.Cross(n), angle);
        TurnObj(o, 1.0f, 0, 0, 0, 0, 0);
        angle *= 0.83333331f;
    }
    MoveObj(o, g, 0, 0, 0, 0, 0);
    o->m_4 = 1;
    if (m_all == o)
        m_all = o->m_allNext;
    if (o->m_allPrev)
        o->m_allPrev->m_allNext = o->m_allNext;
    if (o->m_allNext)
        o->m_allNext->m_allPrev = o->m_allPrev;
    o->m_allNext = 0;
    o->m_allPrev = 0;
    o->m_90.x = 0;
    o->m_90.y = 0;
    o->m_90.z = 0;
    o->m_nForce = 0;
    o->m_1e0 = 1.0f;
}
