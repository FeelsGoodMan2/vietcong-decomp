// Swarm 45, part 8: editor of the face sets of a model (main window with two pages).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_GAM_drv {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24();
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_GAM_drv *g_1077748c;

// Two times a percentage with a range.
struct s_ED_range { int m_0; float m_4, m_8; };
struct s_ED_ranges {
    int Init();                                     // 0x100a7aa0
    // The same inlined (the compiler stopped inlining it after a few times).
    void Set()
    {
        m_0.m_0 = 100;
        m_0.m_4 = 0.0f;
        m_0.m_8 = 1.0f;
        m_c.m_0 = 100;
        m_c.m_4 = 0.0f;
        m_c.m_8 = 1.0f;
    }
    s_ED_range m_0, m_c;
};
struct s_ED_faceSet { int m_0; char *m_4; int m_8, m_c, m_10; };
class c_ED_faceSets {
public:
    int FreeAll();                                  // 0x100a49d0
    int RemoveCur();                                // 0x100a5310
    int SetText(char *s);                           // 0x100a4ba0
    c_ED_faceSets()
    {
        m_0 = 0;
        m_4[0] = 0;
        m_404 = -1;
        m_808.Set();
        m_820.Set();
        m_838.Init();
        m_850.Init();
        m_868.Init();
        m_880 = 0.25f;
        m_890 = 0;
        m_894 = 0;
        m_898 = 0;
        m_884 = 0;
        m_888 = 0;
        m_88c = 0;
    }
    ~c_ED_faceSets() { FreeAll(); }
    void Reset()
    {
        m_0 = 0;
        m_4[0] = 0;
        m_404 = -1;
        m_808.Set();
        m_820.Set();
        m_838.Set();
        m_850.Set();
        m_868.Init();
        m_880 = 0.25f;
        m_890 = 0;
        m_894 = 0;
        m_898 = 0;
        m_884 = 0;
        m_888 = 0;
        m_88c = 0;
    }
    void SetFile(char *s)
    {
        int l = strlen(s);
        if (l >= 0x400)
            l = 0x3ff;
        memcpy(m_4, s, l);
        m_4[l] = 0;
    }
    char *Text();
    void SetScale(float f) { m_880 = f; }

    int m_0;                                        // changed
    char m_4[0x400];                                // model
    int m_404;                                      // number of the current set
    int _408[0x100];
    s_ED_ranges m_808, m_820, m_838, m_850, m_868;
    float m_880;
    int m_884;                                      // sets in use
    int m_888;
    s_ED_faceSet *m_88c;
    int m_890, m_894, m_898;
};
extern char g_1021e8fc[];
inline char *c_ED_faceSets::Text()
{
    for (int i = 0; i < m_884; i++)
        if (m_88c[i].m_0 == m_404)
            return m_88c[i].m_4;
    return 0;
}
// Text of the current set into its control.
#define SHOW_TEXT \
    { \
        char *s = s_set.Text(); \
        if (!s) \
            SetDlgItemTextA(w, 0x418, g_1021e8fc); \
        else \
            SetDlgItemTextA(w, 0x418, s); \
    }

extern HWND g_106abbfc;                             // window of the page
extern int g_101fde34;                              // page on screen, -1: none
BOOL CALLBACK ED_FacePageDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x100a5480
BOOL CALLBACK GAM_NameSetDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x100a6d30

extern c_ED_faceSets *g_10551cbc;                   // the sets on the page

inline float ED_Rnd01() { return (rand() % 101) * 0.01f; }

#define SHOW_INT(ID, V) \
    sprintf(buf, "%d", V); \
    SetDlgItemTextA(w, ID, buf);
#define SHOW_FLOAT(ID, V) \
    sprintf(buf, "%.2f", V); \
    SetDlgItemTextA(w, ID, buf);
// Shows one record of ranges.
#define SHOW_RANGES(M, N0, A0, B0, N1, A1, B1) \
    r = g_10551cbc->M; \
    SHOW_INT(N0, r.m_0.m_0) \
    SHOW_FLOAT(A0, r.m_0.m_4) \
    SHOW_FLOAT(B0, r.m_0.m_8) \
    SHOW_INT(N1, r.m_c.m_0) \
    SHOW_FLOAT(A1, r.m_c.m_4) \
    SHOW_FLOAT(B1, r.m_c.m_8)
