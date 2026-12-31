// Swarm 78: editor log window dialog.
#include <windows.h>

__declspec(dllimport) char *LOG_F_GetLogText(int mode);

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();          // +0x60
};
extern c_GAM_drv7 *g_1077748c;

struct s_ED_textCur {
    char *m_0;
    char *m_4;
    int m_8;
    int m_c;

    void First()
    {
        if (m_0) {
            m_4 = m_0;
            m_8 = 0;
            m_c = 0;
            while (m_4[m_c] && m_4[m_c] != '\n')
                m_c++;
            m_c++;
        }
    }
};
extern s_ED_textCur g_10551ba8;
extern RECT g_106a1fdc;
extern int g_101fdad8;
extern int g_101fdadc;
extern unsigned int g_101fdae0;

int ED_FillLines(HWND w, int id, s_ED_textCur *t, int from, int to, unsigned int mask); // 0x10052550

inline void ED_SetWndRect(HWND w, RECT *r)
{
    if (w)
        SetWindowPos(w, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, 0);
}

static inline void ED_ScrollEnd(HWND w)
{
    SendDlgItemMessageA(w, 0x4dc, LB_SETCURSEL, SendDlgItemMessageA(w, 0x4dc, LB_GETCOUNT, 0, 0) - 1, 0);
}

static inline void ED_Refill(HWND w)
{
    SendDlgItemMessageA(w, 0x4dc, LB_RESETCONTENT, 0, 0);
    g_10551ba8.m_0 = LOG_F_GetLogText(0);
    g_10551ba8.First();
    ED_FillLines(w, 0x4dc, &g_10551ba8, 0, -1, g_101fdae0);
}

static __forceinline void ED_First(s_ED_textCur *t)
{
    if (t->m_0) {
        t->m_4 = t->m_0;
        t->m_8 = 0;
        t->m_c = 0;
        char c;
        while ((c = t->m_4[t->m_c]) != 0 && c != '\n')
            t->m_c++;
        t->m_c++;
    }
}

static __forceinline void ED_SetText(s_ED_textCur *t, char *text)
{
    t->m_0 = text;
    t->m_4 = text;
    t->m_8 = 0;
    t->m_c = 0;
    while (text[t->m_c]) {
        if (text[t->m_c] == '\n')
            break;
        t->m_c++;
    }
    t->m_c++;
}

static __forceinline void ED_Refill8(HWND w)
{
    SendDlgItemMessageA(w, 0x4dc, LB_RESETCONTENT, 0, 0);
    g_10551ba8.m_0 = LOG_F_GetLogText(0);
    ED_First(&g_10551ba8);
    ED_FillLines(w, 0x4dc, &g_10551ba8, 0, -1, g_101fdae0);
}

static __forceinline void ED_Init8(HWND w)
{
    SendDlgItemMessageA(w, 0x4dc, LB_RESETCONTENT, 0, 0);
    SendDlgItemMessageA(w, 0x4dc, LB_SETHORIZONTALEXTENT, 0x7d0, 0);
    char *text = LOG_F_GetLogText(0);
    if (text) {
        ED_SetText(&g_10551ba8, text);
        ED_FillLines(w, 0x4dc, &g_10551ba8, 0, -1, g_101fdae0);
        if (g_101fdad8 == 1) {
            CheckDlgButton(w, 0x419, 1);
            ED_ScrollEnd(w);
        } else {
            CheckDlgButton(w, 0x419, 0);
        }
        SetDlgItemInt(w, 0x41c, g_101fdadc, FALSE);
        if (g_101fdae0 == 1)
            CheckRadioButton(w, 0x41d, 0x420, 0x420);
        if (g_101fdae0 == 2)
            CheckRadioButton(w, 0x41d, 0x420, 0x41f);
        if (g_101fdae0 == 4)
            CheckRadioButton(w, 0x41d, 0x420, 0x41e);
        if (g_101fdae0 == 7)
            CheckRadioButton(w, 0x41d, 0x420, 0x41d);
    } else {
        g_10551ba8.m_0 = 0;
        EnableWindow(GetDlgItem(w, 0x4dc), FALSE);
        EnableWindow(GetDlgItem(w, 0x419), FALSE);
        EnableWindow(GetDlgItem(w, 0x41c), FALSE);
        EnableWindow(GetDlgItem(w, 0x420), FALSE);
        EnableWindow(GetDlgItem(w, 0x41f), FALSE);
        EnableWindow(GetDlgItem(w, 0x41e), FALSE);
        EnableWindow(GetDlgItem(w, 0x41d), FALSE);
    }
    SetFocus(GetDlgItem(w, 0x4dc));
}

// FUNCTION: GAME 0x10052650
BOOL CALLBACK ED_Dlg8(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_INITDIALOG:
        ED_SetWndRect(w, &g_106a1fdc);
        ED_Init8(w);
        break;
    case WM_DESTROY:
        KillTimer(w, 0x64);
        ED_First(&g_10551ba8);
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x419:
            switch (IsDlgButtonChecked(w, 0x419)) {
            case 0:
                g_101fdad8 = 0;
                break;
            case 1:
                g_101fdad8 = 1;
                ED_ScrollEnd(w);
                break;
            }
            break;
        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;
        case 0x41c:
            g_101fdadc = GetDlgItemInt(w, 0x41c, 0, FALSE);
            KillTimer(w, 0x64);
            SetTimer(w, 0x64, g_101fdadc, 0);
            break;
        case 0x420:
            g_101fdae0 = 1;
            ED_Refill8(w);
            break;
        case 0x41f:
            g_101fdae0 = 2;
            ED_Refill8(w);
            break;
        case 0x41e:
            g_101fdae0 = 4;
            ED_Refill8(w);
            break;
        case 0x41d:
            g_101fdae0 = 7;
            ED_Refill8(w);
            break;
        case 0x4dc:
            SendDlgItemMessageA(w, 0x4dc, LB_SETSEL, 1, 0);
            break;
        }
        break;
    case WM_TIMER: {
        char *t = LOG_F_GetLogText(1);
        if (t) {
            int last = g_10551ba8.m_8;
            ED_SetText(&g_10551ba8, t);
            last++;
            ED_FillLines(w, 0x4dc, &g_10551ba8, last, -1, g_101fdae0);
            if (g_101fdad8 == 1)
                ED_ScrollEnd(w);
        }
        break;
    }
    }
    return FALSE;
}
