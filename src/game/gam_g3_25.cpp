// Group 25 (TODO_4): 2 large editor functions (4990 B - 5421 B).
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_BES_Info {
    char *m_00;                                     // 0x1022d6d8
    char *m_04;                                     // 0x1022d6dc
    int m_08;                                       // 0x1022d6e0
    int m_w;                                        // 0x1022d6e4
    int m_h;                                        // 0x1022d6e8
    void *m_bits;                                   // 0x1022d6ec
};

struct s_GAM_openNode25 {
    void *m_00;
    void *m_04;
    void *m_08;
};

struct s_ED_secRef25 {
    char *m_nod;                                    // +0x00 (+8 is name)
    unsigned int m_cnt;                             // +0x04
    s_ED_secRef25 *m_next;                          // +0x08
};

struct s_ED_uiTab25 {
    int m_id;                                       // +0x00 (101fc40c)
    int _04[3];
    int m_active;                                   // +0x10 (101fc41c)
    int _14;
};

class c_ED_besProp25 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual void GetProp(int id, void *out);        // +0x2c
};

struct s_ED_nod25 {
    int m_00;
    void *m_wnode;                                  // +0x04
    char m_name[0x50];                              // +0x08
    unsigned int m_flags;                           // +0x58
    float m_5c;                                     // +0x5c
    char _60[0x1c];
    unsigned int m_type;                            // +0x7c
    void *m_80;                                     // +0x80
};

struct s_ED_slot25 {
    int m_00;
    int m_04;
    s_ED_nod25 *m_node;                             // +0x08
};

struct s_ED_sel25 {
    int m_id;
    s_ED_nod25 *m_node;
};

class c_ED_ent_list25 {
public:
    char _00[0x24];
    s_ED_slot25 **m_slots;                          // +0x24 (0x1022fc94)
    unsigned int m_nSlots;                          // +0x28 (0x1022fc98)
    s_ED_sel25 *m_sel;                              // +0x2c (0x1022fc9c)
    unsigned int m_nSel;                            // +0x30 (0x1022fca0)

