// Editor node helpers, menu lists, radio and small network message handlers.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <logs.h>

struct s_GAM_mtx {
    float m[16];
};

class c_GAM_mtxObj {
public:
    void GetWorld(s_GAM_mtx *m);                    // 0x10032ee0

    unsigned char _00[0xc];
    s_GAM_mtx m_0c;
};

static inline void GAM_MtxPos(c_Vector3 *out, const s_GAM_mtx *m)
{
    c_Vector3 r;
    if (!m)
        memset(&r, 0, sizeof(r));
    else {
        float w = 1.0f / m->m[15];
        r.x = w * m->m[12];
        r.y = w * m->m[13];
        r.z = w * m->m[14];
    }
    *out = r;
}

struct s_GAM_lightVal {
    unsigned char _00[0x14];
    float m_14;
};

struct s_GAM_lightDat {
    unsigned int m_00;
    unsigned int m_04;
    unsigned char _08[0x20];
    s_GAM_lightVal *m_28;
};

struct s_GAM_ednod {
    int _00;
    c_GAM_mtxObj *m_04;
    char m_name[0x50];
    unsigned char m_58;
    unsigned char _59[0xf];
    unsigned int m_num;             // +0x68
    s_GAM_ednod **m_kids;           // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
    s_GAM_lightDat *m_80;           // +0x80
};

// FUNCTION: GAME 0x1008c620
void ED_UpdateLights(s_GAM_ednod *n, int rec)
{
    if (n->m_type == 1) {
        c_GAM_mtxObj *o = n->m_04;
        c_Vector3 pos;
        s_GAM_mtx tmp;
        o->GetWorld(&tmp);
        GAM_MtxPos(&pos, &o->m_0c);
        COM_SHM_InitPos(&pos);
        n->m_80->m_28->m_14 = COM_SHM_IsLightActive(0xff);
        n->m_80->m_04 &= ~0x400;
    }
    if (rec) {
        for (unsigned int i = 0; i < n->m_num; i++)
            if (!(n->m_kids[i]->m_58 & 8))
                ED_UpdateLights(n->m_kids[i], 1);
    }
}

extern char g_1021e8fc[];

// FUNCTION: GAME 0x1008c8c0
int CALLBACK ED_TwoIdDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        SetDlgItemTextA(h, 0x41c, g_1021e8fc);
        SetDlgItemTextA(h, 0x41d, g_1021e8fc);
        SetFocus(GetDlgItem(h, 0x41c));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK: {
            int v = 0;
            BOOL ok;
            int a = GetDlgItemInt(h, 0x41c, &ok, 0);
            if (ok)
                v = a;
            a = GetDlgItemInt(h, 0x41d, &ok, 0);
            if (ok)
                v += a << 16;
            EndDialog(h, v);
            break;
        }
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        }
        break;
    }
    return 0;
}

struct s_GAM_edEnt {
    int _00[2];
    s_GAM_ednod *m_08;
};

struct s_GAM_edSel {
    int m_00;
    int m_04;
};

class c_GAM_edList {
public:
    void Add(s_GAM_edSel *s);                       // 0x1004ac10
};
extern c_GAM_edList g_1022fc70;
extern s_GAM_edEnt **g_1022fc94;
extern unsigned int g_1022fc98;

static inline int ED_IndexOf(s_GAM_ednod *n)
{
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_08 == n)
            return i;
    return -1;
}

static inline int ED_IdFits(unsigned int id, unsigned int &v) { return !id || v == id; }

// FUNCTION: GAME 0x1008c990
void ED_SelectById(s_GAM_ednod *n, unsigned int id)
{
    if (n->m_type == 8 && ED_IdFits(id & 0xffff, n->m_80->m_00) && ED_IdFits(id >> 16, n->m_80->m_04)) {
        s_GAM_edSel s;
        s.m_00 = ED_IndexOf(n);
        s.m_04 = 0;
        g_1022fc70.Add(&s);
    }
    for (unsigned int i = 0; i < n->m_num; i++)
        ED_SelectById(n->m_kids[i], id);
}

struct s_GAM_rec28 {
    int m_00;
    int m_04;
    int m_08;
    char m_0c;
    char m_0d;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    char m_24;
};

#define RD(dst, type) \
    dst = *(type *)(data + *pos); \
    *pos += sizeof(type);

