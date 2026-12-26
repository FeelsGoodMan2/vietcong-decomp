// logs.dll: GameSpy connections: server info, statistics, game server and internet game lists, open and close.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;
struct GServer;
struct qr_implementation_s;
struct GServerList;

struct s_SpyServer {
    int m_size;                 // +0x00
    ulong m_id;                 // +0x04
    s_SpyServer *m_next;        // +0x08
    char m_address[16];         // +0x0c
    int m_port;                 // +0x1c
    GServer *m_server;          // +0x20
};

struct s_SpyServerInfo {
    int m_size;                 // +0x00
    int m_id;
    char *m_name;
    int m_ping;
    char m_address[16];         // +0x10
};

typedef void (*t_SpyCallback)(int msg, void *h, s_SpyServerInfo *info, int a, int b);

struct s_SpyInit {
    int _00;
    char m_listName[0x3c];      // +0x04 (conn +0x11c)
    char m_gameName[0x3c];      // +0x40 (conn +0x158)
    char m_secretKey[0x14];     // +0x7c (conn +0x194)
};

struct s_SpyConn {
    int m_size;                 // +0x00
    int _04[0x108 / 4];
    int m_qrActive;             // +0x10c
    int m_updating;             // +0x110
    ulong m_listTime;           // +0x114
    s_SpyInit m_init;           // +0x118
    t_SpyCallback m_callback;   // +0x1a8
    GServerList *m_list;        // +0x1ac
    qr_implementation_s *m_qr;  // +0x1b0
    ulong m_qrTime;             // +0x1b4
    char *m_1b8;                // +0x1b8
    int m_1bc;
    char *m_1c0;                // +0x1c0
    int m_1c4;
    char *m_1c8;                // +0x1c8
    int m_1cc;
    char *m_1d0;                // +0x1d0
    int m_1d4;
    HANDLE m_event;             // +0x1d8
    int _1dc;
    s_SpyServer *m_servers;     // +0x1e0
    int m_numServers;           // +0x1e4
    ulong m_httpTime;           // +0x1e8
};

struct s_SpyHandle {
    int m_size;                 // +0x00
    s_SpyHandle *m_next;        // +0x04
    s_SpyConn *m_conn;          // +0x08
    void *m_id;                 // +0x0c
    ulong m_owner;              // +0x10
    int m_refs;                 // +0x14
    s_NetMutex *m_mutex;        // +0x18
    int m_1c;                   // +0x1c
};

extern HANDLE g_110cb9f0;
extern s_NetMutex *g_10efce04;
extern int g_10efce08;
extern int g_10efce0c;
extern char g_102411a0[];

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
ulong LOG_100990d0(); // 0x100990d0
int LOG_1012efe0(char *s); // 0x1012efe0
uint LOG_101306a0(char *d, char *s); // 0x101306a0
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_101309e0(s_NetMutex *m); // 0x101309e0
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
ulong LOG_10130d40(); // 0x10130d40
void qr_send_exiting(qr_implementation_s *qrec); // 0x101493e0
void qr_shutdown(qr_implementation_s *qrec); // 0x10149400
void qr_process_queries(qr_implementation_s *qrec); // 0x10149280
int ServerListThink(GServerList *list); // 0x1014a750
int ServerGetPing(GServer *server); // 0x1014b620
char *ServerGetAddress(GServer *server); // 0x1014b630
int ServerGetQueryPort(GServer *server); // 0x1014b640
char *ServerGetStringValue(GServer *server, char *key, char *sdefault); // 0x1014b650
void ghttpThink(); // 0x1014bbe0
uint LOG_10096e10(void *h, s_SpyConn **out); // 0x10096e10
uint LOG_10096f00(void *h, int a); // 0x10096f00
uint LOG_10097060(void *h, s_SpyServer *src, ulong *id); // 0x10097060
uint LOG_10097160(void *h); // 0x10097160

static inline uint SPY_UnlockList()
{
    if (!g_10efce0c)
        return 9;
    return LOG_101309a0(g_10efce04);
}

static inline uint SPY_Unlock(void *h)
{
    if (!g_10efce0c)
        return 9;
    return LOG_10096f00(h, 1);
}

static inline uint SPY_Lock(void *h, s_SpyConn **out)
{
    if (!out)
        return 5;
    return LOG_10096e10(h, out);
}

