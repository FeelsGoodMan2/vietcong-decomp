// Multiplayer: replay interpolation, player model creation, statistics, info dialog, shutdown, loadout message.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_NSP;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) unsigned int NET_CloseConnection(void *c);
__declspec(dllimport) unsigned long NSP_Client_Close();
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) void BF_FileClose(void *f);

extern HANDLE g_1077774c;

struct s_GAM_repKey {
    float m_t;
    short m_4;
    unsigned short m_6;
    short m_8;
    unsigned short m_a;
    float m_c;
    float m_10;
};
class c_GNET_replayTrk {
public:
    void GetKey(s_GAM_repKey *out);                 // 0x1016a690
    int _00;
    float m_time;
    int _08[24];
    unsigned int m_68;
    unsigned int m_6c;
    s_GAM_repKey *m_70;
};

// FUNCTION: GAME 0x1016a690
void c_GNET_replayTrk::GetKey(s_GAM_repKey *out)
{
    while (m_68 + 1 < m_6c && m_time > m_70[m_68 + 1].m_t)
        m_68++;
    if (m_68 + 1 < m_6c) {
        s_GAM_repKey *a = &m_70[m_68];
        s_GAM_repKey *b = &m_70[m_68 + 1];
        if (a->m_4 == b->m_4 && a->m_8 == b->m_8) {
            float f = (m_time - a->m_t) / (b->m_t - a->m_t);
            float g = 1.0f - f;
            LG(3, "%d - %2.3f", m_68, f);
            out->m_8 = a->m_8;
            out->m_4 = a->m_4;
            out->m_10 = a->m_10 * g + b->m_10 * f;
            out->m_6 = (unsigned short)(a->m_6 * g + b->m_6 * f);
            out->m_a = (unsigned short)(a->m_a * g + b->m_a * f);
            out->m_c = a->m_c * g + b->m_c * f;
        } else
            *out = *a;
    } else
        *out = m_70[m_68];
}

class c_GAM_player {
public:
    void SetCollide(int on);                        // 0x1017eb90
    void Set_830(int v);                            // 0x1017bd00
    char *GetName();                                // 0x10181500
    int m_0;
    int _04;
    int m_8;
    unsigned int m_c;
};
class c_GAM_PLAY_group {
public:
    void AddPl(c_GAM_player *p);                    // 0x100c7660
    int _00[0x248];
};
struct s_GAM_side { int _00[3]; unsigned int m_num; c_GAM_PLAY_group *m_grp; int _14[2]; };
extern s_GAM_side g_106ae080[];
class c_GAM_PL_LIST {
public:
    void AddPlayer(c_GAM_player *p);                // 0x10191750
};
extern c_GAM_PL_LIST g_1080c770;
struct s_GAM_wpnCls { int _00[37]; char m_94[0x60]; };
extern s_GAM_wpnCls g_10797df0[2][40];
#pragma pack(push, 1)
struct s_GAM_blk9 { int m_0; int m_4; char m_8; };
struct s_GAM_plStats {
    int m_280;
    int m_284;
    unsigned char m_288;
    char _289[3];
    int m_28c;
    int m_290;
    c_Vector3 m_294;
    int m_2a0;
    int m_2a4;
    int m_2a8;
    int m_2ac;
    int _2b0;
    int m_2b4;
    int _2b8;
    unsigned char m_2bc;
    char _2bd;
    unsigned short m_2be;
    unsigned short m_2c0;
    unsigned short m_2c2;
    char m_2c4;
    char _2c5[9];
    s_GAM_blk9 m_2ce;
    char _2d7;
};
struct s_GAM_msgStats {
    char m_type;
    c_Vector3 m_pos;
    int m_id;
    int m_284;
    int m_280;
    int m_2a0;
    int m_2a4;
    int m_2a8;
    int m_2ac;
    int m_2b4;
    int m_2bc;
    int m_2be;
    int m_2c0;
    char m_2c4;
    int m_2c2;
    s_GAM_blk9 m_2ce;
    char m_288;
    int m_28c;
    int m_290;
};
struct s_GAM_msgLoad {
    char m_type;
    char m_has;
    int _02;
    int m_side;
    int m_cls;
    char m_e[0x40];
    char m_items[0x14];
    char m_62[0x40];
    char m_a2[0x40];
};
#pragma pack(pop)
class c_GAM_mpPl {
public:
    void LoadEquip();                               // 0x10157950
    void CreatePl();                                // 0x101577d0
    void Free();                                    // 0x101519d0
    int m_id;
    int _04[2];
    int m_c;
    int m_10;
    int _14[5];
    char m_name[0x60];              // +0x28
    char m_ini[0x40];               // +0x88
    int m_c8;
    int _cc[10];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[98];
    s_GAM_plStats m_st;             // +0x280
    int _2d8[0xa12];
    char m_2b20[0x40];
    int _2b60[0x103];
    int m_2f6c;
    int _2f70[0xdc];
    int m_32e0;
};
extern c_GAM_mpPl *g_107ae9c8[64];
extern c_GAM_mpPl *g_107c0fa0;
inline unsigned int GAM_Bit2(unsigned int v) { return (v / 4) & 1; }
struct s_GAM_plCreate {
    char m_ini[0x40];
    int m_40;
    c_GAM_mpPl *m_pl;
    char *m_name;
    int m_4c;
    int m_mode;
};
c_GAM_player *GAM_CreatePl(s_GAM_plCreate *c);      // 0x101908b0

