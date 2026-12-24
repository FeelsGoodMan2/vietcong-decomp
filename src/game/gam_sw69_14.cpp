// Swarm 69, part 14: turning-on-the-spot bone animation of a player.
#include <windows.h>
#include <math.h>

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW {
    float Last() { return ((*m_4)->m_frames - 1) / (*m_4)->m_fps; }
    float m_0;
    s_GAM_animInfo **m_4;
};
extern s_GAM_animW *g_10804014[][1005];
struct s_GAM_weapDefA { int _00[30]; int m_78; };

class c_GAM_player {
public:
    void TickAnimBones(float dt);                   // 0x101757f0
    int GetWeapStyle() { return m_448 ? (*m_448)->m_78 : 1; }
    __forceinline int GetAnimStyle(int s)
    {
        if (s == -1)
            return GetWeapStyle();
        if (s == 0) {
            LG(2, "c_GAM_player::GetAnimStyle: from 0");
            return 0;
        }
        return s == 6;
    }
    int _00[0x41];
    float m_104;                    // +0x104
    int _108[0xd0];
    s_GAM_weapDefA **m_448;         // +0x448
    int _44c[0x2d];
    int m_500;                      // +0x500
    int _504[2];
    unsigned int m_50c;             // +0x50c
    int _510[0x3e];
    int m_608;                      // +0x608
    float m_60c, m_610, m_614;
    int m_618, m_61c;
    float m_620, m_624;
    int _628[0x112];
    float m_a70;                    // +0xa70
};

// STUB: GAME 0x101757f0 block placement and store order, logic complete
void c_GAM_player::TickAnimBones(float dt)
{
    int anim;
    if (!(m_608 && m_a70 > 0.0f)) {
        if (m_500 == 1) {
            switch (m_50c) {
            case 0:
                anim = 0x28;
                goto rotate;
            case 1:
                anim = 0x5c;
                goto rotate;
            case 0x32:
                anim = 0x5a;
                goto rotate;
            case 0xc9:
                anim = 0x124;
                goto rotate;
            case 0xc8:
            case 0xcb:
                anim = 0xf0;
                goto rotate;
            case 0xfa:
                anim = 0x122;
                goto rotate;
            case 0x190:
                anim = 0x1b8;
                goto rotate;
            case 0x1c2:
                anim = 0x1ea;
                goto rotate;
            }
        }
        if (!m_608)
            return;
    }
decay:
    m_624 -= dt * 5.0f;
    if (m_624 < 0.0f)
        m_608 = 0;
    return;

rotate:
    if (!m_608) {
        m_608 = 1;
        m_60c = m_610 = m_104;
        m_620 = 0;
        m_614 = 0;
        m_624 = 0;
        return;
    }
    if ((float)fabs(m_610 - m_104) < 0.00174532924f) {
        m_614 += dt;
        if (m_614 > 0.05f)
            goto decay;
        return;
    }
    m_624 += dt * 10.0f;
    if (m_624 > 1.0f)
        m_624 = 1.0f;
    m_614 = 0;
    m_610 = m_104;
    for (;;) {
        dt = COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(m_610), COM_hlp_SetZero2Pi(m_60c));
        if (!((float)fabs(dt) > 1.57079637f))
            break;
        if (dt > 0.0f)
            m_60c -= 1.57079637f;
        else
            m_60c += 1.57079637f;
    }
    m_61c = anim;
    if (dt < 0.0f) {
        m_61c = ++anim;
        dt = -dt;
    }
    m_618 = GetWeapStyle();
    while (!g_10804014[m_618][m_61c]) {
        m_618 = GetAnimStyle(m_618);
        if (!m_618)
            break;
    }
    s_GAM_animW *w = g_10804014[m_618][m_61c];
    if (!w) {
        LG(1, "no rotate animation found: %d", m_61c);
        m_608 = 0;
        return;
    }
    m_620 = w->Last() * (dt * 0.636619747f);
}
