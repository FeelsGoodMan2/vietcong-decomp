// logs.dll: DirectPlay8 session handling: enumerating, creating, sending, changing address and parameters.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_DpnAppDesc {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    GUID m_instance;            // +0x08
    GUID m_application;         // +0x18
    ulong m_maxPlayers;         // +0x28
    ulong m_curPlayers;         // +0x2c
    WCHAR *m_name;              // +0x30
    int _34[5];
};

struct s_DpnSpCaps {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    ulong m_numThreads;         // +0x08
    ulong m_enumCount;          // +0x0c
    ulong m_enumRetry;          // +0x10
    ulong m_enumTimeout;        // +0x14
    ulong m_18;
    ulong m_1c;
    ulong m_20;
};

struct s_DpnBuffer {
    ulong m_size;
    void *m_data;
};

struct IDP8Address {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual HRESULT __stdcall AddComponent(const WCHAR *name, const void *data, ulong size, ulong type); // +0x48
};

struct IDP8Client {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4();
    virtual HRESULT __stdcall EnumHosts(s_DpnAppDesc *desc, IDP8Address *host, IDP8Address *device, void *data,
        ulong size, ulong count, ulong retry, ulong timeout, void *context, ulong *async, ulong flags); // +0x14
    virtual HRESULT __stdcall CancelAsyncOperation(ulong async, ulong flags); // +0x18
    virtual void v7();
    virtual HRESULT __stdcall Send(s_DpnBuffer *buf, ulong n, ulong timeout, void *context, ulong *async, ulong flags); // +0x20
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual HRESULT __stdcall GetSPCaps(const GUID *sp, s_DpnSpCaps *caps, ulong flags); // +0x4c
};

struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual HRESULT __stdcall Host(s_DpnAppDesc *desc, IDP8Address **device, ulong numDevice, void *security,
        void *credentials, void *context, ulong flags); // +0x34
    virtual HRESULT __stdcall SendTo(ulong id, s_DpnBuffer *buf, ulong n, ulong timeout, void *context, ulong *async,
        ulong flags); // +0x38
};

struct s_Dp8Init {
    int _00;
    GUID m_application;         // +0x04
    int _14[68];
};

struct s_Dp8Node {
    int _00;
    ulong m_timeout;            // +0x04
    s_Dp8Node *m_next;          // +0x08
    void *m_id;                 // +0x0c
    ulong m_dpnid;              // +0x10
};

struct s_Dp8Conn {
    int m_size;                 // +0x00
    ulong m_flags;              // +0x04
    ulong m_hash;               // +0x08
    void *m_user;               // +0x0c
    s_Dp8Init m_init;           // +0x10
    int m_isServer;             // +0x134
    int m_joined;               // +0x138
    IDP8Client *m_client;       // +0x13c
    IDP8Server *m_server;       // +0x140
    IDP8Address *m_hostAddr;    // +0x144
    int m_hasHost;              // +0x148
    IDP8Address *m_devAddr[10]; // +0x14c
    ulong m_numAddr;            // +0x174
    int _178;
    s_Dp8Node *m_nodes;         // +0x17c
    int _180[8];
    ulong m_enum;               // +0x1a0
    ulong m_timeout;            // +0x1a4
};

struct s_NetInit {
    int _00[5];
    int m_server;               // +0x14
    unsigned char m_host[0x104]; // +0x18
    int m_port;                 // +0x11c
};

struct s_NetGameCreate {
    int _00;
    ulong m_port;               // +0x04
    unsigned char *m_name;      // +0x08
    int _0c;
    unsigned char *m_password;  // +0x10
    int _14[2];
    ulong m_maxPlayers;         // +0x1c
};

struct s_NetGameParams {
    int _00;
    unsigned char *m_password;  // +0x04
};

extern int g_10efce00;
extern GUID g_101610f8;         // CLSID_DP8SP_TCPIP

void NET_Trace(char *fmt, ...); // 0x100e8a60
void LG(ulong lvl, char *fmt, ...); // 0x10138220
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
int LOG_10130cc0(unsigned short *d, unsigned char *s); // 0x10130cc0
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
uint LOG_10092c10(void *h, int lock, s_Dp8Conn *out); // 0x10092c10
uint LOG_10093020(void *h); // 0x10093020
uint LOG_100947b0(void *h); // 0x100947b0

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

static inline ulong DP8_Hash(unsigned char *s)
{
    ulong v = LOG_1012efe0((char *)s);
    __asm {
        xor ebx, ebx
        mov esi, s
        mov eax, ebx
        mov ecx, v
    next:
        lodsb
        rol ebx, 5
        and al, 0x7f
        add ebx, eax
        loop next
        mov v, ebx
    }
    return v;
}

