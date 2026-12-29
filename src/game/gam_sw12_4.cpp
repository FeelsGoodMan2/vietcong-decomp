// Network players: create messages, client removal.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

extern char g_107ad6e0[];
extern char g_107cfc5c[];
inline void GAM_ConLog(char *text)
{
    SYSTEMTIME t;
    char buf[32];
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}

#pragma pack(push, 1)
struct s_GAM_msgCreate {
    char m_type;
    int m_auth;
    char m_name[0x20];
    char m_88[0x40];
    char m_d0[0x20];
    int m_weap[20];
    unsigned int m_num;
    char m_pair[2][2][0x40];
    int m_14;
    int m_18;
    int m_1c;
    int m_2f68;
    int m_2f6c;
    int m_id;
};
struct s_GAM_msgId {
    char m_type;
    int m_id;
};
#pragma pack(pop)
extern s_GAM_msgCreate g_107aeac8;
extern char g_107c104c[];
int GAM_PackCreate(s_GAM_msgCreate *m, char *out);  // 0x10158de0
int GAM_SetSlotVal(int val, unsigned int id);       // 0x101646f0
void GAM_SanitizePlayerName(char *s);               // 0x101506e0
extern int g_107c0f40;
extern unsigned int g_1020da78;
extern int g_10777d28;

struct s_GAM_strPair { char *m_0, *m_4; };
class c_GNET_player12 {
public:
    void SendCreateMessage();                       // 0x101592c0
    void SendCreateMessageToClient(int to);         // 0x101597a0
    int GNGetWeap(int i)
    {
        float v = m_2d28[i] / m_268 - m_264;
        float f = (float)fmod(v, 1.0);
        if (f < 0.2f)
            return (int)v;
        if (f > 0.8f)
            return (int)v + 1;
        COM_message("GNGetWeap() failed");
        return 0;
    }
    int GAM_SetAuth() { return GAM_SetSlotVal(m_id, g_107aeac8.m_auth); }
    int m_id;
    int _04[3];
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int _20[2];
    char m_name[0x60];
    char m_88[0x48];
    char m_d0[0x194];
    float m_264;
    float m_268;
    char _26c[0x2d28 - 0x26c];
    float m_2d28[20];
    int _2d78[5];
    unsigned int m_2d8c;
    s_GAM_strPair *m_2d90;
    char _2d94[0x2f68 - 0x2d94];
    int m_2f68;
    int m_2f6c;
};

// FUNCTION: GAME 0x101592c0
void c_GNET_player12::SendCreateMessage()
{
    unsigned int i;
    int len;
    if (m_10 == 1)
        g_107aeac8.m_auth = g_107c0f40;
    else
        g_107aeac8.m_auth = -1;
    strcpy(g_107aeac8.m_name, m_name);
    strcpy(g_107aeac8.m_88, m_88);
    strcpy(g_107aeac8.m_d0, m_d0);
    for (i = 0; i < 20; i++)
        g_107aeac8.m_weap[i] = GNGetWeap(i);
    g_107aeac8.m_2f68 = 0;
    g_107aeac8.m_2f6c = 0;
    g_107aeac8.m_14 = m_14;
    g_107aeac8.m_18 = m_18;
    g_107aeac8.m_1c = m_1c;
    g_107aeac8.m_id = m_id;
    g_107aeac8.m_num = m_2d8c;
    if (g_107aeac8.m_num > 2)
        g_107aeac8.m_num = 2;
    memset(g_107aeac8.m_pair, 0, sizeof(g_107aeac8.m_pair));
    for (i = 0; i < g_107aeac8.m_num; i++) {
        char *s = m_2d90[i].m_0;
        if (strlen(s) >= 0x40) {
            g_107aeac8.m_num = 0;
            break;
        }
        strcpy(g_107aeac8.m_pair[i][0], s);
        s = m_2d90[i].m_4;
        if (strlen(s) >= 0x40) {
            g_107aeac8.m_num = 0;
            break;
        }
        strcpy(g_107aeac8.m_pair[i][1], s);
    }
    switch (g_1020da78) {
    case 1:
    case 2:
        if (g_10777d28 == 1) {
            int id = m_id;
            if (!GAM_SetSlotVal(id, g_107aeac8.m_auth))
                COM_message("c_GNET_player::SendCreateMessage() failed");
        }
        sprintf(g_107ad6e0, "SendCreateMessage: NTM_SRV_CREATEPLAYER2 h:%d auth:%d name:%s", g_107aeac8.m_id,
            g_107aeac8.m_auth, g_107aeac8.m_name);
        GAM_ConLog(g_107ad6e0);
        g_107aeac8.m_type = 0x15;
        len = GAM_PackCreate(&g_107aeac8, g_107c104c);
        GAM_1014b800(2, g_107c104c, len, 1, 0);
        break;
    case 0:
        sprintf(g_107ad6e0, "SendCreateMessage: NTM_CLN_CREATEPLAYER2 h:%d auth:%d name:%s", g_107aeac8.m_id,
            g_107aeac8.m_auth, g_107aeac8.m_name);
        GAM_ConLog(g_107ad6e0);
        GAM_SanitizePlayerName(g_107aeac8.m_name);
        g_107aeac8.m_type = 0x14;
        len = GAM_PackCreate(&g_107aeac8, g_107c104c);
        GAM_1014b640(m_id, g_107c104c, len, 1, 0);
        break;
    }
}

