// AI and player helpers: bump test, use orders, idle animations, way drawing, line tests.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    void operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    float x, y, z;
};
inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 operator*(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}
inline c_Vector3 operator-(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}
struct s_cface;
struct c_cface;
class c_PHS_do;
__declspec(dllimport) void COM_WP_GetPos(short id, c_Vector3 *v);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);
__declspec(dllimport) struct s_cface *COL_GetLineFirstCollision(c_Vector3 *p, c_Vector3 *d, float *t, int a);
__declspec(dllimport) int COL_GetFirstLineCollision(c_Vector3 *p, c_Vector3 *d, float *t, s_cface **f, unsigned long a, int b);

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_Normalize(c_Vector3 &v)
{
    float l = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v.x *= l;
        v.y *= l;
        v.z *= l;
    }
    return l;
}

struct s_GAM_2d0 { int _00[2]; float m_8; float m_c; };
struct s_GAM_bsph { c_Vector3 m_c; float m_r; };
struct s_GAM_304 { int _00[14]; s_GAM_bsph *m_38; };
struct s_GAM_weapS { int _00[29]; int m_74; };
struct s_GAM_weap { s_GAM_weapS *m_0; };
class c_GAM_plyI;
class c_GAM_aiS;
class c_GAM_player {
public:
    int GetUse(c_GAM_player *p);
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930
    c_Vector3 GetOff(int a, float b, float c, int d, int e); // 0x1018c4a0
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void USE_GiveAmmo(c_GAM_player *who);           // 0x1017ab70
    float AmmoRatio();                              // 0x101b59d0
    c_Vector3 GetPos() { return m_d0; }
    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int _18[46];
    c_Vector3 m_d0;
    int _dc[125];
    s_GAM_2d0 *m_2d0;
    int _2d4[12];
    s_GAM_304 *m_304;
    int _308[60];
    s_GAM_weap *m_3f8[20];
    int _448[120];
    int m_628;
    int m_62c;
    int _630[18];
    c_GAM_aiS *m_678;
};
extern c_GAM_player *g_1080d458;

// STUB: GAME 0x101d3fe0 x87 operand order in the end point
int GAM_GetBumpPos(c_GAM_player *p, c_Vector3 *out)
{
    c_Vector3 d;
    c_Vector3 v;
    float t;
    s_GAM_bsph *s = p->m_304->m_38;
    p->GetDir(&d, 0, 0);
    d.z = 0;
    V_Normalize(d);
    v = -d;
    v.x *= 0.02f;
    v.y *= 0.02f;
    v.z = -0.8f;
    d *= s->m_r * 0.8f;
    d = s->m_c;
    if (!COL_GetLineFirstCollision(&d, &v, &t, 0))
        return 0;
    *out = d + v * t;
    return 1;
}

extern int g_10777d2c;
inline bool GAM_IsMode7() { return g_10777d2c == 7; }
struct s_GAM_animVar { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_animSet { int _00; s_GAM_animVar **m_4; };
inline s_GAM_animVar *GAM_AnimVar0(s_GAM_animSet *s) 
{
    s_GAM_animVar **v = s->m_4;
    return *v;
}
extern s_GAM_animSet *g_10804014[][1005];
struct s_GAM_aimPar { int _00; int m_4; unsigned int m_8; int m_c; };
struct s_GAM_vert { c_Vector3 m_p; unsigned int m_col; };
#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_iface {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5)
    virtual void V60();
    virtual void V61();
    virtual void DrawLines(s_GAM_vert *v, int a, int b, int c, int d, int e, int f, int g); // +0xc8
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    V8(7) V8(8)
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void SetTex(int a);                     // +0x130
};
extern c_GAM_iface *g_1077748c;

class c_GAM_aiS {
public:
    void UpdateOcc();                               // 0x101a4040
    void EndOrder(int use);                         // 0x10197430
    void IdleTick(float dt);                        // 0x1019b2a0
    void DrawWay();                                 // 0x101a24b0
    int IsLineClear(s_GAM_aimPar *a, c_Vector3 *to, c_Vector3 *from, int e); // 0x101a54e0
    int IsLineClearT(s_GAM_aimPar *a, c_Vector3 *to, float *t, c_Vector3 *from); // 0x101a5690
    c_GAM_player *m_0;
    int _04[7];
    int m_20;
    c_Vector3 m_24;
    int _30[8];
    int m_50;
    int _54[3];
    int m_60;
    int m_64;
    unsigned short m_way[132];      // +0x68
    int m_170;
    int _174[6];
    int m_18c;
    int _190[19];
    int m_1dc;
    int m_1e0;
    int _1e4[0x324];
    int m_e74;
    int m_e78;
    float m_e7c;
    int m_e80;
    int m_e84;
};

inline int c_GAM_player::GetUse(c_GAM_player *p)
{
    if (m_10 == 1 && m_678 && p->m_8 == m_678->m_0->m_8 && p->m_c == m_678->m_0->m_c)
        return g_10777d2c != 7 ? 100 : 0;
    for (unsigned int i = 0; i < 20; i++) {
        if (m_3f8[i]) {
            switch (m_3f8[i]->m_0->m_74) {
            case 3:
                return 3;
            case 2:
                return 2;
            }
        }
    }
    return 0;
}

