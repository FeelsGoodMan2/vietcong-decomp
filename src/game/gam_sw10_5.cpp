// Editor: entity list writers, selection caption and the scene properties dialog.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class I3D_obj;
struct s_ED_cnt { int *m_0, *m_4; };
class c_ED_obj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual int Prop(int id, void *data);           // +0x2c
};
struct s_ED_pos { c_Vector3 m_0; float m_c, m_10, m_14, m_18, m_1c, m_20; };
class c_ED_node {
public:
    c_Vector3 GetPos() { return m_5c->m_0; }
    float GetRotX() { return m_5c->m_c; }
    float GetRotY() { return m_5c->m_10; }
    float GetRotZ() { return m_5c->m_14; }
    float GetSclX() { return m_5c->m_18; }
    float GetSclY() { return m_5c->m_1c; }
    float GetSclZ() { return m_5c->m_20; }
    int _00[0x17];
    s_ED_pos *m_5c;
};
struct s_NOD {
    s_NOD *m_0;
    c_ED_node *m_4;
    char m_8[0x40];
    int _48[4];
    unsigned int m_58;
    int _5c[8];
    int m_7c;
    c_ED_obj *m_80;
};
struct s_ED_slot { int _00[2]; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) I3D_obj *BES_OBJ_GetCurLodDstr(I3D_obj *o, unsigned long *n);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
void ED_CountObj(I3D_obj *o, s_ED_cnt *c);          // 0x1004b9d0
void ED_CountTree(s_NOD *e, s_ED_cnt *c);           // 0x1004ba00

class c_ED_ent_listC {
public:
    s_NOD *First()
    {
        s_NOD *e;
        if (!m_30)
            return 0;
        e = m_2c[0].m_4;
        if (!e)
            e = m_24[m_2c[0].m_0]->m_8;
        return e;
    }
    char *FirstName()
    {
        s_NOD *e;
        if (!m_30)
            return 0;
        e = m_2c[0].m_4;
        if (!e)
            e = m_24[m_2c[0].m_0]->m_8;
        return e->m_8;
    }
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_ent_listC g_1022fc70;

#define ED_WrFloat(e, f) v = e; fwrite(&v, 1, 4, f)

#define ED_WR_ENTS(type, size) \
    unsigned int i; \
    float v; \
    for (i = 0; i < g_1022fc70.m_28; i++) { \
        if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 && g_1022fc70.m_24[i]->m_8->m_7c == type) { \
            fwrite(&i, 1, 4, f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetPos().x, f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetPos().y, f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetPos().z, f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetRotX(), f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetRotY(), f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetRotZ(), f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetSclX(), f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetSclY(), f); \
            ED_WrFloat(g_1022fc70.m_24[i]->m_8->m_4->GetSclZ(), f); \
            fwrite(g_1022fc70.m_24[i]->m_8->m_8, 1, 0x40, f); \
            fwrite(&g_1022fc70.m_24[i]->m_8->m_58, 1, 4, f); \
            fwrite(&g_1022fc70.m_24[i]->m_8->m_7c, 1, 4, f); \
            fwrite(g_1022fc70.m_24[i]->m_8->m_80, 1, size, f); \
        } \
    } \
    i = -1; \
    fwrite(&i, 1, 4, f);

// FUNCTION: GAME 0x100377a0
void ED_WriteType08(FILE *f)
{
    ED_WR_ENTS(8, 0x24)
}

// FUNCTION: GAME 0x10037a70
void ED_WriteType0a(FILE *f)
{
    ED_WR_ENTS(0xa, 0x44)
}

extern HANDLE g_1077774c;
extern char *g_1022fc68;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
inline void GAM_WBuf_Append(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}
struct s_ED_scnRec {
    int m_0, m_4, m_8;
    char m_c, m_d;
    int m_10, m_14, m_18, m_1c, m_20;
    char m_24;
};

inline void ED_SCN2_Save_BeginB(int t)
{
    int type = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    GAM_WBuf_Append(&type, 4);
    GAM_WBuf_Append(&type, 4);
}
inline void ED_SCN2_Save_End(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}

