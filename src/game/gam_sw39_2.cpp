// Swarm 39, part 2: network server: reads all waiting messages and hands them out (GNET_DoTick_Host).
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_NetAddress {
    int m_len;
    int m_4;
    char *m_text;
    int m_max;
};
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_CreateDirectory(char *dir);
__declspec(dllimport) void COM_CreateDirForFile(char *file);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *text);
__declspec(dllimport) unsigned int NET_ReadMessages(void *h, void **from, void **a, void *buf, unsigned long *len);
__declspec(dllimport) unsigned int NET_SendMessage(void *h, void *to, unsigned long rel, void *buf, unsigned long len);
__declspec(dllimport) unsigned int NET_GetClientAddress(void *h, void *id, s_NetAddress *a);
__declspec(dllimport) unsigned long NSP_Server_PutMessage(unsigned long from, void *msg, unsigned long *used);

struct s_GAM_evt5 {                 // event for the dedicated server scripts
    int m_type;
    int m_from;
    int m_a;
    int m_b;
    int m_c;
    int _14[5];
};
class c_GAM_evq {
public:
    int GetPath(char *buf);                         // 0x10111470
    void Push(s_GAM_evt5 *e);                       // 0x10112070
    int m_0;
};
class c_GAM_srvSlot {
public:
    void Leave(int id, const char *name);           // 0x100d3a20
    int m_0;
};
class c_GAM_srvInfo {
public:
    unsigned int Pack(unsigned char *buf, unsigned int size); // 0x10149f20
    int Save();                                     // 0x1014a470
    int m_0;
};
class c_GAM_votes {
public:
    int Start(int kind, void *data, unsigned int len, int who); // 0x1013fa80
    void Func_1013fd30(int a, int b, int yes);      // 0x1013fd30
    int m_0;
};
struct s_GAM_kick { int m_id, m_4, m_8; };
class c_GAM_kickList {
public:
    void Add(int id, char c);                       // 0x1016bc50
    void Remove(int id)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_kick[i].m_id == id) {
                m_kick[i] = m_kick[--m_num];
                i--;
            }
    }
    unsigned int m_num;
    s_GAM_kick m_kick[1];
};
struct s_GAM_pickType { short m_a, m_b; };
class c_GAM_pickup {
public:
    void Taken();                                   // 0x100cb7e0
    int _00[0xc];
    s_GAM_pickType *m_30;
};
class c_GAM_plNet {
public:
    void DoReload(int slot, int b);                 // 0x10168190
    void Reset();                                   // 0x101685c0
    void Touch(float t, int id);                    // 0x10168600
    void AddAmmo(c_GAM_pickup *w);                  // 0x10168da0
    void Tick();                                    // 0x10169040
    void Func_101690b0(int a, int b);               // 0x101690b0
    int m_0;
};
struct s_GAM_PL_stats { int _00[2]; int m_health; };
class c_GAM_player {
public:
    void DropPickups();                             // 0x10179220
    s_GAM_PL_stats *GetStats() { return m_2d0; }
    int _00[0xb4];
    s_GAM_PL_stats *m_2d0;
};
class c_GNET_player {
public:
    void SendCreateMessageToClient(int to);         // 0x101597a0
    void SRV_DoDamage(float dmg, int by, int how, int b, int kill); // 0x101631a0
    int GetId() { return m_id; }

    int m_id;
    int _04[3];
    unsigned int m_state;           // +0x10
    int m_side;
    int _18[2];
    int m_status;                   // +0x20
    int _24;
    char m_name[0xcc];              // +0x28
    c_GAM_player *m_pl;             // +0xf4
    int _f8[0xb9f];
    float m_2f74;
    float m_2f78;
    int _2f7c[0x1b];
    int m_2fe8;
    int _2fec[0x12];
    c_GAM_plNet m_net;              // +0x3034
};
class c_GAM_mwp {
public:
    void Enter(int id);                             // 0x101cf700
    void Leave();                                   // 0x101cf730
    int GetWho() { return m_who; }
    int _00[0x29];
    int m_who;                      // +0xa4
};
class c_GAM_pinger {
public:
    int OnMsg(unsigned char *p);                    // 0x1016e040
};
struct s_GAM_cln12 {                // 0x50 bytes
    int m_id;
    int m_4;
    c_GAM_pinger *GetPing() { return m_ping; }
    c_GAM_pinger *m_ping;
    int _0c[0x11];
};

