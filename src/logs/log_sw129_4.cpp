// logs.dll: dialog procedure of the configuration dialog (COM_cfg_menu).
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

struct s_CfgFile {
    char m_cur[0x898];          // +0x00
    char m_dir[0x64];           // +0x898
    char m_mask[0x64];          // +0x8fc
};

struct s_CfgCombo {
    short m_sel;                // +0x00
    short m_02[2];              // +0x02
    char m_item[1][100];        // +0x06
};

struct s_CfgInt {
    int m_val;                  // +0x00
    int m_def;                  // +0x04
    int m_min;                  // +0x08
    int m_max;                  // +0x0c
};

struct s_CfgFloat {
    float m_val;                // +0x00
    float m_def;                // +0x04
    float m_min;                // +0x08
    float m_max;                // +0x0c
};

struct s_INP_UniControl {
    unsigned char m_dev[2];     // +0x00
    unsigned char m_key[2];     // +0x02
};

struct s_CfgEntry {
    char m_text[0x20];          // +0x00
    char m_name[0x20];          // +0x20
    short m_type;               // +0x40
    void *m_data;               // +0x44
    unsigned char m_level;      // +0x48
    unsigned char m_nChild;     // +0x49
    unsigned char m_open;       // +0x4a
    short *m_child;             // +0x4c
};

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e)
    virtual void e4(); virtual void e5();
    virtual int IsFullscreen();     // +0x58
    virtual void PrepareDialog();   // +0x5c
    virtual HWND GetHWnd();         // +0x60
    virtual HINSTANCE GetInstance(); // +0x64
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;
extern s_CfgEntry g_1024b3c8[100];
extern short g_1024d314[];
extern OPENFILENAME g_1024b378;
extern char g_10174ef0[];
extern int g_1024b250;
extern char *g_1024b254;
extern int g_1024b258;
extern int g_1024b364;
extern int g_1024d310;
extern int g_1024d3dc;
extern char g_1024b260[];
extern char g_1024d3e8[];
extern void (*g_1024d308)();

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_message(char *fmt, ...); // 0x101383a0
void LG(ulong level, char *fmt, ...); // 0x10138220
void INP_Clear(int block); // 0x101378a0
int BF_FileExist(char *name); // 0x1001c750
FILE *fopen_safe(const char *name, const char *mode); // 0x10138230
int fclose_safe(FILE *f); // 0x10138370
int INP_UC_GetName(s_INP_UniControl *uc, ulong k, char *buf, ulong n); // 0x10136da0
int INP_UC_Set(s_INP_UniControl *uc, ulong k); // 0x10136c50
int INP_GetMouseExclusive(); // 0x101377a0
void INP_MouseSwitchCoopMode(int on); // 0x101377b0
void COM_INFW_SetText(char *fmt, ...); // 0x10138850
void LOG_100e8a60(); // 0x100e8a60
int LOG_10031bd0(char *name); // 0x10031bd0
void LOG_10032510(short i, char *name); // 0x10032510

#define TBM_GETPOS 0x400
#define TBM_SETPOS 0x405
#define TBM_SETRANGEMIN 0x407
#define TBM_SETRANGEMAX 0x408

#define ID_LIST 0x41f
#define ID_EDIT 0x420
#define ID_SLIDER 0x421
#define ID_COMBO 0x3e8
#define ID_424 0x424
#define ID_APPLY 0x3ef

struct s_CfgColor {
    short m_r, m_g, m_b;
};

extern short g_1024b248;            // entry of the selected line
extern short g_1024d3e4;            // what the edit field holds: 0 int, 1 float, 2 string
extern short g_1024d408;            // entry of the selected file line
extern int g_1024d41c;              // entry under the caret
extern s_CfgInt *g_1024d410;
extern int *g_1024b25c;
extern s_CfgFloat *g_1024d414;
extern float *g_1024b240;
extern s_CfgColor *g_1024b244;
extern short *g_1024d3e0;           // red
extern short *g_1024b36c;           // green
extern short *g_1024d30c;           // blue
extern char *g_1024b374;
extern char *g_1024b368;
extern char *g_1024b24c;
extern s_CfgCombo *g_1024b370;
extern s_CfgCombo *g_1024b3c4;
extern s_INP_UniControl *g_1024d418;

void LOG_100302e0(HWND list, short i); // 0x100302e0
void LOG_10030360(HDC dc, int x, int y); // 0x10030360
void LOG_10030430(HDC dc, int x, int y); // 0x10030430
void LOG_100304e0(s_INP_UniControl *uc); // 0x100304e0
void LOG_10032ad0(char *name); // 0x10032ad0
extern "C" char *__cdecl _itoa(int v, char *buf, int radix); // 0x1015eb4c

