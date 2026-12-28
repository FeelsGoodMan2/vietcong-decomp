// Group 26 (TODO_4): 2 large editor functions (6288 B - 7165 B).
#include <windows.h>
#include <commctrl.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ED_v6_26 {
    c_Vector3 a;
    c_Vector3 b;
};

struct s_BES_Info {
    char *m_00;
    char *m_04;
    int m_08;
    int m_w;
    int m_h;
    void *m_bits;
};

struct s_GAM_openNode26 {
    void *m_00;
    void *m_04;
    void *m_08;
};

class c_ED_besProp26 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual void SetProp(int id, void *val);        // +0x2c
};

struct s_BES_Portal {
    int _00[3];
    float m_0c;
    float m_10;
    float m_14;
    unsigned char m_18;
    unsigned char m_19;
    unsigned char m_1a;
    unsigned char _1b;
    unsigned int m_1c;
};

struct s_ED_nod26 {
    int m_00;
    void *m_wnode;                                  // +0x04
    char m_name[0x48];                              // +0x08
    int m_id0;                                      // +0x50
    int m_id1;                                      // +0x54
    unsigned int m_flags;                           // +0x58
    float m_5c;                                     // +0x5c
    int _60[2];
    unsigned int m_nChildren;                       // +0x68
    s_ED_nod26 **m_children;                        // +0x6c
    int _70[3];
    unsigned int m_type;                            // +0x7c
    void *m_80;                                     // +0x80
};

struct s_ED_slot26 {
    int m_00;
    int m_04;
    s_ED_nod26 *m_node;                             // +0x08

    void Prop(int a, s_ED_nod26 *e, void *data);    // 0x1003ba50
};

struct s_ED_sel26 {
    int m_id;
    s_ED_nod26 *m_node;
};

struct s_ED_cmd26 {
    int m_size;                                     // +0x00
    s_ED_cmd26 *m_next;                             // +0x04
    int m_08;
    int m_type;                                     // +0x0c
    int m_10;
    union {
        int m_14;
        float m_f14;
        c_Vector3 m_vec14;
        char m_str14[1];
    };
    union {
        int m_18;
        float m_f18;
        c_Vector3 m_vec18;
        char m_str18[1];
    };
    union {
        int m_1c;
        float m_f1c;
    };
    union {
        c_Vector3 m_vec20;
        float m_f20;
    };
    union {
        c_Vector3 m_vec24;
        float m_f24;
    };
    int _28;
    c_Vector3 m_vec2c;
};

struct s_ED_cmdRaw26 {
    int m_size;                                     // +0x00
    void *m_04;
    void *m_08;
    int m_type;                                     // +0x0c
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
};

class c_ED_ent_list26 {
public:
    char _00[0x20];
    s_ED_nod26 *m_root;                             // +0x20 (0x1022fc90)
    s_ED_slot26 **m_slots;                          // +0x24 (0x1022fc94)
    unsigned int m_nSlots;                          // +0x28 (0x1022fc98)
    s_ED_sel26 *m_sel;                              // +0x2c (0x1022fc9c)
    unsigned int m_nSel;                            // +0x30 (0x1022fca0)

    void PropV06(const c_Vector3 *v);               // 0x10044b10
    void PropV10(const c_Vector3 *v);               // 0x10044ea0
    void PropV11(const c_Vector3 *v);               // 0x10045230
    void PropV08(const c_Vector3 *a, const c_Vector3 *b); // 0x100455c0
    void PropV09(const c_Vector3 *a, const c_Vector3 *b); // 0x10045960
    void PropV0a(c_Vector3 v);                      // 0x10045d00
    void PropV0f(const c_Vector3 *v);               // 0x10046110
    void LinkTo(int id);                            // 0x100464a0
    void MarkSel();                                 // 0x10046a20
    void Func_10047160(unsigned int cnt, c_Vector3 d); // 0x10047160
    void Func_10047370(void *p);                    // 0x10047370
    void ComSel_ChangeLMDensity(float *v);          // 0x100475d0
    void ComSel_ChangeObjProp(void *src);           // 0x10047660
    void SetBesFlags(unsigned int f);               // 0x10047760
    void Detach(s_ED_nod26 *n);                     // 0x10047890
    void DeleteSel();                               // 0x10047b40
    void GrowSlots(unsigned int n);                 // 0x1004a960
    void Grow(unsigned int n);                      // 0x1004aa00
    void GrowSel(unsigned int n);                   // 0x1004aac0
    s_ED_nod26 *GetFirstSel();                      // 0x1004ab80
    void Add(s_ED_sel26 *s);                        // 0x1004ac10
    void Remove(s_ED_sel26 *s);                     // 0x1004aea0
    void Release();                                 // 0x1004b030
    void SetWpFlags(unsigned long f);               // 0x1004b8c0
    unsigned int ComSel_SetFlags(unsigned int f);   // 0x1004be70
    unsigned int ComSel_ClearFlags(unsigned int f); // 0x1004beb0
};

class c_ED_undo26 {
public:
    void Append(void *e);                           // 0x1005fe50
    void Exec(s_ED_cmdRaw26 *c);
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv26 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E) V10(F) V10(G) V10(H) V10(I) V10(J) V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3(); virtual void L4();
    virtual void SetLmName(char *s);                // +0x1cc (115)
};

__declspec(dllimport) s_BES_Info *BES_ReadInfo(char *path, s_BES_Info *info);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_SPO_UpdatePortalDependances(s_BES_Portal *p);
__declspec(dllimport) int COM_WP_AddRemoveWay(short a, short b, int add);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

