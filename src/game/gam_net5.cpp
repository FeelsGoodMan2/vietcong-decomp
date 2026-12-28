// Multiplayer, part 5: vote and ignore commands, client list, spawn seeds, LAN name lookup, menu timer, news layout.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct s_GAM_mpPl {
    int m_id;
    int _04[3];
    unsigned int m_10;
    int _14[5];
    char m_name[0x100];
};
struct s_GAM_cliRec {
    int _00[2];
    int m_id;
    int _0c;
    int m_10;
    int _14[11];
};
struct s_GAM_cliTab {
    unsigned int m_num;
    s_GAM_cliRec m_rec[64];
};
struct s_GAM_ignore {
    int Has(int id)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_id[i] == id)
                return 1;
        return 0;
    }
    unsigned int m_num;
    int m_id[64];
};
class c_GAM_kickQueue5 {
public:
    void Add(int id, char c);                       // 0x1016bc50
};
extern int *g_107c0fa0;
extern s_GAM_mpPl *g_mpPlayers[64];
extern s_GAM_cliTab g_107bf210;
extern s_GAM_ignore g_10796808;
extern c_GAM_kickQueue5 g_107c03b0;

__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590
void GAM_VoteYes(int id);                           // 0x10165c20
void GAM_SendAll(int kind, int what, int id);       // 0x101664a0
void GAM_SendOne(int to, int what, int id, int a, int b); // 0x101664f0
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640

// FUNCTION: GAME 0x101437d0
void GAM_KickCmd(int id, int force)
{
    char msg[2];
    char buf[0x100];
    if (!force && (!g_107c0fa0 || !*g_107c0fa0))
        return;
    if (g_107c0fa0 && *g_107c0fa0 == id)
        return;
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (!p) {
        sprintf(buf, "Player id %d not found", id);
        CNS_AddTxt(buf);
        return;
    }
    if (!force) {
        GAM_VoteYes(id);
        return;
    }
    if (p->m_10 > 0 && p->m_10 <= 2)
        return;
    for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
        if (g_107bf210.m_rec[i].m_id == id) {
            if (g_107bf210.m_rec[i].m_10)
                return;
            break;
        }
    }
    GAM_SendAll(2, 0x10, id);
    msg[0] = 0x4d;
    msg[1] = 3;
    GAM_NetSend(id, msg, 2, 1, 0);
    g_107c03b0.Add(id, 3);
}

struct s_GAM_cmdArgs {
    int _00;
    char *m_arg;
};

// FUNCTION: GAME 0x101438d0
void GAM_KickNameCmd(s_GAM_cmdArgs *c, int a, int b)
{
    char msg[0x100];
    char name[0x100];
    char find[0x100];
    int found = 0;
    strcpy(find, c->m_arg);
    COM_TXT_ConvertToSmallCaseString(find);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_mpPlayers[i]) {
            strcpy(name, g_mpPlayers[i]->m_name);
            COM_TXT_ConvertToSmallCaseString(name);
            if (COM_TXT_strings_same(name, find)) {
                if (found) {
                    sprintf(msg, "More %s players found. Use list command and player id please.", name);
                    CNS_AddTxt(msg);
                    return;
                }
                found = g_mpPlayers[i]->m_id;
            }
        }
    }
    if (found) {
        ((void (*)(int, int, int))GAM_KickCmd)(found, a, b);
    } else {
        sprintf(msg, "%s not found. Use list command and player id please.", c->m_arg);
        CNS_AddTxt(msg);
    }
}

// FUNCTION: GAME 0x10143a00
void GAM_IgnoreCmd(int id)
{
    char buf[0x100];
    if (g_107c0fa0 && *g_107c0fa0 == id)
        return;
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (!p) {
        sprintf(buf, "Player id %d not found", id);
        CNS_AddTxt(buf);
        return;
    }
    if (g_10796808.Has(id)) {
        for (unsigned int i = 0; i < g_10796808.m_num; i++) {
            if (g_10796808.m_id[i] == id) {
                char *name = p->m_name;
                g_10796808.m_num--;
                g_10796808.m_id[i] = g_10796808.m_id[g_10796808.m_num];
                sprintf(buf, "Messages from player id %d (%s) are not ignored now", id, name);
                CNS_AddTxt(buf);
                return;
            }
        }
    } else if (g_10796808.m_num < 64) {
        char *name = p->m_name;
        g_10796808.m_id[g_10796808.m_num] = id;
        g_10796808.m_num++;
        sprintf(buf, "Messages from player id %d (%s) are ignored now", id, name);
        CNS_AddTxt(buf);
    }
}

