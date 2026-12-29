// Editor, swarm part 2/2: rectangle and ray selection, dialogs, tree view helpers, editor settings.
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_NOD;
class c_REN_Bbox;
class c_POS;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) s_NOD *COM_BES_GetLodDummyLOD(s_NOD *n);
__declspec(dllimport) int REN_Bbox_IsIn2DRect(c_REN_Bbox *b, c_POS *p, int x, int y, int x2, int y2);
__declspec(dllimport) int BES_NOD_IsNoLowDstr(s_NOD *n);
__declspec(dllimport) float BES_NOD_LineIntersectCfaces(s_NOD *n, c_Vector3 *a, c_Vector3 *b, c_Vector3 *out);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) int BES_LoadPreview(char *name, char *out);
__declspec(dllimport) void BES_RenderNOD(s_NOD *n, unsigned long f);
__declspec(dllimport) void COM_WPs_RenderWays();
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();

class c_ED_drv {
public:
    VT10(0) VT10(1)
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_ED_drv *g_1077748c;
extern HANDLE g_1077774c;

struct s_ED_s48 { int _00[3]; c_REN_Bbox *m_c; };
struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
    unsigned char m_8;
    int _0c[15];
    s_ED_s48 *m_48;
    int _4c;
    int m_50;
    int m_54;
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};
struct s_ED_slot { int _00[2]; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;

int ED_NodeIsHidden(s_NOD *n);                      // 0x100430b0

struct s_ED_pick { s_NOD *m_0; s_NOD *m_4; };
struct s_ED_pickRect { int _00; int m_4, m_8, m_c, m_10; };
struct s_ED_pickList {
    void Add(s_NOD *n)
    {
        if (m_4 == m_8) {
            s_ED_pick *p = (s_ED_pick *)HeapAlloc(g_1077774c, 0, (m_8 + 50) * sizeof(s_ED_pick));
            if (m_c) {
                memcpy(p, m_c, m_8 * sizeof(s_ED_pick));
                if (m_c) {
                    HeapFree(g_1077774c, 0, m_c);
                    m_c = 0;
                }
            }
            m_c = p;
            m_8 += 50;
        }
        if (n && n->m_58 & 8)
            n = 0;
        m_c[m_4].m_0 = m_10;
        m_c[m_4].m_4 = n;
        m_4++;
    }
    s_ED_pickRect *m_0;
    unsigned int m_4;
    unsigned int m_8;
    s_ED_pick *m_c;
    s_NOD *m_10;
};

// FUNCTION: GAME 0x10043330
void ED_PickRect(s_NOD *n, s_ED_pickList *l)
{
    if (n->m_7c == 0x12) {
        n = COM_BES_GetLodDummyLOD(n);
        if (!n)
            return;
    }
    if (n->m_7c != 5 && !ED_NodeIsHidden(n) && !(n->m_58 & 0x10) && n->m_48 && n->m_4
        && REN_Bbox_IsIn2DRect(n->m_48->m_c, n->m_4, l->m_0->m_4, l->m_0->m_8, l->m_0->m_c, l->m_0->m_10))
        l->Add(n);
    for (unsigned int i = 0; i < n->m_68; i++)
        if (BES_NOD_IsNoLowDstr(n->m_6c[i]) && !(n->m_6c[i]->m_58 & 0x800008))
            ED_PickRect(n->m_6c[i], l);
}

inline int ED_IsInSel(s_NOD *n)
{
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_NOD *s = g_1022fc9c[i].m_4 ? g_1022fc9c[i].m_4 : g_1022fc94[g_1022fc9c[i].m_0]->m_8;
        s_NOD *p = n;
        do {
            if (p == s)
                return 1;
            p = p->m_0;
        } while (p);
    }
    return 0;
}

