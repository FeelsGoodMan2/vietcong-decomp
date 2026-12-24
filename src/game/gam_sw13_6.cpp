// Editor toolbar dialog, view menu check marks, pipa import, font text height.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD { int _00[31]; int m_7c; };
class c_ED_slotU {
public:
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int _00[2];
    s_NOD *m_8;
};
class c_ED_selU {
public:
    void Detach(s_NOD *n);                          // 0x10047890
};
class c_GAM_drvU {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual HWND GetWnd();                          // +0x60
};
struct s_COM_sarea { int m_0; char m_4; char _5[0x2f]; };
extern c_GAM_drvU *g_1077748c;
extern int g_106a1fa8[12];
extern HWND g_10395708, g_1039570c;
extern int g_1022cb28, g_1022cb44;
extern c_ED_slotU **g_1022fc94;
extern unsigned int g_1022fc98;
extern c_ED_selU g_1022fc70;

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_WPOS_Set(unsigned long id, RECT *r, unsigned long f);
__declspec(dllimport) void INP_Clear(int f);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long i);
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
void GAM_MenuCheck(HMENU menu, UINT item, int on);  // 0x10065e50
int GAM_1005b200(int v);                            // 0x1005b200
void ED_TB_IconPressed(unsigned long i);            // 0x1005b4e0
int GAM_GetLevelNameForPipa(char *out);             // 0x101393c0
BOOL ED_AskPipFile(int open, char *name, int flags); // 0x10038190
void ED_PipLoadPlayers(FILE *f);                    // 0x10037d40
void ED_PipLoadSpots(FILE *f);                      // 0x10037f70

inline HMENU MenuFindI(HMENU m, UINT id)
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
    return NULL;
}
inline void MenuCheckI(HMENU menu, UINT item, int on)
{
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = on ? MFS_CHECKED : 0;
    SetMenuItemInfoA(menu, item, FALSE, &mi);
}
inline int IsOnI(int v)
{
    for (int *p = g_106a1fa8; p < g_106a1fa8 + 12; p++)
        if (*p == v)
            return 1;
    return 0;
}

struct s_ED_ttText { HWND m_from; int m_id; unsigned int m_code; char *m_text; char _10[80]; HINSTANCE m_60; };

// STUB: GAME 0x1005be10 pop ebx / xor eax order in the epilogue
BOOL CALLBACK ED_ToolbarDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    RECT r;
    switch (m) {
    case WM_MOVE:
    case WM_SIZE:
        GetWindowRect(w, &r);
        COM_WPOS_Set(4, &r, 0);
        return 0;
    case WM_NOTIFY: {
        s_ED_ttText *t = (s_ED_ttText *)lp;
        if (t->m_code == 0xfffffdf8) {
            unsigned int id = t->m_id - 0x9d08;
            t->m_60 = 0;
            switch (id) {
            case 0: t->m_text = "Open scene (Ctrl+O)"; return 0;
            case 1: t->m_text = "Save scene (Ctrl+S)"; return 0;
            case 2: t->m_text = "Select/FastSelect item (S/~)"; return 0;
            case 3: t->m_text = "Move selected (M)"; return 0;
            case 4: t->m_text = "Rotate selected (R)"; return 0;
            case 5: t->m_text = "Scale selected (C)"; return 0;
            case 6: t->m_text = "Duplicate selected (D)"; return 0;
            case 7: t->m_text = "Placeator (O)"; return 0;
            case 12: t->m_text = "Parachute (T)"; return 0;
            case 13: t->m_text = "Align (Ctrl+A)"; return 0;
            case 8: t->m_text = "Ruler"; return 0;
            case 9: t->m_text = "Associate (A)"; return 0;
            case 10: t->m_text = "Link at (P)"; return 0;
            case 11: t->m_text = "Unlink"; return 0;
            case 14: t->m_text = "Toggle entity/subentity selection (Q)"; return 0;
            case 15: t->m_text = "Toggle move/snap translator (N)"; return 0;
            case 16: t->m_text = "x-axis"; return 0;
            case 17: t->m_text = "y-axis"; return 0;
            case 18: t->m_text = "z-axis"; return 0;
            case 19: t->m_text = "uniform (U)"; return 0;
            case 20: t->m_text = "Toggle help-light (L)"; return 0;
            case 21: t->m_text = "Toggle scene-fog (Ctrl+F7)"; return 0;
            case 22: t->m_text = "Toggle far visibility (V)"; return 0;
            case 23: t->m_text = "Delete selected (Del)"; return 0;
            case 24: t->m_text = "Open 'Select' window (Home)"; return 0;
            case 25: t->m_text = "Open 'Hide/Unhide' window (Ctrl+H)"; return 0;
            }
        }
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            MenuCheckI(MenuFindI(GetMenu(g_1077748c->GetWnd()), 0x9d85), 0x9d85, 0);
            g_10395708 = g_1039570c = 0;
            DestroyWindow(w);
            INP_Clear(1);
            return 0;
        }
        if (LOWORD(wp) >= 0x9d08 && LOWORD(wp) < 0x9d22)
            ED_TB_IconPressed(LOWORD(wp) - 0x9d08);
        break;
    case WM_INITDIALOG:
        g_10395708 = w;
        return 0;
    }
    return 0;
}

