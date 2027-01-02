// Group 24 (TODO_4): 2 large editor functions (4207 B - 4231 B).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../c_vector3.h"

struct s_ED_trs24 {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_ED_wnode24 {
    char _00[0x4c];
    c_Vector3 m_4c;                                 // +0x4c
    float m_58;                                     // +0x58
    s_ED_trs24 *m_trs;                              // +0x5c
    int _60;
    unsigned int m_flags;                           // +0x64
};

struct s_ED_nod24 {
    int m_00;
    s_ED_wnode24 *m_wnode;                          // +0x04
    char m_name[0x48];                              // +0x08
    int m_50[2];                                    // +0x50
    unsigned int m_flags;                           // +0x58
    int m_5c;                                       // +0x5c
    int _60[2];
    unsigned int m_nChildren;                       // +0x68
    s_ED_nod24 **m_children;                        // +0x6c
    int _70[3];
    int m_type;                                     // +0x7c
    void *m_80;                                     // +0x80
    int _84[5];
    int m_98;                                       // +0x98
};

struct s_ED_obj10_24 {
    int m_00;
    char *m_str;
};

class c_ED_lib24 {
public:
    unsigned int m_cnt;                             // +0x00 (0x10250b48)
    char m_name[0x40];                              // +0x04 (0x10250b4c)
    unsigned char m_sel[1000];                      // +0x44 (0x10250b8c)
    char *m_path[1000];                             // +0x42c (0x10250f74)
    char *m_disp[1000];                             // +0x13cc (0x10251f14)

    void Clear();                                   // 0x10066fb0
    void RemoveUsed();                              // 0x10067230
    void Save();                                    // 0x10067320
    void Load(char *name);                          // 0x100673e0
};

struct s_ED_libs24 {
    unsigned int m_cnt;                             // +0x00 (0x106a37c0)
    int m_cur;                                      // +0x04 (0x106a37c4)
    char m_names[100][0x40];                        // +0x08 (0x106a37c8)
};

struct s_ED_glob24 {
    float m_00;                                     // 0x1022cbfc
    float m_04;                                     // 0x1022cc00
    float m_08;                                     // 0x1022cc04
    float m_0c;                                     // 0x1022cc08
    float m_10;                                     // 0x1022cc0c
    float m_14;                                     // 0x1022cc10
    int m_18;                                       // 0x1022cc14
    int m_1c;                                       // 0x1022cc18
};

struct s_ED_objPropDlg24 {
    int m_custom;                                   // 0x106a520c
    unsigned char m_04;                             // 0x106a5210
    unsigned char m_05;                             // 0x106a5211
    unsigned char m_06;                             // 0x106a5212
    unsigned char m_07;                             // 0x106a5213
    unsigned char m_08;                             // 0x106a5214
    unsigned char m_09;                             // 0x106a5215
    unsigned char _0a[2];
    float m_0c;                                     // 0x106a5218
    float m_10;                                     // 0x106a521c
    float m_14;                                     // 0x106a5220
    float m_18;                                     // 0x106a5224
    float m_1c;                                     // 0x106a5228
    int m_20;                                       // 0x106a522c
    int m_24;                                       // 0x106a5230
    int m_28;                                       // 0x106a5234
    int m_2c;                                       // 0x106a5238
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv24 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_question(char *fmt, ...);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) unsigned long COM_REN_GetBackgroudFogColor();
__declspec(dllimport) unsigned int fwrite_safe(void *buf, unsigned int sz, unsigned int cnt, FILE *f);

void GAM_FillSelList(HWND hwnd);                    // 0x1004fa40
BOOL CALLBACK GAM_NameDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1004fac0
void ED_LibEdit(HWND w);                            // 0x1004fcf0
void ED_SnapDlgSet(HWND w);                         // 0x1004fef0
void ED_PlaceDlgInit(HWND w, char *lib);            // 0x100500f0
void ED_LibPreview(HWND w);                         // 0x10050580
void ED_SnapDlgGet();                               // 0x10050760
void ED_ObjProps_Read();                            // 0x10050990
void ED_LibDelete();                                // 0x10067600

void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
void GAM_WBuf_Begin(int v);                         // 0x1007c5d0
void GAM_FlushWBuf(FILE *fp);                       // 0x1007c730
void ED_SCN2_Save3(void *p, FILE *f);               // 0x1007cb00
void ED_SCN2_SaveLight(void *p, FILE *f);           // 0x1007d4c0
void ED_SCN2_Save5(void *p, FILE *f);               // 0x1007da10
void ED_SCN2_Save9(void *p, FILE *f);               // 0x1007de80
void ED_SCN2_SaveWP(short id, FILE *f);             // 0x1007e370
void ED_SaveChunk8(char *rec, FILE *f);             // 0x1007e750
void ED_SCN2_SaveRec(void *r, FILE *f);             // 0x1007e9c0
void ED_SaveChunkB(void *rec, FILE *f);             // 0x1007eed0
void ED_SaveSector(void *sec, FILE *f);             // 0x1007f130
void ED_SCN2_SaveC(void *p, FILE *f);               // 0x1007f380
void ED_SCN2_SaveIds(void *s, FILE *f);             // 0x1007f860

extern int g_101fdad4;
extern int g_10225620[50];
extern s_ED_glob24 g_1022cbfc;
extern char g_1022daf0[256];
extern char *g_1022fc68;
extern c_ED_lib24 g_10250b48;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
extern int g_103957f4[0x4000];
extern HWND g_106a1e84;
extern RECT g_106a1fdc;
extern s_ED_libs24 g_106a37c0;
extern int g_106a51c8;
extern int g_106a51cc, g_106a51d0, g_106a51d4, g_106a51d8, g_106a51dc, g_106a51e0, g_106a51e4, g_106a51e8;
extern float g_106a51ec, g_106a51f0, g_106a51f4, g_106a51f8, g_106a51fc, g_106a5200, g_106a5204, g_106a5208;
extern s_ED_objPropDlg24 g_106a520c;
extern int g_106abbbc;
extern c_GAM_drv24 *g_1077748c;
extern HANDLE g_1077774c;

static inline void WBufGrowAppend24(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *nb = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 0xc350);
        memcpy(nb, g_1022fc68, g_1039398c);
        g_1039398c += 0xc350;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = nb;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}

