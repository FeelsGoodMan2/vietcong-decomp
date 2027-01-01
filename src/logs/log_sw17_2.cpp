// logs.dll: NET_* exports of the "NetSupport" library: every call looks up the connection handle, takes a reference and forwards.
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
    int _00;
    s_NetClient *m_next;        // +0x04
    void *m_id;                 // +0x08
    void *m_player;             // +0x0c
};

struct s_NetHost {
    int _00;
    ulong m_id;                 // +0x04
    void *m_8;                  // +0x08
    void *m_info;               // +0x0c
    char m_name[4];             // +0x10
};

struct s_NetConn {
    int _00;
    s_NetProvider *m_provider;  // +0x04
    uint m_flags;               // +0x08
    int _0c;
    uint m_type;                // +0x10
    int m_isServer;             // +0x14
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    int _20;
    int m_closing;              // +0x24
    int _28;
    s_NetMutex *m_mutex;        // +0x2c
    int _30[5];
    int (*m_callback)(int msg, ulong id, void *data, ulong id2, void *user); // +0x44
    void *m_user;               // +0x48
    s_NetEvent *m_closed;       // +0x4c
    int _50[2];
    s_NetClient *m_clients;     // +0x58
    int _5c[9];
    int m_80;                   // +0x80
    int _84;
    s_NetHash *m_hosts;         // +0x88
};