#pragma pack(push, 1)
struct s_GAM_msg3 { unsigned char m_msg, m_kind, m_idx; };
struct s_GAM_msgS { unsigned char m_msg; unsigned short m_id; };
struct s_GAM_msgSS { unsigned char m_msg; unsigned short m_mwp; unsigned short m_who; };
struct s_GAM_msgSC { unsigned char m_msg; unsigned short m_id; unsigned char m_c; };
struct s_GAM_msg2 { unsigned char m_msg, m_c; };
struct s_GAM_msgI { unsigned char m_msg; int m_id; };
struct s_GAM_msgII { unsigned char m_msg; int m_a; int m_b; };
struct s_GAM_msgBig { unsigned char m_msg; unsigned short m_who; unsigned char m_c; };
struct s_GAM_msgSnd {
    unsigned char m_msg;
    c_Vector3 m_pos;
    int m_0d, m_11, m_15;
};
struct s_GAM_msgBtrap {
    unsigned char m_msg;
    int m_1, m_5, m_own, m_0d;
    c_Vector3 m_pos;
};
struct s_GAM_msgClay {
    unsigned char m_msg;
    int m_1, m_5, m_own;
    c_Vector3 m_pos;
    float m_ang;
};
#pragma pack(pop)

int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
class c_GAM_download {              // 0x84 bytes
public:
    int RecvHashes(char *buf, int skip);            // 0x1016c960
    int GetWho() { return m_who; }
    int GetState() { return m_state; }
    void Cancel();
    void Accept() { m_state = 2; }
    void Stop() { m_state = 5; }
    int m_0;
    int m_4;
    unsigned char m_idx;
    char _09[3];
    int m_who;                      // +0x0c
    int m_state;
    int _14[0x1c];
};
struct s_GAM_dlList {               // 0x220 bytes
    int m_0;
    unsigned int m_num;
    c_GAM_download *Get(unsigned int i) { return m_list + i; }
    c_GAM_download *m_list;
    int _0c[0x85];
};
struct s_GAM_dlReq { char *m_path; int m_4; };
struct s_GAM_dlJob {                // 0x28 bytes
    int m_to;
    int m_port;
    int m_8;
    int m_c;
    int _10[3];
    s_GAM_dlReq *m_req;
    s_GAM_dlReq *m_req2;
    void (*m_proc)(int to, int b);
};
class c_GAM_list84 {
public:
    int Add(int *src);                              // 0x1016d4b0
    int m_0;
};

void GAM_10003180(const char *s, ...);              // 0x10003180
c_GAM_pickup *GAM_GlowFind(int id);                 // 0x100cd590
void GAM_BombingMP_Init(int id, float *pos);        // 0x100d1e50
void GAM_SrvBanDlgUpdate(float dt);                    // 0x10140b30
int GAM_IsLocal(int id);                            // 0x10142950
void GAM_KickCmd(int id, int a, int b);             // 0x101437d0
c_GNET_player *GAM_MP_FindPlayer(int id);           // 0x1014b590
void GNET_SRV_Done();                               // 0x1014c380
void GNET_SRV_AddClient(void *msg);                 // 0x1014e340
void GNET_SRV_RemoveClient(void *msg, int send);    // 0x1014e5a0
int GNET_CLN_LoadDone(int id, int rejoin);          // 0x1014ec40
int GAM_10150890(int from, unsigned char *m);       // 0x10150890
int GNET_SRV_RecoverPlayer(int from, unsigned char *m); // 0x10151ee0
int GAM_101525b0(int from, unsigned char *m);       // 0x101525b0
int GNET_SRV_Loadout(int from, unsigned char *m);   // 0x10153720
void GAM_NetPlayersTick(float dt);                  // 0x10155bc0
int GAM_10156680(int from, unsigned char *m);       // 0x10156680
void GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0
int GNET_SRV_CreateItem(int id, unsigned char *m, int from, int *len); // 0x101614f0
int GAM_101618a0(int from, unsigned char *m);       // 0x101618a0
void GAM_10161b90(s_GAM_msgSnd *m);                 // 0x10161b90
void GAM_101627f0(int i);                           // 0x101627f0
int GNET_SRV_CB_ClassReq(int from, unsigned char *m); // 0x101633a0
int GAM_SrvChat(int from, unsigned char *m);        // 0x10163990
void GAM_SendPings(float dt);                       // 0x10164260
int GAM_101643a0(int from, unsigned char *m);       // 0x101643a0
void GAM_KickTick(float dt);                        // 0x10164600
void GAM_ConLog(char *text);                        // 0x10165480
void GAM_WatchConns(float dt);                      // 0x101657e0
int GAM_10166140(int from, unsigned char *m);       // 0x10166140
int GNET_SRV_ConsoleCmd(int from, unsigned char *m); // 0x10167aa0
void GAM_1016b4b0(int a, int b);                    // 0x1016b4b0
void GAM_1016ba20(int a, void *msg);                // 0x1016ba20
int GNET_SRV_OnGetMwpId(int who, unsigned char *p); // 0x1016bdd0
void GAM_1016d690(int to, int b);                   // 0x1016d690
void GNET_SRV_StartDownload(int to);                // 0x1016d790
int GAM_1016e880(const unsigned char *s, unsigned int *out); // 0x1016e880
c_GAM_mwp *GAM_MWP_FindC8(short v);                 // 0x101d0b20
void GAM_BTRAP_Update(int a, int id, int c, int own, c_Vector3 *pos, int send); // 0x101d1010
void GAM_BTRAP_Remove(int id, int send, int boom);  // 0x101d11f0
void GAM_Claymore_Update(int a, int id, int own, c_Vector3 *pos, float ang, int send); // 0x101d4170
void GAM_MineRemove(int id, int boom, int own, int req, int send); // 0x101d42c0

