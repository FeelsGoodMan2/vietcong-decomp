// logs.dll: NetSupport exports: server info, usage statistics and joining a listed game.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

struct s_NetStatistics {        // 0x10 bytes
    int _00[2];
    char *m_8;                  // +0x08
    int m_c;                    // +0x0c
};

struct s_NetConn {
    int _00;
    void *m_provider;           // +0x04
    uint m_flags;               // +0x08
    int _0c;
    uint m_type;                // +0x10
    int _14[6];
    s_NetMutex *m_mutex;        // +0x2c
    int _30[20];
    int m_80;                   // +0x80
    int _84[2];
    s_NetStatistics *m_stats;   // +0x8c
    int m_90;                   // +0x90
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

struct t_NetGameInit {          // 0x20 bytes
    int _00;
    int m_4;                    // +0x04
    char *m_name;               // +0x08
    int _0c[5];
};

struct s_NetHostAddr {          // 0x124 bytes
    int _00[6];
    char m_name[0x104];         // +0x18
    int m_port;                 // +0x11c
    int m_120;                  // +0x120
};

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;
extern int g_10efcef8;
extern HANDLE g_110cb9f0;

void NET_Trace(char *fmt, ...); // 0x100e8a60
void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
uint LOG_10094c40(void *h, s_NetHostAddr *a); // 0x10094c40
uint LOG_10095a00(void *h, char *s1, char *s2, char *s3, char *s4); // 0x10095a00
uint LOG_10097aa0(void *h, ulong id, char *host, int *port, char *name, uint *size); // 0x10097aa0
uint LOG_10097c20(void *h, char *s1, char *s2, char *s3, char *s4, int flags); // 0x10097c20
uint LOG_1009c2f0(s_NetConn *c, void *a, t_NetGameInit *g); // 0x1009c2f0
uint LOG_1009c430(s_NetConn *c, t_NetGameInit *g); // 0x1009c430
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0

// The callers below pass the flags argument to 0x10095a00 as well.
typedef uint (*f_SetInfo)(void *, char *, char *, char *, char *, ulong);

#define BES_FREE(x) if (x) { HeapFree(g_110cb9f0, 0, x); x = 0; }

inline uint NET_Return(char *s, uint r)
{
    NET_Trace(s);
    return r;
}

inline uint NET_GetConn(void *h, s_NetConn **out)
{
    uint r = LOG_10130970(g_10efcef4, -1);
    if (!NET_OK(r))
        return r;
    for (s_NetHandle *p = g_10efcef0; p; p = p->m_next) {
        if (p->m_id == h) {
            p->m_refs++;
            r = LOG_101309a0(g_10efcef4);
            if (!NET_OK(r)) {
                p->m_refs--;
                return r;
            }
            *out = p->m_conn;
            return r;
        }
    }
    LOG_101309a0(g_10efcef4);
    return 3;
}

// STUB: LOGS 0x1009e8c0 register allocation
uint NET_SetGameServerInfo(void *h, char *s1, char *s2, char *s3, char *s4, ulong flags)
{
    s_NetConn *c;
    NET_Trace("NET_SetGameServerInfo()");
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r))
        return NET_Return("end NET_SetGameServerInfo() #1", r);
    char *info;
    if (c->m_flags & 4) {
        int n = LOG_1012efe0(s2);
        n += LOG_1012efe0("hostport");
        n += LOG_1012efe0("password");
        info = (char *)HeapAlloc(g_110cb9f0, 0, n + 0x64);
        if (c->m_80)
            LOG_101307d0(info, "\\%s\\%d\\%s\\1%s", "hostport", c->m_80, "password", s2);
        else
            LOG_101307d0(info, "\\%s\\1%s", "password", s2);
    } else if (c->m_80) {
        int n = LOG_1012efe0(s2);
        n += LOG_1012efe0("hostport");
        info = (char *)HeapAlloc(g_110cb9f0, 0, n + 0x64);
        LOG_101307d0(info, "\\%s\\%d%s", "hostport", c->m_80, s2);
    } else
        info = s2;
    switch (c->m_type) {
    default:
        r = 7;
        break;
    case 4:
        LOG_10097c20(h, s1, info, s3, s4, flags);
        r = ((f_SetInfo)LOG_10095a00)(h, s1, info, s3, s4, flags);
        break;
    case 3:
        r = ((f_SetInfo)LOG_10095a00)(h, s1, info, s3, s4, flags);
        break;
    }
    if (info != s2 && info)
        HeapFree(g_110cb9f0, 0, info);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_SetGameServerInfo() #2", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_SetGameServerInfo() #2", r);
}

