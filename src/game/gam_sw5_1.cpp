// Multiplayer: server console and admin commands (ban, ignore, class change, lists, server switches).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct s_NetGameParams { unsigned int m_size; int m_4; };
__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) void CNS_AddTxtSysTime(char *txt);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) unsigned long NSP_Server_GetPlayerList(unsigned long *ids, unsigned long *num);
__declspec(dllimport) unsigned int NET_ChangeGameParams(void *h, s_NetGameParams *p);

struct s_GAM_mpPl {
    int m_id;
    int _04[2];
    int m_c;
    int _10;
    int m_team;                     // +0x14
    int _18[2];
    unsigned int m_20;              // +0x20
    int _24;
    char m_name[0x100];             // +0x28
};
struct s_GAM_cliRec {
    int _00;
    int m_04;
    int m_id;
    float m_c;
    int m_10;
    int m_14;
    int _18[5];
    float m_2c;
    float m_30;
    int _34[3];
};
struct s_GAM_cliTab {
    unsigned int m_num;
    s_GAM_cliRec m_rec[64];
};
struct s_GAM_mpEnt {
    int _00[3];
    int m_c;
    int _10[2];
    char m_18[4];
};
class c_GAM_dlTask {
public:
    int Text(char *buf);                            // 0x1016c1c0
    int _00[0x21];
};
struct s_GAM_dlQueue {
    unsigned int m_num;
    c_GAM_dlTask *m_arr;
    int _08[0x86];
};
struct s_GAM_ban {
    char *m_name;
    int _04[5];
    char *m_ip;
    float m_time;
};
class c_GAM_banList {
public:
    void Add(char *name, char *ip, char *id, float secs, int kind); // 0x10141940
    int _00;
    unsigned int m_num;
    s_GAM_ban *m_arr;
};
class c_GAM_kickList {
public:
    void Add(int id, char c);                       // 0x1016bc50
};
struct s_GAM_mapDef { int _00; char *m_name; };
struct s_GAM_hashVal;
class c_GAM_mapList {
public:
    unsigned int Num();                             // 0x10102d30
    unsigned int Cur();                             // 0x10102d40
    int GetAt(unsigned int i, s_GAM_hashVal **a, s_GAM_mapDef **b, int *kind, unsigned int *num); // 0x10102d50
};
struct s_GAM_spawn { int m_0; int _04[60]; };
struct s_GAM_srvOpt { unsigned int m_teams : 2; };

extern int *g_107c0fa0;
extern s_GAM_mpPl *g_107ae9c8[64];
extern s_GAM_cliTab g_107bf210;
extern s_GAM_dlQueue g_107ad084[3];
extern c_GAM_banList g_107793a0;
extern c_GAM_kickList g_107c03b0;
extern c_GAM_mapList *g_10777f80;
extern s_GAM_spawn g_10797df0[2][40];
extern unsigned int g_107792a8[];
extern s_GAM_srvOpt g_1020dc10;
extern int g_107967f4;
extern char g_1021e8fc[];
extern int g_1020da7c;
extern unsigned int g_10777f44;
extern char *g_1020bd90[];
extern void *g_1020da80;
extern char g_10777dcd;
extern unsigned int g_10777f0c;
extern unsigned int g_10777f10;
extern unsigned int g_1020db44;
extern unsigned int g_1020db48;
extern unsigned int g_10777ef4;
extern unsigned int g_10777ef8;

s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590
s_GAM_mpEnt *GAM_MpEnt(int id);                     // 0x1014b610
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
void GAM_IgnoreCmd(int id);                         // 0x10143a00
void GAM_SendText(int id, int kind, char *text);    // 0x10166550
void GAM_SendAll(int kind, int what, int id);       // 0x101664a0
void GAM_SendOne(int to, int what, int id, int a, int b); // 0x101664f0
void GAM_SendEvent(int id, int a, int b, int c, int d); // 0x10166440
int GAM_GetPlayerIp(int id, char *buf, int len);    // 0x10169e00
void GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0
int GAM_ActiveSide();                               // 0x100367d0
int GAM_SetSpawn(s_GAM_mpPl *p, int team, int spawn, int d); // 0x10165650
void GAM_QueueRespawn(s_GAM_mpPl *p, float t);      // 0x101650a0

