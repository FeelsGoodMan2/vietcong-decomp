#include <windows.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_GAM_matW {
    float m[16];
};

struct s_ED_link32 {
    int m_00;
    s_ED_link32 *m_next;
};

struct s_ED_obj80_32 {
    int m_00[15];
    s_ED_link32 *m_3c;
};

class c_GAM_wnode32 {
public:
    int m_00[3];
    s_GAM_matW m_world;

    s_GAM_matW GetWorld(); // 0x10032ee0
};

struct s_ED_nod32 {
    void *m_00;
    c_GAM_wnode32 *m_wn;
    char m_name[64];
    int m_48[4];
    unsigned int m_flags;
    float m_5c;
    int m_60[2];
    unsigned int m_nChildren;
    s_ED_nod32 **m_children;
    int m_70[3];
    int m_type;
    void *m_80;
    int m_84[5];
    int m_98;
};

struct s_ED_slot32 {
    int m_00[2];
    s_ED_nod32 *m_node;
};

struct s_ED_sel32 {
    unsigned int m_id;
    s_ED_nod32 *m_node;
};

struct s_ED_cmd32 {
    int m_size;
    s_ED_cmd32 *m_next;
    s_ED_cmd32 *m_prev;
    int m_type;
    int m_group;
    int m_data[1];
};

class c_ED_undo32 {
public:
    int m_flags;
    int m_04[3];
    s_ED_cmd32 *m_undoHead;
    s_ED_cmd32 *m_undoTail;
    s_ED_cmd32 *m_redoHead;

    void FreeChain(s_ED_cmd32 *p); // 0x1005fe20
};

class c_ED_entList32 {
public:
    void UniqueName(unsigned int id, int a);         // 0x10044710
    void SetBesFlags(unsigned int f);                // 0x10047760
    s_ED_nod32 *GetFirstSel();                       // 0x1004ab80
    void Add(s_ED_sel32 *s);                         // 0x1004ac10
    void Remove(s_ED_sel32 *s);                      // 0x1004aea0
    void ComSel_SetObj_ReflType(int v);              // 0x1004b530
    void ComSel_SetObj_DBType(int v);                // 0x1004b590
    void SetWpFlags(unsigned long f);                // 0x1004b8c0
};

struct s_ED_texLst32 {
    s_ED_nod32 *m_node;
    int m_flag;
    s_ED_texLst32 *m_next;
};

struct s_ED_itemRange32 {
    unsigned int m_min;
    unsigned int m_max;
};

struct s_ED_itemGrp32 {
    char *m_name;
    unsigned int m_nRanges;
    s_ED_itemRange32 *m_ranges;
};

struct s_GAM_itemDef32 {
    unsigned int m_wtxtId;
    int m_pad[10];
};

struct s_ED_eyedrop32 {
    int m_active;     // 106aa0c8
    int m_04;         // 106aa0cc
    int m_mode;       // 106aa0d0
    unsigned int *m_pDword; // 106aa0d4
    char *m_pByteR;   // 106aa0d8
    char *m_pByteG;   // 106aa0dc
    char *m_pByteB;   // 106aa0e0
    float *m_pFltR;   // 106aa0e4
    float *m_pFltG;   // 106aa0e8
    float *m_pFltB;   // 106aa0ec
    HWND m_hBtn;      // 106aa0f0
    HWND m_hEditR;    // 106aa0f4
    HWND m_hEditG;    // 106aa0f8
    HWND m_hEditB;    // 106aa0fc
    int m_38;         // 106aa100
    int m_3c;         // 106aa104
    unsigned int m_oldMode; // 106aa108
};

struct s_COM_sarea;
struct s_BES_Portal;
struct s_COM_SceneLightFog;

#define V32_1(n) virtual void V_##n();
#define V32_4(n) V32_1(n##_0) V32_1(n##_1) V32_1(n##_2) V32_1(n##_3)
#define V32_16(n) V32_4(n##_0) V32_4(n##_1) V32_4(n##_2) V32_4(n##_3)
#define V32_64(n) V32_16(n##_0) V32_16(n##_1) V32_16(n##_2) V32_16(n##_3)

class c_GAM_drv32 {
public:
    V32_16(a) V32_4(b) V32_4(c)
    virtual HWND GetHwnd();        // 0x60
    virtual HINSTANCE GetHinst();  // 0x64
    virtual void V68();
    virtual void V6c();
    virtual float *GetCamPos();    // 0x70
    V32_64(e) V32_64(f) V32_16(g) V32_16(h)
    virtual void LightVfn2f4(void *l, int v); // 0x2f4
    virtual void V2f8();
    virtual void V2fc();
    virtual void V300();
    virtual void LightVfn304(void *l, int v); // 0x304
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *path, char *dir);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_SPO_UpdatePortalProperties(s_BES_Portal *p);
__declspec(dllimport) void COM_SPO_UpdatePortalDependances(s_BES_Portal *p);
__declspec(dllimport) s_ED_nod32 *COM_SPO_GetSPOPortalNOD(void *p);
__declspec(dllimport) void *SPO_GetSectorUserData(void *sec);
__declspec(dllimport) unsigned long *COM_REN_GetBackgroudFogColorPtr();
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long flags);
__declspec(dllimport) void *BF_FileCreate(char *name, int flags);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long sz);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *buf, unsigned long sz);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) char *UNI_UniToAnsi(unsigned short *src, char *dst, int maxLen);

void GAM_FreeNodeLinks(s_ED_nod32 *n);                                            // 0x10039780
BOOL CALLBACK ED_FaunaProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);               // 0x100397f0
s_ED_texLst32 *GAM_CollectNods13(s_ED_nod32 *n);                                  // 0x100399b0
BOOL CALLBACK ED_TexListProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);             // 0x10039a40
int GAM_1003a110();                                                               // 0x1003a110
c_Vector3 GAM_Dehomogenize(const s_GAM_matW *h);                                  // 0x100499d0
int GAM_Tree58Find(void *p);                                                      // 0x1004a260
void ED_UnlinkItem(s_ED_nod32 *n, void *it);                                      // 0x1004b650
void GAM_TreeAddItem(s_ED_nod32 *n, void *it);                                    // 0x1004b760
void ED_ApplySelView(int on);                                                     // 0x1004e690
void ED_ChangeMode(unsigned long mode, int update);                               // 0x1004e910
void GAM_10058b90(HWND h, unsigned int ctrlId);                                   // 0x10058b90
BOOL ED_AskOpenScs(char *name);                                                   // 0x100594f0
BOOL ED_AskSaveScs(char *name);                                                   // 0x100595d0
BOOL ED_AskOpenScript(char *name);                                                // 0x100596b0
void ED_InitCtl(HWND h, int id);                                                  // 0x10069770
void ED_PropApply(HWND h, int id);                                                // 0x1006d910
void ED_LayoutProps(HWND h, int init);                                            // 0x10070bd0
void ED_LightDlgSync(HWND h);                                                     // 0x100722d0
void ED_PickLightColor(HWND h);                                                   // 0x100740e0
void GAM_DlgPickColor(HWND h, int idR, int idG, int idB);                         // 0x100741e0
void ED_EditLod(HWND h);                                                          // 0x100744b0
void ED_CmdFlags(int a, int b, int d, int e, int f, int g, int h);                // 0x100747c0
void ED_CmdSelFlags(int a, int b, int c);                                         // 0x100748c0
BOOL CALLBACK GAM_SoundPickDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp);           // 0x10074b20
LRESULT CALLBACK ED_SpinFloatProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);        // 0x10075150
BOOL CALLBACK ED_SareaDlgProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp);          // 0x1008b1b0
BOOL CALLBACK GAM_10138bc0(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);            // 0x10138bc0
void GAM_GetLevelSubDir(char *out);                                               // 0x10139370