struct s_NetHandle {
    int _00;
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

struct t_NetGameInit {
    int _00;
    int m_4;                    // +0x04
    int _08[3];
    ulong m_numGroups;          // +0x14
    int *m_groups;              // +0x18
    int m_maxClients;           // +0x1c
};

struct s_NetGameParams { int _00; char *m_password; };
struct s_ConnectionSettings { int _00; int (*m_callback)(int, ulong, void *, ulong, void *); };
struct s_NetSettings { int m_0; int m_4; };
struct s_NetTimeouts { int m_0, m_4, m_8; };
struct s_NetConnectionInfo { int _00[6]; int m_18; int m_1c; };
struct s_NetParams;
struct s_NetAddress;

struct s_NetHostAddr {
    int _00[6];
    char m_name[0x104];         // +0x18
    int m_port;                 // +0x11c
    int m_120;                  // +0x120
};

extern int g_10efcee8;
extern int g_10efceec;
extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;
extern int g_10efcef8;
extern HANDLE g_110cb9f0;

void NET_Trace(char *fmt, ...); // 0x100e8a60
void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
uint LOG_10130970(s_NetMutex *m, int t); // 0x10130970
uint LOG_101309a0(s_NetMutex *m); // 0x101309a0
s_NetMutex *LOG_101309c0(int a); // 0x101309c0
void LOG_101309e0(s_NetMutex *m); // 0x101309e0
s_NetEvent *LOG_10130a80(int a); // 0x10130a80
void LOG_10130a90(s_NetEvent *e); // 0x10130a90
void LOG_10130a00(s_NetEvent *e, int t); // 0x10130a00
uint LOG_10130ed0(s_NetHash *h, ulong **ids, ulong *n); // 0x10130ed0
uint LOG_10130dd0(s_NetHash *h, ulong id, s_NetHost **out); // 0x10130dd0
uint LOG_10130e30(s_NetHash *h, ulong id); // 0x10130e30
void LOG_10130ef0(ulong *ids); // 0x10130ef0
void LOG_10130f40_a(int id, char *name); // 0x10130f40
void LOG_10130f40_b(char *name); // 0x10130f40
void LOG_10130f40_c(); // 0x10130f40
void LOG_10130f40_d(int id); // 0x10130f40
void LOG_10130670(void *p, int n); // 0x10130670
void LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
char *NET_ErrorName(uint r); // 0x10098f70
uint LOG_10099410(); // 0x10099410
void LOG_10099470(); // 0x10099470
uint LOG_10096230(); // 0x10096230
void LOG_100962b0(); // 0x100962b0
uint LOG_10098e60(); // 0x10098e60
void LOG_10098ec0(); // 0x10098ec0
uint LOG_10093580(void *h, void *a, char *b, int c, int *d); // 0x10093580
uint LOG_10098230(void *h, void *a, char *b, int c, int *d); // 0x10098230
uint LOG_10093330(void *h, void *a, char *b, char *c, char *d, ulong *e); // 0x10093330
uint LOG_100980e0(void *h, void *a, char *b, char *c, char *d, ulong *e); // 0x100980e0
uint LOG_100950c0(void *h, s_NetGameParams *p); // 0x100950c0
uint LOG_10094c40(void *h, s_NetHostAddr *a); // 0x10094c40
uint LOG_10094440(s_NetProvider *p); // 0x10094440
uint LOG_100947b0(s_NetProvider *p); // 0x100947b0
uint LOG_10098860(s_NetProvider *p); // 0x10098860
uint LOG_10098650(s_NetProvider *p); // 0x10098650
void LOG_100931f0(s_NetProvider *p, s_NetTimeouts *t); // 0x100931f0
uint LOG_10096460(void *h, void *player, s_NetParams *p); // 0x10096460
uint LOG_100965a0(void *h, void *player, s_NetConnectionInfo *p); // 0x100965a0
uint LOG_100967f0(void *h, void *player, int *a, int *b); // 0x100967f0
uint LOG_10096a10(void *h, void *player, s_NetAddress *a); // 0x10096a10
uint NET_GetAllConnectionHandles(void ***list, ulong *n); // 0x1009be20
uint LOG_1009c0f0(s_NetConn *c, t_NetGameInit *i); // 0x1009c0f0
uint LOG_1009c430(s_NetConn *c, t_NetGameInit *i); // 0x1009c430
uint LOG_1009c5d0(s_NetConn *c, t_NetGameInit *i); // 0x1009c5d0
uint LOG_1009c7e0(s_NetConn *c, void **a, void **b, void *d, ulong *n); // 0x1009c7e0
uint LOG_1009c950(s_NetConn *c, void *player, ulong flags, void *data, ulong len, int a); // 0x1009c950
uint LOG_1009cd50(s_NetConn *c, void *player); // 0x1009cd50
uint LOG_1009cf40(s_NetConn *c, void *player); // 0x1009cf40
uint LOG_1009cfd0(s_NetConn *c, int a); // 0x1009cfd0
uint LOG_1009d470(s_NetConn *c, void **players, ulong n, ulong flags, void *data, ulong len); // 0x1009d470
uint LOG_1009d680(s_NetConn *c, void **players, ulong n, ulong flags, void *data, ulong len); // 0x1009d680

inline uint NET_Lock()
{
    return LOG_10130970(g_10efcef4, -1);
}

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

// FUNCTION: LOGS 0x1009eda0
uint NET_GetHostInfo_String(void *h, void *a, char *b, char *d, char *e, ulong *f)
{
    s_NetConn *c;
    NET_Trace("NET_GetHostInfo_String()");
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_GetHostInfo_String() #1", r);
    }
    switch (c->m_type) {
    case 4:
        r = LOG_100980e0(h, a, b, d, e, f);
        break;
    case 3:
        r = LOG_10093330(h, a, b, d, e, f);
        break;
    default:
        r = 7;
    }
    uint r2 = NET_Release(h);
    if (r == 0xa) {
        return NET_Return("end NET_GetHostInfo_String() #2", r);
    }
    if (!NET_OK(r)) {
        return NET_Return("end NET_GetHostInfo_String() #3", r);
    }
    return NET_Return("end NET_GetHostInfo_String() #4", r2);
}

// FUNCTION: LOGS 0x1009ef10
uint NET_GetHostInfo_Int(void *h, void *a, char *b, int d, int *e)
{
    s_NetConn *c;
    NET_Trace("NET_GetHostInfo_Int()");
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_GetHostInfo_Int() #1", r);
    }
    switch (c->m_type) {
    case 4:
        r = LOG_10098230(h, a, b, d, e);
        break;
    case 3:
        r = LOG_10093580(h, a, b, d, e);
        break;
    default:
        r = 7;
    }
    uint r2 = NET_Release(h);
    if (r == 0xa) {
        return NET_Return("end NET_GetHostInfo_Int() #1", r);
    }
    if (!NET_OK(r)) {
        return NET_Return("end NET_GetHostInfo_Int() #2", r);
    }
    return NET_Return("end NET_GetHostInfo_Int() #3", r2);
}