// FUNCTION: GAME 0x10144b50
void GAM_AdminListCmd(int *me, int srv, int to)
{
    char m[100];
    if (!srv) {
        if (to && *me) {
            m[0] = 0x58;
            m[1] = 0;
            m[2] = 0;
            *(int *)(m + 3) = *me;
            GAM_CliSend(to, m, 7, 1, 0);
        }
        return;
    }
    int flag = to != 0;
    int any = 0;
    if (g_107c0fa0) {
        GAM_SendOne(to, 0x12, *g_107c0fa0, any, flag);
        any = 1;
    }
    for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
        if (g_107bf210.m_rec[i].m_10) {
            GAM_SendOne(to, 0x12, g_107bf210.m_rec[i].m_id, 1, flag);
            any = 1;
        }
    }
    if (!any)
        GAM_SendOne(to, 0x12, 1, any, flag);
}

struct s_GAM_curPl {
    int _00[0x43];
    s_GAM_mpPl *m_10c;
};
extern s_GAM_curPl *g_curPlayer;
#pragma pack(push, 1)
struct s_GAM_chkRes {
    int m[5];
};
struct s_GAM_chkMsg {
    unsigned char m_op;
    s_GAM_chkRes m_res;
};
struct s_GAM_seedMsg {
    unsigned char m_op;
    unsigned char m_a;
    unsigned char m_b;
};
class c_GAM_chk {
public:
    void Start();                                   // 0x100d3880
    void Answer(int to, int a, int b);              // 0x100d3960
    int Compute(int a, int b, s_GAM_chkRes *r);     // 0x100d3a90

    int _00[26];
    float m_68;
    unsigned char m_6c;
    unsigned char m_6d;
    s_GAM_chkRes m_6e;
    short _82;
    unsigned int m_84;
    int m_88[64];
};
#pragma pack(pop)

// FUNCTION: GAME 0x100d3880
void c_GAM_chk::Start()
{
    s_GAM_seedMsg m;
    m_6c = rand() % 100;
    m_6d = rand() % 100;
    if (!Compute(m_6c, m_6d, &m_6e))
        return;
    m_68 = 180.0f;
    m_84 = 0;
    m.m_op = 0x86;
    m.m_a = m_6c;
    m.m_b = m_6d;
    for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
        s_GAM_mpPl *p = GAM_MpPl(g_107bf210.m_rec[i].m_id);
        if (p && (!g_curPlayer || g_curPlayer->m_10c != p)) {
            GAM_NetSend(g_107bf210.m_rec[i].m_id, &m, 3, 1, 0);
            m_88[m_84] = g_107bf210.m_rec[i].m_id;
            m_84++;
        }
    }
}

class c_GAM_errOut {
public:
    void SetErr(char *a, unsigned short *b);        // 0x10135ce0
};
extern c_GAM_errOut g_10777d28;
extern int g_107c0f58;
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

// FUNCTION: GAME 0x100d3960
void c_GAM_chk::Answer(int to, int a, int b)
{
    s_GAM_chkRes r;
    COM_EXCP_SetProc(0, 0x477bf38);
    if (Compute(a, b, &r)) {
        s_GAM_chkMsg m;
        COM_EXCP_SetProc(0, 0x477bf9a);
        m.m_op = 0x86;
        m.m_res = r;
        GAM_CliSend(to, &m, 0x15, 1, 0);
    } else {
        g_10777d28.SetErr(" ", WTXT_Get(0x48c));
        g_107c0f58 = 0x63;
    }
    COM_EXCP_SetProc(0, 0x477bf9b);
}

struct s_GAM_adapter {
    char *m_name;
    int _04[2];
    int m_ip;
    int m_10;
    unsigned int m_14;
};
int GAM_HashNum(void *h, unsigned int *out);        // 0x10023be0
int GAM_HashAt(void *h, int i, int *key, s_GAM_adapter **out); // 0x10023b80
int GAM_HashDel(void *h, int key);                  // 0x10023ba0
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
// GLOBAL: GAME 0x1071cba8
void *g_1071cba8;

// FUNCTION: GAME 0x100ed7f0
int GAM_FindAdapter(int lan, char *name, char *out, int *ip)
{
    s_GAM_adapter *e;
    unsigned int n;
    int key;
    s_GAM_adapter *first = 0;
    if (GAM_HashNum(g_1071cba8, &n) || !n)
        return 0;
    unsigned int mask = (lan != 0) + 1;
    for (unsigned int i = 0; i < n; i++) {
        if (!GAM_HashAt(g_1071cba8, i, &key, &e)) {
            if (e->m_10 == 1 && e->m_14 & mask && e->m_name) {
                if (!GAM_StrCmpI(name, e->m_name)) {
                    GAM_HashDel(g_1071cba8, key);
                    if (ip)
                        *ip = e->m_ip;
                    return 1;
                }
                if (!first)
                    first = e;
            }
            GAM_HashDel(g_1071cba8, key);
        }
    }
    if (out) {
        if (first)
            GAM_StrCpy(out, first->m_name);
        else
            *out = 0;
    }
    if (ip) {
        if (first)
            *ip = first->m_ip;
        else
            *ip = 0;
    }
    return 0;
}

