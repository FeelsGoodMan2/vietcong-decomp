// logs.dll: dialog of the lightmap generator settings.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_RenDev {
public:
#define V8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7();
    V8(a) V8(b) V8(c)
    virtual HWND GetWnd();      // +0x60
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04[8];
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    float m_2c;                 // +0x2c
    int _30[7];
    unsigned long m_flags;      // +0x4c
};

extern c_RenDev *g_1036f8a0;
extern float g_10372914;
extern s_LMG_app *g_10372924;

static __forceinline void GetFloat(HWND h, int id, char *text, float &out)
{
    GetDlgItemTextA(h, id, text, 0x800);
    out = (float)atof(text);
}

static __forceinline void SetFloat(HWND h, int id, float v, int w, int p)
{
    char fmt[0x40];
    char num[0x40];
    sprintf(fmt, "%%%d.%df", w, p);
    sprintf(num, fmt, v);
    int n = strlen(num) - 1;
    while (n && num[n] == '0')
        num[n--] = 0;
    if (num[n] == '.')
        num[n] = 0;
    SetDlgItemTextA(h, id, num);
}

// FUNCTION: LOGS 0x1007d800
BOOL CALLBACK LOG_1007d800(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    char text[0x800];
    switch (msg) {
    case WM_CLOSE:
        EndDialog(hwnd, 2);
        break;
    case WM_INITDIALOG: {
        RECT rc, parent;
        GetWindowRect(g_1036f8a0->GetWnd(), &parent);
        GetWindowRect(hwnd, &rc);
        SetWindowPos(hwnd, 0, ((parent.left + parent.right) >> 1) - ((rc.right - rc.left) >> 1),
                     ((parent.top + parent.bottom) >> 1) - ((rc.bottom - rc.top) >> 1), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
        SetFloat(hwnd, 0x41c, g_10372914, 5, 5);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
        SetFloat(hwnd, 0x462, g_10372924->m_24, 3, 6);
        SetFloat(hwnd, 0x463, g_10372924->m_28, 3, 6);
        SetFloat(hwnd, 0x464, g_10372924->m_2c, 3, 6);
        CheckDlgButton(hwnd, 0x41a, 0);
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            SendMessageA(hwnd, WM_CLOSE, 0, 0);
            break;
        case 1:
        case 0x40c:
            GetDlgItemTextA(hwnd, 0x41c, text, 0x800);
            if ((g_10372914 = (float)atof(text)) < 0.001f)
                g_10372914 = 0.001f;
            GetFloat(hwnd, 0x462, text, g_10372924->m_24);
            GetFloat(hwnd, 0x463, text, g_10372924->m_28);
            GetFloat(hwnd, 0x464, text, g_10372924->m_2c);
            if (g_10372924->m_2c < 5.0f)
                g_10372924->m_2c = 5.0f;
            if (IsDlgButtonChecked(hwnd, 0x423))
                g_10372924->m_flags |= 0x8000000;
            else
                g_10372924->m_flags &= ~0x8000000;
            if (IsDlgButtonChecked(hwnd, 0x419))
                g_10372924->m_flags |= 0x40000000;
            else
                g_10372924->m_flags &= ~0x40000000;
            if (IsDlgButtonChecked(hwnd, 0x41a))
                g_10372924->m_flags |= 0x80000000;
            else
                g_10372924->m_flags &= ~0x80000000;
            EndDialog(hwnd, LOWORD(wp));
            break;
        }
        break;
    }
    return 0;
}