static inline uint SPY_GetConnectionCopy(void *h, int lock, s_SpyConn *out)
{
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r))
        return r;
    if (lock) {
        r = LOG_10096e10(h, 0);
        if ((int)r < 0) {
            if (g_10efce0c)
                LOG_10096f00(h, 1);
            return r;
        }
    }
    *out = *c;
    if (!g_10efce0c)
        r = 9;
    else
        r = LOG_10096f00(h, 1);
    if ((int)r < 0) {
        if (lock)
            LOG_10096f00(h, 0);
    }
    return r;
}

static inline uint SPY_FreeServers(void *h)
{
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (NET_OK(r)) {
        s_SpyServer *next;
        for (s_SpyServer *p = c->m_servers; p; p = next) {
            next = p->m_next;
            if (p)
                HeapFree(g_110cb9f0, 0, p);
        }
        c->m_numServers = 0;
        c->m_servers = 0;
        r = SPY_Unlock(h);
    }
    return r;
}

struct s_GOAParams {
    int m_userId;               // +0x00
    int m_productId;            // +0x04
    char *m_version;            // +0x08
    int m_distId;               // +0x0c
};

typedef void (*t_QrCallback)(char *d, int max, void *h);
void LOG_10097390(char *d, int max, void *h); // 0x10097390
void LOG_10097410(char *d, int max, void *h); // 0x10097410
void LOG_10097490(char *d, int max, void *h); // 0x10097490
void LOG_10097510(char *d, int max, void *h); // 0x10097510
void LOG_10097590(GServerList *list, int msg, void *h, GServer *server); // 0x10097590

int GOAGetMOTD(int userid, int productid, char *versionuniqueid, int distid, void *callback); // 0x1014bbf0
void qr_send_statechanged(qr_implementation_s *qrec); // 0x101493c0
int qr_init(qr_implementation_s **qrec, char *ip, int baseport, char *gamename, char *secret_key, t_QrCallback basic,
    t_QrCallback info, t_QrCallback rules, t_QrCallback players, void *userdata); // 0x10149040
void ServerListFree(GServerList *list); // 0x1014a260
GServerList *ServerListNew(char *gamename, char *enginename, char *seckey, int maxconcupdates, void *callback,
    int calltype, void *instance); // 0x1014a140
int ServerListUpdate(GServerList *list, int async); // 0x1014a2a0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
ulong LOG_10130a00(HANDLE h, ulong t); // 0x10130a00
HANDLE LOG_10130a80(int a); // 0x10130a80
ulong LOG_10130a90(HANDLE h); // 0x10130a90
s_NetMutex *LOG_101309c0(int a); // 0x101309c0
uint LOG_10098650(void *h); // 0x10098650

// FUNCTION: LOGS 0x10097c20
uint LOG_10097c20(void *h, char *s1, char *s2, char *s3, char *s4, int flags)
{
    int changed = 0;
    NET_Trace("SPY_SetGameServerInfo( 0x%04x )", h);
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_SetGameServerInfo( 0x%04x ) #1", h);
        return r;
    }
    if (s1) {
        if (c->m_1b8) {
            HeapFree(g_110cb9f0, 0, c->m_1b8);
            c->m_1b8 = 0;
        }
        int len = LOG_1012efe0(s1) + 1;
        c->m_1b8 = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!c->m_1b8)
            goto fail;
        LOG_101306a0(c->m_1b8, s1);
        c->m_1bc = len - 1;
        changed = 1;
    }
    if (s2) {
        if (c->m_1c0) {
            HeapFree(g_110cb9f0, 0, c->m_1c0);
            c->m_1c0 = 0;
        }
        int len = LOG_1012efe0(s2) + 1;
        c->m_1c0 = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!c->m_1c0)
            goto fail;
        LOG_101306a0(c->m_1c0, s2);
        c->m_1c4 = len - 1;
        changed = 1;
    }
    if (s3) {
        if (c->m_1c8) {
            HeapFree(g_110cb9f0, 0, c->m_1c8);
            c->m_1c8 = 0;
        }
        int len = LOG_1012efe0(s3) + 1;
        c->m_1c8 = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!c->m_1c8)
            goto fail;
        LOG_101306a0(c->m_1c8, s3);
        c->m_1cc = len - 1;
        changed = 1;
    }
    if (s4) {
        if (c->m_1d0) {
            HeapFree(g_110cb9f0, 0, c->m_1d0);
            c->m_1d0 = 0;
        }
        int len = LOG_1012efe0(s4) + 1;
        c->m_1d0 = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!c->m_1d0)
            goto fail;
        LOG_101306a0(c->m_1d0, s4);
        c->m_1d4 = len - 1;
        changed = 1;
    }
    r = SPY_Unlock(h);
    if (NET_OK(r) && changed && !(flags & 1)) {
        s_SpyConn conn;
        r = SPY_GetConnectionCopy(h, 1, &conn);
        if (NET_OK(r)) {
            qr_send_statechanged(conn.m_qr);
            r = LOG_10096f00(h, 0);
        }
    }
    NET_Trace("SPY_SetGameServerInfo( 0x%04x ) #2", h);
    return r;
