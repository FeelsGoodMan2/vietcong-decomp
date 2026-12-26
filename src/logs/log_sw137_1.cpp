// logs.dll: NetSupport, NET_InitConnection.
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

typedef int (*t_NetCallback)(ulong type, void *a, void *b, void *c, void *d);
struct s_SpyInit;
typedef int (*t_SpyCallback)(int type, void *to, void *data, int len, int a);

struct s_NetInit {
    int _00[0x48];
    s_SpyInit *m_spy;           // +0x120
};

struct s_NetConn {
    int m_size;                 // +0x00
    void *m_provider;           // +0x04
    uint m_flags;               // +0x08
    int _0c;
    uint m_type;                // +0x10
    int m_14;
    int m_18;
    int m_1c;                   // +0x1c
    int m_20;                   // +0x20
    int m_closing;              // +0x24
    int _28[7];
    t_NetCallback m_callback;   // +0x44
    void *m_user;               // +0x48
    int _4c[18];
};

struct s_NetTimeouts {
    ulong m_keepAlive;          // +0x00
    ulong m_timeout;            // +0x04
    ulong m_retries;            // +0x08
};

extern int g_10efceec;
extern int g_10efcef8;

void NET_Trace(char *fmt, ...); // 0x100e8a60
void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
char *NET_ErrorName(uint r); // 0x10098f70
ulong LOG_100990d0(); // 0x100990d0
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
ulong LOG_10095cc0(s_NetInit *init, void *user, ulong *out); // 0x10095cc0
uint LOG_10098b10(s_SpyInit *init, t_SpyCallback callback, void *id); // 0x10098b10
uint NET_DP8_CloseConnection(void *c); // 0x100961f0
uint LOG_10098d00(void *h); // 0x10098d00
uint LOG_1009bb90(s_NetConn *init); // 0x1009bb90
uint LOG_100931f0(void *h, s_NetTimeouts *t); // 0x100931f0
uint NET_CloseConnection(void *h); // 0x100a1040
int LOG_1009e270(int type, void *to, void *data, int len, int a); // 0x1009e270
ulong __stdcall LOG_1009e6c0(void *h); // 0x1009e6c0

// STUB: LOGS 0x100a0d50 order of the stores into the connection init record
uint NET_InitConnection(ulong type, ulong flags, void *init, t_NetCallback callback, void **out, void *user)
{
    ulong h;
    uint r;
    s_NetConn nc;
    s_NetTimeouts t;
    ulong tid;

    NET_Trace("NET_InitConnection()");
    if (!g_10efcef8)
        return 9;
    switch (type) {
    case 5:
        h = LOG_100990d0();
        break;
    case 4: {
        s_SpyInit *spy = ((s_NetInit *)init)->m_spy;
        if (!spy) {
            r = 5;
            goto fail;
        }
        r = LOG_10095cc0((s_NetInit *)init, LOG_1009e270, &h);
        if (NET_OK(r)) {
            r = LOG_10098b10(spy, LOG_1009e270, (void *)h);
            if (!NET_OK(r))
                NET_DP8_CloseConnection((void *)h);
        }
        goto check;
    }
    case 3:
        r = LOG_10095cc0((s_NetInit *)init, LOG_1009e270, &h);
    check:
        if (!NET_OK(r))
            goto fail;
        break;
    default:
        r = 0x101;
        goto fail;
    }
    LOG_10130640(&nc, 1, sizeof(nc), 0);
    nc.m_user = user;
    nc.m_callback = callback;
    nc.m_provider = (void *)h;
    nc.m_type = type;
    nc.m_1c = flags & 1;
    nc.m_20 = flags & 2;
    nc.m_closing = 0;
    r = LOG_1009bb90(&nc);
    if (!NET_OK(r)) {
        NET_Log(1, "!NET_InitConnection: (%s)", NET_ErrorName(r));
        switch (type) {
        case 3:
            NET_DP8_CloseConnection((void *)h);
            break;
        case 4:
            NET_DP8_CloseConnection((void *)h);
            LOG_10098d00((void *)h);
            break;
        }
        NET_Trace("end NET_InitConnection() #3");
        return r;
    }
    {
        HANDLE thread = CreateThread(0, 0, LOG_1009e6c0, (void *)h, 0, &tid);
        if (!thread) {
            NET_Log(1, "!NET_InitConnection: can't create HeartBeat thread");
            NET_CloseConnection((void *)h);
            return 8;
        }
        CloseHandle(thread);
    }
    if (type == 3 || type == 4) {
        t.m_keepAlive = g_10efceec;
        t.m_timeout = 0x91d;
        t.m_retries = 3;
        LOG_100931f0((void *)h, &t);
    }
    *out = (void *)h;
    NET_Trace("end NET_InitConnection() #2");
    return r;
fail:
    NET_Log(1, "!NET_InitConnection: (%s)", NET_ErrorName(r));
    NET_Trace("end NET_InitConnection() #1");
    return r;
}