// FUNCTION: GAME 0x100660e0
void ED_UpdateViewMenu()
{
    HMENU m = GetMenu(g_1077748c->GetWnd());
    MenuCheckI(MenuFindI(m, 0x9d87), 0x9d87, IsOnI(1));
    MenuCheckI(MenuFindI(m, 0x9d89), 0x9d89, IsOnI(2));
    MenuCheckI(MenuFindI(m, 0x9d8a), 0x9d8a, IsOnI(3));
    MenuCheckI(MenuFindI(m, 0x9d8b), 0x9d8b, IsOnI(4));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9d88), 0x9d88, GAM_1005b200(5));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9d9a), 0x9d9a, GAM_1005b200(6));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9da7), 0x9da7, GAM_1005b200(7));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9dfb), 0x9dfb, GAM_1005b200(8));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9e03), 0x9e03, GAM_1005b200(9));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9e05), 0x9e05, GAM_1005b200(10));
    GAM_MenuCheck(GAM_MenuOwnerR(m, 0x9e1e), 0x9e1e, GAM_1005b200(11));
}

inline void ED_CutDir(char *s)
{
    int len = strlen(s);
    for (int i = len; i >= 0; i--) {
        if (s[i] == '\\') {
            int j;
            for (j = i + 1; j < len; j++)
                s[j - i - 1] = s[j];
            s[j - i - 1] = 0;
            break;
        }
    }
}
inline void ED_DelType(int type)
{
    for (unsigned int i = 0; i < g_1022fc98; i++) {
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == type) {
            g_1022fc70.Detach(g_1022fc94[i]->m_8);
            g_1022fc94[i]->Prop(0x63, 0, 0);
            g_1022fc94[i] = 0;
        }
    }
}

// STUB: GAME 0x10038430 zero cached in ebx, saved globals in registers
void GAM_ED_SCN2_Inport_Pip(int ask, int merge, int quiet)
{
    char name[0x304];
    char full[0x304];
    int id;
    char ver;
    int old[2];
    old[1] = g_1022cb28;
    old[0] = g_1022cb44;
    FILE *f;
    unsigned int i;
    name[0] = 0;
    if (!GAM_GetLevelNameForPipa(name))
        sprintf(name, "%s", "_");
    else
        ED_CutDir(name);
    strcat(name, ".pip");
    if (!ask) {
        sprintf(full, "snd\\exports\\%s", name);
        f = fopen(full, "rb");
    } else
        f = 0;
    if (!f) {
        if (quiet) {
            g_1022cb28 = old[1];
            g_1022cb44 = old[0];
            return;
        }
        if (ED_AskPipFile(1, name, 0x28100c) != 1) {
            g_1022cb28 = old[1];
            g_1022cb44 = old[0];
            return;
        }
    }
    if (!merge) {
        ED_DelType(8);
        ED_DelType(10);
        for (i = 1; i < 0x40; i++)
            if (COM_SAREA_Get(i)->m_4)
                COM_SAREA_Get(i)->m_4 = 0;
    }
    if (!f)
        f = fopen(name, "rb");
    if (f) {
        fread(&ver, 1, 1, f);
        if (ver == 1) {
            ED_PipLoadPlayers(f);
            ED_PipLoadSpots(f);
            for (;;) {
                if (fread(&id, 1, 4, f) < 4) {
                    LG(1, "GAM_ED_SCN2_Inport_SndAreasTable(): File is corrupt!");
                    break;
                }
                if (id == -1)
                    break;
                fread(COM_SAREA_Get(id), 1, 0x34, f);
            }
            if (ask == 1) {
                if (!merge)
                    COM_message("Pip's import was done successfully.");
                else
                    COM_message("Pip's merge was done successfully.");
            }
        } else
            LG(1, "GAM_ED_SCN2_Inport_Pip(): Bad version of file '%s'", name);
        fclose(f);
    } else
        LG(1, "GAM_ED_SCN2_Inport_Pip(): Cannot open input file '%s'", name);
    g_1022cb28 = old[1];
    g_1022cb44 = old[0];
}

