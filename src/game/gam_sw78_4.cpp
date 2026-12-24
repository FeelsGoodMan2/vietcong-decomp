// Swarm 78: command of the radial (HUD) menu.
#include <windows.h>

__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_StopAllSounds();
struct I3D_CameraProp { int _00[15]; int m_3c; };
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();

extern HANDLE g_1077774c;

struct s_GAM_menuItem {
    int m_0;
    int _04[0x20];
    unsigned int m_84;
    int _88[2];
};

class c_HUD_MenuS {
public:
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    unsigned int m_10;
    s_GAM_menuItem *m_14;

    void Clear()
    {
        if (m_14) {
            HeapFree(g_1077774c, 0, m_14);
            m_14 = 0;
        }
        m_10 = 0;
        m_4 = 0;
        m_0 = 0;
    }
    void Check(unsigned int id)
    {
        if (id == 0) {
            for (unsigned int i = 0; i < m_10; i++)
                if (m_14[i].m_0 & 1)
                    m_14[i].m_0 |= 2;
        } else {
            for (unsigned int i = 0; i < m_10; i++)
                if (m_14[i].m_84 == id) {
                    m_14[i].m_0 |= 2;
                    break;
                }
        }
    }
};
extern c_HUD_MenuS g_1071dad0;
extern c_HUD_MenuS g_10768790;

class c_GAM_srvList {
public:
    void Collect(int *out, unsigned int *cnt);      // 0x10117aa0
};

class c_GAM_plyS;
class c_GAM_player;
class c_GAM_ply8 {
public:
    int _00[2];
    int m_8;                        // +8
    int _0c[0x40];
    int *m_10c;                     // +0x10c
};
extern c_GAM_ply8 *g_1080d458;

struct s_GAM_ent920 {
    char _000[0x74c];
    int m_74c;
    char _750[0x898 - 0x750];
    float m_898;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
};
extern float g_106adef0[10][10];

class c_GAM_misEnd {
public:
    void Tick2();                                   // 0x10135d00
};
class c_GAM_d28b {
public:
    void Func_10135ba0();                           // 0x10135ba0
    void Init();                                    // 0x10135cc0
};
extern int g_10777d28;

extern int g_10770d58[];
extern unsigned int g_10768748;
extern int g_1075ca50;
extern int g_10777384;
extern int g_1077733c;

void GAM_10117b30(int type, int v);                 // 0x10117b30
void GAM_10139b10(int i);                           // 0x10139b10
void GNET_SendComCo(int to, unsigned int a, unsigned int b, int c); // 0x10165410
void GAM_OrderFollow();                             // 0x101a2930
void GAM_CallRegroup();                             // 0x101a2a20
void GAM_101a2b90();                                // 0x101a2b90
void GAM_101a2d80();                                // 0x101a2d80
void GAM_AI_OrderFollow();                          // 0x101a2fa0
void GAM_101a3120();                                // 0x101a3120
void GAM_CallNear(c_GAM_plyS *p);                   // 0x101abca0
void GAM_ResetGroupPts(c_GAM_player *pl);           // 0x101abd50
int GAM_101abdc0(c_GAM_player *self);               // 0x101abdc0
void GAM_SetPlMode5(c_GAM_player **pl, unsigned int n); // 0x101abe50
void GAM_SetPlMode2(c_GAM_player **pl, unsigned int n); // 0x101abea0
void GAM_SetPlFollowCur(c_GAM_player **pl, unsigned int n); // 0x101abef0
void GAM_SetPlMode0(c_GAM_player **pl, unsigned int n); // 0x101abf50
struct s_SC_aiOwner;
void SC_AI_ResetToPlayer(s_SC_aiOwner **list, unsigned int n); // 0x101abf90
void GAM_ResetAiList(c_GAM_player **list, unsigned int n); // 0x101ac010
int GAM_QuickLoad(int testOnly);                    // 0x101b8ad0