    int GetAreaFlags(unsigned int *all, unsigned int *diff); // 0x1004ba70
    float ComSel_GetObjF0c(float *out);             // 0x1004bf00
    float ComSel_GetObjF10(float *out);             // 0x1004bf70
    float ComSel_GetObjF14(float *out);             // 0x1004bfe0
    int ComSel_GetByte18(char *out);                // 0x1004c050
    int ComSel_GetByte19(char *out);                // 0x1004c0b0
    int ComSel_GetByte1a(char *out);                // 0x1004c110
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv25 {
public:
    V10(A) V10(B) V10(C) V10(D) V10(E) V10(F) V10(G) V10(H) V10(I) V10(J)
    V10(K) V10(L) V10(M) V10(N) V10(O) V10(P) V10(Q) V10(R) V10(S)
    virtual int LightVfn2f8(void *light);           // +0x2f8 (190)
    virtual void T1(); virtual void T2(); virtual void T3();
    virtual int LightVfn308(void *light);           // +0x308 (194)
};

struct s_lig_light;
__declspec(dllimport) s_BES_Info *BES_ReadInfo(char *path, s_BES_Info *info);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) unsigned long COM_WP_GetFlags(short id);
__declspec(dllimport) float LIG_LIGHT_GetColorR(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorG(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorB(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetRadius(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetConstF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetLinearF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosTheta(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosPhi(s_lig_light *l);

unsigned int GAM_SelFlags();                        // 0x1004e610
void ED_WIN_OnSelChanged(int force);                // 0x1004f110
int ED_InitTreeImages(HWND tree);                   // 0x10053300
int GAM_10053600(HWND tree, char *cacheFile, char *dir, int addSpecial); // 0x10053600
s_GAM_openNode25 *GAM_TreeOpened(HWND w, HTREEITEM h); // 0x100560e0
int ED_SaveNames(s_GAM_openNode25 *n, int pos, FILE *f); // 0x10056210
void *GAM_ReadBinNode(long ofs, FILE *f);           // 0x100562c0
void GAM_FreeBTree(void *n);                        // 0x10056360
void ED_ExpandTree(s_GAM_openNode25 *list, HWND h, HTREEITEM it); // 0x100563a0
s_ED_secRef25 *ED_SecRefs(s_ED_nod25 *n, s_ED_secRef25 *list); // 0x10067f50

extern s_ED_uiTab25 g_101fc40c[0xef];
extern char *g_101fdaf8;
extern char *g_101fdafc;
extern char *g_101fdb00;
extern char g_1021e8fc[];
extern HTREEITEM g_1022cfc8;
extern char g_1022cfcc[256];
extern s_BES_Info g_1022d6d8;
extern c_ED_ent_list25 g_1022fc70;
extern char g_1022fca4[256];
extern TVITEMA g_10230b20;
extern char g_10393994[256];
extern char *g_104f57a4;
extern unsigned int g_1054d338;
extern s_ED_nod25 *g_1054d33c;
extern float g_1054d340;
extern float g_1054d344;
extern float g_1054d348;
extern float g_1054d34c;
extern float g_1054d350;
extern float g_1054d354;
extern float g_1054d358;
extern float g_1054d35c;
extern int g_1054d360;
extern int g_1054d364;
extern int g_1054d368;
extern int g_1054d36c;
extern int g_1054d370;
extern float g_1054d7e0;
extern float g_1054d7e4;
extern float g_1054d7e8;
extern char g_1054d7ec;
extern char g_1054d7ed;
extern char g_1054d7ee;
extern float g_1054d7f8;
extern float g_1054d7fc;
extern float g_1054d800;
extern float g_1054d804;
extern float g_1054d808;
extern unsigned int g_1054d80c;
extern float g_1054d810;
extern int g_1054d814;
extern char g_1054d818;
extern char g_1054d819;
extern char g_1054d81a;
extern char g_1054d81c[64];
extern float g_1054d85c;
extern float g_1054d860[];
extern int g_1054d8dc;
extern int g_1054d8e0;
extern int g_1054d8e4;
extern int g_1054d8e8;
extern int g_1054d8ec;
extern int g_1054d8f0;
extern int g_1054d8f4;
extern float g_1054d8f8;
extern float g_1054d8fc;
extern float g_1054d900;
extern float g_1054d904;
extern float g_1054d908;
extern int g_1054d90c;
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
extern float g_1054d980;
extern int g_1054d990;
extern int g_1054ef78;
extern HWND g_106a1e84;
extern char *g_106a37b8;
extern unsigned int g_106ab768;
extern c_GAM_drv25 *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10778474[];

static inline void FreeBesPreview25()
{
    if (g_1054ef78 == 1) {
        if (g_1022d6d8.m_00) {
            HeapFree(g_1077774c, 0, g_1022d6d8.m_00);
            g_1022d6d8.m_00 = 0;
        }
        if (g_1022d6d8.m_04) {
            HeapFree(g_1077774c, 0, g_1022d6d8.m_04);
            g_1022d6d8.m_04 = 0;
        }
        if (g_1022d6d8.m_bits) {
            HeapFree(g_1077774c, 0, g_1022d6d8.m_bits);
            g_1022d6d8.m_bits = 0;
        }
        g_1054ef78 = 0;
    }
}

static inline void SaveOpenState25(HWND w)
{
    HWND tree = GetDlgItem(w, 0x4fc);
    HTREEITEM root = (HTREEITEM)SendMessageA(tree, TVM_GETNEXTITEM, TVGN_ROOT, 0);
    s_GAM_openNode25 *n = GAM_TreeOpened(GetDlgItem(w, 0x4fc), root);
    FILE *f = fopen(g_101fdafc, "wb");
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
        if (n->m_04)
            GAM_FreeBTree(n->m_04);
        if (n->m_08)
            GAM_FreeBTree(n->m_08);
        HeapFree(g_1077774c, 0, n);
    }
}

static inline void LoadOpenState25(HWND w)
{
    s_GAM_openNode25 *n = 0;
    FILE *f = fopen(g_101fdafc, "rb");
    if (f) {
        int hdr[2];
        hdr[0] = 0x12345678;
        fread(hdr, 8, 1, f);
        if (hdr[0] == 0x12345678 && hdr[1]) {
            fseek(f, hdr[1], 0);
            int rec[4];
            fread(rec, 16, 1, f);
            n = (s_GAM_openNode25 *)HeapAlloc(g_1077774c, 0, 12);
            n->m_00 = HeapAlloc(g_1077774c, 0, rec[1]);
            fseek(f, rec[0], 0);
            fread(n->m_00, rec[1], 1, f);
            n->m_04 = GAM_ReadBinNode(rec[2], f);
            n->m_08 = GAM_ReadBinNode(rec[3], f);
        }
        fclose(f);
    }
    HTREEITEM root = (HTREEITEM)SendMessageA(GetDlgItem(w, 0x4fc), TVM_GETNEXTITEM, TVGN_ROOT, 0);
    ED_ExpandTree(n, GetDlgItem(w, 0x4fc), root);
    if (n) {
        if (n->m_04)
            GAM_FreeBTree(n->m_04);
        if (n->m_08)
            GAM_FreeBTree(n->m_08);
        HeapFree(g_1077774c, 0, n);
    }
}

static __forceinline int BuildTreePath25(HWND w, HTREEITEM hItem)
{
    g_10230b20.hItem = hItem;
    g_10230b20.mask = TVIF_TEXT | TVIF_CHILDREN;
    g_10230b20.pszText = g_1022cfcc;
    g_10230b20.cchTextMax = 0xff;
    SendMessageA(GetDlgItem(w, 0x4fc), TVM_GETITEMA, 0, (LPARAM)&g_10230b20);
    if (g_10230b20.cChildren)
        return 0;

    strcpy(g_106a37b8, g_1022cfcc);
    for (;;) {
        strcpy(g_1022fca4, g_1022cfcc);
        HTREEITEM par = (HTREEITEM)SendMessageA(GetDlgItem(w, 0x4fc), TVM_GETNEXTITEM, TVGN_PARENT, (LPARAM)g_10230b20.hItem);
        g_10230b20.hItem = par;
        if (!par)
            break;
        SendMessageA(GetDlgItem(w, 0x4fc), TVM_GETITEMA, 0, (LPARAM)&g_10230b20);
        int len = strlen(g_1022cfcc);
        g_1022cfcc[len] = '\\';
        g_1022cfcc[len + 1] = 0;
        strcat(g_1022cfcc, g_1022fca4);
    }

    char *p;
    if ((p = strstr(g_1022fca4, "current level")) != 0) {
        g_104f57a4 = p;
        strcpy(g_1022cfcc, g_10778474);
        strcat(g_1022cfcc, p + strlen("current level"));
        strcpy(g_1022fca4, g_1022cfcc);
    } else if ((p = strstr(g_1022fca4, "Progress")) != 0) {
        g_104f57a4 = p;
        strcpy(g_1022cfcc, g_101fdaf8);
        strcat(g_1022cfcc, p + strlen("Progress"));
        strcpy(g_1022fca4, g_1022cfcc);
    } else if ((p = strstr(g_1022fca4, "Package")) != 0) {
        g_104f57a4 = p;
        strcpy(g_1022cfcc, g_101fdaf8);
        strcat(g_1022cfcc, p + strlen("Package"));
        strcpy(g_1022fca4, g_1022cfcc);
    } else {
        g_104f57a4 = 0;
        strcpy(g_1022cfcc, g_1022fca4);
        sprintf(g_1022fca4, "%s\\%s", g_101fdaf8, g_1022cfcc);
    }
    return 1;
}

static inline void AddCurrentFile25(HWND w)
{
    if (!BuildTreePath25(w, g_1022cfc8))
        return;
    strcat(g_106a37b8, "    (");
    strcat(g_106a37b8, g_1022fca4);
    strcat(g_106a37b8, ")");
    if (SendMessageA(GetDlgItem(w, 0x4dc), LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)g_106a37b8) == -1)
        SendMessageA(GetDlgItem(w, 0x4dc), LB_ADDSTRING, 0, (LPARAM)g_106a37b8);
}

// STUB: GAME 0x10056de0 frame 0x44 vs 0x54 and helper inlining
BOOL CALLBACK ED_LibDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_DRAWITEM:
        if (g_1054ef78 == 1) {
            if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x536) {
                SetWindowTextA(GetDlgItem(w, 0x533), g_1022d6d8.m_00);
                sprintf(g_1022cfcc, "%d", g_1022d6d8.m_08);
                SetWindowTextA(GetDlgItem(w, 0x534), g_1022cfcc);
                SetWindowTextA(GetDlgItem(w, 0x535), g_1022d6d8.m_04);

                BITMAPINFO bmi;
                bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = g_1022d6d8.m_w;
                bmi.bmiHeader.biHeight = g_1022d6d8.m_h;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 24;
                bmi.bmiHeader.biCompression = BI_RGB;
                bmi.bmiHeader.biSizeImage = g_1022d6d8.m_w * g_1022d6d8.m_h * 3;
                bmi.bmiHeader.biXPelsPerMeter = 0;
                bmi.bmiHeader.biYPelsPerMeter = 0;
                bmi.bmiHeader.biClrUsed = 0;
                bmi.bmiHeader.biClrImportant = 0;

                RECT rc;
                GetClientRect(GetDlgItem(w, 0x536), &rc);
                HDC dc = GetDC(GetDlgItem(w, 0x536));
                StretchDIBits(dc, rc.left, rc.top, rc.right, rc.bottom,
                    0, 0, g_1022d6d8.m_w, g_1022d6d8.m_h, g_1022d6d8.m_bits, &bmi, DIB_RGB_COLORS, SRCCOPY);
                ReleaseDC(GetDlgItem(w, 0x536), dc);
            }
        } else {
            SetWindowTextA(GetDlgItem(w, 0x533), g_1021e8fc);
            SetWindowTextA(GetDlgItem(w, 0x534), g_1021e8fc);
            SetWindowTextA(GetDlgItem(w, 0x535), g_1021e8fc);
        }
        return 0;

    case WM_DESTROY:
        SaveOpenState25(w);
        FreeBesPreview25();
        return 0;

    case WM_NOTIFY:
        {
            NMHDR *nm = (NMHDR *)lp;
            if (nm->code == TVN_SELCHANGEDA) {
                FreeBesPreview25();
                g_1022cfc8 = ((NMTREEVIEWA *)lp)->itemNew.hItem;
                if (BuildTreePath25(w, g_1022cfc8)) {
                    BES_ReadInfo(g_1022fca4, &g_1022d6d8);
                    g_1054ef78 = 1;
                    InvalidateRect(GetDlgItem(w, 0x40d), 0, 0);
                } else {
                    InvalidateRect(GetDlgItem(w, 0x40d), 0, 1);
                }
            } else if (nm->code == NM_RCLICK) {
                TVHITTESTINFO ht;
                GetCursorPos(&ht.pt);
                ScreenToClient(GetDlgItem(w, 0x4fc), &ht.pt);
                SendMessageA(GetDlgItem(w, 0x4fc), TVM_HITTEST, 0, (LPARAM)&ht);
                if (BuildTreePath25(w, ht.hItem)) {
                    strcat(g_106a37b8, "    (");
                    strcat(g_106a37b8, g_1022fca4);
                    strcat(g_106a37b8, ")");
                    int idx = SendMessageA(GetDlgItem(w, 0x4dc), LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)g_106a37b8);
                    if (idx != -1)
                        SendMessageA(GetDlgItem(w, 0x4dc), LB_DELETESTRING, idx, 0);
                }
            } else if (nm->code == NM_DBLCLK) {
                AddCurrentFile25(w);
            }
        }
        return 0;

    case WM_INITDIALOG:
        g_106a37b8 = (char *)lp;
        ED_InitTreeImages(GetDlgItem(w, 0x4fc));
        GAM_10053600(GetDlgItem(w, 0x4fc), g_101fdb00, g_101fdaf8, 0);
        LoadOpenState25(w);
        SendDlgItemMessageA(w, 0x4dc, LB_SETHORIZONTALEXTENT, 1000, 0);
        g_1022cfc8 = 0;
        g_1054ef78 = 0;
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            AddCurrentFile25(w);
            break;

        case IDCANCEL:
            EndDialog(w, 0);
            break;

        case IDABORT:
            SaveOpenState25(w);
            remove(g_101fdb00);
            GAM_10053600(GetDlgItem(w, 0x4fc), g_101fdb00, g_101fdaf8, 0);
            LoadOpenState25(w);
            g_1022cfc8 = 0;
            break;

        case 0x4dc:
            if (HIWORD(wp) == LBN_DBLCLK) {
                int sel = SendMessageA(GetDlgItem(w, 0x4dc), LB_GETCURSEL, 0, 0);
                SendMessageA(GetDlgItem(w, 0x4dc), LB_DELETESTRING, sel, 0);
            }
            break;

        case 0x530:
            {
                g_106a37b8[0] = 0;
                int cnt = SendMessageA(GetDlgItem(w, 0x4dc), LB_GETCOUNT, 0, 0);
                if (cnt <= 0) {
                    g_106a37b8[1] = 0;
                    EndDialog(w, 1);
                    return 0;
                }
                g_104f57a4 = g_106a37b8;
                for (int i = 0; i < cnt; i++) {
                    SendMessageA(GetDlgItem(w, 0x4dc), LB_GETTEXT, i, (LPARAM)g_1022cfcc);
                    int j = 0;
                    while (g_1022cfcc[j] && g_1022cfcc[j] != '(')
                        j++;
                    if (g_1022cfcc[j] == '(') {
                        char *s = g_1022cfcc + j + 1;
                        while (*s) {
                            if (*s == ')') {
                                *g_104f57a4 = 0;
                                g_104f57a4++;
                                break;
                            }
                            *g_104f57a4 = *s;
                            g_104f57a4++;
                            s++;
                        }
                    }
                }
                *g_104f57a4 = 0;
                EndDialog(w, 1);
            }
            break;
        }
        return 0;
    }
    return 0;
}