int GUI_StrLenA(const char *s);                     // 0x10023340
int GUI_StrLenW(const unsigned short *s);           // 0x10023990
void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_FreeDbg(void *p);                          // 0x10023140
struct s_GUI_glyph { int m_0; int m_4; int m_8; };
int GUI_HashGet(void *h, unsigned int k, s_GUI_glyph **out); // 0x10023b60
int GUI_HashDel(void *h, unsigned int k);           // 0x10023ba0
struct s_GUI_glyphRef { s_GUI_glyph *m_0; int m_4; int m_8; };

inline unsigned int GUI_CharAt(int ansi, void *s, unsigned int i)
{
    if (ansi == 1)
        return ((unsigned char *)s)[i];
    return ((unsigned short *)s)[i];
}

class c_GUI_fontX {
public:
    void Load(unsigned int c, void *a, int b);      // 0x10006cc0
    int Get(unsigned int c, s_GUI_glyph **out)
    {
        if (GUI_HashGet(m_20, c, out)) {
            s_GUI_glyph *p;
            if (!(m_10 & 2))
                return 0;
            Load(c, m_2c, m_3c);
            if (GUI_HashGet(m_20, c, &p))
                return 0;
            if (p->m_4 > m_18)
                m_18 = p->m_4;
            *out = p;
        }
        return 1;
    }
    int WrapHeight(int ansi, void *s, unsigned int w);
    int _00[4];
    unsigned int m_10;
    int _14;
    int m_18;
    int _1c;
    void *m_20;
    int _24[2];
    int m_2c[4];
    int m_3c;
};

// STUB: GAME 0x100089c0 frame 4 bytes larger, ebx/edi use
int c_GUI_fontX::WrapHeight(int ansi, void *s, unsigned int w)
{
    unsigned int x = 0;
    int y = 0;
    int prev = 1;
    unsigned int i = 0;
    unsigned int n = ansi == 1 ? GUI_StrLenA((char *)s) : GUI_StrLenW((unsigned short *)s);
    if (!n)
        return 0;
    s_GUI_glyphRef *g = (s_GUI_glyphRef *)GAM_AllocDbg(n * 12, "iOutTextRect tmp", 0x12341234);
    for (unsigned int k = 0; k < n; k++) {
        unsigned int c = GUI_CharAt(ansi, s, k);
        if (c != '\n' && Get(c, &g[k].m_0)) {
            g[k].m_4 = g[k].m_0->m_0;
            g[k].m_8 = g[k].m_0->m_8;
        } else {
            g[k].m_0 = 0;
            g[k].m_4 = 0;
            g[k].m_8 = 0;
        }
    }
    unsigned int c = GUI_CharAt(ansi, s, 0);
    while (c) {
        unsigned int next = GUI_CharAt(ansi, s, i + 1);
        if (c == '\n') {
            y += m_18;
            x = 0;
            prev = 1;
        } else {
            int sp = c == ' ' || c == '\t';
            if (sp || !prev) {
                unsigned int e = g[i].m_4 + x;
                if (i + 1 != n)
                    e -= g[i].m_8;
                if (e > w) {
                    y += m_18;
                    x = 0;
                }
            } else {
                unsigned int ww = 0;
                for (unsigned int j = i; j < n;) {
                    ww += g[j].m_4;
                    if (j + 1 != n)
                        ww -= g[j].m_8;
                    j++;
                    unsigned int d = GUI_CharAt(ansi, s, j);
                    if (!d || d == '\n' || d == ' ' || d == '\t')
                        break;
                }
                if (x + ww > w && ww <= w) {
                    y += m_18;
                    x = 0;
                }
            }
            prev = sp;
        }
        if (g[i].m_0 && (x || c != ' ')) {
            x += g[i].m_0->m_0;
            if (next)
                x -= g[i].m_0->m_8;
        }
        i++;
        c = next;
    }
    for (i = 0; i < n; i++)
        if (g[i].m_0)
            GUI_HashDel(m_20, GUI_CharAt(ansi, s, i));
    GAM_FreeDbg(g);
    return m_18 + y;
}
