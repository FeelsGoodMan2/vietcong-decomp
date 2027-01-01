// Hit test of the effect list; start of a walking animal.
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_GAM_eff {
    c_Vector3 m_0;
    int _0c[0x53];
    int m_158;                  // type
    int _15c;
    s_GAM_eff *m_160;
};
struct s_GAM_noiO {
    c_Vector3 m_0;
    int _0c;
    float m_10;
    int _14[8];
    s_GAM_eff *m_34;
};

extern float g_102032e4[];
extern int g_10203070;
extern float g_10203074;
extern float g_10203080;
extern int g_106ad298;

int GAM_EffRelease(s_GAM_eff *e);                   // 0x100bd430
int GAM_NoiseHit(s_GAM_noiO *o, c_Vector3 *p);      // 0x100bd760
void GAM_101d59e6(void *p);                         // 0x101d59e6

static __forceinline int V_InRange(const c_Vector3 *p, c_Vector3 c, float r)
{
    c_Vector3 d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    return d.x * d.x + d.y * d.y + d.z * d.z <= r * r;
}

static __forceinline int EffInRange(const c_Vector3 *p, c_Vector3 c, int type, float r)
{
    c_Vector3 d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float rr = g_102032e4[type];
    rr += r;
    return d.x * d.x + d.y * d.y + d.z * d.z <= rr * rr;
}

// FUNCTION: GAME 0x100be650
int GAM_100be650(s_GAM_noiO *o, c_Vector3 *pos, float r)
{
    s_GAM_eff *e, *prev;

    if (V_InRange(pos, o->m_0, o->m_10))
        GAM_NoiseHit(o, pos);

    e = o->m_34;
    if (!e)
        return 0;
    while (EffInRange(pos, e->m_0, e->m_158, r)) {
        if (GAM_EffRelease(e))
            return -1;
        o->m_34 = e->m_160;
        GAM_101d59e6(e);
        e = o->m_34;
        if (!e)
            return 0;
    }
    prev = o->m_34;
    while ((e = prev->m_160) != NULL) {
        if (EffInRange(pos, e->m_0, prev->m_158, r)) {
            if (GAM_EffRelease(e))
                return -1;
            prev->m_160 = e->m_160;
            GAM_101d59e6(e);
            if (!prev->m_160)
                break;
        }
        prev = prev->m_160;
    }
    return 0;
}

struct s_GAM_seq { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_str {
    s_GAM_seq *m_0;
    __forceinline float Len() { return (float)m_0->m_c / m_0->m_8; }
};
class c_GAM_skeScene {
public:
    int _00[2];
    s_GAM_str *m_8[5];
};
struct s_COL_obj;
__declspec(dllimport) void COL_OBJ_Release(s_COL_obj *o);

struct s_GAM_walker {
    s_COL_obj *m_0;
    float m_4;
    int _08[0x36];
    int m_e0;
    c_GAM_skeScene *m_e4;
    float m_e8;
    float m_ec;
    int m_f0, m_f4, m_f8;
    float m_fc;
    float m_100;
    float m_104;
    int m_108;
    int m_10c;
    c_Vector3 m_110;
    float m_11c;
    int m_120, m_124;
};
int GAM_Walker_Init(s_GAM_walker *w, c_Vector3 *pos, float r); // 0x100b0ad0

__forceinline double GAM_Rnd01() { return (rand() % 1001) * 0.001f; }
__forceinline float GAM_Rnd(float lo, float hi) { return (float)(GAM_Rnd01() * (hi - lo) + lo); }

// FUNCTION: GAME 0x100b12e0
int GAM_100b12e0(s_GAM_walker *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b)
{
    int i = 0;
    for (; i < g_10203070; i++) {
        c_Vector3 q;
        q.x = GAM_Rnd(-r, r) + p->x;
        q.y = GAM_Rnd(-r, r) + p->y;
        q.z = p->z;
        int res = GAM_Walker_Init(d, &q, g_10203074);
        if (!res)
            break;
        if (res != -2)
            return -1;
    }
    if (i == g_10203070 && GAM_Walker_Init(d, p, g_10203074))
        return -1;
    d->m_4 = g_10203080;
    if (!s) {
        COL_OBJ_Release(d->m_0);
        return -2;
    }
    d->m_e4 = s;
    d->m_e8 = 0;
    d->m_ec = s->m_8[0]->Len();
    d->m_f0 = 0;
    d->m_f4 = 0;
    d->m_f8 = 0;
    d->m_108 = g_106ad298;
    d->m_10c = 0;
    d->m_120 = 0;
    d->m_124 = 0;
    d->m_11c = 1.0f;
    d->m_110 = *p;
    d->m_fc = r;
    d->m_e0 = 0;
    d->m_100 = a;
    d->m_104 = b;
    return 0;
}
