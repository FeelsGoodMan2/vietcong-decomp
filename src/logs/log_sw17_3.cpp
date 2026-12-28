// logs.dll: internals of the "NetSupport" library: connection handles, client/host/message lists, sending.
#include <windows.h>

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
    int m_60;                   // +0x60
    int m_64;                   // +0x64
    s_NetHost *m_hosts;         // +0x68
    int m_numHosts;             // +0x6c
    int _70[2];
    int *m_groupCount;          // +0x78
    int *m_groupMax;            // +0x7c
    int m_80;                   // +0x80
    void *m_server;             // +0x84
    s_NetHash *m_hash;          // +0x88
    int _8c[2];
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

struct s_NetEventNode {
    s_NetEventNode *m_next;     // +0x00
    s_NetEvent *m_event;        // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
};

struct t_NetGameInit { int _00[2]; char *m_name; };
struct s_NetLocalMsg { int m_size; void *m_to; void *m_data; ulong m_len; };
struct s_NetLocalJoin { int m_size; int m_4; s_NetProvider *m_8; s_NetProvider *m_c; int m_10; };
struct s_NetPlayerGone { int m_size; int m_type; void *m_id; int m_c; int m_10; };
struct s_NetJoin { int m_size; ulong m_id; ulong m_handle; s_NetProvider *m_provider; };

#pragma pack(push, 1)
struct s_NetJoinHeader { short m_type; ulong m_id; unsigned char m_flags; unsigned char m_n; };
#pragma pack(pop)

struct s_NspPlayer { ulong m_id; int _04[10]; unsigned char m_flags; char _2d[3]; };
struct s_NSP_InputLevel;

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;
extern HANDLE g_110cb9f0;
extern int g_10efcdf8;
extern s_NetMutex *g_10efcdfc;
extern int g_10efce00;
extern s_NetMutex *g_10efce04;
extern int g_10efce08;
extern int g_10efce0c;
extern s_NetEventNode *g_10efce10;
extern s_NetMutex *g_10efce14;
extern ulong g_10efce18;
extern s_NetMutex *g_10efce1c;
extern s_NspPlayer *g_10efce44;
extern struct s_NSP_ServerInit g_10efce58;
#define g_10efce68 (*(ulong *)((char *)&g_10efce58 + 0x10))
extern struct s_NspClient g_10efce88;
#define g_10efce94 (*(int *)((char *)&g_10efce88 + 0xc))
#define g_10efce98 (*(int *)((char *)&g_10efce88 + 0x10))
extern int g_10efcee0;
extern int g_10efcee4;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
void LOG_101307d0_v(char *d, char *fmt, void *args); // 0x101307d0
int LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
uint LOG_10130970(s_NetMutex *m, int t); // 0x10130970
uint LOG_101309a0(s_NetMutex *m); // 0x101309a0
s_NetMutex *LOG_101309c0(int a); // 0x101309c0
void LOG_101309e0(s_NetMutex *m); // 0x101309e0
s_NetEvent *LOG_10130a80(int a); // 0x10130a80
void LOG_10130a90(s_NetEvent *e); // 0x10130a90
ulong LOG_10130d40(); // 0x10130d40
s_NetHash *LOG_10130f00(void *f, int a); // 0x10130f00
void LOG_10130f20(s_NetHash *h, int a, int b); // 0x10130f20
uint LOG_10130f40(int id, char *name); // 0x10130f40
void LOG_10130f40_d(int id); // 0x10130f40
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
void LOG_10130670(void *p, int n); // 0x10130670
void LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
int LOG_10110c30(unsigned long id, struct s_SNDwaiting *w); // 0x10110c30
uint LOG_10092a40(void *c, int a); // 0x10092a40
uint LOG_10094440(s_NetProvider *p); // 0x10094440
uint LOG_100947b0(s_NetProvider *p); // 0x100947b0
uint LOG_100948f0(s_NetProvider *p, void *player, void *data, ulong len, ulong flags, int a); // 0x100948f0
uint LOG_10095260(s_NetProvider *p, void *a, t_NetGameInit *g); // 0x10095260
uint LOG_100957b0(s_NetProvider *p); // 0x100957b0
uint LOG_10098530(s_NetProvider *p); // 0x10098530
uint LOG_10098860(s_NetProvider *p); // 0x10098860
uint LOG_10098650(s_NetProvider *p); // 0x10098650
uint LOG_10097770(void ***list, ulong *n); // 0x10097770
uint LOG_10098d00(void *h); // 0x10098d00
void LOG_10099360(ulong id); // 0x10099360
ulong LOG_10099840(void *w, ulong a, ulong b, ulong c, ulong d, ulong e, s_NSP_InputLevel *l); // 0x10099840
ulong __stdcall LOG_1009d1e0(void *p); // 0x1009d1e0
int LOG_1009e270(int type, void *to, void *data, int len, int a); // 0x1009e270
void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
uint NET_GetAllConnectionHandles(void ***list, ulong *n); // 0x1009be20
ulong LOG_100990d0(); // 0x100990d0
ulong LOG_10099100(); // 0x10099100
uint LOG_1009bef0(s_NetConn *c, void ***list, ulong *n); // 0x1009bef0
uint LOG_1009bd60(s_NetConn *c, void ***list, ulong *n); // 0x1009bd60
uint LOG_1009ba00(s_NetConn *c); // 0x1009ba00
uint LOG_1009ba80(s_NetConn *c, s_NetMsg *m); // 0x1009ba80
uint LOG_1009c2f0(s_NetConn *c, void *a, t_NetGameInit *g); // 0x1009c2f0
uint LOG_1009c950(s_NetConn *c, void *player, ulong flags, void *data, ulong len, int a); // 0x1009c950
uint LOG_1009cf40(s_NetConn *c, void *player); // 0x1009cf40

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