fail:
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    return r;
}

// FUNCTION: LOGS 0x10098000
uint LOG_10098000(void *h, s_GOAParams *p)
{
    NET_Trace("SPY_SendStatistics( 0x%04x )", h);
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_SendStatistics( 0x%04x ) #1", h);
        return r;
    }
    GOAGetMOTD(p->m_userId, p->m_productId, p->m_version, p->m_distId, 0);
    c->m_httpTime = LOG_10130d40() + 10000;
    r = SPY_Unlock(h);
    NET_Trace("SPY_SendStatistics( 0x%04x ) #2", h);
    return r;
}

// FUNCTION: LOGS 0x100980e0
uint LOG_100980e0(void *h, ulong id, char *key, char *def, char *out, uint *size)
{
    if (!size)
        return 5;
    NET_Trace("SPY_GetGSI_String( 0x%04x )", h);
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_GetGSI_String( 0x%04x ) #1", h);
        return r;
    }
    s_SpyServer *p;
    for (p = c->m_servers; p; p = p->m_next) {
        if (p->m_id == id)
            goto found;
    }
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    NET_Trace("!SPY_GetGSI_String( 0x%04x ) #4", h);
    return 3;
found:
    char *s = ServerGetStringValue(p->m_server, key, def);
    uint len = LOG_1012efe0(s);
    if (out && len + 1 <= *size) {
        *size = len;
        LOG_101306a0(out, s);
        r = SPY_Unlock(h);
        NET_Trace("SPY_GetGSI_String( 0x%04x ) #3", h);
        return r;
    }
    *size = len;
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    NET_Trace("!SPY_GetGSI_String( 0x%04x ) #2", h);
    return 0xa;
}

// FUNCTION: LOGS 0x10098330
uint LOG_10098330(void *h)
{
    NET_Trace("SPY_CreateGameServer( 0x%04x )", h);
    qr_implementation_s *qr;
    s_SpyConn *c;
    s_SpyConn conn;
    uint r = SPY_GetConnectionCopy(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_CreateGameServer( 0x%04x ) #1", h);
        return r;
    }
    if (conn.m_qrActive) {
        r = 1;
        NET_Trace("!SPY_CreateGameServer( 0x%04x ) #2", h);
    } else {
        if (qr_init(&qr, 0, 0x3c41, conn.m_init.m_gameName, conn.m_init.m_secretKey, LOG_10097510, LOG_10097490,
                LOG_10097410, LOG_10097390, h)) {
            r = 4;
            NET_Trace("!SPY_CreateGameServer( 0x%04x ) #3", h);
        } else {
            r = SPY_Lock(h, &c);
            if (!NET_OK(r)) {
                NET_Trace("!SPY_CreateGameServer( 0x%04x ) #4", h);
            } else {
                c->m_qrActive = 1;
                c->m_qr = qr;
                r = SPY_Unlock(h);
                NET_Trace("SPY_CreateGameServer( 0x%04x ) #5", h);
            }
        }
    }
    LOG_10096f00(h, 0);
    return r;
}

// FUNCTION: LOGS 0x10098650
uint LOG_10098650(void *h)
{
    NET_Trace("SPY_EnumGamesStop( 0x%04x )", h);
    s_SpyConn *c;
    s_SpyConn conn;
    uint r = SPY_GetConnectionCopy(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_EnumGamesStop( 0x%04x ) #1", h);
        return r;
    }
    if (conn.m_updating) {
        r = SPY_Lock(h, &c);
        if (!NET_OK(r)) {
            LOG_10096f00(h, 0);
            NET_Trace("!SPY_EnumGamesStop( 0x%04x ) #2", h);
            return r;
        }
        ServerListFree(conn.m_list);
        c->m_updating = 0;
        c->m_list = 0;
        r = SPY_Unlock(h);
        if (!NET_OK(r)) {
            LOG_10096f00(h, 0);
            NET_Trace("!SPY_EnumGamesStop( 0x%04x ) #3", h);
            return r;
        }
    }
    r = LOG_10096f00(h, 0);
    NET_Trace("SPY_EnumGamesStop( 0x%04x ) #4", h);
    return r;
}

