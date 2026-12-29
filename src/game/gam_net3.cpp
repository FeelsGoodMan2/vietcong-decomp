// Multiplayer: position messages, vote kick timers, console log, loadout tables, player dump, bandwidth estimate.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <logs.h>

struct s_GAM_v3f {
    float x, y, z;
};

struct s_GAM_mat {
    float m[4][4];
    s_GAM_v3f Pos()
    {
        if (!this) {
            s_GAM_v3f z;
            z.x = 0;
            z.y = 0;
            z.z = 0;
            return z;
        }
        s_GAM_v3f r;
        float w = 1.0f / m[3][3];
        r.x = m[3][0] * w;
        r.y = m[3][1] * w;
        r.z = m[3][2] * w;
        return r;
    }
};

struct s_GAM_camSet {
    unsigned char _00[0x14];
    float m_14;
    float Yaw() { return m_14; }
};

class c_GAM_netCam {
public:
    void GetMatrix(s_GAM_mat *m);                   // 0x10032ee0

    int _00[3];
    s_GAM_mat m_mat;                // +0x0c
    unsigned char _4c[0x10];
    s_GAM_camSet *m_5c;
};

struct s_GAM_bodyRef {
    int _00[4];
    int m_10;
};

struct s_GAM_netBody {
    int m_00;
    unsigned char _04[0x2cc];
    s_GAM_bodyRef *m_2d0;
};

struct s_GAM_blk28 {
    int m[0x28];
};

struct s_GAM_netP {
    int m_id;
    int _04[2];
    unsigned char m_0c;
    unsigned char _0d[3];
    unsigned int m_state;           // +0x10
    int _14[3];
    unsigned int m_20;
    c_GAM_netCam *m_cam;            // +0x24
    unsigned char _28[0xcc];
    s_GAM_netBody *m_body;          // +0xf4
    unsigned char _f8[0x20];
    int m_118;
    int m_11c;
    s_GAM_blk28 m_120;
    s_GAM_blk28 m_1c0;
    unsigned char _260[0x2d0c];
    int m_2f6c;
};

extern s_GAM_netP *g_107ae9c8[64];

#pragma pack(push, 1)
struct s_GAM_msgPos {
    unsigned char m_type;
    s_GAM_v3f m_pos;
    float m_yaw;
    void SetYaw(float v) { m_yaw = v; }
    int m_who;
    int m_x;
};
struct s_GAM_msgKick {
    unsigned char m_type;
    unsigned short m_id;
};
#pragma pack(pop)

void SC_Item_Create2(int id, s_GAM_msgPos *m);          // 0x10151ee0

static __forceinline s_GAM_v3f GAM_MatPos(s_GAM_mat *m)
{
    s_GAM_v3f r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float w = 1.0f / m->m[3][3];
    r.x = m->m[3][0] * w;
    r.y = m->m[3][1] * w;
    r.z = m->m[3][2] * w;
    return r;
}

// FUNCTION: GAME 0x10165230
void SC_MP_RecoverAllAiPlayers()
{
    s_GAM_msgPos m;
    s_GAM_mat t;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_20 >= 3 && g_107ae9c8[i]->m_state == 2) {
            m.m_type = 11;
            c_GAM_netCam *c = g_107ae9c8[i]->m_cam;
            c->GetMatrix(&t);
            m.m_pos = GAM_MatPos(&c->m_mat);
            m.SetYaw(g_107ae9c8[i]->m_cam->m_5c->Yaw());
            m.m_who = g_107ae9c8[i]->m_body->m_2d0->m_10;
            m.m_x = 0;
            SC_Item_Create2(g_107ae9c8[i]->m_id, &m);
        }
}

// STUB: GAME 0x10165310 position vector kept in registers across the null branch
int SC_MP_RecoverAiPlayer(s_GAM_netP *p, s_GAM_v3f *pos, float yaw)
{
    s_GAM_msgPos m;
    s_GAM_mat t;
    if (p->m_20 < 3 || p->m_state != 2)
        return 0;
    m.m_type = 11;
    if (pos) {
        m.m_pos = *pos;
        m.m_yaw = yaw;
    } else {
        c_GAM_netCam *c = p->m_cam;
        if (!c)
            return 0;
        c->GetMatrix(&t);
        m.m_pos = c->m_mat.Pos();
        m.SetYaw(p->m_cam->m_5c->Yaw());
    }
    m.m_who = p->m_body->m_2d0->m_10;
    m.m_x = 0;
    SC_Item_Create2(p->m_id, &m);
    return 1;
}

