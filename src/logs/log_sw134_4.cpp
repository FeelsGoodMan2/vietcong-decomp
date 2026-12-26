// logs.dll: the DirectPlay8 message handler of hosts and clients.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct IDP8Address;

struct IDP8Server {
    virtual HRESULT __stdcall QueryInterface(void *a, void **b);
    virtual ulong __stdcall AddRef();
    virtual ulong __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual HRESULT __stdcall GetClientInfo(ulong id, void *info, ulong *size, ulong flags); // +0x24
};

typedef void (*t_Dp8Cb)(int msg, void *h, void *data, int size, int a);

struct s_Dp8Node {              // 0x14 bytes
    int m_size;                 // +0x00
    ulong m_timeout;            // +0x04
    s_Dp8Node *m_next;          // +0x08
    void *m_id;                 // +0x0c
    ulong m_dpnid;              // +0x10
};

struct s_Dp8Conn {              // 0x1a8 bytes
    int m_size;                 // +0x00
    uint m_flags;               // +0x04
    ulong m_hash;               // +0x08
    t_Dp8Cb m_callback;         // +0x0c
    int _10[0x124 / 4];
    int m_isServer;             // +0x134
    int _138[2];
    IDP8Server *m_server;       // +0x140
    int _144[14];
    s_Dp8Node *m_nodes;         // +0x17c
    int m_numNodes;             // +0x180
    char *m_184;                // +0x184
    char *m_188;                // +0x188
    char *m_18c;                // +0x18c
    char *m_190;                // +0x190
    int _194[4];
    ulong m_timeout;            // +0x1a4
};

struct s_Dp8Player {            // 0x28 bytes
    int m_size;                 // +0x00
    s_Dp8Player *m_next;        // +0x04
    void *m_id;                 // +0x08
    GUID m_guid;                // +0x0c
    IDP8Address *m_addr;        // +0x1c
    ulong m_dataSize;           // +0x20
    void *m_data;               // +0x24
};

struct s_DpnAppDesc {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    GUID m_instance;            // +0x08
    GUID m_application;         // +0x18
    ulong m_maxPlayers;         // +0x28
    ulong m_curPlayers;         // +0x2c
    unsigned short *m_name;     // +0x30
};

// DPNMSG_* layouts
struct s_MsgCreatePlayer { ulong m_size; ulong m_dpnid; void *m_context; };
struct s_MsgDestroyPlayer { ulong m_size; ulong m_dpnid; void *m_context; };
struct s_MsgReceive { ulong m_size; ulong m_sender; void *m_context; void *m_data; ulong m_len; };
struct s_MsgIndicate { ulong m_size; ulong *m_data; ulong m_len; int *m_reply; ulong m_replyLen; };
struct s_MsgEnumQuery {
    ulong m_size; void *m_sender; void *m_device; void *m_data; ulong m_len; ulong m_max;
    void *m_response; ulong m_responseLen; void *m_responseContext;
};
struct s_MsgEnumResponse {
    ulong m_size; IDP8Address *m_sender; void *m_device; s_DpnAppDesc *m_app; void *m_data; ulong m_len;
};
struct s_MsgReturnBuffer { ulong m_size; long m_result; void *m_buffer; };
struct s_MsgSendComplete { ulong m_size; ulong m_4; ulong m_8; ulong m_c; ulong m_10; };
struct s_MsgConnect { ulong m_size; ulong m_async; ulong m_context; long m_result; int *m_reply; ulong m_replyLen; };

// records passed to the application callback
struct s_NetRecvMsg { int m_size; ulong m_from; void *m_data; ulong m_len; };
struct s_NetPlayerMsg { int m_size; int m_type; void *m_id; void *m_player; int m_10; };
struct s_NetEndMsg { int m_size; int m_type; };
struct s_SpyServerInfo { int m_size; void *m_id; char *m_name; int m_ping; char m_address[16]; };
struct s_NetConnectResult { int m_result; HANDLE m_event; };

extern int g_10efce00;
extern HANDLE g_110cb9f0;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
uint LOG_100928d0(void *h, s_Dp8Conn **out); // 0x100928d0
uint LOG_10092a40(void *h, int a); // 0x10092a40
uint LOG_10092c10(void *h, int lock, s_Dp8Conn *out); // 0x10092c10
uint LOG_10092d30(void *h, void *id); // 0x10092d30
uint LOG_10092e10(void *h, s_Dp8Player *src, void **id); // 0x10092e10
ulong LOG_100990d0(); // 0x100990d0
uint LOG_100991b0(ulong id, void *data, int size); // 0x100991b0
uint LOG_10099280(ulong id, void *data, int *size); // 0x10099280
int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_10130670(void *p, ulong n); // 0x10130670
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
int LOG_10130d00(char *d, unsigned short *s); // 0x10130d00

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

