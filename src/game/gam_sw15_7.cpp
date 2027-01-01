// Multiplayer recover and loadout messages, console commands, item pick-up check, main game tick.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 v) const;         // 0x100249b0
    void operator+=(c_Vector3 b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
    }
};
inline c_Vector3 V_AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

struct s_INP_UniControl;
struct s_COM_sarea { unsigned int m_wet : 1; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *u);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) void PHS_SetWetArea(int on);

extern HANDLE g_1077774c;
struct s_GAM_mode { int m_0; };
class c_GAM_misEnd { public: void Die(class c_GAM_player *p); }; // 0x101366e0
extern c_GAM_misEnd g_10777d28;

struct s_GAM_wpMode { short m_ammo; short _02[25]; };
struct s_GAM_wpDef {
    int _00[29];
    int m_74;
    int _78[7];
    char m_94[20];
    short _a8;
    s_GAM_wpMode m_aa[2];
};
class c_GAM_weapon {
public:
    s_GAM_wpDef *m_0;
    int _04[8];
    float m_24;
    int _28[6];
    float m_40;
    int _44[2];
    float m_4c;
};
class c_GAM_posNode {
public:
    c_Vector3 GetPos();                             // 0x100427e0
    c_Vector3 ToWorld(c_Vector3 v);                 // 0x1017a8b0
};
struct s_GAM_vehPart { int _00; c_GAM_posNode *m_4; };
struct s_GAM_veh { s_GAM_vehPart *m_0; };
struct s_GAM_state { int _00[2]; float m_8; };
class c_GAM_player {
public:
    void LeaveAny();                                // 0x1017cb00
    void SetCollide(int on);                        // 0x1017eb90
    void Func_10190a70(void *r);                    // 0x10190a70
    void Func_10181510(float a, int b, int c, int d); // 0x10181510
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930
    s_GAM_wpDef *CurDef()
    {
        if (!m_448 && m_4 == 3)
            EnsureWeapon();
        if (!m_448)
            return 0;
        return m_448->m_0;
    }
    c_Vector3 ViewPos(int a)
    {
        if (m_14)
            return m_34;
        float t = m_328;
        c_Vector3 r;
        r = m_d0;
        r += GetViewOffset(t, a);
        return r;
    }
    int Busy()
    {
        if (!m_448)
            return 0;
        if (m_6c8 || m_448->m_40 > 0.0f)
            return 1;
        if (m_448->m_0->m_74)
            return 0;
        if (m_448->m_4c > 0.0f || m_448->m_24 < 1.0f)
            return 1;
        return 0;
    }
    float GetAngle()
    {
        switch (m_14) {
        default:
            return m_fc;
        case 2:
            break;
        }
        c_GAM_posNode *n = m_18->m_0->m_4;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        v = n->ToWorld(v) - n->GetPos();
        return (float)atan2(v.x, v.y) + m_30;
    }
    void CheckPickup();

    int m_0;
    int m_4;
    int _08[3];
    int m_14;
    s_GAM_veh *m_18;
    int _1c[5];
    float m_30;
    c_Vector3 m_34;
    int _40[35];
    unsigned int m_cc;
    c_Vector3 m_d0;
    int _dc[8];
    float m_fc;
    int _100[116];
    s_GAM_state *m_2d0;
    int _2d4[21];
    float m_328;
    int _32c[51];
    c_GAM_weapon *m_3f8[20];
    c_GAM_weapon *m_448;
    int _44c[2];
    short m_454[32];
    int _494[118];
    unsigned int m_66c;
    int _670[18];
    unsigned int m_6b8;
    int m_6bc;
    int _6c0[2];
    int m_6c8;
};
extern c_GAM_player *g_1080d458;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];