// FUNCTION: LOGS 0x100961f0
uint NET_DP8_CloseConnection(void *c)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_CloseConnection(0x%04d)", c);
    uint r = LOG_10092a40(c, 0);
    NET_Trace("NET_DP8_CloseConnection(0x%04d) #1", c);
    return r;
}

// FUNCTION: LOGS 0x10096230
uint NET_DP8_Init()
{
    if (g_10efce00)
        return 1;
    g_10efcdfc = LOG_101309c0(0);
    if (!g_10efcdfc)
        return 8;
    uint r = LOG_10130f40(0x1530ce8, "DP8");
    if (!NET_OK(r)) {
        LOG_101309e0(g_10efcdfc);
        return 4;
    }
    g_10efcdf8 = 0;
    g_10efce00 = 1;
    return 0;
}

// FUNCTION: LOGS 0x10098e60
uint LOG_10098e60()
{
    if (g_10efce0c)
        return 1;
    g_10efce04 = LOG_101309c0(0);
    if (!g_10efce04)
        return 8;
    g_10efce08 = 0;
    g_10efce0c = 1;
    LOG_10130f40(0x1530ce3, "GameSpy");
    return 0;
}

// FUNCTION: LOGS 0x10098ec0
uint LOG_10098ec0()
{
    void **list;
    ulong n;
    if (!g_10efce0c)
        return 9;
    uint r = LOG_10097770(&list, &n);
    if (NET_OK(r) && n) {
        for (ulong i = 0; i < n; i++)
            LOG_10098d00(list[i]);
        if (list) {
            HeapFree(g_110cb9f0, 0, list);
            list = 0;
        }
    }
    g_10efce0c = 0;
    LOG_101309e0(g_10efce04);
    LOG_10130f40_d(0x1530ce3);
    return 0;
}

// FUNCTION: LOGS 0x10099410
uint LOG_10099410()
{
    g_10efce14 = LOG_101309c0(0);
    if (!g_10efce14)
        return 4;
    g_10efce1c = LOG_101309c0(0);
    if (!g_10efce1c) {
        LOG_101309e0(g_10efce14);
        return 4;
    }
    g_10efce18 = 5;
    LOG_10130f40(0x1530ce9, "NetGlobal");
    return 0;
}

// FUNCTION: LOGS 0x10099470
void LOG_10099470()
{
    LOG_101309e0(g_10efce14);
    LOG_101309e0(g_10efce1c);
}

// FUNCTION: LOGS 0x100990d0
ulong LOG_100990d0()
{
    LOG_10130970(g_10efce14, -1);
    ulong id = g_10efce18++;
    LOG_101309a0(g_10efce14);
    return id;
}