// FUNCTION: LOGS 0x10094440
uint LOG_10094440(void *h)
{
    ulong async = 0;
    NET_Trace("NET_DP8_EnumGames(0x%04d)", h);
    uint r = LOG_100947b0(h);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #1", h);
        return r;
    }
    r = LOG_10093020(h);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #2", h);
        return r;
    }
    s_Dp8Conn conn;
    r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #3", h);
        return r;
    }
    if (conn.m_isServer) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #4", h);
        return 5;
    }
    s_DpnSpCaps caps;
    s_DpnAppDesc desc;
    caps.m_size = sizeof(caps);
    NET_Trace("NET_DP8_EnumGames(0x%04d) - Client->GetSPCaps()", h);
    conn.m_client->GetSPCaps(&g_101610f8, &caps, 0);
    LOG_10130640(&desc, 1, sizeof(desc), 0);
    desc.m_size = sizeof(desc);
    desc.m_application = conn.m_init.m_application;
    HRESULT hr;
    if (conn.m_hasHost) {
        NET_Trace("NET_DP8_EnumGames(0x%04d) - Client->EnumHosts() #1", h);
        hr = conn.m_client->EnumHosts(&desc, conn.m_hostAddr, conn.m_devAddr[0], 0, 0, (ulong)-1, caps.m_enumRetry,
            caps.m_enumTimeout, h, &async, 0);
    } else {
        NET_Trace("NET_DP8_EnumGames(0x%04d) - Client->EnumHosts() #2", h);
        hr = conn.m_client->EnumHosts(&desc, 0, conn.m_devAddr[0], 0, 0, (ulong)-1, caps.m_enumRetry,
            caps.m_enumTimeout, h, &async, 0);
    }
    if (hr < 0) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #5", h);
        return 0xff;
    }
    s_Dp8Conn *c;
    r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #6", h);
        goto fail;
    }
    if (c->m_enum) {
        r = DP8_Unlock(h);
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #7", h);
        goto fail;
    }
    c->m_enum = async;
    r = DP8_Unlock(h);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #8", h);
        goto fail;
    }
    r = LOG_10092a40(h, 0);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGames(0x%04d) #9", h);
        goto fail;
    }
    NET_Trace("NET_DP8_EnumGames(0x%04d) #10", h);
    return r;
fail:
    if (async)
        conn.m_client->CancelAsyncOperation(async, 0);
    LOG_10092a40(h, 0);
    return r;
}

// FUNCTION: LOGS 0x100947b0
uint LOG_100947b0(void *h)
{
    NET_Trace("NET_DP8_EnumGamesStop(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_EnumGamesStop(0x%04d) #1", h);
        return r;
    }
    if (conn.m_enum) {
        NET_Trace("!NET_DP8_EnumGamesStop(0x%04d) - Client->CancelAsyncOperation()", h);
        conn.m_client->CancelAsyncOperation(conn.m_enum, 0);
        s_Dp8Conn *c;
        r = DP8_Lock(h, &c);
        if (!NET_OK(r)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_EnumGamesStop(0x%04d) #2", h);
            return r;
        }
        c->m_enum = 0;
        if (g_10efce00)
            LOG_10092a40(h, 1);
    }
    r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_EnumGamesStop(0x%04d) #3 ", h);
    return r;
}

static __forceinline uint DP8_FindNode(void *h, void *id, s_Dp8Node *out)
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
    r = DP8_Unlock(h);
    return r;
}

// FUNCTION: LOGS 0x100948f0
uint LOG_100948f0(void *h, void *player, void *data, ulong len, ulong flags, void *context)
{
    ulong timeout = 0;
    ulong send = 0;
    NET_Trace("NET_DP8_SendMessage(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_SendMessage(0x%04d) #1", h);
        return r;
    }
    if (flags & 0x1000) {
        send = 4;
        flags |= 1;
    }
    if (flags & 1)
        send |= 8;
    else
        send |= 0x10;
    s_DpnBuffer buf;
    buf.m_size = len;
    buf.m_data = data;
    ulong async;
    if (conn.m_isServer) {
        ulong id;
        s_Dp8Node node;
        if (player == (void *)3) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_SendMessage(0x%04d) #2", h);
            return 5;
        }
        if (player == (void *)1)
            id = 0;
        else {
            r = DP8_FindNode(h, player, &node);
            if (!NET_OK(r)) {
                LOG_10092a40(h, 0);
                NET_Trace("!NET_DP8_SendMessage(0x%04d) #3", h);
                return r;
            }
            id = node.m_dpnid;
        }
        if (flags & 1) {
            if (flags & 2)
                send |= 0x10;
            if (flags & 4)
                timeout = conn.m_timeout;
        } else
            timeout = node.m_timeout;
        NET_Trace("NET_DP8_SendMessage(0x%04d) - Server->SendTo()", h);
        if (conn.m_server->SendTo(id, &buf, 1, timeout, context, &async, send) < 0) {
            NET_Trace("!NET_DP8_SendMessage(0x%04d) #6", h);
            r = 0xff;
            goto done;
        }
    } else {
        if (player != (void *)3) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_SendMessage(0x%04d) #4", h);
            return 5;
        }
        if (flags & 1) {
            if (flags & 2)
                send |= 0x10;
            if (flags & 4)
                timeout = conn.m_timeout;
        } else
            timeout = conn.m_timeout;
        NET_Trace("NET_DP8_SendMessage(0x%04d) - Client->Send()", h);
        if (conn.m_client->Send(&buf, 1, timeout, context, &async, send) < 0) {
            NET_Trace("!NET_DP8_SendMessage(0x%04d) #5", h);
            r = 0xff;
            goto done;
        }
    }