// FUNCTION: LOGS 0x1009f080
uint NET_CreateGame(void *h, t_NetGameInit *g)
{
    s_NetConn *c;
    NET_Trace("NET_CreateGame()");
    if (!g_10efcef8) {
        return NET_Return("end NET_CreateGame() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_CreateGame() #2", r);
    }
    if (c->m_1c) {
        if (!g->m_groups || !g->m_numGroups) {
            NET_Log(1, "!NET_CreateGame: Can't initialize groups");
            return NET_Return("end NET_CreateGame() #3", 5);
        }
        g->m_maxClients = 0;
        for (ulong i = 0; i < g->m_numGroups; i++)
            g->m_maxClients += g->m_groups[i];
    }
    if (!g->m_maxClients) {
        NET_Log(1, "!NET_CreateGame: MaxClients cannot be zero");
        NET_Release(h);
        return NET_Return("end NET_CreateGame() #4", 5);
    }
    r = LOG_1009c0f0(c, g);
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_CreateGame: initialization of network provider failed (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_CreateGame() #5", r);
    }
    c->m_80 = g->m_4;
    r = NET_Release(h);
    return NET_Return("end NET_CreateGame() #6", r);
}

// FUNCTION: LOGS 0x1009f270
uint NET_ChangeGameParams(void *h, s_NetGameParams *p)
{
    s_NetConn *c;
    NET_Trace("NET_ChangeGameParams()");
    if (!g_10efcef8) {
        return NET_Return("end NET_ChangeGameParams() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_ChangeGameParams() #2", r);
    }
    if (c->m_isServer) {
        r = LOG_100950c0(h, p);
        if (!NET_OK(r)) {
            NET_Release(h);
            return NET_Return("end NET_ChangeGameParams() #3", r);
        }
        r = LOG_10130970(c->m_mutex, -1);
        if (!NET_OK(r)) {
            NET_Release(h);
            return NET_Return("end NET_ChangeGameParams() #4", r);
        }
        if (p->m_password && *p->m_password)
            c->m_flags |= 4;
        else
            c->m_flags &= ~4;
        LOG_101309a0(c->m_mutex);
        r = NET_Release(h);
    } else {
        r = 7;
        NET_Release(h);
    }
    return NET_Return("end NET_CreateGame() #5", r);
}

