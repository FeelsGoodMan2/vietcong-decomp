#include <windows.h>

typedef unsigned long ulong;

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

class c_GAM_node {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void SetPos(int x, int y);              // +0x10
    virtual void SetSize(int w, int h);             // +0x14
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70
    int SetRes(void *r, unsigned int i);            // 0x10002f50
};
class c_GAM_nameNode {
public:
    int GetName(char *out, unsigned int *size);     // 0x10002ce0
};
class c_GAM_fwd {
public:
    int Func_10007680(char *s, RECT *r, int f);     // 0x10007680
    int Func_10007680(unsigned short *s, RECT *r, int f); // 0x10007680
};
struct s_GAM_newsCol { int _00[2]; int m_8, m_c, m_10, m_14; };
struct s_GAM_newsLine {
    int m_kind;
    int _04;
    c_GAM_node *m_w;
};

struct s_GAM_newsLines {
    inline void Move(unsigned int i, RECT *r)
    {
        if (i < m_num && r) {
            if (r->right && r->bottom)
                m_arr[i]->m_w->SetSize(r->right, r->bottom);
            m_arr[i]->m_w->SetPos(r->left, r->top);
        }
    }
    int Place(unsigned int i, int x, int y, void *font, s_GAM_newsCol *col, int f); // 0x100ea6e0

    int _00[2];
    s_GAM_newsLine **m_arr;
    int _0c;
    unsigned int m_num;
};

static __forceinline bool Bad(unsigned int i, unsigned int n, s_GAM_newsLine **arr, s_GAM_newsLine *&e)
{
    return i >= n || !(e = arr[i]);
}

// FUNCTION: GAME 0x100ea6e0
int s_GAM_newsLines::Place(unsigned int i, int x, int y, void *font, s_GAM_newsCol *col, int f)
{
    unsigned int size;
    s_GAM_newsLine *e;
    if (Bad(i, m_num, m_arr, e))
        return 0;

    char name[0x208];
    GAM_ZeroMem(name, 0x104);
    int named = f & 1;
    if (named) {
        size = 0x104;
        ((c_GAM_nameNode *)e->m_w)->GetName(name, &size);
        RECT r;
        r.top = 0;
        r.left = 0;
        ((c_GAM_fwd *)font)->Func_10007680(name, &r, 0);
        r.left = x;
        r.top = y;
        Move(i, &r);
    }
    if (f & 2) {
        e->m_w->SetRes(font, 0);
        e->m_w->SetRes(font, 4);
        e->m_w->SetRes(font, 6);
        e->m_w->SetRes(font, 7);
    }
    if (f & 4) {
        e->m_w->SetSlot2(0, 0x330000);
        e->m_w->SetSlot2(4, 0x3300);
        e->m_w->SetSlot2(7, 0x33);
        e->m_w->SetSlot2(6, 0);
        e->m_w->SetSlot3(0, col->m_8);
        e->m_w->SetSlot3(4, col->m_c);
        e->m_w->SetSlot3(7, col->m_10);
        e->m_w->SetSlot3(6, col->m_14);
    }
    return 1;
}

struct s_GUI_OPT_GENERAL_Settings { int m[11]; };
int GUI_OPT_GENERAL_GetSettings(s_GUI_OPT_GENERAL_Settings *o); // 0x1010ef40
struct s_VER_Settings {
    int m_00;
    unsigned long m_04;
    unsigned char _08[0x1c];
};
__declspec(dllimport) int VER_GetVersionInfo(s_VER_Settings *v);
__declspec(dllimport) char *UTXT_GetFolder();
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLwr(char *s);                            // 0x10023610
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_GetSysTime(int *out);                      // 0x10023a40
int GAM_StampToSec(int *t);                         // 0x10023ab0
HANDLE GAM_CreateEvent(int a);                      // 0x100236d0
int GAM_CloseEvent(HANDLE h);                       // 0x100236e0
int GAM_Wait(HANDLE h, DWORD ms);                   // 0x10023650