extern int g_1020da7c;
extern void *g_1020da80;
extern int g_102198dc;              // next booby trap id
extern int g_102198e4;              // next claymore id
extern c_GAM_srvSlot g_106b4378;
extern c_GAM_evq g_1071d050;
extern unsigned int g_10777f00;
extern c_GAM_srvInfo g_107793b0;
extern c_GAM_votes g_1079ca30;
extern s_GAM_msg3 g_1079ca84;
extern s_GAM_msgSnd g_1079ca90;
extern s_GAM_msgSC g_1079e0a8;
extern unsigned int g_1079e13c;
extern int g_1079e140;
extern s_GAM_msg2 g_107ad07e;
extern s_GAM_dlList g_107ad080[];
extern c_GAM_list84 g_107ad2a0;
extern char g_107ad6e0[];
extern unsigned int g_107ae998;
extern unsigned char g_107ae99c;
extern c_GNET_player *g_107ae9c8[64];
extern s_GAM_msgS g_107aedbd;
extern unsigned char g_107af228[60000];
extern s_GAM_msgI g_107bdc88;
extern unsigned int g_107bddf8;
extern s_GAM_cln12 g_107bde00[];
extern float g_107c021c;
extern int g_107c0220;
extern c_GAM_kickList g_107c03b0;
extern s_GAM_msgII g_107c0c10;
extern int g_107c0c24[];
extern s_GAM_msgI g_107c0d28;
extern c_GNET_player *g_107c0fa0;
extern s_GAM_msgBig g_107c104c;
extern float g_107cfc24;
extern int g_107cfc40;
extern char g_107cfc5c[];
extern int g_1080d5e0[0x1000];

inline void c_GAM_download::Cancel()
{
    if (m_0) {
        g_1079ca84.m_msg = 0x80;
        g_1079ca84.m_kind = 3;
        g_1079ca84.m_idx = m_idx;
        GAM_NetSend(m_who, &g_1079ca84, 3, 1, 0);
    }
    m_state = 5;
}
inline c_GNET_player *GNET_SRV_SearchPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->GetId() == id)
            return g_107ae9c8[i];
    return 0;
}

inline int GNET_GetClientIP(int id, char *ip, int max)
{
    s_NetAddress a;
    memset(&a, 0, sizeof(a));
    a.m_len = sizeof(a);
    a.m_text = ip;
    a.m_max = max;
    unsigned int r = NET_GetClientAddress(g_1020da80, (void *)id, &a);
    return r == 0 || r == 0x10b || r == 0xa;
}

