// logs.dll: NetSupport internals: host start, joining clients, grouped sending, closing, message translation.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetProvider;
struct s_NetMutex;
struct s_NetEvent;
struct s_NetHash;

struct s_NetClient {
    int m_size;                 // +0x00
    s_NetClient *m_next;        // +0x04
    void *m_id;                 // +0x08
    void *m_player;             // +0x0c
    int m_group;                // +0x10
    int m_14;                   // +0x14
};

struct s_NetHost {
    int m_size;                 // +0x00
    s_NetHost *m_next;          // +0x04
    void *m_id;                 // +0x08
    ulong m_time;               // +0x0c
};

struct s_NetMsg {
    int m_size;                 // +0x00
    s_NetMsg *m_next;           // +0x04
    void *m_id;                 // +0x08
    void *m_player;             // +0x0c
    void *m_data;               // +0x10
    ulong m_len;                // +0x14
};

struct s_NetExtra {
    int _00[2];
    void *m_8;                  // +0x08
};

struct s_NetConn {
    int m_size;                 // +0x00
    s_NetProvider *m_provider;  // +0x04
    uint m_flags;               // +0x08
    int _0c;
    uint m_type;                // +0x10
    int m_isServer;             // +0x14
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    int m_20;                   // +0x20
    int m_closing;              // +0x24
    int m_28;                   // +0x28
    s_NetMutex *m_mutex;        // +0x2c
    int _30;
    int m_34;                   // +0x34
    s_NetMsg *m_msgFirst;       // +0x38
    s_NetMsg *m_msgLast;        // +0x3c
    int _40;
    void *m_callback;           // +0x44
    void *m_user;               // +0x48
    s_NetEvent *m_closed;       // +0x4c
    ulong m_time;               // +0x50
    char *m_name;               // +0x54
    s_NetClient *m_clients;     // +0x58
    int m_numClients;           // +0x5c
    ulong m_60;                 // +0x60
    int m_64;                   // +0x64
    s_NetHost *m_hosts;         // +0x68
    int m_numHosts;             // +0x6c
    uint m_maxClients;          // +0x70
    uint m_numGroups;           // +0x74
    uint *m_groupCount;         // +0x78
    uint *m_groupMax;           // +0x7c
    int m_80;                   // +0x80
    void *m_server;             // +0x84
    s_NetHash *m_hash;          // +0x88
    s_NetExtra *m_extra;        // +0x8c
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

struct t_NetGameInit {
    int _00;
    int m_4;                    // +0x04
    char *m_name;               // +0x08
    int _0c;
    char *m_password;           // +0x10
    ulong m_numGroups;          // +0x14
    int *m_groups;              // +0x18
    uint m_maxClients;          // +0x1c
};

struct s_NetLocalJoin { int m_size; int m_4; s_NetProvider *m_8; s_NetProvider *m_c; int m_10; };
struct s_NetPlayerGone { int m_size; int m_type; void *m_id; int m_c; int m_10; };
struct s_NetJoin { int m_size; ulong m_id; ulong m_handle; s_NetProvider *m_provider; };
struct s_NetJoinDone { int m_size; int m_type; ulong m_handle; uint m_result; ulong m_data; };

struct s_NetRecv {
    int m_size;                 // +0x00
    ulong m_4;                  // +0x04
    char *m_8;                  // +0x08
    char *m_c;                  // +0x0c
    char m_10[0x10];            // +0x10
};

#pragma pack(push, 1)
struct s_NetReply {             // 0xb bytes
    unsigned short m_id;        // +0x00
    ulong m_2;                  // +0x02
    uint m_result;              // +0x06
    unsigned char m_flags;      // +0x0a
};
#pragma pack(pop)

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;
extern HANDLE g_110cb9f0;

void NET_Trace(char *fmt, ...); // 0x100e8a60
void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
uint NET_DP8_CloseConnection(void *c); // 0x100961f0
struct s_NetGameCreate;
uint LOG_10094e20(void *h, s_NetGameCreate *g); // 0x10094e20
// the callers here pass a third argument
typedef uint (*f_CreateGame)(void *, t_NetGameInit *, void *);
uint LOG_100957b0(void *h); // 0x100957b0
uint LOG_10098330(void *h); // 0x10098330
uint LOG_10098d00(void *h); // 0x10098d00
uint LOG_100991b0(ulong id, void *data, int size); // 0x100991b0
uint LOG_10099280(ulong id, void *data, int *size); // 0x10099280
uint LOG_10099360(s_NetMutex *id); // 0x10099360
uint LOG_1009ba00(s_NetConn *c); // 0x1009ba00
uint LOG_1009ba80(s_NetConn *c, s_NetMsg *m); // 0x1009ba80
uint LOG_1009bd60(s_NetConn *c, void ***list, ulong *n); // 0x1009bd60
uint LOG_1009bef0(s_NetConn *c, void ***list, ulong *n); // 0x1009bef0
uint LOG_1009bfc0(s_NetConn *c, void *player, void ***list, ulong *n); // 0x1009bfc0
uint LOG_1009c950(s_NetConn *c, void *player, ulong flags, void *data, ulong len, int a); // 0x1009c950
uint LOG_1009caf0(s_NetConn *c, void *player, unsigned char *msg, ulong len, ulong *id); // 0x1009caf0
uint LOG_1009cd50(s_NetConn *c, void *id); // 0x1009cd50
uint LOG_1009ce90(s_NetConn *c, void *id, void *player); // 0x1009ce90
uint LOG_1009cf40(s_NetConn *c, void *id); // 0x1009cf40
uint LOG_1009cfd0(s_NetConn *c, int notify); // 0x1009cfd0
int LOG_1009e270(int type, void *to, void *data, int len, int a); // 0x1009e270
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_101309e0(s_NetMutex *m); // 0x101309e0
ulong LOG_10130a00(HANDLE h, ulong t); // 0x10130a00
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
ulong LOG_10130d40(); // 0x10130d40
ulong LOG_10130f20(s_NetHash *h, int all, int wait); // 0x10130f20

#define BES_FREE(x) if (x) { HeapFree(g_110cb9f0, 0, x); x = 0; }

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

static inline uint NET_ClearHosts(s_NetConn *c)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetHost *p = c->m_hosts;
        while (p) {
            s_NetHost *next = p->m_next;
            if (p)
                HeapFree(g_110cb9f0, 0, p);
            p = next;
        }
        c->m_hosts = 0;
        c->m_numHosts = 0;
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

static inline ulong NET_NewClientId(s_NetConn *c)
{
    if (!c->m_isServer)
        return 0;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r))
        return 0;
    s_NetClient *q;
    do {
        c->m_60++;
        if (c->m_60 > 0x7ff)
            c->m_60 = 5;
        for (q = c->m_clients; q; q = q->m_next)
            if ((ulong)q->m_id == c->m_60)
                break;
    } while (q);
    LOG_101309a0(c->m_mutex);
    return c->m_60;
}

