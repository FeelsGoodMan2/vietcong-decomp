// Part A group 3: gfx trampoline, AI/pickup/weapon-model/speech helpers.
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_gfxDlg {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b); // 0x101106e0
};

class c_GAM_c84d0 {
public:
    void Func_100c84d0();

    unsigned char _000[0x724];
    int m_724;
    int m_728;
};

struct s_GAM_nat82 {
    unsigned int m_0;
    void *m_4;
    int _08[5];
};
extern s_GAM_nat82 g_106ae08c[10];

class c_GAM_pickup {
public:
    void Taken();

    int _00[11];
    unsigned int m_2c;
    void *m_30;
    int _34[2];
    unsigned char m_3c[64];
};

class c_GAM_wmodel {
public:
    int m_0;
    int _04[6];
    int m_1c;
    int _20[3];
};
extern c_GAM_wmodel g_106bf1a8[230];

class c_GAM_ply8 {
public:
    unsigned char _00[0xc8];
    unsigned int m_c8;
};
extern c_GAM_ply8 *g_1080d458;

class c_GAM_6b4508 {
public:
    void Update();                                  // 0x100cdfd0
    void Func_100cdee0();

    int m_0;
    c_GAM_ply8 *m_4;
};

class c_GAM_radioS {
public:
    void Update();                                  // 0x100cdfd0
    void ClrBusy();

    int m_0;
    c_GAM_ply8 *m_4;
};

extern int g_1076877c;
extern int g_10768780;
extern int g_10768784;
extern unsigned int g_10770d54;

struct s_GAM_subt {
    int _00[6];
    int m_18;
    int _1c[2];
    int m_24;
    int _28[9];
};
extern s_GAM_subt g_10775d00[25];

// FUNCTION: GAME 0x1010fb90
int GAM_1010fb90(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_gfxDlg *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100c84d0
void c_GAM_c84d0::Func_100c84d0()
{
    m_724 = 0;
    m_728 = 0;
}

// STUB: GAME 0x100c9530 dead stack store scheduled before loop increment
void GAM_100c9530()
{
    volatile unsigned int x;
    int n = 10;
    s_GAM_nat82 *p = g_106ae08c;
    do {
        unsigned int v = p->m_0;
        p++;
        x = v;
    } while (--n);
}

// FUNCTION: GAME 0x100cb7e0
void c_GAM_pickup::Taken()
{
    if (m_30)
        memset(m_30, 0, m_2c);
    for (unsigned int i = 0; i < 64; i++)
        m_3c[i] |= 2;
}

// FUNCTION: GAME 0x100cd610
int GAM_100cd610(int a, int b)
{
    for (unsigned int i = 1; i < 230; i++) {
        if (g_106bf1a8[i].m_0 == a) {
            if (!b) {
                if (!g_106bf1a8[i].m_1c)
                    return i;
            } else {
                if (g_106bf1a8[i].m_1c)
                    return i;
            }
        }
    }
    return 0;
}

// FUNCTION: GAME 0x100cdee0
void c_GAM_6b4508::Func_100cdee0()
{
    if (m_0 == 1) {
        if (m_4 != g_1080d458) {
            m_4->m_c8 |= 1;
        } else {
            g_1080d458->m_c8 |= 2;
            return;
        }
    }
    g_1080d458->m_c8 |= 1;
    Update();
}

// FUNCTION: GAME 0x100cdf20
void c_GAM_radioS::ClrBusy()
{
    if (m_0 == 1 && m_4 != g_1080d458)
        m_4->m_c8 &= ~1;
    if (g_1080d458) {
        g_1080d458->m_c8 &= ~2;
        g_1080d458->m_c8 &= ~1;
    }
    Update();
}

// FUNCTION: GAME 0x1011a960
void GAM_1011a960()
{
    if (g_1076877c)
        COM_message("HUD_SPCH_RadistBegin() error");
    g_1076877c = ++g_10768780;
    g_10768784 = 1;
}

// FUNCTION: GAME 0x1011a9a0
void GAM_1011a9a0()
{
    if (!g_1076877c)
        COM_message("HUD_SPCH_RadistEnd() error");
    int i;
    for (i = g_10770d54 - 1; i != -1; i--)
        if (g_10775d00[i].m_18 == g_1076877c)
            break;
    g_10775d00[i].m_24 = 1;
    g_1076877c = 0;
}
