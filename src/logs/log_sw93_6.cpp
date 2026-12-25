// logs.dll: NET_DP8_InitConnection, a new DirectPlay8 server or client connection.
#include <windows.h>
#include <objbase.h>
#include <string.h>

typedef unsigned long ulong;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

// IDirectPlay8Server, only the slots used here
struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual HRESULT __stdcall Initialize(void *context, void *handler, DWORD flags);    // +0x0c
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual HRESULT __stdcall Close(DWORD flags);                                       // +0x5c
};

// IDirectPlay8Client
struct IDP8Client {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual HRESULT __stdcall Initialize(void *context, void *handler, DWORD flags);    // +0x0c
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual HRESULT __stdcall Close(DWORD flags);                                       // +0x38
};

// IDirectPlay8Address
struct IDP8Address {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual HRESULT __stdcall SetSP(const GUID *sp);                                    // +0x34
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual HRESULT __stdcall AddComponent(const WCHAR *name, const void *data, DWORD size, DWORD type); // +0x48
};

// what the caller asks for
struct s_NetInit {
    int _00[5];
    int m_server;               // +0x14
    unsigned char m_host[0x104]; // +0x18
    int m_port;                 // +0x11c
    int _120;
};

struct s_NetConnection {
    int m_size;                 // +0x00
    int _04[2];
    void *m_user;               // +0x0c
    s_NetInit m_init;           // +0x10
    int m_isServer;             // +0x134
    int m_138;                  // +0x138
    IDP8Client *m_client;       // +0x13c
    IDP8Server *m_server;       // +0x140
    IDP8Address *m_hostAddr;    // +0x144
    int m_hasHost;              // +0x148
    IDP8Address *m_devAddr[10]; // +0x14c
    ulong m_numAddr;            // +0x174
    int _178[11];
    int m_1a4;                  // +0x1a4
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    s_NetConnection *m_conn;    // +0x08
    ulong m_id;                 // +0x0c
    int _10;
    int m_14;                   // +0x14
    s_NetMutex *m_mutex;        // +0x18
};

extern HANDLE g_110cb9f0;
extern int g_10efcdf8;
extern s_NetMutex *g_10efcdfc;
extern int g_10efce00;
extern GUID g_10161108;         // IID_IDirectPlay8Server
extern GUID g_10161118;         // IID_IDirectPlay8Client
extern GUID g_10161128;         // CLSID_DirectPlay8Server
extern GUID g_10161138;         // CLSID_DirectPlay8Client
extern GUID g_10161148;         // IID_IDirectPlay8Address
extern GUID g_10161158;         // CLSID_DirectPlay8Address
extern GUID g_101610f8;         // CLSID_DP8SP_TCPIP

HRESULT WINAPI LOG_10093a50(void *context, DWORD type, void *msg); // 0x10093a50
ulong LOG_100990d0(); // 0x100990d0
void NET_Trace(char *fmt, ...); // 0x100e8a60
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
void LOG_10130670(void *p, int n); // 0x10130670
int LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
s_NetMutex *LOG_101309c0(int a); // 0x101309c0
void LOG_101309e0(s_NetMutex *m); // 0x101309e0
int LOG_10130cc0(unsigned short *d, unsigned char *s); // 0x10130cc0