// FUNCTION: LOGS 0x1009c0f0
uint LOG_1009c0f0(s_NetConn *c, t_NetGameInit *i)
{
    uint r = NET_ClearHosts(c);
    if (!NET_OK(r))
        return r;
    void *x;
    switch (c->m_type) {
    default:
        r = 0x101;
        break;
    case 4:
        ((f_CreateGame)LOG_10094e20)(c->m_provider, i, &x);
        r = LOG_10098330(c->m_provider);
        if (!NET_OK(r))
            LOG_100957b0(c->m_provider);
        break;
    case 3:
        r = ((f_CreateGame)LOG_10094e20)(c->m_provider, i, &x);
        break;
    case 5:
        goto ok;
    }
    if (!NET_OK(r))
        return r;
ok:
    r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        c->m_isServer = 1;
        c->m_time = LOG_10130d40();
        c->m_18 = 1;
        c->m_maxClients = i->m_maxClients;
        if (c->m_1c) {
            c->m_numGroups = i->m_numGroups;
            c->m_groupMax = (uint *)HeapAlloc(g_110cb9f0, 0, i->m_numGroups * 4);
            LOG_1012ef80(c->m_groupMax, i->m_groups, i->m_numGroups * 4);
            c->m_groupCount = (uint *)HeapAlloc(g_110cb9f0, 0, i->m_numGroups * 4);
            LOG_10130670(c->m_groupCount, i->m_numGroups * 4);
        }
        if (i->m_password && *i->m_password)
            c->m_flags |= 4;
        r = LOG_101309a0(c->m_mutex);
        if (NET_OK(r))
            return r;
    }
    switch (c->m_type) {
    case 4:
        LOG_100957b0(c->m_provider);
        return r;
    case 3:
        LOG_100957b0(c->m_provider);
        break;
    }
    return r;
}

