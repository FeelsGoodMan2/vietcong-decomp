// Group 8 (TODO_2): 10 exported functions (208 B - 326 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
struct s_ED_find;
struct s_GAM_b5List;

__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long, unsigned long);
__declspec(dllimport) s_NOD *BES_GetParentEntity(s_NOD *);
__declspec(dllimport) int COM_REN_GetDisableSectorOptimalizatin();
__declspec(dllimport) void COM_REN_DisableSectorOptimalizatin(int);
__declspec(dllimport) void OSI_Set(char *, ...);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv8 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1();
    virtual int IsWindowed();                       // +0x58
    virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

struct s_NOD {
    s_NOD *m_0;
    void *m_4;
    char m_08[0x50];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[10];
    unsigned int m_98;
};

struct s_ED_slot {
    void *m_0;
    int m_4;
    s_NOD *m_8;
};

struct s_ED_cmd {
    unsigned int m_0;
    s_ED_cmd *m_4;
    s_ED_cmd *m_8;
    unsigned int m_c;
    int m_10;
};

class c_ED_ent_list8 {
public:
    void Collect(int a, int b, int flag);           // 0x10049a40
};

extern c_GAM_drv8 *g_1077748c;
extern HANDLE g_1077774c;
extern int g_10777858;
extern int g_10779264;
extern unsigned int g_101fc3cc;
extern int g_101fc404;
extern int g_1022c8f0;
extern int g_1022c8f4;
extern int g_1022c8f8;
extern int g_1022c8fc;
extern int g_1022c900;
extern int g_1022c904;
extern int g_1022c908;
extern int g_1022ead8;
extern c_ED_ent_list8 g_1022fc70;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern int g_1025324c;
extern int g_102536e0;
extern HWND g_10395708;
extern HIMAGELIST g_103957ec;
extern int g_1054c338;
extern FILE *g_1054d99c;
extern int g_1054dac4;
extern unsigned int g_1054eee8;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern s_ED_cmd *g_1054ef00;
extern HWND g_106a1e78;
extern int g_106ab3a8;
extern unsigned int g_106ab768;
extern unsigned int g_106ab778;
extern s_GAM_b5List *g_106abb80;

void GAM_ScanDir(char *dir, char *mask, void (*cb)(char *dir, s_ED_find *f)); // 0x10037570
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
void GAM_TreeUnmark(s_NOD *n);                      // 0x10046990
int ED_StatusMode();                                // 0x1004ce20
BOOL CALLBACK GAM_1005b220(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1005b220
void GAM_1005bb20();                                // 0x1005bb20
void ED_OnTexWinClosed();                           // 0x1005c3d0
BOOL CALLBACK ED_CollectorDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x100896c0
void ED_LightSel(int a, int b, int c, int flag);    // 0x10089920
void ED_BES_FindObjects(s_NOD *n, int *cnt, FILE *out); // 0x1008ce70
void ED_CheckTexture(char *dir, s_ED_find *fd);     // 0x10096620
s_GAM_b5List *ED_NewLevel(char *name);              // 0x10097ad0
s_GAM_b5List *ED_CloneB5List(s_GAM_b5List *src);    // 0x10097d90
void GAM_FreeB5List(s_GAM_b5List *l);               // 0x100988d0
BOOL CALLBACK ED_MpEditorDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x10099980
void GAM_GetLevelDir(char *s);                      // 0x1012a060
void GAM_GetSubLevel(char *s);                      // 0x1012a0c0

static inline HMENU ED_MenuOwner(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (id == GetMenuItemID(m, i))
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

// FUNCTION: GAME 0x10089a10
void ED_RunCollector()
{
    if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_COLLECTOR", g_1077748c->GetWnd(), ED_CollectorDlgProc, 0)) {
        INP_Clear(1);
        if (g_1022c8f4)
            ED_LightSel(g_1022c904, g_1022c8f8, g_1022c908, 0);
        if (g_1022c900)
            ED_LightSel(g_1022c904, g_1022c8f8, g_1022c908, 1);
        if (g_1022c8f0)
            g_1022fc70.Collect(g_1022c904, g_1022c908, 0);
        if (g_1022c8fc)
            g_1022fc70.Collect(g_1022c904, g_1022c908, 1);
    }
}

// FUNCTION: GAME 0x1007b400
void ED_UnhideSelected()
{
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmd));
        c->m_0 = sizeof(s_ED_cmd);
        c->m_c = 0x19;
        if (g_1054ef00) {
            s_ED_cmd *p = g_1054ef00;
            while (p) {
                s_ED_cmd *next = p->m_4;
                if (p)
                    HeapFree(g_1077774c, 0, p);
                p = next;
            }
            g_1054ef00 = 0;
        }
        c->m_10 = g_1025324c;
        if (g_1054eef8) {
            g_1054eefc->m_4 = c;
            c->m_8 = g_1054eefc;
            c->m_4 = 0;
            g_1054eefc = c;
        } else {
            g_1054eefc = c;
            g_1054eef8 = c;
            c->m_4 = 0;
            c->m_8 = 0;
        }
        g_1054eee8 |= 3;
    }
    s_NOD *root = g_1022fc90;
    root->m_58 &= ~0x10;
    for (unsigned int i = 0; i < root->m_68; i++)
        GAM_TreeUnmark(root->m_6c[i]);
}

