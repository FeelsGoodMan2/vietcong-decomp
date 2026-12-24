// Network games: mission restart, server handlers.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_BURN_List_StopAll(int a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int e);

extern char g_107ad6e0[];
extern char g_107cfc5c[];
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

struct s_GAM_np12 {
    int m_id;
    int _04[7];
    unsigned int m_20;
    int _24;
    char m_name[0xcc];
    int *m_f4;
    int _f8[5];
    int m_10c;
    int _110;
    int m_114;
    int _118[2];
    int m_120[40];
    int m_1c0[40];
};
class c_GAM_lvs12 {
public:
    void SceneRelease();                            // 0x100c54c0
    void SceneInit();                               // 0x100c5230
};
struct s_GAM_scrMsg { int m_0, m_4, m_8, m_c, m_10, m_14; };
void GAM_100d1f60();                                // 0x100d1f60
void GAM_GlowPurge();                               // 0x100cc8d0
void GAM_StopSpeech(int all);                       // 0x10119f10
void GAM_101d1330(int a);                           // 0x101d1330
void GAM_101d4460(int a);                           // 0x101d4460
void GAM_PLAY_Scene_Restart();                      // 0x100cfa30
void GAM_1008bc00();                                // 0x1008bc00
void GAM_101d0b60();                                // 0x101d0b60
void GAM_1008bb10();                                // 0x1008bb10
extern c_GAM_lvs12 g_106ad4b8;
extern int g_107bdcd4;
extern int g_1020da80;
extern int g_1080d458;
extern s_GAM_np12 *g_107ae9c8[64];

inline void GAM_ScrLevelInit(int h)
{
    s_GAM_scrMsg m;
    int e;
    if (!h)
        return;
    m.m_0 = 1;
    m.m_8 = 0;
    m.m_10 = 0;
    m.m_4 = g_1020da80 != 0;
    COM_EXCP_SetProc(0, 0x63d6ca);
    COM_EXCP_SetProc(7, 0x63d6ca);
    e = (int)SCR_ExecScript(g_107bdcd4, &m);
    COM_EXCP_SetProc(0, 0x63d6cb);
    COM_EXCP_SetProc(7, 0x63d6cb);
    if (!e)
        COM_message("c_GNET_script::LevelInit : %s", SCR_GetExecError(g_107bdcd4));
}

// FUNCTION: GAME 0x10162860
void GNET_RestartMission()
{
    unsigned int i;
    sprintf(g_107ad6e0, "GNET_RestartMission");
    GAM_ConLog(g_107ad6e0);
    GAM_100d1f60();
    GAM_GlowPurge();
    GAM_StopSpeech(1);
    COM_BURN_List_StopAll(1);
    GAM_101d1330(0);
    GAM_101d4460(0);
    GAM_PLAY_Scene_Restart();
    g_106ad4b8.SceneRelease();
    GAM_1008bc00();
    GAM_101d0b60();
    GAM_ScrLevelInit(g_107bdcd4);
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            sprintf(g_107ad6e0, "restart: %d [%s] player_status: %d  gam_player: %d", g_107ae9c8[i]->m_id,
                g_107ae9c8[i]->m_name, g_107ae9c8[i]->m_20, g_107ae9c8[i]->m_f4);
            GAM_ConLog(g_107ad6e0);
            if (g_107ae9c8[i]->m_20 > 3)
                g_107ae9c8[i]->m_20 = 3;
            g_107ae9c8[i]->m_10c = 0;
            g_107ae9c8[i]->m_114 = 0;
            memset(g_107ae9c8[i]->m_120, 0, sizeof(g_107ae9c8[i]->m_120));
            memset(g_107ae9c8[i]->m_1c0, 0, sizeof(g_107ae9c8[i]->m_1c0));
            if (g_107ae9c8[i]->m_f4)
                *g_107ae9c8[i]->m_f4 = 0;
        }
    }
    g_1080d458 = 0;
    g_106ad4b8.SceneInit();
    GAM_1008bb10();
}