// STUB: GAME 0x1007e9c0 inline budget: original inlines one GAM_WBuf_Append fewer
void ED_SCN2_SaveRec(s_ED_scnRec *r, FILE *f)
{
    ED_SCN2_Save_BeginB(0x10);
    GAM_WBuf_Append(&r->m_0, 4);
    GAM_WBuf_Append(&r->m_4, 4);
    GAM_WBuf_Append(&r->m_8, 4);
    GAM_WBuf_Append(&r->m_d, 1);
    GAM_WBuf_Append(&r->m_c, 1);
    GAM_WBuf_Append(&r->m_10, 4);
    GAM_WBuf_Append(&r->m_14, 4);
    GAM_WBuf_Append(&r->m_18, 4);
    GAM_WBuf_Append(&r->m_20, 4);
    GAM_WBuf_Append(&r->m_1c, 4);
    GAM_WBuf_Append(&r->m_24, 1);
    ED_SCN2_Save_End(f);
}

extern HWND g_106a1e80;
extern int g_106a1fec;
extern s_NOD *g_106a1ff0;
extern int g_106a1ff4, g_106a1ff8;
int ED_StatusSel();                                 // 0x1004d100

inline void ED_CountSelA(int *a, int *b)
{
    s_ED_cnt c;
    unsigned long n;
    c.m_4 = b;
    c.m_0 = a;
    for (unsigned int i = 0; i < g_1022fc70.m_30; i++) {
        s_NOD *e = g_1022fc70.m_2c[i].m_4;
        if (e) {
            if (e->m_7c == 1 && e->m_80) {
                c_ED_obj *o = (c_ED_obj *)BES_OBJ_GetCurLodDstr((I3D_obj *)e->m_80, &n);
                if (o)
                    o->Prop(0x18, &c);
            }
        } else {
            ED_CountTree(g_1022fc70.m_24[g_1022fc70.m_2c[i].m_0]->m_8, &c);
        }
    }
}
inline void ED_CountSelB(int *a, int *b)
{
    s_ED_cnt c;
    c.m_4 = b;
    c.m_0 = a;
    for (unsigned int i = 0; i < g_1022fc70.m_30; i++) {
        s_NOD *e = g_1022fc70.m_2c[i].m_4;
        if (e) {
            if (e->m_7c == 1)
                ED_CountObj((I3D_obj *)e->m_80, &c);
        } else {
            ED_CountTree(g_1022fc70.m_24[g_1022fc70.m_2c[i].m_0]->m_8, &c);
        }
    }
}

// FUNCTION: GAME 0x1005d420
void ED_UpdateSelCaption()
{
    char s[100];
    int b, a;
    int n = g_1022fc70.m_30;
    switch (n) {
    default:
        b = a = 0;
        ED_CountSelA(&a, &b);
        if (g_106a1fec == n && a == g_106a1ff4 && b == g_106a1ff8)
            return;
        g_106a1ff4 = a;
        g_106a1ff8 = b;
        b = a = 0;
        ED_CountSelB(&a, &b);
        sprintf(s, "Multi selection : %d [%d/%d]", n, a, b);
        SetWindowTextA(g_106a1e80, s);
        g_106a1fec = n;
        ED_StatusSel();
        break;
    case 1:
        b = a = 0;
        ED_CountSelA(&a, &b);
        if (g_106a1fec == 1 && g_106a1ff0 == g_1022fc70.First() && a == g_106a1ff4 && b == g_106a1ff8)
            return;
        g_106a1ff4 = a;
        g_106a1ff8 = b;
        sprintf(s, "Selected : %s [%d/%d]", g_1022fc70.FirstName(), a, b);
        SetWindowTextA(g_106a1e80, s);
        g_106a1fec = 1;
        g_106a1ff0 = g_1022fc70.First();
        ED_StatusSel();
        break;
    case 0:
        if (g_106a1fec) {
            SetWindowTextA(g_106a1e80, "");
            g_106a1fec = 0;
            ED_StatusSel();
        }
        break;
    }
}

