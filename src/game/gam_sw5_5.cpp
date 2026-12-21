// Multiplayer: video options, join menu pages, tray icon, server admin strings, file copy, spectator and packet statistics.
#include <windows.h>
#include <shellapi.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

struct s_REN_VideoOpt {
    int m_0;
    int _04;
    float m_8;
    int m_c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
    float m_24;
    float m_28;
    int m_2c;
    int m_30;
    int m_34;
    int _38;
    int m_3c;
    float m_40;
    float m_44;
};
struct s_VER_Settings { int _00[9]; };
struct s_NetGameParams { unsigned int m_size; char *m_4; };
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) int VER_GetVersionInfo(s_VER_Settings *v);
__declspec(dllimport) unsigned int NET_ChangeGameParams(void *h, s_NetGameParams *p);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long buf);
__declspec(dllimport) int COM_UNI_strings_same(unsigned short *a, unsigned short *b);
__declspec(dllimport) int COM_UNI_strings_compare(unsigned short *a, unsigned short *b);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);
__declspec(dllimport) void COM_CreateDirForFile(char *name);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *name, char *dir);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) void CNS_AddTxtSysTime(char *txt);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) __int64 BF_FileSize(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);

class c_GAM_drvV {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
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
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void SetTexSize(int n);   // +0x9c
};
class c_ED_groups {
public:
    void ClearMark8000();                           // 0x100888a0
    void HideBelow(int level);                      // 0x10088830
};
extern c_GAM_drvV *g_1077748c;
extern c_ED_groups g_106a2cb0;
struct s_GAM_quality { float m_a, m_b, m_c, m_d, m_e; };
void GAM_GetQuality(s_GAM_quality *q);              // 0x1010fa90

// STUB: GAME 0x1013c9c0 push/mov ecx order before the virtual call, one register choice
void GAM_ApplyVideoOpt()
{
    s_GAM_quality q;
    GAM_GetQuality(&q);
    s_REN_VideoOpt *o = REN_GetVideoOpt();
    o->m_0 = q.m_a < 0.3f ? 1 : 0;
    o->m_8 = q.m_b + 0.4f;
    if (q.m_b > 0.6f)
        o->m_c = 2;
    else if (q.m_b > 0.3f)
        o->m_c = 1;
    else
        o->m_c = 0;
    o->m_18 = q.m_a;
    o->m_10 = q.m_a * 0.5f + 0.5f;
    o->m_14 = q.m_a * 0.8f + 0.2f;
    o->m_1c = q.m_a * 0.5f + 0.5f;
    if (q.m_a > 0.8f)
        o->m_20 = 1.0f;
    else
        o->m_20 = q.m_a + 0.2f;
    o->m_24 = q.m_a * 0.8f + 0.2f;
    o->m_28 = q.m_a * 0.5f + 0.5f;
    o->m_2c = q.m_a > 0.7f ? 1 : 0;
    o->m_30 = q.m_a > 0.3f ? 1 : 0;
    o->m_34 = q.m_a > 0.2f ? 1 : 0;
    if (q.m_c < 0.2f)
        o->m_3c = 2;
    else if (q.m_c < 0.7f)
        o->m_3c = 1;
    else
        o->m_3c = 0;
    o->m_40 = q.m_d;
    o->m_44 = q.m_c;
    g_1077748c->SetTexSize((int)(pow(2.0, q.m_e * 2.0f + 1.0f) * 64.0f));
    g_106a2cb0.ClearMark8000();
    g_106a2cb0.HideBelow(REN_GetVideoOpt()->m_3c);
}

