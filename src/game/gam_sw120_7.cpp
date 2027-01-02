// Swarm 120, part 7: network session start and stop.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *s);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned int NET_DisconnectPlayer(void *net, void *player);
__declspec(dllimport) unsigned int NET_InitConnection(unsigned long a, unsigned long b, void *d,
    int (*cb)(unsigned long, void *, void *, void *, void *), void **c, void *u);
__declspec(dllimport) int SCR_DeleteScript(int id);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) void CNS_EnableTxtSysTime(int on);
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float a);
__declspec(dllimport) void COM_LDR_UpdTxt(char *s);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DoRender(int a);

void GAM_10003180(const char *s);                   // 0x10003180
void GAM_NetClose();                                // 0x1014c560
void GNET_SRV_Done();                               // 0x1014c380

class c_GAM_netConn {
public:
    void Func_1016e190();                           // 0x1016e190
    void Destroy();                                 // 0x1016de20
};
class c_GAM_d28b {
public:
    void Set288(int a, int b);                      // 0x10135ce0
    int _0;
};
class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12)
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetAppName(char *name);            // +0x4c
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual int GetWnd();                           // +0x60
};
extern c_GAM_drv8 *g_1077748c;

extern c_GAM_netConn *g_107c0f54;
extern int g_107c0f4c, g_107c0f48, g_107c0f58, g_107bdcd4;
extern float g_107c0f50;
extern unsigned int g_107ae998;
extern void *g_1020da84;
extern int g_1020da7c;
extern unsigned int g_107c0fbc;
extern void *g_1079caac[];
extern HANDLE g_1077774c;
extern c_GAM_d28b g_10777d28;
extern char g_107ad6e0[], g_107cfc5c[], g_1021e8fc[];
extern const GUID g_101e90a8, g_101e90b8;

static __forceinline void NetDeleteConn(c_GAM_netConn *c)
{
    if (c) {
        c->Destroy();
        operator delete(c);
    }
}

static __forceinline void NetFree(void *p)
{
    if (p)
        HeapFree(g_1077774c, 0, p);
}

// takes the multiplayer script out of use
static __forceinline void NetScriptDone(int *id)
{
    if (*id) {
        SCR_DeleteScript(*id);
        SCR_MakeException(0, 0x10001, *id, 0);
        *id = 0;
    }
}

// FUNCTION: GAME 0x1014c6d0
int GAM_1014c6d0(int a)
{
    unsigned int i;
    if (a) {
        GAM_10003180("gnet1");
        GAM_10003180("gnet1.1");
        if (g_107c0f54) {
            g_107c0f54->Func_1016e190();
            if (g_107c0f54) {
                NetDeleteConn(g_107c0f54);
                g_107c0f54 = 0;
            }
        }
        GAM_10003180("gnet1.2");
        if (g_107c0f4c) {
            GAM_10003180("gnet1.3");
            g_107ae998 = NET_DisconnectPlayer(g_1020da84, (void *)g_107c0f4c);
            GAM_10003180("gnet1.4");
            if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 0xa) {
                GAM_10003180("gnet1.5");
                COM_message("GNET_CLN_delete_dummy_player failed");
            }
        }
        GAM_10003180("gnet1.6");
        g_107c0f50 = 0;
        g_107c0f4c = 0;
        g_107c0f48 = 0;
        GAM_10003180("gnet1.6");
        GAM_10003180("gnet2");
        GAM_NetClose();
        GAM_10003180("gnet3");
        GNET_SRV_Done();
        GAM_10003180("gnet4");
        GAM_10003180("gnet4.1");
        for (i = 0; i < g_107c0fbc; i++) {
            if (g_1079caac[i]) {
                NetFree(g_1079caac[i]);
                g_1079caac[i] = 0;
            }
        }
        GAM_10003180("gnet4.2");
        g_107c0fbc = 0;
    }
    GAM_10003180("gnet5");
    NetScriptDone(&g_107bdcd4);
    GAM_10003180("gnet6");
    return 1;
}

struct s_GAM_nameRec { char m_name[0x20]; unsigned long m_20; };

// FUNCTION: GAME 0x1014c8a0
int GAM_1014c8a0(unsigned long type, void *a2, void *name, void *id, void *a5)
{
    switch (type) {
    case 7:
        LG(3, "NET_MSG_SERVERLOST");
        g_107c0f58 = 0x63;
        sprintf(g_107ad6e0, "NET_MSG_SERVERLOST");
        if (strlen(g_107cfc5c) <= 0x30958) {
            SYSTEMTIME t;
            char buf[0x14];
            GetLocalTime(&t);
            sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
            strcat(g_107cfc5c, buf);
            strcat(g_107cfc5c, g_107ad6e0);
            strcat(g_107cfc5c, "\n");
        }
        g_10777d28.Set288((int)L" ", (int)WTXT_Get(0x4af));
        break;
    case 1: {
        s_GAM_nameRec rec;
        strcpy(rec.m_name, (char *)name);
        rec.m_20 = (unsigned long)id;
        s_GAM_nameRec *p = (s_GAM_nameRec *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_nameRec));
        g_1079caac[g_107c0fbc] = p;
        memset(p, 0, sizeof(s_GAM_nameRec));
        strcpy(((s_GAM_nameRec *)g_1079caac[g_107c0fbc])->m_name, rec.m_name);
        ((s_GAM_nameRec *)g_1079caac[g_107c0fbc])->m_20 = rec.m_20;
        g_107c0fbc++;
        break;
    }
    }
    return 1;
}