struct s_GAM_cmd0 { int m_id; };
struct s_GAM_cmd1 { int m_id; int m_a; };
struct s_GAM_arg3 { int m_a, m_b, m_c; };
struct s_GAM_cmd3 { int m_id; s_GAM_arg3 m_a; };
struct s_GAM_cmd2 { int m_id; int m_a; int m_b; int _0c[9]; };
struct s_GAM_cmdS { int m_id; char *m_arg; };

inline void GAM_AdmFwd(int to, void *cmd, int n)
{
    char m[100];
    int *c = (int *)cmd;
    if (to && c[0]) {
        m[0] = 0x58;
        m[1] = (char)n;
        m[2] = 0;
        *(int *)(m + 3) = c[0];
        for (int i = 0; i < n; i++)
            ((int *)(m + 7))[i] = c[i + 1];
        GAM_CliSend(to, m, 7 + 4 * n, 1, 0);
    }
}

// FUNCTION: GAME 0x101434c0
int GAM_SwitchCmd(s_GAM_cmd1 *c, int srv, int to)
{
    switch (c->m_a) {
    case 2:
        if (!srv)
            GAM_AdmFwd(to, c, 1);
        else if (to)
            GAM_SendText(to, 0x17, "Server join message disabled");
        else
            CNS_AddTxt("Server join message disabled");
        return 1;
    case 1:
        if (!srv)
            GAM_AdmFwd(to, c, 1);
        else {
            GAM_SendEvent(2, 0x15, 0, 1, 1);
            s_NetGameParams p;
            p.m_size = 8;
            p.m_4 = 0;
            NET_ChangeGameParams(g_1020da80, &p);
            GAM_SrvUpdate(0, 0, 0, 1, 1);
        }
        return 1;
    case 0:
        if (srv) {
            g_10777dcd = 0;
            CNS_AddTxtSysTime("admin password is disabled");
            for (unsigned int i = 0; i < g_107bf210.m_num; i++)
                g_107bf210.m_rec[i].m_10 = 0;
        } else
            CNS_AddTxt("valid on server only");
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10143660
int GAM_LimitCmd(s_GAM_cmd3 *c, int srv, int to)
{
    unsigned int n, t;
    if (!srv) {
        GAM_AdmFwd(to, c, 3);
        return 1;
    }
    switch (c->m_a.m_a) {
    case 2:
        n = c->m_a.m_b;
        t = c->m_a.m_c;
        if (n > 20)
            n = 20;
        if (t < 5)
            t = 0;
        else if (t > 90)
            t = 90;
        g_10777f0c = n;
        g_10777f10 = t;
        GAM_SendAll(2, 0x2e, (n << 16) + t);
        return 1;
    case 1:
        n = c->m_a.m_b;
        if (n >= 4)
            n = 4;
        g_1020db44 = n;
        t = c->m_a.m_c;
        if (t >= 180)
            t = 180;
        g_1020db48 = t;
        GAM_SendAll(2, 0x20, (n << 16) + t);
        return 1;
    case 0:
        n = c->m_a.m_b;
        if (n >= 5)
            n = 5;
        else if (n && n <= 2)
            n = 2;
        g_10777ef4 = n;
        t = c->m_a.m_c;
        if (t >= 240)
            t = 240;
        g_10777ef8 = t;
        GAM_SendAll(2, 0xd, (n << 16) + t);
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10143b20
void GAM_IgnoreNameCmd(s_GAM_cmdS *c)
{
    char msg[0x100];
    char name[0x100];
    char find[0x100];
    int found = 0;
    strcpy(find, c->m_arg);
    COM_TXT_ConvertToSmallCaseString(find);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            strcpy(name, g_107ae9c8[i]->m_name);
            COM_TXT_ConvertToSmallCaseString(name);
            if (COM_TXT_strings_same(name, find)) {
                if (found) {
                    sprintf(msg, "More %s players found. Use list command and player id please.", name);
                    CNS_AddTxt(msg);
                    return;
                }
                found = g_107ae9c8[i]->m_id;
            }
        }
    }
    if (found) {
        GAM_IgnoreCmd(found);
        return;
    }
    sprintf(msg, "%s not found. Use list command and player id please.", c->m_arg);
    CNS_AddTxt(msg);
}

// FUNCTION: GAME 0x10143c60
void GAM_DownloadsCmd(s_GAM_cmd0 *c, int srv, int to)
{
    char buf[0x400];
    if (!srv) {
        GAM_AdmFwd(to, c, 0);
        return;
    }
    int n = 0;
    for (unsigned int i = 0; i < 3; i++) {
        for (unsigned int j = 0; j < g_107ad084[i].m_num; j++) {
            if (g_107ad084[i].m_arr[j].Text(buf)) {
                if (to)
                    GAM_SendText(to, 0x17, buf);
                else
                    CNS_AddTxt(buf);
                n++;
            }
        }
    }
    sprintf(buf, "Download tasks: %d", n);
    if (to)
        GAM_SendText(to, 0x17, buf);
    else
        CNS_AddTxt(buf);
}

// FUNCTION: GAME 0x10143d90
void GAM_BanListCmd(s_GAM_cmd0 *c, int srv, int to)
{
    char buf[0x400];
    if (!srv) {
        GAM_AdmFwd(to, c, 0);
        return;
    }
    for (unsigned int i = 0; i < g_107793a0.m_num; i++) {
        char tm[0x20];
        s_GAM_ban *b = &g_107793a0.m_arr[i];
        char *name = b->m_name ? b->m_name : "unknown";
        if (b->m_time <= 0.0f)
            strcpy(tm, "permanent ban");
        else
            sprintf(tm, "timeleft: %02d:%02d", (int)(b->m_time * 0.00027777778f), (int)(fmod(b->m_time, 3600.0) * (1.0 / 60.0)));
        if (b->m_ip)
            sprintf(buf, "%d) %s %s IP: %s", i, name, tm, b->m_ip);
        else
            sprintf(buf, "%d) %s %s", i, name, tm);
        if (to)
            GAM_SendText(to, 0x17, buf);
        else
            CNS_AddTxtSysTime(buf);
    }
    if (g_107793a0.m_num == 0) {
        sprintf(buf, "ban list is empty");
        if (to)
            GAM_SendText(to, 0x17, buf);
        else
            CNS_AddTxtSysTime(buf);
    }
}

// FUNCTION: GAME 0x10143f90
void GAM_BanCmd(int id, unsigned int hours, int srv, int to)
{
    char buf[0x100];
    int c[12];
    char m[2];
    if (g_107c0fa0 && *g_107c0fa0 == id)
        return;
    if (!GAM_MpPl(id)) {
        sprintf(buf, "Player id %d not found", id);
        CNS_AddTxt(buf);
        return;
    }
    if (!srv) {
        c[0] = 5;
        c[1] = id;
        c[2] = hours;
        GAM_AdmFwd(to, c, 2);
        return;
    }
    s_GAM_mpEnt *e = GAM_MpEnt(id);
    if (!e || e->m_c)
        return;
    if (hours > 240)
        hours = 240;
    s_GAM_mpPl *p = GAM_MpPl(id);
    float secs;
    if (hours > 0)
        secs = hours * 3600.0f;
    else
        secs = 0.0f;
    if (p)
        g_107793a0.Add(p->m_name, 0, e->m_18, secs, 1);
    else
        g_107793a0.Add(0, 0, e->m_18, secs, 1);
    GAM_SendOne(2, 0x11, id, hours, 0);
    m[0] = 0x4d;
    m[1] = 3;
    GAM_NetSend(id, m, 2, 1, 0);
    g_107c03b0.Add(id, 3);
}

// FUNCTION: GAME 0x10144270
void GAM_BanIpCmd(int id, unsigned int hours, int srv, int to)
{
    char buf[0x100];
    char ip[0x100];
    int c[12];
    char m[2];
    if (g_107c0fa0 && *g_107c0fa0 == id)
        return;
    if (!GAM_MpPl(id)) {
        sprintf(buf, "Player id %d not found", id);
        CNS_AddTxt(buf);
        return;
    }
    if (!srv) {
        c[0] = 5;
        c[1] = id;
        c[2] = hours;
        GAM_AdmFwd(to, c, 2);
        return;
    }
    s_GAM_mpEnt *e = GAM_MpEnt(id);
    if (!e || e->m_c)
        return;
    if (hours > 240)
        hours = 240;
    s_GAM_mpPl *p = GAM_MpPl(id);
    float secs;
    if (hours > 0)
        secs = hours * 3600.0f;
    else
        secs = 0.0f;
    if (!GAM_GetPlayerIp(id, ip, 0xff)) {
        if (to)
            GAM_SendText(to, 0x17, "banip failed");
        else
            CNS_AddTxt("banip failed");
        return;
    }
    if (p)
        g_107793a0.Add(p->m_name, ip, e->m_18, secs, 2);
    else
        g_107793a0.Add(0, ip, e->m_18, secs, 2);
    GAM_SendOne(2, 0x11, id, hours, 0);
    m[0] = 0x4d;
    m[1] = 3;
    GAM_NetSend(id, m, 2, 1, 0);
    g_107c03b0.Add(id, 3);
}

// FUNCTION: GAME 0x10144760
void GAM_ChangeTeamCmd(int id, int srv, int to)
{
    char buf[0x100];
    int list[100];
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (!p) {
        sprintf(buf, "Player id %d not found", id);
        CNS_AddTxt(buf);
        return;
    }
    if (g_1020dc10.m_teams != 3 || (p->m_c & 0x20))
        return;
    if (!srv) {
        s_GAM_cmd1 c;
        c.m_id = 0x25;
        c.m_a = id;
        GAM_AdmFwd(to, &c, 1);
        return;
    }
    if (!g_107967f4)
        return;
    int team = 1 - p->m_team;
    if (p->m_20 >= 5 && p->m_20 <= 6) {
        int n = 0;
        for (unsigned int i = team * 20 + 1; i < (unsigned int)(team * 20 + 20); i++) {
            if (g_10797df0[GAM_ActiveSide()][i].m_0 && g_107792a8[i] > 0)
                list[n++] = i;
        }
        if (GAM_SetSpawn(p, team, list[0], 0))
            GAM_QueueRespawn(p, 2.0f);
    } else
        GAM_SendAll(to, 0x2b, id);
}

// FUNCTION: GAME 0x10144a40
void GAM_ClientsCmd(s_GAM_cmd0 *c, int srv, int to)
{
    char buf[0x100];
    if (!srv) {
        GAM_AdmFwd(to, c, 0);
        return;
    }
    for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
        s_GAM_cliRec *r = &g_107bf210.m_rec[i];
        s_GAM_mpPl *p = GAM_MpPl(r->m_id);
        sprintf(buf, "%d) [%s] aid: %d adm:%d[%d] tk:%2.1f it:%2.1f lt:%2.1f", r->m_id, p ? p->m_name : g_1021e8fc,
                r->m_04, r->m_10, r->m_14, r->m_2c, r->m_30, r->m_c);
        if (to)
            GAM_SendText(to, 0x17, buf);
        else
            CNS_AddTxt(buf);
    }
}

// FUNCTION: GAME 0x10144c30
void GAM_VoiceCmd(s_GAM_cmd0 *c, int srv, int to)
{
    unsigned long ids[100];
    char buf[0x100];
    unsigned long num;
    if (!srv) {
        GAM_AdmFwd(to, c, 0);
        return;
    }
    unsigned int v = 0;
    if (g_1020da7c != 2) {
        v = g_10777f44;
        if (v > 3)
            v = 3;
    }
    sprintf(buf, "Server Voice chat : %s", g_1020bd90[v]);
    if (to)
        GAM_SendText(to, 0x17, buf);
    else
        CNS_AddTxt(buf);
    if (!v)
        return;
    num = 100;
    NSP_Server_GetPlayerList(ids, &num);
    int n = 0;
    if (num) {
        for (unsigned int i = 0; i < 64; i++) {
            s_GAM_mpPl *p = g_107ae9c8[i];
            if (p && p->m_id) {
                for (unsigned int k = 0; k < num; k++)
                    if ((unsigned long)p->m_id == ids[k])
                        break;
                if (k < num) {
                    sprintf(buf, "    [%d] %s", p->m_id, p->m_name);
                    if (to)
                        GAM_SendText(to, 0x17, buf);
                    else
                        CNS_AddTxt(buf);
                    n++;
                }
            }
        }
    }
    sprintf(buf, " Voice chat players: %d", n);
    if (to)
        GAM_SendText(to, 0x17, buf);
    else
        CNS_AddTxt(buf);
}

// FUNCTION: GAME 0x10144e10
void GAM_MapListCmd(s_GAM_cmd0 *c, int srv, int to)
{
    if (!srv) {
        GAM_AdmFwd(to, c, 0);
        return;
    }
    for (unsigned int i = 0; i < g_10777f80->Num(); i++) {
        char buf[0x100];
        char lim[0x80];
        char mark[8];
        s_GAM_hashVal *a;
        s_GAM_mapDef *b;
        int kind;
        unsigned int num;
        g_10777f80->GetAt(i, &a, &b, &kind, &num);
        switch (kind) {
        default:
            lim[0] = 0;
            break;
        case 4:
            sprintf(lim, "points %d", num);
            break;
        case 2:
            sprintf(lim, "frags %d", num);
            break;
        case 1:
            sprintf(lim, "time %d", num / 60);
            break;
        }
        if (i == g_10777f80->Cur())
            strcpy(mark, ">");
        else
            mark[0] = 0;
        sprintf(buf, "%s%d) %s  %s", mark, i, b->m_name, lim);
        if (to)
            GAM_SendText(to, 0x17, buf);
        else
            CNS_AddTxt(buf);
    }
}

#pragma pack(push, 1)
struct s_GAM_msgTime {
    char m_type;
    char m_1;
    char m_kind;
    unsigned int m_limit;
    float m_time;
};
#pragma pack(pop)
extern unsigned int g_10777f88;
extern int g_10777f84;
class c_GAM_roundTime {
public:
    void Send()
    {
        s_GAM_msgTime m;
        m_wait = 20.0f;
        m.m_type = 8;
        m.m_1 = (char)g_10777f84;
        m.m_limit = g_10777f88;
        m.m_time = m_time;
        m.m_kind = (char)m_kind;
        GAM_NetSend(2, &m, 11, 1, 0);
    }
    float m_wait;
    float m_time;
    int m_kind;
};
class c_GAM_joinMenu { public: void Update(float dt); }; // 0x1013e0a0
class c_GAM_kickDlg { public: void Update(float dt); }; // 0x1013f330
class c_GAM_voteAct { public: void Update(float dt); }; // 0x1013fc10
class c_GAM_chat { public: void Update(int id, float dt); }; // 0x1014a8b0
extern c_GAM_roundTime g_10797de0;
extern c_GAM_joinMenu g_107965d8;
extern c_GAM_kickDlg g_10797180;
extern c_GAM_voteAct g_1079ca30;
extern c_GAM_chat g_107943c8;
extern int g_10794330;
extern float g_107943bc;
extern int g_1020da78;
extern int g_10777f8c;
__declspec(dllimport) int CNS_IsOpen();

// FUNCTION: GAME 0x1013e1c0
void GAM_MpUpdate(float dt)
{
    g_107965d8.Update(dt);
    if (g_10794330)
        g_107943bc += dt;
    if (g_1020da78) {
        g_10797de0.m_wait -= dt;
        if (g_10797de0.m_wait <= 0.0f)
            g_10797de0.Send();
    } else if (g_10777f8c)
        g_10797de0.m_time += dt;
    g_10797180.Update(dt);
    g_1079ca30.Update(dt);
    if (g_107c0fa0 && *g_107c0fa0 && g_1020da7c != 2 && !g_10794330 && !CNS_IsOpen())
        g_107943c8.Update(*g_107c0fa0, dt);
}
