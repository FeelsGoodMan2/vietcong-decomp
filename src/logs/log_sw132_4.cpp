// logs.dll: DirectPlay8 game closing, server info strings, shutdown, traffic parameters and connection statistics.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

struct s_DpnConnInfo {
    ulong m_size;               // +0x00
    ulong m_roundTrip;          // +0x04
    ulong m_throughput;         // +0x08
    ulong m_peak;               // +0x0c
    ulong m_bytesSentG;         // +0x10
    ulong m_packetsSentG;       // +0x14
    ulong m_bytesSentNG;        // +0x18
    ulong m_packetsSentNG;      // +0x1c
    ulong m_bytesRetried;       // +0x20
    ulong m_packetsRetried;     // +0x24
    ulong m_bytesDropped;       // +0x28
    ulong m_2c[12];
};

typedef HRESULT (WINAPI *t_DpnHandler)(void *context, DWORD type, void *msg);

struct IDP8Client {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual HRESULT __stdcall Initialize(void *context, t_DpnHandler handler, ulong flags); // +0x0c
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual HRESULT __stdcall GetSendQueueInfo(int *msgs, int *bytes, ulong flags);     // +0x24
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual HRESULT __stdcall Close(ulong flags);                                       // +0x38
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual HRESULT __stdcall GetConnectionInfo(s_DpnConnInfo *info, ulong flags);      // +0x50
};

struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual HRESULT __stdcall Initialize(void *context, t_DpnHandler handler, ulong flags); // +0x0c
    virtual void v4(); virtual void v5();
    virtual HRESULT __stdcall GetSendQueueInfo(ulong id, int *msgs, int *bytes, ulong flags); // +0x18
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual HRESULT __stdcall Close(ulong flags);                                       // +0x5c
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31();
    virtual HRESULT __stdcall GetConnectionInfo(ulong id, s_DpnConnInfo *info, ulong flags); // +0x80
};

struct s_Dp8Node {
    int _00;
    ulong m_timeout;            // +0x04
    s_Dp8Node *m_next;          // +0x08
    void *m_id;                 // +0x0c
    ulong m_dpnid;              // +0x10
};

struct s_Dp8Conn {
    int _00[0x134 / 4];
    int m_isServer;             // +0x134
    int m_joined;               // +0x138
    IDP8Client *m_client;       // +0x13c
    IDP8Server *m_server;       // +0x140
    int _144[14];
    s_Dp8Node *m_nodes;         // +0x17c
    int m_180;
    char *m_184;                // +0x184
    char *m_188;                // +0x188
    char *m_18c;                // +0x18c
    char *m_190;                // +0x190
    int _194[4];
    ulong m_timeout;            // +0x1a4
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_conn;               // +0x08
    void *m_id;                 // +0x0c
};

struct s_NetParams {
    ulong m_timeout;            // +0x00
    ulong m_nodeTimeout;        // +0x04
};

struct s_NetConnectionInfo {
    ulong m_bytesSent;          // +0x00
    ulong m_bytesSentG;         // +0x04
    ulong m_bytesDropped;       // +0x08
    ulong m_throughput;         // +0x0c
    ulong m_peak;               // +0x10
    ulong m_roundTrip;          // +0x14
};

extern HANDLE g_110cb9f0;
extern int g_10efcdf8;
extern s_NetMutex *g_10efcdfc;
extern int g_10efce00;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
HRESULT WINAPI LOG_10093a50(void *context, DWORD type, void *msg); // 0x10093a50
int LOG_1012efe0(char *s); // 0x1012efe0
uint LOG_101306a0(char *d, char *s); // 0x101306a0
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_101309e0(s_NetMutex *m); // 0x101309e0
void LOG_10130f40(int id); // 0x10130f40
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
uint LOG_10092c10(void *h, int lock, s_Dp8Conn *out); // 0x10092c10

static inline uint NET_LockList()
{
    if (!g_10efce00)
        return 9;
    return LOG_10130970(g_10efcdfc, -1);
}

static inline uint DP8_Lock(void *h, s_Dp8Conn **out)
{
    if (!out) {
        LG(5, "!NET_DP8_LockConnection: #1");
        return 5;
    }
    return LOG_100928d0(h, out);
}

static inline uint DP8_Unlock(void *h)
{
    if (!g_10efce00)
        return 9;
    return LOG_10092a40(h, 1);
}

static inline uint DP8_GetNode(void *h, void *id, s_Dp8Node *out)
{
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Node *p;
    for (p = c->m_nodes; p; p = p->m_next)
        if (p->m_id == id)
            goto found;
    if (g_10efce00)
        LOG_10092a40(h, 1);
    return 3;
found:
    *out = *p;
    return DP8_Unlock(h);
}