// The text of a control changed: into the record.
#define EDIT_FIELD(ID, M, F, CONV) \
    case ID: \
        GetDlgItemTextA(w, LOWORD(wp), buf, 0x3ff); \
        r = g_10551cbc->M; \
        r.F = CONV(buf); \
        g_10551cbc->M = r; \
        break;
#define EDIT_RANGES(M, N0, A0, B0, N1, A1, B1) \
    EDIT_FIELD(N0, M, m_0.m_0, atoi) \
    EDIT_FIELD(A0, M, m_0.m_4, (float)atof) \
    EDIT_FIELD(B0, M, m_0.m_8, (float)atof) \
    EDIT_FIELD(N1, M, m_c.m_0, atoi) \
    EDIT_FIELD(A1, M, m_c.m_4, (float)atof) \
    EDIT_FIELD(B1, M, m_c.m_8, (float)atof)
#define ORDER(A, B) \
    if (A > B) { \
        float t = A; \
        A = B; \
        B = t; \
    }
// Button: random ranges, the percentages stay.
#define RANDOM_RANGES(ID, M, A0, B0, A1, B1) \
    case ID: \
        r = g_10551cbc->M; \
        r.m_0.m_4 = ED_Rnd01(); \
        r.m_0.m_8 = ED_Rnd01(); \
        ORDER(r.m_0.m_4, r.m_0.m_8) \
        r.m_c.m_4 = ED_Rnd01(); \
        r.m_c.m_8 = ED_Rnd01(); \
        ORDER(r.m_c.m_4, r.m_c.m_8) \
        g_10551cbc->M = r; \
        SHOW_FLOAT(A0, r.m_0.m_4) \
        SHOW_FLOAT(B0, r.m_0.m_8) \
        SHOW_FLOAT(A1, r.m_c.m_4) \
        SHOW_FLOAT(B1, r.m_c.m_8) \
        break;

// STUB: GAME 0x100a5480 logic complete; the original shares the write-back of the edit fields between the cases, ours repeats it
BOOL CALLBACK ED_FacePageDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[1024];
    s_ED_ranges r;
    switch (msg) {
    case WM_INITDIALOG:
        g_10551cbc = (c_ED_faceSets *)lp;
        SHOW_RANGES(m_808, 0x400, 0x40e, 0x412, 0x402, 0x410, 0x414)
        SHOW_RANGES(m_820, 0x3fc, 0x406, 0x40a, 0x3fe, 0x408, 0x40c)
        SHOW_RANGES(m_838, 0x440, 0x444, 0x448, 0x442, 0x446, 0x44a)
        SHOW_RANGES(m_850, 0x45a, 0x45e, 0x462, 0x45c, 0x460, 0x464)
        SHOW_RANGES(m_868, 0x556, 0x558, 0x55a, 0x557, 0x559, 0x55b)
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        EDIT_RANGES(m_808, 0x400, 0x40e, 0x412, 0x402, 0x410, 0x414)
        RANDOM_RANGES(0x433, m_808, 0x40e, 0x412, 0x410, 0x414)
        EDIT_RANGES(m_820, 0x3fc, 0x406, 0x40a, 0x3fe, 0x408, 0x40c)
        RANDOM_RANGES(0x432, m_820, 0x406, 0x40a, 0x408, 0x40c)
        EDIT_RANGES(m_838, 0x440, 0x444, 0x448, 0x442, 0x446, 0x44a)
        RANDOM_RANGES(0x44c, m_838, 0x444, 0x448, 0x446, 0x44a)
        EDIT_RANGES(m_850, 0x45a, 0x45e, 0x462, 0x45c, 0x460, 0x464)
        RANDOM_RANGES(0x466, m_850, 0x45e, 0x462, 0x460, 0x464)
        EDIT_RANGES(m_868, 0x556, 0x558, 0x55a, 0x557, 0x559, 0x55b)
        RANDOM_RANGES(0x55c, m_868, 0x558, 0x55a, 0x559, 0x55b)
        }
        break;
    }
    return 0;
}

// Creates a page and puts it into the tab control.
#define SHOW_PAGE(RES, PROC, NUM) \
    g_106abbfc = CreateDialogParamA(g_1077748c->GetInst(), MAKEINTRESOURCE(RES), GetDlgItem(w, 0x52f), PROC, (LPARAM)&s_set); \
    if (g_106abbfc) { \
        g_101fde34 = NUM; \
        GetWindowRect(GetDlgItem(w, 0x52f), &r); \
        SendMessageA(GetDlgItem(w, 0x52f), TCM_ADJUSTRECT, 0, (LPARAM)&r); \
        pt.x = r.left; \
        pt.y = r.top; \
        ScreenToClient(GetDlgItem(w, 0x52f), &pt); \
        MoveWindow(g_106abbfc, pt.x, pt.y, r.right - r.left, r.bottom - r.top, TRUE); \
        ShowWindow(g_106abbfc, SW_SHOW); \
        UpdateWindow(g_106abbfc); \
    }

