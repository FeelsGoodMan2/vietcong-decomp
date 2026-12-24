// Swarm 69, part 16: join game dialog messages.
#include <windows.h>

struct s_NetStatistics {
    int m_0;
    int m_4;
    char *m_8;
    unsigned long m_c;
};
struct s_VER_Settings {
    int m_00;
    unsigned long m_04;
    unsigned char _08[0x14];
    unsigned long m_1c;
};
struct t_NetGameInit {
    int m_size;
    int _04;
    char *m_8;
    char *m_c;
    char *m_10;
    int _14[3];
};
struct s_GAM_netInit {
    int m_size;                     // +0x00
    GUID m_guid;                    // +0x04
    int m_14;
    char m_name[0x104];             // +0x18
    int m_11c;
    int m_120;
};
struct s_GAM_joinInfo {
    void *m_0;
    void *m_4;
    char *m_8;
    char *m_c;
    int m_10;
    int m_14;
};

__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long id);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) int VER_GetVersionInfo(s_VER_Settings *s);
__declspec(dllimport) unsigned int NET_InitConnection(unsigned long a, unsigned long b, void *info,
    int (*cb)(unsigned long, void *, void *, void *, void *), void **out, void *ctx);
__declspec(dllimport) unsigned int NET_EnumGames(void *p);
__declspec(dllimport) unsigned int NET_EnumGamesTick(void *p);
__declspec(dllimport) unsigned int NET_EnumGamesStop(void *p);
__declspec(dllimport) unsigned int NET_JoinGame(void *p, void *game, t_NetGameInit *init);
__declspec(dllimport) unsigned int NET_SendUsageStatistics(void *p, s_NetStatistics *s);

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10023a30();                                 // 0x10023a30
class c_GAM_d60;
void GAM_10103970(int a, int b, int c, int d, c_GAM_d60 *o); // 0x10103970
class c_GAM_wndText { public: void SetTextW(const unsigned short *s); }; // 0x10002c40

extern const GUID g_101e8858;
extern int g_1071c0d0;
extern unsigned long g_1071bb64;
extern int *g_1071bbb4, *g_1071bb8c;
extern char g_1071bc04[], g_1071c124[], g_1071c228[], g_1071c680[], *g_1071cba0;
extern unsigned short g_1071c240[];
extern HANDLE g_1077774c;

class c_GUI_wndR {
public:
    int OnMsg(int msg, unsigned int a, int b);      // 0x10001b70
};
class c_GAM_joinDlg : public c_GUI_wndR {
public:
    int Msg(int msg, unsigned int a, int b);        // 0x10104670
    void Done(int a, int b);                        // 0x10104200
    int _000[63];
    c_GAM_wndText *m_fc;            // +0xfc
    int _100[22];
    void *m_158;                    // +0x158
    int m_15c;
    unsigned int m_160;
    void *m_164;
    int m_168;
    s_GAM_joinInfo *m_16c;
};