static __forceinline int NET_HasClient2(s_NetConn *c, ulong id)
{
    for (s_NetClient *q = c->m_clients; q; q = q->m_next)
        if ((ulong)q->m_id == id)
            return 1;
    return 0;
}

static __forceinline ulong NET_NewClientId2(s_NetConn *c)
{
    if (!c->m_isServer)
        return 0;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r))
        return 0;
    do {
        c->m_60++;
        if (c->m_60 > 0x7ff)
            c->m_60 = 5;
    } while (NET_HasClient2(c, c->m_60));
    LOG_101309a0(c->m_mutex);
    return c->m_60;
}

// FUNCTION: LOGS 0x1009caf0
uint LOG_1009caf0(s_NetConn *c, void *player, unsigned char *msg, ulong len, ulong *id)
{
    if ((uint)(c->m_numClients + 1) > c->m_maxClients)
        return 0x118;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r))
        return r;
    uint group = msg[7];
    if (group >= c->m_numGroups) {
        LOG_101309a0(c->m_mutex);
        return 5;
    }
    if (c->m_groupCount[group] >= c->m_groupMax[group]) {
        LOG_101309a0(c->m_mutex);
        return 0x118;
    }
    s_NetClient *p = (s_NetClient *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetClient));
    if (!p) {
        LOG_101309a0(c->m_mutex);
        return 6;
    }
    p->m_size = sizeof(s_NetClient);
    p->m_player = player;
    ulong n = NET_NewClientId2(c);
    p->m_id = (void *)n;
    p->m_group = msg[7];
    p->m_14 = msg[6] & ~2;
    p->m_next = c->m_clients;
    c->m_numClients++;
    c->m_clients = p;
    c->m_groupCount[msg[7]]++;
    r = LOG_101309a0(c->m_mutex);
    if (!NET_OK(r))
        return r;
    if (msg[6] & 2)
        len -= 8;
    else
        len = 0;
    ulong size = len + 0x14;
    int *buf = (int *)HeapAlloc(g_110cb9f0, 0, size);
    LOG_10130670(buf, 0x14);
    buf[2] = n;
    buf[3] = (int)player;
    buf[1] = 3;
    buf[0] = 0x14;
    buf[4] = msg[6];
    if (len)
        LOG_1012ef80(buf + 5, msg + 8, len);
    s_NetMsg m;
    m.m_data = buf;
    m.m_len = size;
    m.m_id = (void *)4;
    m.m_player = c->m_provider;
    r = LOG_1009ba80(c, &m);
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    *id = n;
    return r;
}

// STUB: LOGS 0x1009d1e0 register allocation and local layout
ulong __stdcall LOG_1009d1e0(void *arg)
{
    s_NetJoin *p = (s_NetJoin *)arg;
    ulong id = p->m_id;
    s_NetProvider *provider = p->m_provider;
    s_NetConn *c;
    uint r = NET_GetConn(provider, &c);
    if (!NET_OK(r)) {
        if (p)
            HeapFree(g_110cb9f0, 0, p);
        return r;
    }
    s_NetJoinDone done;
    s_NetMsg m;
    done.m_size = 0x10;
    done.m_handle = p->m_handle;
    done.m_data = 0;
    done.m_type = 9;
    m.m_data = &done;
    m.m_len = sizeof(done);
    m.m_id = (void *)4;
    m.m_player = (void *)4;
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    NET_Log(3, "NET_WaitForConnectResponseThread: Joining player - waiting for connection response");
    r = LOG_10130a00((HANDLE)id, 0x1b58);
    s_NetReply data;
    if (!NET_OK(r)) {
        NET_Log(3, "NET_WaitForConnectResponseThread: connection timeout");
    } else {
        int size = sizeof(data);
        r = LOG_10099280(id, &data, &size);
        if (!r) {
            ulong v;
            if (NET_OK(data.m_result)) {
                v = data.m_id >> 4;
                uint r2 = LOG_1009ce90(c, (void *)v, 0);
                if (!NET_OK(r2)) {
                    NET_Log(3, "NET_WaitForConnectResponseThread: NET_ClientPlayerAdd failed");
                    data.m_result = r2;
                }
            } else
                v = size;
            LOG_10099360((s_NetMutex *)id);
            done.m_data = v;
            done.m_result = data.m_result;
            r = LOG_1009ba80(c, &m);
            if (!NET_OK(r)) {
                NET_Release(c->m_provider);
                return r;
            }
            if (NET_OK(data.m_result))
                NET_Log(3, "NET_WaitForConnectResponseThread: join completed");
            else
                NET_Log(1, "!NET_WaitForConnectResponseThread: host refused this request");
            return NET_Release(c->m_provider);
        }
        NET_Log(1, "!NET_WaitForConnectResponseThread: error while reading ITDT");
    }
    done.m_result = r;
    LOG_1009ba80(c, &m);
    LOG_10099360((s_NetMutex *)id);
    NET_Release(c->m_provider);
    return r;
}