static __forceinline void WBufBegin24(int id)
{
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    GAM_WBuf_Append(&id, 4);
    GAM_WBuf_Append(&id, 4);
}

static __forceinline void WBufFlush24(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}

static __forceinline unsigned int WNodeFlags24(s_ED_wnode24 *w)
{
    return w->m_flags;
}

static __forceinline float WNodeRadius24(s_ED_wnode24 *w)
{
    return w->m_58;
}

// FUNCTION: GAME 0x1007fb90
void ED_SaveNodes(s_ED_nod24 *n, FILE *f)
{
    unsigned int cnt;
    unsigned int i;

    WBufBegin24(1);

    WBufGrowAppend24(&n->m_type, 4);

    cnt = 0;
    for (i = 0; i < n->m_nChildren; i++) {
        if (!(n->m_children[i]->m_flags & 8))
            cnt++;
    }
    WBufGrowAppend24(&cnt, 4);

    cnt = 0;
    for (i = 0; i < n->m_nChildren; i++) {
        if (n->m_children[i]->m_flags & 8)
            cnt++;
    }
    WBufGrowAppend24(&cnt, 4);

    WBufGrowAppend24(&n->m_98, 4);
    WBufGrowAppend24(&n->m_flags, 4);
    WBufGrowAppend24(&n->m_5c, 4);
    WBufGrowAppend24(n->m_50, 8);

    cnt = strlen(n->m_name);
    WBufGrowAppend24(&cnt, 1);
    WBufGrowAppend24(n->m_name, cnt);

    WBufFlush24(f);

    if (n->m_wnode) {
        if (!n->m_wnode->m_trs) {
            COM_message("ED_SCN2_Save_Nod: ->pos is static!");
            return;
        }
        WBufBegin24(2);

        unsigned int fl = WNodeFlags24(n->m_wnode);
        WBufGrowAppend24(&fl, 4);
        float f58 = WNodeRadius24(n->m_wnode);
        WBufGrowAppend24(&f58, 4);
        c_Vector3 v4c = n->m_wnode->m_4c;
        WBufGrowAppend24(&v4c, 12);

        s_ED_trs24 *t = n->m_wnode->m_trs;
        WBufGrowAppend24(&t->pos, 12);
        WBufGrowAppend24(&t->rot.x, 4);
        WBufGrowAppend24(&t->rot.y, 4);
        WBufGrowAppend24(&t->rot.z, 4);
        WBufGrowAppend24(&t->scale.x, 4);
        GAM_WBuf_Append(&t->scale.y, 4);
        GAM_WBuf_Append(&t->scale.z, 4);

        WBufFlush24(f);
    }

    switch (n->m_type) {
    case 0x01:
        if (n->m_80)
            ED_SCN2_Save3(n->m_80, f);
        break;
    case 0x0d:
        ED_SaveChunkB(n->m_80, f);
        ED_SaveSector(n->m_80, f);
        break;
    case 0x0e:
        ED_SCN2_SaveC(n->m_80, f);
        break;
    case 0x0f:
        {
            char *d = (char *)n->m_80;
            GAM_WBuf_Begin(0xd);
            GAM_WBuf_Append(d + 4, 4);
            GAM_FlushWBuf(f);
        }
        break;
    case 0x12:
        ED_SCN2_SaveIds(n->m_80, f);
        break;
    }

    if (n->m_flags & 8) {
        switch (n->m_type) {
        case 0x07:
            ED_SCN2_SaveLight(n->m_80, f);
            break;
        case 0x10:
            {
                s_ED_obj10_24 *p = (s_ED_obj10_24 *)n->m_80;
                GAM_WBuf_Begin(0x18);
                GAM_WBuf_Append(&p->m_00, 4);
                if (p->m_str) {
                    unsigned int len = strlen(p->m_str) + 1;
                    GAM_WBuf_Append(&len, 4);
                    GAM_WBuf_Append(p->m_str, len);
                } else {
                    unsigned int z = 0;
                    GAM_WBuf_Append(&z, 4);
                }
                GAM_FlushWBuf(f);
            }
            break;
        case 0x13:
            GAM_WBuf_Begin(0x17);
            GAM_WBuf_Append(n->m_80, 4);
            GAM_FlushWBuf(f);
            break;
        case 0x11:
            {
                unsigned long col = COM_REN_GetBackgroudFogColor();
                GAM_WBuf_Begin(0x19);
                GAM_WBuf_Append(&col, 4);
                GAM_FlushWBuf(f);
            }
            break;
        case 0x08:
            ED_SCN2_Save5(n->m_80, f);
            break;
        case 0x09:
            ED_SCN2_SaveWP((unsigned short)(int)n->m_80, f);
            break;
        case 0x101:
            {
                char *d = (char *)n->m_80;
                GAM_WBuf_Begin(7);
                GAM_WBuf_Append(d, 4);
                GAM_FlushWBuf(f);
                ED_SaveChunk8((char *)n->m_80, f);
            }
            break;
        case 0x0a:
            ED_SCN2_Save9(n->m_80, f);
            break;
        case 0x102:
            ED_SCN2_SaveRec(n->m_80, f);
            break;
        case 0x103:
            GAM_WBuf_Begin(0x13);
            GAM_WBuf_Append(n->m_80, 0xc);
            GAM_FlushWBuf(f);
            break;
        case 0x104:
            GAM_WBuf_Begin(0x14);
            GAM_WBuf_Append(&n->m_80, 4);
            GAM_FlushWBuf(f);
            break;
        case 0x105:
            GAM_WBuf_Begin(0x15);
            GAM_WBuf_Append(n->m_80, 8);
            GAM_FlushWBuf(f);
            break;
        }
    }

    for (i = 0; i < n->m_nChildren; i++) {
        if (!(n->m_children[i]->m_flags & 8))
            ED_SaveNodes(n->m_children[i], f);
    }
    for (i = 0; i < n->m_nChildren; i++) {
        if (n->m_children[i]->m_flags & 8)
            ED_SaveNodes(n->m_children[i], f);
    }
}