s_ED_nod26 *GAM_TreeFind(s_ED_nod26 *n, int a, int b); // 0x100432d0
void GAM_TreeUnmark(s_ED_nod26 *n);                 // 0x10046990
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int placeAhead); // 0x1004e1c0
void ED_WIN_OnSelChanged(int force);                // 0x1004f110
int ED_InitTreeImages(HWND tree);                   // 0x10053300
int GAM_10053600(HWND tree, char *cacheFile, char *dir, int addSpecial); // 0x10053600
HTREEITEM GAM_TreeOpenPath(HWND w, char *name);     // 0x10054380
int GAM_100544e0(HWND tree, HTREEITEM item, char *fname); // 0x100544e0
HTREEITEM ED_TreeFind(HWND w, HTREEITEM h, char *pat, HTREEITEM *last); // 0x10054730
s_GAM_openNode26 *GAM_TreeOpened(HWND w, HTREEITEM h); // 0x100560e0
int ED_SaveNames(s_GAM_openNode26 *n, int pos, FILE *f); // 0x10056210
void *GAM_ReadBinNode(long ofs, FILE *f);           // 0x100562c0
void GAM_FreeBTree(void *n);                        // 0x10056360
void ED_ExpandTree(s_GAM_openNode26 *list, HWND h, HTREEITEM it); // 0x100563a0
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
void ED_CreateCmd(int cmd);                         // 0x1005cd40
int ED_SCN2_Open(char *name);                       // 0x10083f80
void ED_SelectBESesReplace(int all, char *file);    // 0x10087700

extern char *g_101fdae4;
extern char *g_101fdae8;
extern char *g_101fdaec;
extern char *g_101fdaf0;
extern char g_1021e8fc[];
extern s_BES_Info g_10226e58;
extern unsigned int g_1022cb18[23];
extern unsigned int g_1022cb74[23];
extern char g_1022cd40[0x100];
extern TVITEMA g_1022ce90;
extern char g_1022d6f0[1024];
extern c_ED_ent_list26 g_1022fc70;
extern char g_10253274[256];
extern char g_1054c598[256];
extern int g_1054dac4;
extern char *g_1054ee58;
extern int g_1054eec8;
extern c_ED_undo26 g_1054eee8;
extern RECT g_106a1fdc;
extern HTREEITEM g_106a2be0;
extern HTREEITEM g_106a2bf0;
extern int g_106a2bf8[10];
extern char g_106aa2d0[];
extern c_GAM_drv26 *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10778474[];

static inline void FreeBesPreview26()
{
    if (g_1054eec8 == 1) {
        if (g_10226e58.m_00) {
            HeapFree(g_1077774c, 0, g_10226e58.m_00);
            g_10226e58.m_00 = 0;
        }
        if (g_10226e58.m_04) {
            HeapFree(g_1077774c, 0, g_10226e58.m_04);
            g_10226e58.m_04 = 0;
        }
        if (g_10226e58.m_bits) {
            HeapFree(g_1077774c, 0, g_10226e58.m_bits);
            g_10226e58.m_bits = 0;
        }
        g_1054eec8 = 0;
    }
}

static inline void SaveOpenState26(HWND w)
{
    HTREEITEM root = (HTREEITEM)SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETNEXTITEM, TVGN_ROOT, 0);
    s_GAM_openNode26 *n = GAM_TreeOpened(GetDlgItem(w, 0x4f6), root);
    FILE *f = fopen(g_101fdae8, "wb");
    int hdr[2];
    hdr[0] = 0x12345678;
    if (n) {
        hdr[1] = 8;
        ED_SaveNames(n, 8, f);
    } else {
        hdr[1] = 0;
    }
    fseek(f, 0, 0);
    fwrite(hdr, 8, 1, f);
    fclose(f);
    if (n) {
        if (n->m_04) GAM_FreeBTree(n->m_04);
        if (n->m_08) GAM_FreeBTree(n->m_08);
        HeapFree(g_1077774c, 0, n);
    }
}

static inline void LoadOpenState26(HWND w)
{
    s_GAM_openNode26 *n = 0;
    FILE *f = fopen(g_101fdae8, "rb");
    if (f) {
        int hdr[2];
        hdr[0] = 0x12345678;
        fread(hdr, 8, 1, f);
        if (hdr[0] == 0x12345678 && hdr[1]) {
            fseek(f, hdr[1], 0);
            int rec[4];
            fread(rec, 16, 1, f);
            n = (s_GAM_openNode26 *)HeapAlloc(g_1077774c, 0, 12);
            n->m_00 = HeapAlloc(g_1077774c, 0, rec[1]);
            fseek(f, rec[0], 0);
            fread(n->m_00, rec[1], 1, f);
            n->m_04 = GAM_ReadBinNode(rec[2], f);
            n->m_08 = GAM_ReadBinNode(rec[3], f);
        }
        fclose(f);
    }
    HTREEITEM root = (HTREEITEM)SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETNEXTITEM, TVGN_ROOT, 0);
    ED_ExpandTree(n, GetDlgItem(w, 0x4f6), root);
    if (n) {
        if (n->m_04) GAM_FreeBTree(n->m_04);
        if (n->m_08) GAM_FreeBTree(n->m_08);
        HeapFree(g_1077774c, 0, n);
    }
}

