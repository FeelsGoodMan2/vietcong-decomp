// logs.dll: heartbeat thread of a "NetSupport" connection (statistics and GameSpy heartbeats every 10 ms).
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;
struct s_GOAParams;

struct s_NetConn {
    int _00[4];
    uint m_type;                // +0x10
    ulong m_14;                 // +0x14
    ulong m_18;                 // +0x18
    int _1c[2];
    int m_closing;              // +0x24
    int _28;
    s_NetMutex *m_mutex;        // +0x2c
    int _30[23];
    s_GOAParams *m_stats;       // +0x8c
    int m_sendStats;            // +0x90
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;

void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
char *NET_ErrorName(uint r); // 0x10098f70
uint LOG_10097870(void *h, ulong now); // 0x10097870
uint LOG_10098000(void *h, s_GOAParams *p); // 0x10098000
uint LOG_10130970(s_NetMutex *m, int t); // 0x10130970
uint LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_10130d40(); // 0x10130d40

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

// FUNCTION: LOGS 0x1009e6c0
ulong __stdcall LOG_1009e6c0(void *h)
{
    s_NetConn *c;
    ulong key = 0xaa4455dd;
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_HeartBeatThread: can't increment ReferenceCount of 0x%08x connection", h);
        return 1;
    }
    while (!c->m_closing) {
        if (c->m_type == 5)
            break;
        ulong k = (c->m_18 << 16) + c->m_14;
        if (k != key)
            key = k;
        ulong now = LOG_10130d40();
        if (c->m_type == 4) {
            r = LOG_10130970(c->m_mutex, -1);
            if (!NET_OK(r)) {
                NET_Log(1, "!NET_HeartBeatThread: Can't lock connection", r);
            } else {
                if (c->m_sendStats) {
                    uint e = LOG_10098000(h, c->m_stats);
                    if (!NET_OK(e))
                        NET_Log(1, "!NET_HeartBeatThread: SPY_SendStatistics failed (0x%08x)", e);
                    c->m_sendStats = 0;
                }
                r = LOG_10097870(h, now);
                if (!NET_OK(r))
                    NET_Log(1, "!NET_HeartBeatThread: SPY_ProcessGameHeartBeats failed (0x%08x)", r);
                LOG_101309a0(c->m_mutex);
            }
        }
        Sleep(10);
    }
    NET_Log(3, "NET_HeartBeatThread: closing proccess started", NET_ErrorName(r));
    NET_Release(h);
    return 1;
}
