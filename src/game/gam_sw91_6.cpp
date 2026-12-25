// Swarm 91, part 6: small animal running about in the level, tick.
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
    __forceinline void IdentityI()
    {
        memset(m, 0, sizeof m);
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
    __forceinline void SetRotZ(float c, float s)
    {
        m[0][0] = c;
        m[0][1] = -s;
        m[1][0] = s;
        m[1][1] = c;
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
// both matrices built out of line
__forceinline void GAM_RotZ2(c_GAM_mat44 *m, float a)
{
    c_GAM_mat44 r;
    m->IdentityI();
    r.Identity();
    float c = (float)cos(a);
    float s = (float)sin(a);
    r.Identity();
    r.SetRotZ(c, s);
    *m *= r;
}
__forceinline void GAM_RotZ1(c_GAM_mat44 *m, float a)
{
    c_GAM_mat44 r;
    m->IdentityI();
    r.IdentityI();
    float c = (float)cos(a);
    float s = (float)sin(a);
    r.Identity();
    r.SetRotZ(c, s);
    *m *= r;
}
__forceinline void GAM_RotZ0(c_GAM_mat44 *m, float a)
{
    c_GAM_mat44 r, t;
    int i, j, k;
    m->IdentityI();
    r.IdentityI();
    r.SetRotZ((float)cos(a), (float)sin(a));
    memset(&t, 0, sizeof t);
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            for (k = 0; k < 4; k++)
                t.m[i][j] += m->m[i][k] * r.m[k][j];
    *m = t;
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
struct s_GAM_fxAnims { int _00[2]; s_GAM_str *m_8[12]; };
// States: 0-3 idle, 4 starts to walk, 5 walks, 6 stops, 7 turns, 8 dead, 9 starts to flee, 10 flees, 11 stops, 12 dead
struct s_GAM_fxE {
    s_COL_obj *m_0;
    s_GAM_fxAnims *m_4;
    c_Vector3 m_8;                  // home
    c_Vector3 m_14;                 // direction
    c_Vector3 m_20;                 // up
    c_Vector3 m_2c;                 // what it is afraid of
    c_Vector3 m_38;                 // direction it wants
    float m_44;                     // how far from home
    float m_48;                     // speed
    float m_4c;                     // turning speed
    float m_50;                     // falling speed
    float m_54;                     // animation time
    float m_58;                     // animation length
    float m_5c;                     // animation speed
    float m_60;                     // time left in this state
    float m_64;                     // walking loops
    float m_68;                     // time it stays afraid
    int _6c;
    float m_70;                     // distance it notices
    float m_74;                     // added to m_44 when afraid
    float m_78;                     // speed of flight
    float m_7c;
    float m_80;                     // time left at which the sound comes
    int m_84;                       // state
    int m_88;                       // afraid
    int m_8c;                       // has a sound to play
    c_Vector3 m_90;                 // dead: speed
    c_Vector3 m_9c;                 // dead: turning
    s_GAM_fxE *m_a8;                // next
};

extern int g_106ad28c;              // number of
extern c_Vector3 g_106abc00[];      // things to be afraid of
extern float g_106ac560;
extern int g_10203374, g_1020337c, g_10203380;
extern float g_10203384, g_10203388, g_1020338c, g_10203390, g_10203394, g_10203398, g_102033a0, g_102033a8;
extern float g_102033ac, g_102033b0, g_102033b4[8], g_102033d4, g_102033d8, g_102033dc, g_102033e0, g_102033e4;
extern float g_102033f8, g_102033fc, g_10203400, g_10203404;

__forceinline float GAM_Rnd01() { return (rand() % 1001) * 0.001f; }
__forceinline float GAM_Rnd11()
{
    float f = GAM_Rnd01();
    return f + f - 1.0f;
}
__forceinline float GAM_Rnd11b()
{
    if (GAM_Rnd01() < 0.5f)
        return GAM_Rnd11();
    return GAM_Rnd11();
}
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
__forceinline float GAM_RndNear11(float cur)
{
    float best = GAM_Rnd11();
    for (int i = 0; i < 4; i++) {
        float f = GAM_Rnd11();
        if (GAM_Abs(cur - f) < GAM_Abs(cur - best))
            best = f;
    }
    return best;
}
__forceinline void GAM_ObjTick(s_COL_obj *o) { COL_OBJ_DoTick(o, 1.0f, 0, 0, 0, 0); }
__forceinline void GAM_ObjMove(s_GAM_fxE *o, float speed, float t)
{
    o->m_0->m_18.x = t * speed * o->m_14.x;
    o->m_0->m_18.y = t * speed * o->m_14.y;
    o->m_0->m_18.z = t * o->m_50;
    GAM_ObjTick(o->m_0);
}
__forceinline int GAM_OnGround(s_COL_obj *o)
{
    s_sphere s;
    float r = (1.0f - g_10203390) * o->m_8->m_c;
    s.m_0.x = o->m_c.x;
    s.m_0.y = o->m_c.y;
    s.m_0.z = o->m_c.z - (r + r);
    s.m_c = g_10203390 * o->m_8->m_c;
    return COM_COL_GetSphereCollisionsMinZNormal(&s, 0.64f, 0) == 1;
}
__forceinline void GAM_Fall(s_GAM_fxE *o, float dt)
{
    if (GAM_OnGround(o->m_0))
        o->m_50 = 0;
    else
        o->m_50 += -10.0f * dt;
}
__forceinline void GAM_FxSound(s_GAM_fxE *o, unsigned long id)
{
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(&o->m_0->m_c, 1, 0), 1, 0, 0x80000000, 0, 0);
}
__forceinline int GAM_RndState(int old)
{
    float r = GAM_Rnd01();
    int k;
    for (k = 0; k < 8; k++)
        if (!(r > g_102033b4[k]))
            break;
    if (k == old)
        k = (k + 7) % 8;
    return k;
}
__forceinline float GAM_WholeLoops(float t, float len)
{
    float r = t;
    while (r > len)
        r -= len;
    if (r > 0.0f)
        t = len - r + t;
    return t;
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

// Tries the coming walk. 0 if it leaves the area, is blocked or meets another animal.
__forceinline int GAM_FxTryWalk(s_GAM_fxE *o, s_GAM_fxE *first)
{
    c_GAM_mat44 m;
    int i, j;
    float step = ((o->m_4->m_8[5]->Len() * o->m_64 + o->m_4->m_8[6]->Len() + o->m_4->m_8[4]->Len()) * o->m_5c) / g_1020337c;
    GAM_RotZ2(&m, step * o->m_4c);
    for (i = 0; i < g_1020337c; i++) {
        c_Vector3 d, mv, old;
        s_GAM_fxE *p;
        o->m_14 = GAM_MatMul(o->m_14, &m);
        d = V_Sub(o->m_0->m_c, o->m_8);
        float r = o->m_44 - g_1020338c;
        if (r * r < d.LenSq() && !(V_Dot(d, o->m_14) < 0.0f))
            return 0;
        mv.x = o->m_14.x * o->m_48 * step;
        mv.y = o->m_14.y * o->m_48 * step;
        mv.z = step * o->m_50;
        o->m_0->m_18 = mv;
        old = o->m_0->m_c;
        GAM_ObjTick(o->m_0);
        d = V_Sub(o->m_0->m_c, old);
        if ((mv.x * mv.x + mv.y * mv.y) * g_102033a8 > d.x * d.x + d.y * d.y)
            return 0;
        for (p = first; p; p = p->m_a8) {
            if (p == o)
                continue;
            r = g_1020338c + g_1020338c;
            if (p->m_84 != 4 && p->m_84 != 5 && p->m_84 != 6) {
                d = V_Sub(p->m_0->m_c, o->m_0->m_c);
                if (V_Dot(o->m_14, d) < 0.0f || r * r < d.LenSq())
                    continue;
                return 0;
            }
            c_GAM_mat44 pm;
            c_Vector3 dir, pos;
            float t = p->m_60;
            if (p->m_84 == 5)
                t += p->m_4->m_8[6]->Len();
            else if (p->m_84 == 4)
                t += p->m_4->m_8[5]->Len() * p->m_64 + p->m_4->m_8[6]->Len();
            GAM_RotZ2(&pm, p->m_5c / g_1020337c * t * p->m_4c);
            dir = p->m_14;
            pos = p->m_0->m_c;
            for (j = 0; j < g_1020337c; j++) {
                p->m_14 = GAM_MatMul(p->m_14, &m);  // m, not pm, in the original as well
                GAM_ObjMove(p, p->m_48, step);
                d = V_Sub(p->m_0->m_c, o->m_0->m_c);
                if (!(r * r < d.LenSq()))
                    break;
            }
            p->m_14 = dir;
            p->m_0->m_c = pos;
            if (j < g_1020337c)
                return 0;
        }
    }
    return 1;
}

// STUB: GAME 0x100bf380 stack slots of the vector and matrix temporaries; emutest OK 272/324 branches
int GAM_FxTickE(s_GAM_fxE *o, float dt, s_GAM_fxE *first)
{
    int i, best;
    float f, bestDist;
    c_Vector3 v, w;
    c_GAM_mat44 m;
    if (o->m_84 == 8 || o->m_84 == 12) {
        if (!(o->m_54 > g_10203404) && dt + o->m_54 > g_10203404)
            GAM_FxSound(o, 0x28e3);
        o->m_54 += dt;
        f = o->m_58 - o->m_58 * 0.1f;
        if (!(o->m_54 * o->m_5c < f))
            o->m_54 = f;
        o->m_0->m_18.x = o->m_90.x / g_102033d4 * dt;
        o->m_0->m_18.y = o->m_90.y / g_102033d4 * dt;
        o->m_0->m_18.z = o->m_90.z / g_102033d4 * dt;
        v.x = o->m_0->m_18.x + o->m_0->m_c.x;
        v.y = o->m_0->m_18.y + o->m_0->m_c.y;
        v.z = o->m_0->m_18.z + o->m_0->m_c.z;
        GAM_ObjTick(o->m_0);
        w = V_Sub(o->m_0->m_c, v);
        o->m_90.x += w.x / dt * g_102033d4;
        o->m_90.y += w.y / dt * g_102033d4;
        o->m_90.z += w.z / dt * g_102033d4;
        f = dt / g_106ac560 * 10.0f;
        v.x = f * o->m_9c.x;
        v.y = f * o->m_9c.y;
        v.z = f * o->m_9c.z;
        GAM_100b3060(&v.x, &m.m[0][0]);
        o->m_14 = GAM_MatMul(o->m_14, &m);
        v = GAM_MatMul(o->m_20, &m);
        o->m_20 = V_Square(o->m_14, v);
        o->m_14.Norm();
        o->m_20.Norm();
        if (o->m_90.z > 0.0f || !GAM_OnGround(o->m_0)) {
            o->m_90.z += -10.0f * g_102033d4 * dt;
            return 0;
        }
        GAM_Friction(&o->m_90, g_102033d8 * g_102033d4 * dt);
        if (o->m_9c.x != 0.0f || o->m_9c.y != 0.0f) {
            o->m_20.x = 0;
            o->m_20.y = 0;
            o->m_20.z = 1.0f;
            o->m_9c.x = 0;
            o->m_9c.y = 0;
            o->m_14 = V_Square(o->m_20, o->m_14);
            o->m_14.Norm();
        }
        GAM_Friction(&o->m_9c, g_1020338c * g_102033dc * g_102033d4 * dt);
        return 0;
    }

    if (o->m_68 > 0.0f)
        o->m_68 -= dt;
    c_Vector3 *pos = &o->m_0->m_c;
    best = -1;
    for (i = 0; i < g_106ad28c; i++) {
        f = V_LenSqCall(V_Sub(*pos, g_106abc00[i]));
        if (best < 0 || f < bestDist) {
            best = i;
            bestDist = f;
        }
    }
    if (best >= 0) {
        v = g_106abc00[best];
        if (pos && !(o->m_70 * o->m_70 < V_LenSqCall(V_Sub(v, o->m_0->m_c)))) {
            if (!o->m_88)
                o->m_44 += o->m_74;
            o->m_2c = v;
            o->m_88 = 1;
            o->m_68 = 3.0f;
            goto seen;
        }
    }
    if (o->m_68 > 0.0f) {
        if (!o->m_88) {
            o->m_88 = 1;
            o->m_44 += o->m_74;
        }
    } else {
        if (o->m_88 == 1)
            o->m_44 -= o->m_74;
        o->m_88 = 0;
    }
seen:
    if ((o->m_88 != 1 || o->m_84 == 9 || o->m_84 == 10 || o->m_84 == 11) && o->m_60 > 0.0f)
        o->m_60 -= dt;
    else {
        // next state
        if (o->m_88 == 1) {
            if (o->m_84 == 9)
                o->m_84 = 10;
            else if (o->m_84 == 10) {
                if (!(o->m_68 > 0.0f))
                    o->m_84 = 11;
            } else if (o->m_84 == 11) {
                o->m_88 = 0;
                o->m_68 = 0;
                o->m_84 = GAM_RndState(o->m_84);
            } else
                o->m_84 = 9;
        } else if (o->m_50 != 0.0f) {
            if (o->m_84 != 4 && o->m_84 != 5 && o->m_84 != 6)
                o->m_84 = 4;
        } else if (o->m_84 == 4)
            o->m_84 = 5;
        else if (o->m_84 == 5)
            o->m_84 = 6;
        else {
            if (o->m_84 == 6)
                o->m_84 = 4;
            o->m_84 = GAM_RndState(o->m_84);
        }

        switch (o->m_84) {
        case 4:
            o->m_48 = GAM_RndNear(o->m_48, g_10203394, g_10203398, g_10203374);
            f = GAM_Rnd11b();
            for (i = 0; i < 5; i++) {
                float g = GAM_Rnd11b();
                if (GAM_Abs(-g) < GAM_Abs(-f))
                    f = g;
            }
            o->m_4c = f;
            o->m_5c = (g_10203388 - g_10203384) * (o->m_48 / g_10203398) + g_10203384;
            o->m_58 = o->m_4->m_8[4]->Len();
            o->m_64 = GAM_Rnd01() * (g_102033b0 - g_102033ac) + g_102033ac;
            v = o->m_14;
            w = o->m_0->m_c;
            if (!GAM_FxTryWalk(o, first))
                o->m_84 = 7;
            o->m_14 = v;
            o->m_0->m_c = w;
            if (o->m_84 != 7)
                break;
        case 7:
            o->m_5c = 1.0f;
            o->m_58 = o->m_4->m_8[7]->Len();
            break;
        case 5:
            o->m_58 = o->m_4->m_8[5]->Len();
            break;
        case 6:
            o->m_58 = o->m_4->m_8[6]->Len();
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 9:
        case 10:
        case 11:
            o->m_5c = 1.0f;
            o->m_58 = o->m_4->m_8[o->m_84]->Len();
            break;
        }

        switch (o->m_84) {
        case 0:
        case 1:
            if (GAM_Rnd01() > 0.25f) {
                o->m_8c = 1;
                o->m_80 = o->m_58 / o->m_5c / (GAM_Rnd01() * 8.0f + 2.0f);
            }
        case 2:
        case 3:
        case 7:
            o->m_60 = o->m_58 / o->m_5c;
            break;
        case 4:
            o->m_38 = o->m_14;
            o->m_7c = 1e20f;
        case 6:
            o->m_60 = o->m_58 / o->m_5c * g_102033e0;
            break;
        case 5:
            o->m_60 = GAM_WholeLoops(o->m_64 * o->m_5c, o->m_58);
            o->m_60 /= o->m_5c;
            break;
        case 9:
        case 11:
            o->m_60 = o->m_58 / o->m_5c * g_102033e4;
            break;
        case 10:
            o->m_60 = GAM_WholeLoops(o->m_5c * o->m_68, o->m_58);
            o->m_60 /= o->m_5c;
            break;
        }
        o->m_54 = 0;
    }

    switch (o->m_84) {
    case 0:
        if (o->m_8c && o->m_60 > o->m_80) {
            GAM_FxSound(o, 0x28e2);
            o->m_8c = 0;
        }
    case 1:
    case 2:
    case 3:
        o->m_54 += dt;
        if (!(o->m_54 * o->m_5c < o->m_58))
            o->m_54 -= o->m_58 / o->m_5c;
        break;
    case 4:
    case 6:
        GAM_RotZ1(&m, dt * o->m_4c);
        o->m_14 = GAM_MatMul(o->m_14, &m);
        GAM_ObjMove(o, o->m_48, dt);
        GAM_Fall(o, dt);
        o->m_54 += dt;
        if (!(g_102033e0 * o->m_58 > o->m_54 * o->m_5c)) {
            o->m_60 = 0;
            o->m_54 = o->m_58 / o->m_5c * g_102033e0;
        }
        break;
    case 7:
        GAM_RotZ1(&m, g_102033a0 * dt);
        o->m_14 = GAM_MatMul(o->m_14, &m);
        o->m_54 += dt;
        if (!(o->m_54 * o->m_5c < o->m_58))
            o->m_54 = 0;
        break;
    case 9:
    case 11:
        GAM_ObjMove(o, o->m_78, dt);
        GAM_Fall(o, dt);
        o->m_54 += dt;
        if (!(g_102033e4 * o->m_58 > o->m_54 * o->m_5c)) {
            o->m_60 = 0;
            o->m_54 = o->m_58 / o->m_5c * g_102033e4;
        }
        break;
    case 10: {
        c_Vector3 away, old, dir, bestDir, mv, d, mid;
        float block, bestBlock, score, bestScore, h, l;
        away = V_Sub(o->m_2c, o->m_0->m_c);
        away.Norm();
        old = o->m_0->m_c;
        for (i = 0; i < g_10203380 + 1; i++) {
            if (i == 0)
                dir = o->m_38;
            else {
                do {
                    dir.x = GAM_RndNear11(o->m_38.x);
                    dir.y = GAM_RndNear11(o->m_38.y);
                    dir.z = 0;
                } while (o->m_14.x * dir.x + o->m_14.y * dir.y < g_10203400);
                l = (float)sqrt(dir.x * dir.x + dir.y * dir.y);
                if (l > 0.0f) {
                    l = 1.0f / l;
                    dir.x *= l;
                    dir.y *= l;
                }
            }
            l = g_102033f8 * o->m_78;
            mv.x = l * dir.x;
            mv.y = l * dir.y;
            o->m_0->m_18.x = mv.x;
            o->m_0->m_18.y = mv.y;
            o->m_0->m_18.z = 0;
            GAM_ObjTick(o->m_0);
            d = V_Sub(o->m_0->m_c, old);
            mid = o->m_0->m_c;
            o->m_0->m_18.x = 0;
            o->m_0->m_18.y = 0;
            block = (float)fabs((d.x * mv.x + d.y * mv.y) / (mv.x * mv.x + mv.y * mv.y) - 1.0f);
            h = 1.0f - block;
            h += h;
            o->m_0->m_18.z = -h;
            GAM_ObjTick(o->m_0);
            d = V_Sub(o->m_0->m_c, mid);
            int falls = !(fabs(d.x) > 1e-5f) && !(fabs(d.y) > 1e-5f) && h - 1e-5f < fabs(d.z);
            o->m_0->m_c = old;
            score = (V_Dot(dir, away) + 1.0f) * 0.5f;
            score = (falls ? 10.0f : 0.0f) + (score + score + block * 10.0f);
            if (i == 0 || score < bestScore) {
                bestScore = score;
                bestDir = dir;
                bestBlock = block;
            }
            if (i == 0 && bestScore < 0.1f)
                break;
        }
        o->m_38 = bestDir;
        o->m_7c = bestScore;
        float side = bestDir.x * o->m_14.y - o->m_14.x * bestDir.y;
        float c = V_Dot(o->m_14, bestDir);
        if (!(c < 1.0f))
            c = 0.99999f;
        else if (!(c > -1.0f))
            c = -0.99999f;
        int sign = side < 0.0f ? -1 : 1;
        o->m_4c = (1.0f - bestBlock) * sign * g_102033fc / g_102033f8 * (float)acos(c);
        if (o->m_4c != 0.0f) {
            GAM_RotZ0(&m, o->m_4c * dt);
            o->m_14 = GAM_MatMul(o->m_14, &m);
        }
        GAM_ObjMove(o, o->m_78, dt);
        goto fall;
    }
    case 5:
        GAM_RotZ1(&m, dt * o->m_4c);
        o->m_14 = GAM_MatMul(o->m_14, &m);
        GAM_ObjMove(o, o->m_48, dt);
    fall:
        GAM_Fall(o, dt);
        o->m_54 += dt;
        if (!(o->m_54 * o->m_5c < o->m_58)) {
            if (o->m_60 > 0.0f)
                o->m_54 -= o->m_58 / o->m_5c;
            else
                o->m_54 = o->m_58;
        }
        break;
    }
    return 0;
}