static inline s_ED_nod25 *GetFirstSel25()
{
    if (!g_1022fc70.m_nSel)
        return 0;
    if (g_1022fc70.m_sel[0].m_node)
        return g_1022fc70.m_sel[0].m_node;
    return g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
}

static inline float ComSelLightFloat25(float (*fn)(s_lig_light *), float sentinel)
{
    float v = sentinel;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        s_lig_light *l = (s_lig_light *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
        if (v < 0.0f) {
            v = fn(l);
        } else if (fn(l) != v) {
            return sentinel;
        }
    }
    return v;
}

static inline int ComSelLightFlag25(int mask)
{
    int v = -1;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        int *l = (int *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
        if (v < 0) {
            v = l[8] & mask;
        } else if ((l[8] & mask) != v) {
            return -1;
        }
    }
    return v;
}

static inline unsigned int ComSelBesFlag25(unsigned int mask)
{
    unsigned int v = 2;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        if (g_1022fc70.m_sel[i].m_node) {
            COM_message("c_ED_ent_list::ComSel_GetBES_flag() error");
        } else {
            unsigned int f = g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_flags & mask;
            if (v == 2)
                v = f;
            else if (f != v)
                return 2;
        }
    }
    return v;
}

static inline float ComSelObjFloat25(int off)
{
    float v = -1.0f;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        char *o = (char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
        float cur = *(float *)(o + off);
        if (v < 0.0f)
            v = cur;
        else if (cur != v)
            return -1.0f;
    }
    return v;
}