static __forceinline uint NET_GetConnB(void *h, s_NetConn **out)
{
    uint r = LOG_10130970(g_10efcef4, -1);
    if (NET_OK(r)) {
        for (s_NetHandle *p = g_10efcef0; p; p = p->m_next) {
            if (p->m_id == h) {
                p->m_refs++;
                r = LOG_101309a0(g_10efcef4);
                if (NET_OK(r))
                    *out = p->m_conn;
                else
                    p->m_refs--;
                return r;
            }
        }
        LOG_101309a0(g_10efcef4);
        return 3;
    }
    return r;
}

// FUNCTION: LOGS 0x1009eb30
uint NET_SendUsageStatistics(void *h, s_NetStatistics *s)
{
    if (!g_10efcef8)
        return 9;
    s_NetConn *c;
    NET_Trace("NET_SendUsageStatistics()");
    uint r = NET_GetConnB(h, &c);
    if (!NET_OK(r))
        return NET_Return("end NET_SendUsageStatistics() #1", r);
    r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_SendUsageStatistics() #2", r);
    }
    if (c->m_stats) {
        BES_FREE(c->m_stats->m_8);
        BES_FREE(c->m_stats);
    }
    c->m_stats = (s_NetStatistics *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetStatistics));
    if (!c->m_stats) {
        LOG_101309a0(c->m_mutex);
        NET_Release(h);
        return NET_Return("end NET_SendUsageStatistics() #3", 6);
    }
    *c->m_stats = *s;
    if (s->m_8) {
        int n = LOG_1012efe0(s->m_8) + 1;
        c->m_stats->m_8 = (char *)HeapAlloc(g_110cb9f0, 0, n);
        if (!c->m_stats->m_8) {
            LOG_101309a0(c->m_mutex);
            NET_Release(h);
            return 6;
        }
        LOG_101306a0(c->m_stats->m_8, s->m_8);
    }
    c->m_90 = 1;
    LOG_101309a0(c->m_mutex);
    return NET_Release(h);
}

// FUNCTION: LOGS 0x1009f450
uint NET_JoinGame(void *h, void *id, t_NetGameInit *g)
{
    s_NetConn *c;
    NET_Trace("NET_JoinGame()");
    if (!g_10efcef8)
        return NET_Return("end NET_JoinGame() #1", 9);
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r))
        return NET_Return("end NET_JoinGame() #2", r);
    switch (c->m_type) {
    case 4: {
        s_NetHostAddr a;
        uint size;
        r = LOG_10097aa0(h, (ulong)id, a.m_name, &a.m_port, 0, &size);
        if (r == 0xa) {
            size++;
            char *name = (char *)HeapAlloc(g_110cb9f0, 0, size);
            r = LOG_10097aa0(h, (ulong)id, a.m_name, 0, name, &size);
            if (!NET_OK(r)) {
                if (name)
                    HeapFree(g_110cb9f0, 0, name);
                NET_Release(h);
                return NET_Return("end NET_JoinGame() #3", r);
            }
            a.m_port = g->m_4;
            r = LOG_10094c40(h, &a);
            if (!NET_OK(r)) {
                if (name)
                    HeapFree(g_110cb9f0, 0, name);
                NET_Release(h);
                return NET_Return("end NET_JoinGame() #4", r);
            }
            t_NetGameInit t = *g;
            t.m_name = name;
            c->m_flags |= 1;
            r = LOG_1009c430(c, &t);
            if (!NET_OK(r))
                c->m_flags &= ~1;
            if (name)
                HeapFree(g_110cb9f0, 0, name);
        }
        break;
    }
    case 3:
        c->m_flags &= ~1;
        r = LOG_1009c2f0(c, id, g);
        break;
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_JoinGame: initialization of network provider failed");
        NET_Release(h);
        return NET_Return("end NET_JoinGame() #5", r);
    }
    r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_JoinGame() #6", r);
    }
    c->m_90 = 1;
    LOG_101309a0(c->m_mutex);
    r = NET_Release(h);
    return NET_Return("end NET_JoinGame() #7", r);
}
