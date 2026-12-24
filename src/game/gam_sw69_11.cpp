// Swarm 69, part 11: player health change.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

class c_ISKE;
struct s_sphere;
struct I3D_CameraProp { int _00[15]; int m_3c; };
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) void ISKE_DTH_Init(c_ISKE *s, int a);

class c_GAM_player;
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

class c_GAM_blips {
public:
    void Add(int id, float d);                      // 0x10126d40
};
extern c_GAM_blips g_10723318;
class c_GAM_shake {
public:
    void Add(float v);                              // 0x101c2770
};
extern c_GAM_shake g_108125f0;
class c_GAM_PlScript {
public:
    void Hit(void *by);                             // 0x101aa6a0
    void Kill(void *by);                            // 0x101aa770
    int _00[6];
    void *m_18;
};
extern c_GAM_PlScript *g_10802e18[];
extern unsigned int g_1080d454;
extern c_GAM_player *g_1080d458;
extern int g_10777fbc, g_1020da7c;
extern float g_1080d474;

class c_GAM_plP {
public:
    void Shout(int id, unsigned int num, float a, float b, float c); // 0x1017ba70
    int Knock(s_sphere *s);                         // 0x10188880
};
class c_GAM_ply8 {
public:
    void SetPain(float hp);                         // 0x1018d600
};

struct s_GAM_PL_10c {
    int _00[0xbf4];
    DWORD m_2fd0;
    int m_2fd4;
    DWORD m_2fd8;
    float m_2fdc;
};
struct s_GAM_hp { int _00[2]; float m_8; int _0c; float m_10; int _14[3]; float m_20; };

class c_GAM_player {
public:
    void Func_10188e70(float a, int b, int c, float d, int e); // 0x10188e70
    void Die();                                     // 0x10188a10

    int _00;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;                       // +0x14
    int _18[0x2c];
    unsigned int m_c8;              // +0xc8
    int _cc[0x10];
    s_GAM_PL_10c *m_10c;            // +0x10c
    int _110[0x70];
    s_GAM_hp *m_2d0;                // +0x2d0
    int _2d4[0x29];
    c_ISKE *m_378;                  // +0x378
    int _37c[0xaf];
    int m_638;                      // +0x638
    int _63c[0x82];
    float m_844, m_848, m_84c, m_850, m_854, m_858;
    int _85c[0xac];
    int m_b0c;                      // +0xb0c
    int _b10[0x4b];
    float m_c3c, m_c40, m_c44, m_c48;
};

// STUB: GAME 0x10188e70 store scheduling in the death block
void c_GAM_player::Func_10188e70(float hp, int by, int a, float t, int b)
{
    if (!(hp < m_2d0->m_8))
        return;
    float dmg = m_2d0->m_8 - hp;
    if (by && this == g_1080d458)
        g_10723318.Add(by, dmg);
    if (dmg > 5.0f && !g_10777fbc) {
        if (m_4 == 1) {
            float v = hp;
            if (v > 100.0f)
                v = 100.0f;
            float u = (v - 5.0f) * 0.0105263162f;
            float w = 0.9f - u * 0.6f;
            if (!(w > m_c44)) {
                m_c44 = m_c48 = w;
                m_c3c = m_c40 = u * 0.8f + 0.2f;
            }
        }
        ((c_GAM_plP *)this)->Shout(3, 0x3e8, 0.8f, 0.05f, 0.6f);
        if (g_1020da7c == 2 && m_4 == 1) {
            if (!m_8 && !REN_Get_REN_camera()->m_3c && !(g_1080d474 > 0.0f)) {
                g_1080d474 = 3.0f;
                if (-m_2d0->m_10 < m_2d0->m_8) {
                    unsigned long snd;
                    if (!m_8) {
                        if (dmg < 30.0f)
                            snd = 0x2ae6;
                        else if (dmg < 60.0f)
                            snd = 0x2ae7;
                        else
                            snd = 0x2ae8;
                    } else {
                        if (dmg < 30.0f)
                            snd = 0x290e;
                        else if (dmg < 60.0f)
                            snd = 0x290f;
                        else
                            snd = 0x2910;
                    }
                    SNDS_PlaySound(COM_SndExt_GetPlayer(1), snd, COM_SndCtrl_Create(0, 5, 0), 5,
                                   (unsigned long)g_1080d458, 0x7000, 0, 0);
                }
            }
        } else if (hp < 0.0f) {
            if (!b) {
                if (rand() % 10 < 7)
                    GAM_AiSay(this, 9, 0.2f, 0.4f, 0);
                else
                    GAM_AiSay(this, 0xb, 0.2f, 0.4f, 0);
            }
        } else if (dmg < 60.0f)
            GAM_AiSay(this, 8, 0.2f, 0.4f, 0);
        else
            GAM_AiSay(this, 9, 0.2f, 0.4f, 0);
    }
    float f = dmg * m_2d0->m_20;
    if (m_848 < f) {
        m_844 = m_848 = f;
        m_84c = (rand() * 6.103701889514923e-05f - 1.0f) * f * 0.4f;
        m_850 = (rand() * 6.103701889514923e-05f - 1.0f) * f * 0.4f;
        if (m_848 > 0.0f) {
            float k = m_848 / m_844;
            m_854 = k * m_84c;
            m_858 = k * m_850;
        }
    }
    if (this == g_1080d458)
        g_108125f0.Add(dmg * 1.5f);
    int dead = !(m_2d0->m_8 > 0.0f);
    if (hp <= 0.0f && (m_c8 & 0x8000))
        hp = -m_2d0->m_10 - 1.0f;
    if (g_1020da7c != 2 && hp <= 0.0f)
        hp = -m_2d0->m_10 - 1.0f;
    m_2d0->m_8 = hp;
    ((c_GAM_ply8 *)this)->SetPain(dmg);
    if (!(-m_2d0->m_10 < m_2d0->m_8)) {
        if (!m_638 && !m_b0c && !((c_GAM_plP *)this)->Knock((s_sphere *)a)) {
            m_638 = 2;
            if (!m_14) {
                ISKE_DTH_Init(m_378, 1);
                s_GAM_PL_10c *q = m_10c;
                q->m_2fd0 = timeGetTime();
                m_10c->m_2fd4 = 4;
            }
        }
        m_10c->m_2fdc = t;
        Die();
    } else if (!dead && m_2d0->m_8 <= 0.0f) {
        m_10c->m_2fdc = t;
        Die();
        m_638 = 1;
    }
    for (unsigned int i = 0; i < g_1080d454; i++) {
        if (g_10802e18[i]->m_18 == m_10c) {
            if (!dead && m_2d0->m_8 <= 0.0f)
                g_10802e18[i]->Kill((void *)by);
            else
                g_10802e18[i]->Hit((void *)by);
            return;
        }
    }
}
