// Swarm 69, part 4: editor float spinner subclass proc.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

double ED_atof(const char *s);                      // 0x101d669b
extern float g_1054bb0c, g_1022ce70, g_1022d6d0, g_102536dc;
extern int g_106abbdc, g_101fddf0;

// STUB: GAME 0x10075150 register choice and tail blocks, logic complete
LRESULT CALLBACK ED_SpinFloatProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[32];
    POINT pt;
    WNDPROC old = (WNDPROC)GetWindowLongA(h, GWL_USERDATA);
    if (!old) {
        if (msg == 0x4e && !wp) {
            GetDlgItemTextA(h, 0x48c, buf, 31);
            g_1054bb0c = (float)ED_atof(buf);
            g_1054bb0c -= (float)((int *)lp)[4];
            if (g_1054bb0c < 0.0f)
                g_1054bb0c = 0;
            SendDlgItemMessageA(h, 0x4fa, 0x467, 0, (int)g_1054bb0c & 0xffff);
            sprintf(buf, "%.3f", g_1054bb0c);
            SendDlgItemMessageA(h, 0x48c, WM_SETTEXT, 0, (LPARAM)buf);
            SendMessageA(h, 0x111, 0, 0);
            GetCursorPos(&pt);
            g_1022ce70 = (float)pt.y;
            g_1054bb0c = (float)ED_atof(buf);
        }
        return 0;
    }
    switch (msg) {
    case WM_INITDIALOG:
        SendDlgItemMessageA(h, 0x4fa, 0x465, 0, 0x27100000);
        SendDlgItemMessageA(h, 0x4fa, 0x467, 0, 1);
        return CallWindowProcA(old, h, msg, wp, lp);
    case WM_LBUTTONDOWN:
        SetCapture(h);
        g_106abbdc = 1;
        g_101fddf0 = 1;
        return CallWindowProcA(old, h, msg, wp, lp);
    case WM_MOUSEMOVE:
        if (g_106abbdc == 1) {
            if (g_101fddf0 == 1) {
                GetDlgItemTextA(GetParent(h), 0x48c, buf, 31);
                GetCursorPos(&pt);
                g_1022ce70 = (float)pt.y;
                g_1054bb0c = (float)ED_atof(buf);
                g_101fddf0 = 0;
            }
            GetCursorPos(&pt);
            g_102536dc = g_1022ce70;
            g_1022ce70 = (float)pt.y;
            if (g_1022ce70 < 10.0f) {
                g_1022d6d0 = g_102536dc - g_1022ce70;
                lp = GetSystemMetrics(SM_CYSCREEN) - 10;
                g_1022ce70 = (float)lp;
                g_102536dc = g_1022d6d0 + g_1022ce70;
                GetCursorPos(&pt);
                SetCursorPos(pt.x, (int)g_1022ce70);
            } else {
                lp = GetSystemMetrics(SM_CYSCREEN) - 10;
                if ((float)lp < g_1022ce70) {
                    g_1022d6d0 = g_102536dc - g_1022ce70;
                    g_1022ce70 = 10.0f;
                    g_102536dc = g_1022d6d0 + 10.0f;
                    GetCursorPos(&pt);
                    SetCursorPos(pt.x, (int)g_1022ce70);
                }
            }
            g_1022d6d0 = (g_102536dc - g_1022ce70) * 0.001f;
            g_1054bb0c = (g_1022d6d0 * g_1022d6d0 + 1.0f) * g_1022d6d0 + g_1054bb0c;
            if (g_1054bb0c < 0.0f)
                g_1054bb0c = 0;
            sprintf(buf, "%.3f", g_1054bb0c);
            SendMessageA(GetDlgItem(GetParent(h), 0x48c), WM_SETTEXT, 0, (LPARAM)buf);
            SendMessageA(GetParent(h), 0x111, 0, 0);
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        g_106abbdc = 0;
        return CallWindowProcA(old, h, msg, wp, lp);
    default:
        return CallWindowProcA(old, h, msg, wp, lp);
    }
}