class c_GAM_wnd5 {
public:
    void Release();                                 // 0x100018a0
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    c_GAM_wnd5 *GetOwnerRef();                      // 0x10002710
    void Select(int a);                             // 0x100160d0
    void SetProc(void *p, void *d);                 // 0x10002750
    void GetSize(int *w, int *h);                   // 0x10003010
    void GetPos(int *x, int *y);                    // 0x10003030
};
unsigned int GAM_GetTime();                         // 0x10023a30
int GAM_MsgBox(c_GAM_wnd5 *w, unsigned short *text, unsigned short *cap, int a, int b); // 0x10012c70
__declspec(dllimport) unsigned int NET_EnumGamesTick(void *p);
// GLOBAL: GAME 0x1071cbb0
int g_1071cbb0;

class c_GAM_mpWnd : public c_GAM_wnd5 {
public:
    int OnTimer(int id, int a, int b);              // 0x100f06c0
    void Refresh();                                 // 0x100f41a0
    int Join();                                     // 0x100f5f30
    void SetPage(int n);                            // 0x100f2170

    int _00[0x46];
    c_GAM_wnd5 *m_118;
    int _11c[0x3b];
    c_GAM_wnd5 *m_208;
    int _20c[0xb4];
    unsigned int m_4dc;
    int _4e0[0x12];
    int m_528;
    int _52c[0xc];
    void *m_55c;
};

// FUNCTION: GAME 0x100f06c0
int c_GAM_mpWnd::OnTimer(int id, int a, int b)
{
    if (id == 0x25) {
        if (GAM_GetTime() > m_4dc) {
            Refresh();
            m_4dc = 0xffffffff;
        }
        if (m_55c)
            NET_EnumGamesTick(m_55c);
        if (g_1071cbb0) {
            g_1071cbb0 = 0;
            if (Join()) {
                if (m_208) {
                    m_208->Release();
                    m_208 = 0;
                }
                c_GAM_wnd5 *w = GetOwnerRef();
                SetPage(m_528);
                m_118->Select(m_528);
                GAM_MsgBox(w, WTXT_Get(0x193c), WTXT_Get(0x193d), 1, 0);
                w->Release();
            }
        }
        return 1;
    }
    return Func_10001b70(id, a, b);
}

struct s_GAM_newsLines;
struct s_GAM_newsLine {
    int m_kind;
    int _04;
    c_GAM_wnd5 *m_w;
    s_GAM_newsLines *m_sub;
};
struct s_GAM_newsLines {
    s_GAM_newsLine *Get(unsigned int i)
    {
        if (i >= m_num)
            return 0;
        return m_arr[i];
    }
    void GetRect(unsigned int i, int *w, int *h, int *x, int *y)
    {
        if (i >= m_num)
            return;
        m_arr[i]->m_w->GetSize(w, h);
        m_arr[i]->m_w->GetPos(x, y);
    }
    void Place(int i, int x, int y, void *font, void *col, int f); // 0x100ea6e0
    int _00[2];
    s_GAM_newsLine **m_arr;
    int _0c;
    unsigned int m_num;
};
void GAM_NewsProc();                                // 0x100e80c0

class c_GAM_news5 {
public:
    int Layout(s_GAM_newsLines *l, int rec);        // 0x100e8f40
    int _00[4];
    void *m_10;
    int _14[9];
    int m_38;
    int _3c[28];
    int m_ac;
    int m_b0;
    int m_b4;
    int _b8[2];
    int m_c0;
};

// FUNCTION: GAME 0x100e8f40
int c_GAM_news5::Layout(s_GAM_newsLines *l, int rec)
{
    RECT r;
    int x = m_ac;
    int y = m_b0;
    if (!l)
        return 0;
    for (unsigned int i = 0; i < l->m_num; i++) {
        s_GAM_newsLine *e = l->Get(i);
        if (e->m_kind == 0x20010)
            y = m_c0;
        l->Place(i, x, y, m_10, &m_38, 7);
        if (rec)
            e->m_w->SetProc(GAM_NewsProc, this);
        l->GetRect(i, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
        y += r.bottom + m_b4;
        if (rec && e->m_sub)
            Layout(e->m_sub, 1);
    }
    return 0;
}