// FUNCTION: LOGS 0x1009f790
uint NET_JoinGameByAddress(void *h, t_NetGameInit *g, char *addr, ulong port)
{
    s_NetConn *c;
    NET_Trace("NET_JoinGameByAddress()");
    if (!g_10efcef8) {
        return NET_Return("end NET_JoinGameByAddress() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_JoinGameByAddress() #2", r);
    }
    if (c->m_type >= 3 && c->m_type <= 4) {
        s_NetHostAddr a;
        LOG_10130670(&a, sizeof(a));
        a.m_port = port & 0xffff;
        LOG_101306a0(a.m_name, addr);
        r = LOG_10094c40(h, &a);
        if (!NET_OK(r)) {
            NET_Release(h);
            return NET_Return("end NET_JoinGameByAddress() #4", r);
        }
        t_NetGameInit t = *g;
        c->m_flags |= 1;
        r = LOG_1009c430(c, &t);
        if (!NET_OK(r))
            c->m_flags &= ~1;
    } else {
        r = 0x101;
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_JoinGameByAddress: initialization of network provider failed");
        NET_Release(h);
        return NET_Return("end NET_JoinGameByAddress() #5", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_JoinGameByAddress() #6", r);
}

// FUNCTION: LOGS 0x1009f9d0
uint NET_JoinGameLocal(void *h, t_NetGameInit *g)
{
    s_NetConn *c;
    NET_Trace("NET_JoinGameLocal()");
    if (!g_10efcef8) {
        return NET_Return("end NET_JoinGameLocal() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_JoinGameLocal() #2", r);
    }
    c->m_flags |= 1;
    switch (c->m_type) {
    case 5:
        r = LOG_1009c5d0(c, g);
        break;
    case 3:
    case 4: {
        s_NetHostAddr a;
        LOG_101306a0(a.m_name, "127.0.0.1");
        a.m_port = 0;
        LOG_10094c40(h, &a);
        r = LOG_1009c430(c, g);
        break;
    }
    default:
        r = LOG_1009c430(c, g);
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_JoinGameLocal: can't connect game");
        c->m_flags &= ~1;
        NET_Release(h);
        return NET_Return("end NET_JoinGameLocal() #3", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_JoinGameLocal() #4", r);
}

// FUNCTION: LOGS 0x1009fbc0
uint NET_JoinPlayerAsync(void *h, void **players, ulong n, ulong flags, void *data, ulong len)
{
    s_NetConn *c;
    NET_Trace("NET_JoinPlayerAsync()");
    if (!g_10efcef8) {
        return NET_Return("end NET_JoinPlayerAsync() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_JoinPlayerAsync() #2", r);
    }
    if (!c->m_1c) {
        NET_Release(h);
        return NET_Return("end NET_JoinPlayerAsync() #3", 7);
    }
    r = LOG_1009d470(c, players, n, flags, data, len);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_JoinPlayerAsync() #4", r);
    }
    NET_Trace("end NET_JoinPlayerAsync() #5");
    return NET_Release(h);
}

static __forceinline uint NET_KickClient(s_NetConn *c, void *id, void *player)
{
    if (!c->m_isServer)
        return 9;
    ulong k = ((ulong)id << 4) + 4;
    uint r = LOG_1009c950(c, player, 1, &k, 2, 0);
    if (NET_OK(r))
        r = LOG_1009cd50(c, id);
    return r;
}

static __forceinline uint NET_LeaveServer(s_NetConn *c, void *id)
{
    uint r = LOG_1009cf40(c, id);
    if (NET_OK(r)) {
        ulong k = ((ulong)id << 4) + 4;
        r = LOG_1009c950(c, (void *)3, 1, &k, 2, 0);
    }
    return r;
}

// FUNCTION: LOGS 0x1009fd40
uint NET_DisconnectPlayer(void *h, void *player)
{
    uint r;
    s_NetConn *c;

    NET_Trace("NET_DisconnectPlayer");
    if (!g_10efcef8) {
        return NET_Return("end NET_DisconnectPlayer #1", 9);
    }
    r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_DisconnectPlayer #2", r);
    }
    if (!c->m_1c) {
        NET_Release(h);
        return NET_Return("end NET_DisconnectPlayer #3", 7);
    }

    if (c->m_isServer) {
        void *p = 0;
        r = LOG_10130970(c->m_mutex, -1);
        if (!NET_OK(r)) {
            // the original loses the error code here
            r = NET_Release(h);
            return NET_Return("end NET_KickPlayer #3", r);
        }

        s_NetClient *q = c->m_clients;
        while (q) {
            if (q->m_id == player) {
                p = q->m_player;
                break;
            }
            q = q->m_next;
        }
        LOG_101309a0(c->m_mutex);
        if (!p) {
            NET_Release(h);
            return NET_Return("end NET_DisconnectPlayer #4", 3);
        }
        r = NET_KickClient(c, player, p);
    } else {
        r = NET_LeaveServer(c, player);
    }

    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_DisconnectPlayer #4", r);
    }
    NET_Trace("end NET_DisconnectPlayer #5");
    return NET_Release(h);
}

// FUNCTION: LOGS 0x1009ffc0
uint NET_CloseGame(void *h)
{
    s_NetConn *c;
    NET_Trace("NET_CloseGame");
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_CloseGame #1", r);
    }
    r = LOG_1009cfd0(c, 1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_CloseGame #2", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_CloseGame #3", r);
}

inline uint NET_StartEnum(s_NetConn *c)
{
    switch (c->m_type) {
    case 4:
        if (c->m_flags & 1)
            return LOG_10094440(c->m_provider);
        else
            return LOG_10098860(c->m_provider);
    case 3:
        return LOG_10094440(c->m_provider);
    default:
        return 0x101;
    }
}

static __forceinline uint NET_BeginEnum(s_NetConn *c)
{
    uint res;
    switch (c->m_type) {
    case 4:
        if (c->m_flags & 1)
            res = LOG_10094440(c->m_provider);
        else
            res = LOG_10098860(c->m_provider);
        break;
    case 3:
        res = LOG_10094440(c->m_provider);
        break;
    default:
        return 0x101;
    }
    return res;
}

// FUNCTION: LOGS 0x100a00e0
uint NET_EnumGames(void *h)
{
    s_NetConn *c;
    NET_Trace("NET_EnumGames()");
    if (!g_10efcef8) {
        return NET_Return("end NET_EnumGames() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_EnumGames() #2", r);
    }
    r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_EnumGames() #3", r);
    }
    c->m_flags &= ~1;
    LOG_101309a0(c->m_mutex);
    r = NET_BeginEnum(c);
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_EnumGames: can't start enumeration proccess (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_EnumGames() #4", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_EnumGames() #5", r);
}