extern int g_101fc400;
extern char g_1021e8fc[];
extern OPENFILENAMEA g_10226e70;
extern c_ED_entList32 g_1022fc70;
extern s_ED_slot32 **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel32 *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1025324c;
extern unsigned long g_10253260;
extern char g_102535dc[];
extern HWND g_10393788;
extern int g_1054d330;
extern s_ED_nod32 *g_1054d33c;
extern int g_1054d360;
extern int g_1054d364;
extern int g_1054d368;
extern int g_1054d36c;
extern int g_1054d370;
extern int g_1054d374;
extern int g_1054d384;
extern int g_1054d3a0;
extern int g_1054d7c8;
extern int g_1054d7f0;
extern int g_1054d7f4;
extern unsigned int g_1054d80c;
extern char g_1054d818;
extern char g_1054d819;
extern char g_1054d81a;
extern int g_1054d8b0;
extern int g_1054d8b4;
extern int g_1054d8b8;
extern int g_1054d8bc;
extern int g_1054d8c8;
extern int g_1054d8dc;
extern int g_1054d8e0;
extern int g_1054d8e4;
extern int g_1054d8e8;
extern int g_1054d8ec;
extern int g_1054d8f0;
extern int g_1054d8f4;
extern int g_1054d910;
extern int g_1054d918;
extern unsigned long g_1054d91c;
extern unsigned int g_1054d920;
extern int g_1054d924;
extern unsigned int g_1054d928;
extern unsigned int g_1054d92c;
extern unsigned int g_1054d930;
extern char g_1054d938[];
extern int g_1054d978;
extern int g_1054d97c;
extern int g_1054d990;
extern int g_1054dac4;
extern c_ED_undo32 g_1054eee8;
extern RECT g_106a1fdc;
extern s_ED_nod32 *g_106a1ff0;
extern int g_106a1ffc[500];
extern s_COM_SceneLightFog g_106a5264;
extern int g_106a5268;
extern unsigned int g_106a5280;
extern s_ED_eyedrop32 g_106aa0c8;
extern unsigned int g_106ab768;
extern unsigned int g_106abb88;
extern s_ED_itemGrp32 *g_106abb8c;
extern s_ED_texLst32 *g_106abba0;
extern s_GAM_itemDef32 g_106bf1ac[];
extern c_GAM_drv32 *g_1077748c;
extern HANDLE g_1077774c;
extern int g_10778320;
extern unsigned int g_10778324;

static inline void AppendUndoFree32(s_ED_cmd32 *cmd)
{
    if (g_1054eee8.m_redoHead) {
        s_ED_cmd32 *p = g_1054eee8.m_redoHead;
        while (p) {
            s_ED_cmd32 *nx = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = nx;
        }
        g_1054eee8.m_redoHead = 0;
    }
    cmd->m_group = g_1025324c;
    if (g_1054eee8.m_undoHead) {
        g_1054eee8.m_undoTail->m_next = cmd;
        cmd->m_prev = g_1054eee8.m_undoTail;
        cmd->m_next = 0;
        g_1054eee8.m_undoTail = cmd;
    } else {
        g_1054eee8.m_undoTail = cmd;
        g_1054eee8.m_undoHead = cmd;
        cmd->m_next = 0;
        cmd->m_prev = 0;
    }
    g_1054eee8.m_flags |= 3;
}

static inline void AppendUndoChain32(s_ED_cmd32 *cmd)
{
    if (g_1054eee8.m_redoHead) {
        g_1054eee8.FreeChain(g_1054eee8.m_redoHead);
        g_1054eee8.m_redoHead = 0;
    }
    cmd->m_group = g_1025324c;
    if (g_1054eee8.m_undoHead) {
        g_1054eee8.m_undoTail->m_next = cmd;
        cmd->m_prev = g_1054eee8.m_undoTail;
        cmd->m_next = 0;
        g_1054eee8.m_undoTail = cmd;
    } else {
        g_1054eee8.m_undoTail = cmd;
        g_1054eee8.m_undoHead = cmd;
        cmd->m_next = 0;
        cmd->m_prev = 0;
    }
    g_1054eee8.m_flags |= 3;
}

static inline c_Vector3 Dehomog32(const s_GAM_matW *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = 0.0f; r.y = 0.0f; r.z = 0.0f;
        return r;
    }
    float inv = 1.0f / m->m[15];
    r.x = m->m[12] * inv;
    r.y = m->m[13] * inv;
    r.z = m->m[14] * inv;
    return r;
}

static inline void StartEyedropFloat32(float *r, float *g, float *b, HWND hBtn, HWND hR, HWND hG, HWND hB)
{
    if (g_106aa0c8.m_active == 1 || !r || !g || !b)
        return;
    g_106aa0c8.m_04 = 0;
    g_106aa0c8.m_pFltR = r;
    g_106aa0c8.m_pFltG = g;
    g_106aa0c8.m_pFltB = b;
    g_106aa0c8.m_hBtn = hBtn;
    g_106aa0c8.m_hEditR = hR;
    g_106aa0c8.m_hEditG = hG;
    g_106aa0c8.m_hEditB = hB;
    g_106aa0c8.m_38 = -1;
    g_106aa0c8.m_3c = -1;
    g_106aa0c8.m_oldMode = g_106ab768;
    ED_ChangeMode(9, 0);
    g_106aa0c8.m_mode = 3;
    g_106aa0c8.m_active = 1;
}

static inline void StartEyedropDword32(unsigned int *p, HWND hBtn, HWND hR, HWND hG, HWND hB)
{
    if (g_106aa0c8.m_active == 1 || !p)
        return;
    g_106aa0c8.m_04 = 0;
    g_106aa0c8.m_pDword = p;
    g_106aa0c8.m_hBtn = hBtn;
    g_106aa0c8.m_hEditR = hR;
    g_106aa0c8.m_hEditG = hG;
    g_106aa0c8.m_hEditB = hB;
    g_106aa0c8.m_38 = -1;
    g_106aa0c8.m_3c = -1;
    g_106aa0c8.m_oldMode = g_106ab768;
    ED_ChangeMode(9, 0);
    g_106aa0c8.m_mode = 1;
    g_106aa0c8.m_active = 1;
}

static inline void StartEyedropByte32(char *r, char *g, char *b, HWND hBtn, HWND hR, HWND hG, HWND hB)
{
    if (g_106aa0c8.m_active == 1 || !r || !g || !b)
        return;
    g_106aa0c8.m_04 = 0;
    g_106aa0c8.m_pByteR = r;
    g_106aa0c8.m_pByteG = g;
    g_106aa0c8.m_pByteB = b;
    g_106aa0c8.m_hBtn = hBtn;
    g_106aa0c8.m_hEditR = hR;
    g_106aa0c8.m_hEditG = hG;
    g_106aa0c8.m_hEditB = hB;
    g_106aa0c8.m_38 = -1;
    g_106aa0c8.m_3c = -1;
    g_106aa0c8.m_oldMode = g_106ab768;
    ED_ChangeMode(9, 0);
    g_106aa0c8.m_mode = 2;
    g_106aa0c8.m_active = 1;
}

static inline char GetPortalByte32(int off)
{
    char b = *((char *)g_1022fc9c[0].m_node->m_80 + off);
    for (unsigned int i = 1; i < g_1022fca0; i++) {
        if (*((char *)g_1022fc9c[i].m_node->m_80 + off) != b)
            return 0;
    }
    return b;
}

static inline int GetNodeSlotId32(s_ED_nod32 *n)
{
    if (n->m_flags & 8)
        return n->m_98;
    if (n->m_00)
        return GAM_Tree58Find(n->m_00);
    return -1;
}