struct s_GAM_updReq { HANDLE m_0; char *m_4; unsigned long m_8; char *m_c; char *m_10; int m_14; unsigned int m_18; };
DWORD WINAPI GAM_UpdateThread(s_GAM_updReq *q);     // 0x100ebe60

extern int g_1071c784;
extern char g_1071c788[];

// FUNCTION: GAME 0x100ec120
void GAM_100ec120()
{
    s_GUI_OPT_GENERAL_Settings st;
    if (!GUI_OPT_GENERAL_GetSettings(&st) || !st.m[9])
        return;
    s_VER_Settings ver;
    if (!VER_GetVersionInfo(&ver))
        return;
    if (ver.m_04 != 0 && ver.m_04 != 1)
        return;
    char folder[20];
    char path[0x104];
    char path2[0x104];
    GAM_StrCpy(folder, UTXT_GetFolder());
    GAM_StrLwr(folder);
    if (ver.m_04 == 1) {
        GAM_sprintf(path, "/OnlineUpdates/Vietcong/MPDemo/version.txt");
        GAM_sprintf(path2, "/OnlineUpdates/Vietcong/MPDemo/%s.txt", folder);
    } else {
        GAM_sprintf(path, "/OnlineUpdates/Vietcong/Full/version.txt");
        GAM_sprintf(path2, "/OnlineUpdates/Vietcong/Full/%s.txt", folder);
    }
    s_GAM_updReq req;
    GAM_ZeroMem(&req, sizeof(req));
    req.m_4 = "www.pterodon.cz";
    req.m_8 = 0x50;
    req.m_14 = g_1071c784;
    req.m_c = path;
    req.m_10 = path2;
    DWORD last = 0;
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY h = GAM_RegOpen(g_1071c788);
    if (h) {
        GAM_RegQuery(h, "Update version downloaded", (BYTE *)&req.m_18, 4);
        GAM_RegQuery(h, "Update last check", (BYTE *)&last, 4);
        GAM_RegClose(h);
    }
    if (last) {
        int stamp[6];
        GAM_GetSysTime(stamp);
        DWORD now = GAM_StampToSec(stamp);
        if (now > last && now - last < 0x15180)
            return;
    }
    req.m_0 = GAM_CreateEvent(0);
    if (!req.m_0)
        return;
    DWORD tid;
    if (!CreateThread(0, 0, (LPTHREAD_START_ROUTINE)GAM_UpdateThread, &req, 0, &tid)) {
        GAM_CloseEvent(req.m_0);
        return;
    }
    tid = GAM_Wait(req.m_0, 0xffffffff);
    GAM_CloseEvent(req.m_0);
}

class c_GAM_wnd28 {
public:
    void SetFlag20(int on);                         // 0x10002a00

    int _00[0x41];
    int m_104;
};
class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
};
class c_GUI_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};
class c_GAM_tabCtl {
public:
    int Select(int key);                            // 0x10015e10
    int Deselect(int key);                          // 0x10015e80
};
struct s_GAM_hostRec {
    int _00[8];
    int m_20;
    unsigned int m_24;
    int _28;
    unsigned int m_2c;
    int _30[2];
    unsigned char m_38;
};
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
int GAM_swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x10023390
extern const unsigned short g_10207520[];
extern const unsigned short g_10208010[];
extern char g_1021e8fc[];
extern int g_1071c11c;

class c_GAM_mpWnd {
public:
    void Select(s_GAM_hostRec *e);                  // 0x100f6180

    int _00[62];
    c_GUI_hnode *m_f8;
    int _fc;
    c_GUI_hnode *m_100;
    int _104[5];
    c_GAM_tabCtl *m_118;
    int _11c[0x54];
    c_GAM_wnd28 *m_26c;
    c_GAM_wnd28 *m_270;
    c_GAM_wnd28 *m_274;
    c_GAM_wnd28 *m_278;
    int _27c[0x85];
    int m_490;
    int _494[0x22];
    int m_51c;
    int m_520;
    int _524[0xb];
    int m_550;
    int _554[3];
    s_GAM_hostRec *m_560;
};

