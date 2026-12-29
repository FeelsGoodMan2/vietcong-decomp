// logs.dll: GameSpy query callbacks, DP8 player removal, message timers.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct s_NetMutex;

struct s_SpyConn {
    int _00[0x1b8 / 4];
    char *m_1b8;                // +0x1b8
    int m_1bc;                  // +0x1bc
    int _1c0[4];
    char *m_1d0;                // +0x1d0
    int m_1d4;                  // +0x1d4
};

struct s_NetEventNode {
    s_NetEventNode *m_next;     // +0x00
    s_NetMutex *m_event;        // +0x04
    void *m_8;                  // +0x08
};

struct s_NspPlayer {
    ulong m_id;                 // +0x00
    int _04[10];
    uint m_flags;               // +0x2c
};

struct s_NspDesc {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int _10[6];
};

extern int g_10efce0c;
extern s_NetEventNode *g_10efce10;
extern s_NetMutex *g_10efce1c;
extern int g_10efce20;
extern s_NspPlayer *g_10efce44;
extern struct s_NSP_ServerInit g_10efce58;
#define g_10efce64 (*(void (**)(int, ulong, s_NspDesc *))((char *)&g_10efce58 + 0xc))
#define g_10efce68 (*(ulong *)((char *)&g_10efce58 + 0x10))
#define g_10efce80 (*(int *)((char *)&g_10efce58 + 0x28))
extern unsigned char *g_10efcedc;
extern HANDLE g_110cb9f0;

void LG(ulong level, char *fmt, ...); // 0x10138220
uint LOG_101306a0(char *d, char *s); // 0x101306a0
uint LOG_10096e10(void *h, s_SpyConn **out); // 0x10096e10
uint LOG_10096f00(void *h, int a); // 0x10096f00
ulong LOG_10130970(s_NetMutex *m, ulong t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_10130a90(s_NetMutex *m); // 0x10130a90

inline uint SPY_Lock(void *h, s_SpyConn **out)
{
    if (!out)
        return 5;
    return LOG_10096e10(h, out);
}

// FUNCTION: LOGS 0x10097510
void LOG_10097510(char *d, int max, void *h)
{
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (NET_OK(r)) {
        if (max < c->m_1bc + 1)
            LG(5, "!! SPY_basic_callback: Too long data");
        else
            LOG_101306a0(d, c->m_1b8);
        if (g_10efce0c)
            LOG_10096f00(h, 1);
    }
}

// FUNCTION: LOGS 0x10097390
void LOG_10097390(char *d, int max, void *h)
{
    s_SpyConn *c;
    uint r = SPY_Lock(h, &c);
    if (NET_OK(r)) {
        if (max < c->m_1d4 + 1)
            LG(5, "!! SPY_players_callback: Too long data");
        else
            LOG_101306a0(d, c->m_1d0);
        if (g_10efce0c)
            LOG_10096f00(h, 1);
    }
}

// FUNCTION: LOGS 0x10099360
uint LOG_10099360(s_NetMutex *id)
{
    s_NetEventNode *prev = 0;
    uint r = LOG_10130970(g_10efce1c, -1);
    if (r != 0)
        return r;
    for (s_NetEventNode *p = g_10efce10; p; prev = p, p = p->m_next) {
        if (p->m_event == id) {
            if (prev)
                prev->m_next = p->m_next;
            else
                g_10efce10 = p->m_next;
            LOG_10130a90(p->m_event);
            if (p->m_8) {
                HeapFree(g_110cb9f0, 0, p->m_8);
                p->m_8 = 0;
            }
            if (p)
                HeapFree(g_110cb9f0, 0, p);
            return LOG_101309a0(g_10efce1c);
        }
    }
    LOG_101309a0(g_10efce1c);
    return 3;
}

static __forceinline void NSP_SendPlayerMsg(ulong playerId, int size)
{
    s_NspDesc desc;
    desc.m_0 = g_10efce20;
    desc.m_4 = g_10efce80 + size;
    desc.m_c = 1;
    g_10efce64(0x100, playerId, &desc);
}

// FUNCTION: LOGS 0x10099b60
uint LOG_10099b60(ulong id, int notify)
{
    uint i = 0;
    s_NspPlayer *p = 0;
    for (; i < g_10efce68; i++) {
        if (p)
            break;
        if ((g_10efce44[i].m_flags & 1) && g_10efce44[i].m_id == id)
            p = &g_10efce44[i];
    }
    if (!p)
        return 3;
    p->m_flags &= ~1;
    if (notify) {
        for (uint j = 0; j < g_10efce68; j++) {
            if (g_10efce44[j].m_flags & 1) {
                g_10efcedc[0] = 6;
                *(unsigned short *)(g_10efcedc + 1) = (unsigned short)id;
                NSP_SendPlayerMsg(g_10efce44[j].m_id, 3);
            }
        }
    }
    return 0;
}