struct s_GAM_plRec { int m_0, m_4; int _08[38]; };
struct s_GAM_loadout { int m_0; int m_4; unsigned int m_8[20]; };
struct s_GAM_mpPl {
    int m_id;
    int _04[2];
    unsigned int m_c;
    int m_10;
    int _14[3];
    unsigned int m_20;
    int _24;
    char m_name[0xcc];              // +0x28
    c_GAM_player *m_f4;
    int _f8[8];
    float m_118;
    float m_11c;
    s_GAM_plRec m_120;
    s_GAM_plRec m_1c0;
    int _260[3];
    int m_26c[0xaaf];
    int _2d28[28];
    s_GAM_loadout *m_2d98;
    char m_2d9c[64];
    char m_2ddc[0x80];
    s_GAM_loadout *m_2e5c;
    char m_2e60[64];
    char m_2ea0[0x80];
    int _2f20[19];
    int m_2f6c;
    int _2f70[22];
    unsigned int m_2fc8;
    int m_2fcc;
    int _2fd0[4];
    int m_2fe0;
};
extern s_GAM_mpPl *g_107ae9c8[64];
extern char g_107ad6e0[];
extern char g_107cfc5c[];
inline s_GAM_mpPl *GNET_Find(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}
inline void GNET_AddLog(char *s)
{
    if (strlen(g_107cfc5c) <= 199000) {
        SYSTEMTIME t;
        char buf[32];
        GetLocalTime(&t);
        sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
        strcat(g_107cfc5c, buf);
        strcat(g_107cfc5c, s);
        strcat(g_107cfc5c, "\n");
    }
}
inline void GNET_PL_Dead(int id)
{
    s_GAM_mpPl *p = GNET_Find(id);
    if (!p)
        return;
    if (p->m_20 > 3)
        p->m_20 = 3;
    memset(&p->m_120, 0, sizeof(p->m_120));
    memset(&p->m_1c0, 0, sizeof(p->m_1c0));
    if (p->m_f4) {
        if (p->m_f4->m_14)
            p->m_f4->LeaveAny();
        p->m_f4->m_0 = 0;
        if (p->m_f4 == g_1080d458)
            g_1080d458 = 0;
    }
}
#pragma pack(push, 1)
struct s_GAM_msgRecov { char m_0; int m_1; c_Vector3 m_5; float m_11; int m_15; };
struct s_GAM_msgLoad {
    char m_0;
    char m_1;
    int m_2;
    int m_6;
    int m_a;
    char m_e[64];
    unsigned char m_4e[20];
    char m_62[0x80];
};
struct s_GAM_msgId { char m_0; int m_1; };
struct s_GAM_msg10b { char m_0; char m_1; int m_2; int m_6; };
struct s_GAM_msgWp { char m_0, m_1, m_2, m_3, m_4; };
struct s_GAM_msg3 { char m_0, m_1, m_2; };
struct s_GAM_msg4 { char m_0; short m_1; char m_3; };
struct s_GAM_voteMap { char m_0; int m_1; char m_5[251]; };
#pragma pack(pop)
struct s_GAM_recovInfo { c_Vector3 m_0; float m_c; int m_10; int m_14; };

// STUB: GAME 0x10152070 ecx/edx choice for the constant 1
int GNET_PL_Recover(s_GAM_msgRecov *m, int skip)
{
    if (skip)
        return 0x19;
    if ((float)fabs(m->m_5.x) > 100000.0f)
        LG(2, "pl pos error GNET_PL_Recover : %2.2f %2.2f %2.2f", m->m_5.x, m->m_5.y, m->m_5.z);
    s_GAM_mpPl *pl = GNET_Find(m->m_1);
    if (!pl)
        return 0x19;
    memset(pl->m_26c, 0, sizeof(pl->m_26c));
    sprintf(g_107ad6e0, "GNET_PL_Recover: %d [%s]", pl->m_id, pl->m_name);
    GNET_AddLog(g_107ad6e0);
    pl->m_2fe0 = m->m_15;
    pl->m_2fc8 = timeGetTime();
    pl->m_2fcc = 1;
    if (!pl->m_f4) {
        COM_message("GNET_PL_Recover() failed 002");
        return 0x19;
    }
    pl->m_2fcc = 2;
    if (pl->m_f4->m_0 == 1)
        GNET_PL_Dead(pl->m_id);
    pl->m_2fcc = 3;
    pl->m_120.m_4 = 1;
    pl->m_20 = 5;
    s_GAM_recovInfo r;
    r.m_0 = m->m_5;
    r.m_c = m->m_11;
    r.m_14 = pl->m_10 == 1;
    r.m_10 = (unsigned char)pl->m_c >> 2 & 1;
    memset(&pl->m_120, 0, sizeof(pl->m_120));
    float *q = (float *)&pl->m_120;
    *(c_Vector3 *)(q + 5) = m->m_5;
    q[10] = m->m_11;
    q[11] = m->m_11;
    q[13] = m->m_11;
    pl->m_11c = 1.0f;
    pl->m_118 = 1.0f;
    pl->m_120.m_0 = m->m_15;
    pl->m_1c0 = pl->m_120;
    pl->m_f4->Func_10190a70(&r);
    pl->m_f4->SetCollide(pl->m_c & 8 ? 0 : 1);
    return 0x19;
}

