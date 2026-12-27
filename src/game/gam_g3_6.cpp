// Group 6 (TODO_2): 15 small exported functions (41 B - 103 B).
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) int COM_REG_SetDword(char *name, unsigned long val);
__declspec(dllimport) int COM_REG_GetDword(char *name, unsigned long *out, unsigned long def);
__declspec(dllimport) int COM_WPS_Export(char *name);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void COM_message(char *fmt, ...);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv7 {
public:
    V10(A)
    virtual void B0(); virtual void B1(); virtual void B2(); virtual void B3(); virtual void B4();
    virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8();
    virtual void SetTitle(char *s);                 // +0x4c
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

struct s_NOD {
    int _00[31];
    int m_7c;
};
struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
};

extern c_GAM_drv7 *g_1077748c;
extern char g_10778474[];
extern char g_10778340[];
extern unsigned long g_107790a4;
extern unsigned long g_107790a8;
extern HWND g_106ab764;
extern int g_10777858;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern unsigned long g_10253260;
extern int g_106abba4;

void ED_CloseTexWin();                              // 0x1005d2c0
int ED_AskWpeOpen(char *name);                      // 0x1008cbb0
void GAM_GetSubLevel(char *s);                      // 0x1012a0c0
BOOL CALLBACK ED_PropsDlgProc(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1007b730
BOOL CALLBACK ED_ScenePropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10079cd0
BOOL CALLBACK ED_SceneLightDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10079c80
BOOL CALLBACK ED_SareaDlgProc(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1008b1b0
BOOL CALLBACK ED_SoundEdDlgProc(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10094080

// FUNCTION: GAME 0x1012a030
void GAM_SetLevelDir(char *s)
{
    strcpy(g_10778474, s);
}

// FUNCTION: GAME 0x1007c4a0
void ED_EditorProperties()
{
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_PROPS", g_1077748c->GetWnd(), ED_PropsDlgProc, 0);
}

// FUNCTION: GAME 0x10137e50
void GAM_ED_TB_SwitchIconSize()
{
    g_107790a4 = !g_107790a4;
    ED_CloseTexWin();
    COM_REG_SetDword("PTE_ED_TB_ICONSIZE", g_107790a4);
}

// FUNCTION: GAME 0x10137eb0
void GAM_ED_TB_ReadProps()
{
    COM_REG_GetDword("PTE_ED_TB_ICONSIZE", &g_107790a4, 0);
    COM_REG_GetDword("PTE_ED_TB_ORIENTATION", &g_107790a8, 0);
    ED_CloseTexWin();
}

// FUNCTION: GAME 0x100935c0
void GAM_ED_AdjustClientRect(RECT *r)
{
    if (g_106ab764) {
        RECT w;
        GetWindowRect(g_106ab764, &w);
        r->bottom += w.bottom - w.top;
    }
}

// FUNCTION: GAME 0x10137e80
void GAM_ED_TB_SwitchOrientation()
{
    g_107790a8 = !g_107790a8;
    ED_CloseTexWin();
    COM_REG_SetDword("PTE_ED_TB_ORIENTATION", g_107790a8);
}

// FUNCTION: GAME 0x1008cc90
void ED_WPS_Export()
{
    char s[256];
    s[0] = 0;
    if (ED_AskWpeOpen(s))
        COM_WPS_Export(s);
}

// FUNCTION: GAME 0x10138a40
void GAM_InitPhysicTest()
{
    g_10777858 = 5;
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

// FUNCTION: GAME 0x10080ed0
unsigned long GAM_ED_GetNumBESes()
{
    unsigned long n = 0;
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == 0)
            n++;
    return n;
}

// FUNCTION: GAME 0x10079eb0
void ED_SceneProperties()
{
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENEPROPS", g_1077748c->GetWnd(), ED_ScenePropsDlg, 0);
    INP_Clear(1);
}

// FUNCTION: GAME 0x10079c90
void ED_SceneLighting()
{
    if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENELIGHT", g_1077748c->GetWnd(), ED_SceneLightDlg, 0))
        INP_Clear(1);
}

// FUNCTION: GAME 0x1008b650
unsigned long ED_SceneSareas()
{
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENESAREA", g_1077748c->GetWnd(), ED_SareaDlgProc, 0);
    INP_Clear(1);
    return g_10253260;
}

// FUNCTION: GAME 0x10088340
void ED_SwitchStbarInfo()
{
    g_106abba4 = !g_106abba4;
    CheckMenuItem(GetMenu(g_1077748c->GetWnd()), 0x9e20, g_106abba4 == 1 ? 8 : 0);
}

// FUNCTION: GAME 0x10093570
void GAM_ED_GetClientRect(RECT *r)
{
    GetClientRect(g_1077748c->GetWnd(), r);
    if (g_106ab764) {
        RECT w;
        GetWindowRect(g_106ab764, &w);
        r->bottom += w.top - w.bottom;
    }
}

// FUNCTION: GAME 0x100965b0
void GAM_ED_StartSoundEditor()
{
    char s[256];
    GAM_GetSubLevel(s);
    if (!s[0]) {
        COM_message("Level must be saved before update its sound database.");
        return;
    }
    DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xcd), g_1077748c->GetWnd(), ED_SoundEdDlgProc, (LPARAM)s);
}