// FUNCTION: GAME 0x101597a0
void c_GNET_player12::SendCreateMessageToClient(int to)
{
    unsigned int i;
    int len;
    sprintf(g_107ad6e0, "SendCreateMessageToClient, NTM_SRV_CREATEPLAYER2 to %d - h:%d name:%s", to, m_id, m_name);
    GAM_ConLog(g_107ad6e0);
    g_107aeac8.m_type = 0x15;
    strcpy(g_107aeac8.m_name, m_name);
    strcpy(g_107aeac8.m_88, m_88);
    strcpy(g_107aeac8.m_d0, m_d0);
    for (i = 0; i < 20; i++)
        g_107aeac8.m_weap[i] = GNGetWeap(i);
    g_107aeac8.m_14 = m_14;
    g_107aeac8.m_18 = m_18;
    g_107aeac8.m_1c = m_1c;
    g_107aeac8.m_id = m_id;
    g_107aeac8.m_2f68 = m_2f68;
    g_107aeac8.m_2f6c = m_2f6c;
    g_107aeac8.m_num = m_2d8c;
    if (g_107aeac8.m_num > 2)
        g_107aeac8.m_num = 2;
    for (i = 0; i < g_107aeac8.m_num; i++) {
        char *s = m_2d90[i].m_0;
        if (strlen(s) >= 0x40) {
            g_107aeac8.m_num = 0;
            break;
        }
        strcpy(g_107aeac8.m_pair[i][0], s);
        s = m_2d90[i].m_4;
        if (strlen(s) >= 0x40) {
            g_107aeac8.m_num = 0;
            break;
        }
        strcpy(g_107aeac8.m_pair[i][1], s);
    }
    len = GAM_PackCreate(&g_107aeac8, g_107c104c);
    GAM_1014b800(to, g_107c104c, len, 1, 0);
}

struct s_GAM_remReq {
    int _00[2];
    int m_id;
    int m_srvcon;
};
class c_GAM_idList12 {
public:
    void Remove(int v);                             // 0x100d3b70
};
struct s_GAM_ev12 { int m_type; int m_id; int m_8; };
class c_GAM_evq12 {
public:
    void Push(s_GAM_ev12 *e);                       // 0x10112070
};
class c_GAM_netConn12 {
public:
    void Func_1016e190();                           // 0x1016e190
    void Destroy();                                 // 0x1016de20
    ~c_GAM_netConn12() { Destroy(); }
    int m_0;
};
struct s_GAM_vrec { int _00[3]; int m_id; int m_10; int _14[28]; };
struct s_GAM_vlist {
    unsigned int m_num;
    s_GAM_vrec *m_recs;
    int _08[0x86];
    void SetState(int id, int v)
    {
        for (unsigned int i = 0; i < m_num; i++) {
            if (m_recs[i].m_id == id) {
                m_recs[i].m_10 = v;
                return;
            }
        }
    }
};
struct s_GAM_kick12 {
    int _00;
    int m_id;
    float m_time;
    int _0c[13];
};
struct s_GAM_cln12 {
    int m_id;
    int _04;
    c_GAM_netConn12 *m_conn;
    int _0c[17];
    void Release()
    {
        if (m_conn) {
            m_conn->Func_1016e190();
            delete m_conn;
            m_conn = 0;
        }
    }
};
void GAM_10003180(const char *s, ...);              // 0x10003180
void GAM_RemoveClient(int id);                      // 0x10151870
void GAM_1014bf20();                                // 0x1014bf20
extern c_GAM_idList12 g_106b4378;
extern c_GAM_evq12 g_1071d050;
extern s_GAM_vlist g_107ad084[3];
extern s_GAM_msgId g_107bdc88;
extern s_GAM_msgId g_107c0388;
extern unsigned int g_107bf210;
extern s_GAM_kick12 g_107bf218[];
extern unsigned int g_107bddf8;
extern s_GAM_cln12 g_107bde00[];

// STUB: GAME 0x1014e5a0 voter list count reloaded in the search loop
void GNET_SRV_RemoveClient(s_GAM_remReq *p, int send)
{
    unsigned int i, j;
    s_GAM_ev12 e;
    g_106b4378.Remove(p->m_id);
    sprintf(g_107ad6e0, "rem cln: %d srvcon: %d  send: %d", p->m_id, p->m_srvcon, send);
    GAM_ConLog(g_107ad6e0);
    for (j = 0; j < 3; j++)
        g_107ad084[j].SetState(p->m_id, 5);
    e.m_type = 0x65;
    e.m_id = p->m_id;
    g_1071d050.Push(&e);
    g_107bdc88.m_type = (char)0x8b;
    g_107bdc88.m_id = p->m_id;
    GAM_1014b800(2, &g_107bdc88, 5, 1, 0);
    for (i = 0; i < g_107bf210; i++) {
        if (g_107bf218[i].m_id == p->m_id) {
            g_107bf218[i].m_id = 0;
            g_107bf218[i].m_time = 5.0f;
            break;
        }
    }
    for (i = 0; i < g_107bddf8; i++) {
        if (g_107bde00[i].m_id == p->m_id) {
            g_107bde00[i].Release();
            break;
        }
    }
    if (!send) {
        g_107c0388.m_type = 0xa;
        g_107c0388.m_id = p->m_id;
        GAM_1014b800(2, &g_107c0388, 5, 1, 0);
    }
    if (i < g_107bddf8) {
        sprintf(g_107ad6e0, "GNET_SRV_RemoveClient, NTM_SRV_DELETEPLAYER h:%d", p->m_id);
        GAM_ConLog(g_107ad6e0);
        GAM_10003180("Remove client: %d", p->m_id);
        g_107bddf8--;
        for (j = i; j < g_107bddf8; j++)
            g_107bde00[j] = g_107bde00[j + 1];
        sprintf(g_107ad6e0, "GNET_PL_Remove (GNET_SRV_RemoveClient) h:%d", p->m_id);
        GAM_ConLog(g_107ad6e0);
    }
    GAM_RemoveClient(p->m_id);
    GAM_1014bf20();
}