// FUNCTION: GAME 0x10118070
void GAM_MenuCommand(unsigned int cmd)
{
    switch (cmd) {
    case 31:
        GAM_CallNear((c_GAM_plyS *)g_1080d458);
        break;
    case 34:
        g_1071dad0.Clear();
        GAM_10117b30(3, (int)g_1080d458);
        return;
    case 20:
    case 21:
    case 23:
    case 24:
    case 32:
    case 33:
        g_1075ca50 = cmd;
        g_1071dad0.Clear();
        GAM_10117b30(4, (int)g_1080d458);
        return;
    case 22:
        GAM_101abdc0((c_GAM_player *)g_1080d458);
        break;
    case 25:
        GAM_ResetGroupPts((c_GAM_player *)g_1080d458);
        break;
    case 0x32:
        GAM_CallRegroup();
        break;
    case 0x33:
        GAM_AI_OrderFollow();
        break;
    case 0x34:
        GAM_OrderFollow();
        break;
    case 0x35:
        GAM_101a2d80();
        break;
    case 0x36:
        GAM_101a2b90();
        break;
    case 0x37:
        GAM_101a3120();
        break;
    case 0x38: {
        s_GAM_ent920 *e = ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00();
        int snd;
        if (e->m_74c) {
            snd = g_1080d458->m_8 ? 0x28ea : 0x2a9a;
            e->m_898 = 15.0f;
        } else {
            snd = g_1080d458->m_8 ? 0x28eb : 0x2a9b;
        }
        if (!REN_Get_REN_camera()->m_3c)
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), snd, COM_SndCtrl_Create(g_1080d458, 6, 0), 6,
                           (unsigned long)g_1080d458, 0x80007000, 0, 0);
        e->m_74c = e->m_74c == 0;
        break;
    }
    case 1001:
        g_10777384 = 2;
    case 1000:
        g_10768790.Clear();
        return;
    case 1002:
        g_10768790.Clear();
        ((c_GAM_misEnd *)&g_10777d28)->Tick2();
        return;
    case 1003:
        g_10768790.Clear();
        ((c_GAM_d28b *)&g_10777d28)->Func_10135ba0();
        return;
    case 1004:
        g_10768790.Clear();
        SNDS_StopAllSounds();
        ((c_GAM_d28b *)&g_10777d28)->Init();
        return;
    case 1005:
        if (!GAM_QuickLoad(1))
            return;
        g_10768790.Clear();
        SNDS_StopAllSounds();
        g_1077733c = 1;
        return;
    case 1010:
        GAM_10139b10(1);
        break;
    case 1011:
        GAM_10139b10(2);
        break;
    case 1012:
        GAM_10139b10(3);
        break;
    case 1013:
        GAM_10139b10(4);
        break;
    case 1014:
        GAM_10139b10(5);
        break;
    case 1015:
        GAM_10139b10(6);
        break;
    case 30:
        break;
    default:
        if (cmd >= 0x64 && cmd <= 0x6d) {
            g_1071dad0.Clear();
            GAM_10117b30(cmd - 0x59, (int)g_1080d458);
            return;
        }
        if (cmd >= 0x6e && cmd <= 0xc7) {
            unsigned int n = cmd - 0x6e;
            GNET_SendComCo(*g_1080d458->m_10c, n / 10, n % 10, 0);
        }
        if (cmd < 9) {
            g_1071dad0.Check(cmd);
            ((c_GAM_srvList *)&g_1071dad0)->Collect(g_10770d58, &g_10768748);
            switch (g_1075ca50) {
            case 32:
                SC_AI_ResetToPlayer((s_SC_aiOwner **)g_10770d58, g_10768748);
                break;
            case 33:
                GAM_ResetAiList((c_GAM_player **)g_10770d58, g_10768748);
                break;
            case 20:
                GAM_SetPlMode5((c_GAM_player **)g_10770d58, g_10768748);
                break;
            case 21:
                GAM_SetPlMode2((c_GAM_player **)g_10770d58, g_10768748);
                break;
            case 23:
                GAM_SetPlMode0((c_GAM_player **)g_10770d58, g_10768748);
                break;
            case 24:
                GAM_SetPlFollowCur((c_GAM_player **)g_10770d58, g_10768748);
                break;
            }
        }
        break;
    }
    g_1071dad0.Clear();
}
