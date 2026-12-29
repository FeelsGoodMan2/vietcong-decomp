// Multiplayer: quick commands, equipment list, kick list drawing, voting start, chat lines, join menu input.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

struct s_BF_FindFile;
struct INP_Mouse { int _00[0x2e]; int m_b8; };
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void *INI_read_file(const char *file, char *sec, const char *key, char *def, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void BF_FindFileStop(s_BF_FindFile *f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_CutSpacesOnBegining(char *s);
__declspec(dllimport) void COM_TXT_CutSpacesAtEnd(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void CNS_AddTxtSysTime(char *txt);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *txt);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long buf);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);
__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);

struct s_GAM_animVar { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_animSet { int _00; s_GAM_animVar **m_4; };
class c_GAM_player {
public:
    int GetAnimStyle(int from);                     // 0x1018ddb0
    void SetHandVariation(unsigned int hand, int var, float f); // 0x1017e8e0
    void PlayHand(int anim, int b);                 // 0x1017f6b0
    int _00[0x2b6];
    int m_ad8;
};
struct s_GAM_mpPl {
    int m_id;
    int _04[3];
    unsigned int m_10;
    int m_team;                     // +0x14
    int m_18;
    int _1c;
    unsigned int m_20;
    int _24;
    char m_name[0x20];              // +0x28
    unsigned short m_nameW[0x56];   // +0x48
    c_GAM_player *m_ply;            // +0xf4
};
struct s_GAM_quick { int m_text; int m_say; int m_anim; int m_var; int _10; };
class c_GAM_threatList {
public:
    void Add(s_GAM_mpPl *ent, int type, float t, float v); // 0x101271a0
};
class c_GAM_drvR {
public:
    virtual void V0();
    virtual void V1();
    virtual int GetY();               // +0x08
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();            // +0x60
};
extern s_GAM_quick g_107969dc[2][7][7];
extern c_GAM_threatList g_107620f8;
extern unsigned char g_107c0f44;
extern s_GAM_animSet *g_10804014[][1005];
extern HANDLE g_1077774c;
extern s_GAM_mpPl *g_107ae9c8[64];
extern int *g_107c0fa0;
extern int g_107c0f4c;
extern int g_1020da78;
extern c_GAM_drvR *g_1077748c;
extern int g_10777328;

s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590
void GAM_AiSay(c_GAM_player *p, int a, int b, int c, int what); // 0x101c1fa0
void GAM_AddMsgW(unsigned short *s, unsigned short *who, int col, int b, int c, int d, float t, int e, unsigned int f); // 0x10118ee0
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
int GAM_PlaySound5(unsigned long id);               // 0x101263f0
unsigned int GAM_MP_CountRefs(int v);               // 0x10163370
void GAM_UpdateCursor();                            // 0x1011aa40
int GAM_MenuHit(float x, float y, void *m);         // 0x10120130

// FUNCTION: GAME 0x1013eab0
void GAM_QuickCmd(int id, int a, int b, int quiet)
{
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (!p)
        return;
    int say = g_107969dc[p->m_team][a][b].m_say;
    if (say && p->m_ply)
        GAM_AiSay(p->m_ply, 0, 0, 0, say);
    if (quiet)
        return;
    g_107620f8.Add(p, 1, 6.0f, 2.0f);
    switch (a) {
    case 1:
        switch (b) {
        case 4:
        case 6:
            g_107620f8.Add(p, 3, 30.0f, 3.0f);
            break;
        case 2:
            g_107620f8.Add(p, 2, 30.0f, 3.0f);
            break;
        }
        break;
    }
    if (!(g_107c0f44 & 0x20))
        GAM_AddMsgW(WTXT_Get(g_107969dc[p->m_team][a][b].m_text), p->m_nameW, -1, 0, 0, 0, 8.0f, 0, 0xffcccccc);
    int anim = g_107969dc[p->m_team][a][b].m_anim;
    if (anim && p->m_ply) {
        p->m_ply->PlayHand(anim, 0);
        int m = p->m_ply->m_ad8;
        if (m) {
            int s = p->m_ply->GetAnimStyle(-1);
            while (!g_10804014[s][m]) {
                s = p->m_ply->GetAnimStyle(s);
                if (!s)
                    break;
            }
            s_GAM_animSet *t = g_10804014[s][m];
            if (t) {
                s_GAM_animVar *q = *t->m_4;
                p->m_ply->SetHandVariation(0, g_107969dc[p->m_team][a][b].m_var, (q->m_c - 1) / q->m_8);
            }
        }
    }
}

struct s_GAM_eqpFile { char *m_bes; char *m_eqp; };

// FUNCTION: GAME 0x1013ece0
int GAM_FindEquip(int team, char *ini, char *cls, s_GAM_eqpFile *out, unsigned int *num, int noX)
{
    char path[0x100];
    char bes[0x100];
    char name[0x100];
    int ff[4];
    unsigned int n;
    char *dirs[2] = { "us", "vc" };
    if (!cls || !ini || !*cls)
        return 0;
    char *r = (char *)INI_read_file(ini, "PL_MODEL", "ss", (char *)&n, 0);
    if (n > 0)
        strcpy(name, r);
    INI_release(r);
    char *dir = dirs[team];
    sprintf(path, "g\\equipment\\%s\\eqp\\%s\\%s\\*.eqp", dir, name, cls);
    char *f = BF_FindFirstFile(path, 0, (s_BF_FindFile *)ff);
    unsigned int i = 0;
    while (f) {
        strcpy(name, f);
        COM_TXT_leave_filename(name);
        COM_TXT_CutFilenameExtension(name);
        unsigned int l = strlen(name);
        if (l > 2 && name[l - 2] == '_') {
            if ((name[l - 1] == 'x' || name[l - 1] == 'X') && noX)
                name[0] = 0;
            name[l - 2] = 0;
        }
        if (name[0]) {
            sprintf(bes, "g\\equipment\\%s\\bes\\%s.bes", dir, name);
            if (BF_FileExist(bes)) {
                out[i].m_bes = (char *)HeapAlloc(g_1077774c, 0, strlen(bes) + 1);
                out[i].m_eqp = (char *)HeapAlloc(g_1077774c, 0, strlen(f) + 1);
                strcpy(out[i].m_bes, bes);
                strcpy(out[i].m_eqp, f);
                i++;
                if (i == *num) {
                    BF_FindFileStop((s_BF_FindFile *)ff);
                    return 1;
                }
            }
        }
        f = BF_FindNextFile((s_BF_FindFile *)ff);
    }
    *num = i;
    return i > 0;
}

struct s_GAM_listCol { int m_x; int m_4; int m_8; unsigned int m_col; int _10; };
struct s_GAM_listEnt { char *m_name; int _04; int m_col; int _0c[5]; int m_20; unsigned int m_color; int m_id; int _2c; };
struct s_GAM_list {
    int m_flags;
    int _04;
    unsigned int m_num;
    s_GAM_listEnt *m_ent;
    int m_cols;
    s_GAM_listCol *m_col;
    int _18;
    int m_1c;
    int _20[5];
    unsigned int m_34;
    unsigned int m_38;
    unsigned int m_3c;
    unsigned int m_40;
};
void GAM_ListDraw(s_GAM_list *l);                   // 0x10124de0
extern int g_1075cde4;
extern int g_1075cde8;
extern int g_1075cdec;
extern int g_1075cdf0[4];

class c_GAM_kickDlg {
public:
    void Draw();                                    // 0x1013f150
    int m_open;
    int m_id;
    unsigned int m_sel;
    s_GAM_listEnt m_ent[64];
    s_GAM_list m_list;              // +0xc0c
};

// FUNCTION: GAME 0x1013f150
void c_GAM_kickDlg::Draw()
{
    s_GAM_list l;
    s_GAM_listCol c[2];
    if (!m_open)
        return;
    if (!g_107c0f4c && (!g_107c0fa0 || !*g_107c0fa0))
        return;
    memset(&l, 0, sizeof(l));
    memset(m_ent, 0, sizeof(m_ent));
    l.m_flags = (g_1020da78 ? 0x12 : 0) + 0x401;
    l.m_34 = 0xffbda86e;
    unsigned int n = 0;
    for (unsigned int i = 0; i < 64; i++) {
        s_GAM_mpPl *p = g_107ae9c8[i];
        if (!p || p->m_18 || p->m_10 == 1)
            continue;
        switch (p->m_team) {
        case 1:
            if (g_1075cdec)
                continue;
            break;
        case 0:
            if (g_1075cde8)
                continue;
            break;
        }
        if (p->m_20 < 2 || p->m_20 > 6)
            continue;
        m_ent[n].m_name = p->m_name;
        m_ent[n].m_id = g_107ae9c8[i]->m_id;
        m_ent[n].m_col = g_107ae9c8[i]->m_team;
        m_ent[n].m_20 = -1;
        if (m_ent[n].m_id == m_id)
            m_ent[n].m_color = 0xaaff0000;
        else if (n == m_sel)
            m_ent[n].m_color = 0x88bda86e;
        n++;
    }
    if (!n) {
        m_open = 0;
        return;
    }
    if (g_1075cde4) {
        l.m_cols = 2;
        l.m_col = c;
        for (unsigned int k = 0; k < 2; k++) {
            c[k].m_x = g_1075cdf0[k];
            c[k].m_col = g_1075cdf0[k + 2];
            c[k].m_8 = 0;
            c[k].m_4 = 0;
        }
        l.m_1c = 0;
    } else {
        l.m_cols = 1;
        l.m_col = c;
        c[0].m_col = 0x55bda86e;
        c[0].m_x = 0;
        l.m_1c = 0;
        for (unsigned int k = 0; k < n; k++)
            m_ent[k].m_col = 0;
    }
    l.m_ent = m_ent;
    l.m_38 = 0x30000000;
    l.m_num = n;
    if (m_sel == m_list.m_num)
        l.m_3c = 0x88bda86e;
    else if (m_sel == m_list.m_num + 1)
        l.m_40 = 0x88bda86e;
    m_list = l;
    GAM_ListDraw(&l);
}

#pragma pack(push, 1)
struct s_GAM_msgVote { char m_type; char m_yes; int m_kind; int m_arg; };
struct s_GAM_msgVoteSt { char m_type; char m_1; char m_kind; int m_who; char m_num; char m_len; char m_data[0xf7]; };
#pragma pack(pop)
class c_GAM_voting {
public:
    int Answer(char *txt);                          // 0x1013f950
    int Start(int kind, void *data, unsigned int len, int who); // 0x1013fa80
    int _00;
    int m_4;
    int m_8;
    int *m_c;
    unsigned int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    float m_2c;
};

// FUNCTION: GAME 0x1013f950
int c_GAM_voting::Answer(char *txt)
{
    char buf[0x400];
    s_GAM_msgVote m;
    int v;
    if (m_4 && !m_18) {
        strcpy(buf, txt);
        COM_TXT_CutSpacesOnBegining(buf);
        COM_TXT_CutSpacesAtEnd(buf);
        COM_TXT_ConvertToSmallCaseString(buf);
        v = 0;
        if (buf[0] == 'y') {
            if (strlen(buf) < 5)
                v = 1;
        } else if (buf[0] == 'n') {
            if (strlen(buf) < 4)
                v = 2;
        }
        if (v) {
            m_14 = 2 - v;
            m.m_type = 0x4a;
            m.m_kind = m_4;
            if (m_c)
                m.m_arg = *m_c;
            else
                m.m_arg = 0;
            m.m_yes = (char)m_14;
            GAM_CliSend(*g_107c0fa0, &m, 10, 1, 0);
            m_18 = 1;
            return 0;
        }
    }
    return 1;
}

// FUNCTION: GAME 0x1013fa80
int c_GAM_voting::Start(int kind, void *data, unsigned int len, int who)
{
    char buf[0x100];
    s_GAM_msgVoteSt m;
    if (m_4)
        return 0;
    m_4 = kind;
    m_8 = kind;
    if (len) {
        m_c = (int *)HeapAlloc(g_1077774c, 0, len);
        memcpy(m_c, data, len);
    } else
        m_c = 0;
    m_10 = len;
    m_18 = 0;
    m_20 = 0;
    m_24 = 0;
    m_1c = who;
    m_28 = 0;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_10 != 2)
            m_28++;
    m_2c = 22.0f;
    m.m_type = 0x49;
    m.m_1 = 0x14;
    m.m_kind = (char)kind;
    m.m_who = who;
    m.m_num = (char)m_28;
    m.m_len = (char)len;
    if (len)
        memcpy(m.m_data, data, len);
    GAM_NetSend(2, &m, len + 9, 1, 0);
    if (!m_1c)
        sprintf(buf, "Voting #%d started by Administrator", m_4);
    else {
        s_GAM_mpPl *p = GAM_MpPl(m_1c);
        if (p)
            sprintf(buf, "Voting #%d started by %s [%d]", m_4, p->m_name, m_1c);
        else
            sprintf(buf, "Voting #%d started by [%d]", m_4, m_1c);
    }
    CNS_AddTxtSysTime(buf);
    return 1;
}