// STUB: LOGS 0x1009d680 register allocation and stack slots
uint LOG_1009d680(s_NetConn *c, void **players, ulong n, ulong flags, void *data, ulong len)
{
    if (!n)
        return 5;
    unsigned char *buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, len + n * 2 + 6);
    if (!buf)
        return 6;
    uint r;
    if (*players != (void *)1 && *players != (void *)2) {
        ulong *grp = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
        if (!grp) {
            HeapFree(g_110cb9f0, 0, buf);
            return 6;
        }
        ulong i;
        for (i = 0; i < n; i++)
            grp[i] = 0;
        r = LOG_10130970(c->m_mutex, -1);
        if (!NET_OK(r)) {
            HeapFree(g_110cb9f0, 0, buf);
            if (grp)
                HeapFree(g_110cb9f0, 0, grp);
            return r;
        }
        for (s_NetClient *p = c->m_clients; p; p = p->m_next)
            for (i = 0; i < n; i++)
                if (players[i] == p->m_id) {
                    grp[i] = (ulong)p->m_player;
                    break;
                }
        r = LOG_101309a0(c->m_mutex);
        ulong done = 0;
        ulong last = 0xffffffff;
        while (done < n) {
            ulong cnt = 0;
            ulong best = 0;
            void *who;
            ulong k;
            for (k = 0; k < n; k++) {
                if (grp[k] < last) {
                    if (grp[k] > best) {
                        cnt = 1;
                        best = grp[k];
                        who = players[k];
                    } else
                        cnt++;
                }
            }
            if (cnt == 1) {
                *(unsigned short *)buf = (unsigned short)(((ulong)who << 4) + 7);
                LOG_1012ef80(buf + 2, data, len);
                r = LOG_1009c950(c, (void *)best, flags, buf, len + 2, 0);
            } else {
                unsigned short *w = (unsigned short *)(buf + 2);
                for (k = 0; k < n; k++)
                    if (grp[k] == best)
                        *w++ = (unsigned short)(ulong)players[k];
                *(unsigned short *)buf = (unsigned short)((cnt << 4) + 8);
                LOG_1012ef80(data, buf + cnt * 2 + 2, len); // sic: source and destination swapped
                r = LOG_1009c950(c, (void *)best, flags, buf, len + cnt * 2 + 2, 0);
            }
            done += cnt;
            last = best;
        }
        HeapFree(g_110cb9f0, 0, buf);
        if (grp)
            HeapFree(g_110cb9f0, 0, grp);
        return r;
    }
    void **list;
    ulong count;
    r = LOG_1009bd60(c, &list, &count);
    if (!NET_OK(r) || !count) {
        HeapFree(g_110cb9f0, 0, buf);
        return r;
    }
    if (*players == (void *)1) {
        buf[0] = 9;
        LOG_1012ef80(buf + 1, data, len);
    } else {
        buf[0] = 0xc;
        LOG_1012ef80(buf + 1, data, len);
    }
    for (ulong i = 0; i < count; i++)
        r = LOG_1009c950(c, list[i], flags, buf, len + 1, 0);
    BES_FREE(list);
    HeapFree(g_110cb9f0, 0, buf);
    return r;
}