static inline s_Dp8Node *DP8_FindNode(s_Dp8Conn *c, void *id)
{
    for (s_Dp8Node *p = c->m_nodes; p; p = p->m_next)
        if (p->m_id == id)
            return p;
    return 0;
}

static inline uint NET_DP8_CloseConnection(void *h)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_CloseConnection(0x%04d)", h);
    uint r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_CloseConnection(0x%04d) #1", h);
    return r;
}

// FUNCTION: LOGS 0x100957b0
uint LOG_100957b0(void *h)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_CloseGame(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_CloseGame(0x%04d) #1", h);
        return r;
    }
    if (conn.m_joined) {
        HRESULT hr;
        if (conn.m_isServer) {
            NET_Trace("NET_DP8_CloseGame(0x%04d) - Server->Close()", h);
            hr = conn.m_server->Close(0);
        } else {
            NET_Trace("NET_DP8_CloseGame(0x%04d) - Client->Close()", h);
            hr = conn.m_client->Close(0);
        }
        if (hr < 0) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CloseGame(0x%04d) #2", h);
            return 0xff;
        }
        s_Dp8Conn *c;
        r = DP8_Lock(h, &c);
        if (!NET_OK(r)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CloseGame(0x%04d) #3", h);
            return r;
        }
        c->m_joined = 0;
        r = DP8_Unlock(h);
        if (!NET_OK(r)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CloseGame(0x%04d) #4", h);
            return r;
        }
        if (conn.m_isServer) {
            NET_Trace("NET_DP8_CloseGame(0x%04d) - Server->Initialize()", h);
            hr = c->m_server->Initialize(h, LOG_10093a50, 0);
        } else {
            NET_Trace("NET_DP8_CloseGame(0x%04d) - Client->Initialize()", h);
            hr = c->m_client->Initialize(h, LOG_10093a50, 0);
        }
        if (hr < 0) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CloseGame(0x%04d) #5", h);
            return 0xff;
        }
    }
    r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_CloseGame(0x%04d) #6", h);
    return r;
}

// FUNCTION: LOGS 0x10095a00
uint LOG_10095a00(void *h, char *s1, char *s2, char *s3, char *s4)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_SetGameServerInfo(0x%04d)", h);
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_SetGameServerInfo(0x%04d) #1", h);
        return r;
    }
    if (s1) {
        if (c->m_184) {
            HeapFree(g_110cb9f0, 0, c->m_184);
            c->m_184 = 0;
        }
        c->m_184 = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(s1) + 1);
        if (!c->m_184) {
            NET_Trace("!NET_DP8_SetGameServerInfo(0x%04d) #2", h);
            goto fail;
        }
        LOG_101306a0(c->m_184, s1);
    }
    if (s2) {
        if (c->m_188) {
            HeapFree(g_110cb9f0, 0, c->m_188);
            c->m_188 = 0;
        }
        c->m_188 = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(s2) + 1);
        if (!c->m_188) {
            NET_Trace("!NET_DP8_SetGameServerInfo(0x%04d) #3", h);
            goto fail;
        }
        LOG_101306a0(c->m_188, s2);
    }
    if (s3) {
        if (c->m_18c) {
            HeapFree(g_110cb9f0, 0, c->m_18c);
            c->m_18c = 0;
        }
        c->m_18c = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(s3) + 1);
        if (!c->m_18c) {
            NET_Trace("!NET_DP8_SetGameServerInfo(0x%04d) #4", h);
            goto fail;
        }
        LOG_101306a0(c->m_18c, s3);
    }
    if (s4) {
        if (c->m_190) {
            HeapFree(g_110cb9f0, 0, c->m_190);
            c->m_190 = 0;
        }
        c->m_190 = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(s4) + 1);
        if (!c->m_190) {
            NET_Trace("!NET_DP8_SetGameServerInfo(0x%04d) #5", h);
            goto fail;
        }
        LOG_101306a0(c->m_190, s4);
    }
    NET_Trace("NET_DP8_SetGameServerInfo(0x%04d) #6", h);
    return DP8_Unlock(h);
fail:
    if (g_10efce00)
        LOG_10092a40(h, 1);
    NET_Trace("NET_DP8_SetGameServerInfo(0x%04d) ##", h);
    return 6;
}

