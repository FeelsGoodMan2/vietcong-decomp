// logs.dll: DirectPlay8 connection handles: references, player list, settings, game info strings, closing.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

struct IDP8Address {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
};

struct s_DPN_CAPS {
    ulong dwSize;                       // +0x00
    ulong dwFlags;                      // +0x04
    ulong dwConnectTimeout;             // +0x08
    ulong dwConnectRetries;             // +0x0c
    ulong dwTimeoutUntilKeepAlive;      // +0x10
};

struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22();
    virtual HRESULT __stdcall Close(ulong flags);                       // +0x5c
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual HRESULT __stdcall SetCaps(s_DPN_CAPS *caps, ulong flags);   // +0x74
};

struct IDP8Client {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual HRESULT __stdcall Close(ulong flags);                       // +0x38
    virtual void v15(); virtual void v16();
    virtual HRESULT __stdcall SetCaps(s_DPN_CAPS *caps, ulong flags);   // +0x44
};

struct s_Dp8Player {
    int m_size;                 // +0x00
    s_Dp8Player *m_next;        // +0x04
    void *m_id;                 // +0x08
    GUID m_guid;                // +0x0c
    IDP8Address *m_addr;        // +0x1c
    ulong m_dataSize;           // +0x20
    void *m_data;               // +0x24
};

struct s_Dp8Node {
    int _00[2];
    s_Dp8Node *m_next;          // +0x08
    void *m_id;                 // +0x0c
};

struct s_Dp8Conn {
    int _00[0x134 / 4];
    int m_isServer;             // +0x134
    int _138;
    IDP8Client *m_client;       // +0x13c
    IDP8Server *m_server;       // +0x140
    IDP8Address *m_hostAddr;    // +0x144
    int _148;
    IDP8Address *m_devAddr[10]; // +0x14c
    ulong m_numAddr;            // +0x174
    int _178;
    s_Dp8Node *m_nodes;         // +0x17c
    int m_numNodes;             // +0x180
    void *m_184;                // +0x184
    void *m_188;                // +0x188
    void *m_18c;                // +0x18c
    void *m_190;                // +0x190
    int _194;
    s_Dp8Player *m_players;     // +0x198
    int m_numPlayers;           // +0x19c
    int _1a0[2];
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    s_Dp8Conn *m_conn;          // +0x08
    void *m_id;                 // +0x0c
    ulong m_owner;              // +0x10
    int m_refs;                 // +0x14
    s_NetMutex *m_mutex;        // +0x18
};

struct s_NetTimeouts {
    ulong m_keepAlive;          // +0x00
    ulong m_timeout;            // +0x04
    ulong m_retries;            // +0x08
};

extern HANDLE g_110cb9f0;
extern int g_10efcdf8;
extern s_NetMutex *g_10efcdfc;
extern int g_10efce00;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void NET_Trace(char *fmt, ...); // 0x100e8a60
uint LOG_10093100(void *h, void *id, void *dst, ulong *size); // 0x10093100
uint LOG_100957b0(void *h); // 0x100957b0
ulong LOG_100990d0(); // 0x100990d0
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
void LOG_10130670(void *p, ulong n); // 0x10130670
uint LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
int LOG_10130810(int *out, char *s); // 0x10130810
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_101309e0(s_NetMutex *m); // 0x101309e0
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
uint LOG_10093020(void *h); // 0x10093020
uint LOG_10093760(void *h); // 0x10093760

static inline uint NET_LockList()
{
    if (!g_10efce00)
        return 9;
    return LOG_10130970(g_10efcdfc, -1);
}

static inline uint NET_UnlockList()
{
    if (!g_10efce00)
        return 9;
    return LOG_101309a0(g_10efcdfc);
}

static inline uint NET_DP8_LockConnection(void *h, s_Dp8Conn **out)
{
    if (!out) {
        LG(5, "!NET_DP8_LockConnection: #1");
        return 5;
    }
    return LOG_100928d0(h, out);
}

