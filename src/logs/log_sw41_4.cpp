// logs.dll: item checker compiled with a frame pointer.
#pragma optimize("y", off)

typedef unsigned int uint;

struct s_ChkHdr {
    int m_0;
    int m_4;
};

extern s_ChkHdr *g_10ff8c8c;
extern int g_10ff8c80;
extern int g_10ff8c84;

int LOG_10122910(void *p); // 0x10122910
int LOG_10122ce0(void *p); // 0x10122ce0

// STUB: LOGS 0x10124670 original iterates through the h argument slot with other registers
int LOG_10124670(s_ChkHdr *h, int type, char *p, uint n)
{
    g_10ff8c8c = h;
    g_10ff8c80 = h->m_0 - 1;
    g_10ff8c84 = h->m_4 - 1;
    h = (s_ChkHdr *)p;
    switch (type) {
    case 2: {
        for (uint i = 0; i < n; i++) {
            if (LOG_10122ce0(h))
                return 1;
            h = (s_ChkHdr *)((char *)h + 0x10);
        }
        break;
    }
    case 1: {
        for (uint i = 0; i < n; i++) {
            if (LOG_10122910(h))
                return 1;
            h = (s_ChkHdr *)((char *)h + 0x24);
        }
        break;
    }
    }
    return 0;
}