struct s_GAM_cliRec { int _00; int m_id; int _08; int m_c; int _10[9]; int m_34; int _38[2]; };
extern unsigned int g_107bf210;
extern s_GAM_cliRec g_107bf218[];
inline s_GAM_cliRec *GNET_FindCli(int id)
{
    for (unsigned int i = 0; i < g_107bf210; i++)
        if (g_107bf218[i].m_id == id)
            return &g_107bf218[i];
    return 0;
}
class c_GAM_netA { public: void Send(int to, void *msg, unsigned int len, int flags); }; // 0x10149c80
extern c_GAM_netA g_107793b0;
class c_GAM_cb { public: void Call(int a); };       // 0x10112070
extern c_GAM_cb g_1071d050;
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
int GAM_CheckWeap(unsigned int cls, unsigned int slot, unsigned int id, unsigned int *out, int team); // 0x10150780
extern int g_107cfc4c;
extern s_GAM_msgId g_107bdc88;
extern s_GAM_msg10b g_107ad7e0;
struct s_GAM_evt { int m_0; int m_4; void *m_8; int _0c[18]; };

// STUB: GAME 0x10153720 frame 4 bytes larger, client index register
int GNET_SRV_Loadout(int from, s_GAM_msgLoad *m)
{
    unsigned int i, v, tmp;
    s_GAM_evt e;
    s_GAM_mpPl *pl = GNET_Find(from);
    if (!pl)
        return 0xe2;
    if (!(m->m_1 & 1)) {
        if (pl->m_2e5c) {
            HeapFree(g_1077774c, 0, pl->m_2e5c);
            pl->m_2e5c = 0;
        }
        if (pl->m_20 == 2)
            pl->m_20 = 3;
        else if (g_107cfc4c) {
            pl->m_20 = 3;
            g_107bdc88.m_0 = 0xd;
            g_107bdc88.m_1 = from;
            GAM_NetSend(2, &g_107bdc88, 5, 1, 0);
        }
        if (!pl->m_2d98)
            pl->m_2d98 = (s_GAM_loadout *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_loadout));
        pl->m_2d98->m_0 = m->m_6;
        pl->m_2d98->m_4 = 20;
        strcpy(pl->m_2d9c, m->m_e);
        for (i = 0; i < 20; i++) {
            v = m->m_4e[i];
            s_GAM_cliRec *c = GNET_FindCli(from);
            if (!c) {
                s_GAM_msgWp a;
                a.m_0 = 0x1e;
                a.m_1 = (char)m->m_a;
                a.m_2 = (char)i;
                a.m_3 = m->m_4e[i];
                a.m_4 = (char)v;
                g_107793b0.Send(from, &a, 5, 0);
                v = 0;
            } else if (m->m_4e[i] && !GAM_CheckWeap(m->m_a, i, v, &v, c->m_34 & 4)) {
                s_GAM_msgWp b;
                if (!(c->m_34 & 4) && GAM_CheckWeap(m->m_a, i, m->m_4e[i], &tmp, 1))
                    b.m_0 = 0x1f;
                else
                    b.m_0 = 0x14;
                b.m_1 = (char)m->m_a;
                b.m_2 = (char)i;
                b.m_3 = m->m_4e[i];
                b.m_4 = (char)v;
                g_107793b0.Send(from, &b, 5, 0);
            }
            pl->m_2d98->m_8[i] = v;
        }
        memcpy(pl->m_2ddc, m->m_62, 0x80);
        if (pl->m_2f6c != m->m_a) {
            pl->m_2f6c = m->m_a;
            g_107ad7e0.m_0 = 0x20;
            g_107ad7e0.m_1 = 1;
            g_107ad7e0.m_2 = from;
            g_107ad7e0.m_6 = m->m_a;
            GAM_NetSend(2, &g_107ad7e0, 10, 1, 0);
        }
    } else {
        if (pl->m_2d98) {
            HeapFree(g_1077774c, 0, pl->m_2d98);
            pl->m_2d98 = 0;
        }
        if (!pl->m_2e5c)
            pl->m_2e5c = (s_GAM_loadout *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_loadout));
        pl->m_2e5c->m_0 = m->m_6;
        pl->m_2e5c->m_4 = 20;
        strcpy(pl->m_2e60, m->m_e);
        for (i = 0; i < 20; i++)
            pl->m_2e5c->m_8[i] = m->m_4e[i];
        memcpy(pl->m_2ea0, m->m_62, 0x80);
    }
    e.m_0 = 0xc9;
    e.m_4 = from;
    e.m_8 = m;
    g_1071d050.Call((int)&e);
    return 0xe2;
}