int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640
unsigned int GAM_PackBits(void *dst, unsigned int *pos, void *src, unsigned int bits); // 0x1014b160
int GAM_StrLen(const char *s);                      // 0x10023340
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long *n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

class c_GAM_loader12b {
public:
    void SetErr(char *a, unsigned short *b);        // 0x10135ce0
};
unsigned int GAM_LoadMap(unsigned char *m);         // 0x1014f500
void GAM_ReleaseB(int a, int b);                    // 0x1013beb0
void GAM_10162680();                                // 0x10162680
extern c_GAM_loader12b g_10777d28;
extern unsigned char g_107ae99c;
extern int g_107aecc0;
extern int g_107c0f58;
extern int g_107c0f4c;
extern float g_107cfc48;
extern int g_1020db50;
extern char g_1020db54;
extern int g_1020db4c;
extern int g_10777710;
extern unsigned short g_107c0d30[];

inline int GAM_NetRetry()
{
    if (g_10777710)
        g_1020db4c = 1;
    return g_1020db4c;
}

// STUB: GAME 0x1014fa30 constant 1 loaded before the retry test instead of inside it
int GNET_CLN_LoadMap(unsigned char *m, int silent)
{
    if (!silent) {
        COM_EXCP_SetProc(0, 0xef422);
        if (g_107c0f58 != 4) {
            if (g_107aecc0 != 2) {
                COM_message("GNET_CLN_LoadMap failed 001");
                goto end;
            }
        } else {
            COM_EXCP_SetProc(0, 0xef423);
            g_107cfc48 = 0.0f;
        }
        {
            unsigned int r;
            int retry;
            g_1020db50 = 0;
            g_1020db54 = 0;
            r = GAM_LoadMap(m);
            if (g_1020db50) {
                g_107c0f58 = 0x63;
                swprintf(g_107c0d30, L"No valid beta-key found for %S", m + 1);
                g_10777d28.SetErr(" ", g_107c0d30);
                GAM_ReleaseB(0, 1);
            } else {
                retry = GAM_NetRetry();
                switch (r) {
                case 4:
                    g_107c0f58 = 3;
                    goto end;
                case 1:
                case 2:
                case 3:
                    if (retry) {
                        g_107ae99c = 0x87;
                        GAM_1014b640(g_107c0f4c, &g_107ae99c, 1, 1, 0);
                        g_1020db4c = 0;
                    }
                    break;
                case 0:
                default:
                    g_1020db4c = 1;
                    break;
                }
                switch (r) {
                default:
                    COM_EXCP_SetProc(0, 0xef424);
                    GAM_10162680();
                    COM_EXCP_SetProc(0, 0xef425);
                    break;
                case 3:
                    g_107c0f58 = retry ? 3 : 0x63;
                    sprintf(g_107ad6e0, "came map init failed: %s", m + 1);
                    GAM_ConLog(g_107ad6e0);
                    swprintf(g_107c0d30, UNI_AnsiToUniBuf("%s %S", 0), WTXT_Get(0x48b), m + 1);
                    g_10777d28.SetErr(" ", g_107c0d30);
                    break;
                case 2:
                    g_107c0f58 = retry ? 3 : 0x63;
                    sprintf(g_107ad6e0, "came map wrong build: %s", m + 1);
                    GAM_ConLog(g_107ad6e0);
                    swprintf(g_107c0d30, UNI_AnsiToUniBuf("%s %S", 0), WTXT_Get(0x48a), m + 1);
                    g_10777d28.SetErr(" ", g_107c0d30);
                    break;
                case 1:
                    g_107c0f58 = retry ? 3 : 0x63;
                    sprintf(g_107ad6e0, "came map not found: %s", m + 1);
                    GAM_ConLog(g_107ad6e0);
                    swprintf(g_107c0d30, UNI_AnsiToUniBuf("%s %S", 0), WTXT_Get(0x4a2), m + 1);
                    g_10777d28.SetErr(" ", g_107c0d30);
                    break;
                }
            }
        }
    }
end:
    COM_EXCP_SetProc(0, 0xef426);
    return 0x41;
}