// FUNCTION: LOGS 0x100a02b0
uint NET_EnumGamesStop(void *h)
{
    s_NetConn *c;
    NET_Trace("NET_EnumGamesStop()");
    if (!g_10efcef8) {
        return NET_Return("end NET_EnumGamesStop() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_EnumGamesStop() #2", r);
    }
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
        r = 0x101;
    }
    if (NET_OK(r))
        c->m_flags &= ~2;
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_EnumGamesStop: (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_EnumGamesStop() #3", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_EnumGamesStop() #4", r);
}

// FUNCTION: LOGS 0x100a0450
uint NET_ReadMessages(void *h, void **a, void **b, void *d, ulong *e)
{
    s_NetConn *c;
    NET_Trace("NET_ReadMessages()");
    if (!g_10efcef8) {
        return NET_Return("end NET_ReadMessages() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_ReadMessages() #2", r);
    }
    r = LOG_1009c7e0(c, a, b, d, e);
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_ReadMessages: (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_ReadMessages() #3", r);
    }
    uint r2 = NET_Release(h);
    if (!NET_OK(r2))
        return NET_Return("end NET_ReadMessages() #4", r2);
    return NET_Return("end NET_ReadMessages() #5", r);
}

// FUNCTION: LOGS 0x100a05e0
uint NET_EnumGamesTick(void *h)
{
    s_NetConn *c;
    NET_Trace("NET_EnumGamesTick()");
    if (!g_10efcef8) {
        return NET_Return("end NET_EnumGamesTick() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_EnumGamesTick() #2", r);
    }
    if (c->m_isServer) {
        NET_Trace("end NET_EnumGamesTick() #3");
        NET_Release(h);
        return 7;
    }
    s_NetHost *p;
    ulong *ids;
    ulong n;
    r = LOG_10130ed0(c->m_hosts, &ids, &n);
    if (r == 0 && n) {
        for (ulong i = 0; i < n; i++) {
            if (LOG_10130dd0(c->m_hosts, ids[i], &p) == 0) {
                int ok = c->m_callback(1, p->m_id, p->m_8, p->m_id, c->m_user);
                if (ok && p->m_info)
                    ok = c->m_callback(0xa, p->m_id, p->m_info, p->m_id, c->m_user);
                if (ok && p->m_name[0])
                    c->m_callback(0xb, p->m_id, p->m_name, p->m_id, c->m_user);
                LOG_10130e30(c->m_hosts, ids[i]);
                LOG_10130e30(c->m_hosts, ids[i]);
            }
        }
        LOG_10130ef0(ids);
        return NET_Release(h);
    }
    NET_Trace("end NET_EnumGamesTick() #4");
    NET_Release(h);
    return r;
}