static inline void CFG_Release()
{
    for (int i = 0; i < 100; i++) {
        FREE(g_1024b3c8[i].m_data);
        FREE(g_1024b3c8[i].m_child);
    }
    memset(g_1024b3c8, 0, 100 * sizeof(s_CfgEntry));
}

static __forceinline void FillList(HWND list)
{
    SendMessage(list, LB_RESETCONTENT, 0, 0);
    for (int i = 0; i < 100; i++) {
        s_CfgEntry *e = &g_1024b3c8[i];
        if (e->m_text[0] && !e->m_level) {
            int k = SendMessage(list, LB_ADDSTRING, 0, (LPARAM)e->m_text);
            SendMessage(list, LB_SETITEMDATA, k, i);
            if (e->m_nChild && e->m_open)
                for (short j = 0; j < e->m_nChild; j++)
                    LOG_100302e0(list, e->m_child[j]);
        }
    }
}

static __forceinline void Hide(HWND list, int id)
{
    SetWindowPos(GetDlgItem(list, id), 0, -1000, -1000, 0, 0, SWP_NOSIZE);
}

static __forceinline void SelectCaret(HWND list, char *text)
{
    strcpy(text, g_1024b3c8[g_1024d41c].m_text);
    SendMessage(list, LB_SELECTSTRING, 0, (LPARAM)text);
}

static __forceinline void DrawColor(DRAWITEMSTRUCT *d, RECT *rc)
{
    HBRUSH br = CreateSolidBrush(0);
    SetRect(rc, 0x7e, d->rcItem.top + 1, 0x92, d->rcItem.bottom - 2);
    FillRect(d->hDC, rc, br);
    br = CreateSolidBrush(RGB(g_1024b244->m_r, g_1024b244->m_g, g_1024b244->m_b));
    SetRect(rc, 0x7f, d->rcItem.top + 2, 0x91, d->rcItem.bottom - 3);
    FillRect(d->hDC, rc, br);
    DeleteObject(br);
}

static __forceinline BOOL LoadDlg(HWND wnd, char *filter, char *ext, char *dir, char *file)
{
    g_1024b378.lStructSize = sizeof(OPENFILENAME);
    g_1024b378.hInstance = 0;
    g_1024b378.lpstrCustomFilter = 0;
    g_1024b378.nMaxCustFilter = 0;
    g_1024b378.nFilterIndex = 0;
    g_1024b378.nMaxFile = 0x104;
    g_1024b378.nMaxFileTitle = 0x200;
    g_1024b378.lpstrFileTitle = g_10174ef0;
    g_1024b378.Flags = 0xc;
    g_1024b378.nFileOffset = 0;
    g_1024b378.nFileExtension = 0;
    g_1024b378.lCustData = 0;
    g_1024b378.lpfnHook = 0;
    g_1024b378.lpTemplateName = 0;
    g_1024b378.hwndOwner = wnd;
    g_1024b378.lpstrFile = file;
    g_1024b378.lpstrFilter = filter;
    g_1024b378.lpstrDefExt = ext;
    g_1024b378.lpstrInitialDir = dir;
    int r = GetOpenFileName(&g_1024b378); // 0x1014ffd6
    INP_Clear(1);
    return r;
}