// FUNCTION: GAME 0x10082220
void GAM_ReadRec28(s_GAM_rec28 *r, char *data, unsigned int *pos)
{
    *pos += 8;
    RD(r->m_00, int)
    RD(r->m_04, int)
    RD(r->m_08, int)
    RD(r->m_0d, char)
    RD(r->m_0c, char)
    RD(r->m_10, int)
    RD(r->m_14, int)
    RD(r->m_18, int)
    RD(r->m_20, int)
    RD(r->m_1c, int)
    RD(r->m_24, char)
}

struct s_GAM_wpRec {
    unsigned char _00[0xc];
    unsigned int m_0c;
    unsigned char _10[8];
    short m_18;
    unsigned char _1a[6];
    short m_20[6];
    short m_2c[6];
};

// FUNCTION: GAME 0x10082140
short GAM_ReadWaypoint(char *data, unsigned int *pos, s_NOD *nod)
{
    *pos += 8;
    short id;
    RD(id, short)
    WAY_WP_Create(id, nod, 0);
    s_GAM_wpRec *w = (s_GAM_wpRec *)COM_WP_Get(id);
    RD(w->m_0c, int)
    w->m_0c |= 4;
    RD(w->m_18, unsigned char)
    short i;
    for (i = 0; i < w->m_18; i++) {
        RD(w->m_20[i], short)
        w->m_2c[i] = 10;
    }
    for (i = 0; i < w->m_18; i++) {
        if (w->m_20[i] >= 0x9c4) {
            COM_message("way to wrong waypoint removed from %s", (char *)nod + 8);
            w->m_18--;
            w->m_20[i] = w->m_20[w->m_18];
            i--;
        }
    }
    return id;
}

class c_GAM_radPl {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
};

struct s_GAM_radNod {
    int _00;
    c_GAM_mtxObj *m_04;
};

struct s_GAM_radRef {
    int _00;
    s_GAM_radNod *m_04;
};

class c_GAM_Radio {
public:
    int GetPos(c_Vector3 *out);                     // 0x100cdd00

    int m_00;
    c_GAM_radPl *m_04;
    s_GAM_radRef *m_08;
};

// FUNCTION: GAME 0x100cdd00
int c_GAM_Radio::GetPos(c_Vector3 *out)
{
    switch (m_00) {
    default:
        LG(1, "c_GAM_Radio::GetPos() failed");
        return 0;
    case 2: {
        c_GAM_mtxObj *o = m_08->m_04->m_04;
        s_GAM_mtx tmp;
        o->GetWorld(&tmp);
        GAM_MtxPos(out, &o->m_0c);
        return 1;
    }
    case 1:
        *out = *m_04->GetPos();
        out->z += 1.0f;
        return 1;
    }
}

struct s_GAM_qfCamp {
    unsigned int m_00;
    int m_04;
    int m_08;
    int _0c;
    int m_10;
    unsigned char _14[0x100];
};

struct s_GAM_qfCampOut {
    int m_00;
    int m_04;
    unsigned short *m_08;
    unsigned short *m_0c;
    int m_10;
};

// GLOBAL: GAME 0x10829510
unsigned int g_10829510;
// GLOBAL: GAME 0x10829514
s_GAM_qfCamp g_10829514[0x20];
extern unsigned int g_1082ba9c;

// FUNCTION: GAME 0x100d1ad0
int GAM_GetCampaigns(s_GAM_qfCampOut *out, unsigned int *max)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_10829510; i++) {
        if (g_10829514[i].m_00 <= g_1082ba9c) {
            if (out && n < *max) {
                out[n].m_00 = i;
                out[n].m_08 = WTXT_Get(g_10829514[i].m_04);
                out[n].m_0c = WTXT_Get(g_10829514[i].m_08);
                out[n].m_10 = g_10829514[i].m_10;
                out[n].m_04 = 0;
            }
            n++;
        }
    }
    if (*max < n) {
        *max = n;
        return 0;
    }
    *max = n;
    return 1;
}

struct s_GAM_qfMis {
    int m_00;
    unsigned int m_04;
    unsigned char _08[0x1dc];
};

struct s_GAM_qfGrp {
    int _00;
    unsigned int m_num;
    s_GAM_qfMis m_mis[10];
    unsigned char _12f0[0xd4];
};

struct s_GAM_qfMisOut {
    int m_00;
    int m_04;
    unsigned short *m_08;
};

// GLOBAL: GAME 0x10827220
s_GAM_qfGrp g_10827220[1];