static inline uint NET_DP8_Unlock(void *h)
{
    if (!g_10efce00)
        return 9;
    return LOG_10092a40(h, 1);
}

// FUNCTION: LOGS 0x100928d0
uint LOG_100928d0(void *h, s_Dp8Conn **out)
{
    uint r = NET_LockList();
    if (!NET_OK(r)) {
        LG(5, "!NET_DP8_AddReference: #1");
        return r;
    }
    s_NetHandle *p;
    for (p = (s_NetHandle *)g_10efcdf8; p; p = p->m_next) {
        if (p->m_id == h)
            goto found;
    }
    if (g_10efce00)
        LOG_101309a0(g_10efcdfc);
    LG(5, "!NET_DP8_AddReference: #4");
    return 3;
found:
    if (p->m_owner && p->m_owner != GetCurrentThreadId()) {
        LG(5, "!NET_DP8_AddReference: connection is closing.");
        if (g_10efce00)
            LOG_101309a0(g_10efcdfc);
        return 0x10a;
    }
    p->m_refs++;
    r = NET_UnlockList();
    if (!NET_OK(r)) {
        LG(5, "!NET_DP8_AddReference: #2");
        return r;
    }
    if (out) {
        r = LOG_10130970(p->m_mutex, -1);
        if (!NET_OK(r)) {
            LG(5, "!NET_DP8_AddReference: #3");
            return r;
        }
        *out = p->m_conn;
    }
    return r;
}

// FUNCTION: LOGS 0x10092a40
uint LOG_10092a40(void *h, int a)
{
    uint r2 = 0;
    uint r = NET_LockList();
    if (!NET_OK(r)) {
        LG(5, "!NET_DP8_SubReference: #1");
        return r;
    }
    s_NetHandle *p;
    for (p = (s_NetHandle *)g_10efcdf8; p; p = p->m_next) {
        if (p->m_id == h)
            goto found;
    }
    if (g_10efce00)
        LOG_101309a0(g_10efcdfc);
    LG(5, "!NET_DP8_SubReference: #3");
    return 3;
found:
    if (p->m_owner && p->m_owner != GetCurrentThreadId()) {
        LG(5, "!NET_DP8_SubReference: FATAL ERROR - This situation is not intend");
        if (g_10efce00)
            LOG_101309a0(g_10efcdfc);
        return 0x10a;
    }
    if (a) {
        r2 = LOG_101309a0(p->m_mutex);
        if (!NET_OK(r2))
            LG(5, "!NET_DP8_SubReference: #2 W_MutexUnlock");
    }
    if (!p->m_refs) {
        LG(5, "NET_DP8_SubReference: record's ReferenceCount is already 0");
        if (g_10efce00)
            LOG_101309a0(g_10efcdfc);
        return 0;
    }
    if (--p->m_refs == 0) {
        p->m_owner = GetCurrentThreadId();
        p->m_refs++;
        r = NET_UnlockList();
        if (!NET_OK(r))
            return r;
        r = LOG_10093760(h);
    } else
        r = NET_UnlockList();
    if (r)
        return r;
    return r2;
}

// FUNCTION: LOGS 0x10092c10
uint LOG_10092c10(void *h, int lock, s_Dp8Conn *out)
{
    s_Dp8Conn *c;
    uint r = NET_DP8_LockConnection(h, &c);
    if (!NET_OK(r)) {
        LG(5, "!NET_DP8_GetConnectionCopy: #1");
        return r;
    }
    if (lock) {
        r = LOG_100928d0(h, 0);
        if (!NET_OK(r)) {
            LG(5, "!NET_DP8_GetConnectionCopy: #2");
            if (g_10efce00)
                LOG_10092a40(h, 1);
            return r;
        }
    }
    *out = *c;
    r = NET_DP8_Unlock(h);
    if (!NET_OK(r)) {
        if (lock) {
            LG(5, "!NET_DP8_GetConnectionCopy: #3");
            LOG_10092a40(h, 0);
        }
    }
    return r;
}

