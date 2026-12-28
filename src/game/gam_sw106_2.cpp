// Swarm 106: per-frame network update.
#include <windows.h>
#include <stdio.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *txt);
__declspec(dllimport) void CNS_AddTxtSysTime(char *s);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) unsigned long NSP_Server_DoTick();
__declspec(dllimport) unsigned long NSP_Client_DoTick();
__declspec(dllimport) unsigned int NET_SendMessageToServer(void *net, void *to, unsigned long f, void *data,
                                                           unsigned long len);

class c_GAM_cbHook { public: void Fire(int v); };                       // 0x10111a20
class c_GAM_updChk { public: void Tick(float dt); };                    // 0x10112140
class c_GAM_cb {
public:
    void Set08(int v);                                                  // 0x101120e0
    int Ready();                                                        // 0x10112110
};
class c_GNET_script { public: void DoTick(float a); };                  // 0x1014f3f0
class c_GAM_banList { public: void Update(float dt); };                 // 0x101417c0
class c_GAM_items14 {
public:
    void Add(int v);                                                    // 0x1016a5f0
    int m_0;                                // 2 while a replay is played
    float m_4;                              // 0x107aecc4
    float m_8;
    int m_c;
    int m_10;                               // 0x107aecd0
};
class c_GAM_sendQueue {
public:
    void Update(float dt);                                              // 0x1016d180
    int _00[0x88];
};
class c_GAM_kickQueue { public: void Tick(float dt); };                 // 0x1016bca0
class c_GAM_d28b { public: void Clear228(); };                          // 0x101361a0
class c_GAM_dummyConn { public: void Func_1016e190(); };                // 0x1016e190
class c_GAM_link {
public:
    void Tick(float dt);                                                // 0x10164d10
    c_GAM_dummyConn *m_0;
};
struct s_GAM_cliRec {                       // 0x50 bytes, array at 0x107bde00
    int m_id;
    int _04;
    c_GAM_link m_8;
    int _0c[0x11];
};
class c_GAM_mpPl {
public:
    void TickHost(float dt);                                                // 0x10157e60
    int m_id;
    int _04[3];
    unsigned int m_10;                      // +0x10
    int _14[(0x2f20 - 0x14) / 4];
    float m_2f20;
    int _2f24[(0x2f8c - 0x2f24) / 4];
    c_GAM_dummyConn *m_2f8c;
};
struct s_GAM_respawn { float m_t; int m_id; };

void GAM_10160f80(float dt);                        // 0x10160f80
void GAM_100cc9d0(float dt);                        // 0x100cc9d0
void GAM_QueueRespawn(c_GAM_mpPl *pl, float t);     // 0x101650a0
int GNET_DoTick_Host(float dt);                     // 0x1015a870
void GAM_UpdateAutoKick(float dt);                  // 0x10165e70
void GAM_10169e70(float dt);                        // 0x10169e70
int GAM_1015c370(float dt);                         // 0x1015c370
void GAM_PtfSave(float dt);                         // 0x10104ed0
void GAM_ConLog(char *text);                        // 0x10165480
void GAM_Release(int a, int b);                     // 0x1013beb0

extern float g_107cfc24, g_10777714, g_10778334, g_107aed24, g_107bdcd0, g_107c0f50;
extern c_GAM_cbHook g_1071d050;
extern c_GAM_updChk g_1071d030;
extern c_GNET_script g_107bdcd4;
extern c_GAM_items14 g_107aecc0;
extern c_GAM_sendQueue g_107ad080[3];
extern s_GAM_respawn g_107c09b8[64];
extern unsigned int g_1080099c;
extern c_GAM_mpPl *g_107ae9c8[64];
extern void *g_1020da80;
extern void *g_1020da84;
extern int g_1020da78[];
extern c_GAM_kickQueue g_107c03b0;
extern c_GAM_banList g_107793a0;
extern char g_107ad6e0[];
extern int g_107c0f4c;
extern unsigned char g_107ae99c;
extern unsigned int g_107ae998;
extern unsigned int g_107bddf8;
extern s_GAM_cliRec g_107bde00[32];
extern c_GAM_dummyConn *g_107c0f54;
extern c_GAM_d28b g_10777d28;