// upload manager
inline int GNET_SRV_DlHashes(int from, unsigned char *p)
{
    s_GAM_dlList *l = &g_107ad080[p[2]];
    for (unsigned int i = 0; i < l->m_num; i++)
        if (l->m_list[i].GetWho() == from)
            return l->m_list[i].RecvHashes((char *)p, 0);
    c_GAM_download d;
    return d.RecvHashes((char *)p, 1);
}
inline void GNET_SRV_DlAnswer(int from, unsigned char *p)
{
    s_GAM_dlList *l = &g_107ad080[p[2]];
    for (unsigned int i = 0; i < l->m_num; i++)
        if (l->m_list[i].GetWho() == from) {
            if (l->Get(i)->GetState() != 4) {
                COM_message("SRV_DataAnswer error");
                l->Get(i)->Cancel();
            }
            l->Get(i)->Accept();
            return;
        }
}
inline int GNET_SRV_DlPath(int from)
{
    char path[0x100];
    if (!g_1071d050.GetPath(path))
        return 2;
    s_GAM_dlReq r;
    s_GAM_dlJob j;
    r.m_path = path;
    r.m_4 = 0;
    j.m_port = 0x466;
    j.m_8 = 1;
    j.m_c = g_1071d050.m_0;
    j.m_req = &r;
    j.m_req2 = &r;
    j.m_to = from;
    j.m_proc = GAM_1016d690;
    g_107ad2a0.Add((int *)&j);
    return 2;
}
inline void GNET_SRV_DlStop(int from, unsigned char *p)
{
    s_GAM_dlList *l = &g_107ad080[p[2]];
    for (unsigned int i = 0; i < l->m_num; i++)
        if (l->m_list[i].GetWho() == from)
            l->m_list[i].Stop();
}
inline int GNET_SRV_InfoReq(int from, char c)
{
    if (from) {
        g_107c104c.m_msg = 0x6b;
        unsigned int n = g_107793b0.Pack((unsigned char *)&g_107c104c.m_who, 59999);
        GAM_NetSend(from, &g_107c104c, n + 1, 1, 0);
    } else
        g_107793b0.Save();
    return 2;
}
inline int GNET_SRV_BigMsg(int from, unsigned char *p)
{
    int to = *(unsigned short *)(p + 1);
    int n = *(int *)(p + 4);
    memcpy(&g_107c104c, p, n);
    g_107c104c.m_msg = 0x67;
    g_107c104c.m_who = from;
    g_107c104c.m_c = 1;
    if (to)
        GAM_NetSend(to, &g_107c104c, n, 1, 0);
    else
        GAM_1016ba20(0, &g_107c104c);
    return n;
}
inline void GNET_SRV_MwpEnter(int from, unsigned short id)
{
    c_GAM_mwp *m = GAM_MWP_FindC8(id);
    if (m && !m->GetWho()) {
        c_GNET_player *pl = GNET_SRV_SearchPl(from);
        if (pl && pl->m_pl) {
            s_GAM_msgSS s;
            m->Enter(from);
            s.m_msg = 0x79;
            s.m_mwp = id;
            s.m_who = from;
            GAM_NetSend(2, &s, 5, 1, 0);
        }
    }
}
inline void GNET_SRV_MwpLeave(unsigned short id)
{
    c_GAM_mwp *m = GAM_MWP_FindC8(id);
    if (m)
        m->Leave();
    g_107aedbd.m_msg = 0x7b;
    g_107aedbd.m_id = id;
    GAM_NetSend(2, &g_107aedbd, 3, 1, 0);
}
inline int GNET_SRV_Traffic_Came(int from, unsigned char *p)
{
    unsigned int i;
    for (i = 0; i < g_107bddf8; i++)
        if (g_107bde00[i].m_id == from)
            return g_107bde00[i].GetPing()->OnMsg(p);
    int r = GAM_1016e880(p, &i);
    if (r)
        COM_message("GNET_SRV_Traffic_Came() a sakra");
    return i;
}
inline int GNET_SRV_SelfDamage(int from, unsigned char *p)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (!pl)
        return 5;
    if (!pl->m_pl)
        return 5;
    pl->SRV_DoDamage(*(float *)(p + 1), from, 0, 0, 0);
    g_107c0d28.m_msg = 0x1c;
    g_107c0d28.m_id = pl->m_pl->GetStats()->m_health;
    GAM_NetSend(from, &g_107c0d28, 5, 1, 0);
    return 5;
}
inline int GNET_SRV_Drop(int id)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(id);
    if (!pl) {
        COM_message("GNET_SRV_SearchPl() failed");
        return 5;
    }
    if (pl->m_pl)
        pl->m_pl->DropPickups();
    return 5;
}
inline void GNET_SRV_TeamMsg(int from, unsigned char *p)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (pl) {
        g_1079e0a8.m_msg = 2;
        g_1079e0a8.m_c = p[1];
        g_1079e0a8.m_id = from;
        for (unsigned int i = 0; i < 64; i++)
            if (g_107ae9c8[i] && g_107ae9c8[i]->m_state != 2 && g_107ae9c8[i]->m_side == pl->m_side && g_107ae9c8[i] != pl)
                GAM_NetSend(g_107ae9c8[i]->GetId(), &g_1079e0a8, 4, 1, 0);
    }
}
inline void GNET_SRV_Watch(int from, int id)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (pl && GAM_MP_FindPlayer(id))
        pl->m_2fe8 = id;
}
inline void GAM_ConLogIn(char *text)
{
    if (strlen(g_107cfc5c) <= 0x30958) {
        SYSTEMTIME st;
        char buf[0x20];
        GetLocalTime(&st);
        sprintf(buf, "%02d:%02d:%02d.%03d: ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        strcat(g_107cfc5c, buf);
        strcat(g_107cfc5c, text);
        strcat(g_107cfc5c, "\n");
    }
}
inline void GNET_SRV_WantDelete_Dummy(int id)
{
    sprintf(g_107ad6e0, "send GNET_SRV_WantDelete_Dummy %d", id);
    GAM_ConLogIn(g_107ad6e0);
    g_107ae99c = 0x3d;
    g_107ae998 = NET_SendMessage(g_1020da80, (void *)id, 1, &g_107ae99c, 1);
    if (g_107ae998 != 0 && g_107ae998 != 0x10b && g_107ae998 != 0xa)
        LG(1, "GNET_SRV_WantDelete_Dummy [%d] 001", id);
}
inline void GNET_SRV_Msg12(int id)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(id);
    if (pl) {
        pl->m_2f74 = 2.5f;
        g_107ae99c = 0x69;
        GAM_NetSend(id, &g_107ae99c, 1, 1, 0);
    }
}
inline void GNET_SRV_Reload(int from, unsigned char *p)
{
    int id = *(int *)(p + 1);
    c_GNET_player *pl;
    if (id) {
        pl = GNET_SRV_SearchPl(id);
        if (pl)
            pl->m_2f78 = 2.5f;
    } else {
        pl = GAM_MP_FindPlayer(from);
        if (pl)
            pl->m_net.DoReload(0, 0);
    }
}
inline void GNET_SRV_CheckVer(int from, unsigned int v)
{
    if (g_10777f00 > 0 && g_10777f00 <= v) {
        g_107ad07e.m_msg = 0x4d;
        g_107ad07e.m_c = 4;
        GAM_NetSend(from, &g_107ad07e, 2, 1, 0);
        g_107c0c10.m_msg = 0x55;
        g_107c0c10.m_a = 4;
        g_107c0c10.m_b = from;
        GAM_NetSend(2, &g_107c0c10, 9, 1, 0);
        g_107c03b0.Add(from, 4);
    }
}
inline int GNET_SRV_Btrap(unsigned char *p)
{
    s_GAM_msgBtrap *m = (s_GAM_msgBtrap *)p;
    if (!m->m_1) {
        m->m_1 = g_102198dc;
        g_102198dc++;
    } else {
        c_GNET_player *pl = GNET_SRV_SearchPl(m->m_own);
        pl->m_net.Tick();
    }
    GAM_BTRAP_Update(m->m_1, m->m_5, m->m_0d, m->m_own, &m->m_pos, 0);
    return 0x29;
}
inline int GNET_SRV_Claymore(unsigned char *p)
{
    s_GAM_msgClay *m = (s_GAM_msgClay *)p;
    if (!m->m_1) {
        m->m_1 = g_102198e4;
        g_102198e4++;
    } else {
        c_GNET_player *pl = GNET_SRV_SearchPl(m->m_own);
    }
    GAM_Claymore_Update(m->m_1, m->m_5, m->m_own, &m->m_pos, m->m_ang, 0);
    return 0x1d;
}
inline void GNET_SRV_HitReset(int from)
{
    g_107aedbd.m_msg = 0x3f;
    g_107aedbd.m_id = from;
    GAM_NetSend(2, &g_107aedbd, 3, 0, 0);
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (pl)
        pl->m_net.Reset();
}
inline void GNET_SRV_HitTouch(int from, unsigned char *p)
{
    g_107aedbd.m_msg = 0x3f;
    g_107aedbd.m_id = from;
    GAM_NetSend(2, &g_107aedbd, 3, 0, 0);
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (pl)
        pl->m_net.Touch(p[1] * 0.1f, p[2]);
}
inline void GNET_SRV_MissingPl(int from, int id)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(id);
    sprintf(g_107ad6e0, "%d has missing player: %d  [%08x]", from, id, pl);
    GAM_ConLog(g_107ad6e0);
    if (pl)
        pl->SendCreateMessageToClient(from);
}
inline void GNET_SRV_PickUp(int from, unsigned char *p)
{
    s_GAM_msgI *m = (s_GAM_msgI *)p;
    c_GAM_pickup *it = GAM_GlowFind(*(int *)(p + 1));
    if (it && it->m_30 && (it->m_30->m_a || it->m_30->m_b)) {
        c_GNET_player *pl = GNET_SRV_SearchPl(from);
        if (pl)
            pl->m_net.AddAmmo(it);
        it->Taken();
        g_107bdc88.m_msg = 0x39;
        g_107bdc88.m_id = m->m_id;
        GAM_NetSend(from, &g_107bdc88, 5, 1, 0);
    }
}
inline int GNET_SRV_Explosion(unsigned char *p)
{
    s_GAM_msgSnd *m = (s_GAM_msgSnd *)p;
    GAM_10161b90(m);
    g_1079ca90.m_msg = 0x47;
    g_1079ca90.m_pos = m->m_pos;
    g_1079ca90.m_0d = m->m_0d;
    g_1079ca90.m_11 = m->m_11;
    g_1079ca90.m_15 = m->m_15;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_state == 4)
            GAM_NetSend(g_107ae9c8[i]->GetId(), &g_1079ca90, 0x19, 1, 0);
    return 0x19;
}
inline void GNET_SRV_KickReq(int from, int id)
{
    if (g_107c0fa0 && g_107c0fa0->GetId() == id)
        return;
    if (GAM_IsLocal(id))
        return;
    c_GNET_player *pl = GAM_MP_FindPlayer(id);
    if (!pl)
        return;
    switch (pl->m_state) {
    case 1:
    case 2:
        return;
    }
    if (GAM_IsLocal(from)) {
        GAM_KickCmd(id, 1, 0);
        return;
    }
    g_1079ca30.Start(1, &id, 4, from);
}
inline int GNET_SRV_NewItem(int from, unsigned char *p)
{
    int n;
    GNET_SRV_CreateItem(from, p, 0, &n);
    return n;
}
inline void GNET_SRV_Bombing(int from, unsigned char *p)
{
    GAM_BombingMP_Init(from, (float *)(p + 1));
}
inline void GNET_SRV_Msg60(int from) { g_107c0c24[g_107cfc40++] = from; }
inline void GNET_SRV_Msg52(int from, unsigned char *p)
{
    unsigned char c = p[1];
    g_1079e0a8.m_msg = 0x51;
    g_1079e0a8.m_id = from;
    g_1079e0a8.m_c = c;
    GAM_NetSend(2, &g_1079e0a8, 4, 0, 0);
}
inline void GNET_SRV_Msg59(int from, int a, int b)
{
    c_GNET_player *pl = GNET_SRV_SearchPl(from);
    if (pl)
        pl->m_net.Func_101690b0(a, b);
}
inline int GNET_SRV_SetVar(unsigned char *p)
{
    s_GAM_msgII *m = (s_GAM_msgII *)p;
    g_1080d5e0[m->m_a] = m->m_b;
    GAM_101627f0(m->m_a);
    return 9;
}