static inline void RefillLibList24(HWND w)
{
    HWND lb = GetDlgItem(w, 0x42a);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < g_10250b48.m_cnt; i++) {
        char *s = g_10250b48.m_disp[i] ? g_10250b48.m_disp[i] : g_10250b48.m_path[i];
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)s);
        if (g_10250b48.m_sel[i])
            SendMessageA(lb, LB_SETSEL, 1, i);
    }
}

static inline void UpdateFloatEdit24(HWND w, int id, float &dst)
{
    char buf[256];
    GetDlgItemTextA(w, id, buf, 0xff);
    double v = atof(buf);
    if (dst != (float)v) {
        dst = (float)v;
        if (v < 0.01f)
            dst = 0.01f;
    }
}

// STUB: GAME 0x10050a90 register choice ebx/ebp and WM_COMMAND switch layout
BOOL CALLBACK ED_Dlg3(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_DESTROY:
        {
            int cur = SendMessageA(GetDlgItem(w, 0x429), CB_GETCURSEL, 0, 0);
            g_101fdad4 = cur;
            if (cur > -1) {
                int cnt = SendMessageA(GetDlgItem(w, 0x42a), LB_GETCOUNT, 0, 0);
                g_106abbbc = 0;
                for (int i = 0; i < cnt; i++) {
                    int sel = SendMessageA(GetDlgItem(w, 0x42a), LB_GETSEL, i, 0);
                    g_10225620[g_106abbbc] = sel;
                    if (sel) {
                        g_10225620[g_106abbbc] = i;
                        g_106abbbc++;
                        if (g_106abbbc == 50)
                            break;
                    }
                }
            }
            ED_SnapDlgGet();
        }
        return 0;

    case WM_DRAWITEM:
        if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x430)
            ED_LibPreview(w);
        return 0;

    case WM_INITDIALOG:
        g_106a37c0.m_cur = 0;
        if (w) {
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                g_106a1fdc.right - g_106a1fdc.left,
                g_106a1fdc.bottom - g_106a1fdc.top, 0);
        }
        SendDlgItemMessageA(w, 0x42a, LB_SETHORIZONTALEXTENT, 500, 0);
        ED_PlaceDlgInit(w, 0);
        SetDlgItemTextA(w, 0x482, g_106a520c.m_custom ? "Object properties : custom" : "Object properties : default");

        if (g_101fdad4 > -1) {
            SendMessageA(GetDlgItem(w, 0x429), CB_SETCURSEL, g_101fdad4, 0);
            int cur = SendMessageA(GetDlgItem(w, 0x429), CB_GETCURSEL, 0, 0);
            if (cur != -1 && cur != g_106a37c0.m_cur) {
                g_106a37c0.m_cur = cur;
                g_10250b48.Clear();
                g_10250b48.Load(g_106a37c0.m_names[cur]);
                GAM_FillSelList(w);
            }
            RefillLibList24(w);
            for (int i = 0; i < g_106abbbc; i++)
                SendMessageA(GetDlgItem(w, 0x42a), LB_SETSEL, 1, g_10225620[i]);
        }
        SetFocus(GetDlgItem(w, 0x429));
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;

        case 0x40c:
            strcpy(g_1022daf0, "Create new library");
            if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_NEWLIB", w, GAM_NameDlgProc, 0)) {
                INP_Clear(1);
                COM_TXT_ConvertToSmallCaseString(g_1022daf0);
                unsigned int i;
                for (i = 0; i < g_106a37c0.m_cnt; i++) {
                    if (COM_TXT_strings_same(g_1022daf0, g_106a37c0.m_names[i]))
                        break;
                }
                if (i == g_106a37c0.m_cnt || COM_question("Overwrite existing library? (%s)", g_1022daf0)) {
                    g_10250b48.Clear();
                    strcpy(g_10250b48.m_name, g_1022daf0);
                    g_10250b48.Save();
                    ED_PlaceDlgInit(g_106a1e84, g_1022daf0);
                    SendMessageA(GetDlgItem(g_106a1e84, 0x429), CB_SELECTSTRING, (WPARAM)-1, (LPARAM)g_1022daf0);
                }
                GAM_FillSelList(w);
            }
            break;

        case 0x40d:
            ED_LibEdit(w);
            break;

        case 0x40e:
            if (COM_question("Remove selected files?")) {
                unsigned int n = SendMessageA(GetDlgItem(w, 0x42a), LB_GETSELITEMS, 0x3fff, (LPARAM)g_103957f4);
                memset(g_10250b48.m_sel, 0, g_10250b48.m_cnt);
                for (unsigned int i = 0; i < n; i++)
                    g_10250b48.m_sel[g_103957f4[i]] = 1;
                g_10250b48.RemoveUsed();
                RefillLibList24(w);
            }
            break;

        case 0x40f:
            {
                for (unsigned int i = 0; i < g_10250b48.m_cnt; i++)
                    g_10250b48.m_sel[i] = 1;
                RefillLibList24(w);
            }
            break;

        case 0x410:
            {
                for (unsigned int i = 0; i < g_10250b48.m_cnt; i++)
                    g_10250b48.m_sel[i] = 0;
                RefillLibList24(w);
            }
            break;

        case 0x411:
            {
                for (unsigned int i = 0; i < g_10250b48.m_cnt; i++)
                    g_10250b48.m_sel[i] = !g_10250b48.m_sel[i];
                RefillLibList24(w);
            }
            break;

        case 0x412:
            g_106a520c.m_custom = 0;
            g_106a520c.m_04 = 1;
            g_106a520c.m_05 = 0;
            g_106a520c.m_06 = 1;
            g_106a520c.m_07 = 1;
            g_106a520c.m_08 = 0;
            g_106a520c.m_09 = 0;
            g_106a520c.m_14 = 8.0f;
            g_106a520c.m_10 = 8.0f;
            g_106a520c.m_0c = 8.0f;
            g_106a520c.m_18 = 1.0f;
            g_106a520c.m_1c = 1.0f;
            g_106a520c.m_20 = 100;
            g_106a520c.m_24 = 0;
            g_106a520c.m_28 = 0;
            g_106a520c.m_2c = 0;
            SetDlgItemTextA(w, 0x482, "Object properties : default");
            break;

        case 0x413:
            ED_ObjProps_Read();
            SetDlgItemTextA(w, 0x482, g_106a520c.m_custom ? "Object properties : custom" : "Object properties : default");
            break;

        case 0x414:
            ED_LibDelete();
            break;

        case 0x419: g_106a51cc = !g_106a51cc; break;
        case 0x41a: g_106a51d0 = !g_106a51d0; break;
        case 0x41b: g_106a51d4 = !g_106a51d4; break;
        case 0x420: g_106a51d8 = !g_106a51d8; break;
        case 0x422: g_106a51dc = !g_106a51dc; break;
        case 0x424: g_106a51e0 = !g_106a51e0; break;
        case 0x426: g_106a51e8 = !g_106a51e8; break;
        case 0x427: g_1022cbfc.m_18 = !g_1022cbfc.m_18; break;

        case 0x429:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x429), CB_GETCURSEL, 0, 0);
                if (sel != -1 && sel != g_106a37c0.m_cur) {
                    g_106a37c0.m_cur = sel;
                    g_10250b48.Clear();
                    g_10250b48.Load(g_106a37c0.m_names[sel]);
                    RefillLibList24(w);
                }
            }
            break;

        case 0x42a:
            {
                unsigned int n = SendMessageA(GetDlgItem(w, 0x42a), LB_GETSELITEMS, 0x3fff, (LPARAM)g_103957f4);
                memset(g_10250b48.m_sel, 0, g_10250b48.m_cnt);
                for (unsigned int i = 0; i < n; i++)
                    g_10250b48.m_sel[g_103957f4[i]] = 1;
                ED_LibPreview(w);
            }
            break;

        case 0x42b: g_106a51c8 = 0x42b; break;
        case 0x42c: g_106a51e4 = !g_106a51e4; break;
        case 0x42d: g_106a51c8 = 0x42d; break;

        case 0x431:
            ED_SnapDlgGet();
            g_106a51ec = 0.0f;
            g_106a51f0 = 0.0f;
            g_106a51f4 = 0.0f;
            g_106a51cc = 0;
            g_106a51d0 = 0;
            g_106a51d4 = 0;
            ED_SnapDlgSet(w);
            break;

        case 0x432:
            ED_SnapDlgGet();
            g_106a5200 = 100.0f;
            g_106a51fc = 100.0f;
            g_106a51f8 = 100.0f;
            g_106a5204 = 100.0f;
            g_106a51d8 = 0;
            g_106a51dc = 0;
            g_106a51e0 = 0;
            g_106a51e4 = 0;
            ED_SnapDlgSet(w);
            break;

        case 0x433:
            ED_SnapDlgGet();
            g_106a5208 = 0.0f;
            g_106a51e8 = 0;
            ED_SnapDlgSet(w);
            break;

        case 0x462: UpdateFloatEdit24(w, 0x462, g_1022cbfc.m_14); break;
        case 0x463: UpdateFloatEdit24(w, 0x463, g_1022cbfc.m_04); break;
        case 0x464: UpdateFloatEdit24(w, 0x464, g_1022cbfc.m_00); break;
        case 0x465: UpdateFloatEdit24(w, 0x465, g_1022cbfc.m_0c); break;
        case 0x466: UpdateFloatEdit24(w, 0x466, g_1022cbfc.m_10); break;

        case 0x520:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x520), CB_GETCURSEL, 0, 0);
                g_1022cbfc.m_1c = (sel > 0) ? (sel - 1) : -1;
            }
            break;
        }
        return 0;
    }
    return 0;
}
