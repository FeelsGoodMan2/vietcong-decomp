#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_WPOS_Get(unsigned long id, RECT *r, unsigned long *v);
void ED_ChangeMode(unsigned long mode, int a);

HBITMAP ED_LoadBmp(char *name, int a, int b, int c);    // 0x1005c1a0
BOOL CALLBACK ED_ToolbarDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1005be10
void GAM_1005bb20();                                    // 0x1005bb20

struct s_ED_regVal { unsigned long m_0; char m_4[0x24]; };
struct s_ED_opts66 {
    int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
    int _2c[3];
};

class c_GAM_drv66t {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void GetOpts(s_ED_opts66 *o);   // +0x30
    virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual HWND GetWnd();                  // +0x60
    virtual HINSTANCE GetInstance();        // +0x64
};
extern c_GAM_drv66t *g_1077748c;
extern int g_107790a4;
extern int g_107790a8;
extern HWND g_10395708, g_1039570c;
extern unsigned int g_10395710;
extern unsigned int g_10395714;
extern int g_10395718;
extern int g_1039571c;
extern unsigned int g_10395720;
extern int g_10395724[];
extern int g_10395728;
extern int g_1039572c;
extern int g_10395730;
extern int g_10395734;
extern HIMAGELIST g_103957ec;
extern s_ED_regVal g_1054cfc4[22];
extern unsigned int g_106ab768;
extern int g_106ab774;

// FUNCTION: GAME 0x1005c3d0
void ED_OnTexWinClosed()
{
    char size[3];
    if (!g_107790a4)
        strcpy(size, "16");
    else
        strcpy(size, "24");
    char path[256];
    sprintf(path, "dev\\editor\\main_%s.bmp", size);
    if (!BF_FileExist(path))
        return;
    unsigned int w, h;
    HBITMAP bmp = ED_LoadBmp(path, (int)&w, (int)&h, 0);
    if (!bmp)
        COM_message("cannot load: %s", path);
    g_10395714 = h;
    g_10395710 = w / g_10395714;
    g_10395718 = g_10395714 + 7;
    g_1039571c = g_10395714 + 6;
    g_10395720 = 5;
    g_10395724[0] = 2;
    g_10395728 = 0xf;
    g_1039572c = 0x12;
    g_10395730 = 0x17;
    g_10395734 = 0x1b;
    CreateDialogParamA(g_1077748c->GetInstance(), "IDD_ED_TOOLBAR", g_1077748c->GetWnd(), ED_ToolbarDlg, 0);
    ShowWindow(g_10395708, 5);
    TBBUTTON tb[100];
    for (unsigned int i = 0; i < g_10395710; i++) {
        tb[i].iBitmap = i;
        tb[i].idCommand = 0x9d08 + i;
        tb[i].fsState = TBSTATE_ENABLED;
        tb[i].fsStyle = 0;
        switch (i) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            tb[i].fsStyle = 6;
            break;
        case 13:
        case 14:
        case 15:
        case 20:
        case 21:
        case 22:
            tb[i].fsStyle = 2;
            break;
        }
        tb[i].dwData = i;
        tb[i].iString = 0;
    }
    g_1039570c = CreateToolbarEx(g_10395708, 0x40008300, 0x86, g_10395710, 0, 0, tb, g_10395710, g_10395714, g_10395714, g_10395710 * g_10395714, g_10395714, sizeof(TBBUTTON));
    g_103957ec = ImageList_Create(g_10395714, g_10395714, 0x19, g_10395710, g_10395710);
    sprintf(path, "dev\\editor\\main_%sa.bmp", size);
    HBITMAP mask = ED_LoadBmp(path, (int)&w, (int)&h, 0);
    if (ImageList_Add(g_103957ec, bmp, mask) == -1)
        COM_message("shit!");
    SendMessageA(g_1039570c, TB_SETIMAGELIST, 0, (LPARAM)g_103957ec);
    DeleteObject(bmp);
    DeleteObject(mask);
    SendMessageA(g_1039570c, TB_AUTOSIZE, 0, 0);
    ShowWindow(g_1039570c, 5);
    RECT wp;
    COM_WPOS_Get(4, &wp, 0);
    if (!wp.left && !wp.right)
        GetWindowRect(g_10395708, &wp);
    int cx;
    int cy;
    if (!g_107790a8) {
        cy = g_1039571c;
        cx = g_10395718 * g_10395710 + g_10395720 * 8;
    }
    else {
        cy = g_1039571c * g_10395710;
        cx = g_10395718;
        cy += g_10395720 * 5;
    }
    RECT r;
    GetWindowRect(g_10395708, &r);
    int ww = r.right - r.left;
    int wh = r.bottom - r.top;
    GetClientRect(g_10395708, &r);
    SetWindowPos(g_10395708, 0, wp.left, wp.top, (r.left - r.right) + ww + cx, (r.top - r.bottom) + wh + cy + 4, 0);
    TBBUTTON sep;
    sep.iBitmap = 0;
    sep.idCommand = 0;
    sep.fsState = TBSTATE_ENABLED;
    sep.fsStyle = TBSTYLE_SEP;
    sep.dwData = 0;
    sep.iString = 0;
    for (unsigned int j = 0; j < g_10395720; j++)
        SendMessageA(g_1039570c, TB_INSERTBUTTONA, g_10395724[j], (LPARAM)&sep);
    ED_ChangeMode(g_106ab768, 1);
    if (g_1039570c)
        SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d16, g_106ab774 == 1);
    s_ED_opts66 o;
    g_1077748c->GetOpts(&o);
    g_1054cfc4[0].m_0 = o.m_4;
    g_1054cfc4[4].m_0 = o.m_10 == 0;
    g_1054cfc4[1].m_0 = o.m_c == 0;
    g_1054cfc4[5].m_0 = o.m_14 == 0;
    g_1054cfc4[6].m_0 = o.m_18 == 0;
    g_1054cfc4[14].m_0 = o.m_1c == 0;
    g_1054cfc4[7].m_0 = o.m_20 == 0;
    g_1054cfc4[8].m_0 = o.m_24 == 0;
    g_1054cfc4[3].m_0 = o.m_28 == 0;
    if (g_1039570c)
        SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1d, g_1054cfc4[4].m_0 == 0);
    GAM_1005bb20();
}
