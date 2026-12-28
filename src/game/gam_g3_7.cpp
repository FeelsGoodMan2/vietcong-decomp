// Group 7 (TODO_2): 15 small-medium exported functions (104 B - 202 B).
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_lig_scene_lighting {
    int _00[3];
    c_Vector3 dir;
};

__declspec(dllimport) int COM_REG_GetDword(char *name, unsigned long *out, unsigned long def);
__declspec(dllimport) int COM_REG_SetDword(char *name, unsigned long val);
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv7 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

struct s_PHS_info {
    int _00[3];
    float m_c;
};

struct s_NOD {
    s_NOD *m_0;
    void *m_4;
    int _08[20];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
    int _84;
    s_PHS_info *m_88;
};

struct s_ED_slot {
    void *m_0;
    int m_4;
    s_NOD *m_8;
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
};

struct s_ED_grid {
    float m_00;             // 1022ceb8
    short m_04;             // 1022cebc
    short m_06;             // 1022cebe
    int m_08;               // 1022cec0
    unsigned long m_0c;     // 1022cec4
    int _10[3];             // 1022cec8..d0
    unsigned long m_1c;     // 1022ced4
    int _20[15];            // 1022ced8..10
    short m_5c;             // 1022cf14
    short _5e;
    int _60[33];            // 1022cf18..98
    int m_e4;               // 1022cf9c
};

extern c_GAM_drv7 *g_1077748c;
extern int g_101fc3c4;
extern int g_101fc400;
extern char g_1022cd40[0x100];
extern s_ED_grid g_1022ceb8;
extern c_ED_ent_list g_1022fc70;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern float g_107781bc;
extern float g_10777648;

HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
void ED_InitD();                                    // 0x10039470
void ED_SelectNoLm(s_NOD *e, int idx);              // 0x1007b1a0
void ED_SelectLm(s_NOD *e, int idx);                // 0x1007b230
void GAM_SelectTree(s_NOD *n, int idx);             // 0x1007b2c0
int ED_AnyPositive0c(s_NOD *e);                     // 0x1007b350
BOOL CALLBACK ED_TwoIdDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1008c8c0
void ED_SelectById(s_NOD *n, unsigned int id);      // 0x1008c990
BOOL CALLBACK ED_BesInfoDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x10091480
BOOL CALLBACK ED_FaceSetDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x100a70d0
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

// FUNCTION: GAME 0x100882d0
void ED_SwitchUsedLods()
{
    c_GAM_drv7 *drv = g_1077748c;
    g_101fc3c4 = !g_101fc3c4;
    HMENU menu = GetMenu(drv->GetWnd());
    HMENU m = GetSubMenu(menu, 4);
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = g_101fc3c4 ? MFS_CHECKED : 0;
    SetMenuItemInfoA(m, 0x9da6, FALSE, &mi);
}

// FUNCTION: GAME 0x1007b4e0
void ED_SelectObjForLM()
{
    while (g_1022fca0 > 0) {
        s_ED_sel s = g_1022fc9c[0];
        g_1022fc70.Remove(&s);
    }
    g_101fc400 = 1;
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i])
            ED_SelectNoLm(g_1022fc94[i]->m_8, i);
}

// FUNCTION: GAME 0x1007b5e0
void ED_SelectObj_SubDynFlNoPHS()
{
    while (g_1022fca0 > 0) {
        s_ED_sel s = g_1022fc9c[0];
        g_1022fc70.Remove(&s);
    }
    g_101fc400 = 1;
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i])
            GAM_SelectTree(g_1022fc94[i]->m_8, i);
}

// FUNCTION: GAME 0x1007b560
void ED_SelectObjWithLM()
{
    while (g_1022fca0 > 0) {
        s_ED_sel s = g_1022fc9c[0];
        g_1022fc70.Remove(&s);
    }
    g_101fc400 = 1;
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i])
            ED_SelectLm(g_1022fc94[i]->m_8, i);
}

// FUNCTION: GAME 0x100396f0
void GAM_ED_DoRandomSelection()
{
    if (g_1022fca0 > 0) {
        srand(GetTickCount());
        int n;
        if (g_1022fca0 < 10)
            n = rand() % g_1022fca0 + 1;
        else
            n = rand() % (g_1022fca0 / 2) + 1;
        for (int i = 0; i < n; i++) {
            s_ED_sel s = g_1022fc9c[rand() % g_1022fca0];
            g_1022fc70.Remove(&s);
        }
    }
}

// FUNCTION: GAME 0x10067ec0
void ED_BESDIR_Get(char *out)
{
    char cur[256];
    GetCurrentDirectoryA(0xff, cur);
    if (!SetCurrentDirectoryA(g_1022cd40))
        strcpy(g_1022cd40, "g");
    SetCurrentDirectoryA(cur);
    strcpy(out, g_1022cd40);
}

// FUNCTION: GAME 0x1009c330
void GAM_ED_SwitchMenuItemCheckState(unsigned long id)
{
    HMENU m = ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), id);
    if (0 != (GetMenuState(m, id, MF_BYCOMMAND) & MF_CHECKED))
        CheckMenuItem(m, id, MF_UNCHECKED);
    else
        CheckMenuItem(m, id, MF_CHECKED);
}

// FUNCTION: GAME 0x100a0b80
void GAM_ED_InitSaveLoadOptions(unsigned long id)
{
    unsigned long v;
    COM_REG_GetDword("PTE_ED_PROP_SAVELOAD_OPT", &v, 0);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), id), id, v ? MF_CHECKED : MF_UNCHECKED);
}