// FUNCTION: LOGS 0x100962b0
uint LOG_100962b0()
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_Exit()");
    uint r = NET_LockList();
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_Exit() #1");
        return r;
    }
    uint n = 0;
    s_NetHandle *p;
    for (p = (s_NetHandle *)g_10efcdf8; p; p = p->m_next)
        n++;
    if (n) {
        void **ids = (void **)HeapAlloc(g_110cb9f0, 0, n * 4);
        if (!ids) {
            if (g_10efce00)
                LOG_101309a0(g_10efcdfc);
            NET_Trace("!NET_DP8_Exit() #2");
            return 6;
        }
        p = (s_NetHandle *)g_10efcdf8;
        uint i;
        for (i = 0; i < n; i++) {
            ids[i] = p->m_id;
            p = p->m_next;
        }
        if (g_10efce00)
            LOG_101309a0(g_10efcdfc);
        for (i = 0; i < n; i++)
            NET_DP8_CloseConnection(ids[i]);
        HeapFree(g_110cb9f0, 0, ids);
    } else {
        if (g_10efce00)
            LOG_101309a0(g_10efcdfc);
    }
    g_10efce00 = 0;
    LOG_101309e0(g_10efcdfc);
    LOG_10130f40(0x1530ce8);
    return 0;
}

// FUNCTION: LOGS 0x10096460
uint LOG_10096460(void *h, void *player, s_NetParams *p)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_SetTrafficParams(0x%04d)", h);
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_SetTrafficParams(0x%04d) #1", h);
        return r;
    }
    c->m_timeout = p->m_timeout;
    if (c->m_isServer) {
        s_Dp8Node *n = c->m_nodes;
        while (n) {
            if (n->m_id == player)
                goto success;
            n = n->m_next;
        }
    fail:
        if (g_10efce00)
            LOG_10092a40(h, 1);
        NET_Trace("!NET_DP8_SetTrafficParams(0x%04d) #2", h);
        return 3;
    success:
        if (!n)
            goto fail;
        n->m_timeout = p->m_timeout;
    }
    r = DP8_Unlock(h);
    NET_Trace("NET_DP8_SetTrafficParams(0x%04d) #3", h);
    return r;
}

// STUB: LOGS 0x100965a0 order of the result stores and of one test
uint LOG_100965a0(void *h, void *player, s_NetConnectionInfo *out)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_GetConnectionInfo(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_GetConnectionInfo(0x%04d) #1", h);
        return r;
    }
    s_DpnConnInfo info;
    info.m_size = sizeof(info);
    HRESULT hr;
    if (conn.m_isServer) {
        s_Dp8Node node;
        uint nodeResult = DP8_GetNode(h, player, &node);
        if (!NET_OK(nodeResult)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_GetConnectionInfo(0x%04d) #2", h);
            return nodeResult;
        }
        r = nodeResult;
        NET_Trace("NET_DP8_GetConnectionInfo(0x%04d) - Server->GetConnectionInfo()", h);
        hr = conn.m_server->GetConnectionInfo(node.m_dpnid, &info, 0);
    } else {
        NET_Trace("NET_DP8_GetConnectionInfo(0x%04d) - Client->GetConnectionInfo()", h);
        hr = conn.m_client->GetConnectionInfo(&info, 0);
    }
    if (hr < 0) {
        r = 0xff;
    } else {
        out->m_throughput = info.m_throughput;
        out->m_bytesDropped = info.m_bytesDropped;
        out->m_peak = info.m_peak;
        out->m_roundTrip = info.m_roundTrip;
        out->m_bytesSent = info.m_bytesSentG + info.m_bytesSentNG;
        out->m_bytesSentG = info.m_bytesSentG;
    }
    if (NET_OK(r))
        r = LOG_10092a40(h, 0);
    else
        LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_GetConnectionInfo(0x%04d) #3", h);
    return r;
}

// STUB: LOGS 0x100967f0 one test scheduled before the register copy
uint LOG_100967f0(void *h, void *player, int *msgs, int *bytes)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_GetQueueInfo(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_GetQueueInfo(0x%04d) #1", h);
        return r;
    }
    HRESULT hr;
    if (conn.m_isServer) {
        s_Dp8Node node;
        r = DP8_GetNode(h, player, &node);
        if (!NET_OK(r)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_GetQueueInfo(0x%04d) #2", h);
            return r;
        }
        NET_Trace("NET_DP8_GetQueueInfo(0x%04d) - Server->GetSendQueueInfo()", h);
        hr = conn.m_server->GetSendQueueInfo(node.m_dpnid, msgs, bytes, 1);
    } else {
        NET_Trace("NET_DP8_GetQueueInfo(0x%04d) - Client->GetSendQueueInfo()", h);
        hr = conn.m_client->GetSendQueueInfo(msgs, bytes, 1);
    }
    if (hr < 0) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_GetQueueInfo(0x%04d) #3", h);
        return 0xff;
    }
    r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_GetQueueInfo(0x%04d) #4", h);
    return r;
}