// STUB: GAME 0x10197430 ebx/ecx swap for the two players
void c_GAM_aiS::EndOrder(int use)
{
    int old = m_1dc;
    m_18c = 0;
    m_1dc = 0;
    m_1e0 = 0;
    if (!use || old != 4)
        return;
    m_20 = 0;
    m_50 = 0;
    m_60 = 0;
    m_170 = 0;
    UpdateOcc();
    c_GAM_player *p = g_1080d458;
    if (!p)
        return;
    switch (m_0->GetUse(p)) {
    case 3:
        if (p->AmmoRatio() < 0.99f)
            m_0->USE_GiveAmmo(g_1080d458);
        break;
    case 2:
        if (p->m_2d0->m_8 > 0.0f && p->m_2d0->m_8 < p->m_2d0->m_c && V_Dist(p->m_d0, m_0->m_d0) < 2.5f)
            m_0->USE_DoHeal(p, 2);
        break;
    }
}

// STUB: GAME 0x1019b2a0 edx instead of eax for one load
void c_GAM_aiS::IdleTick(float dt)
{
    switch (m_e78) {
    case 1:
        m_e7c -= dt;
        if (m_e7c > 0.0f && m_e74 && m_0->m_62c == m_e84 && !m_0->m_14)
            break;
        m_e78 = 0;
        m_e80 = -1;
        break;
    case 0:
        if (m_e74 && m_0->m_62c == m_e80 && !m_0->m_14) {
            if (m_e7c > 0.0f) {
                m_e7c -= dt;
                if (m_e7c < 0.0f) {
                    switch (m_e80) {
                    default:
                        m_e84 = 0;
                        break;
                    case 200:
                        m_e84 = 210;
                        break;
                    case 0:
                        m_e84 = 10;
                        break;
                    }
                    if (m_e84 && !g_10804014[m_0->m_628][m_e84])
                        m_e84 = 0;
                    if (m_e84) {
                        m_e78 = 1;
                        s_GAM_animSet *t = g_10804014[m_0->m_628][m_e84];
                        s_GAM_animVar *q = *t->m_4;
                        m_e7c = (q->m_c - 1) / q->m_8;
                    }
                }
            }
        } else {
            m_e7c = 5.0f;
            m_e80 = m_0->m_62c;
        }
        break;
    }
}

// STUB: GAME 0x101a24b0 ebx/esi swap
void c_GAM_aiS::DrawWay()
{
    s_GAM_vert l[2];
    c_Vector3 a;
    c_Vector3 b;
    if ((float)fabs(m_24.x) < 0.1f && (float)fabs(m_24.y) < 0.1f && (float)fabs(m_24.z) < 0.1f)
        return;
    a.x = m_24.x;
    a.y = m_24.y;
    a.z = m_24.z;
    b = m_0->m_d0;
    l[0].m_p = a;
    l[0].m_col = 0xffffffff;
    l[1].m_p.x = b.x;
    l[1].m_p.y = b.y;
    l[1].m_p.z = b.z + 1.0f;
    l[1].m_col = 0xffffffff;
    g_1077748c->SetTex(0);
    g_1077748c->DrawLines(l, 1, 0x42, 2, 0, 6, 1, 1);
    for (int i = m_64; i < m_60 - 2; i++) {
        COM_WP_GetPos(m_way[i], &a);
        l[0].m_p = a;
        l[0].m_col = 0xffff00ff;
        COM_WP_GetPos(m_way[i + 1], &a);
        l[1].m_p = a;
        l[1].m_col = 0xffff00ff;
        g_1077748c->DrawLines(l, 1, 0x42, 2, 0, 6, 1, 1);
    }
}

// FUNCTION: GAME 0x101a54e0
int c_GAM_aiS::IsLineClear(s_GAM_aimPar *a, c_Vector3 *to, c_Vector3 *from, int e)
{
    float side = 0;
    float lean = 0;
    c_Vector3 p;
    c_Vector3 d;
    if (a->m_8 > 0) {
        lean = 1.0f;
        switch (a->m_8) {
        case 3:
            side = 1.0f;
            break;
        case 2:
            side = -1.0f;
            break;
        }
    }
    c_GAM_player *pl = m_0;
    if (from)
        p = *from + pl->GetOff(a->m_4, lean, side, a->m_c, e);
    else
        p = pl->GetPos() + pl->GetOff(a->m_4, lean, side, a->m_c, e);
    d = *to - p;
    return !COL_GetLineCollision(&p, &d, 1, 0, 0);
}

// FUNCTION: GAME 0x101a5690
int c_GAM_aiS::IsLineClearT(s_GAM_aimPar *a, c_Vector3 *to, float *t, c_Vector3 *from)
{
    float side = 0;
    float lean = 0;
    c_Vector3 p;
    c_Vector3 d;
    if (a->m_8 > 0) {
        lean = 1.0f;
        switch (a->m_8) {
        case 3:
            side = 1.0f;
            break;
        case 2:
            side = -1.0f;
            break;
        }
    }
    c_GAM_player *pl = m_0;
    if (from)
        p = *from + pl->GetOff(a->m_4, lean, side, a->m_c, 0);
    else
        p = pl->GetPos() + pl->GetOff(a->m_4, lean, side, a->m_c, 0);
    d = *to - p;
    return !COL_GetFirstLineCollision(&p, &d, t, 0, 2, 0);
}