// FUNCTION: GAME 0x100d1c60
int GAM_GetMissions(int g, s_GAM_qfMisOut *out, unsigned int *max)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_10827220[g].m_num; i++) {
        s_GAM_qfMis *e = &g_10827220[g].m_mis[i];
        if (e->m_04 <= g_1082ba9c) {
            if (out && n < *max) {
                out[n].m_00 = i;
                out[n].m_04 = 0;
                out[n].m_08 = WTXT_Get(e->m_00);
            }
            n++;
        }
    }
    if (n > *max) {
        *max = n;
        return 0;
    }
    *max = n;
    return 1;
}

struct s_GAM_bfFind {
    int m[4];
};

struct s_GAM_bfInfo {
    void *m_00;
    int _04[0x11];
};

int GAM_LoadProfile(int a, int b, int c, char *name); // 0x100d3be0

// FUNCTION: GAME 0x100d3dd0
int GAM_FindProfile(char *mask, int a)
{
    s_GAM_bfFind ff;
    s_GAM_bfInfo info;
    char *name = BF_FindFirstFile(mask, 0, (s_BF_FindFile *)&ff);
    while (name) {
        void *f = BF_FileOpen(name, 0, 0);
        if (f) {
            BF_GetFileInfo(f, (s_BF_BF *)&info);
            if (info.m_00 != f && BF_FileSize(f) == 0x8a) {
                BF_FileClose(f);
                return GAM_LoadProfile(a, 0, 0, name);
            }
            BF_FileClose(f);
        }
        name = BF_FindNextFile((s_BF_FindFile *)&ff);
    }
    return 1;
}

class c_GAM_dlgSub {
public:
    void Save(FILE *f, int a);                      // 0x100dba50

    int m[3];
};

class c_GAM_dlgRec {
public:
    void Save(FILE *f, int a);                      // 0x100db530

    int _00;
    unsigned int m_04;
    int _08;
    char **m_0c;
    int _10[2];
    int m_18[6];
    int m_30;
    int m_34;
    unsigned int m_38;
    c_GAM_dlgSub *m_3c;
};

// FUNCTION: GAME 0x100db530
void c_GAM_dlgRec::Save(FILE *f, int a)
{
    unsigned int i;
    unsigned int len;
    fwrite(&m_04, 1, 4, f);
    for (i = 0; i < m_04; i++) {
        len = strlen(m_0c[i]) + 1;
        fwrite(&len, 1, 4, f);
        fwrite(m_0c[i], 1, len, f);
    }
    fwrite(m_18, 1, 0x18, f);
    fwrite(&m_30, 1, 4, f);
    fwrite(&m_34, 1, 4, f);
    fwrite(&m_38, 1, 4, f);
    for (i = 0; i < m_38; i++)
        m_3c[i].Save(f, a);
}

struct s_GAM_srvCmd {
    int _00;
    int m_04;
    int m_08;
    int m_0c;
};

class c_GAM_srvHost {
public:
    int Kick(int id, int kind, int t);              // 0x10102ab0
};
extern int g_10777f6c;
extern c_GAM_srvHost *g_10777f80;
void GAM_10142990(int who, s_GAM_srvCmd *c, int a, int b); // 0x10142990
void GAM_10166440(int a, int b, int c, int d, int e); // 0x10166440

// FUNCTION: GAME 0x101453e0
void GAM_Srv_OnBan(s_GAM_srvCmd *c, int exec, int who)
{
    if (!exec) {
        GAM_10142990(who, c, 3, 1);
        return;
    }
    if (g_10777f6c) {
        if (who) {
            GAM_10166440(who, 0x1d, 0, 1, 0);
        }
        else {
            GAM_10166440(0, 0x1d, 0, 0, 1);
        }
        return;
    }
    int t;
    int kind;
    switch (c->m_08) {
    case 2:
        kind = 4;
        t = c->m_0c;
        break;
    case 1:
        kind = 2;
        t = c->m_0c;
        break;
    case 0:
        kind = 1;
        t = c->m_0c * 60;
        break;
    }
    if (g_10777f80->Kick(c->m_04, kind, t)) {
        if (who) {
            GAM_10166440(who, 0x19, 2, 1, 0);
        }
        else {
            int v = exec;
            GAM_10166440(0, 0x19, 2, 0, 1);
        }
    }
    else {
        GAM_10166440(2, 0x19, 0, 1, 1);
    }
}

int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

struct s_GAM_vote {
    int m_00;
    int m_04;
    unsigned char m_08;
    int m_0c;
    int m_10;
};

