// logs.dll: GameSpy connection handles, server list and heartbeats (SPY_*).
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

struct s_SpyConn {
    int _00[0x10c / 4];
    int m_qrActive;             // +0x10c
    int m_updating;             // +0x110
    ulong m_listTime;           // +0x114
    int _118[36];
    t_SpyCallback m_callback;   // +0x1a8
    GServerList *m_list;        // +0x1ac
    qr_implementation_s *m_qr;  // +0x1b0
    ulong m_qrTime;             // +0x1b4
    void *m_1b8;                // +0x1b8
    int _1bc;
    void *m_1c0;                // +0x1c0
    int _1c4;
    void *m_1c8;                // +0x1c8
    int _1cc;
    void *m_1d0;                // +0x1d0
    int _1d4;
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
unsigned long ServerGetIP(GServer *server); // 0x1014b1c0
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
    if (!NET_OK(r))
        return r;
    s_SpyServer *next;
    for (s_SpyServer *p = c->m_servers; p; p = next) {
        next = p->m_next;
        if (p)
            HeapFree(g_110cb9f0, 0, p);
    }
    c->m_numServers = 0;
    c->m_servers = 0;
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    return r;
}

// FUNCTION: LOGS 0x10096e10
uint LOG_10096e10(void *h, s_SpyConn **out)
{
    uint r;
    if (g_10efce0c) {
        r = LOG_10130970(g_10efce04, 7000);
        if ((int)r < 0) {
            return r;
        }
    }
    s_SpyHandle *p;
    for (p = (s_SpyHandle *)g_10efce08; p; p = p->m_next) {
        if (p->m_id == h) {
            goto found;
        }
    }
    if (g_10efce0c)
        LOG_101309a0(g_10efce04);
    return 3;
found:
    if (p->m_owner && p->m_owner != GetCurrentThreadId()) {
        LG(5, "!SPY_AddReference: connection is closing.");
        if (g_10efce0c)
            LOG_101309a0(g_10efce04);
        return 0x10a;
    }
    p->m_refs++;
    r = SPY_UnlockList();
    if ((int)r < 0) {
        return r;
    }
    if (out) {
        r = LOG_10130970(p->m_mutex, 7000);
        if (!r)
            *out = p->m_conn;
        return r;
    }
    return r;
}

// FUNCTION: LOGS 0x10096f00
uint LOG_10096f00(void *h, int a)
{
    uint r;
    uint r2 = 0;
    if (g_10efce0c) {
        r = LOG_10130970(g_10efce04, 7000);
        if ((int)r < 0)
            return r;
    }
    s_SpyHandle *p;
    for (p = (s_SpyHandle *)g_10efce08; p; p = p->m_next) {
        if (p->m_id == h)
            goto found;
    }
    if (g_10efce0c)
        LOG_101309a0(g_10efce04);
    return 3;
found:
    if (p->m_owner && p->m_owner != GetCurrentThreadId()) {
        LG(5, "!SPY_SubReference: FATAL ERROR - This situation is not intend");
        if (g_10efce0c)
            LOG_101309a0(g_10efce04);
        return 0x10a;
    }
    if (a)
        r2 = LOG_101309a0(p->m_mutex);
    if (!p->m_refs) {
        LG(5, "SPY_SubReference: record's ReferenceCount is already 0");
        if (g_10efce0c)
            LOG_101309a0(g_10efce04);
        return 0;
    }
    if (--p->m_refs == 0) {
        p->m_owner = GetCurrentThreadId();
        p->m_refs++;
        if (g_10efce0c) {
            r = LOG_101309a0(g_10efce04);
            if ((int)r < 0)
                return r;
        }
        r = LOG_10097160(h);
    } else {
        if (!g_10efce0c)
            return 9;
        r = LOG_101309a0(g_10efce04);
    }
    if (r)
        return r;
    return r2;
}

// FUNCTION: LOGS 0x10097060
uint LOG_10097060(void *h, s_SpyServer *src, ulong *id)
{
    s_SpyServer *s = (s_SpyServer *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SpyServer));
    if (!src)
        return 6;
    *s = *src;
    s->m_size = sizeof(s_SpyServer);
    s->m_server = src->m_server;
    ulong n = LOG_100990d0();
    s->m_id = n;
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        if (s)
            HeapFree(g_110cb9f0, 0, s);
        return r;
    }
    s->m_next = c->m_servers;
    c->m_servers = s;
    c->m_numServers++;
    if (!g_10efce0c)
        return 9;
    r = LOG_10096f00(h, 1);
    if (NET_OK(r))
        *id = n;
    return r;
}