static inline int BuildBesPath26(HWND w)
{
    for (;;) {
        strcpy(g_1054c598, g_10253274);
        HTREEITEM par = (HTREEITEM)SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETNEXTITEM, TVGN_PARENT, (LPARAM)g_1022ce90.hItem);
        g_1022ce90.hItem = par;
        if (!par)
            break;
        SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETITEMA, 0, (LPARAM)&g_1022ce90);
        int len = strlen(g_10253274);
        g_10253274[len] = '\\';
        g_10253274[len + 1] = 0;
        strcat(g_10253274, g_1054c598);
    }

    char *p;
    if ((p = strstr(g_1054c598, "current level")) != 0) {
        g_1054ee58 = p;
        if (!_stricmp(g_1054c598, "current level"))
            return 0;
        strcpy(g_10253274, g_10778474);
        strcat(g_10253274, p + strlen("current level"));
        strcpy(g_1054c598, g_10253274);
    } else if ((p = strstr(g_1054c598, "Progress")) != 0) {
        g_1054ee58 = p;
        strcpy(g_10253274, g_101fdae4);
        strcat(g_10253274, p + strlen("Progress"));
        strcpy(g_1054c598, g_10253274);
    } else if ((p = strstr(g_1054c598, "Package")) != 0) {
        g_1054ee58 = p;
        strcpy(g_10253274, g_101fdae4);
        strcat(g_10253274, p + strlen("Package"));
        strcpy(g_1054c598, g_10253274);
    } else {
        g_1054ee58 = 0;
        strcpy(g_10253274, g_1054c598);
        sprintf(g_1054c598, "%s\\%s", g_101fdae4, g_10253274);
    }
    return 1;
}

static __forceinline void DoInsertItem26(HWND w)
{
    g_1022ce90.hItem = g_106a2bf0;
    g_1022ce90.mask = TVIF_TEXT | TVIF_CHILDREN;
    g_1022ce90.pszText = g_10253274;
    g_1022ce90.cchTextMax = 0xff;
    SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETITEMA, 0, (LPARAM)&g_1022ce90);
    if (g_1022ce90.cChildren)
        return;

    if (!_stricmp(g_10253274, "dummy")) {
        if (!g_106a2bf8[0] && !g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Dummy.");
            return;
        }
        ED_CreateCmd(1);
    } else if (!_stricmp(g_10253274, "scripting helper")) {
        if (!g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Scripting helper.");
            return;
        }
        ED_CreateCmd(0xa);
    } else if (!_stricmp(g_10253274, "light")) {
        if (!g_106a2bf8[0]) {
            COM_message("SORRY: You have NOT valid rights to create Light.");
            return;
        }
        ED_CreateCmd(2);
    } else if (!_stricmp(g_10253274, "event")) {
        if (!g_106a2bf8[0] && !g_106a2bf8[2]) {
            COM_message("SORRY: You have NOT valid rights to create Event.");
            return;
        }
        ED_CreateCmd(3);
    } else if (!_stricmp(g_10253274, "fauna")) {
        if (!g_106a2bf8[0]) {
            COM_message("SORRY: You have NOT valid rights to create Fauna.");
            return;
        }
        ED_CreateCmd(8);
    } else if (!_stricmp(g_10253274, "player")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Player.");
            return;
        }
        ED_CreateCmd(5);
    } else if (!_stricmp(g_10253274, "sound switch")) {
        if (!g_106a2bf8[2]) {
            COM_message("SORRY: You have NOT valid rights to create Sound switch.");
            return;
        }
        ED_CreateCmd(6);
    } else if (!_stricmp(g_10253274, "way point")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Way point.");
            return;
        }
        ED_NewEntity(4, 0, 0);
    } else if (!_stricmp(g_10253274, "MP helper")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create MP helper.");
            return;
        }
        ED_CreateCmd(0xb);
    } else if (!_stricmp(g_10253274, "Recovery point")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Recovery point.");
            return;
        }
        ED_CreateCmd(0xc);
    } else if (!_stricmp(g_10253274, "Spectator camera")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Spectator camera.");
            return;
        }
        ED_CreateCmd(0xd);
    } else if (!_stricmp(g_10253274, "level item")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Level item.");
            return;
        }
        ED_CreateCmd(0xe);
    } else if (!_stricmp(g_10253274, "Northstar")) {
        if (!g_106a2bf8[1] && !g_106a2bf8[3]) {
            COM_message("SORRY: You have NOT valid rights to create Northstar.");
            return;
        }
        ED_CreateCmd(0xf);
    } else {
        if (!g_106a2bf8[0]) {
            COM_message("SORRY: You have NOT valid rights to load BES files.");
            return;
        }
        if (!BuildBesPath26(w))
            return;
        strcpy(g_1022cd40, g_1054c598);
        int len = strlen(g_1022cd40);
        while (len && g_1022cd40[len] != '\\')
            len--;
        g_1022cd40[len] = 0;
        ED_OBJ_Insert(g_1054c598, 0, 1);
    }
}