// STUB: GAME 0x10075660 frame layout and WM_COMMAND switch register choice
BOOL CALLBACK ED_Dlg5(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (g_1054d330) {
        if (g_10393788 != GetFocus()) {
            if (g_10393788) {
                g_10393788 = GetFocus();
                ED_LightDlgSync(w);
            } else {
                g_10393788 = GetFocus();
            }
        }
    }

    switch (m) {
    case WM_DRAWITEM:
        GAM_10058b90(w, ((DRAWITEMSTRUCT *)lp)->CtlID);
        return 0;

    case WM_DESTROY:
        g_10393788 = 0;
        ED_ApplySelView(0);
        g_1054d330 = 0;
        if (g_106abb8c) {
            for (unsigned int i = 0; i < g_106abb88; i++) {
                if (g_106abb8c->m_name) {
                    HeapFree(g_1077774c, 0, g_106abb8c->m_name);
                    g_106abb8c->m_name = 0;
                }
                if (g_106abb8c->m_ranges) {
                    HeapFree(g_1077774c, 0, g_106abb8c->m_ranges);
                    g_106abb8c->m_ranges = 0;
                }
            }
            if (g_106abb8c) {
                HeapFree(g_1077774c, 0, g_106abb8c);
                g_106abb8c = 0;
            }
            g_106abb88 = 0;
        }
        return 0;

    case WM_NOTIFY:
        if (wp == 0x4fa) {
            g_10393788 = g_1077748c->GetHwnd();
            ED_SpinFloatProc(w, WM_NOTIFY, 0, lp);
        }
        return 0;

    case WM_INITDIALOG:
        {
            g_10393788 = 0;
            if (w) {
                SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                    g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
            }
            ED_LayoutProps(w, 1);
            g_1054d330 = (int)w;
            if (g_1022fca0 == 1 && g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_type == 0x106) {
                EnableWindow(GetDlgItem(w, 0x440), FALSE);
                EnableWindow(GetDlgItem(w, 0x42f), FALSE);
                EnableWindow(GetDlgItem(w, 0x40d), FALSE);
            }
            if (!g_106abb8c && g_1022fca0 == 1 && g_1022fc9c[0].m_id
                && g_1022fc94[g_1022fc9c[0].m_id]->m_node
                && g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_type == 0x13) {
                GAM_1003a110();
                for (unsigned int gi = 0; gi < g_106abb88; gi++)
                    SendDlgItemMessageA(w, 0x53a, CB_ADDSTRING, 0, (LPARAM)g_106abb8c[gi].m_name);

                unsigned int *pItem = (unsigned int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
                unsigned int foundGrp;
                for (foundGrp = 0; foundGrp < g_106abb88; foundGrp++) {
                    unsigned int r;
                    for (r = 0; r < g_106abb8c[foundGrp].m_nRanges; r++) {
                        if (*pItem >= g_106abb8c[foundGrp].m_ranges[r].m_min
                            && *pItem <= g_106abb8c[foundGrp].m_ranges[r].m_max)
                            break;
                    }
                    if (r < g_106abb8c[foundGrp].m_nRanges)
                        break;
                }
                if (foundGrp < g_106abb88) {
                    SendDlgItemMessageA(w, 0x53a, CB_SETCURSEL, foundGrp, 0);
                    int idx = 0;
                    for (unsigned int r = 0; r < g_106abb8c[foundGrp].m_nRanges; r++) {
                        for (unsigned int k = g_106abb8c[foundGrp].m_ranges[r].m_min;
                             k <= g_106abb8c[foundGrp].m_ranges[r].m_max; k++) {
                            if (g_106bf1ac[k].m_wtxtId) {
                                char tmp[256];
                                char *s = UNI_UniToAnsi(WTXT_Get(g_106bf1ac[k].m_wtxtId), tmp, 0x40);
                                SendDlgItemMessageA(w, 0x53c, CB_ADDSTRING, 0, (LPARAM)s);
                                if (k == *pItem)
                                    SendDlgItemMessageA(w, 0x53c, CB_SETCURSEL, idx, 0);
                                idx++;
                            }
                        }
                    }
                }
            }
            LONG prev = SetWindowLongA(GetDlgItem(w, 0x4fa), GWL_WNDPROC, (LONG)ED_SpinFloatProc);
            SetWindowLongA(GetDlgItem(w, 0x4fa), GWL_USERDATA, prev);
            HWND mainHw = g_1077748c->GetHwnd();
            if (GetFocus() != mainHw)
                SetFocus(GetDlgItem(w, 0x40c));
        }
        return 0;

    case WM_COMMAND:
        if (wp == 0 && lp == 0) {
            ED_LightDlgSync(w);
            return 0;
        }
        switch (LOWORD(wp)) {
        case IDOK:
            ED_LightDlgSync(w);
            return 0;

        case IDCANCEL:
            SetFocus(g_1077748c->GetHwnd());
            return 0;

        case 0x40c:
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x41e);
                HWND hG = GetDlgItem(w, 0x41d);
                HWND hR = GetDlgItem(w, 0x41c);
                HWND hBtn = GetDlgItem(w, 0x40c);
                float *c = (float *)g_1054d33c->m_80;
                StartEyedropFloat32(c, c + 1, c + 2, hBtn, hR, hG, hB);
            } else {
                ED_PickLightColor(w);
            }
            InvalidateRect(GetDlgItem(w, 0x40c), 0, FALSE);
            return 0;

        case 0x40d:
            if (g_1022fca0 > 1) {
                COM_message("Valid for single selection only");
                return 0;
            }
            {
                g_106a1ff0->m_wn->GetWorld();
                c_Vector3 p = GAM_Dehomogenize(&g_106a1ff0->m_wn->m_world);
                float *cp = g_1077748c->GetCamPos();
                float dx = cp[0] - p.x;
                float dy = cp[1] - p.y;
                float dz = cp[2] - p.z;
                char buf[100];
                sprintf(buf, "%2.1f", sqrt(dz * dz + dy * dy + dx * dx));
                SetDlgItemTextA(w, 0x42f, buf);
                ED_LightDlgSync(w);
            }
            return 0;

        case 0x40e:
            {
                char path[256];
                strcpy(path, g_1054d938);
                if (ED_AskOpenScript(path)) {
                    char dir[256];
                    GAM_GetLevelSubDir(dir);
                    strcat(dir, "\\scripts\\");
                    COM_TXT_ReleativeToDir(path, g_102535dc);
                    COM_TXT_ReleativeToDir(path, dir);
                    if (!COM_TXT_strings_same(path, g_1054d938) && g_1022fca0) {
                        if (!g_1054dac4) {
                            int sz = strlen(path) + 0x19;
                            s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, sz);
                            cmd->m_size = sz;
                            cmd->m_type = 0x4f;
                            strcpy((char *)cmd->m_data, path);
                            AppendUndoChain32(cmd);
                        }
                        strcpy((char *)g_1022fc70.GetFirstSel()->m_80 + 4, path);
                    }
                }
            }
            return 0;

        case 0x40f:
            if (g_1022fca0) {
                if (!g_1054dac4) {
                    int sz = strlen(g_1021e8fc) + 0x19;
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, sz);
                    cmd->m_size = sz;
                    cmd->m_type = 0x4f;
                    strcpy((char *)cmd->m_data, g_1021e8fc);
                    AppendUndoChain32(cmd);
                }
                strcpy((char *)g_1022fc70.GetFirstSel()->m_80 + 4, g_1021e8fc);
            }
            return 0;

        case 0x410:
            {
                unsigned int *res = (unsigned int *)DialogBoxParamA(g_1077748c->GetHinst(), (LPCSTR)0xac, w, ED_FaunaProc, 0);
                if (res) {
                    g_1054d80c |= *res;
                    for (unsigned int i = 0; i < g_1022fca0; i++)
                        *(unsigned int *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 |= *res;
                    ED_InitCtl(w, 0x4ab);
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x57;
                    cmd->m_data[0] = *res;
                    AppendUndoFree32(cmd);
                }
            }
            return 0;

        case 0x411:
            {
                int selIds[50];
                int cnt = SendDlgItemMessageA(w, 0x4ab, LB_GETSELITEMS, 50, (LPARAM)selIds);
                if (cnt > 0) {
                    unsigned int mask = 0;
                    for (int i = 0; i < cnt; i++) {
                        char txt[64];
                        SendDlgItemMessageA(w, 0x4ab, LB_GETTEXT, selIds[i], (LPARAM)txt);
                        if (strstr(txt, "Butterfly")) mask |= 0x001;
                        else if (strstr(txt, "Dragonfly")) mask |= 0x002;
                        else if (strstr(txt, "Wasp")) mask |= 0x004;
                        else if (strstr(txt, "Fly")) mask |= 0x008;
                        else if (strstr(txt, "Frog")) mask |= 0x010;
                        else if (strstr(txt, "Parrot")) mask |= 0x020;
                        else if (strstr(txt, "Dove")) mask |= 0x040;
                        else if (strstr(txt, "Rat")) mask |= 0x080;
                        else if (strstr(txt, "Duck")) mask |= 0x100;
                        else if (strstr(txt, "Hen")) mask |= 0x200;
                        else if (strstr(txt, "Buffalo")) mask |= 0x400;
                    }
                    g_1054d80c &= ~mask;
                    for (unsigned int j = 0; j < g_1022fca0; j++)
                        *(unsigned int *)g_1022fc94[g_1022fc9c[j].m_id]->m_node->m_80 &= ~mask;
                    ED_InitCtl(w, 0x4ab);
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x58;
                    cmd->m_data[0] = mask;
                    AppendUndoFree32(cmd);
                }
            }
            return 0;

        case 0x412:
            {
                g_1054d33c->m_wn->GetWorld();
                c_Vector3 p = Dehomog32(&g_1054d33c->m_wn->m_world);
                float *cp = g_1077748c->GetCamPos();
                float dx = p.x - cp[0];
                float dy = p.y - cp[1];
                float dz = p.z - cp[2];
                if (g_1022fca0 == 1) {
                    *(float *)((char *)g_1054d33c->m_80 + 0xc) = (float)sqrt(dz * dz + dy * dy + dx * dx);
                    COM_SPO_UpdatePortalProperties((s_BES_Portal *)g_1054d33c->m_80);
                    ED_InitCtl(w, 0x4b8);
                }
            }
            return 0;

        case 0x413:
            if (g_1022fca0 == 1) {
                g_1054d33c->m_wn->GetWorld();
                c_Vector3 p = Dehomog32(&g_1054d33c->m_wn->m_world);
                float *cp = g_1077748c->GetCamPos();
                float dx = p.x - cp[0];
                float dy = p.y - cp[1];
                float dz = p.z - cp[2];
                *(float *)((char *)g_1054d33c->m_80 + 0x10) = (float)sqrt(dz * dz + dy * dy + dx * dx);
                COM_SPO_UpdatePortalProperties((s_BES_Portal *)g_1054d33c->m_80);
                ED_InitCtl(w, 0x4b9);
            }
            return 0;

        case 0x414:
            if (g_1022fca0 == 1) {
                g_1054d33c->m_wn->GetWorld();
                c_Vector3 p = Dehomog32(&g_1054d33c->m_wn->m_world);
                float *cp = g_1077748c->GetCamPos();
                float dx = p.x - cp[0];
                float dy = p.y - cp[1];
                float dz = p.z - cp[2];
                float d = (float)sqrt(dy * dy + dx * dx + dz * dz);
                float *po = (float *)g_1054d33c->m_80;
                if (d > po[3])
                    d = po[3];
                po[5] = d;
                COM_SPO_UpdatePortalProperties((s_BES_Portal *)g_1054d33c->m_80);
                ED_InitCtl(w, 0x4ba);
            }
            return 0;

        case 0x415:
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                if (g_1022fca0 != 1) {
                    COM_message("ERROR: Pipeta can be used only for a single selection.");
                    return 0;
                }
                HWND hB = GetDlgItem(w, 0x4b6);
                HWND hG = GetDlgItem(w, 0x4b5);
                HWND hR = GetDlgItem(w, 0x4b4);
                HWND hBtn = GetDlgItem(w, 0x415);
                char *po = (char *)g_1022fc9c[0].m_node->m_80;
                StartEyedropByte32(po + 0x18, po + 0x19, po + 0x1a, hBtn, hR, hG, hB);
                return 0;
            }
            {
                unsigned char cr = (unsigned char)GetPortalByte32(0x18);
                unsigned char cg = (unsigned char)GetPortalByte32(0x19);
                unsigned char cb = (unsigned char)GetPortalByte32(0x1a);
                COLORREF cust[16];
                for (int ci = 0; ci < 16; ci++) {
                    int g = ((int)((float)ci * (1.0f / 15.0f) * 255.0f)) & 0xff;
                    cust[ci] = (g << 16) | (g << 8) | g;
                }
                CHOOSECOLORA cc;
                memset(&cc, 0, sizeof(cc));
                cc.lStructSize = sizeof(cc);
                cc.hwndOwner = w;
                cc.rgbResult = ((unsigned int)cb << 16) | ((unsigned int)cg << 8) | cr;
                cc.lpCustColors = cust;
                cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                if (ChooseColorA(&cc)) {
                    char oldR = GetPortalByte32(0x18);
                    char newR = (char)(cc.rgbResult & 0xff);
                    for (unsigned int i = 0; i < g_1022fca0; i++) {
                        char *po = (char *)g_1022fc9c[i].m_node->m_80;
                        po[0x18] = newR;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    if (oldR != newR) {
                        s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                        cmd->m_size = 0x18;
                        cmd->m_type = 0x66;
                        cmd->m_data[0] = (unsigned char)newR;
                        AppendUndoFree32(cmd);
                    }

                    char oldG = GetPortalByte32(0x19);
                    char newG = (char)((cc.rgbResult >> 8) & 0xff);
                    for (unsigned int j = 0; j < g_1022fca0; j++) {
                        char *po = (char *)g_1022fc9c[j].m_node->m_80;
                        po[0x19] = newG;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    if (oldG != newG) {
                        s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                        cmd->m_size = 0x18;
                        cmd->m_type = 0x67;
                        cmd->m_data[0] = (unsigned char)newG;
                        AppendUndoFree32(cmd);
                    }

                    char oldB = GetPortalByte32(0x1a);
                    char newB = (char)((cc.rgbResult >> 16) & 0xff);
                    for (unsigned int k = 0; k < g_1022fca0; k++) {
                        char *po = (char *)g_1022fc9c[k].m_node->m_80;
                        po[0x1a] = newB;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    if (oldB != newB) {
                        s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                        cmd->m_size = 0x18;
                        cmd->m_type = 0x68;
                        cmd->m_data[0] = (unsigned char)newB;
                        AppendUndoFree32(cmd);
                    }

                    ED_InitCtl(w, 0x4b4);
                    ED_InitCtl(w, 0x4b5);
                    ED_InitCtl(w, 0x4b6);
                    GAM_10058b90(w, 0x415);
                }
            }
            return 0;

        case 0x416:
            {
                s_ED_nod32 *nd = g_1022fc9c[0].m_node ? g_1022fc9c[0].m_node : g_1022fc94[g_1022fc9c[0].m_id]->m_node;
                float *ud = (float *)SPO_GetSectorUserData(*(void **)nd->m_80);
                if (GetKeyState(VK_SHIFT) & 0x4000) {
                    HWND hB = GetDlgItem(w, 0x47b);
                    HWND hG = GetDlgItem(w, 0x479);
                    HWND hR = GetDlgItem(w, 0x477);
                    HWND hBtn = GetDlgItem(w, 0x416);
                    StartEyedropFloat32(ud + 2, ud + 3, ud + 4, hBtn, hR, hG, hB);
                } else {
                    GAM_DlgPickColor(w, 0x477, 0x479, 0x47b);
                    ED_LightDlgSync(w);
                }
                InvalidateRect(GetDlgItem(w, 0x416), 0, FALSE);
            }
            return 0;

        case 0x417:
            {
                s_ED_nod32 *nd = g_1022fc9c[0].m_node ? g_1022fc9c[0].m_node : g_1022fc94[g_1022fc9c[0].m_id]->m_node;
                float *ud = (float *)SPO_GetSectorUserData(*(void **)nd->m_80);
                if (GetKeyState(VK_SHIFT) & 0x4000) {
                    HWND hB = GetDlgItem(w, 0x47e);
                    HWND hG = GetDlgItem(w, 0x47d);
                    HWND hR = GetDlgItem(w, 0x47c);
                    HWND hBtn = GetDlgItem(w, 0x417);
                    StartEyedropFloat32(ud + 9, ud + 10, ud + 11, hBtn, hR, hG, hB);
                } else {
                    GAM_DlgPickColor(w, 0x47c, 0x47d, 0x47e);
                    ED_LightDlgSync(w);
                }
                InvalidateRect(GetDlgItem(w, 0x417), 0, FALSE);
            }
            return 0;

        case 0x418:
            {
                s_ED_nod32 *nd = g_1022fc9c[0].m_node ? g_1022fc9c[0].m_node : g_1022fc94[g_1022fc9c[0].m_id]->m_node;
                float *ud = (float *)SPO_GetSectorUserData(*(void **)nd->m_80);
                if (GetKeyState(VK_SHIFT) & 0x4000) {
                    HWND hB = GetDlgItem(w, 0x487);
                    HWND hG = GetDlgItem(w, 0x486);
                    HWND hR = GetDlgItem(w, 0x485);
                    HWND hBtn = GetDlgItem(w, 0x418);
                    StartEyedropFloat32(ud + 13, ud + 14, ud + 15, hBtn, hR, hG, hB);
                } else {
                    GAM_DlgPickColor(w, 0x485, 0x486, 0x487);
                    ED_LightDlgSync(w);
                }
                InvalidateRect(GetDlgItem(w, 0x418), 0, FALSE);
            }
            return 0;

        case 0x419:
            g_1054d8b0 = !g_1054d8b0;
            return 0;

        case 0x41a:
            g_1054d8bc = !g_1054d8bc;
            return 0;

        case 0x41b:
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x497);
                HWND hG = GetDlgItem(w, 0x496);
                HWND hR = GetDlgItem(w, 0x495);
                HWND hBtn = GetDlgItem(w, 0x41b);
                unsigned int *p = (unsigned int *)COM_REN_GetBackgroudFogColorPtr();
                StartEyedropDword32(p, hBtn, hR, hG, hB);
            } else {
                GAM_DlgPickColor(w, 0x495, 0x496, 0x497);
                ED_LightDlgSync(w);
            }
            InvalidateRect(GetDlgItem(w, 0x41b), 0, FALSE);
            return 0;

        case 0x424:
            g_1054d8dc = !g_1054d8dc;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x425:
            g_1054d8e4 = !g_1054d8e4;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x426:
            g_1054d360 = (g_1054d360 < 0) ? 1 : !g_1054d360;
            ED_CmdSelFlags(g_1054d360, -1, -1);
            return 0;

        case 0x427:
            g_1054d364 = (g_1054d364 < 0) ? 1 : !g_1054d364;
            ED_CmdSelFlags(-1, g_1054d364, -1);
            return 0;

        case 0x465:
            g_1054d368 = (g_1054d368 < 0) ? 1 : !g_1054d368;
            ED_CmdSelFlags(-1, -1, g_1054d368);
            return 0;

        case 0x428:
            g_1054d8f0 = !g_1054d8f0;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x45b:
            g_1054d8e0 = !g_1054d8e0;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x466:
            g_1054d8e8 = !g_1054d8e8;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x467:
            g_1054d8f4 = !g_1054d8f4;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x470:
            g_1054d8ec = !g_1054d8ec;
            ED_CmdFlags(g_1054d8dc, g_1054d8e4, g_1054d8f0, g_1054d8e0, g_1054d8e8, g_1054d8f4, g_1054d8ec);
            return 0;

        case 0x429:
            g_1054d91c ^= 1;
            g_1022fc70.SetWpFlags(g_1054d91c);
            return 0;

        case 0x462:
            g_1054d91c ^= 2;
            g_1022fc70.SetWpFlags(g_1054d91c);
            return 0;

        case 0x42a:
            {
                unsigned int fl = g_1054d33c->m_flags;
                if (!g_1054d920)
                    fl |= 0x200;
                else
                    fl &= ~0x200u;
                g_1022fc70.SetBesFlags(fl);
                if (fl & 0x200) {
                    for (unsigned int i = 0; i < g_1022fca0; i++) {
                        s_ED_nod32 *nd = g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                        if (nd->m_type == 1 && nd->m_80) {
                            s_ED_obj80_32 *o = (s_ED_obj80_32 *)nd->m_80;
                            while (o->m_3c) {
                                s_ED_link32 *cur = o->m_3c;
                                o->m_3c = cur->m_next;
                                if (cur)
                                    HeapFree(g_1077774c, 0, cur);
                            }
                        }
                        for (unsigned int c = 0; c < nd->m_nChildren; c++)
                            GAM_FreeNodeLinks(nd->m_children[c]);
                    }
                }
            }
            return 0;

        case 0x42b:
            {
                for (unsigned int i0 = 0; i0 < g_1022fca0; i0++)
                    ((int *)g_1022fc94[g_1022fc9c[i0].m_id]->m_node->m_80)[4] = 0;
            }
            return 0;

        case 0x42c:
            {
                for (unsigned int i1 = 0; i1 < g_1022fca0; i1++)
                    ((int *)g_1022fc94[g_1022fc9c[i1].m_id]->m_node->m_80)[4] = 1;
            }
            return 0;

        case 0x42d:
            {
                for (unsigned int i2 = 0; i2 < g_1022fca0; i2++)
                    ((int *)g_1022fc94[g_1022fc9c[i2].m_id]->m_node->m_80)[4] = 2;
            }
            return 0;

        case 0x433:
            g_1054d928 = !g_1054d928;
            if (g_1054d928)
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags | 0x400);
            else
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags & ~0x400u);
            return 0;

        case 0x442:
            g_1054d8b8 = SendMessageA(GetDlgItem(w, 0x442), LB_GETCARETINDEX, 0, 0);
            if (HIWORD(wp) == LBN_DBLCLK)
                ED_EditLod(w);
            return 0;

        case 0x45e:
            {
                unsigned int sel = SendMessageA(GetDlgItem(w, 0x45e), CB_GETCURSEL, 0, 0);
                if (sel < 4 && (int)sel != g_1054d910) {
                    g_1054d910 = sel;
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x4a;
                    cmd->m_data[0] = sel;
                    AppendUndoChain32(cmd);
                    g_1022fc70.ComSel_SetObj_ReflType(sel);
                }
            }
            return 0;

        case 0x461:
            {
                unsigned int sel = SendMessageA(GetDlgItem(w, 0x461), CB_GETCURSEL, 0, 0);
                if (sel < 3 && (int)sel != g_1054d918) {
                    g_1054d918 = sel;
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x4c;
                    cmd->m_data[0] = sel;
                    AppendUndoChain32(cmd);
                    g_1022fc70.ComSel_SetObj_DBType(sel);
                }
            }
            return 0;

        case 0x469:
            {
                g_10253260 = g_1054d978;
                HWND hw = g_1077748c->GetHwnd();
                HINSTANCE hi = g_1077748c->GetHinst();
                DialogBoxParamA(hi, "IDD_ED_SCENESAREA", hw, ED_SareaDlgProc, 0);
                INP_Clear(1);
                if ((int)g_10253260 != g_1054d978) {
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x53;
                    cmd->m_data[0] = g_10253260;
                    AppendUndoFree32(cmd);
                    if (g_1022fca0)
                        ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[4] = g_10253260;
                }
                SetDlgItemTextA(w, 0x469, (char *)COM_SAREA_Get(g_1054d978) + 4);
                SetDlgItemTextA(w, 0x46b, (char *)COM_SAREA_Get(g_1054d97c) + 4);
            }
            return 0;

        case 0x46b:
            {
                g_10253260 = g_1054d97c;
                HWND hw = g_1077748c->GetHwnd();
                HINSTANCE hi = g_1077748c->GetHinst();
                DialogBoxParamA(hi, "IDD_ED_SCENESAREA", hw, ED_SareaDlgProc, 0);
                INP_Clear(1);
                if ((int)g_10253260 != g_1054d97c) {
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x54;
                    cmd->m_data[0] = g_10253260;
                    AppendUndoFree32(cmd);
                    if (g_1022fca0)
                        ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[5] = g_10253260;
                }
                SetDlgItemTextA(w, 0x469, (char *)COM_SAREA_Get(g_1054d978) + 4);
                SetDlgItemTextA(w, 0x46b, (char *)COM_SAREA_Get(g_1054d97c) + 4);
            }
            return 0;

        case 0x46f:
            g_1054d92c = !g_1054d92c;
            if (g_1054d92c)
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags | 0x800);
            else
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags & ~0x800u);
            return 0;

        case 0x471:
            if (!g_1054d924)
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags | 0x8000000);
            else
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags & ~0x8000000u);
            return 0;

        case 0x475:
            {
                g_1054d990 ^= 1;
                s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                cmd->m_size = 0x18;
                cmd->m_type = 0x50;
                cmd->m_data[0] = g_1054d990;
                AppendUndoFree32(cmd);
                ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[1] = g_1054d990;
            }
            return 0;

        case 0x476:
            g_1054d930 = !g_1054d930;
            if (g_1054d930)
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags | 0x100000);
            else
                g_1022fc70.SetBesFlags(g_1054d33c->m_flags & ~0x100000u);
            return 0;

        case 0x49c:
            {
                char path[256];
                path[0] = 0;
                if (ED_AskOpenScs(path)) {
                    void *f = BF_FileOpen(path, 0x80000000);
                    if (f) {
                        int data[18];
                        BF_FileRead(f, data, 0x48);
                        for (unsigned int i = 0; i < g_1022fca0; i++) {
                            s_ED_nod32 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                            int *ud = (int *)SPO_GetSectorUserData(*(void **)nd->m_80);
                            data[0] = ud[0];
                            memcpy(ud, data, 0x48);
                        }
                        g_10393788 = GetFocus();
                        ED_InitCtl(w, 0x1f74);
                        ED_InitCtl(w, 0x477);
                        ED_InitCtl(w, 0x479);
                        ED_InitCtl(w, 0x47b);
                        InvalidateRect(GetDlgItem(w, 0x416), 0, FALSE);
                        ED_InitCtl(w, 0x1f75);
                        ED_InitCtl(w, 0x47c);
                        ED_InitCtl(w, 0x47d);
                        ED_InitCtl(w, 0x47e);
                        ED_InitCtl(w, 0x481);
                        ED_InitCtl(w, 0x480);
                        ED_InitCtl(w, 0x47f);
                        InvalidateRect(GetDlgItem(w, 0x417), 0, FALSE);
                        ED_InitCtl(w, 0x1f76);
                        ED_InitCtl(w, 0x485);
                        ED_InitCtl(w, 0x486);
                        ED_InitCtl(w, 0x487);
                        ED_InitCtl(w, 0x488);
                        ED_InitCtl(w, 0x489);
                        InvalidateRect(GetDlgItem(w, 0x418), 0, FALSE);
                        BF_FileClose(f);
                    }
                }
            }
            return 0;

        case 0x49d:
            {
                char path[256];
                path[0] = 0;
                if (ED_AskSaveScs(path)) {
                    void *f = BF_FileCreate(path, 1);
                    if (f) {
                        s_ED_nod32 *nd = g_1022fc9c[0].m_node ? g_1022fc9c[0].m_node : g_1022fc94[g_1022fc9c[0].m_id]->m_node;
                        void *ud = SPO_GetSectorUserData(*(void **)nd->m_80);
                        BF_FileWrite(f, ud, 0x48);
                        BF_FileClose(f);
                    }
                }
            }
            return 0;

        case 0x4b0:
            {
                g_1054d819 = !g_1054d819;
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0xc) = g_1054d819;
                s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                cmd->m_size = 0x18;
                cmd->m_type = 0x5c;
                cmd->m_data[0] = (unsigned char)g_1054d819;
                AppendUndoFree32(cmd);
            }
            return 0;

        case 0x4cf:
            {
                g_1054d81a = !g_1054d81a;
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x24) = g_1054d81a;
                s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                cmd->m_size = 0x18;
                cmd->m_type = 0x62;
                cmd->m_data[0] = (unsigned char)g_1054d81a;
                AppendUndoFree32(cmd);
            }
            return 0;

        case 0x4be:
            {
                int b = (~(*(int *)((char *)g_1022fc9c[0].m_node->m_80 + 0x1c))) & 1;
                int same = 1;
                for (unsigned int i = 1; i < g_1022fca0; i++) {
                    if (((~(*(int *)((char *)g_1022fc9c[i].m_node->m_80 + 0x1c))) & 1) != b) {
                        same = 0;
                        break;
                    }
                }
                if (!same) {
                    g_1054d7f0 = 0;
                    for (unsigned int j = 0; j < g_1022fca0; j++) {
                        int *po = (int *)g_1022fc9c[j].m_node->m_80;
                        po[7] &= ~1;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x69;
                    cmd->m_data[0] = 1;
                    AppendUndoFree32(cmd);
                } else {
                    g_1054d7f0 = b;
                    int nv = !g_1054d7f0;
                    for (unsigned int j = 0; j < g_1022fca0; j++) {
                        int *po = (int *)g_1022fc9c[j].m_node->m_80;
                        if (nv == 1) po[7] &= ~1;
                        else po[7] |= 1;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x69;
                    cmd->m_data[0] = !g_1054d7f0;
                    AppendUndoFree32(cmd);
                }
            }
            return 0;

        case 0x4c1:
            {
                int res = DialogBoxParamA(g_1077748c->GetHinst(), (LPCSTR)0xaf, w, ED_TexListProc, 0);
                if (res == 1) {
                    for (s_ED_texLst32 *t = g_106abba0; t; t = t->m_next) {
                        void *sec = *(void **)t->m_node->m_80;
                        if (t->m_flag == 1) {
                            for (unsigned int i = 0; i < g_1022fca0; i++) {
                                if (g_1022fc9c[i].m_node)
                                    GAM_TreeAddItem(g_1022fc9c[i].m_node, sec);
                                else if (g_1022fc9c[i].m_id)
                                    GAM_TreeAddItem(g_1022fc94[g_1022fc9c[i].m_id]->m_node, sec);
                            }
                        } else {
                            for (unsigned int i = 0; i < g_1022fca0; i++) {
                                if (g_1022fc9c[i].m_node)
                                    ED_UnlinkItem(g_1022fc9c[i].m_node, sec);
                                else if (g_1022fc9c[i].m_id)
                                    ED_UnlinkItem(g_1022fc94[g_1022fc9c[i].m_id]->m_node, sec);
                            }
                        }
                    }
                    ED_InitCtl(w, 0x4c0);
                } else if (res == 2) {
                    for (s_ED_texLst32 *t = g_106abba0; t; t = t->m_next) {
                        if (t->m_flag == 1) {
                            void *sec = *(void **)t->m_node->m_80;
                            for (unsigned int i = 0; i < g_1022fca0; i++) {
                                if (g_1022fc9c[i].m_node)
                                    GAM_TreeAddItem(g_1022fc9c[i].m_node, sec);
                                else if (g_1022fc9c[i].m_id)
                                    GAM_TreeAddItem(g_1022fc94[g_1022fc9c[i].m_id]->m_node, sec);
                            }
                        }
                    }
                    ED_InitCtl(w, 0x4c0);
                }
                while (g_106abba0) {
                    s_ED_texLst32 *cur = g_106abba0;
                    g_106abba0 = cur->m_next;
                    if (cur)
                        HeapFree(g_1077774c, 0, cur);
                }
            }
            return 0;

        case 0x4c2:
            {
                int cnt = SendDlgItemMessageA(w, 0x4c0, LB_GETSELITEMS, 500, (LPARAM)g_106a1ffc);
                if (cnt > 0) {
                    g_106abba0 = GAM_CollectNods13(0);
                    for (int si = 0; si < cnt; si++) {
                        char txt[64];
                        SendDlgItemMessageA(w, 0x4c0, LB_GETTEXT, g_106a1ffc[si], (LPARAM)txt);
                        for (s_ED_texLst32 *t = g_106abba0; t; t = t->m_next) {
                            if (strstr(txt, t->m_node->m_name)) {
                                void *sec = *(void **)t->m_node->m_80;
                                for (unsigned int i = 0; i < g_1022fca0; i++) {
                                    if (g_1022fc9c[i].m_node)
                                        ED_UnlinkItem(g_1022fc9c[i].m_node, sec);
                                    else if (g_1022fc9c[i].m_id)
                                        ED_UnlinkItem(g_1022fc94[g_1022fc9c[i].m_id]->m_node, sec);
                                }
                            }
                        }
                    }
                    while (g_106abba0) {
                        s_ED_texLst32 *cur = g_106abba0;
                        g_106abba0 = cur->m_next;
                        if (cur)
                            HeapFree(g_1077774c, 0, cur);
                    }
                    ED_InitCtl(w, 0x4c0);
                }
            }
            return 0;

        case 0x4ca:
            if (g_1022fca0 == 1) {
                void **d = ((void ***)g_1054d33c->m_80)[1];
                s_ED_nod32 *dn = COM_SPO_GetSPOPortalNOD(*d);
                if (dn) {
                    s_ED_sel32 s;
                    s.m_id = GetNodeSlotId32(g_1054d33c);
                    s.m_node = g_1054d33c;
                    g_1022fc70.Remove(&s);
                    s.m_id = GetNodeSlotId32(dn);
                    s.m_node = dn;
                    g_1022fc70.Add(&s);
                }
            }
            return 0;

        case 0x4cb:
            if (g_1022fca0 == 1) {
                void **d = ((void ***)g_1054d33c->m_80)[1];
                s_ED_nod32 *dn = COM_SPO_GetSPOPortalNOD(*d);
                if (dn) {
                    s_ED_sel32 s;
                    s.m_id = GetNodeSlotId32(dn);
                    s.m_node = dn;
                    g_1022fc70.Add(&s);
                }
            }
            return 0;

        case 0x4d5:
            if (g_1022fca0 == 1) {
                char *dst = (char *)g_1054d33c->m_80;
                void **d = ((void ***)dst)[1];
                s_ED_nod32 *dn = COM_SPO_GetSPOPortalNOD(*d);
                if (dn) {
                    char *src = (char *)dn->m_80;
                    *(int *)(dst + 0x0c) = *(int *)(src + 0x0c);
                    *(int *)(dst + 0x10) = *(int *)(src + 0x10);
                    *(int *)(dst + 0x14) = *(int *)(src + 0x14);
                    *(int *)(dst + 0x1c) = *(int *)(src + 0x1c);
                    dst[0x18] = src[0x18];
                    dst[0x19] = src[0x19];
                    dst[0x1a] = src[0x1a];
                    COM_SPO_UpdatePortalProperties((s_BES_Portal *)dst);
                    COM_SPO_UpdatePortalDependances((s_BES_Portal *)dst);
                }
            }
            return 0;

        case 0x4e5:
            {
                int old0 = g_10778320;
                unsigned int old1 = g_10778324;
                HWND hw = g_1077748c->GetHwnd();
                HINSTANCE hi = g_1077748c->GetHinst();
                if (DialogBoxParamA(hi, "IDD_CHOOSETEFF", hw, GAM_10138bc0, 0) == 1) {
                    for (unsigned int i = 0; i < g_1022fca0; i++)
                        ((int *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80)[1] = g_10778320;
                    ED_InitCtl(w, 0x44b);
                    for (unsigned int j = 0; j < g_1022fca0; j++)
                        ((int *)g_1022fc94[g_1022fc9c[j].m_id]->m_node->m_80)[4] = 1;
                }
                g_10778324 = old1;
                g_10778320 = old0;
            }
            return 0;

        case 0x4e9:
            {
                int outId;
                HWND hw = g_1077748c->GetHwnd();
                if (DialogBoxParamA(GetModuleHandleA(0), (LPCSTR)0xdc, hw, GAM_SoundPickDlg, (LPARAM)&outId) == 1) {
                    for (unsigned int i = 0; i < g_1022fca0; i++)
                        *(int *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 = outId;
                    ED_InitCtl(w, 0x449);
                    g_1054d8c8 = -1;
                    ED_PropApply(w, 0x449);
                }
            }
            return 0;

        case 0x4f8:
            {
                float *dir = g_1077748c->GetCamPos() + 9;
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_ED_nod32 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                    float *ud = (float *)SPO_GetSectorUserData(*(void **)nd->m_80);
                    ud[6] = dir[0];
                    ud[7] = dir[1];
                    ud[8] = dir[2];
                    if (i == 0) {
                        char buf[256];
                        sprintf(buf, "%.2f", (double)ud[6]);
                        SetWindowTextA(GetDlgItem(w, 0x481), buf);
                        sprintf(buf, "%.2f", (double)ud[7]);
                        SetWindowTextA(GetDlgItem(w, 0x480), buf);
                        sprintf(buf, "%.2f", (double)ud[8]);
                        SetWindowTextA(GetDlgItem(w, 0x47f), buf);
                    }
                }
            }
            return 0;

        case 0x4f9:
            {
                for (unsigned int fi = 0; fi < g_1022fca0; fi++) {
                    s_ED_nod32 *nd = g_1022fc9c[fi].m_node ? g_1022fc9c[fi].m_node : g_1022fc94[g_1022fc9c[fi].m_id]->m_node;
                    float *ud = (float *)SPO_GetSectorUserData(*(void **)nd->m_80);
                    ud[6] = -ud[6];
                    ud[7] = -ud[7];
                    ud[8] = -ud[8];
                    if (fi == 0) {
                        char buf[256];
                        sprintf(buf, "%.2f", (double)ud[6]);
                        SetWindowTextA(GetDlgItem(w, 0x481), buf);
                        sprintf(buf, "%.2f", (double)ud[7]);
                        SetWindowTextA(GetDlgItem(w, 0x480), buf);
                        sprintf(buf, "%.2f", (double)ud[8]);
                        SetWindowTextA(GetDlgItem(w, 0x47f), buf);
                    }
                }
            }
            return 0;

        case 0x522:
            ED_PropApply(w, 0x522);
            return 0;

        case 0x523:
            ED_PropApply(w, 0x523);
            return 0;

        case 0x524:
            if (HIWORD(wp) == CBN_SELCHANGE)
                ED_PropApply(w, 0x524);
            return 0;

        case 0x52e:
            {
                void *target80 = g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
                while (g_1022fca0 > 0) {
                    s_ED_sel32 s = g_1022fc9c[0];
                    g_1022fc70.Remove(&s);
                }
                g_101fc400 = 1;
                for (unsigned int si = 1; si < g_1022fc98; si++) {
                    if (g_1022fc94[si] && g_1022fc94[si]->m_node
                        && g_1022fc94[si]->m_node->m_type == 0x104
                        && g_1022fc94[si]->m_node->m_80 == target80) {
                        s_ED_sel32 s;
                        s.m_id = si;
                        s.m_node = 0;
                        g_1022fc70.Add(&s);
                    }
                }
            }
            return 0;

        case 0x52f:
            if (HIWORD(wp) == CBN_SELCHANGE)
                ED_PropApply(w, 0x52f);
            return 0;

        case 0x53a:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                int grp = SendDlgItemMessageA(w, 0x53a, CB_GETCURSEL, 0, 0);
                SendDlgItemMessageA(w, 0x53c, CB_RESETCONTENT, 0, 0);
                for (unsigned int r = 0; r < g_106abb8c[grp].m_nRanges; r++) {
                    for (unsigned int k = g_106abb8c[grp].m_ranges[r].m_min;
                         k <= g_106abb8c[grp].m_ranges[r].m_max; k++) {
                        if (g_106bf1ac[k].m_wtxtId) {
                            char tmp[256];
                            char *s = UNI_UniToAnsi(WTXT_Get(g_106bf1ac[k].m_wtxtId), tmp, 0x40);
                            SendDlgItemMessageA(w, 0x53c, CB_ADDSTRING, 0, (LPARAM)s);
                        }
                    }
                }
            }
            return 0;

        case 0x53c:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                int grp = SendDlgItemMessageA(w, 0x53a, CB_GETCURSEL, 0, 0);
                int sel = SendDlgItemMessageA(w, 0x53c, CB_GETCURSEL, 0, 0);
                char itemTxt[256], nameBuf[256];
                SendDlgItemMessageA(w, 0x53c, CB_GETLBTEXT, sel, (LPARAM)itemTxt);
                sprintf(nameBuf, "Item %s", itemTxt);
                SetDlgItemTextA(w, 0x440, nameBuf);
                ED_PropApply(w, 0x440);
                g_1022fc70.UniqueName(g_1022fc9c[0].m_id, 0);
                ED_InitCtl(w, 0x440);
                unsigned int foundId;
                for (unsigned int r = 0; sel >= 0 && r < g_106abb8c[grp].m_nRanges; r++) {
                    for (unsigned int k = g_106abb8c[grp].m_ranges[r].m_min;
                         k <= g_106abb8c[grp].m_ranges[r].m_max; k++) {
                        foundId = k;
                        if (g_106bf1ac[k].m_wtxtId) {
                            if (--sel < 0)
                                break;
                        }
                    }
                }
                *(unsigned int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 = foundId;
            }
            return 0;

        case 0x544:
            {
                char fileBuf[1024];
                strcpy(fileBuf, g_1021e8fc);
                memset(&g_10226e70, 0, sizeof(g_10226e70));
                g_10226e70.lStructSize = sizeof(g_10226e70);
                g_10226e70.hwndOwner = g_1077748c->GetHwnd();
                g_10226e70.hInstance = g_1077748c->GetHinst();
                g_10226e70.lpstrFilter = "Ptero-Engine-II Scripts (*.c)\0*.c\0";
                g_10226e70.nFilterIndex = 1;
                g_10226e70.lpstrFile = fileBuf;
                g_10226e70.nMaxFile = 0x3ff;
                g_10226e70.lpstrInitialDir = "Levels";
                g_10226e70.Flags = 0x28000c;
                g_10226e70.lpstrDefExt = "c";
                if (GetOpenFileNameA(&g_10226e70) == 1) {
                    char cwd[260];
                    GetCurrentDirectoryA(0x104, cwd);
                    COM_TXT_ReleativeToDir(fileBuf, cwd);
                    while (fileBuf[0] == '\\')
                        strcpy(fileBuf, fileBuf + 1);
                    SetDlgItemTextA(w, 0x543, fileBuf);
                }
                INP_Clear(1);
            }
            return 0;

        case 0x5e5:
            {
                int b = ((~(*(int *)((char *)g_1022fc9c[0].m_node->m_80 + 0x1c))) >> 1) & 1;
                int same = 1;
                for (unsigned int i = 1; i < g_1022fca0; i++) {
                    if ((((~(*(int *)((char *)g_1022fc9c[i].m_node->m_80 + 0x1c))) >> 1) & 1) != b) {
                        same = 0;
                        break;
                    }
                }
                if (!same) {
                    g_1054d7f4 = 0;
                    for (unsigned int j = 0; j < g_1022fca0; j++) {
                        int *po = (int *)g_1022fc9c[j].m_node->m_80;
                        po[7] &= ~2;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x6a;
                    cmd->m_data[0] = 1;
                    AppendUndoFree32(cmd);
                } else {
                    g_1054d7f4 = b;
                    int nv = !g_1054d7f4;
                    for (unsigned int j = 0; j < g_1022fca0; j++) {
                        int *po = (int *)g_1022fc9c[j].m_node->m_80;
                        if (nv == 1) po[7] &= ~2;
                        else po[7] |= 2;
                        COM_SPO_UpdatePortalDependances((s_BES_Portal *)po);
                    }
                    s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                    cmd->m_size = 0x18;
                    cmd->m_type = 0x6a;
                    cmd->m_data[0] = !g_1054d7f4;
                    AppendUndoFree32(cmd);
                }
            }
            return 0;

        case 0x7a7:
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x492);
                HWND hG = GetDlgItem(w, 0x491);
                HWND hR = GetDlgItem(w, 0x490);
                HWND hBtn = GetDlgItem(w, 0x7a7);
                StartEyedropDword32(&g_106a5280, hBtn, hR, hG, hB);
            } else {
                GAM_DlgPickColor(w, 0x490, 0x491, 0x492);
                ED_LightDlgSync(w);
            }
            InvalidateRect(GetDlgItem(w, 0x7a7), 0, FALSE);
            return 0;

        case 0x162e:
            g_1054d8b4 = !g_1054d8b4;
            return 0;

        case 0x1f72:
            {
                g_1054d36c = !g_1054d36c;
                for (unsigned int l1 = 0; l1 < g_1022fca0; l1++)
                    g_1077748c->LightVfn2f4(g_1022fc94[g_1022fc9c[l1].m_id]->m_node->m_80, g_1054d36c);
            }
            return 0;

        case 0x1f73:
            {
                g_1054d370 = !g_1054d370;
                for (unsigned int l2 = 0; l2 < g_1022fca0; l2++)
                    g_1077748c->LightVfn304(g_1022fc94[g_1022fc9c[l2].m_id]->m_node->m_80, g_1054d370);
            }
            return 0;

        case 0x1f74:
            {
                g_1054d374 = !g_1054d374;
                for (unsigned int s1 = 0; s1 < g_1022fca0; s1++) {
                    s_ED_nod32 *nd = g_1022fc9c[s1].m_node ? g_1022fc9c[s1].m_node : g_1022fc94[g_1022fc9c[s1].m_id]->m_node;
                    int *ud = (int *)SPO_GetSectorUserData(*(void **)nd->m_80);
                    ud[1] = !g_1054d374;
                }
            }
            return 0;

        case 0x1f75:
            {
                g_1054d384 = !g_1054d384;
                for (unsigned int s2 = 0; s2 < g_1022fca0; s2++) {
                    s_ED_nod32 *nd = g_1022fc9c[s2].m_node ? g_1022fc9c[s2].m_node : g_1022fc94[g_1022fc9c[s2].m_id]->m_node;
                    int *ud = (int *)SPO_GetSectorUserData(*(void **)nd->m_80);
                    ud[5] = !g_1054d384;
                }
            }
            return 0;

        case 0x1f76:
            {
                g_1054d3a0 = !g_1054d3a0;
                for (unsigned int s3 = 0; s3 < g_1022fca0; s3++) {
                    s_ED_nod32 *nd = g_1022fc9c[s3].m_node ? g_1022fc9c[s3].m_node : g_1022fc94[g_1022fc9c[s3].m_id]->m_node;
                    int *ud = (int *)SPO_GetSectorUserData(*(void **)nd->m_80);
                    ud[12] = !g_1054d3a0;
                }
            }
            return 0;

        case 0x1f78:
            g_1054d7c8 = !g_1054d7c8;
            g_106a5268 = g_1054d7c8;
            COM_REN_SetSceneLightFog(&g_106a5264);
            return 0;

        case 0x235a:
            {
                g_1054d818 = !g_1054d818;
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0xd) = g_1054d818;
                s_ED_cmd32 *cmd = (s_ED_cmd32 *)HeapAlloc(g_1077774c, 0, 0x18);
                cmd->m_size = 0x18;
                cmd->m_type = 0x5b;
                cmd->m_data[0] = (unsigned char)g_1054d818;
                AppendUndoFree32(cmd);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