inline c_GAM_mpPl *GAM_PlById(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// STUB: GAME 0x1015fd00 frame 0x40 vs 0x1c, one register pair; emutest OK 80/80 with the __except pieces inside the range (split in functions.csv)
void GAM_1015fd00(float dt)
{
    unsigned int i;

    COM_EXCP_SetProc(0, 0x462);
    g_107cfc24 += dt;
    g_1071d050.Fire(*(int *)&g_10778334);
    g_1071d030.Tick(g_10777714);
    g_107bdcd4.DoTick(dt);
    GAM_10160f80(dt);
    GAM_100cc9d0(dt);
    g_107aecc0.m_4 += dt;
    if (g_107aecc0.m_0 == 2 && g_107aecc0.m_4 > g_107aecc0.m_8)
        g_107aecc0.m_4 = g_107aecc0.m_8;
    if (g_107aecc0.m_10) {
        g_107aed24 -= dt;
        if (g_107aed24 < 0.0f) {
            g_107aed24 = 0.1f;
            g_107aecc0.Add(*(int *)&g_107aecc0.m_4);
        }
    }
    for (i = 0; i < 3; i++)
        g_107ad080[i].Update(dt);
    for (i = 0; i < g_1080099c; i++) {
        g_107c09b8[i].m_t -= dt;
        if (g_107c09b8[i].m_t <= 0.0f) {
            c_GAM_mpPl *pl = GAM_PlById(g_107c09b8[i].m_id);
            if (pl)
                GAM_QueueRespawn(pl, 0.0f);
            g_107c09b8[i] = g_107c09b8[--g_1080099c];
            i--;
        }
    }
    COM_EXCP_SetProc(0, 0x463);
    if (g_1020da80) {
        g_107c03b0.Tick(dt);
        COM_EXCP_SetProc(0, 0x1b6ad);
        for (i = 0; i < 64; i++)
            if (g_107ae9c8[i])
                g_107ae9c8[i]->TickHost(dt);
        COM_EXCP_SetProc(0, 0x1b70f);
        COM_EXCP_SetProc(0, 0x2bdf);
        GNET_DoTick_Host(dt);
        COM_EXCP_SetProc(0, 0x2be0);
        NSP_Server_DoTick();
        __try {
            g_107793a0.Update(dt);
        } __except (1) {
            COM_AddToLogFile("dev\\srv_wrn.txt", "Ban error");
        }
        __try {
            GAM_UpdateAutoKick(dt);
        } __except (1) {
            COM_AddToLogFile("dev\\srv_wrn.txt", "Autokick error");
        }
        GAM_10169e70(dt);
    }
    COM_EXCP_SetProc(0, 0x464);
    if (g_1020da84) {
        g_107bdcd0 += dt;
        for (i = 0; i < 64; i++)
            if (g_107ae9c8[i] && !g_1020da78[0])
                g_107ae9c8[i]->m_2f20 -= dt;
        COM_EXCP_SetProc(0, 0x2be9);
        GAM_1015c370(dt);
        COM_EXCP_SetProc(0, 0x2bea);
        NSP_Client_DoTick();
        COM_EXCP_SetProc(0, 0x2beb);
        GAM_PtfSave(dt);
    } else if (g_107aecc0.m_0 == 2) {
        for (i = 0; i < 64; i++)
            if (g_107ae9c8[i] && !g_1020da78[0])
                g_107ae9c8[i]->m_2f20 -= dt;
        GAM_1015c370(dt);
    }
    if (g_107c0f50 > 0.0f) {
        g_107c0f50 -= dt;
        if (g_107c0f50 <= 0.0f) {
            sprintf(g_107ad6e0, "send NTM_CLN_WANTDELETE_DUMMY %d", g_107c0f4c);
            GAM_ConLog(g_107ad6e0);
            g_107ae99c = 0x3c;
            unsigned int r = NET_SendMessageToServer(g_1020da84, (void *)g_107c0f4c, 1, &g_107ae99c, 1);
            g_107ae998 = r;
            if (r && r != 0x10b && r != 0xa)
                LG(1, "GNET_CLN_delete_dummy_player_send_request 001");
        }
    }
    COM_EXCP_SetProc(0, 0x465);
    if (g_1020da80) {
        for (i = 0; i < g_107bddf8; i++) {
            if (g_107bde00[i].m_8.m_0) {
                g_107bde00[i].m_8.m_0->Func_1016e190();
                g_107bde00[i].m_8.Tick(dt);
            }
        }
    }
    COM_EXCP_SetProc(0, 0x466);
    if (g_1020da84) {
        for (i = 0; i < 64; i++) {
            c_GAM_mpPl *p = g_107ae9c8[i];
            if (p && p->m_2f8c && p->m_10 > 0 && p->m_10 <= 2)
                p->m_2f8c->Func_1016e190();
        }
    }
    COM_EXCP_SetProc(0, 0x467);
    if (g_107c0f4c)
        g_107c0f54->Func_1016e190();
    COM_EXCP_SetProc(0, 0x468);
    if (((c_GAM_cb *)&g_1071d030)->Ready()) {
        ((c_GAM_cb *)&g_1071d030)->Set08(0);
        CNS_AddTxtSysTime("Restarting server to load new HradBa version ( server is empty )");
        GAM_Release(1, 1);
        g_10777d28.Clear228();
    }
}