// STUB: GAME 0x10070da0 frame 0x1c vs 0x20 and ComSel helper inlining
void ED_RefreshD()
{
    int dirty = 0;
    if (g_106ab768 == 9)
        return;

    unsigned int nSel = g_1022fc70.m_nSel;
    if (nSel == 0) {
        if (g_1054d338)
            ED_WIN_OnSelChanged(5);
        return;
    }
    if (nSel == 1) {
        if (g_1054d338 != 1 || g_1054d33c != GetFirstSel25()) {
            ED_WIN_OnSelChanged(5);
            return;
        }
    }
    if (nSel != g_1054d338)
        dirty = 1;

    g_1054d33c = GetFirstSel25();
    unsigned int flags = GAM_SelFlags();

    if (flags & 0x800) {
        int *o = (int *)g_1054d33c->m_80;
        if (o[4] != g_1054d978 || o[5] != g_1054d97c || *(float *)(o + 2) != g_1054d980 || o[1] != g_1054d990)
            dirty = 1;
    }

    if (flags & 2) {
        if (ComSelLightFloat25(LIG_LIGHT_GetColorR, -1.0f) != g_1054d340
            || ComSelLightFloat25(LIG_LIGHT_GetColorG, -1.0f) != g_1054d344
            || ComSelLightFloat25(LIG_LIGHT_GetColorB, -1.0f) != g_1054d348
            || ComSelLightFloat25(LIG_LIGHT_GetRadius, -1.0f) != g_1054d34c
            || ComSelLightFloat25(LIG_LIGHT_GetConstF, -1e20f) != g_1054d350
            || ComSelLightFloat25(LIG_LIGHT_GetLinearF, -1e20f) != g_1054d354
            || ComSelLightFlag25(0x10) != g_1054d360
            || ComSelLightFlag25(0x20) != g_1054d364
            || ComSelLightFlag25(0x40) != g_1054d368) {
            dirty = 1;
        }

        int v1;
        for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++)
            v1 = g_1077748c->LightVfn2f8(g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80);
        if (g_1054d36c != v1)
            dirty = 1;

        int v2;
        for (unsigned int j = 0; j < g_1022fc70.m_nSel; j++)
            v2 = g_1077748c->LightVfn308(g_1022fc70.m_slots[g_1022fc70.m_sel[j].m_id]->m_node->m_80);
        if (g_1054d370 != v2)
            dirty = 1;
    }

    if (flags & 4) {
        float t = 2.0f;
        for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
            s_lig_light *l = (s_lig_light *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
            if (i == 0) t = LIG_LIGHT_GetCosTheta(l);
            else if (LIG_LIGHT_GetCosTheta(l) != t) { t = 2.0f; break; }
        }
        if (g_1054d358 != t) {
            dirty = 1;
        } else {
            float p = 2.0f;
            for (unsigned int j = 0; j < g_1022fc70.m_nSel; j++) {
                s_lig_light *l = (s_lig_light *)g_1022fc70.m_slots[g_1022fc70.m_sel[j].m_id]->m_node->m_80;
                if (j == 0) p = LIG_LIGHT_GetCosPhi(l);
                else if (LIG_LIGHT_GetCosPhi(l) != p) { p = 2.0f; break; }
            }
            if (g_1054d35c != p)
                dirty = 1;
        }
    }

    if (flags & 1) {
        if (strcmp(g_1054d33c->m_name, g_1054d81c) != 0)
            dirty = 1;
    }

    if (flags & 0x200) {
        float c2;
        int mixed = 0;
        for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
            s_ED_nod25 *nd = g_1022fc70.m_sel[i].m_node ? g_1022fc70.m_sel[i].m_node : g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node;
            if (i == 0) c2 = nd->m_5c;
            else if (c2 != nd->m_5c) { mixed = 1; break; }
        }
        float cd = mixed ? -1.0f : (float)sqrt(c2);
        if ((float)fabs(cd - g_1054d85c) > 0.1f)
            dirty = 1;
    }

    if (flags & 0x400) {
        if (!COM_TXT_strings_same((char *)g_1054d33c->m_80 + 4, g_1054d938))
            dirty = 1;
    }

    if (flags & 0x40) {
        unsigned int bf = *(unsigned int *)((char *)g_1054d33c->m_80 + 4);
        if (g_1054d8dc != (int)((bf >> 1) & 1)
            || g_1054d8e4 != (int)((bf >> 2) & 1)
            || g_1054d8e8 != (int)((bf >> 7) & 1)
            || g_1054d8ec != (int)((bf >> 10) & 1)
            || g_1054d8f0 != (int)((bf >> 3) & 1)
            || g_1054d8e0 != (int)((bf >> 8) & 1)
            || g_1054d8f4 != (int)((bf >> 9) & 1)) {
            dirty = 1;
        }

        float vx;
        for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
            if (!g_1022fc70.m_sel[i].m_node) continue;
            c_Vector3 v;
            ((c_ED_besProp25 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(6, &v);
            if (i == 0) vx = v.x;
            else if (fabs(vx - v.x) > 0.01) { vx = 0.0f; break; }
        }
        if ((float)fabs(vx - g_1054d900) > 0.005f) {
            dirty = 1;
        } else {
            float vy;
            for (unsigned int j = 0; j < g_1022fc70.m_nSel; j++) {
                if (!g_1022fc70.m_sel[j].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp25 *)g_1022fc70.m_sel[j].m_node->m_80)->GetProp(6, &v);
                if (j == 0) vy = v.y;
                else if (fabs(vy - v.y) > 0.01) { vy = 0.0f; break; }
            }
            if ((float)fabs(vy - g_1054d904) > 0.005f) {
                dirty = 1;
            } else {
                float vz;
                for (unsigned int k = 0; k < g_1022fc70.m_nSel; k++) {
                    if (!g_1022fc70.m_sel[k].m_node) continue;
                    c_Vector3 v;
                    ((c_ED_besProp25 *)g_1022fc70.m_sel[k].m_node->m_80)->GetProp(6, &v);
                    if (k == 0) vz = v.z;
                    else if (fabs(vz - v.z) > 0.01) { vz = 0.0f; break; }
                }
                if ((float)fabs(vz - g_1054d908) > 0.005f)
                    dirty = 1;
            }
        }

        int p0b;
        for (unsigned int i1 = 0; i1 < g_1022fc70.m_nSel; i1++) {
            if (!g_1022fc70.m_sel[i1].m_node) continue;
            int val;
            ((c_ED_besProp25 *)g_1022fc70.m_sel[i1].m_node->m_80)->GetProp(0xb, &val);
            if (i1 == 0) p0b = val;
            else if (p0b != val) { p0b = 0; break; }
        }
        if (p0b != g_1054d90c) dirty = 1;

        float p10;
        for (unsigned int i2 = 0; i2 < g_1022fc70.m_nSel; i2++) {
            if (!g_1022fc70.m_sel[i2].m_node) continue;
            float val;
            ((c_ED_besProp25 *)g_1022fc70.m_sel[i2].m_node->m_80)->GetProp(0x10, &val);
            if (i2 == 0) p10 = val;
            else if (p10 != val) { p10 = -0.1f; break; }
        }
        if ((float)fabs(p10 - g_1054d8f8) > 0.999f) dirty = 1;

        float p1e;
        for (unsigned int i3 = 0; i3 < g_1022fc70.m_nSel; i3++) {
            if (!g_1022fc70.m_sel[i3].m_node) continue;
            c_ED_besProp25 *bp = (c_ED_besProp25 *)g_1022fc70.m_sel[i3].m_node->m_80;
            if (!bp) continue;
            float val;
            bp->GetProp(0x1e, &val);
            if (i3 == 0) p1e = val;
            else if (p1e != val) { p1e = -0.1f; break; }
        }
        if ((float)fabs(p1e - g_1054d8fc) > 0.999f) dirty = 1;

        int p12;
        for (unsigned int i4 = 0; i4 < g_1022fc70.m_nSel; i4++) {
            if (!g_1022fc70.m_sel[i4].m_node) continue;
            int val;
            ((c_ED_besProp25 *)g_1022fc70.m_sel[i4].m_node->m_80)->GetProp(0x12, &val);
            if (i4 == 0) p12 = val;
            else if (p12 != val) { p12 = -1; break; }
        }
        if (p12 != g_1054d910) dirty = 1;

        int p16;
        for (unsigned int i5 = 0; i5 < g_1022fc70.m_nSel; i5++) {
            if (!g_1022fc70.m_sel[i5].m_node) continue;
            int val;
            ((c_ED_besProp25 *)g_1022fc70.m_sel[i5].m_node->m_80)->GetProp(0x16, &val);
            if (i5 == 0) p16 = val;
            else if (p16 != val) { p16 = -1; break; }
        }
        if (p16 != g_1054d918) dirty = 1;
    }

    if (flags & 0x80) {
        unsigned long wpf;
        for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
            if (g_1022fc70.m_sel[i].m_node) continue;
            short id = (short)(int)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
            unsigned long fl = COM_WP_GetFlags(id);
            if (i == 0) wpf = fl;
            else if (wpf != fl) { wpf = 0; break; }
        }
        if (g_1054d91c != wpf)
            dirty = 1;
    }

    if (flags & 0x100) {
        if (g_1054d920 != ComSelBesFlag25(0x200)
            || g_1054d924 != (ComSelBesFlag25(0x8000000) != 0)
            || g_1054d928 != ComSelBesFlag25(0x400)
            || g_1054d92c != ComSelBesFlag25(0x800)
            || g_1054d930 != ComSelBesFlag25(0x100000)) {
            dirty = 1;
        }
    }

    if (flags & 8) {
        int *lod = *(int **)((char *)g_1054d33c->m_80 + 0x18);
        unsigned int cnt = lod[1];
        float *vals = (float *)lod[2];
        for (unsigned int i = 0; i < cnt; i++) {
            if (fabs(vals[i] - g_1054d860[i]) > 0.001) {
                dirty = 1;
                break;
            }
        }
    }

    if ((flags & 0x1000) && !dirty) {
        unsigned int af;
        if (g_1022fc70.GetAreaFlags(&af, 0) && g_1054d80c != af) {
            dirty = 1;
        } else {
            int ok = 1;
            {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 4);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d810 != v) ok = 0;
            }
            if (ok) {
                int v = -1;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    int cur = *(int *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 8);
                    if (v < 0) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d814 != v) ok = 0;
            }
            if (ok) {
                char b = 0;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    char cur = *((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0xd);
                    if (i == 0) b = cur;
                    else if (cur != b) { same = 0; break; }
                }
                if (same && g_1054d818 != b) ok = 0;
            }
            if (ok) {
                char b = 0;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    char cur = *((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0xc);
                    if (i == 0) b = cur;
                    else if (cur != b) { same = 0; break; }
                }
                if (same && g_1054d819 != b) ok = 0;
            }
            if (ok) {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x10);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d7f8 != v) ok = 0;
            }
            if (ok) {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x14);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d7fc != v) ok = 0;
            }
            if (ok) {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x18);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d800 != v) ok = 0;
            }
            if (ok) {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x1c);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d804 != v) ok = 0;
            }
            if (ok) {
                float v = -1.0f;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x20);
                    if (v < 0.0f) v = cur;
                    else if (cur != v) { same = 0; break; }
                }
                if (same && g_1054d808 != v) ok = 0;
            }
            if (ok) {
                char b = 0;
                int same = 1;
                for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                    char cur = *((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x24);
                    if (i == 0) b = cur;
                    else if (cur != b) { same = 0; break; }
                }
                if (same && g_1054d81a != b) ok = 0;
            }
            if (!ok)
                dirty = 1;
        }
    }

    if (flags & 0x2000) {
        float fv;
        char bv;
        if (g_1022fc70.ComSel_GetObjF0c(&fv) == 1.0f && g_1054d7e0 != fv)
            dirty = 1;
        if (g_1022fc70.ComSel_GetObjF10(&fv) == 1.0f && g_1054d7e4 != fv)
            dirty = 1;
        if (g_1022fc70.ComSel_GetObjF14(&fv) == 1.0f && g_1054d7e8 != fv)
            dirty = 1;
        if (g_1022fc70.ComSel_GetByte18(&bv) == 1 && g_1054d7ec != bv)
            dirty = 1;
        if (g_1022fc70.ComSel_GetByte19(&bv) == 1 && g_1054d7ed != bv)
            dirty = 1;
        if (g_1022fc70.ComSel_GetByte1a(&bv) == 1 && g_1054d7ee != bv) {
            ED_WIN_OnSelChanged(5);
            return;
        }
    }

    if (dirty) {
        ED_WIN_OnSelChanged(5);
        return;
    }

    if (!g_1022fc70.m_nSel)
        return;

    unsigned int ti;
    for (ti = 0; ti < 0xef; ti++) {
        if (g_101fc40c[ti].m_id == 0x4bf && g_101fc40c[ti].m_active == 1)
            break;
    }
    if (ti >= 0xef)
        return;

    s_ED_secRef25 *list = 0;
    for (unsigned int si = 0; si < g_1022fc70.m_nSel; si++) {
        s_ED_nod25 *nd = g_1022fc70.m_sel[si].m_node;
        if (nd) {
            list = ED_SecRefs(nd, list);
        } else if (g_1022fc70.m_sel[si].m_id) {
            nd = g_1022fc70.m_slots[g_1022fc70.m_sel[si].m_id]->m_node;
            if (nd->m_type <= 1 || nd->m_type == 7)
                list = ED_SecRefs(nd, list);
        }
    }

    int listLen = 0;
    for (s_ED_secRef25 *p = list; p; p = p->m_next)
        listLen++;

    if (listLen != SendDlgItemMessageA(g_106a1e84, 0x4c0, LB_GETCOUNT, 0, 0)) {
        ED_WIN_OnSelChanged(5);
        return;
    }

    if (!list)
        return;

    for (s_ED_secRef25 *q = list; q; q = q->m_next) {
        int found;
        if (q->m_cnt == g_1022fc70.m_nSel) {
            found = SendDlgItemMessageA(g_106a1e84, 0x4c0, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)(q->m_nod + 8));
        } else {
            sprintf(g_10393994, "*%s*", q->m_nod + 8);
            found = SendDlgItemMessageA(g_106a1e84, 0x4c0, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)g_10393994);
        }
        if (found == -1) {
            dirty = 1;
            break;
        }
    }

    while (list) {
        s_ED_secRef25 *cur = list;
        list = list->m_next;
        if (cur)
            HeapFree(g_1077774c, 0, cur);
    }

    if (dirty)
        ED_WIN_OnSelChanged(5);
}