class c_GAM_chatOut {
public:
    void Print(int id, char *name, char *text, int kind, int sys); // 0x1013e510
};

// FUNCTION: GAME 0x1013e510
void c_GAM_chatOut::Print(int id, char *name, char *text, int kind, int sys)
{
    char line[0x200];
    unsigned short w[0x100];
    float t;
    unsigned int col;
    if (sys) {
        UNI_AnsiToUni(name, w);
        t = 20.0f;
        col = 0xffccccff;
    } else if (id == 2) {
        UNI_AnsiToUni(name, w);
        t = 30.0f;
        col = 0xffccffcc;
    } else {
        swprintf(w, UNI_AnsiToUniBuf("%S (%s) ", 0), name, WTXT_Get(kind + 0x3f9));
        t = 10.0f;
        col = 0xffeeeeee;
    }
    GAM_AddMsgW(UNI_AnsiToUniBuf(text, 5), w, -1, 0, 0, 0, t, 0, col);
    if (*text) {
        sprintf(line, "[%d] %s : %s", id, name, text);
        COM_AddToLogFile("dev\\chatlog.txt", line);
        if (g_10777328)
            CNS_AddTxtSysTime(line);
    }
}

extern unsigned int g_107c0bf4[6];
extern unsigned int g_107792a8[];
struct s_GAM_joinBtn { int m_off; int _04; int m_on; float m_alpha; int _10; };
class c_GAM_joinMenu {
public:
    void Input(float dt);                           // 0x1013de10
    int SetPage(int a, int b);                      // 0x1013da00
    int m_state;
    int m_4;
    int m_8;
    int m_c;
    int _10[3];
    int m_1c;
    unsigned short m_20[0x46];
    s_GAM_joinBtn m_btn[13];        // +0xac
    int m_key[13];                  // +0x1b0
    int m_1e4[15];
    int m_220;
    int m_224;
};

