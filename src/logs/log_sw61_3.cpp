// logs.dll: the debugger's variable name dialog.
#include <windows.h>

extern RECT g_102416cc;
extern HWND g_102418e0;
extern char *g_102418e4;
extern HWND g_102418e8;

void INP_ClearAllDevices();
void INP_Clear(int block);


// FUNCTION: LOGS 0x1001e170
BOOL CALLBACK LOG_1001e170(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_102418e8 = g_102418e0;
        g_102418e0 = hwnd;
        MoveWindow(hwnd, g_102416cc.left, g_102416cc.top, g_102416cc.right - g_102416cc.left,
                   g_102416cc.bottom - g_102416cc.top, TRUE);
        g_102418e4 = (char *)lp;
        SendDlgItemMessageA(hwnd, 0x3ec, WM_SETTEXT, lp, lp);
        SetFocus(GetDlgItem(hwnd, 0x3ec));
        return TRUE;
    case WM_WINDOWPOSCHANGED:
        GetWindowRect(hwnd, &g_102416cc);
        break;
    case WM_KEYDOWN:
        if (GetDlgCtrlID(GetFocus()) == 0x3ec && wp == VK_F1) {
            MessageBoxA(hwnd, "VARIABLE NAME HELP:\n  F1 - this help\n  ENTER - insert/remove/change variable\n  ESC - cancel\n",
                        "Debuger Help", 0);
            SetActiveWindow(hwnd);
            return FALSE;
        }
        if (wp == VK_ESCAPE) {
            g_102418e0 = g_102418e8;
            EndDialog(hwnd, 0);
            INP_ClearAllDevices();
            INP_Clear(1);
            return TRUE;
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            GetWindowTextA(GetDlgItem(hwnd, 0x3ec), g_102418e4, 0x1f4);
            g_102418e0 = g_102418e8;
            EndDialog(hwnd, 1);
            return TRUE;
        case IDCANCEL:
            g_102418e0 = g_102418e8;
            EndDialog(hwnd, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}
