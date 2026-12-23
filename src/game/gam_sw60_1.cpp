// Swarm 60, part 1: join menu loadout page.
#include <windows.h>
#include <math.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

struct s_GAM_spawn {
    int _00[5];
    float m_14[20];
    float m_64[9];
    float m_88;
    float m_8c;
    unsigned int m_90;
    int _94[24];
};
extern s_GAM_spawn g_10797df0[2][40];
struct s_GAM_wpDef { int m_0; int m_4; unsigned long m_8; int _0c[26]; int m_74; };
extern s_GAM_wpDef *g_10830024[0xa0];
extern int g_107ad074;
extern int g_1020daf0;
extern int g_1020daf4[20];
int GAM_ActiveSide();                               // 0x100367d0
void GAM_ApplyLoadout(int a);                       // 0x10162310

inline int GAM_WeapId(s_GAM_spawn *s, float x)
{
    float f = x / s->m_8c - s->m_88;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GetWeap() failed");
    return 0;
}

struct s_GAM_slotBtn {
    char m_key;
    char _01[3];
    int m_4;
    int m_8;
    unsigned short *m_text;
    int m_10;
};
struct s_GAM_loadDesc {
    int m_id;                       // +0x00
    int _04[32];
    float m_84;                     // +0x84
    int m_88;
    int m_8c;
    int m_90;
    s_GAM_slotBtn m_btn[12];
    int m_184[4];
};

class c_GAM_joinMenu {
public:
    int SetPage(int key, int snd);                  // 0x1013da00
    void Func_1013d160();

    int m_0;
    int m_4;
    int _08;
    int m_c;
    int m_10;
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    s_GAM_loadDesc m_1c;            // +0x1c
    int m_1b0[13];                  // +0x1b0
};

// STUB: GAME 0x1013d160 register choice in the last loop
void c_GAM_joinMenu::Func_1013d160()
{
    m_0 = 3;
    if (g_10797df0[GAM_ActiveSide()][m_14].m_90 == 0) {
        SetPage(0, 0);
        return;
    }
    m_c = 0;
    memset(m_1b0, 0, sizeof m_1b0);
    memset(&m_1c, 0, sizeof m_1c);
    m_1c.m_id = 0x3f1;
    m_1c.m_84 = 1.0f;
    m_1c.m_88 = 0xbda86e;
    m_1c.m_8c = 0x503f3824;
    unsigned int i;
    for (i = 0; i < g_10797df0[GAM_ActiveSide()][m_14].m_90; i++) {
        m_1c.m_btn[i].m_key = (char)(i + '1');
        s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
        m_1c.m_btn[i].m_4 = g_10830024[GAM_WeapId(s, s->m_64[i])]->m_4;
        s = &g_10797df0[GAM_ActiveSide()][m_14];
        m_1c.m_btn[i].m_text = WTXT_Get(g_10830024[GAM_WeapId(s, s->m_64[i])]->m_8);
        m_1b0[i] = i + 2;
    }
    if (g_10797df0[GAM_ActiveSide()][m_14].m_90 > 0) {
        s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
        m_18 = GAM_WeapId(s, s->m_64[0]);
    } else {
        m_18 = 0;
    }
    g_1020daf0 = 20;
    for (unsigned int k = 0; k < 20; k++) {
        s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
        int id = GAM_WeapId(s, s->m_14[k]);
        g_1020daf4[k] = id;
        if (id && g_10830024[id] && g_10830024[id]->m_74 == 10 && !g_107ad074)
            g_1020daf4[k] = 0;
    }
    g_1020daf4[2] = m_18;
    GAM_ApplyLoadout(1);
}
