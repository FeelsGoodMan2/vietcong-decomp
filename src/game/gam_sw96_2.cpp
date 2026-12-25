// Swarm 96, part 2: animal that walks along the way points, tick.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline float LenSq() const { return x * x + y * y + z * z; }
    __forceinline void Norm()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
    __forceinline void Zero()
    {
        x = 0;
        y = 0;
        z = 0;
    }
};
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
// (a x b) x a, the part of b square to a
__forceinline c_Vector3 V_Square(const c_Vector3 &a, const c_Vector3 &b)
{
    float cx = b.z * a.y - b.y * a.z;
    float cy = b.x * a.z - b.z * a.x;
    float cz = b.y * a.x - b.x * a.y;
    c_Vector3 r;
    r.x = cy * a.z - cz * a.y;
    r.y = cz * a.x - cx * a.z;
    r.z = cx * a.y - cy * a.x;
    return r;
}

class c_GAM_vec {
public:
    float Dot(float a, float b, float c);           // 0x10041d20
    float x, y, z;
};
__forceinline float V_LenSqCall(c_Vector3 v) { return ((c_GAM_vec *)&v)->Dot(v.x, v.y, v.z); }

class c_GAM_mat44 {
public:
    void Identity();                                // 0x10029b70
    c_GAM_mat44 &operator*=(const c_GAM_mat44 &b);  // 0x10031e70
    void SetRotZ(float a);                          // 0x100b31e0
    __forceinline void IdentityI()
    {
        memset(m, 0, sizeof m);
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
    float m[4][4];
};
__forceinline c_Vector3 GAM_MatMul(const c_Vector3 &v, const c_GAM_mat44 *m)
{
    c_Vector3 r;
    float w = 1.0f / (m->m[0][3] * v.x + m->m[1][3] * v.y + m->m[2][3] * v.z + m->m[3][3]);
    r.x = (m->m[0][0] * v.x + m->m[1][0] * v.y + m->m[2][0] * v.z + m->m[3][0]) * w;
    r.y = (m->m[0][1] * v.x + m->m[1][1] * v.y + m->m[2][1] * v.z + m->m[3][1]) * w;
    r.z = (m->m[0][2] * v.x + m->m[1][2] * v.y + m->m[2][2] * v.z + m->m[3][2]) * w;
    return r;
}

struct s_COL_past_info;
struct s_COM_COL_sphdo;
class c_cface;
struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_GAM_colShape { int _00[3]; float m_c; };   // +0x0c radius
struct s_COL_obj { int _00[2]; s_GAM_colShape *m_8; c_Vector3 m_c; c_Vector3 m_18; }; // position, move
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float a, s_COM_COL_sphdo *s, char *n);
__declspec(dllimport) unsigned long COM_COL_GetSphereCollisionsMinZNormal(s_sphere *s, float z, c_cface **f);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
void GAM_100b3060(const float *v, float *m);        // 0x100b3060

struct s_GAM_seq { int _00[2]; float m_8; unsigned int m_c; }; // frame rate, number of frames
struct s_GAM_str {
    s_GAM_seq *m_0;
    __forceinline float Len() { return (float)m_0->m_c / m_0->m_8; }
};
__declspec(dllimport) void COM_WP_GetPos(short i, c_Vector3 *p);
// States: 0 stands, 1 walks, 2 dead
struct s_GAM_fxA {
    s_COL_obj *m_0;
    float m_4;                      // speed
    float m_8;                      // falling speed
    unsigned long m_c;              // sound to play
    unsigned short m_10[100];       // way points
    int m_d8;                       // present one
    int m_dc;                       // last one
    s_COL_obj *m_e0;                // body
    int _e4;
    float m_e8;                     // animation time
    float m_ec;                     // animation length
    float m_f0;                     // time in this state
    float m_f4;                     // length of this state
    float m_f8;                     // time to the next turn
    float m_fc;                     // how far from home
    float m_100;                    // distance it notices
    float m_104;                    // added to m_fc when afraid
    int m_108;                      // state
    unsigned int m_10c;             // afraid
    c_Vector3 m_110;                // home
    c_Vector3 m_11c;                // direction
    c_Vector3 m_128;                // up
    c_Vector3 m_134;                // dead: speed
    c_Vector3 m_140;                // dead: turning
};
int GAM_WayPathTo(s_GAM_fxA *p, c_Vector3 *to);     // 0x100b0b90
int GAM_100b0d20(s_GAM_fxA *p, float dt, int fix);  // 0x100b0d20