// FUNCTION: GAME 0x100435d0
void ED_PickRay(s_NOD *n, c_Vector3 *a, c_Vector3 *b, float *best, s_NOD **hit, c_Vector3 *pos, int only, int except)
{
    c_Vector3 p;
    if (n->m_7c == 0x12) {
        n = COM_BES_GetLodDummyLOD(n);
        if (!n)
            return;
    }
    if (n->m_7c != 5 && !ED_NodeIsHidden(n) && !(n->m_58 & 0x10)) {
        if (only == 1) {
            if (!ED_IsInSel(n))
                goto kids;
        } else if (except == 1) {
            if (ED_IsInSel(n))
                goto kids;
        }
        float d = BES_NOD_LineIntersectCfaces(n, a, b, &p);
        if (d - 0.0001f < *best) {
            *best = d;
            *hit = n;
            if (pos)
                *pos = p;
        }
    }
kids:
    for (unsigned int i = 0; i < n->m_68; i++)
        if (BES_NOD_IsNoLowDstr(n->m_6c[i]) && !(n->m_6c[i]->m_58 & 0x800008))
            ED_PickRay(n->m_6c[i], a, b, best, hit, pos, only, except);
}

extern OPENFILENAMEA g_10226e70;

// FUNCTION: GAME 0x10038190
BOOL ED_AskPipFile(int open, char *name, int flags)
{
    memset(&g_10226e70, 0, sizeof(g_10226e70));
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II PIP (*.pip)\0*.pip\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = name;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = "snd\\exports";
    g_10226e70.lpstrTitle = 0;
    g_10226e70.Flags = flags;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "pip";
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = 0;
    g_10226e70.lpTemplateName = 0;
    BOOL r;
    if (open == 1)
        r = GetOpenFileNameA(&g_10226e70);
    else
        r = GetSaveFileNameA(&g_10226e70);
    INP_Clear(1);
    return r;
}

extern int g_106a2bf8[10];
extern int g_106a2c20, g_106a2c24, g_106a2c28, g_106a2c2c, g_106a2c30, g_106a2c34, g_106a2c38, g_106a2c3c, g_106a2c40, g_106a2c44, g_106a2c48;
extern char g_1022cd40[0x100];
extern int g_1022cb18[0x17];
extern float g_101fc004;
extern int g_101fbdf8;
extern int g_101fbffc;

// FUNCTION: GAME 0x1004cc60
void ED_SaveSettings()
{
    unsigned int i;
    if (!g_106a2c48)
        return;
    SetFileAttributesA("cfg\\edit.cfg", 0x80);
    FILE *f = fopen("cfg\\edit.cfg", "wb");
    if (!f) {
        COM_message("Cannot save editor settings");
        return;
    }
    i = 8;
    fwrite(&i, 1, 4, f);
    fwrite(g_1022cd40, 1, 0x100, f);
    for (i = 0; i < 10; i++)
        fwrite(&g_106a2bf8[i], 1, 4, f);
    fwrite(&g_106a2c20, 1, 4, f);
    fwrite(&g_106a2c24, 1, 4, f);
    fwrite(&g_106a2c2c, 1, 4, f);
    fwrite(&g_106a2c28, 1, 4, f);
    fwrite(&g_106a2c30, 1, 4, f);
    fwrite(&g_106a2c34, 1, 4, f);
    fwrite(&g_106a2c38, 1, 4, f);
    int m = 0;
    for (unsigned int k = 0; k < 0x17; k++)
        if (g_1022cb18[k])
            m += 1 << k;
    i = m;
    fwrite(&i, 1, 4, f);
    g_106a2c3c = g_101fbdf8 == 0;
    g_106a2c40 = (int)(g_101fc004 * (1.0f / 60.0f));
    g_106a2c44 = g_101fbffc;
    fwrite(&g_106a2c3c, 1, 4, f);
    fwrite(&g_106a2c40, 1, 4, f);
    fwrite(&g_106a2c44, 1, 4, f);
    fclose(f);
}

extern int g_10777858;

