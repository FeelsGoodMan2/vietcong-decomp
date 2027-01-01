// logs.dll: light map generator, face uv snapping and the progress window.
#include <windows.h>

class c_Vector2 {
public:
    float x, y;
};

struct s_LM_face {
    int _00[56];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[11];
    c_Vector2 m_uv[3];          // +0x11c
};

inline float RoundF(float f)
{
    return (float)(int)(f > 0.0f ? f + 0.5f : f - 0.5f);
}

// STUB: LOGS 0x1006ecb0 x87 handling of the copied uv
void LOG_1006ecb0(s_LM_face *f, s_LM_face **arr, unsigned int n)
{
    f->m_uv[0].x = RoundF(f->m_uv[0].x);
    f->m_uv[0].y = RoundF(f->m_uv[0].y);
    f->m_uv[1].x = RoundF(f->m_uv[1].x);
    f->m_uv[1].y = RoundF(f->m_uv[1].y);
    f->m_uv[2].x = RoundF(f->m_uv[2].x);
    f->m_uv[2].y = RoundF(f->m_uv[2].y);
    for (unsigned int i = 0; i < n; i++) {
        if (arr[i] == f)
            continue;
        c_Vector2 v;
        for (unsigned int a = 0; a < 3; a++) {
            for (unsigned int b = 0; b < 3; b++) {
                if (arr[i]->m_group == -1 || arr[i]->m_id[b] != f->m_id[a])
                    continue;
                switch (a) {
                case 0: v = f->m_uv[0]; break;
                case 1: v = f->m_uv[1]; break;
                case 2: v = f->m_uv[2]; break;
                }
                switch (b) {
                case 0: arr[i]->m_uv[0] = v; break;
                case 1: arr[i]->m_uv[1] = v; break;
                case 2: arr[i]->m_uv[2] = v; break;
                }
            }
        }
    }
}

struct s_LMG_app {
    HWND m_wnd;                 // +0x00
    int _04[18];
    unsigned long m_flags;      // +0x4c
    int _50[15];
    int m_8c;                   // +0x8c
    int m_barWidth;             // +0x90
};

extern s_LMG_app *g_10372924;

BOOL CALLBACK LOG_1006f160(HWND dlg, UINT msg, WPARAM wp, LPARAM lp); // 0x1006f160

#define KILL(id) DestroyWindow(GetDlgItem(dlg, id))

// FUNCTION: LOGS 0x1006f270
void LOG_1006f270()
{
    if (g_10372924->m_flags & 2)
        return;
    g_10372924->m_flags |= 0x80;
    HWND dlg = CreateDialogParam(GetModuleHandle(0), MAKEINTRESOURCE(0xa0), g_10372924->m_wnd, LOG_1006f160, 0);
    KILL(0x41c);
    KILL(0x40c);
    KILL(0x4de);
    KILL(0x4df);
    KILL(0x4e0);
    KILL(0x4e1);
    KILL(0x462);
    KILL(0x463);
    KILL(0x464);
    KILL(0x4e4);
    if (!g_10372924->m_8c)
        KILL(0x419);
    KILL(0x41a);
    RECT r1, r2, r3;
    GetWindowRect(GetDlgItem(dlg, 1), &r1);
    GetWindowRect(GetDlgItem(dlg, 2), &r2);
    unsigned int w = r2.right - r2.left + 4;
    int h = (r2.bottom - r2.top) + (r1.bottom - r1.top) + 6;
    if (g_10372924->m_8c) {
        GetWindowRect(GetDlgItem(dlg, 0x419), &r3);
        h += r3.bottom - r3.top + 2;
        w = g_10372924->m_barWidth + 4;
        SetWindowPos(GetDlgItem(dlg, 0x419), 0, 2, (r2.bottom - r2.top) + (r1.bottom - r1.top) + 6, g_10372924->m_barWidth, r3.bottom - r3.top, SWP_NOZORDER);
        SetWindowText(GetDlgItem(dlg, 0x419), "Draw progress on screen");
    }
    int x = (w >> 1) - ((r2.right - r2.left) >> 1);
    {
        RECT cr, wr;
        GetWindowRect(dlg, &wr);
        GetClientRect(dlg, &cr);
        SetWindowPos(dlg, 0, 0, 0, (wr.right - wr.left) - (cr.right - cr.left) + w, (wr.bottom - wr.top) - (cr.bottom - cr.top) + h, SWP_NOMOVE | SWP_NOZORDER);
    }
    SetWindowPos(GetDlgItem(dlg, 1), 0, x, 2, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    SetWindowPos(GetDlgItem(dlg, 2), 0, x, r1.bottom - r1.top + 4, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    SetWindowText(GetDlgItem(dlg, 1), "STOP");
    SetWindowText(GetDlgItem(dlg, 2), "CONTINUE");
    ShowWindow(dlg, SW_SHOW);
    if (!dlg) {
        g_10372924->m_flags |= 2;
    } else {
        do {
            MSG msg;
            while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
            MsgWaitForMultipleObjects(0, 0, TRUE, 0, QS_ALLINPUT);
        } while (g_10372924->m_flags & 0x80);
        DestroyWindow(dlg);
    }
    g_10372924->m_flags &= ~0x80;
}
