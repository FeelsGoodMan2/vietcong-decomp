// Swarm 96, part 4: animal running about in the level, tick.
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
struct s_GAM_fxAnims { int _00[2]; s_GAM_str *m_8[4]; };
// States: 0-2 idle, 3 walks, 4 flees, from 5 on dead
struct s_GAM_fxC {
    s_COL_obj *m_0;
    s_GAM_fxAnims *m_4;
    c_Vector3 m_8;                  // home
    c_Vector3 m_14;                 // direction
    c_Vector3 m_20;                 // up
    c_Vector3 m_2c;                 // direction in which it was blocked
    c_Vector3 m_38;                 // what it is afraid of
    float m_44;                     // how far from home
    float m_48;                     // speed
    float m_4c;                     // falling speed
    float m_50;                     // animation time
    float m_54;                     // animation length
    float m_58;                     // animation speed
    float m_5c;                     // time left in this state
    float m_60;                     // time to the next change of direction
    float m_64;                     // time it stays afraid
    int _68;
    float m_6c;                     // distance it notices
    float m_70;                     // added to m_44 when afraid
    int m_74;                       // state
    int m_78;                       // afraid
    int m_7c;                       // found no way out
    c_Vector3 m_80;                 // dead: speed
    c_Vector3 m_8c;                 // dead: turning
};

extern int g_106ad28c;              // number of
extern c_Vector3 g_106abc00[];      // things to be afraid of
extern int g_1020315c, g_10203160, g_10203164;
extern float g_10203168, g_1020316c, g_10203170, g_10203174, g_10203178, g_1020317c, g_10203180;
extern float g_10203184, g_10203188, g_1020318c, g_10203190, g_10203194, g_10203198, g_1020319c;
extern float g_102031a0, g_102031c0, g_102031c4, g_102031c8, g_102031cc, g_102031d0;
extern float g_106ad240;
extern float g_102031a4[5];

__forceinline float GAM_Rnd01() { return (rand() % 1001) * 0.001f; }
__forceinline float GAM_Rnd(float lo, float hi) { return GAM_Rnd01() * (hi - lo) + lo; }
__forceinline float GAM_Abs(float f) { return f < 0.0f ? -f : f; }
// the one of n random numbers that is nearest to cur
__forceinline float GAM_RndNear(float cur, float lo, float hi, int n)
{
    float d = hi - lo;
    float best = GAM_Rnd01() * d + lo;
    for (int i = 1; i < n; i++) {
        float f = GAM_Rnd01() * d + lo;
        if (GAM_Abs(cur - f) < GAM_Abs(cur - best))
            best = f;
    }
    return best;
}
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
// no free direction found: along the obstacle, to one side or the other
__forceinline void GAM_FxAlong(s_GAM_fxC *o)
{
    if (o->m_2c.LenSq() > 1e-5f) {
        o->m_14.y = o->m_2c.x;
        o->m_14.x = -o->m_2c.y;
    }
    if (GAM_Rnd01() < 0.5f) {
        c_Vector3 r;
        r.x = -o->m_14.x;
        r.y = -o->m_14.y;
        r.z = -o->m_14.z;
        o->m_14 = r;
    }
    o->m_7c = 1;
}