// STUB: GAME 0x101577d0 extra and 0xff on the flag byte
void c_GAM_mpPl::CreatePl()
{
    s_GAM_plCreate c;
    switch (m_10) {
    case 1:
        c.m_mode = 1;
        break;
    case 2:
        c.m_mode = 3;
        break;
    case 3:
        c.m_mode = 2;
        break;
    case 4:
        c.m_mode = 4;
        break;
    }
    if (g_10797df0[1][m_2f6c].m_94[0]) {
        m_c8 = m_2f6c;
        strcpy(c.m_ini, g_10797df0[1][m_2f6c].m_94);
    } else {
        m_c8 = -1;
        strcpy(c.m_ini, m_ini);
    }
    c.m_40 = 0;
    c.m_pl = this;
    c.m_name = m_name;
    c.m_4c = GAM_Bit2(m_c & 0xff);
    m_ply = GAM_CreatePl(&c);
    if (m_c & 8)
        m_ply->SetCollide(0);
    else
        m_ply->SetCollide(1);
    LoadEquip();
    if (g_106ae080[m_ply->m_8].m_num > m_ply->m_c)
        g_106ae080[m_ply->m_8].m_grp[m_ply->m_c].AddPl(m_ply);
    g_1080c770.AddPlayer(m_ply);
    if (m_ply) {
        if (m_32e0)
            m_ply->Set_830(3);
        else
            m_ply->Set_830(0);
    }
}

extern s_GAM_msgStats g_107c0330;
void GAM_SendStatMsg(s_GAM_msgStats *m, int a);     // 0x101544b0

// FUNCTION: GAME 0x10155a60
void GAM_SendStats()
{
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_10 == 4 && g_107ae9c8[i]->m_2b20[i]) {
            g_107ae9c8[i]->m_2b20[i] = 0;
            c_GAM_mpPl *p = g_107ae9c8[i];
            g_107c0330.m_id = p->m_id;
            g_107c0330.m_pos = p->m_st.m_294;
            g_107c0330.m_284 = p->m_st.m_284;
            g_107c0330.m_280 = p->m_st.m_280;
            g_107c0330.m_2a0 = p->m_st.m_2a0;
            g_107c0330.m_2a4 = p->m_st.m_2a4;
            g_107c0330.m_2a8 = p->m_st.m_2a8;
            g_107c0330.m_2ac = p->m_st.m_2ac;
            g_107c0330.m_2b4 = p->m_st.m_2b4;
            g_107c0330.m_2bc = p->m_st.m_2bc;
            g_107c0330.m_2be = p->m_st.m_2be;
            g_107c0330.m_2c0 = p->m_st.m_2c0;
            g_107c0330.m_2c4 = p->m_st.m_2c4;
            g_107c0330.m_2c2 = p->m_st.m_2c2;
            g_107c0330.m_2ce = p->m_st.m_2ce;
            g_107c0330.m_288 = p->m_st.m_288;
            g_107c0330.m_28c = p->m_st.m_28c;
            g_107c0330.m_290 = p->m_st.m_290;
            GAM_SendStatMsg(&g_107c0330, 1);
        }
    }
}