// STUB: GAME 0x10054850 message dispatch layout and helper inlining
BOOL CALLBACK ED_Dlg9(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_NOTIFY:
        {
            NMHDR *nm = (NMHDR *)lp;
            if (nm->code == TVN_SELCHANGEDA) {
                FreeBesPreview26();
                g_106a2bf0 = ((NMTREEVIEWA *)lp)->itemNew.hItem;
                g_1022ce90.hItem = g_106a2bf0;
                g_1022ce90.mask = TVIF_TEXT | TVIF_CHILDREN;
                g_1022ce90.pszText = g_10253274;
                g_1022ce90.cchTextMax = 0xff;
                SendMessageA(GetDlgItem(w, 0x4f6), TVM_GETITEMA, 0, (LPARAM)&g_1022ce90);
                if (g_1022ce90.cChildren)
                    return 0;

                if (!_stricmp(g_10253274, "dummy")
                    || !_stricmp(g_10253274, "scripting helper")
                    || !_stricmp(g_10253274, "light")
                    || !_stricmp(g_10253274, "event")
                    || !_stricmp(g_10253274, "fauna")
                    || !_stricmp(g_10253274, "player")
                    || !_stricmp(g_10253274, "sound switch")
                    || !_stricmp(g_10253274, "way point")
                    || !_stricmp(g_10253274, "MP helper")
                    || !_stricmp(g_10253274, "Recovery point")
                    || !_stricmp(g_10253274, "Spectator camera")
                    || !_stricmp(g_10253274, "level item")
                    || !_stricmp(g_10253274, "Northstar")) {
                    InvalidateRect(GetDlgItem(w, 0x40d), 0, 1);
                    return 0;
                }
                if (!BuildBesPath26(w))
                    return 0;
                BES_ReadInfo(g_1054c598, &g_10226e58);
                g_1054eec8 = 1;
                InvalidateRect(GetDlgItem(w, 0x40d), 0, 0);
            } else if (nm->code == NM_RCLICK) {
                POINT pt;
                GetCursorPos(&pt);
                TVHITTESTINFO ht;
                ht.pt = pt;
                ht.flags = 0;
                ht.hItem = 0;
                ScreenToClient(GetDlgItem(w, 0x4f6), &ht.pt);
                SendMessageA(GetDlgItem(w, 0x4f6), TVM_HITTEST, 0, (LPARAM)&ht);
                if (!ht.hItem)
                    return 0;
                SendMessageA(GetDlgItem(w, 0x4f6), TVM_SELECTITEM, TVGN_CARET, (LPARAM)ht.hItem);
                if (g_106a2bf0 != ht.hItem)
                    return 0;
                HMENU hm = CreatePopupMenu();
                AppendMenuA(hm, MF_STRING, 1, "Insert");
                if (g_1022fc70.m_nSel) {
                    AppendMenuA(hm, MF_STRING, 0x4d2, "Replace selected only");
                    AppendMenuA(hm, MF_STRING, 0x929, "Replace all of same type as selected");
                }
                SetForegroundWindow(w);
                TrackPopupMenu(hm, TPM_RIGHTALIGN, pt.x, pt.y, 0, w, 0);
                DestroyMenu(hm);
            } else if (nm->code == NM_DBLCLK) {
                DoInsertItem26(w);
            }
        }
        return 0;

    case WM_DRAWITEM:
        if (g_1054eec8 == 1) {
            if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x40d) {
                SetWindowTextA(GetDlgItem(w, 0x531), g_10226e58.m_00);
                sprintf(g_10253274, "%d", g_10226e58.m_08);
                SetWindowTextA(GetDlgItem(w, 0x532), g_10253274);
                SetWindowTextA(GetDlgItem(w, 0x41c), g_10226e58.m_04);

                BITMAPINFO bmi;
                bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = g_10226e58.m_w;
                bmi.bmiHeader.biHeight = -g_10226e58.m_h;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 24;
                bmi.bmiHeader.biCompression = BI_RGB;
                bmi.bmiHeader.biSizeImage = g_10226e58.m_w * g_10226e58.m_h * 3;
                bmi.bmiHeader.biXPelsPerMeter = 0;
                bmi.bmiHeader.biYPelsPerMeter = 0;
                bmi.bmiHeader.biClrUsed = 0;
                bmi.bmiHeader.biClrImportant = 0;

                RECT rc;
                GetClientRect(GetDlgItem(w, 0x40d), &rc);
                HDC dc = GetDC(GetDlgItem(w, 0x40d));
                StretchDIBits(dc, rc.left, rc.top, rc.right, rc.bottom,
                    0, 0, g_10226e58.m_w, g_10226e58.m_h, g_10226e58.m_bits, &bmi, DIB_RGB_COLORS, SRCCOPY);
                ReleaseDC(GetDlgItem(w, 0x40d), dc);
            }
        } else {
            SetWindowTextA(GetDlgItem(w, 0x531), g_1021e8fc);
            SetWindowTextA(GetDlgItem(w, 0x532), g_1021e8fc);
            SetWindowTextA(GetDlgItem(w, 0x41c), g_1021e8fc);
        }
        return 0;

    case WM_DESTROY:
        GAM_100544e0(GetDlgItem(w, 0x4f6), g_106a2bf0, g_101fdaf0);
        SaveOpenState26(w);
        FreeBesPreview26();
        return 0;

    case WM_INITDIALOG:
        if (w) {
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                g_106a1fdc.right - g_106a1fdc.left,
                g_106a1fdc.bottom - g_106a1fdc.top, 0);
        }
        ED_InitTreeImages(GetDlgItem(w, 0x4f6));
        GAM_10053600(GetDlgItem(w, 0x4f6), g_101fdaec, g_101fdae4, 1);
        LoadOpenState26(w);
        SetFocus(GetDlgItem(w, 0x4f6));
        g_106a2bf0 = GAM_TreeOpenPath(GetDlgItem(w, 0x4f6), g_101fdaf0);
        g_1054eec8 = 0;
        return 0;

    case 0x46f:
        GAM_10053600(GetDlgItem(w, 0x4f6), g_101fdaec, g_101fdae4, 1);
        LoadOpenState26(w);
        g_106a2bf0 = 0;
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            DoInsertItem26(w);
            break;

        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;

        case 0x40c:
            SaveOpenState26(w);
            remove(g_101fdaec);
            GAM_10053600(GetDlgItem(w, 0x4f6), g_101fdaec, g_101fdae4, 1);
            LoadOpenState26(w);
            g_106a2bf0 = 0;
            break;

        case 0x40e:
            SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9de4, 0);
            break;

        case 0x40f:
            {
                HTREEITEM last = g_106a2bf0;
                HWND tree = GetDlgItem(w, 0x4f6);
                for (char *s = g_1022d6f0; *s; s++)
                    *s = (char)tolower(*s);
                HTREEITEM found = ED_TreeFind(tree, 0, g_1022d6f0, &last);
                if (!found) {
                    last = 0;
                    found = ED_TreeFind(tree, 0, g_1022d6f0, &last);
                }
                g_106a2be0 = found;
                if (found) {
                    g_106a2bf0 = found;
                    SendMessageA(GetDlgItem(w, 0x4f6), TVM_SELECTITEM, TVGN_FIRSTVISIBLE, (LPARAM)found);
                    SendMessageA(GetDlgItem(w, 0x4f6), TVM_SELECTITEM, TVGN_CARET, (LPARAM)g_106a2bf0);
                    SetFocus(GetDlgItem(w, 0x4f6));
                }
            }
            break;

        case 0x462:
            GetDlgItemTextA(w, 0x462, g_1022d6f0, 0x3ff);
            break;

        case 0x4d2:
            ED_SelectBESesReplace(0, g_1054c598);
            break;

        case 0x929:
            ED_SelectBESesReplace(1, g_1054c598);
            break;
        }
        return 0;
    }
    return 0;
}