// FUNCTION: GAME 0x10096760
void GAM_ED_CheckDDSfiles()
{
    if (g_10777858 != 1)
        return;
    g_1054d99c = fopen("checkdds.txt", "wt");
    if (!g_1054d99c)
        return;
    g_106ab3a8 = 0;
    g_102536e0 = 0;
    g_1022ead8 = 0;
    g_1054c338 = 0;
    fprintf(g_1054d99c, "*** DDS files checking output file ***\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\nList of DDS files with only one mipmap:\n\n");
    char dir[0x200];
    GetCurrentDirectoryA(0x200, dir);
    GAM_ScanDir(dir, "*.dds", ED_CheckTexture);
    fprintf(g_1054d99c,
        "\n---------------------------------------\n\nNumber of DDS files checked: %d\nNumber of DDS files with only one mipmap: %d\nNumber of DDS files with more than one mipmap: %d\nNumber of DDS files with errors: %d\n",
        g_106ab3a8, g_102536e0, g_1022ead8, g_1054c338);
    fclose(g_1054d99c);
    COM_message("Checking is done!\nSee file:\n%s\\checkdds.txt", dir);
}

// FUNCTION: GAME 0x1005d1e0
void ED_TB_OpenClose()
{
    if (g_10395708) {
        if (g_103957ec) {
            ImageList_Destroy(g_103957ec);
            g_103957ec = 0;
        }
        if (g_10395708)
            SendMessageA(g_10395708, WM_COMMAND, IDCANCEL, 0);
    } else {
        HMENU m = ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9d85);
        MENUITEMINFOA mi;
        mi.cbSize = sizeof(mi);
        mi.fMask = MIIM_STATE;
        mi.fState = MFS_CHECKED;
        SetMenuItemInfoA(m, 0x9d85, FALSE, &mi);
        ED_OnTexWinClosed();
    }
}