struct s_ConnectionSettings {
    int m_size;
    void *m_cb;
};
struct s_NetSettings {
    int m_size;
    int m_4;
};
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float a);
__declspec(dllimport) void COM_LDR_UpdTxt(char *t);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DoRender(int a);
__declspec(dllimport) unsigned int NET_SetConnectionSettings(void *h, s_ConnectionSettings *s);
__declspec(dllimport) unsigned int NET_GetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_SetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_JoinPlayerAsync(void *h, void **out, unsigned long a, unsigned long b, void *d, unsigned long c);
struct s_GAM_gfxInfo {
    char *m_name;
    unsigned int m_mem;
};
#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); \
    virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_drv12b {
public:
    V8(0) V8(1)
    virtual void W0(); virtual void W1(); virtual void W2();
    virtual void SetCam(int a);                     // +0x4c
    virtual void W4(); virtual void W5(); virtual void W6(); virtual void W7();
    V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9)
    V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17)
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183(); virtual void V184();
    virtual void GetGfx(s_GAM_gfxInfo *g);          // +0x254
};
struct s_GAM_16 { int m_0, m_4, m_8, m_c; };
struct s_GAM_netcfg12 { int _00[5]; int m_14; int _18[8]; };
struct s_GAM_joinReq {
    void *m_0;
    int _04[3];
    int m_10;
};
void GAM_1010b640(s_GAM_netcfg12 *c);               // 0x1010b640
int GAM_10137dc0();                                 // 0x10137dc0
void GAM_1014c8a0();                                // 0x1014c8a0
extern HANDLE g_1077774c;
extern c_GAM_drv12b *g_1077748c;
extern s_GAM_16 *g_107aeccc;
extern int g_107aecc4;
extern int g_107aecd8;
extern int g_107aecdc;
extern int g_107aece0;
extern int g_107aece4;
extern int g_107aece8;
extern int g_107aed24;
extern int g_107aed28;
extern int g_107aed2c;
extern int g_107aed30;
extern int g_10777328;
extern int g_107bdcd8[0x994];
extern int g_107c0f40[0x1f];
extern int g_1020da78[0x47];
extern int g_107cfc3c;
extern int g_10777858;
extern int g_1020da7c;
extern void *g_1020da84;
extern int g_107bddf4;
extern int g_1079e1f4[0x100];
extern char g_107c0f60[];
extern int g_107c0fa0;
extern int g_107c0fb8;
extern float g_107c0fa4;
extern float g_107c0fa8;
extern unsigned int g_107ae998;
extern void *g_107c0f48;
extern float g_107c0f50;

inline unsigned int GAM_NetJoin(void **out, int async, void *h)
{
    char c = 0;
    return NET_JoinPlayerAsync(h, out, 2, async != 0, &c, 1);
}