// STUB: LOGS 0x100305b0 registers and stack slots of a 5 kB window procedure; every reached branch equal in emutest, list double click and drawing of types 3-7 only partly reached
BOOL CALLBACK LOG_100305b0(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    char item[1000], name2[1000], text[1000], cwd[1000], buf[1000];
    char name[260];
    HWND list = GetDlgItem(h, ID_LIST);
    HWND wnd;
    int i;

    switch (msg) {
    case WM_MEASUREITEM:
        ((MEASUREITEMSTRUCT *)l)->itemHeight = 0x14;
        return 1;

    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *d = (DRAWITEMSTRUCT *)l;
        RECT rc;
        TEXTMETRIC tm;
        HBRUSH br;
        int edit, combo, slider, f424;
        if (d->itemID == -1)
            return 0;
        if (d->itemAction == 0 || d->itemAction > 2)
            return 1;
        if (d->itemState & ODS_SELECTED)
            edit = combo = slider = f424 = 0;
        int idx = SendMessage(d->hwndItem, LB_GETITEMDATA, d->itemID, 0);
        if (d->itemState & ODS_SELECTED)
            g_1024b248 = idx;
        if (d->itemState & ODS_SELECTED && idx != -1)
            br = CreateSolidBrush(0xffffff);
        else
            br = CreateSolidBrush(0xdcdcdc);
        SetRect(&rc, d->rcItem.left, d->rcItem.top, d->rcItem.right, d->rcItem.bottom);
        FillRect(d->hDC, &rc, br);
        DeleteObject(br);
        if (idx == -1)
            return 1;
        SendMessage(d->hwndItem, LB_GETTEXT, d->itemID, (LPARAM)item);
        GetTextMetrics(d->hDC, &tm);
        int y = (d->rcItem.bottom - tm.tmHeight + d->rcItem.top) / 2;
        s_CfgEntry *e = &g_1024b3c8[idx];
        int x = (e->m_level - (e->m_nChild == 0)) * 20;
        SetBkMode(d->hDC, TRANSPARENT);
        TextOut(d->hDC, x + 20, y, e->m_text, strlen(e->m_text));
        if (e->m_nChild) {
            if (e->m_open)
                LOG_10030430(d->hDC, x, d->rcItem.top);
            else
                LOG_10030360(d->hDC, x, d->rcItem.top);
        }
        br = CreateSolidBrush(0);
        SetRect(&rc, x + 18, d->rcItem.bottom - 1, d->rcItem.right, d->rcItem.bottom);
        FillRect(d->hDC, &rc, br);
        SetRect(&rc, x + 18, d->rcItem.top - 1, d->rcItem.right, d->rcItem.top);
        FillRect(d->hDC, &rc, br);
        SetRect(&rc, x + 18, d->rcItem.top, x + 19, d->rcItem.bottom);
        FillRect(d->hDC, &rc, br);
        if (e->m_type) {
            SetRect(&rc, 0x78, d->rcItem.top, 0x79, d->rcItem.bottom);
            FillRect(d->hDC, &rc, br);
        }
        DeleteObject(br);

        char *out = 0;
        if (d->itemState & ODS_SELECTED) {
            switch (e->m_type) {
            case 1:
                g_1024d410 = (s_CfgInt *)e->m_data;
                g_1024b25c = (int *)g_1024d410;
                g_1024d3e4 = 0;
                wnd = GetDlgItem(list, ID_EDIT);
                edit = 1;
                MoveWindow(wnd, d->rcItem.left + 0x7b, d->rcItem.top, 0x32, 0x14, 1);
                SetDlgItemInt(list, ID_EDIT, g_1024d410->m_val, 1);
                wnd = GetDlgItem(list, ID_SLIDER);
                slider = 1;
                MoveWindow(wnd, d->rcItem.left + 0xba, d->rcItem.top + 1, 0x3c, 0x12, 1);
                SendMessage(wnd, TBM_SETRANGEMAX, 1, g_1024d410->m_max);
                SendMessage(wnd, TBM_SETRANGEMIN, 1, g_1024d410->m_min);
                SendMessage(wnd, TBM_SETPOS, 1, g_1024d410->m_val);
                break;
            case 2:
                g_1024d414 = (s_CfgFloat *)e->m_data;
                g_1024b240 = (float *)g_1024d414;
                g_1024d3e4 = 1;
                wnd = GetDlgItem(list, ID_EDIT);
                edit = 1;
                MoveWindow(wnd, d->rcItem.left + 0x7b, d->rcItem.top, 0x32, 0x14, 1);
                sprintf(buf, "%5.5f", g_1024d414->m_val);
                SetDlgItemText(list, ID_EDIT, buf);
                wnd = GetDlgItem(list, ID_SLIDER);
                slider = 1;
                MoveWindow(wnd, d->rcItem.left + 0xba, d->rcItem.top + 1, 0x3c, 0x12, 1);
                SendMessage(wnd, TBM_SETRANGEMAX, 1, (int)(g_1024d414->m_max * 1000.0f));
                SendMessage(wnd, TBM_SETRANGEMIN, 1, (int)(g_1024d414->m_min * 1000.0f));
                SendMessage(wnd, TBM_SETPOS, 1, (int)(g_1024d414->m_val * 1000.0f));
                break;
            case 3:
                g_1024b244 = (s_CfgColor *)e->m_data;
                DrawColor(d, &rc);
                g_1024d3e0 = &g_1024b244->m_r;
                g_1024b36c = &g_1024b244->m_g;
                g_1024d30c = &g_1024b244->m_b;
                break;
            case 4:
                g_1024b374 = (char *)e->m_data;
                g_1024b368 = g_1024b374;
                g_1024d3e4 = 2;
                wnd = GetDlgItem(list, ID_EDIT);
                edit = 1;
                SetDlgItemText(list, ID_EDIT, g_1024b374);
                MoveWindow(wnd, d->rcItem.left + 0x7b, d->rcItem.top, d->rcItem.right - d->rcItem.left - 0x7e, 0x14, 0);
                break;
            case 5:
                g_1024b24c = (char *)e->m_data;
                g_1024d408 = idx;
                out = g_1024b24c;
                break;
            case 6:
                g_1024b370 = (s_CfgCombo *)e->m_data;
                g_1024b3c4 = g_1024b370;
                wnd = GetDlgItem(list, ID_COMBO);
                combo = 1;
                MoveWindow(wnd, d->rcItem.left + 0x7c, d->rcItem.top, d->rcItem.right - d->rcItem.left - 0x7e, 0x14, 1);
                while (SendMessage(wnd, CB_DELETESTRING, 0, 0) > 0)
                    ;
                for (i = 0; i < g_1024b370->m_02[1]; i++)
                    SendMessage(wnd, CB_ADDSTRING, 0, (LPARAM)g_1024b370->m_item[i]);
                SendMessage(wnd, CB_SETCURSEL, g_1024b370->m_sel, 0);
                break;
            case 7:
                goto key;
            }
        } else {
            switch (e->m_type) {
            case 1:
                g_1024d410 = (s_CfgInt *)e->m_data;
                if (g_1024d410->m_val > g_1024d410->m_max)
                    g_1024d410->m_val = g_1024d410->m_max;
                if (g_1024d410->m_val < g_1024d410->m_min)
                    g_1024d410->m_val = g_1024d410->m_min;
                _itoa(g_1024d410->m_val, buf, 10);
                out = buf;
                break;
            case 2:
                g_1024d414 = (s_CfgFloat *)e->m_data;
                if (g_1024d414->m_val > g_1024d414->m_max)
                    g_1024d414->m_val = g_1024d414->m_max;
                if (g_1024d414->m_val < g_1024d414->m_min)
                    g_1024d414->m_val = g_1024d414->m_min;
                sprintf(buf, "%5.5f", g_1024d414->m_val);
                out = buf;
                break;
            case 3:
                g_1024b244 = (s_CfgColor *)e->m_data;
                DrawColor(d, &rc);
                break;
            case 4:
                out = g_1024b374 = (char *)e->m_data;
                break;
            case 5:
                out = g_1024b24c = (char *)e->m_data;
                break;
            case 6:
                g_1024b370 = (s_CfgCombo *)e->m_data;
                out = g_1024b370->m_item[g_1024b370->m_sel];
                break;
            case 7:
            key:
                g_1024d418 = (s_INP_UniControl *)e->m_data;
                INP_UC_GetName(g_1024d418, 0, name, 0x103);
                out = name;
                if (g_1024d418->m_dev[1]) {
                    INP_UC_GetName(g_1024d418, 1, name2, 0x103);
                    sprintf(buf, "%s & %s", name, name2);
                    out = buf;
                }
                break;
            }
        }
        if (out)
            TextOut(d->hDC, 0x7e, y, out, strlen(out));
        if (d->itemState & ODS_SELECTED) {
            if (!edit)
                Hide(list, ID_EDIT);
            if (!combo)
                Hide(list, ID_COMBO);
            if (!slider)
                Hide(list, ID_SLIDER);
            if (!f424)
                Hide(list, ID_424);
        }
        return 1;
    }

    case WM_INITDIALOG: {
        char title[64];
        FillList(list);
        SelectCaret(list, cwd);
        SetFocus(list);
        SendMessage(list, LB_SETCURSEL, 0, 0);
        SetParent(GetDlgItem(h, ID_EDIT), list);
        SetParent(GetDlgItem(h, ID_SLIDER), list);
        SetParent(GetDlgItem(h, ID_COMBO), list);
        SetParent(GetDlgItem(h, ID_424), list);
        Hide(list, ID_EDIT);
        Hide(list, ID_COMBO);
        Hide(list, ID_SLIDER);
        Hide(list, ID_424);
        sprintf(title, "%s : %s Properties", "Ptero-Engine-II", g_1024d3e8);
        SetWindowText(h, title);
        return 1;
    }

    case WM_HSCROLL: {
        GetDlgItem(list, ID_EDIT);
        int pos = SendMessage((HWND)l, TBM_GETPOS, 0, 0);
        switch (g_1024d3e4) {
        case 0:
            SetDlgItemInt(list, ID_EDIT, pos, 1);
            *g_1024b25c = pos;
            return 0;
        case 1: {
            float v = pos * 0.001f;
            sprintf(buf, "%5.5f", v);
            SetDlgItemText(list, ID_EDIT, buf);
            *g_1024b240 = v;
            return 0;
        }
        }
        break;
    }

    case WM_COMMAND:
        switch (LOWORD(w)) {
        case ID_COMBO: {
            int k = SendMessage(GetDlgItem(list, ID_COMBO), CB_GETCURSEL, 0, 0);
            if (k == -1)
                break;
            g_1024b3c4->m_sel = k;
            return 0;
        }
        case IDOK:
            LOG_10032ad0(g_1024b260);
            g_1024d308();
        case IDCANCEL:
            CFG_Release();
            if (g_1036f8a0->IsFullscreen()) {
                DestroyWindow(h);
                return 1;
            }
            EndDialog(h, 1);
            return 1;
        case ID_APPLY:
            LOG_10032ad0(g_1024b260);
            g_1024d308();
            return 0;
        case ID_EDIT:
            switch (g_1024d3e4) {
            case 0: {
                BOOL ok;
                int v = GetDlgItemInt(list, ID_EDIT, &ok, 1);
                if (!ok)
                    break;
                SendMessage(GetDlgItem(list, ID_SLIDER), TBM_SETPOS, 1, v);
                *g_1024b25c = v;
                return 0;
            }
            case 1: {
                GetDlgItemText(list, ID_EDIT, buf, 900);
                float v = (float)atof(buf);
                SendMessage(GetDlgItem(list, ID_SLIDER), TBM_SETPOS, 1, (int)(v * 1000.0f));
                *g_1024b240 = v;
                return 0;
            }
            case 2:
                GetDlgItemText(list, ID_EDIT, buf, 900);
                strcpy(g_1024b368, buf);
                return 0;
            }
            break;
        case ID_LIST: {
            g_1024d41c = SendMessage(list, LB_GETITEMDATA, SendMessage(list, LB_GETCARETINDEX, 0, 0), 0);
            if (HIWORD(w) != LBN_DBLCLK)
                break;
            int k = SendMessage(list, LB_GETCARETINDEX, 0, 0);
            if (k < 0)
                break;
            s_CfgEntry *e = &g_1024b3c8[SendMessage(list, LB_GETITEMDATA, k, 0)];
            if (e->m_nChild) {
                e->m_open = 1 - e->m_open;
                FillList(list);
                SelectCaret(list, cwd);
                break;
            }
            switch (e->m_type) {
            case 3: {
                COLORREF cust[16];
                CHOOSECOLOR cc;
                for (i = 0; i < 16; i++)
                    cust[i] = 0xffffff;
                COLORREF col = RGB(*g_1024d3e0, *g_1024b36c, *g_1024d30c);
                memset(&cc, 0, sizeof(cc));
                cc.lStructSize = sizeof(cc);
                cc.hwndOwner = h;
                cc.rgbResult = col;
                cc.lpCustColors = cust;
                cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                if (ChooseColor(&cc)) { // 0x1014ffdc
                    *g_1024d3e0 = GetRValue(cc.rgbResult);
                    *g_1024b36c = GetGValue(cc.rgbResult);
                    *g_1024d30c = GetBValue(cc.rgbResult);
                    SelectCaret(list, text);
                }
                break;
            }
            case 5: {
                s_CfgFile *f = (s_CfgFile *)g_1024b3c8[g_1024d408].m_data;
                g_1024b24c = f->m_cur;
                buf[0] = 0;
                if (!LoadDlg(h, f->m_cur + 0x7d0, f->m_mask, f->m_dir, buf))
                    break;
                cwd[0] = 0;
                GetCurrentDirectory(1000, cwd);
                // name relative to the current directory
                for (i = 0; cwd[i] == buf[i] && cwd[i]; i++)
                    ;
                i++;
                strcpy(cwd, buf);
                buf[0] = 0;
                for (k = 0; cwd[i]; k++, i++)
                    buf[k] = cwd[i];
                buf[k] = 0;
                strcpy(g_1024b24c, buf);
                SelectCaret(list, text);
                SetFocus(list);
                return 0;
            }
            case 7:
                LOG_100304e0((s_INP_UniControl *)e->m_data);
                SelectCaret(list, cwd);
                SetFocus(list);
                return 0;
            }
            break;
        }
        }
        break;
    }
    return 0;
}
