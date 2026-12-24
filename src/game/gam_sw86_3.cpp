// Swarm worker 86: create a network game (host).
#include <windows.h>
#include <string.h>
#include <stdio.h>

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);

struct t_NetGameInit {
    int m_0;                                        // size
    int m_4;
    char *m_8;
    char *m_name;                                   // +0xc
    char *m_10;
    int m_14;
    int *m_18;
    int m_1c;
    __forceinline void Free();
};
struct s_NSP_ServerInit {
    int m_00, m_04, m_08;
    void *m_0c;
    int m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
};
struct s_GAM_netcfg {
    int _00[5];
    int m_14;
    int _18[8];
};
struct s_NetSettings {
    int m_size;
    int m_4;
};
struct s_GAM_dp90 {
    int m_size;
    char m_4[0x8c];
};
struct s_GAM_dp124 {
    int m_size;
    GUID m_4;
    int m_14;
    char m_18[0x104];
    int m_11c;
    s_GAM_dp90 *m_120;
};
struct s_GAM_host86 {
    char m_0[0x20];
    char m_20[0x14];
    int m_34;
    int m_38;
    int m_3c;
};
struct s_GAM_srvPar;
struct s_GAM_msg05 {
    char m_type;
    char m_map[0x20];
    char m_mode[0x20];
};
struct s_GAM_list86 {
    int m_0;
    char _04[0x210];
    int m_214;
    float m_218;
    int m_21c;
};

__declspec(dllimport) unsigned int NET_InitConnection(unsigned long a, unsigned long b, void *d,
    int (*cb)(unsigned long, void *, void *, void *, void *), void **c, void *u);
__declspec(dllimport) unsigned int NET_CreateGame(void *net, t_NetGameInit *g);
__declspec(dllimport) unsigned int NET_JoinGameLocal(void *net, t_NetGameInit *g);
__declspec(dllimport) unsigned int NET_GetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_SetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_JoinPlayerAsync(void *h, void **out, unsigned long a, unsigned long b, void *d, unsigned long c);
__declspec(dllimport) unsigned long NSP_Server_Init(s_NSP_ServerInit *s);

void GAM_GetKeys(char *a, char *b);                 // 0x1016db90
int GAM_1014c8a0(unsigned long a, void *b, void *c, void *d, void *e); // 0x1014c8a0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_10162d00();                                // 0x10162d00
void GNET_SRV_Init(s_GAM_srvPar *p);                // 0x1014c1c0
class s_GAM_dwnld {
public:
    void Exit();                                    // 0x101120b0
};
class c_GAM_ev12 {
public:
    void Set(int a, int b);                         // 0x10112090
};
class c_GAM_hradba {
public:
    int Init(int a);                                // 0x10111720
};
int GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0
int GAM_NetStart8(int kind);                        // 0x1014caa0
void GAM_1010b640(s_GAM_netcfg *c);                 // 0x1010b640
void GAM_1014ea80(int id, int a);                   // 0x1014ea80
unsigned int GAM_LoadMap(unsigned char *m);         // 0x1014f500
void GAM_10162680();                                // 0x10162680

extern const GUID g_101e90a8;
extern const GUID g_101e90b8;
extern char g_1021e8fc[];
extern int g_1020da78[0x47];
extern int g_1020da7c;
extern void *g_1020da80;
extern void *g_1020da84;
extern HANDLE g_1077774c;
extern int g_10777d28;
extern int g_10777f30;
extern int g_10777f34;
extern unsigned int g_10777f38;
extern int g_10777f3c;
extern unsigned int g_10777f40;
extern unsigned int g_10777f44;
extern int g_10777f48, g_10777f4c;
extern unsigned int g_1079ca30;
extern int g_1079e1f4[0x100];
extern s_GAM_list86 g_107ad2a0;
extern s_GAM_list86 g_107ad4c0;
extern char g_107ad6e0[];
extern unsigned int g_107ae998;
extern char g_107bdd0c[];
extern char g_107bdd2c[];
extern char g_107bdd6c[];
extern char g_107bddac[];
extern int g_107bddf4;
extern int g_107c0f40[0x1f];
extern void *g_107c0f48;
extern int g_107c0f4c;
extern float g_107c0f50;
extern int g_107c0f58;
extern char g_107c0f60[];
extern int *g_107c0fa0;
extern float g_107c0fa4;
extern float g_107c0fa8;
extern int g_107c0fb8;
extern s_GAM_msg05 g_107c1008;
extern char g_107cfc5c[];
extern s_GAM_dwnld g_1071d030;
extern int g_1071d050;