// FUNCTION: GAME 0x100f6180
void c_GAM_mpWnd::Select(s_GAM_hostRec *e)
{
    int f = m_490;
    m_560 = e;
    if (e && e->m_20 == g_1071c11c && (e->m_38 & 1)) {
        m_278->SetFlag20(0);
        m_274->SetFlag20(f);
        m_270->SetFlag20(f);
    } else {
        m_278->SetFlag20(f);
        m_274->SetFlag20(0);
        m_270->SetFlag20(0);
        if (e) {
            unsigned short buf[0x20];
            if (e->m_24)
                GAM_swprintf(buf, g_10208010, WTXT_Get(0x1907), e->m_2c / 100, e->m_2c % 100, e->m_24);
            else
                GAM_swprintf(buf, g_10207520, WTXT_Get(0x1907), e->m_2c / 100, e->m_2c % 100);
            ((c_GAM_wndText *)m_278)->SetTextW(buf);
        } else {
            ((c_GAM_wndText *)m_278)->SetTextA(g_1021e8fc);
        }
    }
    int on = 1;
    if (e) {
        if ((e->m_38 & 1) && !m_274->m_104)
            on = 0;
        if (e->m_20 != g_1071c11c)
            on = 0;
    } else {
        on = 0;
    }
    m_f8->SetHidden(on);
    if (e) {
        if (m_51c != -1)
            m_118->Select(m_51c);
        if (m_520 != -1)
            m_118->Select(m_520);
    } else {
        if (m_51c != -1)
            m_118->Deselect(m_51c);
        if (m_520 != -1)
            m_118->Deselect(m_520);
    }
    if (m_550 == 4) {
        if (e && !(e->m_38 & 0x10))
            m_100->SetHidden(1);
        else
            m_100->SetHidden(0);
    }
}

class c_GUI_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};
int GAM_Round(float x);                             // 0x10023d80

struct s_GAM_rc { int x, y, w, h; };

class c_GAM_modDlg {
public:
    void Func_100f7d60();                           // 0x100f7d60

    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    c_GUI_styleR *m_20;
    int _24[0x3b];
    s_GAM_rc m_110;
    s_GAM_rc m_120;
    s_GAM_rc m_130;
    s_GAM_rc m_140;
    s_GAM_rc m_150;
    s_GAM_rc m_160;
    s_GAM_rc m_170;
    s_GAM_rc m_180;
    int _190[2];
    int m_198;
    float m_19c;
};

// FUNCTION: GAME 0x100f7d60
void c_GAM_modDlg::Func_100f7d60()
{
    int fh;
    m_20->GetMetric(0x16, &fh);
    int a, b, c, w;
    if (m_198) {
        a = 0;
        w = m_14 * 6 / 10;
        b = w - 1;
        c = m_14 - w + 1;
    } else {
        w = m_14 * 6 / 10;
        a = m_14 - w;
        b = 0;
        c = m_14 - w + 1;
    }
    m_110.x = b;
    m_110.y = 0;
    m_110.w = c;
    int h = GAM_Round((float)c / m_19c);
    m_110.h = h;
    m_140.x = 0;
    m_140.y = m_18 - fh * 4 + 3;
    m_140.w = m_14;
    m_140.h = fh;
    m_150 = m_140;
    m_150.y += fh - 1;
    m_120 = m_150;
    m_120.y += m_150.h - 1;
    m_130 = m_120;
    m_130.y += m_120.h - 1;
    m_160.x = b;
    m_160.y = m_110.y + h - 1;
    m_160.w = c;
    m_160.h = m_140.y - m_160.y + 1;
    m_180.x = a;
    m_180.y = 0;
    m_180.w = w;
    m_180.h = m_140.y + 1;
}
