#include <windows.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    float Dot(c_Vector3 b) const;                   // 0x10041d20
};
inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

class c_GAM_drv66c {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual c_Vector3 *GetCam();        // +0x70
};
extern c_GAM_drv66c *g_1077748c;

struct s_GAM_eff {
    unsigned char _00[0x154];
    int m_154;
    int _158[2];
    s_GAM_eff *m_next;              // +0x160
};

struct s_GAM_effOwner {
    c_Vector3 m_0;
    int _0c[2];
    float m_14;                     // radius
    float m_18;
    float m_1c;                     // restart delay
    float m_20;
    int m_24;                       // state
    int _28;
    int m_2c;                       // flags
    int _30;
    s_GAM_eff *m_34;
};

struct s_GAM_noiO;

extern c_Vector3 g_106abc00[];
extern unsigned int g_106ad28c;

int GAM_EffTickOne(s_GAM_eff *e, float dt);                 // 0x100bcad0
int GAM_EffRelease(s_GAM_eff *e);                           // 0x100bd430
int GAM_NoiseHit(s_GAM_noiO *o, c_Vector3 *p);              // 0x100bd760
void GAM_101d59e6(void *p);                                 // 0x101d59e6

static __forceinline int GAM_NearestPos66(const c_Vector3 *pos, c_Vector3 *out, float best)
{
    int idx = -1;
    for (int i = 0; i < (int)g_106ad28c; i++) {
        c_Vector3 d = *pos - g_106abc00[i];
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (idx < 0 || d2 < best) {
            best = d2;
            idx = i;
        }
    }
    if (idx >= 0) {
        *out = g_106abc00[idx];
        if (pos)
            return 1;
    }
    return 0;
}

// STUB: GAME 0x100be190 vector temps and x87 order of the distance, logic complete
int GAM_EffOwnerTick(s_GAM_effOwner *o, float dt)
{
    if (o->m_24 == 0) {
        c_Vector3 target;
        if (o->m_2c & 2) {
            if (!GAM_NearestPos66(&o->m_0, &target, dt)) {
                target.x = 1e10f;
                target.y = 1e10f;
                target.z = 1e10f;
            }
        } else
            target = *g_1077748c->GetCam();
        float r = o->m_14;
        c_Vector3 d = target - o->m_0;
        if (r * r < d.Dot(d))
            return 0;
        return GAM_NoiseHit((s_GAM_noiO *)o, &target);
    }
    if (o->m_24 == 1) {
        s_GAM_eff *e = o->m_34;
        if (e) {
            for (; e; e = e->m_next)
                if (e->m_154 == 1 && GAM_EffTickOne(e, dt) < 0)
                    return -3;
            e = o->m_34;
            while (e && !e->m_154) {
                if (GAM_EffRelease(e))
                    return -4;
                o->m_34 = e->m_next;
                GAM_101d59e6(e);
                e = o->m_34;
            }
            if (e) {
                s_GAM_eff **pp = &o->m_34->m_next;
                while (*pp) {
                    s_GAM_eff *q = *pp;
                    if (!q->m_154) {
                        if (GAM_EffRelease(q))
                            return -4;
                        *pp = q->m_next;
                        GAM_101d59e6(q);
                        if (!*pp)
                            break;
                    }
                    pp = &(*pp)->m_next;
                }
            }
        }
        if (!o->m_34) {
            o->m_24 = 2;
            return 1;
        }
        o->m_18 += dt;
        if (o->m_18 >= 0.75f && (o->m_2c & 1)) {
            o->m_2c &= ~1;
            return 2;
        }
        return 0;
    }
    if (o->m_1c > 0.0f) {
        o->m_20 += dt;
        if (o->m_20 >= o->m_1c) {
            if (o->m_2c & 2) {
                c_Vector3 target;
                if (GAM_NearestPos66(&o->m_0, &target, dt)) {
                    c_Vector3 d = target - o->m_0;
                    if (d.x * d.x + d.y * d.y + d.z * d.z > 100.0f * 100.0f)
                        o->m_24 = 0;
                } else
                    o->m_24 = 0;
            } else {
                c_Vector3 d = *g_1077748c->GetCam() - o->m_0;
                if (d.x * d.x + d.y * d.y + d.z * d.z > 100.0f * 100.0f)
                    o->m_24 = 0;
            }
        }
    }
    return 1;
}