__forceinline void t_NetGameInit::Free()
{
    if (m_8) {
        HeapFree(g_1077774c, 0, m_8);
        m_8 = 0;
    }
    if (m_name) {
        HeapFree(g_1077774c, 0, m_name);
        m_name = 0;
    }
    if (m_10) {
        HeapFree(g_1077774c, 0, m_10);
        m_10 = 0;
    }
}

inline void GAM_ConLog(char *text)
{
    SYSTEMTIME t;
    char buf[32];
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}

inline unsigned int GAM_NetJoin(void **out, int async, void *h)
{
    char c = 0;
    return NET_JoinPlayerAsync(h, out, 2, async != 0, &c, 1);
}

static __forceinline int GAM_InitConn86()
{
    unsigned int r;
    switch (g_1020da7c) {
    case 3: {
        char a[0x40];
        char b[0x40];
        s_GAM_dp90 s;
        s_GAM_dp124 d;
        s.m_size = sizeof(s);
        GAM_GetKeys(a, b);
        strcpy(s.m_4, a);
        d.m_120 = &s;
        strcpy(d.m_18, g_1021e8fc);
        d.m_size = sizeof(d);
        d.m_14 = 1;
        d.m_4 = g_101e90a8;
        d.m_11c = 0;
        r = NET_InitConnection(4, 3, &d, GAM_1014c8a0, &g_1020da80, 0);
        break;
    }
    case 2:
        r = NET_InitConnection(5, 3, 0, GAM_1014c8a0, &g_1020da80, 0);
        break;
    case 1: {
        s_GAM_dp124 d;
        d.m_size = sizeof(d);
        d.m_4 = g_101e90b8;
        d.m_120 = 0;
        d.m_14 = 1;
        d.m_18[0] = 0;
        d.m_11c = 0;
        r = NET_InitConnection(3, 3, &d, GAM_1014c8a0, &g_1020da80, 0);
        break;
    }
    }
    if (r && r != 0x10b && r != 10) {
        LG(11, "GNET_CNT_Init: failed 001");
        return 0;
    }
    return 1;
}

static __forceinline void GAM_ServerInit86(int a)
{
    s_NSP_ServerInit si;
    GAM_ZeroMem(&si, sizeof(si));
    si.m_10 = a;
    si.m_00 = 2;
    si.m_04 = 0x7d;
    si.m_08 = 0x2b11;
    si.m_18 = 0x14d;
    si.m_0c = GAM_10162d00;
    si.m_28 = 1;
    switch (g_10777f44) {
    case 2:
        si.m_20 = 3;
        break;
    default:
        COM_message("VoiceQuality error");
    case 1:
        si.m_20 = 2;
        break;
    }
    si.m_24 = 100;
    NSP_Server_Init(&si);
}

static __forceinline int GAM_JoinLocal86(t_NetGameInit *g)
{
    s_GAM_netcfg c;
    if (!GAM_NetStart8(g_1020da7c))
        return 0;
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
    memset(g_1079e1f4, 0, sizeof(g_1079e1f4));
    g_107c0f58 = g_107bddf4 ? 11 : 1;
    g_107c0f60[0] = 0;
    g_107c0fa0 = 0;
    memset(&c, 0, sizeof(c));
    GAM_1010b640(&c);
    g_107c0fb8 = c.m_14;
    if (g->m_name) {
        HeapFree(g_1077774c, 0, g->m_name);
        g->m_name = 0;
    }
    g->m_name = "client";
    COM_INFW_SetText("Joining game");
    g_107ae998 = NET_JoinGameLocal(g_1020da84, g);
    g->m_name = 0;
    if (g_107ae998 != 0 && g_107ae998 != 0x10b && g_107ae998 != 10) {
        LG(1, "NET_JoinGameLocal");
        return 0;
    }
    if (!g_10777d28)
        g_107c0f58 = 8;
    LG(13, "NET_JoinGameLocal ok");
    return 1;
}

