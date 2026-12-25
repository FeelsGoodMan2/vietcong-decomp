// logs.dll: message callback of the "NetSupport" library (connection lookup, client join/leave, server lost).
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetProvider;
struct s_NetMutex;
struct s_NetHash;

struct s_NetClient;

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
    int _24[2];
    s_NetMutex *m_mutex;        // +0x2c
    int _30[5];
    int (*m_callback)(int msg, void *id, void *data, ulong id2, void *user); // +0x44
    void *m_user;               // +0x48
    int _4c[2];
    char *m_name;               // +0x54
    int _58[11];
    ulong m_server;             // +0x84
    s_NetHash *m_hash;          // +0x88
};

struct s_NetHandle {
    int m_size;                 // +0x00
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    s_NetConn *m_conn;          // +0x0c
    int m_refs;                 // +0x10
};

struct s_NetRecv {
    int m_size;                 // +0x00
    ulong m_4;                  // +0x04
    char *m_8;                  // +0x08
    char *m_c;                  // +0x0c
    char m_10[0x10];            // +0x10
};

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;
extern HANDLE g_110cb9f0;

void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint NET_Release(void *h); // 0x1009b7b0
uint LOG_1009b880(s_NetConn *c, s_NetHost *h); // 0x1009b880
uint LOG_1009b970(s_NetConn *c, void *id); // 0x1009b970
uint LOG_1009ba80(s_NetConn *c, s_NetMsg *m); // 0x1009ba80
uint LOG_1009bfc0(s_NetConn *c, void *player, void ***list, ulong *n); // 0x1009bfc0
uint LOG_1009cd50(s_NetConn *c, void *id); // 0x1009cd50
void LOG_1009dd10(s_NetConn *c, s_NetRecv *d); // 0x1009dd10
void LOG_1009dee0(s_NetConn *c, s_NetRecv *d); // 0x1009dee0
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
uint LOG_10130970(s_NetMutex *m, int t); // 0x10130970
uint LOG_101309a0(s_NetMutex *m); // 0x101309a0
int LOG_10130d50(void *tab, ulong id, void *obj, ulong timeout); // 0x10130d50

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

// STUB: LOGS 0x1009e270 register allocation (zero register in edi, spill slots)
int LOG_1009e270(int type, void *to, void *data, int len, int a)
{
    int res = 1;
    s_NetConn *c;
    s_NetMsg m;
    s_NetHost h;
    uint r = NET_GetConn(to, &c);
    if (NET_OK(r)) {
        switch (type) {
        case 1: {
            if (c->m_flags & 1) {
                r = LOG_10130970(c->m_mutex, -1);
                if (NET_OK(r)) {
                    s_NetRecv *d = (s_NetRecv *)data;
                    if (!LOG_101306e0(c->m_name, d->m_8))
                        c->m_server = d->m_4;
                    LOG_101309a0(c->m_mutex);
                    res = 0;
                }
            } else if (c->m_20) {
                s_NetRecv *copy = (s_NetRecv *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NetRecv));
                if (copy) {
                    *copy = *(s_NetRecv *)data;
                    if (((s_NetRecv *)data)->m_8) {
                        copy->m_8 = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(((s_NetRecv *)data)->m_8) + 1);
                        if (!copy->m_8) {
                            HeapFree(g_110cb9f0, 0, copy);
                            break;
                        }
                        LOG_101306a0(copy->m_8, ((s_NetRecv *)data)->m_8);
                    }
                    if (LOG_10130d50(c->m_hash, (ulong)copy, copy, 0xfffffffe)) {
                        if (copy->m_8) {
                            HeapFree(g_110cb9f0, 0, copy->m_8);
                            copy->m_8 = 0;
                        }
                        HeapFree(g_110cb9f0, 0, copy);
                    }
                }
            } else {
                s_NetRecv *d = (s_NetRecv *)data;
                res = c->m_callback(type, to, d->m_8, d->m_4, c->m_user);
                if (res) {
                    if (d->m_c)
                        res = c->m_callback(0xa, to, d->m_c, d->m_4, c->m_user);
                    if (res && d->m_10[0])
                        res = c->m_callback(0xb, to, d->m_10, d->m_4, c->m_user);
                }
            }
            break;
        }
        case 5: {
            if (c->m_1c) {
                if (c->m_isServer)
                    LOG_1009dd10(c, (s_NetRecv *)data);
                else
                    LOG_1009dee0(c, (s_NetRecv *)data);
            } else {
                s_NetRecv *d = (s_NetRecv *)data;
                m.m_id = (void *)d->m_4;
                m.m_data = d->m_8;
                m.m_len = (ulong)d->m_c;
                m.m_player = c->m_provider;
                r = LOG_1009ba80(c, &m);
                if (!NET_OK(r))
                    return 0;
            }
            break;
        }
        case 6: {
            s_NetRecv *d = (s_NetRecv *)data;
            if (!c->m_1c) {
                m.m_data = d;
                m.m_len = len;
                m.m_id = (void *)4;
                LOG_1009ba80(c, &m);
            }
            switch (d->m_4) {
            case 3: {
                h.m_id = d->m_8;
                r = LOG_1009b880(c, &h);
                if (!NET_OK(r))
                    return 0;
                break;
            }
            case 4: {
                void *player = d->m_8;
                if (c->m_1c) {
                    void **list;
                    ulong n;
                    r = LOG_1009bfc0(c, player, &list, &n);
                    if (NET_OK(r) && n) {
                        for (ulong i = 0; i < n; i++)
                            LOG_1009cd50(c, list[i]);
                        if (list) {
                            HeapFree(g_110cb9f0, 0, list);
                            list = 0;
                        }
                    }
                }
                LOG_1009b970(c, player);
                break;
            }
            case 7:
                LOG_1009e270(7, c->m_provider, 0, 0, (int)c->m_user);
                break;
            }
            break;
        }
        case 7:
            NET_Log(3, "NET_MessageCallback: NET_MSG_SERVERLOST message");
            res = c->m_callback(type, to, 0, 0, c->m_user);
            break;
        case 8:
            break;
        default:
            NET_Log(1, "!NET_MessageCallback: Unknown message");
            return 0;
        }
        NET_Release(to);
        return res;
    }
    return 0;
}