// FUNCTION: LOGS 0x10092d30
uint LOG_10092d30(void *h, void *id)
{
    s_Dp8Conn *c;
    uint r = NET_DP8_LockConnection(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Node *prev = 0;
    s_Dp8Node *n;
    for (n = c->m_nodes; n; prev = n, n = n->m_next) {
        if (n->m_id == id)
            goto found;
    }
    if (g_10efce00)
        LOG_10092a40(h, 1);
    return 3;
found:
    if (!prev)
        c->m_nodes = n->m_next;
    else
        prev->m_next = n->m_next;
    c->m_numNodes--;
    if (n)
        HeapFree(g_110cb9f0, 0, n);
    return NET_DP8_Unlock(h);
}

static inline void *DP8_Alloc(ulong size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

static inline void DP8_Free(void *p)
{
    HeapFree(g_110cb9f0, 0, p);
}

// FUNCTION: LOGS 0x10092e10
uint LOG_10092e10(void *h, s_Dp8Player *src, void **id)
{
    s_Dp8Conn *c;
    uint r = NET_DP8_LockConnection(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Player *p;
    for (p = c->m_players; p; p = p->m_next) {
        if (!memcmp(&p->m_guid, &src->m_guid, sizeof(GUID))) {
            if (p->m_data) {
                DP8_Free(p->m_data);
                p->m_data = 0;
                p->m_dataSize = 0;
            }
            if (src->m_dataSize && src->m_data) {
                p->m_data = DP8_Alloc(src->m_dataSize);
                if (p->m_data) {
                    p->m_dataSize = src->m_dataSize;
                    LOG_1012ef80(p->m_data, src->m_data, p->m_dataSize);
                }
            }
            NET_DP8_Unlock(h);
            return 1;
        }
    }
    p = (s_Dp8Player *)DP8_Alloc(sizeof(s_Dp8Player));
    if (!p) {
        NET_DP8_Unlock(h);
        return 6;
    }
    LOG_10130640(p, 1, sizeof(s_Dp8Player), 0);
    p->m_size = sizeof(s_Dp8Player);
    p->m_id = (void *)LOG_100990d0();
    p->m_guid = src->m_guid;
    p->m_addr = src->m_addr;
    if (src->m_dataSize && src->m_data) {
        p->m_data = DP8_Alloc(src->m_dataSize);
        if (p->m_data) {
            p->m_dataSize = src->m_dataSize;
            LOG_1012ef80(p->m_data, src->m_data, p->m_dataSize);
        }
    }
    p->m_next = c->m_players;
    c->m_players = p;
    c->m_numPlayers++;
    *id = p->m_id;
    r = NET_DP8_Unlock(h);
    src->m_addr->AddRef();
    return r;
}

// FUNCTION: LOGS 0x10093020
uint LOG_10093020(void *h)
{
    s_Dp8Conn *c;
    uint r = NET_DP8_LockConnection(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Player *next;
    for (s_Dp8Player *p = c->m_players; p; p = next) {
        next = p->m_next;
        if (p->m_addr)
            p->m_addr->Release();
        if (p->m_data) {
            HeapFree(g_110cb9f0, 0, p->m_data);
            p->m_data = 0;
        }
        if (p)
            HeapFree(g_110cb9f0, 0, p);
    }
    c->m_numPlayers = 0;
    c->m_players = 0;
    return NET_DP8_Unlock(h);
}

// FUNCTION: LOGS 0x100931f0
uint LOG_100931f0(void *h, s_NetTimeouts *t)
{
    s_Dp8Conn *c;
    uint r = NET_DP8_LockConnection(h, &c);
    if (!NET_OK(r))
        return r;
    NET_Trace("NET_DP8_SetSettings(0x%04d)", h);
    s_DPN_CAPS caps;
    LOG_10130670(&caps, sizeof(caps));
    caps.dwSize = sizeof(caps);
    caps.dwConnectTimeout = t->m_timeout;
    caps.dwTimeoutUntilKeepAlive = t->m_keepAlive;
    caps.dwConnectRetries = t->m_retries;
    HRESULT hr;
    if (c->m_isServer) {
        NET_Trace("NET_DP8_SetSettings(0x%04d) - Server->SetCaps()", h);
        hr = c->m_server->SetCaps(&caps, 0);
    } else {
        NET_Trace("NET_DP8_SetSettings(0x%04d) - Client->SetCaps()", h);
        hr = c->m_client->SetCaps(&caps, 0);
    }
    r = NET_DP8_Unlock(h);
    if (hr < 0) {
        NET_Trace("!NET_DP8_SetSettings(0x%04d) #1", h);
        return 0xff;
    }
    NET_Trace("NET_DP8_SetSettings(0x%04d) #2", h);
    return r;
}

// STUB: LOGS 0x10093330 register allocation (h and result swap esi/edi)
uint LOG_10093330(void *h, void *id, char *key, char *def, char *dst, ulong *size)
{
    NET_Trace("NET_DP8_GetGI_String(0x%04d, %s)", h, key);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, 0x4b0);
    if (!buf) {
        NET_Trace("!NET_DP8_GetGI_String(0x%04d) #1", h);
        return 6;
    }
    ulong len = 0x4b0;
    uint r = LOG_10093100(h, id, buf, &len);
    if (r == 0xa) {
        len += 0x4b0;
        HeapFree(g_110cb9f0, 0, buf);
        buf = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!buf) {
            NET_Trace("!NET_DP8_GetGI_String(0x%04d) #2", h);
            return 6;
        }
        r = LOG_10093100(h, id, buf, &len);
    }
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_GetGI_String(0x%04d) #3", h);
        return r;
    }
    int isKey = 1;
    char *tok;
    char *s = buf;
    for (char c = *s; c; c = *++s) {
        if (c == '\\') {
            if (isKey) {
                tok = s + 1;
                isKey = 0;
            } else {
                *s = 0;
                if (!LOG_101306e0(key, tok))
                    goto found;
                isKey = 1;
            }
        }
        continue;
found:
        for (tok = ++s; *s; s++) {
            if (*s == '\\')
                break;
        }
        *s = 0;
        len = LOG_1012efe0(tok);
        uint ret;
        if (dst && len < *size) {
            LOG_101306a0(dst, tok);
            ret = 0;
        } else
            ret = 0xa;
        *size = len;
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
        NET_Trace("NET_DP8_GetGI_String(0x%04d) #4", h);
        return ret;
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    len = LOG_1012efe0(def);
    if (len < *size) {
        LOG_101306a0(dst, def);
        NET_Trace("NET_DP8_GetGI_String(0x%04d) #5", h);
        *size = len;
        return 0;
    }
    NET_Trace("!NET_DP8_GetGI_String(0x%04d) #6", h);
    *size = len;
    return 0xa;
}

// STUB: LOGS 0x10093580 register allocation (h and result swap esi/edi)
uint LOG_10093580(void *h, void *id, char *key, int def, int *out)
{
    NET_Trace("NET_DP8_GetGI_Int(0x%04d, %s)", h, key);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, 0x4b0);
    if (!buf) {
        NET_Trace("!NET_DP8_GetGI_Int(0x%04d) #1", h);
        return 6;
    }
    ulong len = 0x4b0;
    uint r = LOG_10093100(h, id, buf, &len);
    if (r == 0xa) {
        len += 0x4b0;
        HeapFree(g_110cb9f0, 0, buf);
        buf = (char *)HeapAlloc(g_110cb9f0, 0, len);
        if (!buf) {
            NET_Trace("!NET_DP8_GetGI_Int(0x%04d) #2", h);
            return 6;
        }
        r = LOG_10093100(h, id, buf, &len);
    }
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_GetGI_Int(0x%04d) #3", h);
        return r;
    }
    int isKey = 1;
    char *tok;
    char *s = buf;
    for (char c = *s; c; c = *++s) {
        if (c == '\\') {
            if (isKey) {
                tok = s + 1;
                isKey = 0;
            } else {
                *s = 0;
                if (!LOG_101306e0(key, tok))
                    goto found;
                isKey = 1;
            }
        }
        continue;
found:
        for (tok = ++s; *s; s++) {
            if (*s == '\\')
                break;
        }
        *s = 0;
        if (LOG_10130810(out, tok))
            *out = def;
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
        NET_Trace("!NET_DP8_GetGI_Int(0x%04d) #4", h);
        return 0;
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    *out = def;
    NET_Trace("NET_DP8_GetGI_Int(0x%04d) #5", h);
    return 0;
}

// FUNCTION: LOGS 0x10093760
uint LOG_10093760(void *h)
{
    LOG_100957b0(h);
    LOG_10093020(h);
    NET_Trace("NET_DP8_RealCloseConnection(0x%04d)", h);
    uint r = NET_LockList();
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_RealCloseConnection(0x%04d) #1", h);
        return r;
    }
    s_NetHandle *prev = 0;
    s_NetHandle *p;
    for (p = (s_NetHandle *)g_10efcdf8; p; prev = p, p = p->m_next) {
        if (p->m_id == h)
            goto found;
    }
    r = NET_UnlockList();
    if (!NET_OK(r)) {
        NET_Trace("!NET_DP8_RealCloseConnection(0x%04d) #3", h);
        return r;
    }
    NET_Trace("!NET_DP8_RealCloseConnection(0x%04d) #4", h);
    return 3;
found:
    if (prev)
        prev->m_next = p->m_next;
    else
        g_10efcdf8 = (int)p->m_next;
    r = NET_UnlockList();
    LOG_101309e0(p->m_mutex);
    if (p->m_conn->m_isServer) {
        NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - Server->Close()", h);
        p->m_conn->m_server->Close(0);
        NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - Server->Release()", h);
        p->m_conn->m_server->Release();
    } else {
        NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - Client->Close()", h);
        p->m_conn->m_client->Close(0);
        NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - Client->Release()", h);
        p->m_conn->m_client->Release();
    }
    if (p->m_conn->m_hostAddr) {
        NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - HostAddress->Release()", h);
        p->m_conn->m_hostAddr->Release();
    }
    NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - DeviceAddress[x]->Release()", h);
    for (ulong i = 0; i < p->m_conn->m_numAddr; i++)
        p->m_conn->m_devAddr[i]->Release();
    NET_Trace("NET_DP8_RealCloseConnection(0x%04d) - deallocate memory", h);
    if (p->m_conn->m_184) {
        HeapFree(g_110cb9f0, 0, p->m_conn->m_184);
        p->m_conn->m_184 = 0;
    }
    if (p->m_conn->m_188) {
        HeapFree(g_110cb9f0, 0, p->m_conn->m_188);
        p->m_conn->m_188 = 0;
    }
    if (p->m_conn->m_18c) {
        HeapFree(g_110cb9f0, 0, p->m_conn->m_18c);
        p->m_conn->m_18c = 0;
    }
    if (p->m_conn->m_190) {
        HeapFree(g_110cb9f0, 0, p->m_conn->m_190);
        p->m_conn->m_190 = 0;
    }
    if (p->m_conn) {
        HeapFree(g_110cb9f0, 0, p->m_conn);
        p->m_conn = 0;
    }
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    NET_Trace("NET_DP8_RealCloseConnection(0x%04d) #2", h);
    return r;
}
