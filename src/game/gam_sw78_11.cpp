// Swarm 78: sending a game message to one client or to all of them.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) unsigned int NET_SendMessage(void *net, void *to, unsigned long flags, void *data, unsigned long len);
void GAM_10003180(char *fmt, ...);                  // 0x10003180

class c_GAM_netConn {
public:
    unsigned int Send(void *data, unsigned long len, unsigned char flags, int d); // 0x1016dfc0
};

struct s_GAM_cln {
    void *m_0;
    int m_4;
    c_GAM_netConn *m_8;
    int m_c[2];
    float m_14;
    int m_18[14];
};

struct s_GAM_vrec { int _00[3]; void *m_id; int _10[29]; };
struct s_GAM_vlist {
    unsigned int m_num;
    s_GAM_vrec *m_recs;
    int _08[0x86];
};

extern unsigned int g_1079e1bc;
extern unsigned int g_1079e1c0;
extern int g_107ad7ec[0x100];
extern s_GAM_vlist g_107ad084[3];
extern char g_107ad6e0[];
extern unsigned int g_107ae998;
extern void *g_1020da80;
extern unsigned int g_107bddf8;
extern s_GAM_cln g_107bde00[];
extern char g_107cfc5c[];

static inline int GAM_MsgPriority(unsigned char type)
{
    switch (type) {
    case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 12: case 13:
    case 17: case 18: case 19: case 20: case 21: case 25: case 26: case 27: case 28:
    case 30: case 31: case 32: case 33: case 36: case 37: case 38: case 42: case 50: case 51:
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 70: case 71:
    case 75: case 76: case 77: case 80: case 90: case 91:
        return 1;
    case 34: case 35:
        return 2;
    }
    return 0;
}

static inline void GAM_MsgTest(unsigned char type, int len)
{
    g_1079e1bc += len;
    g_1079e1c0++;
    if (type >= 0x100)
        COM_message("GNET_CLN_MsgTest: out of range");
    else
        g_107ad7ec[type]++;
}

static inline void GAM_LogDirect()
{
    if (strlen(g_107cfc5c) <= 0x30958) {
        SYSTEMTIME st;
        char t[32];
        GetLocalTime(&st);
        sprintf(t, "%02d:%02d:%02d.%03d: ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        strcat(g_107cfc5c, t);
        strcat(g_107cfc5c, g_107ad6e0);
        strcat(g_107cfc5c, "\n");
    }
}

// STUB: GAME 0x1014b800 block layout and registers, logic complete; original returns no value
int GAM_1014b800(int to, void *buf, int len, int b, int c)
{
    unsigned char *msg = (unsigned char *)buf;
    if (msg[0] != 0x18 && msg[0] != 0x29 && msg[0] != 0x2c) {
        if (to != 2)
            GAM_10003180("send %d to %d", msg[0], to);
        else
            GAM_10003180("send %d to AllClients", msg[0]);
    }
    GAM_MsgTest(msg[0], len);

    switch (GAM_MsgPriority(msg[0])) {
    case 1:
        b = 1;
        break;
    case 2:
        if (b != 1)
            b = 2;
        break;
    case 3:
        if (!b)
            b = 3;
        break;
    }
    if (b)
        c = 0;

    unsigned int flags;
    switch (b) {
    case 0:
        flags = 0;
        break;
    case 4:
        flags = 1;
        break;
    case 1:
        flags = 2;
        break;
    case 2:
        flags = 6;
        break;
    case 3:
        flags = 0xe;
        break;
    }

    if (to == 2) {
        int seen[64];
        unsigned int n = 0;
        for (int i = g_107bddf8 - 1; i != -1; i--) {
            s_GAM_cln *cl = &g_107bde00[i];
            unsigned int k;
            for (k = 0; k < n; k++)
                if (seen[k] == cl->m_4)
                    break;
            if (k != n)
                continue;
            seen[k] = cl->m_4;
            n++;
            if (*(float *)&c != 0.0f && !(1.2f - cl->m_14 > *(float *)&c))
                continue;
            if (!b) {
                for (int j = 0; j < 3; j++) {
                    s_GAM_vlist *l = &g_107ad084[j];
                    for (unsigned int r = 0; r < l->m_num; r++)
                        if (l->m_recs[r].m_id == cl->m_0)
                            goto next;
                }
            }
            if (cl->m_8) {
                if (msg[0] == 0x15) {
                    sprintf(g_107ad6e0, "NTM_SRV_CREATEPLAYER2 sendto traf %d   flags: %d", cl->m_0, flags);
                    GAM_LogDirect();
                }
                cl->m_8->Send(buf, len, flags, 0);
            } else {
                if (msg[0] == 0x15) {
                    sprintf(g_107ad6e0, "NTM_SRV_CREATEPLAYER2 sendto direct %d   flags: %d", cl->m_0, flags);
                    GAM_LogDirect();
                }
                switch (b) {
                case 0:
                    flags = 0;
                    break;
                case 1:
                    flags = 1;
                    break;
                case 2:
                    flags = 3;
                    break;
                case 3:
                    flags = 7;
                    break;
                }
                g_107ae998 = NET_SendMessage(g_1020da80, cl->m_0, flags, buf, len);
                if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 10)
                    LG(1, "GNET_SendMessageToClient [%d] 001", to);
            }
        next:;
        }
    } else {
        unsigned int i;
        for (i = 0; i < g_107bddf8; i++)
            if (g_107bde00[i].m_0 == (void *)to)
                goto found;
        return 0;
    found:
        if (*(float *)&c != 0.0f && !(1.2f - g_107bde00[i].m_14 > *(float *)&c))
            return 0;
        if (g_107bde00[i].m_8) {
            g_107bde00[i].m_8->Send(buf, len, flags, 0);
        } else {
            switch (b) {
            case 0:
                flags = 0;
                break;
            case 1:
                flags = 1;
                break;
            case 2:
                flags = 3;
                break;
            case 3:
                flags = 7;
                break;
            }
            g_107ae998 = NET_SendMessage(g_1020da80, (void *)to, flags, buf, len);
            if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 10)
                LG(1, "GNET_SendMessageToClient [%d] 001", to);
        }
    }
    return 0;
}
