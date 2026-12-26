// logs.dll: NET_DP8_GetClientAddress, host name and port of a connected client from its DirectPlay address URL.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct IDP8Address {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9();
    virtual HRESULT __stdcall GetURLA(char *url, ulong *size);  // +0x28
};

struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9();
    virtual HRESULT __stdcall GetClientAddress(ulong id, IDP8Address **addr, ulong flags); // +0x28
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
    void *m_client;             // +0x13c
    IDP8Server *m_server;       // +0x140
    int _144[14];
    s_Dp8Node *m_nodes;         // +0x17c
};

struct s_NetAddress {
    int _00;
    int m_port;                 // +0x04
    char *m_host;               // +0x08
    uint m_hostSize;            // +0x0c
};

extern int g_10efce00;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
int LOG_1012efe0(char *s); // 0x1012efe0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
uint LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
int LOG_10130810(int *out, char *s); // 0x10130810
int LOG_10130900(char *d, char *s, char *sep); // 0x10130900
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40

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

// STUB: LOGS 0x10096a10 register allocation (a zero register in ours, h in ebx in the original)
uint LOG_10096a10(void *h, void *player, s_NetAddress *a)
{
    ulong size = 0x104;
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_GetClientAddress(0x%04d)", h);
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #1", h);
        return r;
    }
    if (!c->m_isServer) {
        if (g_10efce00)
            LOG_10092a40(h, 1);
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #2", h);
        return 7;
    }
    s_Dp8Node node;
    r = DP8_GetNode(h, player, &node);
    if (!NET_OK(r)) {
        if (g_10efce00)
            LOG_10092a40(h, 1);
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #3", h);
        return r;
    }
    NET_Trace("NET_DP8_GetClientAddress(0x%04d) - Server->GetClientAddress()", h);
    IDP8Address *addr;
    if (c->m_server->GetClientAddress(node.m_dpnid, &addr, 0) < 0) {
        if (g_10efce00)
            LOG_10092a40(h, 1);
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #4", h);
        return 0x119;
    }
    NET_Trace("NET_DP8_GetClientAddress(0x%04d) - pAddress->GetURLA()", h);
    char url[0x104];
    HRESULT hr = addr->GetURLA(url, &size);
    if (g_10efce00)
        LOG_10092a40(h, 1);
    if (hr < 0) {
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #5", h);
        return 0x119;
    }
    addr->Release();
    if ((uint)LOG_1012efe0(url) < 0xe) {
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #6", h);
        return 0x119;
    }
    char *s = url + 0xe;
    uint n = LOG_10130900(s, s, ";=");
    if (!n || (n & 1)) {
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #7", h);
        return 0x119;
    }
    int found;
    uint i;
    uint count = n >> 1;
    for (i = 0, found = 0; i < count; i++) {
        LOG_1012f0a0(s);
        if (!LOG_101306e0(s, "HOSTNAME")) {
            s += LOG_1012efe0(s) + 1;
            uint len = LOG_1012efe0(s);
            if (!a->m_host || a->m_hostSize < len + 1) {
                a->m_hostSize = len + 1;
                NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #8", h);
                return 0xa;
            }
            LOG_101306a0(a->m_host, s);
            found |= 1;
        } else if (!LOG_101306e0(s, "PORT")) {
            s += LOG_1012efe0(s) + 1;
            if (LOG_10130810(&a->m_port, s)) {
                NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #9", h);
                return 0x119;
            }
            found |= 2;
        } else
            s += LOG_1012efe0(s) + 1;
        s += LOG_1012efe0(s) + 1;
    }
    if (found != 3) {
        NET_Trace("!NET_DP8_GetClientAddress(0x%04d) #10", h);
        return 0x119;
    }
    NET_Trace("NET_DP8_GetClientAddress(0x%04d) #11", h);
    return 0;
}