// FUNCTION: LOGS 0x10099100
ulong LOG_10099100()
{
    s_NetEventNode *p = (s_NetEventNode *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetEventNode));
    if (!p)
        return 0;
    LOG_10130640(p, 1, sizeof(s_NetEventNode), 0);
    p->m_c = 0;
    p->m_8 = 0;
    s_NetEvent *e = LOG_10130a80(0);
    p->m_event = e;
    if (!e)
        goto fail;
    if (LOG_10130970(g_10efce1c, -1) != 0) {
fail:
        if (p->m_event)
            LOG_10130a90(p->m_event);
        HeapFree(g_110cb9f0, 0, p);
        return 0;
    }
    p->m_next = g_10efce10;
    g_10efce10 = p;
    LOG_101309a0(g_10efce1c);
    return (ulong)e;
}

// FUNCTION: LOGS 0x1009af00
ulong NSP_Server_DoTick()
{
    return g_10efcee0 ? 9 : 0;
}

// FUNCTION: LOGS 0x1009af10
ulong NSP_Server_GetPlayerList(ulong *list, ulong *n)
{
    ulong num = 0;
    if (!g_10efcee0)
        return 9;
    for (ulong i = 0; i < g_10efce68; i++) {
        if (g_10efce44[i].m_flags & 1)
            num++;
    }
    if (!list || *n < num) {
        *n = num;
        return 0xa;
    }
    *n = 0;
    for (ulong j = 0; j < g_10efce68; j++) {
        if (g_10efce44[j].m_flags & 1) {
            list[*n] = g_10efce44[j].m_id;
            (*n)++;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1009b700
ulong NSP_Client_RecordVoice(int on)
{
    if (!g_10efcee4)
        return 9;
    if (on)
        g_10efce94 = 1;
    g_10efce98 = on == 0;
    return 0;
}

// FUNCTION: LOGS 0x1009b740
int NSP_Client_TestInputLevel(void *w, ulong a, ulong b, ulong c, ulong d, ulong e, s_NSP_InputLevel *l)
{
    return LOG_10099840(w, a, b, c, d, e, l);
}

// FUNCTION: LOGS 0x1009b770
void NET_Log(int lvl, char *fmt, ...)
{
    char buf[0x200];
    LOG_101307d0_v(buf, fmt, &fmt + 1);
    LG(lvl, buf);
}

// FUNCTION: LOGS 0x1009b880
uint LOG_1009b880(s_NetConn *c, s_NetHost *h)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetHost *p;
        for (p = c->m_hosts; p; p = p->m_next) {
            if (p->m_id == h->m_id) {
                r = LOG_101309a0(c->m_mutex);
                if (!NET_OK(r))
                    return r;
                return 1;
            }
        }
        p = (s_NetHost *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetHost));
        if (!p) {
            r = LOG_101309a0(c->m_mutex);
            if (!NET_OK(r))
                return r;
            return 6;
        }
        LOG_10130640(p, 1, sizeof(s_NetHost), 0);
        p->m_size = sizeof(s_NetHost);
        p->m_id = h->m_id;
        p->m_time = LOG_10130d40();
        p->m_next = c->m_hosts;
        c->m_hosts = p;
        c->m_numHosts++;
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

// FUNCTION: LOGS 0x1009b970
uint LOG_1009b970(s_NetConn *c, void *id)
{
    s_NetHost *prev = 0;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetHost *p = c->m_hosts;
        while (p) {
            if (p->m_id == id) {
                if (prev)
                    prev->m_next = p->m_next;
                else
                    c->m_hosts = p->m_next;
                c->m_numHosts--;
                if (p)
                    HeapFree(g_110cb9f0, 0, p);
                return LOG_101309a0(c->m_mutex);
            }
            prev = p;
            p = p->m_next;
        }
        LOG_101309a0(c->m_mutex);
        return 3;
    }
    return r;
}

// FUNCTION: LOGS 0x1009ba00
uint LOG_1009ba00(s_NetConn *c)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetMsg *p = c->m_msgFirst;
        while (p) {
            s_NetMsg *next = p->m_next;
            if (p->m_data) {
                HeapFree(g_110cb9f0, 0, p->m_data);
                p->m_data = 0;
            }
            if (p)
                HeapFree(g_110cb9f0, 0, p);
            p = next;
        }
        c->m_msgFirst = 0;
        c->m_msgLast = 0;
        c->m_numHosts = 0;
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

// FUNCTION: LOGS 0x1009ba80
uint LOG_1009ba80(s_NetConn *c, s_NetMsg *m)
{
    s_NetMsg *p = (s_NetMsg *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetMsg));
    if (!p)
        return 6;
    p->m_data = HeapAlloc(g_110cb9f0, 0, m->m_len);
    if (!p->m_data) {
        HeapFree(g_110cb9f0, 0, p);
        return 6;
    }
    uint r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        if (p->m_data) {
            HeapFree(g_110cb9f0, 0, p->m_data);
            p->m_data = 0;
        }
        HeapFree(g_110cb9f0, 0, p);
        return r;
    }
    LOG_1012ef80(p->m_data, m->m_data, m->m_len);
    p->m_size = sizeof(s_NetMsg);
    p->m_next = 0;
    p->m_id = m->m_id;
    p->m_player = m->m_player;
    p->m_len = m->m_len;
    if (c->m_msgLast)
        c->m_msgLast->m_next = p;
    c->m_msgLast = p;
    if (!c->m_msgFirst)
        c->m_msgFirst = p;
    return LOG_101309a0(c->m_mutex);
}

