// logs.dll: socket thread of the receive / send queue.
#include <winsock2.h>
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

struct s_WTab;

struct s_QMsg {
    int _00[2];
    char *m_8;                  // +0x08
    uint m_c;                   // +0x0c
    uint m_10;                  // +0x10
    int _14[3];
};

void *LOG_10130620(uint size, char *name, uint tag); // 0x10130620
void LOG_10130630(void *p); // 0x10130630
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
int LOG_10130e10(s_WTab *t, int idx, ulong *id, s_QMsg **out); // 0x10130e10
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
void LOG_101260d0(int lvl, char *fmt, int err); // 0x101260d0

class c_RecvQueue {
public:
    int _00[8];
    s_WTab *m_20;               // +0x20
    int _24;
    HANDLE m_28;                // +0x28
    int _2c;
    int m_30;                   // +0x30
    SOCKET m_34;                // +0x34
    WSAEVENT m_38;              // +0x38
    int Add(void *a, void *b, void *c, void *d); // 0x10126a30
    int SendPending(); // 0x10126ad0
    void Run(); // 0x10126890
};

// FUNCTION: LOGS 0x10126ad0
int c_RecvQueue::SendPending()
{
    ulong id;
    s_QMsg *msg;
    int go = 1;
    int r = LOG_10130e10(m_20, 0, &id, &msg);
    while (!r) {
        do {
            WSABUF buf;
            uint len = msg->m_c - msg->m_10;
            buf.buf = msg->m_8;
            {
                buf.len = len;
                DWORD sent;
                if (WSASend(m_34, &buf, 1, &sent, 0, 0, 0) == SOCKET_ERROR) {
                    int e;
                    switch (WSAGetLastError()) {
                    case WSAEWOULDBLOCK:
                        e = 1;
                        break;
                    case WSANOTINITIALISED:
                        e = 2;
                        break;
                    default:
                        e = 0xff;
                        break;
                    }
                    switch (e) {
                    case 1:
                        break;
                    default:
                        LOG_101260d0(1, "! iSendData: Error (%d)", e);
                        break;
                    }
                    r = e;
                }
                else {
                    len = sent;
                    r = 0;
                }
            }
            if (!r)
                msg->m_10 += len;
            else {
                if (r == 1)
                    r = 0;
                go = 0;
            }
        } while (msg->m_10 < msg->m_c && go);
        if (msg->m_10 >= msg->m_c) {
            s_QMsg *c = (s_QMsg *)LOG_10130620(sizeof(s_QMsg), "Message copy", 0x93746511);
            *c = *msg;
            Add((void *)4, (void *)id, c, (void *)sizeof(s_QMsg));
            LOG_10130e30(m_20, id);
        }
        LOG_10130e30(m_20, id);
        if (!go) {
            return r;
        }
        r = LOG_10130e10(m_20, 0, &id, &msg);
    }
    if (r == 0xc)
        return 0;
    return 0xff;
}

// FUNCTION: LOGS 0x10126890
void c_RecvQueue::Run()
{
    DWORD flags = 0;
    WSAEVENT ev[4];
    ev[0] = m_38;
    ev[1] = m_28;
    DWORD r = WSAWaitForMultipleEvents(2, ev, FALSE, WSA_INFINITE, FALSE);
    while (r != (DWORD)-1 && r != 0x102 && !m_30) {
        switch (r) {
        case 0: {
            WSANETWORKEVENTS ne;
            if (WSAEnumNetworkEvents(m_34, m_38, &ne) == SOCKET_ERROR)
                return;
            WSAResetEvent(m_38);
            if (ne.lNetworkEvents & FD_READ) {
                int done = 1;
                do {
                    WSABUF buf;
                    DWORD n;
                    buf.len = 0x800;
                    buf.buf = (char *)LOG_10130620(0x800, "Message Recv data", 0x93746511);
                    if (WSARecv(m_34, &buf, 1, &n, &flags, 0, 0) == SOCKET_ERROR) {
                        done = 0;
                        if (WSAGetLastError() != WSAEWOULDBLOCK)
                            continue;
                    }
                    if (n)
                        Add((void *)1, 0, buf.buf, (void *)n);
                    else
                        LOG_10130630(buf.buf);
                } while (!done);
            }
            if (ne.lNetworkEvents & FD_CLOSE) {
                Add((void *)2, 0, 0, 0);
                return;
            }
            if (ne.lNetworkEvents & FD_WRITE) {
                int e = SendPending();
                if (e)
                    Add((void *)3, (void *)e, 0, 0);
            }
            break;
        }
        case 1: {
            LOG_10130a40(m_28, 1);
            int e = SendPending();
            if (e)
                Add((void *)3, (void *)e, 0, 0);
            break;
        }
        }
        r = WSAWaitForMultipleEvents(2, ev, FALSE, WSA_INFINITE, FALSE);
    }
}