struct s_GAM_kickRec {
    int m_id;
    int m_done;
    float m_time;
    int _0c[13];
};

class c_GAM_kicks {
public:
    void Remove(unsigned int i)
    {
        m_num--;
        for (; i < m_num; i++)
            m_recs[i] = m_recs[i + 1];
    }

    unsigned int m_num;
    int _04;
    s_GAM_kickRec m_recs[64];
};
extern c_GAM_kicks g_107bf210;
extern unsigned int g_1079e0e8;
extern unsigned int g_107bddf0;
void GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0

// FUNCTION: GAME 0x10164600
void GAM_KickTick(float dt)
{
    for (unsigned int i = 0; i < g_107bf210.m_num; i++)
        if (!g_107bf210.m_recs[i].m_done) {
            g_107bf210.m_recs[i].m_time -= dt;
            if (g_107bf210.m_recs[i].m_time < 0.0f) {
                g_107bf210.m_num--;
                for (unsigned int j = i; j < g_107bf210.m_num; j++)
                    g_107bf210.m_recs[j] = g_107bf210.m_recs[j + 1];
                unsigned int max = g_1079e0e8 < g_107bddf0 ? g_1079e0e8 : g_107bddf0;
                unsigned int n = max < g_107bf210.m_num ? max : g_107bf210.m_num;
                GAM_SrvUpdate(0, 0, 0, 1, n && n != max - 1);
                i--;
            }
        }
}

// GLOBAL: GAME 0x107cfc5c
char g_107cfc5c[200064];

// FUNCTION: GAME 0x10165480
void GAM_ConLog(char *text)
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

extern int g_1020da78[];
// GLOBAL: GAME 0x107aedbd
s_GAM_msgKick g_107aedbd;
extern s_GAM_netP *g_107c0fa0;
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_IsLocal(int id);                            // 0x10142950
void GAM_StartVote(int id, int a, int b);           // 0x101437d0

class c_GAM_votes {
public:
    void Start(int kind, void *data, int len, int a); // 0x1013fa80
};
extern c_GAM_votes g_1079ca30;