extern int g_101fc3c4;
extern int g_1054c394;
class c_ED_rubber {
public:
    void Draw(unsigned int col);                    // 0x1004c170
    int m_0;
    int m_4, m_8, m_c, m_10;
};
extern c_ED_rubber g_1022ce78;
class c_ED_entListS {
public:
    void DrawSel(int a);                            // 0x10048ae0
};
extern c_ED_entListS g_1022fc70;
void ED_ApplySelView(int on);                       // 0x1004e690

// FUNCTION: GAME 0x1004e790
void ED_Render(int scene)
{
    if (scene) {
        unsigned int f = 0;
        if (g_10777858 == 1) {
            if (!g_1022cb18[0])
                f |= 2;
            if (!g_1022cb18[1])
                f |= 4;
            if (!g_1022cb18[2])
                f |= 8;
            if (!g_1022cb18[3])
                f |= 0x10;
            if (!g_1022cb18[12])
                f |= 0x10000;
            if (!g_1022cb18[13])
                f |= 0x20000;
            if (!g_1022cb18[14])
                f |= 0x40000;
            if (!g_1022cb18[16])
                f |= 0x80000;
            if (!g_1022cb18[4])
                f |= 0x40;
            if (!g_1022cb18[5])
                f |= 0x80;
            if (!g_1022cb18[11])
                f |= 0x8000;
            if (!g_1022cb18[7])
                f |= 0x800;
            if (!g_1022cb18[9])
                f |= 0x1000;
            if (!g_1022cb18[10])
                f |= 0x2000;
            if (!g_1022cb18[17])
                f |= 0x400000;
            if (!g_1022cb18[20])
                f |= 0x800000;
            if (!g_101fc3c4)
                f |= 0x400;
        } else
            f = 0xcffadc;
        ED_ApplySelView(1);
        if (g_1022fc90)
            BES_RenderNOD(g_1022fc90, f);
    } else {
        if (g_10777858 == 1) {
            g_1022fc70.DrawSel(0);
            if (g_1022ce78.m_0)
                g_1022ce78.Draw(0xff00ff00);
        }
        if (g_1054c394)
            COM_WPs_RenderWays();
    }
}