static inline uint DP8_AddNode(void *h, s_Dp8Node *src, void **id)
{
    s_Dp8Conn *c;
    uint r = DP8_Lock(h, &c);
    if (!NET_OK(r))
        return r;
    s_Dp8Node *p = (s_Dp8Node *)HeapAlloc(g_110cb9f0, 0, sizeof(s_Dp8Node));
    if (!p) {
        DP8_Unlock(h);
        return 6;
    }
    *p = *src;
    p->m_size = sizeof(s_Dp8Node);
    p->m_id = (void *)LOG_100990d0();
    p->m_next = c->m_nodes;
    p->m_timeout = c->m_timeout;
    c->m_nodes = p;
    c->m_numNodes++;
    *id = p->m_id;
    return DP8_Unlock(h);
}

// appends the "\key\value" pairs of s that fit into max bytes, returns their length
static inline uint DP8_AppendPairs(char *d, char *s, uint max)
{
    uint n = LOG_1012efe0(s);
    uint cut = 0;
    int odd = 0;
    uint i;
    for (i = 0; i < n; i++) {
        if (i >= max)
            break;
        char ch = s[i];
        if (ch == '\\') {
            odd = !odd;
            if (odd)
                cut = i;
        }
        d[i] = ch;
    }
    if (i == n)
        cut = n;
    return cut;
}