union u_GAM_cmdArg { int i; char *s; };
struct s_GAM_cmd { int m_0; u_GAM_cmdArg m_4[11]; };
void GAM_ClientsCmd(s_GAM_cmd *c, int srv, int to); // 0x10144a40
void GAM_AdminListCmd(s_GAM_cmd *c, int srv, int to); // 0x10144b50
void GAM_VoiceCmd(s_GAM_cmd *c, int srv, int to);   // 0x10144c30
void GAM_MapListCmd(s_GAM_cmd *c, int srv, int to); // 0x10144e10
int GAM_CNS_Exec(s_GAM_cmd *cmd, int a);            // 0x10145830
struct s_GAM_mapRec { int _00[22]; int m_58; };
int GAM_FindMap(char *name, s_GAM_mapRec **out, int a); // 0x101023a0
class c_GAM_voting {
public:
    int Start(int kind, void *data, unsigned int len, int who); // 0x1013fa80
    int m_0;
};
extern c_GAM_voting g_1079ca30;
extern s_GAM_msg3 g_1079ca84;
extern s_GAM_msg4 g_1079e0a8;
// FUNCTION: GAME 0x10167aa0
int GNET_SRV_ConsoleCmd(int from, char *msg)
{
    unsigned int i;
    int pos;
    s_GAM_cmd cmd;
    unsigned int num = msg[1];
    unsigned char mask = msg[2];
    cmd.m_0 = *(int *)(msg + 3);
    pos = 7;
    for (i = 0; i < num; i++) {
        if (mask & (1 << i)) {
            unsigned char len = msg[pos];
            pos++;
            cmd.m_4[i].s = (char *)HeapAlloc(g_1077774c, 0, len + 1);
            memcpy(cmd.m_4[i].s, msg + pos, len);
            cmd.m_4[i].s[len] = 0;
            pos += len;
        } else {
            cmd.m_4[i].i = *(int *)(msg + pos);
            pos += 4;
        }
    }
    int admin = 0;
    for (i = 0; i < g_107bf210; i++) {
        if (g_107bf218[i].m_id == from && g_107bf218[i].m_c) {
            admin = 1;
            break;
        }
    }
    switch (cmd.m_0) {
    case 12:
        GAM_AdminListCmd(&cmd, 1, from);
        break;
    case 63:
        GAM_VoiceCmd(&cmd, 1, from);
        break;
    case 30:
        GAM_MapListCmd(&cmd, 1, from);
        break;
    case 57:
        GAM_ClientsCmd(&cmd, 1, from);
        break;
    case 23:
        if (admin)
            GAM_CNS_Exec(&cmd, from);
        else {
            int r;
            if (g_1079ca30.m_0 & 2)
                r = 2;
            else
                r = g_1079ca30.Start(2, 0, 0, from);
            g_1079ca84.m_0 = 0x57;
            g_1079ca84.m_1 = 0x1f;
            g_1079ca84.m_2 = (char)r;
            GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
        }
        break;
    case 44:
        if (admin)
            GAM_CNS_Exec(&cmd, from);
        else if (g_1079ca30.m_0 & 1) {
            g_1079ca84.m_0 = 0x57;
            g_1079ca84.m_1 = 0x1f;
            g_1079ca84.m_2 = 2;
            GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
        } else {
            s_GAM_mapRec *rec;
            int r = GAM_FindMap(cmd.m_4[0].s, &rec, 0);
            if (!r) {
                switch (cmd.m_4[1].i) {
                case 2:
                    r = 4;
                    break;
                case 1:
                    r = 2;
                    break;
                case 0:
                    r = 1;
                    break;
                }
                if (rec->m_58 & r) {
                    s_GAM_voteMap vm;
                    vm.m_0 = (char)cmd.m_4[1].i;
                    vm.m_1 = cmd.m_4[2].i;
                    strcpy(vm.m_5, cmd.m_4[0].s);
                    r = g_1079ca30.Start(3, &vm, strlen(vm.m_5) + 6, from);
                    g_1079ca84.m_0 = 0x57;
                    g_1079ca84.m_1 = 0x1f;
                    g_1079ca84.m_2 = (char)r;
                    GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
                } else {
                    g_1079ca84.m_0 = 0x57;
                    g_1079ca84.m_1 = 0x22;
                    g_1079ca84.m_2 = 2;
                    GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
                }
            } else {
                g_1079ca84.m_0 = 0x57;
                g_1079ca84.m_1 = 0x22;
                g_1079ca84.m_2 = 1;
                GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
            }
        }
        break;
    case 50:
        g_1079e0a8.m_0 = 0x67;
        g_1079e0a8.m_1 = (short)from;
        g_1079e0a8.m_3 = 0;
        GAM_NetSend(cmd.m_4[0].i, &g_1079e0a8, 4, 1, 0);
        break;
    default:
        if (admin)
            GAM_CNS_Exec(&cmd, from);
        else {
            g_1079ca84.m_0 = 0x57;
            g_1079ca84.m_1 = 0xe;
            g_1079ca84.m_2 = 0;
            GAM_NetSend(from, &g_1079ca84, 3, 1, 0);
        }
        break;
    }
    for (i = 0; i < num; i++)
        if ((mask & (1 << i)) && cmd.m_4[i].s)
            HeapFree(g_1077774c, 0, cmd.m_4[i].s);
    return pos;
}