// FUNCTION: LOGS 0x1009bb90
uint LOG_1009bb90(s_NetConn *init)
{
    char name[20];
    uint r;
    s_NetHandle *h = 0;
    s_NetConn *c = (s_NetConn *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetConn));
    if (!c)
        return 6;
    s_NetHash *hash = LOG_10130f00(LOG_10110c30, 1);
    if (!hash) {
        HeapFree(g_110cb9f0, 0, c);
        return 6;
    }
    LOG_10130640(c, 1, sizeof(s_NetConn), 0);
    c->m_size = sizeof(s_NetConn);
    c->m_callback = init->m_callback;
    c->m_64 = 0xc;
    c->m_user = init->m_user;
    c->m_18 = 0;
    c->m_provider = init->m_provider;
    c->m_34 = 0x10;
    c->m_type = init->m_type;
    c->m_1c = init->m_1c;
    c->m_20 = init->m_20;
    c->m_server = 0;
    c->m_60 = 0x105;
    c->m_hash = hash;
    LOG_101307d0(name, "connection 0x%x", c->m_provider);
    c->m_mutex = LOG_101309c0(0);
    if (!c->m_mutex) {
        r = 8;
        goto fail;
    }
    h = (s_NetHandle *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetHandle));
    if (!h) {
        r = 6;
        goto fail;
    }
    LOG_10130640(h, 1, sizeof(s_NetHandle), 0);
    h->m_size = sizeof(s_NetHandle);
    h->m_conn = c;
    h->m_refs = 1;
    h->m_id = init->m_provider;
    r = LOG_10130970(g_10efcef4, -1);
    if (!NET_OK(r)) {
fail:
        if (c->m_mutex)
            LOG_101309e0(c->m_mutex);
        HeapFree(g_110cb9f0, 0, c);
        if (h)
            HeapFree(g_110cb9f0, 0, h);
        LOG_10130f20(hash, 1, 0);
        return r;
    }
    h->m_next = g_10efcef0;
    g_10efcef0 = h;
    return LOG_101309a0(g_10efcef4);
}

// FUNCTION: LOGS 0x1009bd60
uint LOG_1009bd60(s_NetConn *c, void ***list, ulong *n)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        if (c->m_numHosts) {
            void **a = (void **)HeapAlloc(g_110cb9f0, 0, c->m_numHosts * 4);
            if (!a) {
                LOG_101309a0(c->m_mutex);
                return 6;
            }
            ulong i = 0;
            for (s_NetHost *p = c->m_hosts; p; p = p->m_next)
                a[i++] = p->m_id;
            *list = a;
            *n = i;
        } else {
            *list = 0;
            *n = 0;
        }
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

// FUNCTION: LOGS 0x1009be20
uint NET_GetAllConnectionHandles(void ***list, ulong *n)
{
    uint r = LOG_10130970(g_10efcef4, -1);
    if (NET_OK(r)) {
        ulong num = 0;
        s_NetHandle *p;
        for (p = g_10efcef0; p; p = p->m_next)
            num++;
        if (!num) {
            *list = 0;
            *n = 0;
            return LOG_101309a0(g_10efcef4);
        }
        void **a = (void **)HeapAlloc(g_110cb9f0, 0, num * 4);
        if (!a) {
            LOG_101309a0(g_10efcef4);
            return 6;
        }
        ulong i = 0;
        for (p = g_10efcef0; p; p = p->m_next)
            a[i++] = p->m_id;
        *list = a;
        *n = i;
        r = LOG_101309a0(g_10efcef4);
    }
    return r;
}