struct s_GAM_client { int m_id; int _04[2]; int m_c; };
struct s_GAM_mapRec { int _00[5]; int m_14; int _18; int m_1c; };
struct s_GAM_joinBtn { int m_off; char m_label; int m_text; float m_alpha; int m_val; };
struct s_GAM_joinPage {
    int m_title;
    int _04[0x20];
    float m_84;                     // +0xa0
    unsigned int m_88;
    unsigned int m_8c;
    s_GAM_joinBtn m_btn[13];        // +0xac
};
struct s_GAM_spawn { int m_0; int m_4; int m_8; int m_c; int m_10; int _14[56]; };
class c_GAM_joinMenu {
public:
    void Open(int force);                           // 0x1013cd20
    void Join(int force);                           // 0x1013cf00
    int m_state;
    int m_4;
    int m_8;
    int m_c;
    int m_side;
    int _14[2];
    s_GAM_joinPage m_1c;
    int m_key[13];                  // +0x1b0
    int m_1e4[15];
    int m_220;
    int m_224;
};
extern s_GAM_client *g_107c0fa0;
extern char g_107c0f60[];
extern unsigned int g_107c0f44;
extern unsigned char g_1020dc10;
extern int g_1020db44;
extern void *g_1020da80;
extern s_GAM_spawn g_10797df0[2][40];
extern unsigned int g_107792a8[];
extern int g_10777710;
int GAM_FindMap(char *name, s_GAM_mapRec **out, int a); // 0x101023a0
int GAM_ActiveSide();                               // 0x100367d0

// FUNCTION: GAME 0x1013cd20
void c_GAM_joinMenu::Open(int force)
{
    s_GAM_mapRec *map;
    if (!force && g_107c0fa0 && (g_107c0fa0->m_c & 0x20))
        return;
    if (m_state)
        return;
    m_4 = force;
    m_state = 1;
    m_c = -1;
    memset(m_key, 0, sizeof(m_key));
    memset(&m_1c, 0, sizeof(m_1c));
    m_1c.m_title = 0x3ef;
    m_1c.m_84 = 1.0f;
    m_1c.m_88 = 0xbda86e;
    m_1c.m_8c = 0x503f3824;
    if (GAM_FindMap(g_107c0f60, &map, 0))
        map = 0;
    if (!map) {
        COM_EXCP_SetProc(0, 0x75bc371);
        COM_EXCP_SetTxtProc(0, g_107c0f60);
        *(char *)0 = 11;
        return;
    }
    if ((!(g_107c0f44 & 0x100) || !(g_1020dc10 & 2)) && (g_1020dc10 & 1)) {
        m_1c.m_btn[1].m_label = '1';
        m_1c.m_btn[1].m_text = 0x3f2;
        m_1c.m_btn[1].m_val = map->m_14;
        m_key[1] = 2;
    }
    if ((!(g_107c0f44 & 0x200) || !(g_1020dc10 & 1)) && (g_1020dc10 & 2)) {
        m_1c.m_btn[3].m_label = '3';
        m_1c.m_btn[3].m_text = 0x3f3;
        m_1c.m_btn[3].m_val = map->m_1c;
        m_key[3] = 4;
    }
    if (g_1020db44 && m_4 && !g_1020da80) {
        m_1c.m_btn[9].m_label = '9';
        m_1c.m_btn[9].m_text = 0x4a1;
        m_1c.m_btn[9].m_val = (int)WTXT_Get(0x4a0);
        m_key[9] = 10;
    }
    if (m_1c.m_btn[1].m_text && m_1c.m_btn[3].m_text) {
        m_1c.m_btn[11].m_label = 0;
        m_1c.m_btn[11].m_text = 0x3ed;
    }
    if (!m_4) {
        m_1c.m_btn[12].m_label = '0';
        m_1c.m_btn[12].m_text = 0x3ee;
        m_key[12] = 11;
    }
}