// FUNCTION: GAME 0x1008ca40
void ED_EventsSelectator()
{
    unsigned int id = DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_EVENTSELECTATOR", g_1077748c->GetWnd(), ED_TwoIdDlgProc, 0);
    if (id && g_1022fc90) {
        while (g_1022fca0 > 0) {
            s_ED_sel s = g_1022fc9c[0];
            g_1022fc70.Remove(&s);
        }
        g_101fc400 = 1;
        ED_SelectById(g_1022fc90, id);
    }
}

// STUB: GAME 0x10039650 eax/ecx register swap in mask toggle (50.0%)
void GAM_ED_OnGridPlaneChange(unsigned long mask)
{
    unsigned long planes = g_1022ceb8.m_1c;
    if (planes & mask)
        mask = ~mask & planes;
    else {
        planes |= mask;
        mask = planes;
    }
    g_1022ceb8.m_1c = mask;

    g_1022ceb8.m_e4 = 1;
    COM_REG_SetDword("PTE_ED_PROP_GRID_CONST", (int)g_1022ceb8.m_00);
    COM_REG_SetDword("PTE_ED_PROP_GRID_BLOCK", g_1022ceb8.m_04);
    COM_REG_SetDword("PTE_ED_PROP_GRID_FIELD", g_1022ceb8.m_06);
    COM_REG_SetDword("PTE_ED_PROP_GRID_COLORB", g_1022ceb8.m_0c);
    COM_REG_SetDword("PTE_ED_PROP_GRID_PLANES", g_1022ceb8.m_1c);
    COM_REG_SetDword("PTE_ED_PROP_GRID_LEVEL", g_1022ceb8.m_5c);
    ED_InitD();
}

static inline unsigned long ED_GetSaveLoadOptInline()
{
    unsigned long v;
    COM_REG_GetDword("PTE_ED_PROP_SAVELOAD_OPT", &v, 0);
    return v;
}

// FUNCTION: GAME 0x100a0c30
void GAM_ED_SwitchSaveLoadOptions(unsigned long id)
{
    unsigned long nv = !ED_GetSaveLoadOptInline();
    COM_REG_SetDword("PTE_ED_PROP_SAVELOAD_OPT", nv);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), id), id, nv ? MF_CHECKED : MF_UNCHECKED);
}

static inline unsigned int ED_FindSlotByNod(s_NOD *n)
{
    for (unsigned int i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 == n)
            return i;
    return -1;
}

// FUNCTION: GAME 0x10093290
void GAM_ED_ShowBESinfo()
{
    if (g_1022fca0 != 1)
        return;
    unsigned int idx = g_1022fc9c[0].m_0;
    if (!idx || !g_1022fc94[idx] || !g_1022fc94[idx]->m_8)
        return;
    s_NOD *n = g_1022fc94[idx]->m_8;
    if (n->m_7c != 0 && n->m_7c != 1)
        return;
    while (0 == (n->m_58 & 8))
        n = n->m_0;
    unsigned int found = ED_FindSlotByNod(n);
    DialogBoxParamA(GetModuleHandleA(0), MAKEINTRESOURCEA(0xc3), g_1077748c->GetWnd(), ED_BesInfoDlgProc, (LPARAM)g_1022fc94[found]->m_0);
}

// FUNCTION: GAME 0x100a7ae0
void GAM_ED_GrassEditor()
{
    char path[0x400];
    GAM_GetLevelDir(path);
    strcat(path, "\\data\\");
    GAM_GetSubLevel(&path[strlen(path)]);
    strcat(path, "\\grass");
    DialogBoxParamA(GetModuleHandleA(0), MAKEINTRESOURCEA(0x68), g_1077748c->GetWnd(), ED_FaceSetDlg, (LPARAM)path);
}

static inline float ED_Norm2(float a, float b)
{
    return a * a + b * b;
}

// FUNCTION: GAME 0x1007b0d0
void ED_LookAtSun()
{
    c_Vector3 *s = &COM_REN_GetSceneLighting()->dir;
    c_Vector3 v;
    v.x = -s->x;
    v.y = -s->y;
    v.z = -s->z;
    c_Vector3 d = v;
    float len = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (len > 0.0f) {
        float w = d.y * ((1.0f / len));
        d.x *= (1.0f / len);
        d.y = w;
        d.z *= (1.0f / len);
    }
    g_107781bc = (float)atan2(-d.x, d.y);
    g_10777648 = -(float)atan2(d.z, sqrt(ED_Norm2(d.x, d.y)));
}

// FUNCTION: GAME 0x1007b660
void ED_SelectObj_BESesMovePhs()
{
    s_ED_sel s1, s2;
    while (g_1022fca0 > 0) {
        s1 = g_1022fc9c[0];
        g_1022fc70.Remove(&s1);
    }
    g_101fc400 = 1;
    for (unsigned int i = 0; i < g_1022fc98; i++) {
        if (!g_1022fc94[i])
            continue;
        s_NOD *n = g_1022fc94[i]->m_8;
        int ok = 0;
        if (n->m_88 && n->m_88->m_c > 0.0f) {
            ok = 1;
        } else {
            for (unsigned int j = 0; j < n->m_68; j++) {
                if (ED_AnyPositive0c(n->m_6c[j])) {
                    ok = 1;
                    break;
                }
            }
        }
        if (ok) {
            s2.m_0 = i;
            s2.m_4 = 0;
            g_1022fc70.Add(&s2);
        }
    }
}