// FUNCTION: LOGS 0x1009da00
uint LOG_1009da00(s_NetHandle *p)
{
    s_NetConn *c = p->m_conn;
    s_NetEvent *ev = c->m_closed;
    NET_Trace("NET_CloseRealConnection(0x%04d)", p->m_id);
    void **list;
    ulong n;
    uint r;
    if (c->m_1c) {
        if (c->m_isServer) {
            r = LOG_1009bfc0(c, (void *)1, &list, &n);
            if (NET_OK(r) && n) {
                for (ulong i = 0; i < n; i++)
                    LOG_1009cd50(c, list[i]);
                BES_FREE(list);
            }
        } else {
            r = LOG_1009bef0(c, &list, &n);
            if (NET_OK(r) && n) {
                for (ulong i = 0; i < n; i++)
                    LOG_1009cf40(c, list[i]);
                BES_FREE(list);
            }
        }
    }
    if (c->m_18) {
        NET_Trace("NET_CloseRealConnection(0x%04d) - NET_iCloseGame()", p->m_id);
        LOG_1009cfd0(c, 0);
    }
    switch (c->m_type) {
    case 5: {
        s_NetLocalJoin m;
        LOG_10130670(&m, sizeof(m));
        m.m_8 = c->m_provider;
        m.m_size = sizeof(m);
        m.m_4 = 4;
        m.m_10 = 1;
        LOG_1009e270(6, c->m_server, &m, sizeof(m), 0);
        break;
    }
    case 4:
        NET_Trace("NET_CloseRealConnection(0x%04d) - NET_DP8_CloseConnection()", p->m_id);
        NET_DP8_CloseConnection(c->m_provider);
        NET_Trace("NET_CloseRealConnection(0x%04d) - SPY_CloseConnection()", p->m_id);
        LOG_10098d00(c->m_provider);
        break;
    case 3:
        NET_Trace("NET_CloseRealConnection(0x%04d) - NET_DP8_CloseConnection()", p->m_id);
        NET_DP8_CloseConnection(c->m_provider);
        break;
    }
    NET_Trace("NET_CloseRealConnection(0x%04d) - clearing allocated variables", p->m_id);
    NET_ClearHosts(c);
    LOG_1009ba00(c);
    LOG_10130f20(c->m_hash, 1, 0);
    BES_FREE(c->m_name);
    if (c->m_extra) {
        BES_FREE(c->m_extra->m_8);
        BES_FREE(c->m_extra);
    }
    void *id = p->m_id;
    LOG_101309e0(c->m_mutex);
    if (c)
        HeapFree(g_110cb9f0, 0, c);
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    if (ev)
        LOG_10130a40((HANDLE)ev, 1);
    NET_Trace("NET_CloseRealConnection(0x%04d) #1", id);
    return 0;
}

// STUB: LOGS 0x1009dd10 register allocation
uint LOG_1009dd10(s_NetConn *c, s_NetRecv *d)
{
    ulong len = (ulong)d->m_c;
    if (len < 2)
        return 0x117;
    unsigned char *msg = (unsigned char *)d->m_8;
    uint w = *(unsigned short *)msg;
    ulong id = w >> 4;
    switch (w & 0xf) {
    case 1: {
        NET_Log(3, "NET_TranslateHostMessages: NET_IMSG_JOINREQUEST on 0x%x connection", c->m_provider);
        ulong newId;
        uint r = LOG_1009caf0(c, (void *)d->m_4, msg, (ulong)d->m_c, &newId);
        if (!NET_OK(r)) {
            NET_Log(1, "!NET_TranslateHostMessages: NET_iHostPlayerAdd failed", c->m_provider);
            newId = 0;
        }
        s_NetReply reply;
        reply.m_id = (unsigned short)((newId << 4) + 2);
        reply.m_2 = *(ulong *)(msg + 2);
        reply.m_flags = msg[6];
        reply.m_result = r;
        return LOG_1009c950(c, (void *)d->m_4, 0x1001, &reply, sizeof(reply), 2);
    }
    case 4:
        return LOG_1009cd50(c, (void *)id);
    case 6: {
        s_NetMsg m;
        m.m_id = (void *)id;
        m.m_data = msg + 2;
        m.m_len = len - 2;
        m.m_player = (void *)3;
        return LOG_1009ba80(c, &m);
    }
    case 10: {
        NET_Log(3, "NET_TranslateHostMessages: NET_IMSG_EXISTREQUEST on 0x%x connection", c->m_provider);
        int answer = 0xb;
        return LOG_1009c950(c, (void *)d->m_4, 0, &answer, 2, 0);
    }
    case 11:
        NET_Log(3, "NET_TranslateHostMessages: NET_IMSG_EXISTANSWER on 0x%x connection", c->m_provider);
        return (uint)c;
    default:
        NET_Log(3, "NET_TranslateHostMessages: unexpected type of message found!");
        return 0;
    }
}