// STUB: GAME 0x1013cf00 class limit pointer not strength-reduced onto the stack, frame 4 bytes smaller
void c_GAM_joinMenu::Join(int force)
{
    s_VER_Settings ver;
    if (!force) {
        if (g_107c0fa0 && (g_107c0fa0->m_c & 0x20))
            return;
        if (m_state && (m_state != 1 || m_4))
            return;
    }
    unsigned int n = 0;
    for (unsigned int i = m_side * 20 + 1; i < (unsigned int)(m_side * 20 + 20); i++) {
        if (g_10797df0[GAM_ActiveSide()][i].m_0 && g_107792a8[i] > 0)
            m_1e4[n++] = i;
    }
    if (n == 1) {
        m_state = 4;
        m_4 = m_1e4[0];
        return;
    }
    m_4 = force;
    m_state = 2;
    m_c = -1;
    memset(m_key, 0, sizeof(m_key));
    memset(&m_1c, 0, sizeof(m_1c));
    m_1c.m_title = 0x3f0;
    m_1c.m_84 = 1.0f;
    m_1c.m_88 = 0xbda86e;
    m_1c.m_8c = 0x503f3824;
    VER_GetVersionInfo(&ver);
    for (unsigned int k = 0; k < n; k++) {
        m_1c.m_btn[k].m_label = (char)g_10797df0[GAM_ActiveSide()][m_1e4[k]].m_c;
        m_1c.m_btn[k].m_text = g_10797df0[GAM_ActiveSide()][m_1e4[k]].m_4;
        switch (g_10797df0[GAM_ActiveSide()][m_1e4[k]].m_0) {
        default:
            if (g_10777710) {
                m_1c.m_btn[k].m_val = (int)WTXT_Get(100);
                m_1c.m_btn[k].m_off = 1;
                break;
            }
        case 1:
        case 18:
        case 21:
            m_1c.m_btn[k].m_val = (int)WTXT_Get(g_10797df0[GAM_ActiveSide()][m_1e4[k]].m_8);
            break;
        }
        m_key[k] = g_10797df0[GAM_ActiveSide()][m_1e4[k]].m_10;
    }
    if (!m_4) {
        m_1c.m_btn[12].m_label = '0';
        m_1c.m_btn[12].m_text = 0x3ee;
        m_key[12] = 11;
    }
}

struct s_GAM_cliRec { int _00[4]; int m_10; int _14[11]; };
struct s_GAM_cliTab {
    unsigned int m_num;
    s_GAM_cliRec m_rec[64];
};
extern s_GAM_cliTab g_107bf210;
extern HWND g_10797dd0;
extern unsigned short g_10795fd0[0x100];
extern unsigned short g_107961d0[0x100];
extern unsigned short g_107963d0[0x100];
extern unsigned int g_1079e0e8;
extern unsigned int g_107bddf0;
extern int g_1075cde0;
extern HICON g_1079ca74;
void GAM_LimitText(unsigned short *out, const unsigned short *sep, int brief); // 0x101259e0
void GAM_SrvDlgText(int line, unsigned short *text); // 0x1013fe70

inline BOOL GAM_TrayIcon(HWND wnd, UINT id, HICON icon, unsigned short *tip)
{
    NOTIFYICONDATAW d;
    d.cbSize = sizeof(d);
    d.hWnd = wnd;
    d.uID = id;
    d.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    d.uCallbackMessage = 0x464;
    d.hIcon = icon;
    if (tip) {
        if (wcslen(tip) > 63)
            tip[63] = 0;
        wcscpy(d.szTip, tip);
    } else {
        d.szTip[0] = 0;
        d.szTip[1] = 0;
    }
    BOOL r = Shell_NotifyIconW(NIM_MODIFY, &d);
    if (icon)
        DestroyIcon(icon);
    return r;
}