static inline s_GAM_netP *GAM_FindP(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// FUNCTION: GAME 0x10165c20
void GAM_VoteKick(int who)
{
    if (!g_1020da78[0]) {
        g_107aedbd.m_type = 0x48;
        g_107aedbd.m_id = who;
        GAM_CliSend(g_107c0fa0->m_id, &g_107aedbd, 3, 1, 0);
        return;
    }
    int id = who;
    if (g_107c0fa0 && g_107c0fa0->m_id == id)
        return;
    if (GAM_IsLocal(id))
        return;
    s_GAM_netP *p = GAM_FindP(id);
    if (!p)
        return;
    if (p->m_state > 0 && p->m_state <= 2)
        return;
    if (GAM_IsLocal(0))
        GAM_StartVote(id, 1, 0);
    else
        g_1079ca30.Start(1, &id, 4, 0);
}

class c_GAM_loadout {
public:
    int GetItem(int i);                             // 0x1014aec0
    int GetMain(int i);                             // 0x1014af30

    unsigned char _00[0xf4];
};
struct s_GAM_itemDef {
    unsigned char _00[0x74];
    int m_kind;
};
struct s_GAM_loadSet {
    int m_side;
    int m_prev;
    int m_items[20];
};
extern int g_1020da98;
// GLOBAL: GAME 0x1020daec
extern s_GAM_loadSet g_1020daec;
extern c_GAM_loadout g_1079a410[];
extern s_GAM_itemDef *g_10830024[];
extern int g_107ad074;
void GAM_ApplyLoadout(int a);                       // 0x10162310

// FUNCTION: GAME 0x10165cf0
void GAM_SetLoadout(int a, int side, int set)
{
    g_1020daec.m_side = side;
    g_1020daec.m_prev = g_1020da98;
    g_1020da98 = 20;
    for (unsigned int i = 0; i < 20; i++) {
        int v = g_1079a410[set].GetItem(i);
        g_1020daec.m_items[i] = v;
        if (v && g_10830024[v] && g_10830024[v]->m_kind == 10 && !g_107ad074)
            g_1020daec.m_items[i] = 0;
    }
    g_1020daec.m_items[2] = g_1079a410[set].GetMain(0);
    if (g_107c0fa0)
        g_107c0fa0->m_2f6c = set;
    GAM_ApplyLoadout(0);
}

struct s_GAM_dumpPl {
    int m_id;
    int m_body;
    int m_118;
    int m_11c;
    s_GAM_blk28 m_a;
    s_GAM_blk28 m_b;
};

class c_GAM_dump {
public:
    void Players(FILE *f);                          // 0x1016add0
};

// FUNCTION: GAME 0x1016add0
void c_GAM_dump::Players(FILE *f)
{
    s_GAM_dumpPl d;
    unsigned int i;
    int n = 0;
    for (i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_body && g_107ae9c8[i]->m_id && !(g_107ae9c8[i]->m_0c & 0x20))
            n++;
    fwrite(&n, 1, 4, f);
    for (i = 0; i < 64; i++) {
        s_GAM_netP *p = g_107ae9c8[i];
        if (p && p->m_body && p->m_id && !(p->m_0c & 0x20)) {
            d.m_id = p->m_id;
            if (p->m_body)
                d.m_body = p->m_body->m_00;
            else
                d.m_body = 0;
            d.m_a = p->m_120;
            d.m_b = p->m_1c0;
            d.m_118 = p->m_118;
            d.m_11c = p->m_11c;
            fwrite(&d, 1, sizeof(d), f);
        }
    }
}

struct s_GAM_pktRec {
    unsigned int m_time;
    int _04;
    unsigned int m_size;
};

class c_GAM_netStat {
public:
    int Estimate(unsigned int now, int down);       // 0x1016e430

    unsigned char _00[0x42c];
    s_GAM_pktRec *m_recs;
    int _430;
    unsigned int m_num;
    unsigned char _438[0x34];
    unsigned int m_46c;
    unsigned char _470[0x14];
    unsigned int m_hist[4];         // +0x484
    unsigned int m_avg;             // +0x494
};

// FUNCTION: GAME 0x1016e430
int c_GAM_netStat::Estimate(unsigned int now, int down)
{
    unsigned int sum = 0;
    unsigned int cnt = 0;
    if (m_num < 2)
        return 0;
    unsigned int i;
    i = m_num - 1;
    while (i) {
        if (now - m_recs[i - 1].m_time > 1200)
            break;
        i--;
        sum += m_recs[i].m_size;
        cnt++;
    }
    if (!cnt || !sum)
        return 0;
    unsigned int rate = sum * 1000 / (now - m_recs[i].m_time);
    if (!(down & (rate < m_avg)) && !(!down & (m_avg < rate)))
        return 0;
    unsigned int s = rate;
    for (int k = 0; k < 3; k++) {
        s += m_hist[k];
        m_hist[k] = m_hist[k + 1];
    }
    s >>= 2;
    unsigned int *h = &m_hist[3];
    *h = rate;
    m_avg = s;
    m_46c = s;
    return 1;
}

struct s_GAM_order {
    unsigned char _00[0x238];
    int m_238;
    unsigned char _23c[0x40];
    int m_27c;
    unsigned char _280[0xa8];
    int m_328;
    unsigned char _32c[0x998];
    int m_cc4;
    int Wake();                                     // 0x101a37d0
    void Follow()
    {
        m_cc4 = 0;
        if (m_328)
            Wake();
        m_cc4 = 0;
    }
};
struct s_GAM_orderPl {
    int _00[2];
    int m_side;
    unsigned char _0c[0x66c];
    s_GAM_order *m_678;
};
struct s_GAM_camProp {
    unsigned char _00[0x3c];
    int m_3c;
};
void GAM_GetGroup(s_GAM_orderPl **out, unsigned int *count); // 0x100ce4c0
float GAM_SpeechTime(s_GAM_orderPl *b);             // 0x10118e30
extern s_GAM_orderPl *g_1080d458;

// FUNCTION: GAME 0x101a2930
void GAM_OrderFollow()
{
    unsigned int n = 6;
    s_GAM_orderPl *pl[6];
    GAM_GetGroup(pl, &n);
    if (GAM_SpeechTime(g_1080d458) < 0.1f && !((s_GAM_camProp *)REN_Get_REN_camera())->m_3c) {
        s_GAM_orderPl *g = g_1080d458;
        unsigned long id = g->m_side ? 0x28f6 : 0x2aa1;
        SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(g, 6, 0), 6, (unsigned long)g, 0x80007000, 0, 0);
    }
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_order *b = pl[i]->m_678;
        if (b->m_27c == 1) {
            int *cc = &b->m_cc4;
            *cc = 0;
            if (b->m_328)
                b->Wake();
            *cc = 0;
            b->m_238 = 0;
        }
    }
}
