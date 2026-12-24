// Network client: the server's "set game properties" message; drops or creates the dummy player.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NetSettings {
    int m_size;
    int m_4;
};
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int NET_GetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_SetGlobalSettings(s_NetSettings *s);
__declspec(dllimport) unsigned int NET_JoinPlayerAsync(void *h, void **out, unsigned long a, unsigned long b, void *d, unsigned long c);
__declspec(dllimport) unsigned int NET_DisconnectPlayer(void *net, void *id);

class c_GAM_dummyConn {
public:
    ~c_GAM_dummyConn();                             // 0x1016de20
    void Func_1016e190();                           // 0x1016e190
};
struct s_GAM_client80 {
    int m_id;
    int _04[0xbe2];
    c_GAM_dummyConn *m_2f8c;        // +0x2f8c
};
class c_GAM_netPl {
public:
    int m_id;
    int _04[3];
    int m_10;                       // +0x10
};
struct s_GAM_remReq {
    int _00[2];
    int m_id;
    int m_srvcon;
};

void GAM_Release(int a, int b);                     // 0x1013beb0
void GNET_SRV_RemoveClient(s_GAM_remReq *p, int send); // 0x1014e5a0
void GAM_RemoveClient(int id);                      // 0x10151870

extern int g_1020da78[];
extern int g_1020da7c;
extern void *g_1020da84;
extern int g_1020da94[];
extern int g_1020da98;
extern unsigned int g_1020db44;
extern unsigned int g_1020db48;
extern unsigned int g_107792a8[];
extern unsigned int g_107792f8[];
extern char g_107ad6e0[];
extern unsigned int g_107ae998;
extern c_GAM_netPl *g_107ae9c8[64];
extern int g_107bddf4;
extern unsigned short g_107c0f44;
extern unsigned int g_107c0be8;
extern unsigned int g_107c0bec;
extern unsigned int g_107c0bf0;
extern unsigned int g_107c0bf4[6];
extern void *g_107c0f48;
extern int g_107c0f4c;
extern float g_107c0f50;
extern c_GAM_dummyConn *g_107c0f54;
extern unsigned int g_107c0f58;
extern s_GAM_client80 *g_107c0fa0;
extern float g_107c0fa4;
extern float g_107c0fa8;
extern char g_107cfc5c[];
extern class c_GAM_player *g_1080d458;

__forceinline void GNET_LogAdd(char *text)
{
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    SYSTEMTIME t;
    char buf[32];
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}
#define NETLOG(a) { sprintf a; GNET_LogAdd(g_107ad6e0); }

inline unsigned int GAM_NetJoin(void **out, int async, void *h)
{
    char c = 0;
    return NET_JoinPlayerAsync(h, out, 2, async != 0, &c, 1);
}

// STUB: GAME 0x1014ff40 frame 8 bytes smaller, stack slots
int GAM_1014ff40(void *m, int b, int skip)
{
    if (skip)
        return 0x24;
    unsigned char *p = (unsigned char *)m;
    if (!(p && (p[2] & 0x80)) && !b && g_1020da7c != 2) {
        if (g_1020da84 && g_107c0f58 >= 6) {
            if (g_107c0fa0 && g_107c0fa0->m_id) {
                NETLOG((g_107ad6e0, "GNET_CLN_SetGameProps, changing to dummy: %d", g_107c0fa0->m_id));
                g_107c0f4c = g_107c0fa0->m_id;
                g_107c0f50 = 0.0f;
                if (g_107c0f54) {
                    g_107c0f54->Func_1016e190();
                    delete g_107c0f54;
                    g_107c0f54 = 0;
                }
                c_GAM_dummyConn *&conn = g_107c0fa0->m_2f8c;
                g_107c0f54 = conn;
                conn->Func_1016e190();
                conn = 0;
            } else if (!g_107bddf4) {
                NETLOG((g_107ad6e0, "GNET_CLN_SetGameProps, creating dummy"));
                g_107c0fa4 = 0.0f;
                g_107c0fa8 = 0.0f;
                s_NetSettings ns;
                ns.m_size = sizeof(ns);
                NET_GetGlobalSettings(&ns);
                ns.m_4 = 20000;
                NET_SetGlobalSettings(&ns);
                void *h;
                g_107ae998 = GAM_NetJoin(&h, g_1020da78[0], g_1020da84);
                if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 10)
                    COM_message("NET_JoinPlayerAsync failed");
                else {
                    g_107c0f48 = h;
                    g_107c0f4c = 0;
                    g_107c0f50 = 0.0f;
                }
            }
        }
        for (int i = 0; i < 64; i++) {
            c_GAM_netPl *pl = g_107ae9c8[i];
            if (!pl)
                continue;
            s_GAM_remReq req;
            req.m_id = pl->m_id;
            if (pl->m_10 == 2) {
                if (p)
                    COM_message("GNET_CLN_SetGameProps() warning");
                NETLOG((g_107ad6e0, "GNET_CLN_SetGameProps disAI h:%d", req.m_id));
                NET_DisconnectPlayer(g_1020da84, (void *)req.m_id);
                GNET_SRV_RemoveClient(&req, 1);
            } else {
                NETLOG((g_107ad6e0, "GNET_PL_Remove (GNET_CLN_SetGameProps) h:%d", req.m_id));
                GAM_RemoveClient(req.m_id);
            }
        }
        g_1080d458 = 0;
        g_1020da94[0] = -1;
        g_1020da98 = 0;
        GAM_Release(0, 0);
        g_107c0f58 = 4;
    }
    if (p) {
        g_107c0f44 = *(unsigned short *)(p + 2);
        g_107c0be8 = *(unsigned short *)(p + 4);
        g_107c0bec = *(unsigned short *)(p + 6);
        g_107c0bf0 = p[1];
        int i;
        for (i = 0; i < 6; i++)
            g_107c0bf4[i] = p[8 + i];
        for (i = 0; i < 20; i++) {
            unsigned int v = p[0x10 + i];
            g_107792a8[i] = v;
            g_107792f8[i] = v;
        }
        g_1020db44 = p[0xe];
        g_1020db48 = p[0xf];
    }
    return 0x24;
}