// STUB: GAME 0x1014cdb0 register choice around the async join call
int GNET_GAM_JoinEx(s_GAM_joinReq *p)
{
    void *h;
    s_NetSettings ns;
    s_ConnectionSettings cs;
    g_107aeccc = (s_GAM_16 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_16));
    memset(g_107aeccc, 0, sizeof(s_GAM_16));
    g_107aeccc->m_c = 500000;
    g_107aecc4 = 0;
    g_107aecc0 = 1;
    g_107aece8 = 0;
    g_107aece4 = 0;
    g_107aecdc = 0;
    g_107aecd8 = 0;
    g_107aece0 = 0;
    g_107aed24 = 0;
    g_107aed28 = 0;
    g_107aed2c = 0;
    g_107aed30 = 0;
    if (g_10777328 < 1)
        g_10777328 = 1;
    memset(g_107bdcd8, 0, sizeof(g_107bdcd8));
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
    memset(g_1020da78, 0, sizeof(g_1020da78));
    COM_LDR_Reinit(0, 0);
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_UpdTxt("Joining game ...");
    if (!g_107cfc3c) {
        g_107cfc3c = 1;
        COM_LDR_IncRefCount();
    }
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    g_10777858 = 2;
    g_1077748c->SetCam(GAM_10137dc0());
    switch (p->m_10) {
    default:
        COM_message("GNET_GAM_JoinEx: Unknown provider %d", p->m_10);
        break;
    case 5:
        g_1020da7c = 2;
        break;
    case 4:
        g_1020da7c = 3;
        break;
    case 3:
        g_1020da7c = 1;
        break;
    }
    g_1020da78[0] = 0;
    g_1020da84 = p->m_0;
    g_1020db4c = 1;
    cs.m_size = sizeof(cs);
    cs.m_cb = GAM_1014c8a0;
    NET_SetConnectionSettings(g_1020da84, &cs);
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
    memset(g_1079e1f4, 0, sizeof(g_1079e1f4));
    g_107c0f58 = g_107bddf4 ? 11 : 1;
    g_107c0f60[0] = 0;
    g_107c0fa0 = 0;
    {
        s_GAM_netcfg12 cfg;
        memset(&cfg, 0, sizeof(cfg));
        GAM_1010b640(&cfg);
        g_107c0fb8 = cfg.m_14;
    }
    sprintf(g_107ad6e0, "GNET_GAM_JoinEx, creating dummy");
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
        return 1;
    }
    g_107c0f4c = 0;
    g_107c0f48 = h;
    g_107c0f50 = 0.0f;
    return 1;
}

struct c_COM_MainSystemInfo { int m[13]; };
__declspec(dllimport) c_COM_MainSystemInfo *COM_GetMainSystemInfo();
void GAM_ReportMods(char *out);                     // 0x1013ac60
extern char g_107781c0[];
extern float g_10777940, g_10777944, g_10777948, g_1077794c, g_10777950;
extern float g_10777954, g_10777958, g_1077795c, g_10777960, g_10777964;

// FUNCTION: GAME 0x10149440
void GAM_MakeReport(char *out, unsigned int *len)
{
    SYSTEMTIME t;
    s_GAM_gfxInfo g;
    char buf[256];
    c_COM_MainSystemInfo *si;
    out[0] = 0;
    if (g_107c0fa0) {
        sprintf(buf, "Player: %s\n", (char *)g_107c0fa0 + 0x28);
        strcat(out, buf);
    }
    GetLocalTime(&t);
    sprintf(buf, "Date: %02d-%02d-%d\n", t.wMonth, t.wDay, t.wYear);
    strcat(out, buf);
    sprintf(buf, "Time: %02d:%02d:%02d\n", t.wHour, t.wMinute, t.wSecond);
    strcat(out, buf);
    sprintf(buf, "Mission: %s\n", g_107781c0);
    strcat(out, buf);
    if (g_1077748c) {
        g_1077748c->GetGfx(&g);
        sprintf(buf, "gfx: [ %d ] %s\n", g.m_mem >> 20, g.m_name);
        strcat(out, buf);
    }
    si = COM_GetMainSystemInfo();
    sprintf(buf, "procfreq: %d\n", si->m[1]);
    strcat(out, buf);
    sprintf(buf, "RAM: %d\n", si->m[0]);
    strcat(out, buf);
    sprintf(buf, "res: %dx%dx%d F:%d tb:%d 16b:%d tm:%d dxtn:%d/%d dmp:%d\n", si->m[2], si->m[3], si->m[4], si->m[6],
        si->m[7], si->m[10], si->m[5], si->m[8], si->m[9], si->m[12]);
    strcat(out, buf);
    sprintf(buf, "ds:%d\n", si->m[11]);
    strcat(out, buf);
    strcat(out, "\n");
    sprintf(buf, "Fps: %d-%d-%d-%d-%d-%d-%d-%d-%d-%d\n", (int)g_10777940, (int)g_10777944, (int)g_10777948,
        (int)g_1077794c, (int)g_10777950, (int)g_10777954, (int)g_10777958, (int)g_1077795c, (int)g_10777960,
        (int)g_10777964);
    strcat(out, buf);
    strcat(out, "\n");
    GAM_ReportMods(out + strlen(out));
    if (len)
        *len = strlen(out);
}