// FUNCTION: GAME 0x1008cf10
void ED_SearchForHvezdickaCollisions()
{
    int cnt = 0;
    SetFileAttributesA("oldcol.txt", FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen("oldcol.txt", "wt");
    s_NOD *root = g_1022fc90;
    if (root->m_08[0] == '*') {
        cnt++;
        COM_EXCP_SetProc(0, 0x2c040900);
        s_NOD *ent = BES_GetParentEntity(root);
        COM_EXCP_SetProc(0, 0x2c040901);
        fprintf(f, "*object found:  %s     Entity: %s     BES: %s\n",
            root->m_08, ent->m_08, (char *)g_1022fc94[ent->m_98]->m_0);
    }
    for (unsigned int i = 0; i < root->m_68; i++)
        ED_BES_FindObjects(root->m_6c[i], &cnt, f);
    fclose(f);
    if (!cnt)
        COM_message("No *object found in scene");
    else
        COM_message("%d *objects found in scene/nCheck oldcol.txt for the list", cnt);
}

// FUNCTION: GAME 0x1009c4d0
void GAM_ED_SwitchSectorAutomatUsage(HMENU menu)
{
    g_101fc404 = !g_101fc404;
    if (!g_101fc404)
        CheckMenuItem(ED_MenuOwner(menu, 0x9e41), 0x9e41, MF_CHECKED);
    else
        CheckMenuItem(ED_MenuOwner(menu, 0x9e41), 0x9e41, MF_UNCHECKED);
}

// FUNCTION: GAME 0x1009c3c0
void GAM_ED_SwitchSectorOptimisationState(HMENU menu)
{
    if (g_10779264)
        return;
    COM_REN_DisableSectorOptimalizatin(!COM_REN_GetDisableSectorOptimalizatin());
    if (COM_REN_GetDisableSectorOptimalizatin() == 1)
        CheckMenuItem(ED_MenuOwner(menu, 0x9e3f), 0x9e3f, MF_CHECKED);
    else
        CheckMenuItem(ED_MenuOwner(menu, 0x9e3f), 0x9e3f, MF_UNCHECKED);
}

// FUNCTION: GAME 0x1005d0d0
void ED_WIN_OpenClose()
{
    if (g_106a1e78) {
        SendMessageA(g_106a1e78, WM_COMMAND, IDCANCEL, 0);
        return;
    }
    if (g_1077748c->IsWindowed()) {
        CreateDialogParamA(g_1077748c->GetInst(), "IDD_ED_MAIN", g_1077748c->GetWnd(), GAM_1005b220, 0);
        ShowWindow(g_106a1e78, SW_SHOW);
        SetFocus(g_1077748c->GetWnd());
    }
    HMENU m = ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9d86);
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = MFS_CHECKED;
    SetMenuItemInfoA(m, 0x9d86, FALSE, &mi);
}

// FUNCTION: GAME 0x1009c1f0
void ED_ChangeAxis(unsigned long axis)
{
    switch (g_106ab768) {
    case 2:
        switch (axis) {
        case 0:
            g_101fc3cc = 0;
            OSI_Set("RotAxe: X");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 1:
            g_101fc3cc = 1;
            OSI_Set("RotAxe: Y");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 2:
            g_101fc3cc = 2;
            OSI_Set("RotAxe: Z");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        }
        break;
    case 3:
        switch (axis) {
        case 0:
            g_106ab778 = 1;
            OSI_Set("Scale mode: X");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 1:
            g_106ab778 = 2;
            OSI_Set("Scale mode: Y");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 2:
            g_106ab778 = 3;
            OSI_Set("Scale mode: Z");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 3:
            g_106ab778 = 0;
            OSI_Set("Scale mode: Uniform");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        }
        break;
    }
}

// FUNCTION: GAME 0x1009a110
void GAM_ED_StartMpEditor()
{
    char sub[0x100];
    GAM_GetSubLevel(sub);
    if (!sub[0]) {
        COM_message("Level must be saved before you can edit its game types.");
        return;
    }
    s_GAM_b5List *p;
    if (g_106abb80) {
        p = ED_CloneB5List(g_106abb80);
    } else {
        char path[0x200];
        GAM_GetLevelDir(path);
        strcat(path, "\\data\\");
        strcat(path, sub);
        p = ED_NewLevel(path);
    }
    if (!p) {
        COM_message("ERROR: Out of memory");
        return;
    }
    if (DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xd3), g_1077748c->GetWnd(), ED_MpEditorDlgProc, (LPARAM)p) == 1) {
        if (g_106abb80)
            GAM_FreeB5List(g_106abb80);
        g_106abb80 = p;
    } else {
        GAM_FreeB5List(p);
    }
}