// STUB: LOGS 0x10093a50 register allocation and stack slots
HRESULT WINAPI LOG_10093a50(void *context, DWORD type, void *msg)
{
    s_Dp8Conn conn;
    uint r = LOG_10092c10(context, 1, &conn);
    if (!NET_OK(r)) {
        LG(5, "!NET_DP8_Callback: unknown connection handle or timeout");
        return 0;
    }
    char text[256];
    if (conn.m_isServer) {
        switch (type) {
        case 0xffff0007: {
            LG(5, "NET_DP8_Callback (host): DPN_MSGID_CREATE_PLAYER");
            s_MsgCreatePlayer *m = (s_MsgCreatePlayer *)msg;
            ulong size = 0;
            HRESULT hr = conn.m_server->GetClientInfo(m->m_dpnid, 0, &size, 0);
            if (hr < 0 && hr != 0x80158100) {
                m->m_context = 0;
                if (hr == 0x80158420)
                    break;
                LOG_10092a40(context, 0);
                return hr;
            }
            s_Dp8Node node;
            node.m_dpnid = m->m_dpnid;
            void *id;
            r = DP8_AddNode(context, &node, &id);
            if (NET_OK(r)) {
                s_NetPlayerMsg p;
                p.m_id = id;
                p.m_player = id;
                p.m_type = 3;
                p.m_size = sizeof(p);
                conn.m_callback(6, context, &p, sizeof(p), 0);
                m->m_context = id;
            }
            break;
        }
        case 0xffff0009: {
            LG(5, "NET_DP8_Callback (host): DPN_MSGID_DESTROY_PLAYER");
            s_MsgDestroyPlayer *m = (s_MsgDestroyPlayer *)msg;
            if (m->m_context) {
                r = LOG_10092d30(context, m->m_context);
                if (NET_OK(r)) {
                    s_NetPlayerMsg p;
                    p.m_id = m->m_context;
                    p.m_type = 4;
                    p.m_size = sizeof(p);
                    conn.m_callback(6, context, &p, sizeof(p), 0);
                }
            }
            break;
        }
        case 0xffff0016: {
            LG(5, "!NET_DP8_Callback (host): DPN_MSGID_TERMINATE_SESSION !!");
            s_NetEndMsg e;
            e.m_size = sizeof(e);
            e.m_type = 7;
            conn.m_callback(6, context, &e, sizeof(e), 0);
            break;
        }
        case 0xffff0011: {
            s_MsgReceive *m = (s_MsgReceive *)msg;
            s_NetRecvMsg d;
            d.m_data = m->m_data;
            d.m_len = m->m_len;
            d.m_from = (ulong)m->m_context;
            d.m_size = sizeof(d);
            conn.m_callback(5, context, &d, 0, 0);
            break;
        }
        case 0xffff000e: {
            int *reply = (int *)HeapAlloc(g_110cb9f0, 0, 4);
            s_MsgIndicate *m = (s_MsgIndicate *)msg;
            m->m_reply = reply;
            m->m_replyLen = 4;
            LOG_10130670(reply, 4);
            *reply = 0;
            if (m->m_len < 4 || ((conn.m_flags & 1) ? conn.m_hash != *m->m_data : *m->m_data != 0)) {
                *reply = 0x110;
                LOG_10092a40(context, 0);
                LG(5, "NET_DP8_Callback (host): DPN_MSGID_INDICATE_CONNECT refused");
                return 0x80158260;
            }
            LG(5, "NET_DP8_Callback (host): DPN_MSGID_INDICATE_CONNECT accepted");
            break;
        }
        case 0xffff000a: {
            LG(5, "NET_DP8_Callback (host): DPN_MSGID_ENUM_HOSTS_QUERY");
            s_Dp8Conn *c;
            r = DP8_Lock(context, &c);
            if (!NET_OK(r))
                break;
            int len = LOG_1012efe0(c->m_184);
            len += LOG_1012efe0(c->m_188);
            len += LOG_1012efe0(c->m_18c);
            len += LOG_1012efe0(c->m_190);
            char *buf = (char *)HeapAlloc(g_110cb9f0, 0, len + 1);
            if (buf) {
                s_MsgEnumQuery *m = (s_MsgEnumQuery *)msg;
                uint max = m->m_max - 1;
                uint used = DP8_AppendPairs(buf, c->m_184, max);
                used += DP8_AppendPairs(buf + used, c->m_188, max - used);
                used += DP8_AppendPairs(buf + used, c->m_18c, max - used);
                used += DP8_AppendPairs(buf + used, c->m_190, max - used);
                buf[used] = 0;
                used++;
                m->m_response = buf;
                m->m_responseLen = used;
                m->m_responseContext = buf;
            }
            if (g_10efce00)
                LOG_10092a40(context, 1);
            break;
        }
        case 0xffff0013: {
            s_MsgReturnBuffer *m = (s_MsgReturnBuffer *)msg;
            if (m->m_buffer) {
                HeapFree(g_110cb9f0, 0, m->m_buffer);
                m->m_buffer = 0;
            }
            break;
        }
        case 0xffff0014: {
            s_MsgSendComplete *m = (s_MsgSendComplete *)msg;
            if (m->m_8) {
                LOG_101307d0(text, "NET_DP8_Callback (host): DPN_MSGID_SEND_COMPLETE (0x%08x, 0x%08x, %d)", m->m_8,
                    m->m_c, m->m_10);
                LG(5, text);
            }
            break;
        }
        default:
            LOG_101307d0(text, "!NET_DP8_Callback (host): unknown message (0x%08x)", type);
            LG(5, text);
            break;
        }
    } else {
        switch (type) {
        case 0xffff0016: {
            LG(5, "NET_DP8_Callback (client): DPN_MSGID_TERMINATE_SESSION");
            s_NetEndMsg e;
            e.m_size = sizeof(e);
            e.m_type = 7;
            conn.m_callback(6, context, &e, sizeof(e), 0);
            break;
        }
        case 0xffff0011: {
            s_MsgReceive *m = (s_MsgReceive *)msg;
            s_NetRecvMsg d;
            d.m_data = m->m_data;
            d.m_len = m->m_len;
            d.m_size = sizeof(d);
            d.m_from = 3;
            conn.m_callback(5, context, &d, 0, 0);
            break;
        }
        case 0xffff000b: {
            LG(5, "NET_DP8_Callback (client): DPN_MSGID_ENUM_HOST_RESPONSE");
            s_MsgEnumResponse *m = (s_MsgEnumResponse *)msg;
            s_Dp8Player player;
            player.m_guid = m->m_app->m_instance;
            player.m_addr = m->m_sender;
            player.m_dataSize = m->m_len;
            player.m_data = m->m_data;
            void *id;
            r = LOG_10092e10(context, &player, &id);
            if (NET_OK(r)) {
                char *name = (char *)HeapAlloc(g_110cb9f0, 0, LOG_10130ca0(m->m_app->m_name) + 1);
                if (name) {
                    LOG_10130d00(name, m->m_app->m_name);
                    s_SpyServerInfo info;
                    info.m_size = sizeof(info);
                    info.m_id = id;
                    info.m_name = name;
                    info.m_ping = 0;
                    info.m_address[0] = 0;
                    conn.m_callback(1, context, &info, 0, 0);
                    HeapFree(g_110cb9f0, 0, name);
                }
            }
            break;
        }
        case 0xffff0005: {
            LG(5, "NET_DP8_Callback (client): DPN_MSGID_CONNECT_COMPLETE");
            s_MsgConnect *m = (s_MsgConnect *)msg;
            if (m->m_replyLen == 4) {
                ulong ev = m->m_context;
                int *reply = m->m_reply;
                s_NetConnectResult res;
                int size = sizeof(res);
                r = LOG_10099280(ev, &res, &size);
                if (NET_OK(r)) {
                    res.m_result = *reply;
                    LOG_100991b0(m->m_context, &res, sizeof(res));
                    LOG_10130a40(res.m_event, 1);
                }
            }
            break;
        }
        case 0xffff0003:
            LG(5, "NET_DP8_Callback (client): asynchronous operation completed");
            break;
        case 0xffff0014: {
            s_MsgSendComplete *m = (s_MsgSendComplete *)msg;
            if (m->m_8) {
                LOG_101307d0(text, "NET_DP8_Callback (client): DPN_MSGID_SEND_COMPLETE (0x%08x, 0x%08x, %d)", m->m_8,
                    m->m_c, m->m_10);
                LG(5, text);
            }
            break;
        }
        default:
            LOG_101307d0(text, "!NET_DP8_Callback (client): unknown message (0x%08x)", type);
            LG(5, text);
            break;
        }
    }
    LOG_10092a40(context, 0);
    return 0;
}
