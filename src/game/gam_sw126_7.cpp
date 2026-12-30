// Swarm 126: splash exit, game/editor mode switches and the spectator player count message.
#include <windows.h>
#include <stdio.h>
#include <logs.h>

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};
class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                 // +0x4c
};

extern int g_1071bab0;
extern c_GAM_ref8 *g_1071bb38[6];
extern c_GAM_refObj *g_1071bad4;
extern int g_1071bb24;
extern unsigned long g_1071bb64;
extern int g_10777858;
extern int g_1077846c;
extern int g_10779260;
extern int g_10777728;
extern char g_10778340[];
extern c_GAM_drv7 *g_1077748c;

void GAM_GuiShutdown();                             // 0x100011b0
void GAM_ChangeEditor_Game(int force, int game, int phys, int load); // 0x1013c240
void GAM_100e5d60();                                // 0x100e5d60
int GAM_100e5900(int *out, char **outBuf, char *file); // 0x100e5900

// FUNCTION: GAME 0x100e5870
void GG_SPLASH_Exit()
{
    if (g_1071bab0 == 1) {
        for (unsigned int i = 0; i < 6; i++)
            g_1071bb38[i]->Release();
    }
    g_1071bad4->Release();
    if (g_1071bb24) {
        SNDS_Player_Destroy(g_1071bb64);
        GAM_GuiShutdown();
    }
}

// FUNCTION: GAME 0x10138a80
void GAM_PHS_Init()
{
    if (g_10777858 == 7) {
        g_10777858 = 2;
        GAM_ChangeEditor_Game(0, 1, 0, 0);
    } else {
        GAM_ChangeEditor_Game(0, 1, 1, 0);
        g_10777858 = 7;
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

// FUNCTION: GAME 0x10139a30
void GAM_DED_GMNU_Init(void *file)
{
    int mode = g_10777858;
    if (mode == 0x13) {
        GAM_100e5d60();
        g_10777858 = g_1077846c;
        COM_SndExt_PlayPlayers();
    } else {
        g_1077846c = mode;
        g_10779260 = 1;
        COM_SndExt_PausePlayers();
        GAM_100e5900(&g_10779260, (char **)&g_10777728, (char *)file);
        g_10777858 = 0x13;
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

struct s_GAM_netPlS {
    unsigned char _00[0x88];
    unsigned char m_88;
};
struct s_GAM_msg2b { unsigned char m_type; unsigned char m_sub; };
extern float g_107cfc44;
extern unsigned int g_107cfc40;
extern int g_107c0c24[];
extern s_GAM_netPlS *g_107ae9c8[64];
extern unsigned int g_1020db44;
extern s_GAM_msg2b g_107ad07e;
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800

// FUNCTION: GAME 0x10169e70
void GAM_10169e70(float dt)
{
    unsigned int c, j;
    int id;

    g_107cfc44 -= dt;
    if (!(g_107cfc44 > 0.0f)) {
        for (unsigned int i = 0; i < g_107cfc40; i++) {
            id = g_107c0c24[i];
            c = 0;
            __try {
                for (j = 0; j < 64; j++)
                    if (g_107ae9c8[j] && !g_107ae9c8[j]->m_88)
                        c++;
            } __except (1) {
                COM_AddToLogFile("dev\\srv_wrn.txt", "Spectator err");
                c = g_1020db44;
            }
            if (c < g_1020db44) {
                g_107ad07e.m_type = 0x61;
                g_107ad07e.m_sub = 1;
                GAM_1014b800(id, &g_107ad07e, 2, 1, 0);
            } else {
                g_107ad07e.m_type = 0x61;
                g_107ad07e.m_sub = 0;
                GAM_1014b800(id, &g_107ad07e, 2, 1, 0);
            }
        }
        g_107cfc40 = 0;
    }
}
