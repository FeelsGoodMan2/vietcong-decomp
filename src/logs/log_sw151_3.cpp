// logs.dll: the network connection (receive / send queue): constructor, connect, send, receive.
#include <winsock2.h>
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

struct s_WTab;

struct s_QMsg {
    int m_0;                    // +0x00 type
    int m_4;                    // +0x04 flags
    char *m_8;                  // +0x08 data
    int m_c;                    // +0x0c length
    int m_10;                   // +0x10 bytes sent
    int m_14;                   // +0x14
    ulong m_18;                 // +0x18 time
    int m_1c;                   // +0x1c
};

void *LOG_10130620(uint size, char *name, uint tag); // 0x10130620
void LOG_10130670(void *p, ulong n); // 0x10130670
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
HANDLE LOG_10130a80(int a); // 0x10130a80
HANDLE LOG_101309c0(int owner); // 0x101309c0
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
ulong LOG_10130d40(); // 0x10130d40
int LOG_10130d50(s_WTab *t, ulong id, void *obj, ulong timeout); // 0x10130d50
int LOG_10130dd0(s_WTab *t, int b, int c); // 0x10130dd0
int LOG_10130e10(s_WTab *t, int idx, ulong *id, s_QMsg **out); // 0x10130e10
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
s_WTab *LOG_10130f00(void *release, int a); // 0x10130f00
ulong LOG_10130f20(s_WTab *t, int all, int wait); // 0x10130f20
int LOG_10126100(void *p, struct s_126100 *s); // 0x10126100
DWORD WINAPI LOG_10126130(void *p); // 0x10126130

class c_UNET_Connection {
public:
    virtual ~c_UNET_Connection(); // 0x10126200
    virtual void Release(); // 0x101262e0
    virtual int Connect(); // 0x10126300
    virtual int Close(); // 0x10126570
    virtual int Send(void *data, int len, int flags, ulong *id); // 0x101265e0
    virtual int Recv(ulong *id, int *type, int *size, int *data); // 0x10126690
    virtual int V6(int a, int b); // 0x101267a0
    virtual int GetHost(char *name, int *len, int *x); // 0x10126840
    virtual int V8(); // 0x10126880

    int _04[2];
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    s_WTab *m_14;               // +0x14
    ulong m_18;                 // +0x18
    HANDLE m_1c;                // +0x1c
    s_WTab *m_20;               // +0x20
    ulong m_24;                 // +0x24
    HANDLE m_28;                // +0x28
    HANDLE m_2c;                // +0x2c
    int m_30;                   // +0x30
    SOCKET m_34;                // +0x34
    WSAEVENT m_38;              // +0x38
    char *m_3c;                 // +0x3c
    int m_40;                   // +0x40
    int m_44;                   // +0x44
    HANDLE m_48;                // +0x48
    int m_4c;                   // +0x4c

    c_UNET_Connection(char *name, ulong port);
};

static inline int NetError()
{
    switch (WSAGetLastError()) {
    case WSAEWOULDBLOCK:
        return 1;
    case WSANOTINITIALISED:
        return 2;
    default:
        return 0xff;
    }
}

// FUNCTION: LOGS 0x10126150
c_UNET_Connection::c_UNET_Connection(char *name, ulong port)
{
    m_4c = 1;
    m_34 = INVALID_SOCKET;
    m_38 = 0;
    m_0c = 0;
    m_10 = 0;
    m_38 = WSACreateEvent();
    m_48 = 0;
    m_3c = (char *)LOG_10130620(LOG_1012efe0(name) + 1, "HostName", 0x93746511);
    LOG_101306a0(m_3c, name);
    m_40 = port;
    m_44 = 0;
    m_14 = LOG_10130f00(LOG_10126100, 1);
    m_1c = LOG_10130a80(0);
    m_18 = 0;
    m_20 = LOG_10130f00(LOG_10126100, 1);
    m_28 = LOG_10130a80(0);
    m_24 = 0;
    m_2c = LOG_101309c0(0);
}

static inline int NetResolve(char *host, char *ip)
{
    struct hostent *h = gethostbyname(host);
    if (!h)
        return NetError();
    char *p = h->h_addr_list[0];
    if (p) {
        struct in_addr a;
        LOG_1012ef80(&a, p, 4);
        LOG_101306a0(ip, inet_ntoa(a));
        return 0;
    }
    return 3;
}

