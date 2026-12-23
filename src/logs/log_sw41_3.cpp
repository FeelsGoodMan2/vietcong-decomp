// logs.dll: receive queue of the network layer and a big-number shift.
#include <winsock2.h>
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;
typedef unsigned short ushort;

struct s_WTab;
struct s_NetMutex;

struct s_RecvMsg {
    void *m_0;                  // +0x00
    int _04;
    void *m_8;                  // +0x08
    void *m_c;                  // +0x0c
    int _10;
    void *m_14;                 // +0x14
    ulong m_18;                 // +0x18
    int _1c;
};

void *LOG_10130620(uint size, char *name, uint tag); // 0x10130620
void LOG_10130630(void *p); // 0x10130630
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130d40(); // 0x10130d40
int LOG_10130d50(s_WTab *t, ulong id, void *obj, ulong timeout); // 0x10130d50
ulong LOG_101309e0(HANDLE h); // 0x101309e0
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
ulong LOG_10130a90(HANDLE h); // 0x10130a90
ulong LOG_10130f20(s_WTab *t, int all, int wait); // 0x10130f20

class c_RecvQueue {
public:
    int _04[4];
    s_WTab *m_14;               // +0x14
    ulong m_18;                 // +0x18
    HANDLE m_1c;                // +0x1c
    s_WTab *m_20;               // +0x20
    int _24;
    HANDLE m_28;                // +0x28
    HANDLE m_2c;                // +0x2c
    int m_30;                   // +0x30
    SOCKET m_34;                // +0x34
    WSAEVENT m_38;              // +0x38
    void *m_3c;                 // +0x3c
    int _40;
    int m_44;                   // +0x44
    HANDLE m_48;                // +0x48
    virtual ~c_RecvQueue();
    int Add(void *a, void *b, void *c, void *d);
};

// FUNCTION: LOGS 0x10126200
c_RecvQueue::~c_RecvQueue()
{
    m_30 = 1;
    if (m_48) {
        LOG_10130a40(m_28, 1);
        WaitForMultipleObjects(1, &m_48, TRUE, INFINITE);
        CloseHandle(m_48);
        m_48 = 0;
    }
    if (m_34 != INVALID_SOCKET) {
        closesocket(m_34);
        m_34 = INVALID_SOCKET;
    }
    m_44 = 0;
    if (m_3c)
        LOG_10130630(m_3c);
    if (m_20) {
        LOG_10130f20(m_20, 1, 0);
        m_20 = 0;
    }
    if (m_14) {
        LOG_10130f20(m_14, 1, 0);
        m_14 = 0;
    }
    if (m_38) {
        WSACloseEvent(m_38);
        m_38 = 0;
    }
    LOG_10130a90(m_1c);
    LOG_10130a90(m_28);
    LOG_101309e0(m_2c);
}

// FUNCTION: LOGS 0x10126a30
int c_RecvQueue::Add(void *a, void *b, void *c, void *d)
{
    s_RecvMsg *m = (s_RecvMsg *)LOG_10130620(sizeof(s_RecvMsg), "Recv Message", 0x93746511);
    if (!m)
        return 0xff;
    LOG_10130670(m, sizeof(s_RecvMsg));
    m->m_0 = a;
    m->m_c = d;
    m->m_14 = b;
    m->m_8 = c;
    m->m_18 = LOG_10130d40();
    ulong id = m_18 + 1;
    if (!id)
        id = 1;
    if (LOG_10130d50(m_14, id, m, (ulong)-2)) {
        LOG_10130630(m);
        return 0xff;
    }
    WSASetEvent(m_1c);
    return 0;
}

struct c_Big {
    int _00;
    ushort *m_4;                // +0x04
    c_Big *M_100eb2a0(uint n);
};

// STUB: LOGS 0x100eb2a0 register allocation of the word shift loop
c_Big *c_Big::M_100eb2a0(uint n)
{
    if (n) {
        uint words = n >> 4;
        n &= 0xf;
        ushort *d = m_4 + 127;
        if (words < 127) {
            int rs = 16 - n;
            for (int i = 127 - words; i; i--) {
                *d = (ushort)(d[-(int)words - 1] >> rs) | (ushort)(d[-(int)words] << n);
                d--;
            }
        }
        if (words < 128) {
            *d = d[-(int)words] << n;
            d--;
        }
        for (uint k = 0; k < (words < 128 ? words : 128); k++)
            *d-- = 0;
    }
    return this;
}