// FUNCTION: LOGS 0x100a0820
uint NET_SendMessageToServer(void *h, void *player, ulong flags, void *data, ulong len)
{
    s_NetConn *c;
    NET_Trace("NET_SendMessageToServer()");
    if (!g_10efcef8) {
        return NET_Return("end NET_SendMessageToServer() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_SendMessageToServer() #2", r);
    }
    if (c->m_isServer) {
        r = 7;
    } else if (c->m_1c) {
        ulong n = len + 2;
        unsigned short *b = (unsigned short *)HeapAlloc(g_110cb9f0, 0, n);
        if (!b) {
            r = 6;
        } else {
            *b = (unsigned short)(((ulong)player << 4) + 6);
            LOG_1012ef80(b + 1, data, len);
            uint r2 = LOG_1009c950(c, (void *)3, flags, b, n, 0);
            HeapFree(g_110cb9f0, 0, b);
            r = r2;
        }
    } else {
        r = LOG_1009c950(c, (void *)3, flags, data, len, 0);
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_SendMessageToServer: (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_SendMessageToServer() #3", r);
    }
    r = NET_Release(h);
    return NET_Return("end NET_SendMessageToServer() #4", r);
}

// FUNCTION: LOGS 0x100a0a20
uint NET_SendMessage(void *h, void *player, ulong flags, void *data, ulong len)
{
    s_NetConn *c;
    NET_Trace("NET_SendMessage()");
    if (!g_10efcef8) {
        return NET_Return("end NET_SendMessage() #1", 9);
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_SendMessage() #2", r);
    }
    if (c->m_18) {
        if (c->m_isServer) {
            if (c->m_1c)
                r = LOG_1009d680(c, &player, 1, flags, data, len);
            else
                r = LOG_1009c950(c, player, flags, data, len, 0);
        } else {
            r = 7;
        }
    } else {
        r = 9;
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_SendMessageToPlayer: (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_SendMessage() #3", r);
    }
    NET_Trace("end NET_SendMessage() #4");
    return NET_Release(h);
}

// FUNCTION: LOGS 0x100a0bd0
uint NET_SendMessages(void *h, void **players, ulong n, ulong flags, void *data, ulong len)
{
    s_NetConn *c;
    NET_Trace("NET_SendMessages()");
    if (!g_10efcef8) {
        return 9;
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_SendMessages() #1", r);
    }
    if (c->m_18) {
        if (c->m_isServer) {
            if (c->m_1c)
                r = LOG_1009d680(c, players, n, flags, data, len);
        } else {
            r = 7;
        }
    } else {
        r = 9;
    }
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_SendMessageToPlayer: (%s)", NET_ErrorName(r));
        NET_Release(h);
        return NET_Return("end NET_SendMessages() #2", r);
    }
    NET_Trace("end NET_SendMessages() #3");
    return NET_Release(h);
}

// FUNCTION: LOGS 0x100a1040
uint NET_CloseConnection(void *h)
{
    s_NetConn *c;
    NET_Trace("NET_CloseConnection()");
    if (!g_10efcef8) {
        return 9;
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_CloseConnection() #1", r);
    }
    r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_CloseConnection() #2", r);
    }
    c->m_closing = 1;
    s_NetEvent *e = LOG_10130a80(0);
    if (e) {
        if (!c->m_closed) {
            c->m_closed = e;
            LOG_101309a0(c->m_mutex);
            NET_Release(h);
            NET_Release(h);
            NET_Log(3, "NET_CloseConnection: (0x%08x) waiting for real close", h);
            LOG_10130a00(e, -1);
            NET_Log(3, "NET_CloseConnection: (0x%08x) real close done", h);
            LOG_10130a90(e);
            return NET_Return("end NET_CloseConnection() #4", 0);
        }
        LOG_10130a90(e);
    }
    LOG_101309a0(c->m_mutex);
    NET_Release(h);
    return NET_Return("end NET_CloseConnection() #3", 8);
}