// STUB: GAME 0x1015a870 complete logic; the upload list entry address is computed in another register order
int GNET_DoTick_Host(float dt)
{
    // the order of the declarations and the names decide the stack slots
    unsigned char *pos;
    unsigned long step;             // length of the current message
    int id;
    unsigned long size;             // bytes left
    s_GAM_evt5 evt;
    int res;
    int from;
    unsigned long len0;             // length of the whole packet

    res = 0;
    if (g_107c0220) {
        GNET_SRV_Done();
        return 0;
    }
    COM_EXCP_SetProc(0, 0x11231d);
    GAM_NetPlayersTick(dt);
    COM_EXCP_SetProc(0, 0x11231e);
    GAM_SendPings(dt);
    COM_EXCP_SetProc(0, 0x11231f);
    GAM_KickTick(dt);
    COM_EXCP_SetProc(0, 0x112320);
    GAM_SrvBanDlgUpdate(dt);
    COM_EXCP_SetProc(0, 0x112321);
    if (g_1020da7c == 3) {
        g_107c021c += dt;
        if (g_107c021c > 60.0f) {
            g_107c021c = 0;
            GAM_SrvUpdate(0, 0, 0, 1, 1);
        }
    }
    COM_EXCP_SetProc(0, 0x112322);
    if (g_1020da7c != 2)
        GAM_WatchConns(dt);
    COM_EXCP_SetProc(0, 0x112323);
    do {
        COM_EXCP_SetProc(0, 0x112324);
        size = 60000;
        g_107ae998 = NET_ReadMessages(g_1020da80, (void **)&from, 0, g_107af228, &size);
        COM_EXCP_SetProc(0, 0x112325);
        len0 = size;
        if (g_107ae998 == 0xa) {
            COM_EXCP_SetProc(0, 0x112326);
            COM_message("GNET_DoTick_Host: NET_ReadMessages : NET_ERR_BUFFERSMALL");
            return 0;
        }
        if (g_107ae998)
            break;
        pos = g_107af228;
        evt.m_type = 0xf;
        evt.m_from = from;
        evt.m_a = size;
        evt.m_b = (int)pos;
        evt.m_c = 0;
        g_1071d050.Push(&evt);
        if (evt.m_c)
            return 0;
        res = 1;
        g_1079e13c += size;
        g_1079e140++;
        COM_EXCP_SetProc(0, 0x112327);
        if (from != 4) {
            COM_EXCP_SetProc(0, 0x11232b);
            __try {
                while (size > 0) {
                    if (*pos != 0x17)
                        GAM_10003180("mess: %d  from: %d  [%2.3f]", *pos, from, g_107cfc24);
                    COM_EXCP_SetProc(0, *pos + 740000);
                    switch (*pos) {
                    case 0x81:
                        switch (pos[1]) {
                        case 1:
                            step = GNET_SRV_DlHashes(from, pos);
                            break;
                        case 2:
                            GNET_SRV_DlAnswer(from, pos);
                            step = 3;
                            break;
                        case 4:
                            step = GNET_SRV_DlPath(from);
                            break;
                        case 3:
                            GNET_SRV_DlStop(from, pos);
                            step = 3;
                            break;
                        default:
                            step = 0;
                            COM_message("unsup: NTM_CLN_UPLOADMANAGER: %d", pos[1]);
                            break;
                        }
                        break;
                    case 0x84:
                        step = *(int *)(pos + 1);
                        evt.m_type = 4;
                        evt.m_from = from;
                        evt.m_a = step;
                        evt.m_b = (int)(pos + 5);
                        g_1071d050.Push(&evt);
                        step += 5;
                        break;
                    case 0x85:
                        evt.m_type = 0x190;
                        evt.m_from = from;
                        evt.m_a = pos[1];
                        evt.m_b = *(int *)(pos + 2);
                        evt.m_c = *(int *)(pos + 6);
                        g_1071d050.Push(&evt);
                        step = 10;
                        break;
                    case 0x86:
                        g_106b4378.Leave(from, (char *)pos + 1);
                        step = 0x15;
                        break;
                    case 0x87:
                        GNET_SRV_StartDownload(from);
                        step = 1;
                        break;
                    case 0x65:
                        GAM_1016b4b0(from, pos[1]);
                        step = 2;
                        break;
                    case 0x6a:
                        step = GNET_SRV_InfoReq(from, pos[1]);
                        break;
                    case 0x6c:
                        step = GNET_SRV_OnGetMwpId(from, pos);
                        break;
                    case 0x78:
                        GNET_SRV_MwpEnter(from, *(unsigned short *)(pos + 1));
                        step = 3;
                        break;
                    case 0x7a:
                        GNET_SRV_MwpLeave(*(unsigned short *)(pos + 1));
                        step = 3;
                        break;
                    case 0x68:
                        step = GNET_SRV_BigMsg(from, pos);
                        break;
                    case 0x6e:
                    case 0x6f:
                    case 0x70:
                        step = GNET_SRV_Traffic_Came(from, pos);
                        break;
                    case 0x4b:
                        step = GAM_101643a0(from, pos);
                        break;
                    case 3:
                        evt.m_type = 0x68;
                        evt.m_from = from;
                        g_1071d050.Push(&evt);
                        step = GNET_CLN_LoadDone(from, 0);
                        break;
                    case 0x14:
                        step = GAM_10150890(from, pos);
                        break;
                    case 0xb:
                        step = GNET_SRV_RecoverPlayer(from, pos);
                        break;
                    case 0x17:
                        step = GAM_101525b0(from, pos);
                        break;
                    case 0x19:
                        step = GNET_SRV_Loadout(from, pos);
                        break;
                    case 0x1b:
                        step = GNET_SRV_SelfDamage(from, pos);
                        break;
                    case 0x1e:
                        step = GNET_SRV_Drop(*(int *)(pos + 1));
                        break;
                    case 0x1f:
                        step = GNET_SRV_CB_ClassReq(from, pos);
                        break;
                    case 0x22:
                        step = GAM_SrvChat(from, pos);
                        break;
                    case 1:
                        GNET_SRV_TeamMsg(from, pos);
                        step = 2;
                        break;
                    case 0x4f:
                        GNET_SRV_Watch(from, *(int *)(pos + 1));
                        step = 5;
                        break;
                    case 0x3c:
                        GNET_SRV_WantDelete_Dummy(from);
                        step = 1;
                        break;
                    case 0x12:
                        GNET_SRV_Msg12(*(int *)(pos + 1));
                        step = 5;
                        break;
                    case 0x24:
                        GNET_SRV_Reload(from, pos);
                        step = 5;
                        break;
                    case 0x28:
                        GNET_SRV_CheckVer(from, *(int *)(pos + 1));
                        step = 5;
                        break;
                    case 0xf:
                        step = GAM_10156680(from, pos);
                        break;
                    case 0x2d:
                        step = GNET_SRV_Btrap(pos);
                        break;
                    case 0x2f:
                        GAM_BTRAP_Remove(*(int *)(pos + 1), 1, *(int *)(pos + 5));
                        step = 9;
                        break;
                    case 0x7c:
                        step = GNET_SRV_Claymore(pos);
                        break;
                    case 0x7e:
                        GAM_MineRemove(*(int *)(pos + 2), pos[1], *(int *)(pos + 6), 0, 1);
                        step = 10;
                        break;
                    case 0x3e:
                        GNET_SRV_HitReset(from);
                        step = 1;
                        break;
                    case 0x4e:
                        GNET_SRV_HitTouch(from, pos);
                        step = 3;
                        break;
                    case 0x42:
                        GNET_SRV_MissingPl(from, *(unsigned short *)(pos + 1));
                        step = 3;
                        break;
                    case 0x32:
                        step = GNET_SRV_NewItem(from, pos);
                        break;
                    case 0x35:
                        step = GAM_101618a0(from, pos);
                        break;
                    case 0x38:
                        GNET_SRV_PickUp(from, pos);
                        step = 5;
                        break;
                    case 0x46:
                        step = GNET_SRV_Explosion(pos);
                        break;
                    case 0x48:
                        GNET_SRV_KickReq(from, *(unsigned short *)(pos + 1));
                        step = 3;
                        break;
                    case 0x4a:
                        g_1079ca30.Func_1013fd30(*(int *)(pos + 2), *(int *)(pos + 6), pos[1]);
                        step = 10;
                        break;
                    case 0x52:
                        GNET_SRV_Msg52(from, pos);
                        step = 2;
                        break;
                    case 0x53:
                        GNET_SRV_Bombing(from, pos);
                        step = 9;
                        break;
                    case 0x56:
                        step = GAM_10166140(from, pos);
                        break;
                    case 0x58:
                        step = GNET_SRV_ConsoleCmd(from, pos);
                        break;
                    case 0x59:
                        GNET_SRV_Msg59(from, pos[1], pos[2]);
                        step = 3;
                        break;
                    case 0x60:
                        GNET_SRV_Msg60(from);
                    case 0x62:
                        step = 1;
                        break;
                    case 0x5a:
                        step = GNET_SRV_SetVar(pos);
                        break;
                    case 0x64:
                        NSP_Server_PutMessage(from, pos + 1, &step);
                        step++;
                        break;
                    default: {
                        char fname[0x100];
                        FILE *f;
                        char text[0x100];
                        char ip[0x100];
                        char *plname;
                        c_GNET_player *who;
                    bad:
                        evt.m_type = 0x11;
                        evt.m_from = from;
                        evt.m_a = len0;
                        evt.m_b = (int)g_107af228;
                        g_1071d050.Push(&evt);
                        COM_CreateDirectory("dev\\msgerr");
                        sprintf(fname, "dev\\msgerr\\msg%d%d.dat", timeGetTime(), rand());
                        SetFileAttributes(fname, FILE_ATTRIBUTE_NORMAL);
                        f = fopen(fname, "wb");
                        if (f) {
                            fwrite(g_107af228, 1, len0, f);
                            fclose(f);
                        }
                        who = GNET_SRV_SearchPl(from);
                        if (who)
                            plname = who->m_name;
                        else
                            plname = "#undefpl#";
                        if (!GNET_GetClientIP(from, ip, sizeof(ip)))
                            strcpy(ip, "unknown");
                        sprintf(text, "msg size: %d/%d/%d cl:%d plname: %s ip: %s msg_filename: %s", len0, size, step,
                                from, plname, ip, fname);
                        COM_AddToLogFile("dev\\msgerr\\msgerrlog.txt", text);
                        step = 0;
                        break;
                    }
                    }
                    if (!step)
                        break;
                    if (step > size)
                        goto bad;
                    size -= step;
                    pos += step;
                }
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                char fname[0x100];
                char ipadr[0x80];
                c_GNET_player *player;
                FILE *f;
                SYSTEMTIME st;
                char text[0x100];
                GetLocalTime(&st);
                sprintf(fname, "dev\\srvexcp\\%d-%02d-%02d-%02d-%02d-%02d-%03d.msg", st.wYear, st.wMonth, st.wDay,
                        st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
                COM_CreateDirForFile(fname);
                f = fopen(fname, "wb");
                if (f) {
                    fwrite(g_107af228, 1, len0, f);
                    fclose(f);
                }
                if (!GNET_GetClientIP(from, ipadr, sizeof(ipadr))) {
                    ipadr[0] = 'X';
                    ipadr[1] = 0;
                }
                player = GNET_SRV_SearchPl(from);
                if (player)
                    sprintf(text, "Exception, plid %d  name: %s status: %d  ip: %s , msg saved to '%s'", from,
                            player->m_name, player->m_status, ipadr, fname);
                else
                    sprintf(text, "Exception, plid %d ip: %s , msg saved to '%s'", from, ipadr, fname);
                COM_AddToLogFile("dev\\srvexcp\\log.txt", text);
            }
        } else {
            COM_EXCP_SetProc(0, 0x112328);
            switch (*(int *)(g_107af228 + 4)) {
            case 3:
                COM_EXCP_SetProc(0, 0x112329);
                GNET_SRV_AddClient(pos);
                COM_EXCP_SetProc(0, 0xab5f9b);
                break;
            default:
                COM_message("Unknown system message");
                break;
            case 4:
                COM_EXCP_SetProc(0, 0x11232a);
                id = *(int *)(g_107af228 + 8);
                g_107c03b0.Remove(id);
                COM_EXCP_SetProc(0, 0xab5fa5);
                GNET_SRV_RemoveClient(g_107af228, 0);
                COM_EXCP_SetProc(0, 0xab5fa6);
                break;
            }
        }
    } while (1);
    return res;
}