// STUB: LOGS 0x10126300 xor eax,eax and the pops in another order
int c_UNET_Connection::Connect()
{
    char ip[20];
    int err = NetResolve(m_3c, ip);
    if (err)
        return err;
    if (m_34 != INVALID_SOCKET)
        closesocket(m_34);
    m_34 = WSASocketA(AF_INET, SOCK_STREAM, 0, 0, 0, WSA_FLAG_OVERLAPPED);
    if (m_34 == INVALID_SOCKET)
        return 4;
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof(sa));
    int len = sizeof(sa);
    if (WSAStringToAddressA(ip, AF_INET, 0, (struct sockaddr *)&sa, &len) == SOCKET_ERROR) {
        err = 3;
        goto fail;
    }
    sa.sin_port = htons((unsigned short)m_40);
    sa.sin_family = AF_INET;
    if (connect(m_34, (struct sockaddr *)&sa, sizeof(sa)) == SOCKET_ERROR) {
        err = NetError();
        goto fail;
    }
    if (!m_38)
        m_38 = WSACreateEvent();
    if (!m_38)
        goto fail;
    if (WSAEventSelect(m_34, m_38, FD_READ | FD_WRITE | FD_ACCEPT | FD_CONNECT | FD_CLOSE) == SOCKET_ERROR) {
        err = 4;
        goto fail;
    }
    LOG_10130f20(m_14, 1, 0);
    m_14 = LOG_10130f00(LOG_10126100, 1);
    if (m_14) {
        LOG_10130f20(m_20, 1, 0);
        m_20 = LOG_10130f00(LOG_10126100, 1);
        if (m_20) {
            LOG_10130a40(m_28, 0);
            LOG_10130a40(m_1c, 0);
            WSAResetEvent(m_38);
            m_30 = 0;
            m_44 = 1;
            m_48 = CreateThread(0, 0, LOG_10126130, this, 0, (DWORD *)&err);
            if (!m_48) {
                m_44 = 0;
                err = 0xff;
                goto fail;
            }
            return 0;
        }
    }
    err = 0xff;
fail:
    closesocket(m_34);
    m_34 = INVALID_SOCKET;
    return err;
}

// FUNCTION: LOGS 0x101265e0
int c_UNET_Connection::Send(void *data, int len, int flags, ulong *id)
{
    s_QMsg *m = (s_QMsg *)LOG_10130620(sizeof(s_QMsg), "SendData - Message header", 0x93746511);
    LOG_10130670(m, sizeof(s_QMsg));
    m->m_c = len;
    m->m_4 = flags;
    m->m_18 = LOG_10130d40();
    if (m->m_4 & 1) {
        m->m_8 = (char *)data;
    } else {
        m->m_8 = (char *)LOG_10130620(len, "SendData - Message copy", 0x93746511);
        LOG_1012ef80(m->m_8, data, len);
    }
    ulong n = m_24 + 1;
    if (!n)
        n = 1;
    if (!LOG_10130d50(m_20, n, m, (ulong)-2))
        LOG_10130a40(m_28, 1);
    if (id)
        *id = n;
    return 0;
}

// FUNCTION: LOGS 0x10126690
int c_UNET_Connection::Recv(ulong *id, int *type, int *size, int *data)
{
    ulong n;
    s_QMsg *m;
    int r = LOG_10130e10(m_14, 0, &n, &m);
    if (r)
        return r == 0xc ? 0x11 : 0xff;
    switch (m->m_0) {
    case 1:
        *size = m->m_c - m->m_10;
        *data = (int)m->m_8 + m->m_10;
        break;
    case 2:
        *size = 0;
        *data = 0;
        break;
    case 3:
        *size = m->m_14;
        *data = 0;
        break;
    case 4:
        *size = m->m_14;
        *data = (int)m->m_8;
        break;
    default:
        LOG_10130e30(m_14, n);
        return 0xff;
    }
    LOG_10130e30(m_14, n);
    *type = m->m_0;
    *id = n;
    return 0;
}

// STUB: LOGS 0x101267a0 register choice for m_14 before the pushes
int c_UNET_Connection::V6(int id, int len)
{
    s_QMsg *m;
    int r = LOG_10130dd0(m_14, id, (int)&m);
    if (r) {
        if (r != 0xc && r != 3)
            return 0xff;
        return 7;
    }
    switch (m->m_0) {
    case 1:
        if (len && (uint)len < (uint)(m->m_c - m->m_10)) {
            m->m_10 += len;
            LOG_10130e30(m_14, id);
            return 0;
        }
        LOG_10130e30(m_14, id);
        break;
    default:
        LOG_10130e30(m_14, id);
        break;
    }
    LOG_10130e30(m_14, id);
    return 0;
}