struct s_GAM_dp90 { int m_size; char m_name[0x8c]; };
struct s_GAM_dp124 {
    int m_size;
    GUID m_4;
    int m_14;
    char m_18[0x104];
    int m_11c;
    s_GAM_dp90 *m_120;
};
void GAM_GetKeys(char *a, char *b);                 // 0x1016db90

// STUB: GAME 0x1014caa0 frame and register details
int GAM_NetStart8(int kind)
{
    unsigned int r;
    LG(13, "GNET_CNT_Init");
    COM_INFW_SetText("Initializing connection");
    if (g_1020da84)
        LG(1, "GNET_CNT_Init: GNET_props.client_connection!= NET_INVALIDHANDLE");
    switch (g_1020da7c) {
    case 1: {
        s_GAM_dp124 p;
        p.m_size = sizeof(p);
        p.m_4 = g_101e90b8;
        p.m_14 = 0;
        p.m_18[0] = 0;
        p.m_11c = 0;
        p.m_120 = 0;
        r = NET_InitConnection(3, 3, &p, GAM_1014c8a0, &g_1020da84, 0);
        break;
    }
    case 2:
        r = NET_InitConnection(5, 3, 0, GAM_1014c8a0, &g_1020da84, 0);
        break;
    case 3: {
        char a[0x3c], b[0x14];
        s_GAM_dp90 d;
        s_GAM_dp124 p;
        d.m_size = sizeof(d);
        GAM_GetKeys(a, b);
        strcpy(d.m_name, a);
        p.m_120 = &d;
        p.m_size = sizeof(p);
        p.m_4 = g_101e90a8;
        p.m_14 = 0;
        strcpy(p.m_18, g_1021e8fc);
        p.m_11c = 0;
        r = NET_InitConnection(4, 3, &p, GAM_1014c8a0, &g_1020da84, 0);
        break;
    }
    }
    if (r && r != 0x10b && r != 0xa) {
        LG(11, "GNET_CNT_Init: failed 001");
        return 0;
    }
    LG(13, "GNET_CNT_Init end");
    return 1;
}

struct s_GAM_host86 {
    char m_0[0x20];
    char m_20[0x14];
    int m_34;
    int m_38;
    int m_3c;
};
extern s_GAM_host86 g_1079e068;
extern int g_10777328, g_10777858, g_107cfc3c, g_107cfc54;
extern int g_1020dc10;
extern float g_1020dc14;
extern unsigned int g_10778098;
extern char g_107c0226[];
char *GAM_GetAppWindowName();                       // 0x10137dc0
int GNET_GAM_Create(s_GAM_host86 *p);               // 0x1014d840
void GAM_OpenDedicated();                           // 0x10140ac0

struct s_GAM_newGame {
    int _0;
    char *m_4;
    char *m_8;
    int m_c;
};
struct s_GAM_newOpt {
    int _00[3];
    int m_c;
    int _10[3];
    int m_1c, _20;
    unsigned int m_24;
    int m_28, m_2c;
    int _30[10];
    char _58[2];
    char m_5a[0x100];
    char _15a[0x22];
    int m_17c;
};

// FUNCTION: GAME 0x1014e130
int GNET_GAM_CreateEx(s_GAM_newGame *a, s_GAM_newOpt *b)
{
    g_10777328 = 0;
    CNS_EnableTxtSysTime(1);
    COM_LDR_Reinit(0, 0);
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_UpdTxt("Creating game server");
    if (!g_107cfc3c) {
        g_107cfc3c = 1;
        COM_LDR_IncRefCount();
    }
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    g_10777858 = 2;
    g_1077748c->SetAppName(GAM_GetAppWindowName());
    switch (a->m_c) {
    case 3:
        g_1020da7c = 1;
        break;
    case 4:
        g_1020da7c = 3;
        break;
    }
    g_1079e068.m_3c = b->m_c;
    g_1079e068.m_34 = b->m_28;
    strcpy(g_1079e068.m_0, a->m_4);
    if (a->m_8)
        strcpy(g_1079e068.m_20, a->m_8);
    else
        g_1079e068.m_20[0] = 0;
    g_1079e068.m_38 = b->m_2c;
    g_107cfc54 = 0;
    g_1020dc10 = 3;
    g_1020dc14 = (float)b->m_24;
    if (!GNET_GAM_Create(&g_1079e068))
        return 0;
    if (!g_1077748c->GetWnd())
        GAM_OpenDedicated();
    if (strlen(b->m_5a) > 0xff)
        b->m_5a[0xff] = 0;
    strcpy(g_107c0226, b->m_5a);
    if (b->m_1c)
        g_10778098 |= 0x20;
    else
        g_10778098 &= ~0x20;
    if (!b->m_17c)
        g_10778098 |= 0x40;
    else
        g_10778098 &= ~0x40;
    return 1;
}