// FUNCTION: LOGS 0x1009bef0
uint LOG_1009bef0(s_NetConn *c, void ***list, ulong *n)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        if (!c->m_1c)
            return 7;
        if (c->m_numClients) {
            void **a = (void **)HeapAlloc(g_110cb9f0, 0, c->m_numClients * 4 + 2);
            if (!a) {
                LOG_101309a0(c->m_mutex);
                return 6;
            }
            ulong i = 0;
            for (s_NetClient *p = c->m_clients; p; p = p->m_next)
                a[i++] = p->m_id;
            *list = a;
            *n = i;
        } else {
            *list = 0;
            *n = 0;
        }
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

// FUNCTION: LOGS 0x1009bfc0
uint LOG_1009bfc0(s_NetConn *c, void *player, void ***list, ulong *n)
{
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        if (!c->m_1c) {
            LOG_101309a0(c->m_mutex);
            return 7;
        }
        if (c->m_numClients) {
            ulong num = 0;
            s_NetClient *p;
            for (p = c->m_clients; p; p = p->m_next) {
                if (player == (void *)1 || p->m_player == player)
                    num++;
            }
            if (num) {
                void **a = (void **)HeapAlloc(g_110cb9f0, 0, num * 4);
                if (!a) {
                    LOG_101309a0(c->m_mutex);
                    return 6;
                }
                ulong i = 0;
                for (p = c->m_clients; p; p = p->m_next) {
                    if (player == (void *)1 || p->m_player == player)
                        a[i++] = p->m_id;
                }
                *list = a;
                *n = i;
            } else {
                *list = 0;
                *n = 0;
            }
        } else {
            *list = 0;
            *n = 0;
        }
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

inline uint NET_StopEnum(s_NetConn *c)
{
    uint r;
    switch (c->m_type) {
    case 4:
        if (c->m_flags & 1)
            r = LOG_100947b0(c->m_provider);
        else
            r = LOG_10098650(c->m_provider);
        break;
    case 3:
        r = LOG_100947b0(c->m_provider);
        break;
    default:
        return 0x101;
    }
    if (NET_OK(r))
        c->m_flags &= ~2;
    return r;
}

inline uint NET_StartEnum(s_NetConn *c)
{
    uint r;
    switch (c->m_type) {
    case 4:
        if (c->m_flags & 1)
            r = LOG_10094440(c->m_provider);
        else
            r = LOG_10098860(c->m_provider);
        break;
    case 3:
        r = LOG_10094440(c->m_provider);
        break;
    default:
        return 0x101;
    }
    return r;
}

// FUNCTION: LOGS 0x1009c2f0
uint LOG_1009c2f0(s_NetConn *c, void *a, t_NetGameInit *g)
{
    uint r;
    switch (c->m_type) {
    case 4:
        if (c->m_flags & 1)
            r = LOG_100947b0(c->m_provider);
        else
            r = LOG_10098650(c->m_provider);
        break;
    case 3:
        r = LOG_100947b0(c->m_provider);
        break;
    default:
        return 0x101;
    }
    if (NET_OK(r))
        c->m_flags &= ~2;
    if (!NET_OK(r))
        return r;
    uint r2;
    switch (c->m_type) {
    case 3:
        r2 = LOG_10095260(c->m_provider, a, g);
        break;
    case 4:
        r2 = LOG_10095260(c->m_provider, a, g);
        break;
    default:
        r2 = 0x101;
    }
    if (!NET_OK(r2)) {
        if (r2 == 0x110)
            NET_Log(1, "!NET_iJoinGame: invalid password");
        return r2;
    }
    r2 = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r2)) {
        c->m_isServer = 0;
        c->m_time = LOG_10130d40();
        c->m_28 = 0;
        c->m_18 = 1;
        r2 = LOG_101309a0(c->m_mutex);
        if (NET_OK(r2))
            return r2;
    }
    if (c->m_type == 3)
        LOG_100957b0(c->m_provider);
    return r2;
}