done:
    if (NET_OK(r))
        r = LOG_10092a40(h, 0);
    else
        LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_SendMessage(0x%04d) #7", h);
    return r;
}

// FUNCTION: LOGS 0x10094c40
uint LOG_10094c40(void *h, s_NetInit *a)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_ChangeAddress(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_ChangeAddress(0x%04d) #1", h);
        return r;
    }
    s_Dp8Conn *c;
    r = DP8_Lock(h, &c);
    if (NET_OK(r)) {
        if (a->m_host[0])
            c->m_hasHost = 1;
        else
            c->m_hasHost = 0;
        if (g_10efce00)
            LOG_10092a40(h, 1);
    }
    WCHAR host[16];
    int n = LOG_10130cc0(host, a->m_host) + 1;
    NET_Trace("NET_DP8_ChangeAddress(0x%04d) - HostAddress->AddComponent(IP)", h);
    if (conn.m_hostAddr->AddComponent(L"hostname", host, n * 2, 1) < 0) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_ChangeAddress(0x%04d) #2", h);
        return 0xff;
    }
    if (a->m_port) {
        ulong port = a->m_port;
        NET_Trace("NET_DP8_ChangeAddress(0x%04d) - HostAddress->AddComponent(PORT)", h);
        if (conn.m_hostAddr->AddComponent(L"port", &port, 4, 2) < 0) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_ChangeAddress(0x%04d) #3", h);
            return 0xff;
        }
    }
    r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_ChangeAddress(0x%04d) #4", h);
    return r;
}

// STUB: LOGS 0x10094e20 asm password hash written; stack slot of port differs
uint LOG_10094e20(void *h, s_NetGameCreate *g)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_CreateGame(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_CreateGame(0x%04d) #1", h);
        return r;
    }
    if (!conn.m_isServer) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_CreateGame(0x%04d) #2", h);
        return 9;
    }
    s_DpnAppDesc desc;
    WCHAR name[62];
    LOG_10130640(&desc, 1, sizeof(desc), 0);
    desc.m_size = sizeof(desc);
    desc.m_flags = 1;
    desc.m_application = conn.m_init.m_application;
    desc.m_maxPlayers = g->m_maxPlayers;
    LOG_10130cc0(name, g->m_name);
    desc.m_name = name;
    if (g->m_port) {
        ulong port = g->m_port;
        NET_Trace("NET_DP8_CreateGame(0x%04d) - DeviceAddress[0]->AddComponent(PORT)", h);
        if (conn.m_devAddr[0]->AddComponent(L"port", &port, 4, 2) < 0) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CreateGame(0x%04d) #3", h);
            return 0x102;
        }
    }
    NET_Trace("NET_DP8_CreateGame(0x%04d) - Server->Host()", h);
    if (conn.m_server->Host(&desc, conn.m_devAddr, conn.m_numAddr, 0, 0, h, 0) < 0)
        r = 0xff;
    else {
        s_Dp8Conn *c;
        r = DP8_Lock(h, &c);
        if (!NET_OK(r)) {
            LOG_10092a40(h, 0);
            NET_Trace("!NET_DP8_CreateGame(0x%04d) #4", h);
            return r;
        }
        c->m_joined = 1;
        if (g->m_password && *g->m_password) {
            c->m_flags |= 1;
            c->m_hash = DP8_Hash(g->m_password);
        } else
            c->m_flags &= ~1;
        r = DP8_Unlock(h);
    }
    LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_CreateGame(0x%04d) #6", h);
    return r;
}

// FUNCTION: LOGS 0x100950c0
uint LOG_100950c0(void *h, s_NetGameParams *p)
{
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_ChangeGameParams(0x%04d)", h);
    s_Dp8Conn conn;
    uint r = LOG_10092c10(h, 1, &conn);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_ChangeGameParams(0x%04d) #1", h);
        return r;
    }
    s_Dp8Conn *c;
    r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_ChangeGameParams(0x%04d) #2", h);
        return r;
    }
    if (!c->m_isServer) {
        if (g_10efce00)
            LOG_10092a40(h, 1);
        LOG_10092a40(h, 0);
        NET_Trace("!NET_DP8_ChangeGameParams(0x%04d) #3", h);
        return 7;
    }
    if (p->m_password && *p->m_password) {
        c->m_flags |= 1;
        c->m_hash = DP8_Hash(p->m_password);
    } else {
        c->m_flags &= ~1;
        c->m_hash = 0;
    }
    if (g_10efce00)
        LOG_10092a40(h, 1);
    r = LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_ChangeGameParams(0x%04d) #4", h);
    return r;
}