extern HWND g_106a1e78;
extern HWND g_106a1e7c;
extern HWND g_106a1e80;
extern HWND g_106a1e84;
extern DLGTEMPLATE *g_106a1e88[];
extern int g_106a1fa8[12];
extern int g_106a1fd8;
extern RECT g_106a1fdc;
extern int g_1054efe8;
extern int g_1054ef80;
extern int g_10226ec0;
BOOL CALLBACK ED_Dlg1(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1004f810
BOOL CALLBACK ED_Dlg2(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1004f950
BOOL CALLBACK ED_Dlg3(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10050a90
BOOL CALLBACK ED_Dlg4(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10051d40
BOOL CALLBACK ED_Dlg5(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10075660
BOOL CALLBACK ED_Dlg6(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10059ce0
BOOL CALLBACK ED_Dlg7(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1005ab30
BOOL CALLBACK ED_Dlg8(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10052650
BOOL CALLBACK ED_Dlg9(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10054850
BOOL CALLBACK ED_Dlg10(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10058180
BOOL CALLBACK ED_Dlg11(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10056450

// STUB: GAME 0x1004f110 global loaded before the hwnd store
void ED_WIN_OnSelChanged(int force)
{
    int i;
    DLGPROC p;
    if (force) {
        for (i = 0; i < 12; i++)
            if (g_106a1fa8[i] == force)
                break;
        if (i == 12) {
            COM_message("ED_WIN_OnSelChanged() failed, force_type: %s", force);
            return;
        }
        SendMessageA(g_106a1e7c, 0x130c, i, 0);
    } else
        i = SendMessageA(g_106a1e7c, 0x130b, 0, 0);
    if (g_106a1e84)
        DestroyWindow(g_106a1e84);
    switch (g_106a1fa8[i]) {
    case 1:
        p = (DLGPROC)ED_Dlg1;
        break;
    case 2:
        p = (DLGPROC)ED_Dlg2;
        break;
    case 3:
        p = (DLGPROC)ED_Dlg3;
        break;
    case 4:
        p = (DLGPROC)ED_Dlg4;
        break;
    case 5:
        p = (DLGPROC)ED_Dlg5;
        break;
    case 6:
        p = (DLGPROC)ED_Dlg6;
        break;
    case 7:
        p = (DLGPROC)ED_Dlg7;
        break;
    case 8:
        p = (DLGPROC)ED_Dlg8;
        break;
    case 9:
        p = (DLGPROC)ED_Dlg9;
        break;
    case 10:
        p = (DLGPROC)ED_Dlg10;
        break;
    case 11:
        p = (DLGPROC)ED_Dlg11;
        break;
    default:
        return;
    }
    HWND h = g_106a1e84 = CreateDialogIndirectParamA(g_1077748c->GetInst(), g_106a1e88[g_106a1fa8[i]], g_106a1e78, p, 0);
    g_106a1fd8 = g_106a1fa8[i];
    ShowWindow(h, SW_SHOW);
}

// FUNCTION: GAME 0x1004f260
void ED_WIN_Layout()
{
    RECT r;
    if (!g_106a1e78)
        return;
    GetClientRect(g_106a1e78, &r);
    SetWindowPos(g_106a1e7c, 0, r.left, r.top + 30, r.right - r.left, r.bottom - r.top - 30, 0);
    SetWindowPos(g_106a1e80, 0, r.left + 2, r.top + 2, r.right - r.left - 2, r.top + 28, 0);
    GetWindowRect(g_106a1e78, &r);
    GetWindowRect(g_106a1e7c, &g_106a1fdc);
    SendMessageA(g_106a1e7c, 0x1328, 0, (LPARAM)&g_106a1fdc);
    g_106a1fdc.top -= r.top;
    g_106a1fdc.bottom -= r.top;
    g_106a1fdc.left -= r.left;
    g_106a1fdc.right -= r.left;
    g_106a1fdc.top -= 10;
    g_106a1fdc.right -= 10;
    g_106a1fdc.bottom -= 25;
    if (g_106a1e84)
        SetWindowPos(g_106a1e84, 0, g_106a1fdc.left, g_106a1fdc.top, g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
}

void ED_LmExport();                                 // 0x1005f5b0

// FUNCTION: GAME 0x1004f810
BOOL CALLBACK ED_Dlg1(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x419:
            g_1054efe8 = 1 - g_1054efe8;
            return 0;
        case 2:
            ED_LmExport();
            SetFocus(g_1077748c->GetWnd());
            return 0;
        case 1:
            switch (GetDlgCtrlID(GetFocus())) {
            case 0x40d:
            case 0x40e:
            case 0x40f:
            case 0x410:
            case 0x411:
            case 0x412:
            case 0x413:
            case 0x415:
            case 0x416:
            case 0x41a:
                ED_LmExport();
                break;
            }
            break;
        }
        break;
    case WM_INITDIALOG:
        if (w)
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top, g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
        CheckRadioButton(w, 0x417, 0x418, 0x417);
        CheckDlgButton(w, 0x419, g_1054efe8);
        g_1054ef80 = -1;
        if (g_1022fca0 > 0)
            SetFocus(GetDlgItem(w, 0x40d));
        else
            SetFocus(GetDlgItem(w, 0x417));
        return 0;
    }
    return 0;
}

// FUNCTION: GAME 0x1004f950
BOOL CALLBACK ED_Dlg2(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            SetFocus(g_1077748c->GetWnd());
            return 0;
        }
        break;
    case WM_INITDIALOG:
        if (w)
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top, g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
        g_10226ec0 = 1;
        SetFocus(GetDlgItem(w, 0x41a));
        return 0;
    case WM_SIZE: {
        RECT r;
        GetClientRect(w, &r);
        SetWindowPos(GetDlgItem(w, 0x41a), 0, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
        return 0;
    }
    }
    return 0;
}

extern char g_1022cc40[];

// FUNCTION: GAME 0x1004fb50
void ED_DrawPreview(HWND w)
{
    char src[0x3000];
    char img[0x3000];
    BITMAPINFO bi;
    if (BF_FileExist(g_1022cc40) && BES_LoadPreview(g_1022cc40, src)) {
        for (int i = 0; i < 64; i++)
            memcpy(img + i * 0xc0, src + (63 - i) * 0xc0, 0xc0);
    } else
        memset(img, 0xc8, sizeof(img));
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biClrImportant = 0;
    bi.bmiHeader.biClrUsed = 0;
    bi.bmiHeader.biCompression = 0;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biSizeImage = 0x3000;
    bi.bmiHeader.biWidth = 64;
    bi.bmiHeader.biHeight = 64;
    bi.bmiHeader.biXPelsPerMeter = 0;
    bi.bmiHeader.biYPelsPerMeter = 0;
    HDC dc = GetDC(GetDlgItem(w, 0x40c));
    StretchDIBits(dc, 0, 0, 64, 64, 0, 0, 64, 64, img, &bi, 0, SRCCOPY);
    ReleaseDC(GetDlgItem(w, 0x40c), dc);
}

struct s_ED_lib {
    unsigned int m_0;
    char m_4[0x40];
    char m_44[0x3e8];
    char *m_42c[1000];
    int m_13cc[1000];
    void Add(char *name);                           // 0x10067140
    void Save()
    {
        char path[0x100];
        sprintf(path, "%s\\%s.ptl", "dev\\libs", m_4);
        SetFileAttributesA(path, 0x80);
        FILE *f = fopen(path, "wb");
        if (!f) {
            COM_message("c_ED_lib::Save : %s", path);
            return;
        }
        char **p = m_42c;
        for (unsigned int i = 0; i < m_0; i++, p++)
            fwrite(*p, 1, strlen(*p) + 1, f);
        fclose(f);
    }
};
extern s_ED_lib g_10250b48;
inline void ED_LibFill(HWND w)
{
    HWND l = GetDlgItem(w, 0x42a);
    SendMessageA(l, 0x184, 0, 0);
    for (unsigned int i = 0; i < g_10250b48.m_0; i++) {
        LPARAM s = (LPARAM)g_10250b48.m_13cc[i];
        if (!s)
            s = (LPARAM)g_10250b48.m_42c[i];
        SendMessageA(l, 0x180, 0, s);
        if (g_10250b48.m_44[i])
            SendMessageA(l, 0x185, 1, i);
    }
}

extern int g_106a37c0;
BOOL CALLBACK ED_LibDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10056de0

// FUNCTION: GAME 0x1004fcf0
void ED_LibEdit(HWND w)
{
    if (!g_106a37c0)
        return;
    char *buf = (char *)HeapAlloc(g_1077774c, 0, 100000);
    buf[0] = 0;
    buf[1] = 0;
    if (!DialogBoxParamA(GetModuleHandleA(0), (LPSTR)0xc5, g_1077748c->GetWnd(), (DLGPROC)ED_LibDlg, (LPARAM)buf)) {
        if (buf)
            HeapFree(g_1077774c, 0, buf);
        return;
    }
    char tmp[0x100];
    char *p = buf;
    int i = 0;
    while (*p || p[1]) {
        tmp[i] = *p;
        if (!*p) {
            g_10250b48.Add(tmp);
            i = -1;
        }
        p++;
        i++;
    }
    tmp[i] = 0;
    g_10250b48.Add(tmp);
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    {
        char path[0x100];
        sprintf(path, "%s\\%s.ptl", "dev\\libs", g_10250b48.m_4);
        SetFileAttributesA(path, 0x80);
        FILE *f = fopen(path, "wb");
        if (!f) {
            COM_message("c_ED_lib::Save : %s", path);
        } else {
            for (unsigned int j = 0; j < g_10250b48.m_0; j++)
                fwrite(g_10250b48.m_42c[j], 1, strlen(g_10250b48.m_42c[j]) + 1, f);
            fclose(f);
        }
    }
    HWND l = GetDlgItem(w, 0x42a);
    SendMessageA(l, 0x184, 0, 0);
    for (unsigned int k = 0; k < g_10250b48.m_0; k++) {
        if (g_10250b48.m_13cc[k])
            SendMessageA(l, 0x180, 0, (LPARAM)g_10250b48.m_13cc[k]);
        else
            SendMessageA(l, 0x180, 0, (LPARAM)g_10250b48.m_42c[k]);
        if (g_10250b48.m_44[k])
            SendMessageA(l, 0x185, 1, k);
    }
}

extern int g_106a51cc, g_106a51d0, g_106a51d4, g_106a51d8, g_106a51dc, g_106a51e0, g_106a51e4, g_106a51e8;
extern float g_106a51ec, g_106a51f0, g_106a51f4, g_106a51f8, g_106a51fc, g_106a5200, g_106a5204, g_106a5208;

// FUNCTION: GAME 0x1004fef0
void ED_SnapDlgSet(HWND w)
{
    char s[0x100];
    CheckDlgButton(w, 0x419, g_106a51cc);
    CheckDlgButton(w, 0x41a, g_106a51d0);
    CheckDlgButton(w, 0x41b, g_106a51d4);
    CheckDlgButton(w, 0x420, g_106a51d8);
    CheckDlgButton(w, 0x422, g_106a51dc);
    CheckDlgButton(w, 0x424, g_106a51e0);
    CheckDlgButton(w, 0x42c, g_106a51e4);
    CheckDlgButton(w, 0x426, g_106a51e8);
    sprintf(s, "%2.1f%c", g_106a51ec, 0xb0);
    SetDlgItemTextA(w, 0x41c, s);
    sprintf(s, "%2.1f%c", g_106a51f0, 0xb0);
    SetDlgItemTextA(w, 0x41d, s);
    sprintf(s, "%2.1f%c", g_106a51f4, 0xb0);
    SetDlgItemTextA(w, 0x41e, s);
    sprintf(s, "%2.1f%%", g_106a51f8);
    SetDlgItemTextA(w, 0x41f, s);
    sprintf(s, "%2.1f%%", g_106a51fc);
    SetDlgItemTextA(w, 0x421, s);
    sprintf(s, "%2.1f%%", g_106a5200);
    SetDlgItemTextA(w, 0x423, s);
    sprintf(s, "%2.1f%%", g_106a5204);
    SetDlgItemTextA(w, 0x428, s);
    sprintf(s, "%2.1fm", g_106a5208);
    SetDlgItemTextA(w, 0x425, s);
}

extern char g_106a50c8[];

// STUB: GAME 0x10050580 block order of the preview fallback
void ED_LibPreview(HWND w)
{
    char src[0x3000];
    char img[0x3000];
    char name[0x100];
    BITMAPINFO bi;
    int sel = -1;
    for (unsigned int i = 0; i < g_10250b48.m_0; i++)
        if (g_10250b48.m_44[i]) {
            if (sel != -1)
                goto none;
            sel = i;
        }
    if (sel != -1) {
        strcpy(name, g_10250b48.m_42c[sel]);
        if (name[0] == '*')
            return;
        if (COM_TXT_strings_same(name, g_106a50c8))
            return;
        strcpy(g_106a50c8, name);
        if (!BF_FileExist(name))
            return;
        if (!BES_LoadPreview(name, src))
            goto clear;
        for (int k = 0; k < 64; k++)
            memcpy(img + k * 0xc0, src + (63 - k) * 0xc0, 0xc0);
    } else {
    none:
        if (!g_106a50c8[0])
            return;
        g_106a50c8[0] = 0;
    clear:
        memset(img, 0xff, sizeof(img));
    }
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biClrImportant = 0;
    bi.bmiHeader.biClrUsed = 0;
    bi.bmiHeader.biCompression = 0;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biSizeImage = 0x3000;
    bi.bmiHeader.biWidth = 64;
    bi.bmiHeader.biHeight = 64;
    bi.bmiHeader.biXPelsPerMeter = 0;
    bi.bmiHeader.biYPelsPerMeter = 0;
    HDC dc = GetDC(GetDlgItem(w, 0x430));
    StretchDIBits(dc, 0, 0, 64, 64, 0, 0, 64, 64, img, &bi, 0, SRCCOPY);
    ReleaseDC(GetDlgItem(w, 0x430), dc);
}

// FUNCTION: GAME 0x10050760
void ED_SnapDlgGet()
{
    char s[0x100];
    if (GetDlgItemTextA(g_106a1e84, 0x41c, s, 0xff))
        g_106a51ec = (float)atof(s);
    else
        g_106a51ec = 0;
    if (GetDlgItemTextA(g_106a1e84, 0x41d, s, 0xff))
        g_106a51f0 = (float)atof(s);
    else
        g_106a51f0 = 0;
    if (GetDlgItemTextA(g_106a1e84, 0x41e, s, 0xff))
        g_106a51f4 = (float)atof(s);
    else
        g_106a51f4 = 0;
    if (!GetDlgItemTextA(g_106a1e84, 0x41f, s, 0xff) || (float)fabs(g_106a51f8 = (float)atof(s)) < 1.0f)
        g_106a51f8 = 100.0f;
    if (!GetDlgItemTextA(g_106a1e84, 0x421, s, 0xff) || (float)fabs(g_106a51fc = (float)atof(s)) < 1.0f)
        g_106a51fc = 100.0f;
    if (!GetDlgItemTextA(g_106a1e84, 0x423, s, 0xff) || (float)fabs(g_106a5200 = (float)atof(s)) < 1.0f)
        g_106a5200 = 100.0f;
    if (!GetDlgItemTextA(g_106a1e84, 0x428, s, 0xff) || (float)fabs(g_106a5204 = (float)atof(s)) < 1.0f)
        g_106a5204 = 100.0f;
    if (GetDlgItemTextA(g_106a1e84, 0x425, s, 0xff))
        g_106a5208 = (float)atof(s);
    else
        g_106a5208 = 0;
}

struct s_ED_textCur {
    int Next()
    {
        if (!m_0)
            return 0;
        if (!m_4[m_c])
            return 0;
        m_4 += m_c;
        m_c = 0;
        while (m_4[m_c] && m_4[m_c] != '\n')
            m_c++;
        m_c++;
        m_8++;
        return 1;
    }
    char *m_0;
    char *m_4;
    int m_8;
    int m_c;
};
unsigned int ED_LineKind(char *s);                  // 0x100523d0

// FUNCTION: GAME 0x10052550
int ED_FillLines(HWND w, int id, s_ED_textCur *t, int from, int to, unsigned int mask)
{
    char s[1000];
    while (to < 0 || t->m_8 <= to) {
        if (t->m_8 >= from) {
            memcpy(s, t->m_4, t->m_c);
            int i = t->m_c - 1;
            while (i >= 0 && (s[i] == '\n' || s[i] == '\r'))
                s[i--] = 0;
            if (ED_LineKind(s) & mask)
                SendDlgItemMessageA(w, id, 0x180, 0, (LPARAM)s);
        }
        if (!t->Next())
            break;
    }
    return 1;
}

struct s_ED_tree { char *m_0; int m_4; s_ED_tree *m_8; s_ED_tree *m_c; };
struct s_ED_tvIns { HTREEITEM m_0; HTREEITEM m_4; TV_ITEMA m_8; };
extern s_ED_tvIns g_103952d0;
extern int g_103952c4;
extern int g_106a2be4;
extern int g_103a57f4;
extern int g_1054eedc;

// FUNCTION: GAME 0x10052ce0
void ED_TreeFill(s_ED_tree *t, HWND w, HTREEITEM parent)
{
    HTREEITEM prev = 0;
    for (; t; t = t->m_8) {
        g_103952d0.m_0 = parent;
        g_103952d0.m_4 = TVI_FIRST;
        if (prev)
            g_103952d0.m_4 = prev;
        g_103952d0.m_8.mask = 0x23;
        g_103952d0.m_8.pszText = t->m_0;
        g_103952d0.m_8.cchTextMax = lstrlenA(t->m_0);
        int img;
        if (t->m_4 == 1) {
            if (!parent && !strcmp(t->m_0, "Package"))
                img = g_103952c4;
            else if (!parent && !strcmp(t->m_0, "Progress"))
                img = g_106a2be4;
            else
                img = g_103a57f4;
        } else
            img = g_1054eedc;
        g_103952d0.m_8.iImage = img;
        g_103952d0.m_8.iSelectedImage = img;
        prev = (HTREEITEM)SendMessageA(w, TVM_INSERTITEMA, 0, (LPARAM)&g_103952d0);
        if (t->m_c)
            ED_TreeFill(t->m_c, w, prev);
    }
}

extern s_ED_tree *g_10226f0c;
extern s_ED_tree *g_10551cc0[];

inline void ED_Indent(FILE *f, int n)
{
    for (int i = 0; i < n; i++)
        fputc(' ', f);
}

// FUNCTION: GAME 0x100531c0
int ED_TreeSave(char *name, s_ED_tree *t)
{
    FILE *f = fopen(name, "wt");
    s_ED_tree **sp;
    int n;
    if (!f)
        goto fail;
    sp = g_10551cc0;
    sp--;
    g_10226f0c = t;
    n = 0;
    for (;;) {
        if (g_10226f0c) {
            ED_Indent(f, n);
            fprintf(f, "%c%s\n", g_10226f0c->m_4 == 1 ? '+' : '-', g_10226f0c->m_0);
            if (g_10226f0c->m_c) {
                n += 2;
                sp++;
                if (n == 0xca)
                    break;
                ED_Indent(f, n);
                fprintf(f, "<begin>\n");
                *sp = g_10226f0c;
                g_10226f0c = g_10226f0c->m_c;
            } else
                g_10226f0c = g_10226f0c->m_8;
        } else {
            if (!n) {
                fclose(f);
                return 1;
            }
            ED_Indent(f, n);
            fprintf(f, "<end>\n");
            g_10226f0c = (*sp)->m_8;
            n -= 2;
            sp--;
        }
    }
    fclose(f);
fail:
    return 0;
}

// FUNCTION: GAME 0x10054730
HTREEITEM ED_TreeFind(HWND w, HTREEITEM h, char *pat, HTREEITEM *last)
{
    TV_ITEMA it;
    char s[0x100];
    if (!*last) {
        if (h) {
            it.hItem = h;
            it.mask = TVIF_TEXT;
            it.pszText = s;
            it.cchTextMax = 0xfe;
            SendMessageA(w, TVM_GETITEMA, 0, (LPARAM)&it);
            for (int i = 0; s[i]; i++)
                s[i] = tolower(s[i]);
            if (strstr(s, pat))
                return h;
        }
    } else if (h == *last)
        *last = 0;
    HTREEITEM c = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)h);
    if (c) {
        HTREEITEM r = ED_TreeFind(w, c, pat, last);
        if (r)
            return r;
    }
    c = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)h);
    if (c)
        return ED_TreeFind(w, c, pat, last);
    return 0;
}