// FUNCTION: LOGS 0x100a1200
uint NET_SetConnectionSettings(void *h, s_ConnectionSettings *s)
{
    s_NetConn *c;
    NET_Trace("NET_SetConnectionSettings()");
    if (!g_10efcef8) {
        return 9;
    }
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r)) {
        return NET_Return("end NET_SetConnectionSettings() #1", r);
    }
    r = LOG_10130970(c->m_mutex, -1);
    if (!NET_OK(r)) {
        NET_Release(h);
        return NET_Return("end NET_SetConnectionSettings() #2", r);
    }
    c->m_callback = s->m_callback;
    LOG_101309a0(c->m_mutex);
    r = NET_Release(h);
    return NET_Return("end NET_SetConnectionSettings() #3", r);
}

// FUNCTION: LOGS 0x100a1350
uint NET_Init()
{
    uint r1, r2 = 9, r3 = 9;
    if (g_10efcef8) {
        NET_Log(1, "!NET_Init() - already initialized");
        return 1;
    }
    LOG_10130f40_a(0x1530ce1, "NetSupport");
    LOG_10130f40_b("main");
    r1 = LOG_10099410();
    if (!NET_OK(r1))
        goto fail;
    r2 = LOG_10096230();
    if (!NET_OK(r2))
        goto fail;
    r3 = LOG_10098e60();
    if (!NET_OK(r3))
        goto fail;
    g_10efcef4 = LOG_101309c0(0);
    if (!g_10efcef4) {
fail:
        NET_Log(3, "NetSupport: initialization failed");
        if (r1 == 0)
            LOG_10099470();
        if (r3 == 0)
            LOG_10098ec0();
        if (r2 == 0)
            LOG_100962b0();
        return 4;
    }
    g_10efcef0 = 0;
    g_10efceec = 10000;
    g_10efcee8 = 8;
    g_10efcef8 = 1;
    return 0;
}

// FUNCTION: LOGS 0x100a1460
uint NET_GetGlobalSettings(s_NetSettings *s)
{
    NET_Trace("NET_GetGlobalSettings()");
    if (!g_10efcef8) {
        return NET_Return("end NET_GetGlobalSettings() #1", 9);
    }
    uint r;
    uint r2 = NET_Lock();
    if (r2 == 0) {
        *s = *(s_NetSettings *)&g_10efcee8;
        r = LOG_101309a0(g_10efcef4);
    } else {
        r = r2;
    }
    return NET_Return("end NET_GetGlobalSettings() #2", r);
}

static __forceinline uint ApplySettings(s_NetSettings *s)
{
    s_NetTimeouts t;
    g_10efcee8 = s->m_0;
    g_10efceec = s->m_4;
    g_10efcee8 = 8;
    t.m_0 = s->m_4;
    t.m_4 = 0x91d;
    t.m_8 = 3;
    for (s_NetHandle *p = g_10efcef0; p; p = p->m_next) {
        s_NetConn *c;
        if (NET_GetConn(p->m_id, &c) == 0) {
            if (c->m_type == 3 || c->m_type == 4)
                LOG_100931f0(c->m_provider, &t);
            NET_Release(p->m_id);
        }
    }
    return LOG_101309a0(g_10efcef4);
}

static __forceinline uint LockAndApply(s_NetSettings *s)
{
    uint r = NET_Lock();
    if (r)
        return r;
    return ApplySettings(s);
}

// FUNCTION: LOGS 0x100a14e0
uint NET_SetGlobalSettings(s_NetSettings *s)
{
    NET_Trace("NET_SetGlobalSettings()");
    if (!g_10efcef8) {
        return NET_Return("end NET_SetGlobalSettings() #1", 9);
    }
    return NET_Return("end NET_SetGlobalSettings() #2", LockAndApply(s));
}

