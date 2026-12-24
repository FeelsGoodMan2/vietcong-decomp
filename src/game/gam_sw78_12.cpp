// Swarm 78: editor lightmap dialog.
#include <windows.h>
#include <string.h>

struct s_NOD;
struct s_I3D_LM_block;
struct s_BES_LM_calc {
    int _00[0x18];
    unsigned long m_60;
    s_I3D_LM_block **m_64;
};
struct s_BF_FindFile { int m[30]; };

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void BES_NOD_LM_Add(s_NOD *n, s_I3D_LM_block ***b, unsigned long *num, int a, unsigned long c, int d, unsigned long id);
__declspec(dllimport) void LMG_SaveObsBlocks(s_BES_LM_calc *c);
__declspec(dllimport) void BES_LM_calc_Release(s_BES_LM_calc *c);

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();          // +0x60
    virtual HINSTANCE GetInst();    // +0x64
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61();
    virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65();
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73();
    virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81();
    virtual void V82(); virtual void V83(); virtual void V84(); virtual void V85();
    virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93();
    virtual void V94(); virtual void V95(); virtual void V96(); virtual void V97();
    virtual void V98(); virtual void V99(); virtual void V100(); virtual void V101();
    virtual void V102(); virtual void V103(); virtual void V104(); virtual void V105();
    virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112();
    virtual void V113();            // +0x1c4
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_hent { int m_0; s_NOD *m_4; };
struct s_GAM_hobj { int _00[2]; s_NOD *m_8; };
extern s_GAM_hobj **g_1022fc94;
extern s_GAM_hent *g_1022fc9c;
extern unsigned int g_1022fca0;
extern RECT g_106a1fdc;
extern char g_106aa2d0[];

BOOL CALLBACK ED_ScenePropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10079cd0
BOOL CALLBACK ED_GotoDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10051be0
void ED_SceneProperties();                          // 0x10079eb0
void GAM_LevelDir(char *out);                       // 0x10139370
void ED_DeleteLM(int all);                          // 0x10067860
int ED_DeleteLcp();                                 // 0x10067930
void ED_UpdateGrow();                               // 0x10067a30
void ED_ComputeLM(int w, int all, int preview);     // 0x10067b10

inline void ED_SetWndRect(HWND w, RECT *r)
{
    if (w)
        SetWindowPos(w, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, 0);
}

static inline void ED_AskLMDir()
{
    COM_message("Please select Lightmap directory first");
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENEPROPS", g_1077748c->GetWnd(), ED_ScenePropsDlg, 0);
    INP_Clear(1);
}

static inline void ED_DeleteLcpFiles()
{
    char s[256];
    s_BF_FindFile f;
    GAM_LevelDir(s);
    strcat(s, "\\ldt\\*.lcp");
    char *n = BF_FindFirstFile(s, 0, &f);
    while (n) {
        SetFileAttributesA(n, FILE_ATTRIBUTE_NORMAL);
        DeleteFileA(n);
        n = BF_FindNextFile(&f);
    }
}

// STUB: GAME 0x10051d40 prologue register saves and block layout, logic complete
BOOL CALLBACK ED_Dlg4(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_INITDIALOG:
        ED_SetWndRect(w, &g_106a1fdc);
        SetFocus(GetDlgItem(w, 0x411));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x40c:
            if (!g_106aa2d0[0]) {
                ED_AskLMDir();
                if (!g_106aa2d0[0])
                    break;
            }
            ED_DeleteLcpFiles();
            ED_ComputeLM((int)w, 0, 0);
            break;
        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;
        case 0x40d:
            if (!g_106aa2d0[0]) {
                ED_AskLMDir();
                if (!g_106aa2d0[0])
                    break;
            }
            ED_DeleteLcpFiles();
            ED_ComputeLM((int)w, 1, 0);
            break;
        case 0x40f:
            if (MessageBoxA(g_1077748c->GetWnd(), "Delete selected LMs?", "Delete", MB_YESNO | MB_ICONQUESTION) != IDYES)
                break;
            if (!g_106aa2d0[0]) {
                ED_AskLMDir();
                if (!g_106aa2d0[0])
                    break;
            }
            ED_DeleteLcpFiles();
            ED_DeleteLM(0);
            break;
        case 0x40e:
            ((void (*)(HWND))ED_UpdateGrow)(w);
            break;
        case 0x410:
            if (MessageBoxA(g_1077748c->GetWnd(), "Delete all LMs?", "Delete", MB_YESNO | MB_ICONQUESTION) != IDYES)
                break;
            if (!g_106aa2d0[0]) {
                COM_message("Please select Lightmap directory first");
                ED_SceneProperties();
                if (!g_106aa2d0[0])
                    break;
            }
            ED_DeleteLcpFiles();
            ED_DeleteLM(1);
            break;
        case 0x412: {
            s_BES_LM_calc c;
            memset(&c, 0, sizeof(c));
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (g_1022fc9c[i].m_4)
                    BES_NOD_LM_Add(g_1022fc9c[i].m_4, &c.m_64, &c.m_60, 0, 4, 0, 0);
                else
                    BES_NOD_LM_Add(g_1022fc94[g_1022fc9c[i].m_0]->m_8, &c.m_64, &c.m_60, 1, 4, 0, 0);
            }
            LMG_SaveObsBlocks(&c);
            BES_LM_calc_Release(&c);
            break;
        }
        case 0x415:
            DialogBoxParamA(GetModuleHandleA(0), MAKEINTRESOURCE(0xb3), g_1077748c->GetWnd(), ED_GotoDlg, 0);
            break;
        case 0x414:
            ED_ComputeLM((int)w, 0, 1);
            break;
        case 0x413:
            ED_ComputeLM((int)w, 1, 1);
            break;
        case 0x411:
            if (ED_DeleteLcp())
                g_1077748c->V113();
            break;
        }
        break;
    }
    return FALSE;
}
