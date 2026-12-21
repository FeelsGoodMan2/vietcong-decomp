// Swarm part 2/4: editor dialogs, colour boxes, script file dialogs, menu state.
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_NOD;
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void COM_fpu_set();
__declspec(dllimport) s_NOD *BES_FindSubEntity(s_NOD *n, unsigned __int64 id);
extern HANDLE g_1077774c;

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
class c_ED_drv4 {
public:
    VT10(0) VT10(1)
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_ED_drv4 *g_1077748c;

class c_ED_mdl {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetCounts(int *a, int *b);         // +0x0c
};
struct s_NOD {
    int _00[26];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    c_ED_mdl *m_80;
};
struct s_ED_slot { int _00[2]; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };
class c_ED_entListS {
public:
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_entListS g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_101fc400;

inline void ED_ClearSel()
{
    while (g_1022fca0 > 0) {
        s_ED_sel t = g_1022fc9c[0];
        g_1022fc70.Remove(&t);
    }
    g_101fc400 = 1;
}
void ED_ParseId(char *s, unsigned __int64 *id);     // 0x10051b20

// FUNCTION: GAME 0x10051be0
BOOL CALLBACK ED_GotoDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            EndDialog(w, 0);
            return 0;
        case 1: {
            char s[0x80];
            unsigned __int64 id;
            GetDlgItemTextA(w, 0x41c, s, 0x80);
            ED_ParseId(s, &id);
            int slot = (int)id;
            GetDlgItemTextA(w, 0x462, s, 0x80);
            ED_ParseId(s, &id);
            if (g_1022fc94[slot]) {
                s_NOD *n = BES_FindSubEntity(g_1022fc94[slot]->m_8, id);
                if (n) {
                    s_ED_sel e;
                    e.m_0 = slot;
                    e.m_4 = n;
                    ED_ClearSel();
                    g_1022fc70.Add(&e);
                    g_101fc400 = 1;
                }
            }
            EndDialog(w, 0);
            return 0;
        }
        }
        break;
    case WM_CLOSE:
        EndDialog(w, 0);
        break;
    }
    return 0;
}

extern float g_106a5240, g_106a5244, g_106a5248, g_106a524c, g_106a5250, g_106a5254, g_106a5258, g_106a525c, g_106a5260;
extern int g_106a5264, g_106a5268;
extern unsigned int g_106a526c;
extern float g_106a5270, g_106a5274, g_106a5278, g_106a527c;
extern unsigned int g_106a5280;
extern float g_106a5284;

inline unsigned int ED_Rgb(int r, int g, int b)
{
    return (((b << 8) | g) << 8) | r;
}
inline unsigned int ED_ColF(float r, float g, float b)
{
    return ED_Rgb((int)(r * 255.0f) & 0xff, (int)(g * 255.0f) & 0xff, (int)(b * 255.0f) & 0xff);
}
inline unsigned int ED_ColSwap(unsigned int c)
{
    return ED_Rgb((c >> 16) & 0xff, (c >> 8) & 0xff, c & 0xff);
}

// STUB: GAME 0x10058a10 byte merge form of the colour swap, register choice
void ED_DrawColorBox(HWND w, int id)
{
    unsigned int c;
    switch (id) {
    case 0x40c:
        c = ED_ColF(g_106a5240, g_106a5244, g_106a5248);
        break;
    case 0x40d:
        c = ED_ColSwap(g_106a5280);
        break;
    case 0x40e:
        c = ED_ColF(g_106a5258, g_106a525c, g_106a5260);
        break;
    case 0x40f:
        c = ED_ColSwap(g_106a526c);
        break;
    default:
        return;
    }
    HDC dc = GetDC(GetDlgItem(w, id));
    HBRUSH br = CreateSolidBrush(c);
    RECT r;
    memset(&r, 0, sizeof(r));
    r.bottom = 18;
    r.right = 33;
    FillRect(dc, &r, br);
    DeleteObject(br);
    ReleaseDC(GetDlgItem(w, id), dc);
}

// STUB: GAME 0x10059360 scheduling of the 64-bit adds
__int64 ED_LightSum()
{
    COM_fpu_set();
    __int64 s = g_106a5268 * 0x5cd6c93;
    s += g_106a5264 * 0x23dabb;
    s += g_106a526c * 2333;
    s += (__int64)(g_106a5284 * 12345.0f);
    s += (__int64)(g_106a527c * 38444.0f);
    s += g_106a5280 * 955;
    s += (__int64)(g_106a5278 * 435894848.0f);
    s += (__int64)(g_106a5274 * 288584.0f);
    s += (__int64)(g_106a5270 * 23232.0f);
    s += (__int64)(g_106a5254 * 30494344.0f);
    s += (__int64)(g_106a5250 * 378555552.0f);
    s += (__int64)(g_106a524c * 47656544.0f);
    s += (__int64)(g_106a5260 * 39478344.0f);
    s += (__int64)(g_106a525c * 1234555.0f);
    s += (__int64)(g_106a5258 * 34254.0f);
    s += (__int64)(g_106a5248 * 544545.0f);
    s += (__int64)(g_106a5244 * 21343.0f);
    s += (__int64)(g_106a5240 * 255.0f);
    return s;
}

extern OPENFILENAMEA g_10226e70;