// FUNCTION: LOGS 0x100a1660
uint NET_SetTrafficParams(void *h, void *player, s_NetParams *p)
{
    void *id = player;
    s_NetConn *c;
    if (!g_10efcef8)
        return 9;
    uint r = NET_GetConn(h, &c);
    if (NET_OK(r)) {
        if (c->m_type == 3 || c->m_type == 4) {
            if (c->m_isServer && c->m_1c) {
                r = LOG_10130970(c->m_mutex, -1);
                if (!NET_OK(r)) {
                    NET_Release(h);
                    return r;
                }
                int found = 0;
                s_NetClient *q = c->m_clients;
                while (q) {
                    if (q->m_id == id) {
                        id = q->m_player;
                        found = 1;
                        break;
                    }
                    q = q->m_next;
                }
                LOG_101309a0(c->m_mutex);
                if (!found) {
                    NET_Release(h);
                    return 3;
                }
            }
            r = LOG_10096460(h, id, p);
        }
        if (!NET_OK(r)) {
            NET_Release(h);
            return r;
        }
        r = NET_Release(h);
    }
    return r;
}

// FUNCTION: LOGS 0x100a17f0
uint NET_GetConnectionInfo(void *h, void *player, s_NetConnectionInfo *p)
{
    void *id = player;
    s_NetConn *c;
    if (!g_10efcef8)
        return 9;
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r))
        return r;
    r = LOG_10130970(c->m_mutex, -1);
    if (r) {
        NET_Release(h);
        return r;
    }
    if (c->m_type != 3 && c->m_type != 4) {
        LOG_101309a0(c->m_mutex);
        NET_Release(h);
        return 7;
    }
    if (c->m_isServer && c->m_1c) {
        for (s_NetClient *q = c->m_clients; q; q = q->m_next) {
            if (q->m_id == player)
                id = q->m_player;
        }
    }
    LOG_101309a0(c->m_mutex);
    r = LOG_100965a0(h, id, p);
    if (!NET_OK(r)) {
        NET_Release(h);
        return r;
    }
    r = LOG_100967f0(h, id, &p->m_18, &p->m_1c);
    if (!NET_OK(r)) {
        NET_Release(h);
        return r;
    }
    return NET_Release(h);
}

// FUNCTION: LOGS 0x100a19a0
uint NET_GetClientAddress(void *h, void *player, s_NetAddress *p)
{
    void *id = player;
    s_NetConn *c;
    if (!g_10efcef8)
        return 9;
    uint r = NET_GetConn(h, &c);
    if (!NET_OK(r))
        return r;
    r = LOG_10130970(c->m_mutex, -1);
    if (r) {
        NET_Release(h);
        return r;
    }
    if (c->m_type != 3 && c->m_type != 4) {
        LOG_101309a0(c->m_mutex);
        NET_Release(h);
        return 7;
    }
    if (!c->m_isServer) {
        LOG_101309a0(c->m_mutex);
        NET_Release(h);
        return 7;
    }
    if (c->m_1c) {
        for (s_NetClient *q = c->m_clients; q; q = q->m_next) {
            if (q->m_id == player)
                id = q->m_player;
        }
    }
    LOG_101309a0(c->m_mutex);
    r = LOG_10096a10(h, id, p);
    if (r) {
        NET_Release(h);
        return r;
    }
    return NET_Release(h);
}

// FUNCTION: LOGS 0x100a1b10
uint NET_Exit()
{
    void **list;
    ulong n;
    if (!g_10efcef8)
        return 0;
    NET_Log(3, "NET_Exit: --------------");
    uint r = NET_GetAllConnectionHandles(&list, &n);
    NET_Log(3, "NET_Exit: NET_GetAllConnectionHandles() done");
    if (NET_OK(r) && n) {
        for (ulong i = 0; i < n; i++) {
            NET_CloseConnection(list[i]);
            NET_Log(3, "NET_Exit: NET_GetAllConnectionHandles() done");
        }
        if (list) {
            HeapFree(g_110cb9f0, 0, list);
            list = 0;
        }
    }
    LOG_10098ec0();
    LOG_100962b0();
    LOG_10099470();
    g_10efcef8 = 0;
    LOG_101309e0(g_10efcef4);
    LOG_10130f40_c();
    LOG_10130f40_d(0x1530ce1);
    NET_Log(3, "NET_Exit: done");
    return 0;
}