struct s_GAM_itemRec { unsigned int m_0; int _04[6]; int m_1c; int _20[3]; };
class c_GAM_item {
public:
    s_GAM_itemRec *Get();                           // 0x100cb9e0
    int _00[11];
    int m_2c;
    short *m_30;
};
struct s_GAM_ammoMax { short m_max; short _02; };
extern s_GAM_ammoMax g_1082f95a[];
extern s_GAM_wpDef *g_10830024[0xa0];
extern c_GAM_item **g_106ad2a8;
extern int g_10777fc8;
int GAM_FindItem(c_Vector3 *p, c_Vector3 *d, unsigned int *idx); // 0x100cd760

// STUB: GAME 0x10178cf0 zero not kept in ebx, block order
void c_GAM_player::CheckPickup()
{
    unsigned int idx, i;
    c_Vector3 p, d;
    if (g_10777fc8) {
        GetDir(&d, 0, 0);
        p = ViewPos(1);
        d.x *= 2.5f;
        d.y *= 2.5f;
        d.z *= 2.5f;
        if (GAM_FindItem(&p, &d, &idx)) {
            m_6b8 = idx;
            c_GAM_item *it = g_106ad2a8[idx];
            if (it->Get()->m_0) {
                if (!it->Get()->m_1c) {
            s_GAM_wpDef *def = g_10830024[it->Get()->m_0];
            if (def->m_74 != 5) {
                if (def->m_74 != 11) {
                    if (def->m_74 == 7) {
                        for (i = 10; i < 20; i++)
                            if (!m_3f8[i])
                                break;
                    } else {
                        for (i = 0; i < 20; i++)
                            if (def->m_94[i] && !m_3f8[i])
                                break;
                    }
                    if (i >= 20) {
                        if (it->m_30) {
                            for (i = 0; i < 2; i++) {
                                if (it->m_30[i]) {
                                    short t = def->m_aa[i].m_ammo;
                                    if (t && m_454[t] < g_1082f95a[t].m_max) {
                                        m_6bc = 2;
                                        return;
                                    }
                                }
                            }
                        }
                        m_6bc = 3;
                        return;
                    }
                    if (Busy())
                        m_6bc = 3;
                    else
                        m_6bc = 1;
                    return;
                }
                if (!(it->m_2c == 8 && *(int *)it->m_30) && m_454[23] < g_1082f95a[23].m_max && (!Busy() || m_3f8[5]))
                    m_6bc = 1;
                else
                    m_6bc = 3;
                return;
            }
            if (!(it->m_2c == 8 && *(int *)it->m_30) && m_454[19] < g_1082f95a[19].m_max && (!Busy() || m_3f8[4]))
                m_6bc = 1;
            else
                m_6bc = 3;
            return;
                }
                int n = it->Get()->m_1c;
                if (m_454[it->Get()->m_1c] < g_1082f95a[n].m_max) {
                    m_6bc = 1;
                    return;
                }
            }
            m_6bc = 3;
            return;
        }
    }
    m_6bc = 0;
}