extern int g_106ad28c;              // number of
extern c_Vector3 g_106abc00[];      // things to be afraid of
extern float g_106ad244;
extern unsigned int g_106ad298, g_102030cc;
extern unsigned long g_102030c4;
extern int g_10203070;
extern float g_10203074, g_10203078, g_10203088, g_1020308c, g_10203090, g_10203094, g_10203098, g_1020309c, g_102030a0;
extern float g_102030a4, g_102030a8, g_102030ac, g_102030b0, g_102030b4, g_102030b8, g_102030bc, g_102030c0;

__forceinline float GAM_Rnd01() { return (rand() % 1001) * 0.001f; }
__forceinline float GAM_Rnd(float lo, float hi) { return GAM_Rnd01() * (hi - lo) + lo; }
__forceinline float GAM_Abs(float f) { return f < 0.0f ? -f : f; }
// slows v down by q without turning it round
__forceinline void GAM_Friction(c_Vector3 *v, float q)
{
    c_Vector3 f;
    f.x = -v->x;
    f.y = -v->y;
    f.z = -v->z;
    float l = f.LenSq();
    if (l > 0.0f) {
        l = 1.0f / (float)sqrt(l);
        f.x = f.x * l * q;
        f.y = f.y * l * q;
        f.z = f.z * l * q;
        v->x += f.x;
        v->y += f.y;
        v->z += f.z;
        if (V_Dot(*v, f) > 0.0f)
            v->Zero();
    }
}