// FUNCTION: GAME 0x1013de10
void c_GAM_joinMenu::Input(float dt)
{
    POINT p;
    if (m_224)
        return;
    switch (m_state) {
    default:
        return;
    case 2:
        if (!g_107c0fa0 || !*g_107c0fa0)
            return;
        break;
    case 1:
    case 3:
        break;
    }
    GAM_UpdateCursor();
    GetCursorPos(&p);
    ScreenToClient(g_1077748c->GetWnd(), &p);
    p.y -= g_1077748c->GetY();
    int hit = GAM_MenuHit((float)p.x, (float)p.y, &m_1c);
    if (m_state != 3 || hit != -1)
        m_c = hit;
    for (unsigned int i = 0; i < 13; i++) {
        if (m_btn[i].m_on) {
            if (i == (unsigned int)hit)
                m_btn[i].m_alpha = 0.5f;
            else
                m_btn[i].m_alpha = 0.0f;
            if (!m_btn[i].m_off && m_key[i] && INP_GetKeyJustPressed(m_key[i]) && SetPage(i, 1))
                return;
        }
    }
    if (hit != -1) {
        if (!m_btn[hit].m_off && INP_GetMouseState()->m_b8)
            SetPage(hit, 1);
        if (hit != m_8)
            GAM_PlaySound5(0x1d8);
        switch (m_state) {
        case 2:
            if ((unsigned int)hit < 10) {
                unsigned int id = m_1e4[hit];
                unsigned int k = (id - 1) % 20;
                unsigned short *d = m_20;
                unsigned int lim = k < 6 ? g_107c0bf4[k] : 0xff;
                lim = lim < g_107792a8[id] ? lim : g_107792a8[id];
                if (lim >= 0xff)
                    wcscpy(d, WTXT_Get(0x3f8));
                else
                    swprintf(d, UNI_AnsiToUniBuf("%d/%d", 0), GAM_MP_CountRefs(id) < lim ? GAM_MP_CountRefs(id) : lim, lim);
            } else {
                m_20[0] = 0;
            }
            break;
        default:
            m_20[0] = 0;
            break;
        }
    } else {
        m_20[0] = 0;
    }
    m_8 = hit;
}
