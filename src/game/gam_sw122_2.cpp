// swarm worker 122: connection check, server inventory
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NetConnectionInfo {
    int _00[5];
    unsigned int m_14;
    int _18;
    unsigned int m_1c;
};
__declspec(dllimport) unsigned int NET_GetConnectionInfo(void *net, void *con, s_NetConnectionInfo *info);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

class c_GAM_d28b {
public:
    void SetErr(char *a, unsigned short *b);        // 0x10135ce0
};

extern int g_1020da7c;
extern void *g_1020da84;
extern int g_10777344;
extern int g_10777d28;
extern char g_107ad6e0[];
extern char g_107cfc5c[];
extern int g_107c0f4c;
extern int g_107c0f58;
extern int *g_107c0fa0;
extern float g_107c0fa4;
extern float g_107c0fa8;

// FUNCTION: GAME 0x101659d0
void GAM_101659d0(float dt)
{
    if (g_1020da7c == 2)
        return;
    g_107c0fa4 += dt;
    if (g_107c0fa4 < 0.8f)
        return;
    int con;
    if (g_107c0fa0 && *g_107c0fa0)
        con = *g_107c0fa0;
    else {
        con = g_107c0f4c;
        if (!con) {
            g_107c0fa8 = 0;
            return;
        }
    }
    s_NetConnectionInfo info;
    NET_GetConnectionInfo(g_1020da84, (void *)con, &info);
    if (info.m_1c > 800) {
        g_107c0fa8 += g_107c0fa4;
        if (g_107c0fa8 > 60.0f) {
            g_107c0f58 = 0x63;
            sprintf(g_107ad6e0, "Self wrong connnection kick");
            if (strlen(g_107cfc5c) <= 0x30958) {
                SYSTEMTIME t;
                char stamp[0x20];
                GetLocalTime(&t);
                sprintf(stamp, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
                strcat(g_107cfc5c, stamp);
                strcat(g_107cfc5c, g_107ad6e0);
                strcat(g_107cfc5c, "\n");
            }
            ((c_GAM_d28b *)&g_10777d28)->SetErr(" ", WTXT_Get(0x4ac));
        } else if (g_107c0fa8 > 30.0f) {
            g_10777344 = 2;
            g_107c0fa4 = 0;
            return;
        } else if (g_107c0fa8 > 8.0f) {
            g_10777344 = 1;
            g_107c0fa4 = 0;
            return;
        }
    } else {
        g_10777344 = 0;
        g_107c0fa8 = 0;
    }
    if (!g_10777344 && info.m_14 > 700)
        g_10777344 = 1;
    g_107c0fa4 = 0;
}

struct s_GAM_mpBody122 { int m_0; int m_4; };
struct s_GAM_mpPl122 { int m_id; int _04[0x3c]; s_GAM_mpBody122 *m_f4; };
struct s_GAM_wpDef122 {
    int _00[0x2a];
    short m_a8;
    short m_aa;
};
extern void *g_10830024[0xa0];
struct s_GAM_ammoMax { short m_0; short m_max; };
extern s_GAM_ammoMax g_1082f958[];
struct s_GAM_cls122 { int m_0; int _04[10]; };
extern s_GAM_cls122 g_106bf1c8[];
int GAM_100cd610(int id, int b);                    // 0x100cd610

class c_GAM_7793b0 {
public:
    int Send(int to, void *msg, int len, int flags); // 0x10149c80
};
extern c_GAM_7793b0 g_107793b0;

struct s_GAM_slot122 { int m_id; int m_4; int m_8; float m_c; int m_10; };
struct s_GAM_hit122 { int m_id; int m_4; };
struct s_GAM_typeMsg122 { unsigned char m_type; unsigned char m_item; };

class c_GAM_srvInv {
public:
    int Check(int type);                            // 0x10168e30

    void DropOld(unsigned char idx)
    {
        m_1e0--;
        for (unsigned int i = idx; i < m_1e0; i++)
            m_1e4[i] = m_1e4[i + 1];
    }

    s_GAM_mpPl122 *m_0;
    s_GAM_slot122 m_slots[20];
    short m_194[32];
    float m_1d4;
    int m_1d8;
    float m_1dc;
    unsigned int m_1e0;
    s_GAM_hit122 m_1e4[8];
};

struct s_GAM_useMsg122 {
    unsigned char m_type;
    unsigned char m_item;
    unsigned char _02[18];
};

// FUNCTION: GAME 0x10168e30
int c_GAM_srvInv::Check(int type)
{
    if (g_10777d28 != 1 || !m_0 || !m_0->m_f4 || m_0->m_f4->m_4 == 3)
        return 1;
    switch (type) {
    default: {
        if (g_106bf1c8[type].m_0)
            return 1;
        for (unsigned int i = 0; i < 20; i++) {
            if (m_slots[i].m_id && GAM_100cd610(m_slots[i].m_id, 0) == type) {
                s_GAM_slot122 *s = &m_slots[i];
                int id = s->m_id;
                if (id) {
                    if (m_1e0 == 8)
                        DropOld(0);
                    m_1e4[m_1e0].m_id = id;
                    m_1e4[m_1e0].m_4 = 0;
                }
                if (m_slots[i].m_c < 10.0f) {
                    s_GAM_wpDef122 *w = (s_GAM_wpDef122 *)g_10830024[s->m_id];
                    int a = w->m_aa;
                    m_194[a] += w->m_a8;
                    if (m_194[a] > g_1082f958[a].m_max)
                        m_194[a] = g_1082f958[a].m_max;
                }
                memset(s, 0, sizeof(*s));
                return 1;
            }
        }
        return 0;
    }
    case 0x3b:
        if (m_194[19] == 0) {
            if (m_1dc > 2.0f) {
                s_GAM_useMsg122 msg;
                msg.m_type = 6;
                msg.m_item = (unsigned char)m_slots[4].m_id;
                g_107793b0.Send(m_0->m_id, &msg, 2, 0);
            }
            return 0;
        }
        m_194[19]--;
        break;
    case 0x32:
        if (m_194[23] == 0) {
            if (m_1dc > 2.0f) {
                s_GAM_useMsg122 msg;
                msg.m_type = 7;
                msg.m_item = (unsigned char)m_slots[5].m_id;
                g_107793b0.Send(m_0->m_id, &msg, 2, 0);
            }
            return 0;
        }
        m_194[23]--;
        break;
    }
    m_1dc = 0;
    return 1;
}