// FUNCTION: GAME 0x10140b30
void GAM_SrvDlgUpdate()
{
    unsigned short lim[0x100];
    unsigned short tip[0x200];
    unsigned short txt[0x100];
    unsigned int max, cur;
    if (!g_10797dd0)
        return;
    int changed = 0;
    if (!COM_UNI_strings_same(UNI_AnsiToUniBuf(g_107c0f60, 0), g_10795fd0)) {
        wcscpy(g_10795fd0, UNI_AnsiToUniBuf(g_107c0f60, 0));
        GAM_SrvDlgText(0, g_10795fd0);
        changed = 1;
    }
    GAM_LimitText(txt, L"       ", 1);
    if (!COM_UNI_strings_same(txt, g_107961d0)) {
        wcscpy(g_107961d0, txt);
        GAM_SrvDlgText(1, txt);
    }
    max = min(g_1079e0e8, g_107bddf0);
    cur = max < g_107bf210.m_num ? max : g_107bf210.m_num;
    swprintf(txt, UNI_AnsiToUniBuf("Players: %d / %d", 0), cur, max);
    if (!COM_UNI_strings_same(txt, g_107963d0)) {
        wcscpy(g_107963d0, txt);
        GAM_SrvDlgText(2, txt);
    } else if (!changed)
        return;
    GAM_LimitText(lim, L"  ", 1);
    max = min(g_1079e0e8, g_107bddf0);
    cur = max < g_107bf210.m_num ? max : g_107bf210.m_num;
    swprintf(tip, UNI_AnsiToUniBuf("%s\nPlayers: %d / %d", 0), WTXT_Get(g_1075cde0), cur, max);
    GAM_TrayIcon(g_10797dd0, 9999, g_1079ca74, tip);
}

struct s_GAM_strCmd { int m_id; int m_kind; char *m_str; };
extern char g_107c0226[0x100];
extern char g_10777dcd[];
void GAM_AdmForward(int id, void *c, int kind, int n); // 0x10142990
void GAM_SendText(int id, int kind, char *text);    // 0x10166550
void GAM_SendEvent(int id, int a, int b, int c, int d); // 0x10166440
void GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0

// FUNCTION: GAME 0x10143200
int GAM_StringCmd(s_GAM_strCmd *c, int srv, int to)
{
    char buf[0x200];
    char *s = c->m_str;
    switch (c->m_kind) {
    case 2:
        if (!srv) {
            GAM_AdmForward(to, c, 2, 2);
            return 1;
        }
        if (*s) {
            if (strlen(s) > 0xff)
                s[0xff] = 0;
            strcpy(g_107c0226, s);
            sprintf(buf, "Server join message set: %s", s);
        } else {
            sprintf(buf, "Server join message disabled");
            g_107c0226[0] = 0;
        }
        if (to)
            GAM_SendText(to, 0x17, buf);
        else
            CNS_AddTxt(buf);
        return 1;
    case 1:
        if (!srv) {
            GAM_AdmForward(to, c, 2, 2);
            return 1;
        }
        if (strlen(s) <= 20) {
            s_NetGameParams p;
            if (*s)
                GAM_SendEvent(2, 0x14, 0, 1, 1);
            else
                GAM_SendEvent(2, 0x15, 0, 1, 1);
            p.m_size = 8;
            p.m_4 = s;
            NET_ChangeGameParams(g_1020da80, &p);
            GAM_SrvUpdate(0, 0, 0, 1, 1);
        } else if (to)
            GAM_SendEvent(to, 0x16, 0, 1, 1);
        else
            GAM_SendEvent(0, 0x16, 0, 0, 1);
        return 1;
    case 0:
        if (srv) {
            if (strlen(s) <= 20) {
                CNS_AddTxtSysTime("New admin password is set.");
                if (!COM_TXT_strings_same(g_10777dcd, s)) {
                    strcpy(g_10777dcd, s);
                    for (unsigned int i = 0; i < g_107bf210.m_num; i++)
                        g_107bf210.m_rec[i].m_10 = 0;
                }
            } else
                CNS_AddTxtSysTime("password is too long");
        } else
            CNS_AddTxt("valid on server only");
        return 1;
    }
    return 0;
}

struct s_GAM_findData { int _00[4]; unsigned long m_size; char m_name[260]; };
extern unsigned int g_10778674;
extern unsigned int g_1077833c;
extern unsigned int g_10778164;
extern unsigned int g_107790d8;
extern unsigned int g_10777d24;
extern char g_10779154[];
extern char g_10777a74[];
extern char *g_10777b74;
extern char *g_10778184;
void GAM_CopyProgress(char *text);                  // 0x1013b0c0

