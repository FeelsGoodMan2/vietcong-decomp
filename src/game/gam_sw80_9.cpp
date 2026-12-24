// Effects: one step of a flying particle that trails along its path points (returns 1 when it is finished).
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}
inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}
inline void V_Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        float k = 1.0f / l;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}
inline float GAM_RndRange(float a, float b) { return (float)(rand() % 1001) * 0.001f * (b - a) + a; }

struct s_GAM_eff {
    c_Vector3 m_pt[21];             // +0x000
    c_Vector3 m_dir;                // +0x0fc
    c_Vector3 m_from;               // +0x108
    c_Vector3 m_to;                 // +0x114
    c_Vector3 m_vel;                // +0x120
    c_Vector3 m_side;               // +0x12c
    int _138;
    float m_13c;                    // +0x13c
    float m_140;                    // +0x140
    float m_speed;                  // +0x144
    float m_acc;                    // +0x148
    float m_delay;                  // +0x14c
    int _150;
    int m_154;                      // +0x154, active
    int m_type;                     // +0x158
    int m_seg;                      // +0x15c
};

extern float g_10203294[];                          // top speed
extern float g_1020329c[];
extern float g_102032a4[];                          // acceleration
extern float g_102032ac[];
extern float g_102032b4[];
extern float g_102032bc[];
extern float g_102032c4[];
extern float g_102032cc[];
extern float g_102032d4[];
extern float g_102032dc[];

// STUB: GAME 0x100bcad0 vector temporaries passed differently
int GAM_EffTickOne(s_GAM_eff *e, float dt)
{
    if (!e->m_154)
        return 1;
    float f;
    if (e->m_acc > 0.0f)
        f = e->m_acc / g_102032a4[e->m_type];
    else
        f = e->m_speed / g_10203294[e->m_type];
    e->m_13c += ((g_102032c4[e->m_type] - g_102032bc[e->m_type]) * f + g_102032bc[e->m_type]) * dt;
    if (!(e->m_13c < e->m_140))
        e->m_13c = 0;
    float s = (dt * e->m_acc * 0.5f + e->m_speed) * dt;
    e->m_pt[0] = V_Add(V_Mul(e->m_vel, s), e->m_pt[0]);
    int n = e->m_seg;
    c_Vector3 d = V_Sub(e->m_pt[n + 1], e->m_pt[n]);
    c_Vector3 r = V_Sub(e->m_pt[0], e->m_pt[n + 1]);
    if (!(r.z * d.z + r.y * d.y + r.x * d.x < 0.0f)) {
        n++;
        e->m_seg = n;
        if (n == 20) {
            e->m_154 = 0;
            return 1;
        }
        e->m_dir = V_Sub(e->m_pt[n + 1], e->m_pt[n]);
        V_Normalize(&e->m_dir);
    }
    if (e->m_speed < g_10203294[e->m_type]) {
        if (!(e->m_delay > 0.0f)) {
            e->m_delay = GAM_RndRange(g_102032ac[e->m_type], g_102032b4[e->m_type]);
            e->m_acc = GAM_RndRange(g_1020329c[e->m_type], g_102032a4[e->m_type]);
        }
        e->m_speed += dt * e->m_acc;
        if (e->m_speed > g_10203294[e->m_type]) {
            e->m_speed = g_10203294[e->m_type];
            e->m_acc = 0.0f;
        }
    }
    c_Vector3 seg = V_Sub(e->m_to, e->m_from);
    c_Vector3 off = V_Sub(e->m_pt[0], e->m_to);
    if (!(off.z * seg.z + off.y * seg.y + off.x * seg.x < 0.0f)) {
        e->m_from = e->m_to;
        c_Vector3 v = V_Sub(e->m_pt[0], e->m_pt[e->m_seg]);
        c_Vector3 dir = e->m_dir;
        float k = GAM_RndRange(g_102032cc[e->m_type], g_102032d4[e->m_type])
                  + (dir.z * v.z + dir.y * v.y + dir.x * v.x);
        c_Vector3 to = V_Add(V_Mul(e->m_dir, k), e->m_pt[e->m_seg]);
        e->m_to.x = GAM_RndRange(-g_102032dc[e->m_type], g_102032dc[e->m_type]) + to.x;
        e->m_to.y = GAM_RndRange(-g_102032dc[e->m_type], g_102032dc[e->m_type]) + to.y;
        e->m_to.z = GAM_RndRange(-g_102032dc[e->m_type], g_102032dc[e->m_type]) + to.z;
        e->m_vel = V_Sub(e->m_to, e->m_from);
        V_Normalize(&e->m_vel);
        e->m_side.x = -e->m_vel.y;
        e->m_side.y = e->m_vel.x;
        e->m_side.z = 0.0f;
        e->m_side = V_Cross(e->m_vel, e->m_side);
        V_Normalize(&e->m_side);
    }
    return 0;
}
