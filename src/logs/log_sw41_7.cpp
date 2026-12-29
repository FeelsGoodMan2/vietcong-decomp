// logs.dll: DP8 player data, GameSpy server keys and connection handle list.
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;
struct GServer;

struct s_Dp8Player {
    int _00;
    s_Dp8Player *m_next;        // +0x04
    void *m_id;                 // +0x08
    int _0c[5];
    ulong m_size;               // +0x20
    void *m_data;               // +0x24
};

struct s_Dp8Conn {
    int _00[0x198 / 4];
    s_Dp8Player *m_players;     // +0x198
};

struct s_SpyServer {
    int _00;
    void *m_id;                 // +0x04
    s_SpyServer *m_next;        // +0x08
    int _0c[5];
    GServer *m_server;          // +0x20
};

struct s_SpyConn {
    int _00[0x1e0 / 4];
    s_SpyServer *m_servers;     // +0x1e0
};

struct s_NetNode {
    int _00;
    s_NetNode *m_next;          // +0x04
    int _08;
    void *m_handle;             // +0x0c
};

extern int g_10efce00;
extern s_NetMutex *g_10efce04;
extern int g_10efce08;
#define g_10efce08 (*(s_NetNode **)&g_10efce08)
extern int g_10efce0c;
extern HANDLE g_110cb9f0;

void LG(ulong level, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
uint LOG_10096e10(void *h, s_SpyConn **out); // 0x10096e10
uint LOG_10096f00(void *h, int a); // 0x10096f00
int ServerGetIntValue(GServer *server, char *key, int idefault); // 0x1014b720
ulong LOG_10130970(s_NetMutex *m, ulong t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0

inline uint NET_DP8_LockConnection(void *h, s_Dp8Conn **out)
{
    if (!out) {
        LG(5, "!NET_DP8_LockConnection: #1");
        return 5;
    }
    return LOG_100928d0(h, out);
}

inline uint SPY_Lock(void *h, s_SpyConn **out)
{
    if (!out)
        return 5;
    return LOG_10096e10(h, out);
}

inline uint NET_ListUnlock()
{
    if (!g_10efce0c)
        return 9;
    return LOG_101309a0(g_10efce04);
}

// FUNCTION: LOGS 0x10093100
uint LOG_10093100(void *h, void *id, void *dst, ulong *size)
{
    s_Dp8Conn *c;
    if (!size)
        return 5;
    uint r = NET_DP8_LockConnection(h, &c);
    if (NET_OK(r)) {
        s_Dp8Player *p;
        for (p = c->m_players; p; p = p->m_next) {
            if (p->m_id == id)
                goto found;
        }
        if (g_10efce00)
            LOG_10092a40(h, 1);
        return 3;
found:
        if (dst && p->m_size <= *size) {
            *size = p->m_size;
            LOG_1012ef80(dst, p->m_data, p->m_size);
            if (!g_10efce00)
                return 9;
            return LOG_10092a40(h, 1);
        }
        *size = p->m_size;
        if (g_10efce00)
            LOG_10092a40(h, 1);
        return 0xa;
    }
    return r;
}

// FUNCTION: LOGS 0x10098230
uint LOG_10098230(void *h, void *a, char *name, int def, int *out)
{
    s_SpyConn *c;
    NET_Trace("SPY_GetGSI_Int( 0x%04x, 0x%04x, %s )", h, a, name);
    uint r;
    if (!&c) {
        r = 5;
        goto fail1;
    }
    r = LOG_10096e10(h, &c);
    if (!NET_OK(r)) {
    fail1:
        NET_Trace("!SPY_GetGSI_Int( 0x%04x ) #1", h);
        return r;
    }
    s_SpyServer *p;
    for (p = c->m_servers; p; p = p->m_next) {
        if (p->m_id == a) {
            *out = ServerGetIntValue(p->m_server, name, def);
            if (!g_10efce0c)
                r = 9;
            else
                r = LOG_10096f00(h, 1);
            NET_Trace("SPY_GetGSI_Int( 0x%04x ) #2", h);
            return r;
        }
    }
    if (!p) {
        if (g_10efce0c)
            LOG_10096f00(h, 1);
        NET_Trace("!SPY_GetGSI_Int( 0x%04x ) #3", h);
        return 3;
    }
    *out = ServerGetIntValue(p->m_server, name, def);
    if (!g_10efce0c)
        r = 9;
    else
        r = LOG_10096f00(h, 1);
    NET_Trace("SPY_GetGSI_Int( 0x%04x ) #2", h);
    return r;
}

// FUNCTION: LOGS 0x10097770
uint LOG_10097770(void ***list, ulong *n)
{
    if (g_10efce0c)
        LOG_10130970(g_10efce04, 7000);
    int count = 0;
    s_NetNode *p;
    for (p = g_10efce08; p; p = p->m_next)
        count++;
    if (!count) {
        uint r = NET_ListUnlock();
        *n = 0;
        *list = 0;
        return r;
    }
    void **a = (void **)HeapAlloc(g_110cb9f0, 0, count * 4);
    if (!a) {
        if (g_10efce0c)
            LOG_101309a0(g_10efce04);
        return 6;
    }
    ulong i = 0;
    for (p = g_10efce08; p; p = p->m_next)
        a[i++] = p->m_handle;
    uint r = NET_ListUnlock();
    if (NET_OK(r)) {
        *list = a;
        *n = i;
    }
    return r;
}