// STUB: LOGS 0x10095cc0 order of the two stack buffers, compares against the zero register; emutest OK
ulong LOG_10095cc0(s_NetInit *init, void *user, ulong *out)
{
    WCHAR wszHost[16];
    char szName[32];
    ulong r;
    if (!g_10efce00)
        return 9;
    NET_Trace("NET_DP8_InitConnection()");
    s_NetConnection *c = (s_NetConnection *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetConnection));
    if (!c) {
        NET_Trace("!NET_DP8_InitConnection() #1");
        return 6;
    }
    s_NetHandle *h = (s_NetHandle *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetHandle));
    if (!h) {
        r = 6;
        NET_Trace("!NET_DP8_InitConnection() #2");
        goto fail;
    }
    LOG_10130670(c, sizeof(s_NetConnection));
    c->m_size = sizeof(s_NetConnection);
    LOG_10130640(h, 1, sizeof(s_NetHandle), 0);
    h->m_size = sizeof(s_NetHandle);
    h->m_id = LOG_100990d0();
    h->m_14 = 1;
    LOG_101307d0(szName, "connection 0x%x", h->m_id);
    h->m_mutex = LOG_101309c0(0);
    if (!h->m_mutex) {
        r = 8;
        NET_Trace("!NET_DP8_InitConnection() #3");
        goto fail;
    }
    c->m_init = *init;
    c->m_user = user;
    c->m_isServer = init->m_server;
    c->m_138 = 0;
    c->m_hasHost = 0;
    c->m_1a4 = 400;
    if (init->m_server) {
        NET_Trace("NET_DP8_InitConnection() - Creating CLSID_DirectPlay8Server");
        if (CoCreateInstance(g_10161128, 0, 1, g_10161108, (void **)&c->m_server) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #4");
            goto fail;
        }
        NET_Trace("NET_DP8_InitConnection() - Server->Initialize()");
        if (c->m_server->Initialize((void *)h->m_id, LOG_10093a50, 0) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #5");
            goto fail;
        }
        c->m_hostAddr = 0;
    } else {
        NET_Trace("NET_DP8_InitConnection() - Creating CLSID_DirectPlay8Client");
        if (CoCreateInstance(g_10161138, 0, 1, g_10161118, (void **)&c->m_client) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #6");
            goto fail;
        }
        NET_Trace("NET_DP8_InitConnection() - Client->Initialize()");
        if (c->m_client->Initialize((void *)h->m_id, LOG_10093a50, 0) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #7");
            goto fail;
        }
        NET_Trace("NET_DP8_InitConnection() - Creating CLSID_DirectPlay8Address (host)");
        if (CoCreateInstance(g_10161158, 0, 0x17, g_10161148, (void **)&c->m_hostAddr) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #8");
            goto failAddr;
        }
        if (c->m_hostAddr->SetSP(&g_101610f8) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #9");
            goto failAddr;
        }
        if (init->m_host[0])
            c->m_hasHost = 1;
        int len = LOG_10130cc0(wszHost, init->m_host) + 1;
        NET_Trace("NET_DP8_InitConnection() - HostAddress->AddComponent(IP)");
        if (c->m_hostAddr->AddComponent(L"hostname", wszHost, len * 2, 1) < 0) {
            r = 0xff;
            NET_Trace("!NET_DP8_InitConnection() #10");
            goto failAddr;
        }
        if (init->m_port) {
            NET_Trace("NET_DP8_InitConnection() - HostAddress->AddComponent(PORT)");
            if (c->m_hostAddr->AddComponent(L"port", &init->m_port, 4, 2) < 0) {
                r = 0xff;
                NET_Trace("!NET_DP8_InitConnection() #11");
                goto failAddr;
            }
        }
    }
    NET_Trace("NET_DP8_InitConnection() - Creating CLSID_DirectPlay8Address (device)");
    if (CoCreateInstance(g_10161158, 0, 0x17, g_10161148, (void **)&c->m_devAddr[0]) < 0) {
        r = 0xff;
        NET_Trace("!NET_DP8_InitConnection() #12");
        goto failAddr;
    }
    c->m_numAddr = 1;
    NET_Trace("NET_DP8_InitConnection() - DeviceAddress[0]->SetSP(CLSID_DP8SP_TCPIP)");
    if (c->m_devAddr[0]->SetSP(&g_101610f8) < 0) {
        r = 0xff;
        NET_Trace("!NET_DP8_InitConnection() #13");
        goto failAddr;
    }
    if (!g_10efce00)
        r = 9;
    else
        r = LOG_10130970(g_10efcdfc, -1);
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_InitConnection() #14");
        goto failAddr;
    }
    h->m_size = sizeof(s_NetHandle);
    h->m_conn = c;
    h->m_next = (s_NetHandle *)g_10efcdf8;
    g_10efcdf8 = (int)h;
    if (g_10efce00)
        LOG_101309a0(g_10efcdfc);
    *out = h->m_id;
    NET_Trace("NET_DP8_InitConnection() #15");
    return 0;

failAddr:
    {
        if (c->m_isServer)
            c->m_server->Close(0);
        else
            c->m_client->Close(0);
        for (ulong i = 0; i < c->m_numAddr; i++)
            c->m_devAddr[i]->Release();
        c->m_numAddr = 0;
    }
fail:
    if (h->m_mutex)
        LOG_101309e0(h->m_mutex);
    if (h)
        HeapFree(g_110cb9f0, 0, h);
    if (c->m_hostAddr)
        c->m_hostAddr->Release();
    HeapFree(g_110cb9f0, 0, c);
    NET_Trace("!NET_DP8_InitConnection() ##");
    return r;
}
