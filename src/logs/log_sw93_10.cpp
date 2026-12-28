// logs.dll: NET_DP8_JoinGame, joining one of the found sessions.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetProvider;
struct s_NetEvent;

struct IDP8Address {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
};

// DPN_APPLICATION_DESC
struct s_Dp8AppDesc {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    GUID m_instance;            // +0x08
    GUID m_application;         // +0x18
    ulong m_maxPlayers;         // +0x28
    ulong m_curPlayers;         // +0x2c
    int _30[6];
};

struct IDP8Client {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual HRESULT __stdcall Connect(s_Dp8AppDesc *desc, IDP8Address *host, IDP8Address *device, void *security, void *credentials,
                                      void *data, ulong size, void *context, void **async, ulong flags); // +0x1c
};

// session found on the network
struct s_Dp8Host {
    int _00;
    s_Dp8Host *m_next;          // +0x04
    void *m_id;                 // +0x08
    GUID m_instance;            // +0x0c
    IDP8Address *m_address;     // +0x1c
    int _20[2];
};

struct s_Dp8Init {
    int _00;
    GUID m_application;         // +0x04
    int _14[68];
};

struct s_Dp8Conn {
    int m_size;                 // +0x00
    int _04[2];
    void *m_user;               // +0x0c
    s_Dp8Init m_init;           // +0x10
    int m_isServer;             // +0x134
    int m_joined;               // +0x138
    IDP8Client *m_client;       // +0x13c
    void *m_server;             // +0x140
    IDP8Address *m_hostAddr;    // +0x144
    int m_hasHost;              // +0x148
    IDP8Address *m_devAddr[10]; // +0x14c
    ulong m_numAddr;            // +0x174
    int _178[8];
    s_Dp8Host *m_hosts;         // +0x198
    int _19c[3];
};

struct t_NetGameInit {
    int _00[4];
    char *m_password;           // +0x10
};

extern int g_10efce00;

uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
ulong LOG_10099100(); // 0x10099100
uint LOG_100991b0(ulong id, void *data, int size); // 0x100991b0
uint LOG_10099280(ulong id, void *data, int *size); // 0x10099280
void LOG_10099360(ulong id); // 0x10099360
void NET_Trace(char *fmt, ...); // 0x100e8a60
void LG(ulong lvl, char *fmt, ...); // 0x10138220
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130a00(s_NetEvent *e, int t); // 0x10130a00
s_NetEvent *LOG_10130a80(int a); // 0x10130a80
void LOG_10130a90(s_NetEvent *e); // 0x10130a90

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

static inline uint DP8_GetHost(void *h, void *id, s_Dp8Host *out)
{
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Host *p;
    for (p = c->m_hosts; p; p = p->m_next)
        if (p->m_id == id)
            goto found;
    if (g_10efce00)
        LOG_10092a40(h, 1);
    return 3;
found:
    *out = *p;
    return DP8_Unlock(h);
}

static __forceinline ulong DP8_Hash(char *s)
{
    ulong v = LOG_1012efe0(s);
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

// STUB: LOGS 0x10095260 asm password hash written; registers differ
uint LOG_10095260(s_NetProvider *h, void *id, t_NetGameInit *g)
{
    s_Dp8Conn *c = 0;
    int locked = 0;
    ulong async = 0;
    if (!g_10efce00)
        return 9;
    s_NetEvent *ev = 0;
    NET_Trace("NET_DP8_JoinGame(0x%04d)", h);
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #1", h);
        return r;
    }
    s_Dp8Host host;
    s_Dp8Conn conn;
    s_Dp8AppDesc desc;
    ulong hash;
    int res[1];
    int size;
    void *handle;
    if (c->m_isServer) {
        r = 5;
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #2", h);
        goto unlock;
    }
    conn = *c;
    r = DP8_GetHost(h, id, &host);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #3", h);
        goto unlock;
    }
    host.m_address->AddRef();
    r = LOG_100928d0(h, 0);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #4", h);
        goto release;
    }
    locked = 1;
    r = DP8_Unlock(h);
    c = 0;
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #5", h);
        goto release;
    }
    LOG_10130640(&desc, 1, sizeof(desc), 0);
    desc.m_size = sizeof(desc);
    desc.m_application = conn.m_init.m_application;
    desc.m_instance = host.m_instance;
    LOG_10130670(&hash, 4);
    {
        if (g->m_password && *g->m_password)
            hash = DP8_Hash(g->m_password);
    }
    ev = LOG_10130a80(0);
    if (!ev) {
        r = 8;
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #6", h);
        goto release;
    }
    async = LOG_10099100();
    if (!async) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #7", h);
        goto release;
    }
    r = LOG_100991b0(async, res, 8);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #8", h);
        goto release;
    }
    NET_Trace("!NET_DP8_JoinGame(0x%04d) - Client->Connect()", h);
    {
        HRESULT hr = conn.m_client->Connect(&desc, host.m_address, conn.m_devAddr[0], 0, 0, &hash, 4, (void *)async, &handle, 0);
        if (hr != 0x15800e && hr != 0x80158150) {
            r = hr < 0 ? 0xff : 0;
            NET_Trace("!NET_DP8_JoinGame(0x%04d) #9", h);
            goto release;
        }
    }
    r = LOG_10130a00(ev, 10000);
    if (r) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #10", h);
        goto release;
    }
    size = 8;
    r = LOG_10099280(async, res, &size);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #11", h);
        goto release;
    }
    r = res[0];
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #12", h);
        goto release;
    }
    locked = 0;
    r = LOG_10092a40(h, 0);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #13", h);
        goto release;
    }
    r = LOG_100928d0(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_JoinGame(0x%04d) #14", h);
        goto release;
    }
    c->m_joined = 1;
    NET_Trace("NET_DP8_JoinGame(0x%04d) #15", h);
    r = 0;
release:
    if (host.m_address)
        host.m_address->Release();
unlock:
    if (c && g_10efce00)
        LOG_10092a40(h, 1);
    if (ev)
        LOG_10130a90(ev);
    if (async)
        LOG_10099360(async);
    if (locked)
        LOG_10092a40(h, 0);
    NET_Trace("NET_DP8_JoinGame(0x%04d) ##", h);
    return r;
}