struct s_GNET_client { int m_id; int m_con; int _08[18]; };
extern s_GNET_client g_107bde00[32];
extern unsigned int g_107bddf8;
extern unsigned int g_107bf204;
extern HWND g_1020da90;
inline c_GAM_mpPl *GAM_MpPlInl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// STUB: GAME 0x1014bf20 ebx/ebp swap
void GAM_SrvDlgUpdate()
{
    char buf[100];
    char inf[100];
    HWND dlg = g_1020da90;
    if (!dlg)
        return;
    HWND h = GetDlgItem(dlg, 0x407);
    SendMessage(h, 0x184, 0, 0);
    HWND h2 = GetDlgItem(dlg, 0x402);
    SendMessage(h2, 0x184, 0, 0);
    for (unsigned int i = 0; i < g_107bddf8; i++) {
        sprintf(buf, "client: %d [con:%d]", g_107bde00[i].m_id, g_107bde00[i].m_con);
        SendMessage(h2, 0x180, 0, (LPARAM)buf);
    }
    sprintf(buf, "clients: %d", g_107bddf8);
    SetDlgItemText(dlg, 0x401, buf);
    HWND h3 = GetDlgItem(g_1020da90, 0x408);
    SendMessage(h3, 0x184, 0, 0);
    if (g_107bf204 < g_107bddf8) {
        c_GAM_mpPl *p = GAM_MpPlInl(g_107bde00[g_107bf204].m_id);
        if (p && p->m_ply) {
            sprintf(inf, "Player info: %s    Mode: %d", p->m_ply->GetName(), p->m_ply->m_0);
            SendMessage(h3, 0x180, 0, (LPARAM)inf);
        }
    }
}

class c_GAM_download {
public:
    void Reset();                                   // 0x1016c090
    int _00[0x21];
};
struct s_GAM_slot220 {
    unsigned int m_num;
    c_GAM_download *m_4;
    c_GAM_download *m_8;
    int _0c[0x85];
};
extern s_GAM_slot220 g_107ad084[3];
inline void GAM_FreeSlots()
{
    for (unsigned int i = 0; i < 3; i++) {
        for (unsigned int k = 0; k < g_107ad084[i].m_num; k++)
            g_107ad084[i].m_4[k].Reset();
        g_107ad084[i].m_num = 0;
        if (g_107ad084[i].m_4) {
            HeapFree(g_1077774c, 0, g_107ad084[i].m_4);
            g_107ad084[i].m_4 = 0;
        }
        if (g_107ad084[i].m_8) {
            g_107ad084[i].m_8->Reset();
            g_107ad084[i].m_8 = 0;
        }
        if (g_107ad084[i].m_8) {
            HeapFree(g_1077774c, 0, g_107ad084[i].m_8);
            g_107ad084[i].m_8 = 0;
        }
    }
}
extern void *g_1020da84;
extern int g_107c0f40[0x1f];
void GAM_Trace(const char *s);                      // 0x10003180

// STUB: GAME 0x1014c560 slot loop base register offset by 4
void GAM_NetClose()
{
    unsigned int i;
    GAM_Trace("gnet2.1");
    GAM_Trace("gnet2.2");
    GAM_FreeSlots();
    GAM_Trace("gnet2.21");
    if (g_1020da84) {
        GAM_Trace("gnet2.3");
        COM_INFW_Create();
        GAM_Trace("gnet2.4");
        COM_INFW_SetText("Closing NSP client");
        NSP_Client_Close();
        GAM_Trace("gnet2.5");
        COM_INFW_SetText("Closing connection : client");
        NET_CloseConnection(g_1020da84);
        GAM_Trace("gnet2.6");
        COM_INFW_Release();
        g_1020da84 = 0;
        GAM_Trace("gnet2.7");
    }
    GAM_Trace("gnet2.8");
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            g_107ae9c8[i]->Free();
            g_107ae9c8[i] = 0;
        }
    }
    GAM_Trace("gnet2.9");
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
}

struct s_GAM_loadSet { int m_side; unsigned int m_num; int m_items[20]; };
struct s_GAM_model { char m_ini[0x104]; char m_104[0x104]; char m_208[0x104]; };
extern s_GAM_loadSet g_1020da94;
extern s_GAM_loadSet g_1020daec;
extern s_GAM_msgLoad g_107cfab0;
extern int g_1020da78;
s_GAM_model *GAM_10102370(int i);                   // 0x10102370
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
void GAM_SrvLoadout(int id, s_GAM_msgLoad *m);      // 0x10153720