inline void ED_FillOfn(char *filter, char *name, char *dir, int flags, char *ext)
{
    memset(&g_10226e70, 0, sizeof(g_10226e70));
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = filter;
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = name;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = dir;
    g_10226e70.lpstrTitle = 0;
    g_10226e70.Flags = flags;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = ext;
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = 0;
    g_10226e70.lpTemplateName = 0;
}

// FUNCTION: GAME 0x100594f0
BOOL ED_AskOpenScs(char *name)
{
    ED_FillOfn("Ptero-Engine-II SCS (*.scs)\0*.scs\0", name, "scn\\scs", 0x28100c, "scs");
    BOOL r = GetOpenFileNameA(&g_10226e70);
    INP_Clear(1);
    return r;
}

// FUNCTION: GAME 0x100595d0
BOOL ED_AskSaveScs(char *name)
{
    ED_FillOfn("Ptero-Engine-II SCS (*.scs)\0*.scs\0", name, "scn\\scs", 0x28000c, "scs");
    BOOL r = GetSaveFileNameA(&g_10226e70);
    INP_Clear(1);
    return r;
}

void GAM_LevelDir(char *out);                       // 0x10139370

// FUNCTION: GAME 0x100596b0
BOOL ED_AskOpenScript(char *name)
{
    char dir[0x100];
    GAM_LevelDir(dir);
    strcat(dir, "\\scripts");
    ED_FillOfn("Ptero-Engine-II Scripts (*.c)\0*.c\0", name, dir, 0x281008, "c");
    BOOL r = GetOpenFileNameA(&g_10226e70);
    INP_Clear(1);
    return r;
}

struct s_ED_v3 {
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
    float x, y, z;
};
class c_ED_light {
public:
    void Reset();                                   // 0x100597d0
    float m_0, m_4, m_8;
    s_ED_v3 m_c;
    float m_18, m_1c, m_20;
    struct s_ex { int _00[8]; float m_20, m_24; int _28; } m_24;
    float m_50, m_54;
};

// FUNCTION: GAME 0x100597d0
void c_ED_light::Reset()
{
    memset(this, 0, sizeof(*this));
    m_0 = 0.5f;
    m_4 = 0.5f;
    m_8 = 0.5f;
    m_c.x = 1.0f;
    m_c.y = 1.0f;
    m_c.z = 1.0f;
    m_18 = 0.8f;
    m_1c = 0.8f;
    m_20 = 0.8f;
    m_c.Normalize();
    memset(&m_24, 0, sizeof(m_24));
    m_24.m_24 = 1.0f;
    m_50 = 1.0f;
    m_54 = 1.0f;
    m_24.m_20 = 1000.0f;
}

void ED_MaxCounts(s_NOD *n, int *a, int *b);        // 0x1005a6c0
inline void ED_MaxCounts1(s_NOD *n, int *a, int *b)
{
    int x, y;
    if ((n->m_7c == 1 || n->m_7c == 0) && n->m_80) {
        n->m_80->GetCounts(&x, &y);
        if (*a < x)
            *a = x;
        if (*b < y)
            *b = y;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        if (n->m_6c[i])
            ED_MaxCounts(n->m_6c[i], a, b);
}

// FUNCTION: GAME 0x1005a740
void ED_SelMaxCounts(int *a, int *b)
{
    *a = 0;
    *b = 0;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_NOD *n = g_1022fc9c[i].m_4;
        if (n)
            ED_MaxCounts1(n, a, b);
        else if (g_1022fc9c[i].m_0) {
            s_ED_slot *s = g_1022fc94[g_1022fc9c[i].m_0];
            if (s) {
                n = s->m_8;
                if (n)
                    ED_MaxCounts1(n, a, b);
            }
        }
    }
}

extern float *g_10226ebc;

// FUNCTION: GAME 0x1005cc70
BOOL CALLBACK ED_AskFloatDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            EndDialog(w, 0);
            return 0;
        case 1: {
            char s[100];
            GetDlgItemTextA(w, 0x553, s, 99);
            *g_10226ebc = (float)atof(s);
            EndDialog(w, 1);
            break;
        }
        }
        break;
    case WM_INITDIALOG:
        g_10226ebc = (float *)lp;
        *g_10226ebc = 0;
        SetFocus(GetDlgItem(w, 0x553));
        return 0;
    case WM_DESTROY:
        SetFocus(g_1077748c->GetWnd());
        break;
    }
    return 0;
}

HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
inline HMENU ED_MenuOwner(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (GetMenuItemID(m, i) == id)
            return m;
        HMENU s = GetSubMenu(m, i);
        if (s) {
            HMENU r = GAM_MenuOwnerR(s, id);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1005d030
void ED_CheckMenu(int on)
{
    HMENU m = ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9d86);
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = on ? MFS_CHECKED : 0;
    SetMenuItemInfoA(m, 0x9d86, FALSE, &mi);
}

extern HWND g_10395708;
extern HIMAGELIST g_103957ec;
void ED_OnTexWinClosed();                           // 0x1005c3d0

// FUNCTION: GAME 0x1005d2c0
void ED_CloseTexWin()
{
    if (!g_10395708)
        return;
    if (g_103957ec) {
        ImageList_Destroy(g_103957ec);
        g_103957ec = 0;
    }
    if (g_10395708)
        SendMessageA(g_10395708, WM_COMMAND, 2, 0);
    HMENU m = ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9d85);
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = MFS_CHECKED;
    SetMenuItemInfoA(m, 0x9d85, FALSE, &mi);
    ED_OnTexWinClosed();
}
