// AI eyesight: which enemies the player sees this tick
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    void operator+=(c_Vector3 b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
    }
};
inline float V_LenV(c_Vector3 v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

struct s_COM_SceneLightFog { int m_0; int _4, _8; float m_c, m_10; };
struct I3D_CameraProp { int _00[5]; float m_14; };
__declspec(dllimport) s_COM_SceneLightFog *COM_REN_GetSceneLightFog();
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);
__declspec(dllimport) unsigned long COM_COL_IsVisible2(c_Vector3 *a, c_Vector3 *b, c_Vector3 *pts, unsigned long n, float *f);

inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual I3D_CameraProp *GetCam();               // +0x70
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_hpI { int _00[2]; float m_8; };
class c_GAM_ply8 {
public:
    c_Vector3 BonePos(float ph, int a);             // 0x1018be50

    int m_00;                       // +0x00 type
    int _04;
    int m_8;                        // +0x08 side
    int _0c[2];
    int m_14;                       // +0x14 vehicle
    int _18[7];
    c_Vector3 m_34;                 // +0x34
    int _40[0x22];
    int m_c8;                       // +0xc8
    unsigned char m_cc;             // +0xcc
    char _cd[3];
    c_Vector3 m_d0;                 // +0xd0
    c_Vector3 m_dc;                 // +0xdc
    int _e8[5];
    float m_fc;                     // +0xfc
    int _100[0x74];
    s_GAM_hpI *m_2d0;               // +0x2d0
    int _2d4[0x14];
    float m_324;                    // +0x324
    float m_328;                    // +0x328
};
class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
};
class c_GAM_bodyB;
class c_GAM_seen {
public:
    void Add(c_Vector3 *pos, c_GAM_bodyB *who, float a, float b, int c, int d, int e); // 0x10192980
};

extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern float g_106adef0[10][10];

inline int GAM_Dead(c_GAM_ply8 *p)
{
    if (p->m_00 != 2 && p->m_2d0->m_8 > 0.0f)
        return 0;
    return 1;
}
inline int GAM_Stance(c_GAM_ply8 *p)
{
    if (*(int *)&p->m_328 == 0x40000000)
        return 2;
    if (p->m_328 < 1.0f)
        return 0;
    return 1;
}
inline c_Vector3 GAM_Eye(c_GAM_ply8 *p)
{
    if (p->m_14)
        return p->m_34;
    c_Vector3 e = p->m_d0;
    e += p->BonePos(0.0f, 0);
    return e;
}

class c_GAM_eyes {
public:
    void Look();                                    // 0x101a6390

    c_GAM_ply8 *m_0;
    int _04[0xc8];
    int m_324, m_328, m_32c;        // +0x324
    int _330[0x200];
    int m_b30;                      // +0xb30
    int m_b34;
    int _b38[3];
    float m_b44;                    // +0xb44 view range
    float m_b48, m_b4c;
    int _b50[5];
    float m_b64;                    // +0xb64 view angle
    int _b68[0x1a];
    float m_bd0;                    // +0xbd0
    int _bd4[2];
    float m_bdc;                    // +0xbdc
};

// STUB: GAME 0x101a6390 register and stack slot order; logic reread block by block (emutest WEAK)
void c_GAM_eyes::Look()
{
    if (!(m_0->m_2d0->m_8 > 0.0f)) {
        m_328 = 0;
        m_324 = 0;
        m_32c = 0;
        m_b30 = 0x7f7fffff;
        m_b34 = 0;
        return;
    }
    float val = 3.402823466e+38f;
    s_COM_SceneLightFog *fog = COM_REN_GetSceneLightFog();
    if (fog->m_0)
        val = (fog->m_10 - fog->m_c) * 0.85f + fog->m_c;
    if (g_1077748c->GetCam()->m_14 <= val)
        val = g_1077748c->GetCam()->m_14;
    float range = m_b44 > val ? val : m_b44;
    c_GAM_ply8 *me = m_0;
    float range2 = range * range;
    float view;
    if (me->m_14)
        view = 10.0f;
    else
        view = m_b64 * 0.5f;
    c_Vector3 pos = me->m_d0;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *p = g_1080c774[i];
        int dead = GAM_Dead(p);
        if (p->m_00 != 1 || dead)
            continue;
        if (!(~p->m_c8 & 0x2000))
            continue;
        if (p->m_cc & 1)
            continue;
        c_Vector3 d = p->m_d0;
        d.x = pos.x - d.x;
        d.y = pos.y - d.y;
        d.z = pos.z - d.z;
        float dist2 = d.z * d.z + d.y * d.y + d.x * d.x;
        if (!(dist2 < range2))
            continue;
        float rel = g_106adef0[p->m_8][me->m_8];
        if (rel > 0.0f)
            continue;
        if (!(rel < 0.0f))
            continue;
        if (p->m_c8 & 0x200)
            val = 1.0f;
        else {
            val = ((float)sqrt(dist2) / m_b44 * (m_b4c - m_b48) + m_b48) * m_bd0;
            switch (GAM_Stance(p)) {
            case 1:
                val *= 0.7f;
                break;
            case 2:
                val *= 0.4f;
                break;
            }
            float speed = V_LenV(p->m_dc) * 0.5f;
            if (speed > 1.0f)
                val *= speed;
            if (!m_328)
                val *= 0.75f;
        }
        if (!((GAM_Rnd1() + 1.0f) * 0.5f < val))
            continue;
        c_Vector3 tp = p->m_d0;
        float ang = (float)atan2(tp.x - pos.x, tp.y - pos.y);
        float myAng = me->m_fc;
        ang = COM_hlp_SetZero2Pi(ang);
        myAng = COM_hlp_SetZero2Pi(myAng);
        if (!((float)fabs(COM_hlp_GetAnglesDiff(myAng, ang)) < view))
            continue;
        c_Vector3 eye = GAM_Eye(me);
        c_Vector3 tgt = p->m_d0;
        unsigned long n = 6;
        c_Vector3 pts[6];
        int crouch = p->m_324 > 0.0;
        ((c_GAM_ply9 *)p)->GetHide(p->m_328, (c_Vector3 *)crouch, &n, pts);
        float f = m_bdc;
        if (COM_COL_IsVisible2(&eye, &tgt, pts, n, &f) >= n)
            continue;
        eye = GAM_Eye(p);
        ((c_GAM_seen *)((char *)this + 0x318))->Add(&eye, (c_GAM_bodyB *)p, rel, 1.0f, 0, 0, 1);
    }
}