// FUNCTION: GAME 0x10162310
void GAM_ApplyLoadout(int a)
{
    if (!a)
        g_1020da94 = g_1020daec;
    s_GAM_model *m = GAM_10102370(g_1020daec.m_side);
    c_GAM_mpPl *me = g_107c0fa0;
    memset(&g_107cfab0, 0, sizeof(g_107cfab0));
    g_107cfab0.m_type = 0x19;
    g_107cfab0.m_side = g_1020daec.m_side;
    g_107cfab0.m_cls = me->m_2f6c;
    g_107cfab0.m_has = 0;
    if (a)
        g_107cfab0.m_has = 1;
    strcpy(g_107cfab0.m_e, m->m_208);
    for (unsigned int i = 0; i < g_1020daec.m_num; i++)
        g_107cfab0.m_items[i] = (char)g_1020daec.m_items[i];
    if (m->m_ini[0]) {
        strcpy(g_107cfab0.m_62, m->m_ini);
        strcpy(g_107cfab0.m_a2, m->m_104);
    } else {
        g_107cfab0.m_62[0] = 0;
        g_107cfab0.m_a2[0] = 0;
    }
    if (!g_1020da78)
        GAM_CliSend(me->m_id, &g_107cfab0, sizeof(g_107cfab0), 1, 0);
    else
        GAM_SrvLoadout(me->m_id, &g_107cfab0);
}

struct s_GAM_ev2 { int m_0; int m_4; };
class c_GAM_cb {
public:
    void Call(s_GAM_ev2 *e);                        // 0x10112070
};
extern c_GAM_cb g_1071d050;
struct s_GAM_names { unsigned int m_num; char **m_4; int _08; unsigned int m_c; char **m_10; int _14[2]; };
int GAM_GetNames(s_GAM_names *n, int kind);         // 0x100edbd0
void GAM_FreeNames(s_GAM_names *n);                 // 0x100edae0
struct s_GAM_PL_stats {
    void Free();                                    // 0x10192120
};
struct s_GAM_plCfg { int _00[3]; char m_dir[0x20]; char m_bes[0x1e4]; s_GAM_PL_stats *m_210; int _214[3]; };
int GAM_LoadPlCfg(s_GAM_plCfg *c, char *name);      // 0x1018f980
class c_GAM_PlayerLoader {
public:
    void Load(char *bes);                           // 0x10191880
};
extern c_GAM_PlayerLoader g_10803b68;
class c_GAM_itemDef {
public:
    void Load(int a, int b);                        // 0x101c5860
};
extern c_GAM_itemDef *g_10830024[0xa0];
extern unsigned int g_1020db94[];
inline int GAM_WeapIdOk(const unsigned int &id) { return id < 0xa0; }

// FUNCTION: GAME 0x10162680
void GAM_PreloadPlayers()
{
    s_GAM_ev2 ev;
    s_GAM_names n;
    s_GAM_plCfg cfg;
    char path[0x104];
    unsigned int i;
    if (BF_FileExist("nopreload"))
        return;
    if (!GAM_GetNames(&n, 2))
        return;
    ev.m_0 = 11;
    g_1071d050.Call(&ev);
    for (i = 0; i < n.m_num; i++) {
        memset(&cfg, 0, sizeof(cfg));
        if (GAM_LoadPlCfg(&cfg, n.m_4[i])) {
            sprintf(path, "%s\\%s\\%s.bes", "G\\Characters", cfg.m_dir, cfg.m_bes);
            g_10803b68.Load(path);
        }
        cfg.m_210->Free();
    }
    for (i = 0; i < n.m_c; i++) {
        void *f = BF_FileOpen(n.m_10[i], 0);
        BF_FileClose(f);
    }
    GAM_FreeNames(&n);
    for (i = 0; g_1020db94[i]; i++)
        if (GAM_WeapIdOk(g_1020db94[i]) && g_10830024[g_1020db94[i]])
            g_10830024[g_1020db94[i]]->Load(1, 0);
    ev.m_0 = 12;
    g_1071d050.Call(&ev);
}