struct s_GAM_msg3 {
    unsigned char m[3];
};
extern s_GAM_msg3 g_1079ca84;
extern int g_107c0f58;

class c_GAM_voteCl {
public:
    void OnEvent(int ev);                           // 0x1016d590

    int _00[3];
    s_GAM_vote *m_0c;
};

// FUNCTION: GAME 0x1016d590
void c_GAM_voteCl::OnEvent(int ev)
{
    s_GAM_vote *v = m_0c;
    if (!v)
        return;
    switch (ev) {
    case 2:
        if (v->m_04 == 1) {
            v->m_04 = 2;
            g_1079ca84.m[0] = 0x81;
            g_1079ca84.m[1] = 3;
            g_1079ca84.m[2] = v->m_08;
            GAM_1014b800(v->m_0c, &g_1079ca84, 3, 1, 0);
            if (v->m_00) {
                g_1079ca84.m[0] = 0x80;
                g_1079ca84.m[1] = 3;
                g_1079ca84.m[2] = v->m_08;
                GAM_1014b800(v->m_0c, &g_1079ca84, 3, 1, 0);
            }
            v->m_10 = 5;
            g_107c0f58 = 0x63;
        }
        break;
    case 1:
        switch (v->m_04) {
        case 1:
            v->m_04 = 0;
            break;
        case 0:
            v->m_04 = 1;
            break;
        }
        break;
    }
}

struct s_GAM_ping {
    int m_00;
    int m_04;
};

int GAM_GetTime();                                  // 0x10023a30

class c_GAM_pinger {
public:
    int OnMsg(unsigned char *p);                    // 0x1016e040
    void AddSample(int t, int dt, int b);           // 0x1016e520

    int m_00;
    void *m_04;
    void *m_08;
    unsigned char _0c[0x1c];
    s_GAM_ping m_28[0x83];
    int m_440;
    unsigned char _444[0x58];
    int m_49c;
};

// FUNCTION: GAME 0x1016e040
int c_GAM_pinger::OnMsg(unsigned char *p)
{
    switch (*p) {
    case 0x70:
        if (p[1])
            m_49c |= 2;
        else
            m_49c &= ~2;
        if (!m_49c)
            m_440 = 0;
        return 2;
    case 0x6f: {
        int t = GAM_GetTime();
        if (!m_49c) {
            s_GAM_ping *q = &m_28[p[1]];
            AddSample(t, t - q->m_00, q->m_04);
        }
        return 2;
    }
    case 0x6e: {
        unsigned char b[2];
        b[0] = 0x6f;
        b[1] = p[1];
        if (m_00)
            NET_SendMessage(m_04, m_08, 0, b, 2);
        else
            NET_SendMessageToServer(m_04, m_08, 0, b, 2);
        return 2;
    }
    }
    return 0;
}

#pragma pack(push, 1)
struct s_GAM_p3i {
    float x, y, z;
};

struct s_GAM_msgEff {
    unsigned char m_type;
    s_GAM_p3i m_pos;
    int m_0d;
    int m_11;
    int m_15;
};
#pragma pack(pop)
extern s_GAM_msgEff g_1079ca90;

struct s_GAM_cli {
    int m_00;
    unsigned char _04[0xc];
    int m_10;
};
extern s_GAM_cli *g_107ae9c8[64];
void GAM_101ce9c0(float *pos, int id, float a, float b, int c, int d); // 0x101ce9c0

// FUNCTION: GAME 0x10161d70
int GNET_SRV_OnExplosion(s_GAM_msgEff *m)
{
    switch (m->m_0d) {
    case 3:
        GAM_101ce9c0(&m->m_pos.x, 0xc6, 10.0f, 1000.0f, m->m_11, m->m_15);
        break;
    case 2:
        GAM_101ce9c0(&m->m_pos.x, 0xc7, 6.0f, 200.0f, m->m_11, m->m_15);
        break;
    case 1:
        GAM_101ce9c0(&m->m_pos.x, 0xc7, 7.0f, 150.0f, m->m_11, m->m_15);
        break;
    }
    g_1079ca90.m_type = 0x47;
    g_1079ca90.m_pos = m->m_pos;
    g_1079ca90.m_0d = m->m_0d;
    g_1079ca90.m_11 = m->m_11;
    g_1079ca90.m_15 = m->m_15;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_10 == 4)
            GAM_1014b800(g_107ae9c8[i]->m_00, &g_1079ca90, 0x19, 1, 0);
    return 0x19;
}