// FUNCTION: LOGS 0x10098860
uint LOG_10098860(void *h)
{
    NET_Trace("SPY_EnumInetGames( 0x%04x )", h);
    s_SpyConn *c;
    s_SpyConn conn;
    uint r = SPY_GetConnectionCopy(h, 0, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_EnumInetGames( 0x%04x ) #1", h);
        return r;
    }
    if (conn.m_updating) {
        r = LOG_10098650(h);
        if (!NET_OK(r)) {
            NET_Trace("!SPY_EnumInetGames( 0x%04x ) #2", h);
            return r;
        }
    }
    r = SPY_FreeServers(h);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_EnumInetGames( 0x%04x ) #3", h);
        return r;
    }
    GServerList *list = ServerListNew(conn.m_init.m_listName, conn.m_init.m_gameName, conn.m_init.m_secretKey, 10,
        LOG_10097590, 1, h);
    if (!list) {
        LOG_10096f00(h, 0);
        NET_Trace("!SPY_EnumInetGames( 0x%04x ) #4", h);
        return 4;
    }
    ServerListUpdate(list, 1);
    r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        LOG_10096f00(h, 0);
        NET_Trace("!SPY_EnumInetGames( 0x%04x ) #5", h);
        return r;
    }
    c->m_updating = 1;
    c->m_list = list;
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    NET_Trace("SPY_EnumInetGames( 0x%04x ) #6", h);
    return 0;
}

// FUNCTION: LOGS 0x10098b10
uint LOG_10098b10(s_SpyInit *init, t_SpyCallback callback, void *id)
{
    if (!init || !callback)
        return 5;
    NET_Trace("SPY_InitConnection()");
    s_SpyConn *c = (s_SpyConn *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SpyConn));
    if (!c) {
        NET_Trace("!SPY_InitConnection() #1");
        return 6;
    }
    LOG_10130640(c, 1, sizeof(s_SpyConn), 0);
    c->m_callback = callback;
    c->m_size = sizeof(s_SpyConn);
    c->m_httpTime = (ulong)-1;
    c->m_init = *init;
    uint r;
    char name[64];
    s_SpyHandle *h = (s_SpyHandle *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SpyHandle));
    if (!h) {
        r = 6;
        goto fail;
    }
    LOG_10130640(h, 1, sizeof(s_SpyHandle), 0);
    h->m_size = sizeof(s_SpyHandle);
    h->m_id = id;
    h->m_refs = 1;
    h->m_conn = c;
    LOG_101307d0(name, "Connection %x", id);
    h->m_mutex = LOG_101309c0(0);
    if (!h->m_mutex) {
        r = 8;
        goto fail;
    }
    if (!g_10efce0c)
        r = 9;
    else
        r = LOG_10130970(g_10efce04, 7000);
    if (!NET_OK(r))
        goto fail;
    h->m_next = (s_SpyHandle *)g_10efce08;
    g_10efce08 = (int)h;
    r = SPY_UnlockList();
    NET_Trace("SPY_InitConnection() #2");
    return r;
fail:
    HeapFree(g_110cb9f0, 0, c);
    if (h) {
        if (h->m_mutex)
            LOG_101309e0(h->m_mutex);
        HeapFree(g_110cb9f0, 0, h);
    }
    NET_Trace("!SPY_InitConnection() #3");
    return r;
}

// FUNCTION: LOGS 0x10098d00
uint LOG_10098d00(void *h)
{
    NET_Trace("SPY_CloseConnection( 0x%04x )", h);
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_CloseConnection( 0x%04x ) #1", h);
        return r;
    }
    if (c->m_event) {
        r = SPY_Unlock(h);
        NET_Trace("!SPY_CloseConnection( 0x%04x ) #2 - connection is already closing", h);
        return r;
    }
    HANDLE ev = LOG_10130a80(0);
    c->m_event = ev;
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    LOG_10098650(h);
    r = LOG_10096f00(h, 0);
    NET_Trace("SPY_CloseConnection( 0x%04x ) - waiting for close", h);
    char text[100];
    LOG_101307d0(text, "SPY_CloseConnection: (0x%08x) waiting for real close", h);
    LG(5, text);
    LOG_10130a00(ev, (ulong)-1);
    LOG_101307d0(text, "SPY_CloseConnection: (0x%08x) real close done", h);
    LG(5, text);
    NET_Trace("SPY_CloseConnection( 0x%04x ) - #3", h);
    LOG_10130a90(ev);
    return r;
}