// FUNCTION: LOGS 0x1009c430
uint LOG_1009c430(s_NetConn *c, t_NetGameInit *g)
{
    if (c->m_18)
        return 1;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r))
        return r;
    c->m_server = 0;
    if (c->m_name) {
        HeapFree(g_110cb9f0, 0, c->m_name);
        c->m_name = 0;
    }
    c->m_name = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(g->m_name) + 1);
    if (!c->m_name) {
        LOG_101309a0(c->m_mutex);
        return 6;
    }
    LOG_101306a0(c->m_name, g->m_name);
    r = LOG_101309a0(c->m_mutex);
    if (!NET_OK(r))
        return r;
    r = NET_StartEnum(c);
    if (!NET_OK(r))
        return r;
    ulong t = LOG_10130d40();
    int timeout = 1;
    while (1) {
        if (LOG_10130d40() - t >= 7000)
            break;
        if (c->m_server) {
            timeout = 0;
            break;
        }
    }
    NET_StopEnum(c);
    if (timeout)
        return 2;
    return LOG_1009c2f0(c, c->m_server, g);
}

// FUNCTION: LOGS 0x1009c5d0
uint LOG_1009c5d0(s_NetConn *c, t_NetGameInit *g)
{
    void **list;
    ulong n;
    if (c->m_18)
        return 1;
    uint r = NET_GetAllConnectionHandles(&list, &n);
    if (!NET_OK(r))
        return r;
    if (n) {
        for (ulong i = 0; i < n; i++) {
            s_NetConn *o;
            r = NET_GetConn(list[i], &o);
            if (NET_OK(r)) {
                if (o->m_type == 5 && o->m_18 && o->m_isServer) {
                    void *h = list[i];
                    if (list) {
                        HeapFree(g_110cb9f0, 0, list);
                        list = 0;
                    }
                    r = NET_Release(h);
                    if (!NET_OK(r))
                        return r;
                    r = LOG_10130970(c->m_mutex, -1);
                    if (!NET_OK(r))
                        return r;
                    s_NetLocalJoin m;
                    LOG_10130670(&m, sizeof(m));
                    m.m_10 = 1;
                    m.m_8 = c->m_provider;
                    m.m_c = c->m_provider;
                    m.m_size = sizeof(m);
                    m.m_4 = 3;
                    LOG_1009e270(6, h, &m, sizeof(m), 0);
                    c->m_server = h;
                    c->m_isServer = 0;
                    c->m_time = LOG_10130d40();
                    c->m_18 = 1;
                    return LOG_101309a0(c->m_mutex);
                }
                NET_Release(list[i]);
            }
        }
        if (list)
            HeapFree(g_110cb9f0, 0, list);
    }
    return 0x114;
}

// FUNCTION: LOGS 0x1009c7e0
uint LOG_1009c7e0(s_NetConn *c, void **id, void **player, void *buf, ulong *len)
{
    s_NetMsg *prev = 0;
    if (!len)
        return 5;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetMsg *m = c->m_msgFirst;
        while (m) {
            if (!player || *player == (void *)1 || *player == m->m_player) {
                if (buf && *len >= m->m_len) {
                    LOG_1012ef80(buf, m->m_data, m->m_len);
                    *len = m->m_len;
                    if (id)
                        *id = m->m_id;
                    if (player)
                        *player = m->m_player;
                    if (prev) {
                        prev->m_next = m->m_next;
                        if (m == c->m_msgLast)
                            c->m_msgLast = prev;
                    } else {
                        c->m_msgFirst = m->m_next;
                        if (m == c->m_msgLast)
                            c->m_msgLast = 0;
                    }
                    if (m->m_data) {
                        HeapFree(g_110cb9f0, 0, m->m_data);
                        m->m_data = 0;
                    }
                    if (m)
                        HeapFree(g_110cb9f0, 0, m);
                    LOG_101309a0(c->m_mutex);
                    return r;
                }
                *len = m->m_len;
                if (id)
                    *id = m->m_id;
                if (player)
                    *player = m->m_player;
                LOG_101309a0(c->m_mutex);
                return 0xa;
            }
            prev = m;
            m = m->m_next;
        }
        LOG_101309a0(c->m_mutex);
        return 0x10b;
    }
    return r;
}