// STUB: LOGS 0x1009dee0 register allocation and local layout
uint LOG_1009dee0(s_NetConn *c, s_NetRecv *d)
{
    ulong len = (ulong)d->m_c;
    if (len < 1)
        return 0x117;
    unsigned char *msg = (unsigned char *)d->m_8;
    uint w;
    if (len < 2)
        w = *msg;
    else
        w = *(unsigned short *)msg;
    switch (w & 0xf) {
    case 2: {
        NET_Log(3, "NET_TranslateClientMessages: CONNECTRESPONSE is here");
        s_NetReply *reply = (s_NetReply *)d->m_8;
        if (reply->m_flags & 1) {
            s_NetJoinDone done;
            s_NetMsg m;
            done.m_handle = reply->m_2;
            m.m_data = &done;
            m.m_len = sizeof(done);
            m.m_id = (void *)4;
            m.m_player = (void *)4;
            ulong v = 0;
            done.m_size = 0x10;
            done.m_data = 0;
            done.m_type = 9;
            if (NET_OK(reply->m_result)) {
                v = reply->m_id >> 4;
                uint r = LOG_1009ce90(c, (void *)v, 0);
                if (!NET_OK(r)) {
                    NET_Log(3, "NET_TranslateClientMessages: NET_ClientPlayerAdd failed");
                    reply->m_result = r;
                }
            }
            done.m_data = v;
            done.m_result = reply->m_result;
            return LOG_1009ba80(c, &m);
        }
        return LOG_100991b0(reply->m_2, reply, sizeof(s_NetReply));
    }
    case 4: {
        ulong id = w >> 4;
        uint r = LOG_10130970(c->m_mutex, -1);
        if (r)
            return r;
        s_NetPlayerGone gone;
        s_NetMsg m;
        m.m_id = (void *)4;
        gone.m_type = 4;
        gone.m_size = sizeof(gone);
        gone.m_id = (void *)id;
        m.m_data = &gone;
        m.m_len = sizeof(gone);
        for (s_NetClient *p = c->m_clients; p; p = p->m_next) {
            m.m_player = p->m_id;
            if ((ulong)p->m_id == id) {
                LOG_1009ba80(c, &m);
                LOG_1009cf40(c, (void *)id);
                break;
            }
        }
        return LOG_101309a0(c->m_mutex);
    }
    case 9: {
        uint r = LOG_10130970(c->m_mutex, -1);
        if (!NET_OK(r))
            return r;
        s_NetMsg m;
        m.m_data = d->m_8 + 1;
        m.m_len = (ulong)d->m_c - 1;
        m.m_id = (void *)3;
        for (s_NetClient *p = c->m_clients; p; p = p->m_next) {
            m.m_player = p->m_id;
            LOG_1009ba80(c, &m);
        }
        return LOG_101309a0(c->m_mutex);
    }
    case 12: {
        s_NetMsg m;
        m.m_data = msg + 1;
        m.m_len = len - 1;
        m.m_id = (void *)3;
        m.m_player = (void *)2;
        return LOG_1009ba80(c, &m);
    }
    case 7: {
        s_NetMsg m;
        m.m_player = (void *)(w >> 4);
        m.m_data = msg + 2;
        m.m_len = len - 2;
        m.m_id = (void *)3;
        return LOG_1009ba80(c, &m);
    }
    case 8: {
        ulong n = w >> 4;
        ulong head = n * 2 + 2;
        s_NetMsg m;
        m.m_data = msg + head;
        m.m_len = len - head;
        m.m_id = (void *)3;
        uint r = (uint)c;
        if (n > 0) {
            unsigned short *q = (unsigned short *)(msg + 2);
            do {
                m.m_player = (void *)*q;
                r = LOG_1009ba80(c, &m);
                q++;
            } while (--n);
        }
        return r;
    }
    case 10: {
        NET_Log(3, "NET_TranslateClientMessages: NET_IMSG_EXISTREQUEST on 0x%x connection", c->m_provider);
        int answer = 0xb;
        return LOG_1009c950(c, (void *)3, 0, &answer, 2, 0);
    }
    case 11:
        NET_Log(3, "NET_TranslateClientMessages: NET_IMSG_EXISTANSWER on 0x%x connection", c->m_provider);
        return (uint)c;
    default:
        NET_Log(3, "NET_TranslateClientMessages: unexpected type of message found!");
        return 0;
    }
}