struct s_ED_cam { c_Vector3 m_0; float m_c, m_10; };
#define VF(n) virtual void V##n();
class c_GAM_drvG {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14)
    VF(15) VF(16) VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23)
    virtual HWND GetWnd();                          // +0x60
    VF(25) VF(26) VF(27)
    virtual s_ED_cam *GetCam();                     // +0x70
};
extern c_GAM_drvG *g_1077748c;
extern RECT g_106a1fdc;
extern float g_106a5284;
extern char g_1022eb08[];
extern char g_106ab780[];
extern float g_106aa31c;
extern int g_106aa320;
extern int g_101fdb04;
void ED_GetSceneName(char *name);                   // 0x1012a0c0
void ED_SetSceneName(char *name);                   // 0x1012a090

inline void ED_SetWndRect(HWND w, RECT *r)
{
    if (w)
        SetWindowPos(w, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, 0);
}

// FUNCTION: GAME 0x10058180
BOOL CALLBACK ED_ScnPropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    float f;
    int r;
    HWND h;
    switch (m) {
    case WM_INITDIALOG:
        ED_SetWndRect(w, &g_106a1fdc);
        sprintf(g_1022eb08, "%.2f", g_106a5284);
        SetDlgItemTextA(w, 0x41c, g_1022eb08);
        ED_GetSceneName(g_1022eb08);
        SetDlgItemTextA(w, 0x41d, g_1022eb08);
        SetDlgItemTextA(w, 0x41e, g_106ab780);
        sprintf(g_1022eb08, "%f", g_106aa31c);
        SetDlgItemTextA(w, 0x41f, g_1022eb08);
        SendDlgItemMessageA(w, 0x55d, CB_ADDSTRING, 0, (LPARAM)"LOW");
        SendDlgItemMessageA(w, 0x55d, CB_ADDSTRING, 0, (LPARAM)"MEDIUM");
        SendDlgItemMessageA(w, 0x55d, CB_ADDSTRING, 0, (LPARAM)"HIGH");
        SendDlgItemMessageA(w, 0x55d, CB_SETCURSEL, g_106aa320, 0);
        SetFocus(GetDlgItem(w, 0x41c));
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            SetFocus(g_1077748c->GetWnd());
            return 0;
        case 1:
            switch (GetDlgCtrlID(GetFocus())) {
            case 0x41d:
                GetDlgItemTextA(w, 0x41d, g_1022eb08, 0x3ff);
                ED_SetSceneName(g_1022eb08);
                return 0;
            case 0x41c:
                GetDlgItemTextA(w, 0x41c, g_1022eb08, 0x3ff);
                f = (float)atof(g_1022eb08);
                if (f <= g_1077748c->GetCam()->m_10) {
                    f = g_1077748c->GetCam()->m_10;
                    sprintf(g_1022eb08, "%.2f", g_106a5284);
                    SetDlgItemTextA(w, 0x41c, g_1022eb08);
                }
                g_106a5284 = f;
                return 0;
            }
            break;
        case 0x41e:
            GetDlgItemTextA(w, 0x41e, g_106ab780, 0x3ff);
            return 0;
        case 0x55d:
            r = SendDlgItemMessageA(w, 0x55d, CB_GETCURSEL, 0, 0);
            if (r >= 0) {
                g_106aa320 = r;
                return 0;
            }
            break;
        case 0x41f:
            h = GetDlgItem(w, 0x41f);
            if (GetFocus() == h && g_101fdb04 == 1) {
                COM_message("WARNING: Uncorrect change of this value can cause visibility issues in this scene!");
                g_101fdb04 = 0;
            }
            GetDlgItemTextA(w, 0x41f, g_1022eb08, 0x3ff);
            g_106aa31c = (float)atof(g_1022eb08);
            return 0;
        }
        break;
    case 0x46f:
        sprintf(g_1022eb08, "%.2f", g_106a5284);
        SetDlgItemTextA(w, 0x41c, g_1022eb08);
        ED_GetSceneName(g_1022eb08);
        SetDlgItemTextA(w, 0x41d, g_1022eb08);
        SetDlgItemTextA(w, 0x41e, g_106ab780);
        sprintf(g_1022eb08, "%f", g_106aa31c);
        SetDlgItemTextA(w, 0x41f, g_1022eb08);
        SendDlgItemMessageA(w, 0x55d, CB_SETCURSEL, g_106aa320, 0);
        break;
    case WM_NOTIFY:
        break;
    default:
        return 0;
    }
    return 0;
}
