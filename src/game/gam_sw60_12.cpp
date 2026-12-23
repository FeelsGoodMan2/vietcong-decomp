// Swarm 60, part 12: per-frame update of the HUD timers.
#include <windows.h>

struct s_INP_UniControl { int _00; };
__declspec(dllimport) float INP_UC_GetStatus(s_INP_UniControl *c);

class c_GAM_auras14 { public: void Tick(float dt); }; // 0x10127260
class c_HUD_MenuS { public: void Tick(float dt); };   // 0x10117860
class c_GAM_typer { public: void Tick(float dt); };   // 0x1011e570
class c_GAM_viewCfg {
public:
    void Func_10127c30();                           // 0x10127c30
    int _00[3];
    float m_0c, m_10;
};
extern c_GAM_auras14 g_107620f8;
extern c_HUD_MenuS g_1071dad0, g_10768790;
extern c_GAM_typer g_10770e58;
extern float g_1071d8c0[], g_1020962c[];
extern float g_1075ca54, g_10777374;
extern int g_10779294;
struct s_GAM_rel12 { unsigned int m_0; int m_4; float m_8; };
extern s_GAM_rel12 g_10723318;
extern void *g_10723420;
extern float g_10770edc;
extern int g_1075cda0, g_1075cda4;
extern float g_1075cda8, g_1075cdac;
extern void *g_1080d458;
extern float g_10777430, g_10777434, g_10777438, g_10209624, g_10777334, g_1075c278, g_10209628;
extern float g_1077735c[];
extern s_INP_UniControl g_10777bf0;
extern int g_10777338;
extern c_GAM_viewCfg *g_10777378;

// FUNCTION: GAME 0x10116f20
void GAM_10116f20(float dt)
{
    g_107620f8.Tick(dt);
    g_1071dad0.Tick(dt);
    g_10768790.Tick(dt);
    for (unsigned int i = 0; i < 4; i++) {
        g_1071d8c0[i] -= g_1020962c[i] * dt;
        if (g_1071d8c0[i] < 0.0f)
            g_1071d8c0[i] = 0.0f;
    }
    g_10770e58.Tick(dt);
    g_1075ca54 -= dt;
    if (g_10779294) {
        if (g_10777374 < 0.0f)
            g_10777374 = 0.0f;
        g_10777374 += dt;
        if (g_10777374 > 2.0f)
            g_10777374 = 2.0f;
    } else {
        g_10777374 -= dt;
    }
    for (unsigned int j = 0; j < g_10723318.m_0; j++) {
        g_10723318.m_8 -= dt;
        if (g_10723318.m_8 <= 0.0f) {
            g_10723318.m_0--;
            j--;
        }
    }
    if (g_10723420) {
        g_10770edc -= dt;
        if (g_10770edc <= 0.0f)
            g_10723420 = 0;
    }
    if (g_1075cda0) {
        if (!g_1080d458) {
            g_1075cda0 = 0;
            g_1075cda4 = 0;
        } else {
            g_1075cdac -= dt;
            switch (g_1075cda4) {
            case 1:
                g_1075cda8 += dt * 4.0f;
                if (g_1075cda8 >= 1.0f) {
                    g_1075cda8 = 1.0f;
                    g_1075cda4 = 2;
                }
                break;
            case 3:
                g_1075cda8 -= dt * 4.0f;
                if (g_1075cda8 <= 0.0f) {
                    g_1075cda8 = 0.0f;
                    g_1075cda4 = 0;
                    g_1075cda0 = 0;
                    g_1075cdac = 0.0f;
                }
                break;
            }
        }
    }
    if (g_10777434 != 0.0f && g_10777430 != g_10777438) {
        if (g_10777438 < g_10777430) {
            g_10777438 += g_10777434 * dt;
            if (g_10777438 > g_10777430) {
                g_10777438 = g_10777430;
                g_10777434 = 0.0f;
            }
        } else {
            g_10777438 -= g_10777434 * dt;
            if (g_10777438 < g_10777430) {
                g_10777438 = g_10777430;
                g_10777434 = 0.0f;
            }
        }
    }
    for (unsigned int k = 0; k < 6; k++)
        g_1077735c[k] -= dt + dt;
    if (INP_UC_GetStatus(&g_10777bf0) != 0.0f) {
        if (g_10209624 > 0.0f)
            g_10209624 = -1.0f;
        g_10777334 += dt * 6.0f;
        if (g_10777334 > 1.0f)
            g_10777334 = 1.0f;
    } else {
        g_10777334 -= dt * 6.0f;
        if (g_10777334 < 0.0f)
            g_10777334 = 0.0f;
    }
    if (g_10209624 > 0.0f)
        g_10209624 -= dt;
    if (g_10209624 >= 0.0f) {
        g_1075c278 += dt * 6.0f;
        if (g_1075c278 > 1.0f)
            g_1075c278 = 1.0f;
    } else {
        g_1075c278 -= dt * 6.0f;
        if (g_1075c278 < 0.0f)
            g_1075c278 = 0.0f;
    }
    if (g_10777338) {
        g_10209628 += dt;
        if (g_10209628 > 1.0f)
            g_10209628 = 1.0f;
    } else {
        g_10209628 -= dt;
        if (g_10209628 < 0.6f)
            g_10209628 = 0.6f;
    }
    c_GAM_viewCfg *p = g_10777378;
    if (p && p->m_10 < p->m_0c) {
        p->Func_10127c30();
        float t = p->m_10;
        t += dt;
        p->m_10 = t;
    }
}