// FUNCTION: GAME 0x100a70d0
BOOL CALLBACK ED_FaceSetDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    static c_ED_faceSets s_set;
    char buf[1024];
    TCITEMA it;
    RECT r;
    POINT pt;
    int i;
    switch (msg) {
    case WM_INITDIALOG:
        s_set.Reset();
        s_set.SetFile((char *)lp);
        for (i = 0; i < 10; i++) {
            sprintf(buf, "%d", i);
            SendDlgItemMessageA(w, 0x3f2, CB_ADDSTRING, 0, (LPARAM)buf);
        }
        s_set.m_404 = 0;
        SendDlgItemMessageA(w, 0x3f2, CB_SETCURSEL, 0, 0);
        SHOW_TEXT
        sprintf(buf, "%.2f", s_set.m_880);
        SetDlgItemTextA(w, 0x404, buf);
        it.mask = TCIF_TEXT | TCIF_IMAGE;
        it.iImage = -1;
        it.pszText = "Global Fce";
        SendMessageA(GetDlgItem(w, 0x52f), TCM_INSERTITEMA, 0, (LPARAM)&it);
        it.mask = TCIF_TEXT | TCIF_IMAGE;
        it.iImage = -1;
        it.pszText = "Models";
        SendMessageA(GetDlgItem(w, 0x52f), TCM_INSERTITEMA, 1, (LPARAM)&it);
        g_101fde34 = -1;
        SHOW_PAGE(0x66, ED_FacePageDlg, 0)
        SetFocus(GetDlgItem(w, 0x3f2));
        break;
    case WM_NOTIFY:
        if (((NMHDR *)lp)->code == TCN_SELCHANGE) {
            int n = SendMessageA(GetDlgItem(w, 0x52f), TCM_GETCURSEL, 0, 0);
            if (n != g_101fde34) {
                if (g_106abbfc)
                    DestroyWindow(g_106abbfc);
                switch (n) {
                case 0:
                    g_101fde34 = -1;
                    SHOW_PAGE(0x66, ED_FacePageDlg, 0)
                    break;
                case 1:
                    g_101fde34 = -1;
                    SHOW_PAGE(0x67, GAM_NameSetDlg, 1)
                    break;
                default:
                    g_101fde34 = -1;
                    break;
                }
            }
        }
        break;
    case WM_DRAWITEM:
        if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x40c) {
            GetClientRect(GetDlgItem(w, 0x40c), &r);
            HDC dc = GetDC(GetDlgItem(w, 0x40c));
            if (dc) {
                FillRect(dc, &r, (HBRUSH)GetStockObject(DKGRAY_BRUSH));
                ReleaseDC(GetDlgItem(w, 0x40c), dc);
            }
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            if (g_106abbfc)
                DestroyWindow(g_106abbfc);
            EndDialog(w, 1);
            break;
        case IDCANCEL:
            if (g_106abbfc)
                DestroyWindow(g_106abbfc);
            EndDialog(w, 0);
            break;
        case 7:
            s_set.RemoveCur();
            s_set.SetText(0);
            SetDlgItemTextA(w, 0x418, g_1021e8fc);
            switch (g_101fde34) {
            case 1:
                SendMessageA(g_106abbfc, 0x4de, 0, 0);
                break;
            }
            break;
        case 0x3f2:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                int n = SendDlgItemMessageA(w, 0x3f2, CB_GETCURSEL, 0, 0);
                if (n >= 0 && s_set.m_404 != n) {
                    s_set.m_404 = n;
                    SHOW_TEXT
                    switch (g_101fde34) {
                    case 1:
                        SendMessageA(g_106abbfc, 0x4de, 0, 0);
                        break;
                    }
                }
            }
            break;
        case 0x404:
            GetDlgItemTextA(w, 0x404, buf, 0x3ff);
            s_set.SetScale((float)atof(buf));
            break;
        case 0x418:
            GetDlgItemTextA(w, 0x418, buf, 0x3ff);
            if (strlen(buf))
                s_set.SetText(buf);
            break;
        }
        break;
    case WM_DESTROY:
        s_set.FreeAll();
        break;
    }
    return 0;
}
