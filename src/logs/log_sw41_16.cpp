// logs.dll: NET_Release, dropping a reference on a connection handle.
typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

struct s_NetHandle {
    int _00;
    s_NetHandle *m_next;        // +0x04
    void *m_id;                 // +0x08
    void *m_conn;               // +0x0c
    int m_refs;                 // +0x10
};

extern s_NetHandle *g_10efcef0;
extern s_NetMutex *g_10efcef4;

void NET_Log(int lvl, char *fmt, ...); // 0x1009b770
uint LOG_1009da00(s_NetHandle *p); // 0x1009da00
uint LOG_10130970(s_NetMutex *m, int t); // 0x10130970
uint LOG_101309a0(s_NetMutex *m); // 0x101309a0

// FUNCTION: LOGS 0x1009b7b0
uint NET_Release(void *h)
{
    s_NetHandle *prev = 0;
    uint r = LOG_10130970(g_10efcef4, -1);
    if (!NET_OK(r))
        return r;
    for (s_NetHandle *p = g_10efcef0; p; prev = p, p = p->m_next) {
        if (p->m_id == h) {
            if (!p->m_refs) {
                NET_Log(1, "!NET_DecReferenceCount: Reference count already equal to 0");
                LOG_101309a0(g_10efcef4);
                return 0x109;
            }
            if (!--p->m_refs) {
                if (prev)
                    prev->m_next = p->m_next;
                else
                    g_10efcef0 = p->m_next;
                LOG_101309a0(g_10efcef4);
                return LOG_1009da00(p);
            }
            return LOG_101309a0(g_10efcef4);
        }
    }
    LOG_101309a0(g_10efcef4);
    return 3;
}