__forceinline void GAM_ObjTick(s_COL_obj *o) { COL_OBJ_DoTick(o, 1.0f, 0, 0, 0, 0); }
__forceinline int GAM_OnGround(s_COL_obj *o, float k)
{
    s_sphere s;
    float r = (1.0f - k) * o->m_8->m_c;
    s.m_0.x = o->m_c.x;
    s.m_0.y = o->m_c.y;
    s.m_0.z = o->m_c.z - (r + r);
    s.m_c = k * o->m_8->m_c;
    return COM_COL_GetSphereCollisionsMinZNormal(&s, 0.64f, 0) == 1;
}
__forceinline void GAM_FxSound(s_COL_obj *o, unsigned long id)
{
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(&o->m_c, 1, 0), 1, 0, 0x80000000, 0, 0);
}
// the state lasts t seconds, rounded down to a whole number of animation loops from the present frame on
__forceinline float GAM_WholeLoops(float t, float len, float at, float speed)
{
    float r = t;
    while (r > len)
        r -= len;
    return (t - (r - (len - at * speed))) / speed;
}
// the body flies, falls and slides
__forceinline void GAM_FxDead(s_COL_obj *o, c_Vector3 *vel, c_Vector3 *rot, c_Vector3 *dir, c_Vector3 *up, float dt,
                              const float &scale, float turn, float ground, const float &fric, const float &spin, const float &spin2)
{
    c_Vector3 v, w;
    c_GAM_mat44 m;
    float f;
    o->m_18.x = vel->x / scale * dt;
    o->m_18.y = vel->y / scale * dt;
    o->m_18.z = vel->z / scale * dt;
    v.x = o->m_18.x + o->m_c.x;
    v.y = o->m_18.y + o->m_c.y;
    v.z = o->m_18.z + o->m_c.z;
    GAM_ObjTick(o);
    w = V_Sub(o->m_c, v);
    vel->x += w.x / dt * scale;
    vel->y += w.y / dt * scale;
    vel->z += w.z / dt * scale;
    f = dt / turn;
    v.x = f * rot->x;
    v.y = f * rot->y;
    v.z = f * rot->z;
    GAM_100b3060(&v.x, &m.m[0][0]);
    *dir = GAM_MatMul(*dir, &m);
    v = GAM_MatMul(*up, &m);
    *up = V_Square(*dir, v);
    dir->Norm();
    up->Norm();
    if (GAM_OnGround(o, ground)) {
        GAM_Friction(vel, fric * scale * dt);
        if (rot->x != 0.0f || rot->y != 0.0f) {
            up->x = 0;
            up->y = 0;
            up->z = 1.0f;
            rot->x = 0;
            rot->y = 0;
            *dir = V_Square(*up, *dir);
            dir->Norm();
        }
        GAM_Friction(rot, spin * spin2 * scale * dt);
    } else
        vel->z += -10.0f * scale * dt;
}
class c_GAM_vec3f {
public:
    c_Vector3 Sub(c_Vector3 b) const;               // 0x100249b0
    float x, y, z;
};
__forceinline float V_LenSqTwice(const c_Vector3 *a, const c_Vector3 *b)
{
    return ((c_GAM_vec3f *)a)->Sub(*b).LenSq();
}
// between lo and hi or between -hi and -lo
__forceinline float GAM_RndRing(float lo, float hi)
{
    if (GAM_Rnd01() < 0.5f)
        return GAM_Rnd(-hi, -lo);
    return GAM_Rnd(lo, hi);
}
__forceinline float GAM_RndRingNear(float cur, float lo, float hi)
{
    float best = GAM_RndRing(lo, hi);
    for (int i = 0; i < 4; i++) {
        float f = GAM_RndRing(lo, hi);
        if (GAM_Abs(cur - f) < GAM_Abs(cur - best))
            best = f;
    }
    return best;
}
__forceinline void GAM_FxARun(s_GAM_fxA *o)
{
    o->m_10c = 1;
    o->m_108 = 1;
    o->m_f0 = 0;
    o->m_f4 = GAM_Rnd(g_10203098, g_1020309c);
    o->m_f4 = GAM_WholeLoops(o->m_f4, o->m_ec, o->m_e8, g_102030b0);
}
__forceinline void GAM_FxAStep(s_GAM_fxA *o, float dt)
{
    o->m_e8 += dt;
    if (!(o->m_e8 * g_102030b0 < o->m_ec))
        o->m_e8 = 0;
}