// FUNCTION: LOGS 0x10097160
uint LOG_10097160(void *h)
{
    SPY_FreeServers(h);
    if (!g_10efce0c)
        return 9;
    uint r = LOG_10130970(g_10efce04, 7000);
    if (!NET_OK(r))
        return r;
    s_SpyHandle *prev = 0;
    s_SpyHandle *p;
    for (p = (s_SpyHandle *)g_10efce08; p; prev = p, p = p->m_next) {
        if (p->m_id == h)
            goto found;
    }
    if (!g_10efce0c)
        return 9;
    r = LOG_101309a0(g_10efce04);
    if (!NET_OK(r))
        return r;
    return 3;
found:
    if (prev)
        prev->m_next = p->m_next;
    else
        g_10efce08 = (int)p->m_next;
    if (!g_10efce0c)
        r = 9;
    else
        r = LOG_101309a0(g_10efce04);
    LOG_101309e0(p->m_mutex);
    if (p->m_conn->m_qrActive) {
        qr_send_exiting(p->m_conn->m_qr);
        qr_shutdown(p->m_conn->m_qr);
    }
    s_SpyConn *c = p->m_conn;
    if (c->m_1b8) {
        HeapFree(g_110cb9f0, 0, c->m_1b8);
        c->m_1b8 = 0;
    }
    if (c->m_1c0) {
        HeapFree(g_110cb9f0, 0, c->m_1c0);
        c->m_1c0 = 0;
    }
    if (c->m_1c8) {
        HeapFree(g_110cb9f0, 0, c->m_1c8);
        c->m_1c8 = 0;
    }
    if (c->m_1d0) {
        HeapFree(g_110cb9f0, 0, c->m_1d0);
        c->m_1d0 = 0;
    }
    HANDLE ev = p->m_conn->m_event;
    if (p->m_conn) {
        HeapFree(g_110cb9f0, 0, p->m_conn);
        p->m_conn = 0;
    }
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    LOG_10130a40(ev, 1);
    return r;
}

// FUNCTION: LOGS 0x10097590
void LOG_10097590(GServerList *list, int msg, void *h, GServer *server)
{
    ulong id;
    s_SpyConn conn;
    uint r = SPY_GetConnectionCopy(h, 1, &conn);
    if (!NET_OK(r))
        return;
    switch (msg) {
    case 2:
        if (conn.m_updating) {
            s_SpyServer info;
            info.m_port = ServerGetQueryPort(server);
            LOG_101306a0(info.m_address, ServerGetAddress(server));
            info.m_server = server;
            r = LOG_10097060(h, &info, &id);
            if (NET_OK(r)) {
                s_SpyServerInfo data;
                data.m_size = sizeof(data);
                data.m_id = id;
                data.m_name = ServerGetStringValue(server, "hostname", "unknown gamename");
                data.m_ping = ServerGetPing(server);
                LOG_101306a0(data.m_address, info.m_address);
                conn.m_callback(1, h, &data, 0, 0);
            }
        }
        break;
    case 1:
        if (ServerGetIP((GServer *)list))
            LG(5, "!SPY_GameListCallback: unknown Server State");
        else {
            conn.m_callback(8, h, 0, 0, 0);
            LG(5, "SPY_GameListCallback: Done updating");
        }
        break;
    default:
        LG(5, "!SPY_GameListCallback: unknown message type");
        break;
    }
    LOG_10096f00(h, 0);
}

// FUNCTION: LOGS 0x10097870
uint LOG_10097870(void *h, ulong now)
{
    NET_Trace("SPY_ProcessGameHeartBeats( 0x%04x )", h);
    s_SpyConn *c;
    s_SpyConn conn;
    uint r = SPY_GetConnectionCopy(h, 1, &conn);
    if (NET_OK(r)) {
        if (conn.m_qrActive && conn.m_qrTime < now) {
            qr_process_queries(conn.m_qr);
            uint e = SPY_Lock(h, &c);
            if (NET_OK(e)) {
                c->m_qrTime = now + 50;
                if (g_10efce0c)
                    LOG_10096f00(h, 1);
            }
        }
        if (conn.m_httpTime != (ulong)-1) {
            uint e = SPY_Lock(h, &c);
            if (NET_OK(e)) {
                if (c->m_httpTime > LOG_10130d40())
                    ghttpThink();
                else
                    c->m_httpTime = (ulong)-1;
                if (g_10efce0c)
                    LOG_10096f00(h, 1);
            }
        }
        if (conn.m_updating && conn.m_listTime < now) {
            uint e = SPY_Lock(h, &c);
            if (NET_OK(e)) {
                ServerListThink(conn.m_list);
                c->m_listTime = now + 25;
                if (g_10efce0c)
                    LOG_10096f00(h, 1);
            }
        }
        r = LOG_10096f00(h, 0);
    }
    NET_Trace("SPY_ProcessGameHeartBeats( 0x%04x ) #1", h);
    return r;
}

// FUNCTION: LOGS 0x10097aa0
uint LOG_10097aa0(void *h, ulong id, char *host, int *port, char *name, uint *size)
{
    if (!size || !host)
        return 5;
    NET_Trace("SPY_GetHostConnectionInfo( 0x%04x )", h);
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_GetHostConnectionInfo( 0x%04x ) #1", h);
        return r;
    }
    s_SpyServer *p;
    for (p = c->m_servers; p; p = p->m_next) {
        if (p->m_id == id)
            goto found;
    }
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    NET_Trace("!SPY_GetHostConnectionInfo( 0x%04x ) #4", h);
    return 3;
found:
    char *s = ServerGetStringValue(p->m_server, "hostname", g_102411a0);
    uint len = LOG_1012efe0(s) + 1;
    if (name && *size >= len) {
        LOG_101306a0(name, s);
        LOG_101306a0(host, p->m_address);
        if (port)
            *port = p->m_port;
        NET_Trace("SPY_GetHostConnectionInfo( 0x%04x ) #3", h);
        if (!g_10efce0c)
            return 9;
        return LOG_10096f00(h, 1);
    }
    *size = len;
    if (g_10efce0c)
        LOG_10096f00(h, 1);
    NET_Trace("!SPY_GetHostConnectionInfo( 0x%04x ) #2", h);
    return 0xa;
}