static inline s_ED_nod26 *FindSubNode26(s_ED_slot26 *sl, int a, int b)
{
    if (!sl || !sl->m_node)
        return 0;
    s_ED_nod26 *n = sl->m_node;
    if (n->m_id0 == a && n->m_id1 == b)
        return n;
    for (unsigned int i = 0; i < n->m_nChildren; i++) {
        if (n->m_children[i]) {
            s_ED_nod26 *r = GAM_TreeFind(n->m_children[i], a, b);
            if (r)
                return r;
        }
    }
    return 0;
}

static inline void SetSubObjProp26(int propId, void *val, const char *errMsg)
{
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        s_ED_nod26 *nd = g_1022fc70.m_sel[i].m_node;
        if (!nd)
            continue;
        if (nd->m_type == 1) {
            ((c_ED_besProp26 *)nd->m_80)->SetProp(propId, val);
        } else {
            COM_message((char *)errMsg);
        }
    }
}

// STUB: GAME 0x10060810 frame 0x18 vs 0x34 and helper inlining
void c_ED_undo26::Exec(s_ED_cmdRaw26 *c)
{
    g_1054dac4++;

    switch (c->m_type) {
    case 0x01:
        g_1022fc70.Release();
        g_1022fc70.GrowSlots(0x3e8);
        g_1022fc70.Grow(0x64);
        g_1022fc70.GrowSel(0x64);
        g_1022fc70.m_root = (s_ED_nod26 *)HeapAlloc(g_1077774c, 0, 0xa0);
        memset(g_1022fc70.m_root, 0, 0xa0);
        strcpy(g_1022fc70.m_root->m_name, "PT2_Root_Nod");
        ED_NewEntity(9, 0, 0);
        break;

    case 0x08:
        ED_SCN2_Open((char *)&c->m_14);
        break;

    case 0x02:
        ED_OBJ_Insert((char *)&c->m_18, c->m_14, 0);
        break;

    case 0x6c:
        {
            int idx = c->m_14;
            s_ED_nod26 *nd = g_1022fc70.m_slots[idx]->m_node;
            if (nd)
                g_1022fc70.Detach(nd);
            g_1022fc70.m_slots[idx]->Prop(0x63, 0, 0);
            g_1022fc70.m_slots[idx] = 0;
        }
        break;

    case 0x32:
        {
            unsigned int mask = c->m_18;
            for (int i = 0; i < 23; i++) {
                unsigned int bit = mask & (1u << i);
                g_1022cb18[i] = bit;
                g_1022cb74[i] = bit;
            }
        }
        break;

    case 0x28: ED_NewEntity(1, c->m_14, 0); break;
    case 0x31: ED_NewEntity(7, c->m_14, 0); break;
    case 0x29: ED_NewEntity(2, c->m_14, 0); break;
    case 0x2a: ED_NewEntity(2, c->m_14, 1); break;
    case 0x2b: ED_NewEntity(3, c->m_14, 0); break;
    case 0x2c: ED_NewEntity(4, c->m_14, 0); break;
    case 0x2e: ED_NewEntity(4, c->m_14, c->m_18); break;
    case 0x30: ED_NewEntity(6, c->m_14, c->m_18); break;
    case 0x2d: ED_NewEntity(c->m_18, c->m_14, 0); break;

    case 0x14: g_1022fc70.PropV0a(*(c_Vector3 *)&c->m_14); break;
    case 0x15: g_1022fc70.PropV06((c_Vector3 *)&c->m_14); break;
    case 0x55: g_1022fc70.PropV10((c_Vector3 *)&c->m_14); break;
    case 0x56: g_1022fc70.PropV11((c_Vector3 *)&c->m_14); break;
    case 0x13: g_1022fc70.PropV08((c_Vector3 *)&c->m_14, (c_Vector3 *)&c->m_20); break;
    case 0x6b: g_1022fc70.PropV09((c_Vector3 *)&c->m_14, (c_Vector3 *)&c->m_20); break;
    case 0x16: g_1022fc70.PropV0f((c_Vector3 *)&c->m_14); break;

    case 0x17:
        if (g_1022fc70.m_slots[c->m_14])
            g_1022fc70.LinkTo(c->m_14);
        break;

    case 0x1d:
        if (g_1022fc70.m_nSel) {
            int id = c->m_14;
            s_ED_nod26 *n0 = g_1022fc70.m_sel[0].m_node;
            if (!n0)
                n0 = g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
            s_ED_nod26 *n1 = g_1022fc70.m_slots[id]->m_node;
            if (COM_WP_AddRemoveWay((unsigned short)(int)n0->m_80, (unsigned short)(int)n1->m_80, 1)) {
                if (!g_1054dac4) {
                    s_ED_cmdRaw26 *rec = (s_ED_cmdRaw26 *)HeapAlloc(g_1077774c, 0, 0x1c);
                    rec->m_size = 0x1c;
                    rec->m_type = 0x2f;
                    rec->m_14 = id;
                    rec->m_18 = 1;
                    g_1054eee8.Append(rec);
                }
            }
        }
        break;

    case 0x2f:
        if (g_1022fc70.m_nSel) {
            int id = c->m_14;
            int add = c->m_18;
            s_ED_nod26 *n0 = g_1022fc70.m_sel[0].m_node;
            if (!n0)
                n0 = g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
            s_ED_nod26 *n1 = g_1022fc70.m_slots[id]->m_node;
            if (COM_WP_AddRemoveWay((short)(int)n0->m_80, (unsigned short)(int)n1->m_80, add)) {
                if (!g_1054dac4) {
                    s_ED_cmdRaw26 *rec = (s_ED_cmdRaw26 *)HeapAlloc(g_1077774c, 0, 0x1c);
                    rec->m_size = 0x1c;
                    rec->m_type = 0x2f;
                    rec->m_14 = id;
                    rec->m_18 = add;
                    g_1054eee8.Append(rec);
                }
            }
        }
        break;

    case 0x18:
        g_1022fc70.MarkSel();
        break;

    case 0x19:
        if (!g_1054dac4) {
            s_ED_cmdRaw26 *rec = (s_ED_cmdRaw26 *)HeapAlloc(g_1077774c, 0, 0x14);
            rec->m_size = 0x14;
            rec->m_type = 0x19;
            g_1054eee8.Append(rec);
        }
        GAM_TreeUnmark(g_1022fc70.m_root);
        break;

    case 0x1a:
        g_1022fc70.Func_10047160(c->m_14, *(c_Vector3 *)&c->m_18);
        break;

    case 0x1b:
        g_1022fc70.Func_10047370(c);
        break;

    case 0x1c:
        if (g_1022fc70.m_nSel) {
            s_ED_nod26 *nd = g_1022fc70.m_sel[0].m_node;
            if (!nd)
                nd = g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
            strcpy(nd->m_name, (char *)&c->m_14);
        }
        break;

    case 0x36:
        strcpy(g_106aa2d0, (char *)&c->m_14);
        g_1077748c->SetLmName(g_106aa2d0);
        break;

    case 0x45:
        {
            float v = *(float *)&c->m_14;
            if (v < 0.0f) v = 0.0f;
            else v = v * v;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_ED_nod26 *nd = g_1022fc70.m_sel[i].m_node;
                if (!nd)
                    nd = g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node;
                nd->m_5c = v;
            }
        }
        break;

    case 0x46:
        g_1022fc70.ComSel_ChangeLMDensity((float *)&c->m_14);
        break;

    case 0x47:
        {
            int val = c->m_14;
            SetSubObjProp26(0xc, &val, "c_ED_ent_list::ComSel_SetObjLM_CastIntensity() failed");
        }
        break;

    case 0x49:
        {
            int val = c->m_14;
            SetSubObjProp26(0x11, &val, "c_ED_ent_list::ComSel_SetObj_DirMult() failed");
        }
        break;

    case 0x4e:
        {
            int val = c->m_14;
            SetSubObjProp26(0x1f, &val, "c_ED_ent_list::ComSel_SetObj_AmbMult() failed");
        }
        break;

    case 0x4a:
        {
            int val = c->m_14;
            SetSubObjProp26(0x13, &val, "c_ED_ent_list::ComSel_SetObj_ReflType() failed");
        }
        break;

    case 0x4b:
        {
            int val = c->m_14;
            SetSubObjProp26(0x15, &val, "c_ED_ent_list::ComSel_SetObj_ReflID() failed");
        }
        break;

    case 0x4c:
        {
            int val = c->m_14;
            SetSubObjProp26(0x17, &val, "c_ED_ent_list::ComSel_SetObj_DBType() failed");
        }
        break;

    case 0x3c:
        if (g_1022fc70.m_nSel) {
            unsigned int idx = c->m_14;
            float val = *(float *)&c->m_18;
            s_ED_nod26 *nd = g_1022fc70.GetFirstSel();
            int *lod = *(int **)((char *)nd->m_80 + 0x18);
            if (idx >= (unsigned int)lod[1])
                LG(1, "c_ED_ent_list::ComSel_ChangeLod: undefined nod change: %d", idx);
            else
                ((float *)lod[2])[idx] = val;
        }
        break;

    case 0x3e:
        if (g_1022fc70.m_nSel) {
            int val = c->m_14;
            s_ED_nod26 *nd = g_1022fc70.GetFirstSel();
            ((int *)nd->m_80)[4] = val;
        }
        break;

    case 0x3f:
        if (g_1022fc70.m_nSel) {
            s_ED_nod26 *nd = g_1022fc70.GetFirstSel();
            int *o = (int *)nd->m_80;
            o[1] = c->m_14;
            o[0] = c->m_18;
            o[2] = c->m_1c;
            *(float *)(o + 5) = *(float *)&c->m_20;
            *(float *)(o + 6) = *(float *)&c->m_24;
        }
        break;

    case 0x40:
        g_1022fc70.ComSel_ChangeObjProp(c);
        break;

    case 0x41:
        {
            unsigned int fl = c->m_14;
            if (fl & 1) g_1022fc70.ComSel_SetFlags(0x10);
            else if (fl & 8) g_1022fc70.ComSel_ClearFlags(0x10);
            if (fl & 2) g_1022fc70.ComSel_SetFlags(0x20);
            else if (fl & 0x10) g_1022fc70.ComSel_ClearFlags(0x20);
            if (fl & 4) g_1022fc70.ComSel_SetFlags(0x40);
            else if (fl & 0x20) g_1022fc70.ComSel_ClearFlags(0x40);
        }
        break;

    case 0x43:
        g_1022fc70.SetWpFlags(c->m_14);
        break;

    case 0x44:
        g_1022fc70.SetBesFlags(c->m_18);
        break;

    case 0x48:
        if (g_1022fc70.m_nSel) {
            int val = c->m_14;
            if (!g_1054dac4) {
                s_ED_cmdRaw26 *rec = (s_ED_cmdRaw26 *)HeapAlloc(g_1077774c, 0, 0x18);
                rec->m_type = 0x48;
                rec->m_size = 0x18;
                rec->m_14 = val;
                g_1054eee8.Append(rec);
            }
            s_ED_nod26 *nd = g_1022fc70.GetFirstSel();
            *(int *)nd->m_80 = val;
        }
        break;

    case 0x4f:
        if (g_1022fc70.m_nSel) {
            char *s = (char *)&c->m_14;
            if (!g_1054dac4) {
                int sz = strlen(s) + 0x19;
                s_ED_cmdRaw26 *rec = (s_ED_cmdRaw26 *)HeapAlloc(g_1077774c, 0, sz);
                rec->m_size = sz;
                rec->m_type = 0x4f;
                strcpy((char *)&rec->m_14, s);
                g_1054eee8.Append(rec);
            }
            s_ED_nod26 *nd = g_1022fc70.GetFirstSel();
            strcpy((char *)nd->m_80 + 4, s);
        }
        break;

    case 0x50:
        ((int *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80)[1] = c->m_14;
        break;

    case 0x53:
        if (g_1022fc70.m_nSel)
            ((int *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80)[4] = c->m_14;
        break;

    case 0x54:
        if (g_1022fc70.m_nSel)
            ((int *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80)[5] = c->m_14;
        break;

    case 0x51:
        {
            float *o = (float *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
            o[6] = *(float *)&c->m_14;
            o = (float *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
            o[7] = *(float *)&c->m_18;
        }
        break;

    case 0x52:
        {
            float *o = (float *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
            o[2] = *(float *)&c->m_14;
            o = (float *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
            o[3] = *(float *)&c->m_18;
        }
        break;

    case 0x0a:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(0xb, 0, &v);
        }
        break;

    case 0x0b:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            if (sl->m_node) {
                s_ED_nod26 *sub = GAM_TreeFind(sl->m_node, c->m_18, c->m_1c);
                if (sub) {
                    c_Vector3 v = *(c_Vector3 *)&c->m_20;
                    sl->Prop(0xb, sub, &v);
                }
            }
        }
        break;

    case 0x0c:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(0xa, 0, &v);
        }
        break;

    case 0x0d:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            if (sl->m_node) {
                s_ED_nod26 *sub = GAM_TreeFind(sl->m_node, c->m_18, c->m_1c);
                if (sub) {
                    c_Vector3 v = *(c_Vector3 *)&c->m_20;
                    sl->Prop(0xa, sub, &v);
                }
            }
        }
        break;

    case 0x1e:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(7, 0, &v);
        }
        break;

    case 0x1f:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                c_Vector3 v = *(c_Vector3 *)&c->m_20;
                sl->Prop(7, sub, &v);
            }
        }
        break;

    case 0x20:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(6, 0, &v);
        }
        break;

    case 0x21:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                c_Vector3 v = *(c_Vector3 *)&c->m_20;
                sl->Prop(6, sub, &v);
            }
        }
        break;

    case 0x22:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_v6_26 v6;
            v6.a = *(c_Vector3 *)&c->m_18;
            v6.b = *(c_Vector3 *)&c->m_24;
            g_1022fc70.m_slots[c->m_14]->Prop(8, 0, &v6);
        }
        break;

    case 0x23:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                s_ED_v6_26 v6;
                v6.a = *(c_Vector3 *)&c->m_20;
                v6.b = *(c_Vector3 *)&c->m_2c;
                sl->Prop(8, sub, &v6);
            }
        }
        break;

    case 0x24:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_v6_26 v6;
            v6.a = *(c_Vector3 *)&c->m_18;
            v6.b = *(c_Vector3 *)&c->m_24;
            g_1022fc70.m_slots[c->m_14]->Prop(9, 0, &v6);
        }
        break;

    case 0x25:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                s_ED_v6_26 v6;
                v6.a = *(c_Vector3 *)&c->m_20;
                v6.b = *(c_Vector3 *)&c->m_2c;
                sl->Prop(9, sub, &v6);
            }
        }
        break;

    case 0x0e:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(0xc, 0, &v);
        }
        break;

    case 0x0f:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                c_Vector3 v = *(c_Vector3 *)&c->m_20;
                sl->Prop(0xc, sub, &v);
            }
        }
        break;

    case 0x10:
        if (g_1022fc70.m_slots[c->m_14]) {
            c_Vector3 v = *(c_Vector3 *)&c->m_18;
            g_1022fc70.m_slots[c->m_14]->Prop(0xf, 0, &v);
        }
        break;

    case 0x11:
        if (g_1022fc70.m_slots[c->m_14]) {
            s_ED_slot26 *sl = g_1022fc70.m_slots[c->m_14];
            s_ED_nod26 *sub = FindSubNode26(sl, c->m_18, c->m_1c);
            if (sub) {
                c_Vector3 v = *(c_Vector3 *)&c->m_20;
                sl->Prop(0xf, sub, &v);
            }
        }
        break;

    case 0x03:
        g_1022fc70.DeleteSel();
        break;

    case 0x04:
        {
            s_ED_sel26 sel;
            sel.m_id = c->m_14;
            sel.m_node = 0;
            g_1022fc70.Add(&sel);
        }
        break;

    case 0x05:
        {
            s_ED_sel26 sel;
            sel.m_id = c->m_14;
            sel.m_node = 0;
            g_1022fc70.Remove(&sel);
        }
        break;

    case 0x06:
        {
            s_ED_sel26 sel;
            sel.m_id = c->m_14;
            sel.m_node = FindSubNode26(g_1022fc70.m_slots[c->m_14], c->m_18, c->m_1c);
            if (sel.m_node)
                g_1022fc70.Add(&sel);
            else
                LG(1, "Sub-entity not found: %d in %d", c->m_18, c->m_1c, c->m_14);
        }
        break;

    case 0x07:
        {
            s_ED_sel26 sel;
            sel.m_id = c->m_14;
            sel.m_node = FindSubNode26(g_1022fc70.m_slots[c->m_14], c->m_18, c->m_1c);
            if (sel.m_node)
                g_1022fc70.Remove(&sel);
            else
                LG(1, "Sub-entity not found: %d in %d", c->m_18, c->m_1c, c->m_14);
        }
        break;

    case 0x57:
        {
            unsigned int mask = c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                *(unsigned int *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 |= mask;
        }
        break;

    case 0x58:
        {
            unsigned int mask = ~c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                *(unsigned int *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 &= mask;
        }
        break;

    case 0x59:
        {
            float v = *(float *)&c->m_14;
            if (v > 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 4) = v;
            }
        }
        break;

    case 0x5a:
        {
            int v = c->m_14;
            if (v > 0) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(int *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 8) = v;
            }
        }
        break;

    case 0x5b:
        {
            unsigned char b = c->m_14 ? 1 : 0;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                *((unsigned char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0xd) = b;
        }
        break;

    case 0x5c:
        {
            unsigned char b = c->m_14 ? 1 : 0;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                *((unsigned char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0xc) = b;
        }
        break;

    case 0x5d:
        {
            float v = *(float *)&c->m_14;
            if (v >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x10) = v;
            }
        }
        break;

    case 0x5e:
        {
            float v = *(float *)&c->m_14;
            if (v > 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x14) = v;
            }
        }
        break;

    case 0x5f:
        {
            float v = *(float *)&c->m_14;
            if (v > 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x18) = v;
            }
        }
        break;

    case 0x60:
        {
            float v = *(float *)&c->m_14;
            if (v >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x1c) = v;
            }
        }
        break;

    case 0x61:
        {
            float v = *(float *)&c->m_14;
            if (v >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                    *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x20) = v;
            }
        }
        break;

    case 0x62:
        {
            unsigned char b = c->m_14 ? 1 : 0;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
                *((unsigned char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x24) = b;
        }
        break;

    case 0x63:
        {
            float v = *(float *)&c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_0c = v;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x64:
        {
            float v = *(float *)&c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_10 = (v < p->m_0c) ? v : p->m_0c;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x65:
        {
            float v = *(float *)&c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_14 = (v < p->m_0c) ? v : p->m_0c;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x66:
        {
            unsigned char b = (unsigned char)c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_18 = b;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x67:
        {
            unsigned char b = (unsigned char)c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_19 = b;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x68:
        {
            unsigned char b = (unsigned char)c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                p->m_1a = b;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x69:
        {
            int v = c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                if (v == 1) p->m_1c &= ~1u;
                else p->m_1c |= 1u;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;

    case 0x6a:
        {
            int v = c->m_14;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                s_BES_Portal *p = (s_BES_Portal *)g_1022fc70.m_sel[i].m_node->m_80;
                if (v == 1) p->m_1c &= ~2u;
                else p->m_1c |= 2u;
                COM_SPO_UpdatePortalDependances(p);
            }
            ED_WIN_OnSelChanged(5);
        }
        break;
    }

    g_1054dac4--;
}