// STUB: GAME 0x1014d840 stack slots of the init-connection locals differ (emutest OK)
int GNET_GAM_Create(s_GAM_host86 *p)
{
    LG(13, "GNET_GAM_Create()");
    if (g_1020da80)
        COM_message("GNET_GAM_Create: kurva drat");
    g_1020da78[0] = 1;
    COM_INFW_SetText("Initializing server connection");
    if (!GAM_InitConn86())
        return 0;

    t_NetGameInit init;
    memset(&init, 0, sizeof(init));
    init.m_0 = sizeof(init);
    init.m_8 = (char *)HeapAlloc(g_1077774c, 0, 100);
    init.m_10 = (char *)HeapAlloc(g_1077774c, 0, 100);
    init.m_name = (char *)HeapAlloc(g_1077774c, 0, 100);
    init.m_4 = p->m_34;
    strcpy(init.m_8, p->m_0);
    strcpy(init.m_10, p->m_20);
    strcpy(init.m_name, "ServerShadowPlayer");
    int lim[3];
    lim[0] = p->m_38;
    lim[1] = 0x40;
    lim[2] = 0x40;
    init.m_14 = 3;
    init.m_18 = lim;
    COM_INFW_SetText("Creating game");
    g_107ae998 = NET_CreateGame(g_1020da80, &init);
    if ((int)g_107ae998 < 0) {
        init.Free();
        LG(11, "GNET_GAM_Create() failed 001");
        return 0;
    }
    if (g_1020da7c != 2 && g_10777f44)
        GAM_ServerInit86(init.m_1c);
    GNET_SRV_Init((s_GAM_srvPar *)p);
    g_1071d030.Exit();
    if (g_1020da7c != 2) {
        if (g_10777f30) {
            ((c_GAM_hradba *)&g_1071d050)->Init(p->m_3c);
            if (g_1071d050 && g_10777f34)
                ((c_GAM_ev12 *)&g_1071d030)->Set(0x46610000, 0x40400000);
            g_107ad2a0.m_0 = 1;
            g_107ad2a0.m_214 = 0x400;
            g_107ad2a0.m_218 = (float)(g_10777f38 << 10);
            g_107ad2a0.m_21c = 0;
        }
    }
    if (g_1020da7c != 2 && g_10777f3c) {
        g_107ad4c0.m_0 = 2;
        g_107ad4c0.m_214 = 0x400;
        g_107ad4c0.m_218 = (float)(g_10777f40 << 10);
        g_107ad4c0.m_21c = 0;
    }
    GAM_SrvUpdate((int)p, (int)g_107bdd6c, (int)g_107bddac, 1, 0);
    if (!GAM_JoinLocal86(&init))
        return 0;

    if (!p->m_3c) {
        void *h;
        s_NetSettings ns;
        sprintf(g_107ad6e0, "GNET_GAM_Create, creating dummy");
        GAM_ConLog(g_107ad6e0);
        g_107c0fa4 = 0.0f;
        g_107c0fa8 = 0.0f;
        ns.m_size = sizeof(ns);
        NET_GetGlobalSettings(&ns);
        ns.m_4 = 20000;
        NET_SetGlobalSettings(&ns);
        g_107ae998 = GAM_NetJoin(&h, g_1020da78[0], g_1020da84);
        if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 10) {
            COM_message("NET_JoinPlayerAsync failed");
            return 0;
        }
        g_107c0f48 = h;
        g_107c0f4c = 0;
        g_107c0f50 = 0.0f;
    } else {
        GAM_1014ea80(0, 0);
        strcpy(g_107c1008.m_map, g_107bdd0c);
        strcpy(g_107c1008.m_mode, g_107bdd2c);
        GAM_LoadMap((unsigned char *)&g_107c1008);
        if (g_1020da7c != 2)
            GAM_10162680();
    }
    init.Free();
    if (g_10777f48)
        g_1079ca30 &= ~1;
    else
        g_1079ca30 |= 1;
    if (g_10777f4c)
        g_1079ca30 &= ~2;
    else
        g_1079ca30 |= 2;
    LG(13, "GNET_GAM_Create() end");
    return 1;
}