class c_GAM_mapView { public: void Toggle(int on); void Draw(float a); }; // 0x1011aec0
class c_GAM_mapPos { public: void Draw(float a); }; // 0x1011b0b0
extern c_GAM_mapView g_1071d7e8;
class c_GAM_smoothAng { public: void Update(float a, float dt); }; // 0x1011bb40
extern c_GAM_smoothAng g_10770ec8;
class c_GAM_sndQ { public: void Update(float dt); }; // 0x101ad960
extern c_GAM_sndQ g_10803618;
class c_GAM_PlScript { public: void TimeTick(float dt); }; // 0x101aab20
extern unsigned int g_1080d454;
extern c_GAM_PlScript *g_10802e18[];
extern float g_1080d474;
extern s_INP_UniControl g_10777bf4;
extern float g_1077929c;
extern int g_107776fc;
void GAM_101186e0(int v);                           // 0x101186e0
struct s_GAM_blink {
    float m_t;
    float m_period;
    int m_cnt;
    unsigned int m_a;
    unsigned int m_maxA;
    unsigned int m_b;
    unsigned int m_maxB;
    void Update(float dt)
    {
        m_t -= dt;
        while (m_t < 0.0f) {
            m_t += m_period;
            if (m_cnt) {
                if (m_a < m_maxA)
                    m_a++;
            } else if (m_b < m_maxB)
                m_b++;
            m_cnt++;
            if (m_cnt == 3)
                m_cnt = 0;
        }
    }
};
extern s_GAM_blink g_108029e8;

static __forceinline int IsWetArea(unsigned long id)
{
    s_COM_sarea *sa = COM_SAREA_Get(id);
    return sa->m_wet;
}

// FUNCTION: GAME 0x1018f050
void GAM_PL_TimeTick(float dt, int a)
{
    unsigned int i;
    g_1080d474 -= dt;
    COM_EXCP_SetProc(0, 0x1c520);
    g_1071d7e8.Toggle(0);
    COM_EXCP_SetProc(0, 0x1c521);
    if (g_1080d458 && g_1080d458->m_2d0->m_8 <= 0.0f)
        g_10777d28.Die(g_1080d458);
    COM_EXCP_SetProc(0, 0x1c522);
    g_108029e8.Update(dt);
    COM_EXCP_SetProc(0, 0x1c523);
    for (i = 0; i < g_1080d454; i++)
        g_10802e18[i]->TimeTick(dt);
    COM_EXCP_SetProc(0, 0x1c524);
    for (i = 0; i < g_1080c770; i++)
        g_1080c774[i]->Func_10181510(dt, a, 0, 0);
    COM_EXCP_SetProc(0, 0x1c525);
    if (!g_1080d458 && (float)INP_UC_GetStatusJustPressed(&g_10777bf4) == 1.0f)
        GAM_101186e0(0);
    COM_EXCP_SetProc(0, 0x1c526);
    if (g_1080d458) {
        if (g_1077929c > 0.0f) {
            g_1077929c -= dt;
            if (g_1077929c <= 0.0f && g_107776fc != 0x27)
                g_1080d458->m_cc |= 0x800;
        }
        g_10803618.Update(dt);
        if (g_1080d458->CurDef() && g_1080d458->CurDef()->m_74 == 6) {
            g_10770ec8.Update(g_1080d458->GetAngle(), dt);
            ((c_GAM_mapPos *)&g_1071d7e8)->Draw(dt);
        }
        PHS_SetWetArea(IsWetArea(g_1080d458->m_66c));
    } else
        PHS_SetWetArea(0);
    COM_EXCP_SetProc(0, 0x1c527);
}