// FUNCTION: LOGS 0x1009c950
uint LOG_1009c950(s_NetConn *c, void *player, ulong flags, void *data, ulong len, int a)
{
    uint r;
    void *one;
    ulong n;
    void **list = 0;
    if (c->m_28)
        return 0x11a;
    if (player == (void *)1) {
        r = LOG_1009bd60(c, &list, &n);
        if (!NET_OK(r))
            return r;
        if (!n)
            return 0x115;
    } else {
        list = &one;
        one = player;
        n = 1;
    }
    for (ulong i = 0; i < n; i++) {
        switch (c->m_type) {
        case 5: {
            void *to;
            void *from;
            if (c->m_isServer) {
                if (player == (void *)3) {
                    r = 7;
                    break;
                }
                to = player;
                from = (void *)3;
            } else {
                to = c->m_server;
                from = c->m_provider;
            }
            s_NetLocalMsg m;
            m.m_size = sizeof(m);
            m.m_data = data;
            m.m_len = len;
            m.m_to = from;
            r = LOG_1009e270(5, to, &m, sizeof(m), 0) ? 0 : 0x115;
            break;
        }
        case 3:
            r = LOG_100948f0(c->m_provider, list[i], data, len, flags, a);
            break;
        case 4:
            r = LOG_100948f0(c->m_provider, list[i], data, len, flags, a);
            break;
        default:
            if (player == (void *)1 && list)
                HeapFree(g_110cb9f0, 0, list);
            return 0x101;
        }
    }
    if (player == (void *)1 && list)
        HeapFree(g_110cb9f0, 0, list);
    return r;
}

// STUB: LOGS 0x1009cd50 scheduling of the message field stores
uint LOG_1009cd50(s_NetConn *c, void *id)
{
    s_NetClient *prev = 0;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetClient *p = c->m_clients;
        while (p) {
            if (p->m_id == id) {
                if (prev)
                    prev->m_next = p->m_next;
                else
                    c->m_clients = p->m_next;
                if (!c->m_numClients || !c->m_groupCount[p->m_group])
                    NET_Log(3, "NET_iHostPlayerRemove: PlayerCount or group is empty");
                c->m_numClients--;
                c->m_groupCount[p->m_group]--;
                s_NetPlayerGone g;
                LOG_10130670(&g, sizeof(g));
                g.m_id = id;
                g.m_type = 4;
                g.m_size = sizeof(g);
                g.m_10 = p->m_14;
                if (p)
                    HeapFree(g_110cb9f0, 0, p);
                r = LOG_101309a0(c->m_mutex);
                if (!NET_OK(r))
                    return r;
                s_NetMsg m;
                m.m_data = &g;
                m.m_len = sizeof(g);
                m.m_id = (void *)4;
                m.m_player = c->m_provider;
                return LOG_1009ba80(c, &m);
            }
            prev = p;
            p = p->m_next;
        }
        LOG_101309a0(c->m_mutex);
        return 3;
    }
    return r;
}

// FUNCTION: LOGS 0x1009ce90
uint LOG_1009ce90(s_NetConn *c, void *id, void *player)
{
    if (!c->m_isServer && c->m_1c) {
        s_NetClient *p = (s_NetClient *)HeapAlloc(g_110cb9f0, 0, 0x10);
        if (!p)
            return 6;
        p->m_size = 0x10;
        p->m_id = id;
        p->m_player = player;
        uint r = LOG_10130970(c->m_mutex, -1);
        if (!NET_OK(r)) {
            HeapFree(g_110cb9f0, 0, p);
            return r;
        }
        p->m_next = c->m_clients;
        c->m_clients = p;
        c->m_numClients++;
        return LOG_101309a0(c->m_mutex);
    }
    return 7;
}

// FUNCTION: LOGS 0x1009cf40
uint LOG_1009cf40(s_NetConn *c, void *id)
{
    s_NetClient *prev = 0;
    uint r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        s_NetClient *p = c->m_clients;
        while (p) {
            if (p->m_id == id) {
                if (prev)
                    prev->m_next = p->m_next;
                else
                    c->m_clients = p->m_next;
                c->m_numClients--;
                if (p)
                    HeapFree(g_110cb9f0, 0, p);
                return LOG_101309a0(c->m_mutex);
            }
            prev = p;
            p = p->m_next;
        }
        LOG_101309a0(c->m_mutex);
        return 3;
    }
    return r;
}