// STUB: GAME 0x100b7390 stack slots of the vector and matrix temporaries; emutest OK 172/193 branches
int GAM_FxTickC(s_GAM_fxC *o, float dt)
{
    int i, best;
    float f, bestDist;
    c_Vector3 v, fear;
    if (o->m_74 >= 5 && o->m_74 <= 7) {
        o->m_50 += dt;
        f = o->m_54 - o->m_54 * 0.1f;
        if (!(o->m_50 * o->m_58 < f))
            o->m_50 = f;
        GAM_FxDead(o->m_0, &o->m_80, &o->m_8c, &o->m_14, &o->m_20, dt, g_102031c8, g_106ad240, g_10203178, g_102031cc, g_10203174, g_102031d0);
        return 0;
    }

    if (o->m_64 > 0.0f)
        o->m_64 -= dt;
    c_Vector3 *pos = &o->m_0->m_c;
    best = -1;
    for (i = 0; i < g_106ad28c; i++) {
        f = V_LenSqCall(V_Sub(*pos, g_106abc00[i]));
        if (best < 0 || f < bestDist) {
            best = i;
            bestDist = f;
        }
    }
    if (best >= 0 && pos)
        fear = g_106abc00[best];
    else {
        fear.x = 1e10f;
        fear.y = 1e10f;
        fear.z = 1e10f;
    }
    f = o->m_6c;
    if (!(f * f < V_LenSqCall(V_Sub(fear, o->m_0->m_c)))) {
        if (!o->m_78)
            o->m_44 += o->m_70;
        o->m_38 = fear;
        o->m_78 = 1;
    } else if (o->m_64 > 0.0f) {
        if (!o->m_78)
            o->m_44 += o->m_70;
        o->m_78 = 1;
        fear = o->m_38;
    } else {
        if (o->m_78 == 1)
            o->m_44 -= o->m_70;
        o->m_78 = 0;
    }
    if (!(o->m_5c > 0.0f))
        o->m_7c = 0;

    if ((o->m_78 == 1 && o->m_74 != 4) || !(o->m_5c > 0.0f)) {
        // next state
        if (o->m_78 == 1) {
            o->m_48 = g_10203184;
            o->m_58 = g_10203170;
            o->m_54 = o->m_4->m_8[0]->Len();
            if (o->m_74 != 4)
                o->m_60 = 0;
            else
                o->m_60 = g_10203190;
            if (GAM_Rnd01() < g_102031c4)
                GAM_FxSound(o->m_0, 0x279f);
            o->m_74 = 4;
        } else {
            if (o->m_4c != 0.0f)
                o->m_74 = 3;
            else {
                float r = GAM_Rnd01();
                int k;
                for (k = 0; k < 5; k++)
                    if (!(r > g_102031a4[k]))
                        break;
                o->m_74 = k;
            }
            switch (o->m_74) {
            case 0:
                o->m_58 = 1.0f;
                o->m_54 = o->m_4->m_8[2]->Len();
                if (GAM_Rnd01() < g_102031c0)
                    GAM_FxSound(o->m_0, 0x279f);
                break;
            case 1:
                o->m_58 = 1.0f;
                o->m_54 = o->m_4->m_8[1]->Len();
                break;
            case 2:
                o->m_58 = 1.0f;
                o->m_54 = o->m_4->m_8[2]->Len();
                break;
            case 3:
                o->m_48 = GAM_RndNear(o->m_48, g_1020317c, g_10203180, g_10203160);
                o->m_58 = o->m_48 / g_10203180 * (g_1020316c - g_10203168) + g_10203168;
                o->m_54 = o->m_4->m_8[0]->Len();
                if (GAM_Rnd01() < g_102031c0)
                    GAM_FxSound(o->m_0, 0x279f);
                break;
            case 4:
                o->m_48 = g_10203184;
                o->m_58 = g_10203170;
                o->m_54 = o->m_4->m_8[0]->Len();
                o->m_60 = g_10203190;
                if (GAM_Rnd01() < g_102031c4)
                    GAM_FxSound(o->m_0, 0x279f);
                break;
            }
        }
        o->m_5c = GAM_Rnd(g_1020319c, g_102031a0);
        o->m_5c = GAM_WholeLoops(o->m_5c, o->m_54, o->m_50, o->m_58);
    } else
        o->m_5c -= dt;

    switch (o->m_74) {
    case 0:
        o->m_50 = 0;
        break;
    case 1:
    case 2:
        o->m_50 += dt;
        if (!(o->m_50 * o->m_58 < o->m_54)) {
            o->m_50 = 0;
            o->m_5c = 0;
        }
        break;
    case 3:
    case 4: {
        c_Vector3 oldDir, oldPos, away, home, mv, d;
        oldDir = o->m_14;
        oldPos = o->m_0->m_c;
        if (o->m_78 == 1) {
            away = V_Sub(o->m_0->m_c, fear);
            if (!(o->m_60 > 0.0f)) {
                if (!o->m_7c) {
                    for (i = 0; i < g_1020315c; i++) {
                        o->m_14.x = GAM_RndNear(o->m_0->m_c.x - fear.x, -o->m_44, o->m_44, g_10203164) + o->m_8.x - o->m_0->m_c.x;
                        o->m_14.y = GAM_RndNear(o->m_0->m_c.y - fear.y, -o->m_44, o->m_44, g_10203164) + o->m_8.y - o->m_0->m_c.y;
                        o->m_14.z = 0;
                        o->m_14.Norm();
                        if (!(g_10203198 * g_10203198 < V_Dot(o->m_2c, o->m_14)) && !(V_Dot(away, o->m_14) < -g_10203198))
                            break;
                    }
                    if (i == g_1020315c)
                        GAM_FxAlong(o);
                }
                o->m_60 = g_10203190;
            }
        }
        home = V_Sub(o->m_0->m_c, o->m_8);
        if (o->m_60 > 0.0f && o->m_44 * o->m_44 > home.LenSq())
            o->m_60 -= dt;
        else {
            if (!o->m_7c) {
                for (i = 0; i < g_1020315c; i++) {
                    o->m_14.x = GAM_RndNear(o->m_14.x * o->m_44, -o->m_44, o->m_44, g_10203164) + o->m_8.x - o->m_0->m_c.x;
                    o->m_14.y = GAM_RndNear(o->m_14.y * o->m_44, -o->m_44, o->m_44, g_10203164) + o->m_8.y - o->m_0->m_c.y;
                    o->m_14.z = 0;
                    o->m_14.Norm();
                    if (!(g_10203198 * g_10203198 < V_Dot(o->m_2c, o->m_14)))
                        break;
                }
                if (i == g_1020315c)
                    GAM_FxAlong(o);
            }
            o->m_60 = GAM_Rnd(g_10203188, g_1020318c);
        }
        mv.x = dt * o->m_48 * o->m_14.x;
        mv.y = dt * o->m_48 * o->m_14.y;
        mv.z = dt * o->m_4c;
        o->m_0->m_18 = mv;
        v = o->m_0->m_c;
        GAM_ObjTick(o->m_0);
        d = V_Sub(o->m_0->m_c, v);
        if ((mv.x * mv.x + mv.y * mv.y) * g_10203194 > d.x * d.x + d.y * d.y) {
            // blocked: remember the direction and take it back
            o->m_2c = o->m_14;
            o->m_14 = oldDir;
            o->m_60 = 0;
            o->m_0->m_c = oldPos;
            o->m_50 = 0;
            return 0;
        }
        o->m_2c.Zero();
        if (GAM_OnGround(o->m_0, g_10203178))
            o->m_4c = 0;
        else
            o->m_4c += -10.0f * dt;
        o->m_50 += dt;
        if (!(o->m_50 * o->m_58 < o->m_54))
            o->m_50 = 0;
        break;
    }
    }
    return 0;
}