// STUB: GAME 0x10104670 register save order and a 4 byte frame difference, logic complete
int c_GAM_joinDlg::Msg(int msg, unsigned int a, int b)
{
    s_GAM_netInit init;
    unsigned short name[0x104];
    unsigned short text[200];
    t_NetGameInit game;
    s_VER_Settings ver;
    s_NetStatistics st;
    if (msg == 0x25) {
        switch (m_15c) {
        case 6:
            SNDS_PlaySound(g_1071bb64, 0x1f6, 0, 0, 0, 0, 0, 0);
            SNDS_Player_RenderFrame(g_1071bb64);
            m_15c = 0;
            break;
        case 1:
            m_15c = 2;
            return 1;
        case 2: {
            GAM_ZeroMem(&init, sizeof(init));
            init.m_guid = g_101e8858;
            init.m_size = sizeof(init);
            init.m_14 = 0;
            GAM_StrCpy(init.m_name, g_1071c680);
            init.m_120 = 0;
            init.m_11c = g_1071c0d0;
            SNDS_PlaySound(g_1071bb64, 0x2a7, 0, 0, 0, 0, 0, 0);
            SNDS_Player_RenderFrame(g_1071bb64);
            unsigned int r = NET_InitConnection(3, 3, &init,
                (int (*)(unsigned long, void *, void *, void *, void *))GAM_10103970, &m_158, this);
            if (r != 0 && r != 0x10b && r != 0xa) {
                m_15c = 6;
                m_fc->SetTextW(WTXT_Get(0x1809));
                Done(1, 0);
                return 1;
            }
            r = NET_EnumGames(m_158);
            if (r != 0 && r != 0x10b && r != 0xa) {
                m_15c = 6;
                m_fc->SetTextW(WTXT_Get(0x180a));
                Done(1, 0);
                return 1;
            }
            m_15c = 3;
            m_160 = GAM_10023a30() + 7000;
            return 1;
        }
        case 3:
            NET_EnumGamesTick(m_158);
            if ((unsigned int)GAM_10023a30() > m_160) {
                m_15c = 6;
                m_fc->SetTextW(WTXT_Get(0x180a));
                Done(1, 0);
                return 1;
            }
            break;
        case 5: {
            GAM_StrToWcs(name, g_1071c124);
            GAM_WSprintf(text, (const unsigned short *)L"%s: %s", WTXT_Get(0x1808), name);
            m_fc->SetTextW(text);
            Done(0, 0);
            m_15c = 4;
            return 1;
        }
        case 4: {
            if ((unsigned int)GAM_StrLen(g_1071bc04) > 0x16)
                g_1071bc04[0x14] = 0;
            if (m_168 && GAM_StrLen(g_1071bc04)) {
                GAM_StrCpy(g_1071c228, g_1071bc04);
                GAM_StrToWcs(g_1071c240, g_1071c228);
            }
            GAM_ZeroMem(&game, sizeof(game));
            game.m_size = sizeof(game);
            game.m_8 = g_1071c124;
            game.m_c = g_1071c228;
            game.m_10 = g_1071cba0;
            unsigned int r = NET_JoinGame(m_158, m_164, &game);
            if (r != 0 && r != 0x10b && r != 0xa) {
                if (r == 0x110) {
                    SNDS_PlaySound(g_1071bb64, 0x1f6, 0, 0, 0, 0, 0, 0);
                    SNDS_Player_RenderFrame(g_1071bb64);
                    m_fc->SetTextW(WTXT_Get(0x1812));
                    m_15c = 8;
                    Done(1, 1);
                    return 1;
                }
                m_15c = 6;
                m_fc->SetTextW(WTXT_Get(0x180c));
                Done(1, 0);
                return 1;
            }
            if (!VER_GetVersionInfo(&ver))
                ver.m_1c = 0;
            st.m_c = ver.m_1c;
            st.m_4 = 0x2751;
            st.m_8 = "Launched from GameSpy Arcade";
            st.m_0 = 0;
            NET_SendUsageStatistics(m_158, &st);
            m_fc->SetTextW(WTXT_Get(0x180d));
            m_15c = 7;
            Done(0, 0);
            return 1;
        }
        case 7: {
            NET_EnumGamesStop(m_158);
            s_GAM_joinInfo *p = (s_GAM_joinInfo *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_joinInfo));
            GAM_ZeroMem(p, sizeof(s_GAM_joinInfo));
            p->m_0 = m_158;
            p->m_4 = m_164;
            p->m_8 = g_1071c228;
            p->m_10 = 4;
            p->m_14 = m_168 == 0;
            p->m_c = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(g_1071c124) + 1);
            GAM_StrCpy(p->m_c, g_1071c124);
            m_16c = p;
            *g_1071bbb4 = 4;
            *g_1071bb8c = (int)p;
            SNDS_PlaySound(g_1071bb64, 0x3a7, 0, 0, 0, 0, 0, 0);
            SNDS_Player_RenderFrame(g_1071bb64);
            break;
        }
        }
        return 1;
    }
    return OnMsg(msg, a, b);
}