// STUB: GAME 0x100b1740 stack slots of the vector and matrix temporaries; emutest OK 141/150 branches
int GAM_FxTickA(s_GAM_fxA *o, float dt)
{
    int i, best;
    float f, bestDist;
    c_Vector3 d, p, v;
    if (o->m_108 != 2) {
        c_Vector3 *pos = &o->m_0->m_c;
        best = -1;
        for (i = 0; i < g_106ad28c; i++) {
            f = V_LenSqTwice(pos, &g_106abc00[i]);
            if (best < 0 || f < bestDist) {
                bestDist = f;
                best = i;
            }
        }
        if (best >= 0 && pos) {
            v = g_106abc00[best];
            d = V_Sub(v, o->m_0->m_c);
        } else {
            d.x = 1e10f;
            d.y = 1e10f;
            d.z = 1e10f;
        }
        if (!(o->m_100 * o->m_100 < d.LenSq())) {
            if (!o->m_10c) {
                GAM_FxARun(o);
                o->m_fc += o->m_104;
            } else {
                o->m_f0 += dt;
                if (!(o->m_f0 < o->m_f4))
                    GAM_FxARun(o);
            }
        } else {
            if (o->m_10c) {
                o->m_10c = 0;
                o->m_fc -= o->m_104;
            }
            o->m_f0 += dt;
            if (o->m_f0 > o->m_f4) {
                o->m_f0 = 0;
                o->m_f4 = GAM_Rnd(g_10203090, g_10203094);
                o->m_108 = (int)(GAM_Rnd((float)g_106ad298, (float)g_102030cc) + 0.5f);
                if (o->m_108 == 0) {
                    o->m_e8 = 0;
                    o->m_f8 = GAM_Rnd(g_102030a8, g_102030ac);
                    if (GAM_Rnd01() < 0.4f)
                        GAM_FxSound(o->m_0, g_102030c4);
                } else if (o->m_108 == 1) {
                    f = o->m_f4;
                    while (f > o->m_ec)
                        f -= o->m_ec;
                    o->m_f4 = o->m_f4 - f;
                    o->m_f4 /= g_102030b0;
                }
            }
        }

        if (o->m_108 == 0) {
            o->m_f8 -= dt;
            if (!(o->m_f8 > 0.0f)) {
                c_GAM_mat44 m, r;
                m.IdentityI();
                f = GAM_Rnd(g_10203088, g_1020308c);
                r.Identity();
                r.SetRotZ(f);
                m *= r;
                o->m_11c = GAM_MatMul(o->m_11c, &m);
                o->m_f8 = GAM_Rnd(g_102030a8, g_102030ac);
            }
            if (o->m_e8 > 0.0f)
                GAM_FxAStep(o, dt);
            return 0;
        }
        if (o->m_108 != 1)
            return 0;
        if (o->m_10c) {
            // runs away: a new way at the end of the old one or if that leads to what it is afraid of
            if (o->m_d8 != o->m_dc) {
                o->m_10c++;
                if (o->m_10c > 3)
                    goto move;
                COM_WP_GetPos(o->m_10[o->m_d8 + 1], &p);
                p.z = 0;
                v = V_Sub(p, o->m_0->m_c);
                if (!(V_Dot(v, d) > 0.0f))
                    goto move;
            }
            float tx, ty;
            f = -((g_102030a4 + g_102030a0) / ((float)sqrt(d.LenSq()) * 2.0f));
            tx = f * d.x;
            ty = f * d.y;
            for (i = 0; i < g_10203070; i++) {
                p.x = GAM_RndRingNear(tx, g_102030a0, g_102030a4) + o->m_0->m_c.x;
                p.y = GAM_RndRingNear(ty, g_102030a0, g_102030a4) + o->m_0->m_c.y;
                p.z = o->m_0->m_c.z;
                v = V_Sub(p, o->m_110);
                if (!(o->m_fc * o->m_fc < v.LenSq()))
                    break;
            }
            if (i == g_10203070)
                p = o->m_110;
            if (GAM_WayPathTo(o, &p))
                return 0;
        } else if (o->m_d8 == o->m_dc) {
            for (i = 0; i < g_10203070; i++) {
                p.x = GAM_RndRing(g_102030a0, g_102030a4) + o->m_0->m_c.x;
                p.y = GAM_RndRing(g_102030a0, g_102030a4) + o->m_0->m_c.y;
                p.z = o->m_0->m_c.z;
                v = V_Sub(p, o->m_110);
                if (!(o->m_fc * o->m_fc < v.LenSq()))
                    break;
            }
            if (i == g_10203070)
                p = o->m_110;
            if (GAM_WayPathTo(o, &p))
                return 0;
        }
    move:
        p = o->m_0->m_c;
        // it only gets on during the first part of the animation
        if (GAM_100b0d20(o, dt, g_102030b4 * o->m_ec > g_102030b0 * o->m_e8 ? 0 : 3))
            return -1;
        if (o->m_c && !(g_102030b4 * o->m_ec > g_102030b0 * o->m_e8)) {
            GAM_FxSound(o->m_0, o->m_c);
            o->m_c = 0;
        }
        v = V_Sub(o->m_0->m_c, p);
        if (v.x == 0.0f && v.y == 0.0f) {
            if (o->m_e8 > 0.0f)
                GAM_FxAStep(o, dt);
            return 0;
        }
        o->m_11c = v;
        GAM_FxAStep(o, dt);
        return 0;
    }

    if (!o->m_e0)
        return -10;
    GAM_FxDead(o->m_e0, &o->m_134, &o->m_140, &o->m_11c, &o->m_128, dt, g_102030b8, g_106ad244, g_10203078, g_102030bc,
               g_10203074, g_102030c0);
    return 0;
}