inline int GAM_SameData(char *a, char *b, unsigned int n)
{
    for (unsigned int i = 0; i < n; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

// STUB: GAME 0x1013b210 fwrite argument push scheduled around the result move
void GAM_CopyFile(char *dir, s_GAM_findData *f)
{
    char src[0x100];
    char dst[0x100];
    char rel[0x100];
    unsigned int n;
    sprintf(src, "%s\\%s", dir, f->m_name);
    sprintf(rel, "%s\\%s", dir, f->m_name);
    g_10778674++;
    g_1077833c += f->m_size;
    if (g_1077833c > g_10778164 + 300000) {
        GAM_CopyProgress(rel);
        g_10778164 = g_1077833c;
    }
    COM_TXT_ReleativeToDir(rel, g_10779154);
    if (BF_FileExist(rel) && BF_FileSize(rel) == f->m_size) {
        FILE *a = fopen(src, "rb");
        void *h = BF_FileOpen(rel, 0);
        do {
            n = fread(g_10777b74, 1, 0x100000, a);
            BF_FileRead(h, g_10778184, n);
            if (!GAM_SameData(g_10777b74, g_10778184, n)) {
                fclose(a);
                BF_FileClose(h);
                goto copy;
            }
        } while (n == 0x100000);
        fclose(a);
        BF_FileClose(h);
        return;
    }
copy:
    g_107790d8++;
    g_10777d24 += f->m_size;
    sprintf(dst, "%s%s", g_10777a74, rel);
    COM_CreateDirForFile(dst);
    FILE *r = fopen(src, "rb");
    FILE *b = fopen(dst, "wb");
    SetFileAttributesA(dst, FILE_ATTRIBUTE_NORMAL);
    do {
        n = fread(g_10777b74, 1, 0x100000, r);
        fwrite(g_10777b74, 1, n, b);
    } while (n == 0x100000);
    fclose(r);
    fclose(b);
}

struct s_GAM_mpPl {
    int m_id;
    int _04[2];
    int m_c;
    int _10;
    int m_team;                     // +0x14
    int m_18;
    int _1c[3];
    char m_name[0x20];              // +0x28
    unsigned short m_nameW[0x56];   // +0x48
    int *m_ply;                     // +0xf4
};
extern s_GAM_mpPl *g_107ae9c8[64];
extern int g_1075cde8;
extern int g_1075cdec;
s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590

struct s_GAM_specSet { float m_0, m_4, m_8; int m_id; short m_14; float m_18; float m_1c; };
struct s_GAM_specAnim { float m_0, m_4, m_8, m_c, m_10, m_14, m_18; int m_id; short m_20; float m_24; };
struct s_GAM_specPl { int m_id; unsigned short *m_name; float m_a; float m_b; float m_zoom; };
#pragma pack(push, 2)
struct s_GAM_specMsg { int _00; short m_kind; short m_ang; short m_yaw; short m_zoom; float m_len; int m_id; };
#pragma pack(pop)
class c_GAM_spectator {
public:
    void UpdatePlayers();                           // 0x101486d0
    void Refresh();                                 // 0x10148100
    int m_mode;
    float m_4;
    int _08[7];
    unsigned int m_num;             // +0x24
    unsigned int m_cur;
    s_GAM_specPl m_pl[64];
};

// FUNCTION: GAME 0x101486d0
void c_GAM_spectator::UpdatePlayers()
{
    int changed = 0;
    unsigned int i, j, k;
    for (i = 0; i < m_num; i++) {
        if (!GAM_MpPl(m_pl[i].m_id)) {
            changed = 1;
            m_num--;
            if (m_cur > i || m_num <= i)
                m_cur--;
            for (j = i; j < m_num; j++)
                m_pl[j] = m_pl[j + 1];
        }
    }
    for (k = 0; k < 64; k++) {
        s_GAM_mpPl *p = g_107ae9c8[k];
        if (!p || p->m_18)
            continue;
        int id = p->m_id;
        if (!id || (p->m_c & 0x20) || !p->m_ply || !*p->m_ply)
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
        changed = 1;
        for (i = 0; i < m_num; i++)
            if (m_pl[i].m_id == id)
                break;
        if (i != m_num)
            continue;
        unsigned short *name = p->m_nameW;
        for (i = 0; i < m_num; i++)
            if (COM_UNI_strings_compare(m_pl[i].m_name, name) >= 0)
                break;
        if (m_cur >= i)
            m_cur++;
        if (m_num == 0)
            m_cur = 0;
        for (j = m_num; j > i; j--)
            m_pl[j] = m_pl[j - 1];
        m_pl[i].m_name = name;
        m_pl[i].m_id = id;
        m_pl[i].m_a = 0;
        m_pl[i].m_b = 0;
        m_pl[i].m_zoom = 4.0f;
        m_num++;
    }
    if (changed && m_mode == 2)
        Refresh();
}

struct s_GAM_pkt { int _00[2]; unsigned int m_type; int _0c; int m_size; };
class c_GAM_pktLog {
public:
    unsigned int Num();                             // 0x10105100
    int Get(unsigned int i, s_GAM_pkt **out);       // 0x10105110
};
class c_GAM_netStat {
public:
    void Save();                                    // 0x10149930
    int _00;
    c_GAM_pktLog *m_log;
};

// FUNCTION: GAME 0x10149930
void c_GAM_netStat::Save()
{
    int size[1000];
    int num[1000];
    SYSTEMTIME st;
    s_GAM_pkt *p;
    int allNum, allSize;
    memset(num, 0, sizeof(num));
    memset(size, 0, sizeof(size));
    allSize = 0;
    allNum = 0;
    for (unsigned int i = 0; i < m_log->Num(); i++) {
        p = 0;
        m_log->Get(i, &p);
        if (p) {
            unsigned int t = p->m_type;
            if (t >= 999)
                t = 999;
            num[t]++;
            size[t] += p->m_size;
        }
    }
    GetLocalTime(&st);
    SetFileAttributesA("inetstat.txt", FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen("inetstat.txt", "a+t");
    fprintf(f, "\nDate: %d-%02d-%02d   Time: %02d:%02d:%02d\n", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    for (i = 0; i < 1000; i++) {
        if (num[i]) {
            fprintf(f, " %d) %d / %d\n", i, num[i], size[i]);
            allNum += num[i];
            allSize += size[i];
        }
    }
    fprintf(f, " all) %d / %d\n", allNum, allSize);
    fclose(f);
}

struct s_GAM_statRec {
    void Init(int id, char *name)
    {
        memset(this, 0, sizeof(*this));
        m_id = id;
        if (strlen(name) > 15) {
            memcpy(m_name, name, 15);
            m_name[15] = 0;
        } else
            strcpy(m_name, name);
    }
    int m_id;
    char m_name[16];
    int _14[0x85];
};
class c_GAM_srvStats {
public:
    unsigned int Add(int id);                       // 0x10149ac0
    unsigned int m_num;
    unsigned int m_cur;
    s_GAM_statRec m_rec[200];
};

// FUNCTION: GAME 0x10149ac0
unsigned int c_GAM_srvStats::Add(int id)
{
    for (unsigned int i = 0; i < m_num; i++)
        if (m_rec[i].m_id == id)
            return i;
    unsigned int n = m_cur;
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (p)
        m_rec[n].Init(id, p->m_name);
    else
        m_rec[n].Init(id, "UNDEF255");
    m_cur++;
    if (m_cur > m_num)
        m_num = m_cur;
    if (m_cur >= 200)
        m_cur = 0;
    return n;
}