// FUNCTION: LOGS 0x1009cfd0
uint LOG_1009cfd0(s_NetConn *c, int notify)
{
    void **list;
    ulong n;
    uint r;
    if (!c->m_18)
        return 9;
    if (c->m_1c && !c->m_isServer && notify) {
        r = LOG_1009bef0(c, &list, &n);
        if (NET_OK(r) && n) {
            for (ulong i = 0; i < n; i++) {
                void *id = list[i];
                r = LOG_1009cf40(c, id);
                if (NET_OK(r)) {
                    ulong k = ((ulong)id << 4) + 4;
                    LOG_1009c950(c, (void *)3, 1, &k, 2, 0);
                }
            }
            if (list) {
                HeapFree(g_110cb9f0, 0, list);
                list = 0;
            }
        }
    }
    switch (c->m_type) {
    case 4:
        LOG_10098530(c->m_provider);
        r = LOG_100957b0(c->m_provider);
        break;
    case 3:
        r = LOG_100957b0(c->m_provider);
        break;
    case 5:
        r = 0;
        break;
    default:
        return 0x101;
    }
    if (!NET_OK(r))
        return r;
    if (c->m_type != 5) {
        r = LOG_10130970(c->m_mutex, -1);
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
            LOG_101309a0(c->m_mutex);
        }
        LOG_1009ba00(c);
    }
    r = LOG_10130970(c->m_mutex, -1);
    if (NET_OK(r)) {
        c->m_18 = 0;
        c->m_flags &= ~4;
        if (c->m_1c) {
            if (c->m_groupMax) {
                HeapFree(g_110cb9f0, 0, c->m_groupMax);
                c->m_groupMax = 0;
            }
            if (c->m_groupCount) {
                HeapFree(g_110cb9f0, 0, c->m_groupCount);
                c->m_groupCount = 0;
            }
        }
        if (c->m_name) {
            HeapFree(g_110cb9f0, 0, c->m_name);
            c->m_name = 0;
        }
        r = LOG_101309a0(c->m_mutex);
    }
    return r;
}

// FUNCTION: LOGS 0x1009d470
uint LOG_1009d470(s_NetConn *c, ulong *out, ulong num, ulong flags, void *data, ulong len)
{
    s_NetJoinHeader h;
    uint r;
    ulong id;
    h.m_type = 1;
    h.m_flags = (unsigned char)flags & 1;
    h.m_n = (unsigned char)num;
    if (!(!(flags & 1)))
        id = LOG_100990d0();
    else {
        id = LOG_10099100();
        if (!id)
            return 8;
    }
    h.m_id = id;
    ulong n;
    char *buf;
    if (data) {
        h.m_flags |= 2;
        ulong w = len + 8;
        n = w;
        buf = (char *)HeapAlloc(g_110cb9f0, 0, n);
        LOG_1012ef80(buf, &h, 8);
        char *v = buf + 8;
        LOG_1012ef80(v, data, len);
    }
    else {
        n = 8;
        buf = (char *)&h;
    }
    if ((flags & 1)) {
        r = LOG_1009c950(c, (void *)3, 1, buf, n, 0);
        if (buf != (char *)&h && buf)
            HeapFree(g_110cb9f0, 0, buf);
        if (NET_OK(r))
            *out = id;
        return r;
    }
    r = LOG_1009c950(c, (void *)3, 0x1001, buf, n, 1);
    if (buf != (char *)&h && buf) {
        HeapFree(g_110cb9f0, 0, buf);
        ulong q = num;
        ulong qb = q;
    }
    if (!NET_OK(r)) {
        LOG_10099360(id);
        return r;
    }
    s_NetJoin *p = (s_NetJoin *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetJoin));
    if (!p) {
        LOG_10099360(id);
        return 6;
    }
    p->m_size = sizeof(s_NetJoin);
    p->m_id = id;
    ulong id2 = LOG_100990d0();
    p->m_handle = id2;
    p->m_provider = c->m_provider;
    ulong tid;
    HANDLE t = CreateThread(0, 0, LOG_1009d1e0, p, 0, &tid);
    if (!t) {
        HeapFree(g_110cb9f0, 0, p);
        LOG_10099360(id2);
        return 8;
    }
    CloseHandle(t);
    *out = id2;
    return 0;
}
