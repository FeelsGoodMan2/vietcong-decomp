// logs.dll: script debugger, dialog procedure of the main window.
#include <windows.h>
#include <string.h>

struct SDB_LIST {
    int M_1012b980(char *out); // 0x1012b980
    int M_1012ba80(char *name); // 0x1012ba80
    int M_1012bbb0(); // 0x1012bbb0
    int M_1012bc00(int line); // 0x1012bc00
    int M_1012bc60(int line); // 0x1012bc60
    int M_1012bd50(); // 0x1012bd50
    int M_1012bd90(); // 0x1012bd90
    int InsertBreakPoint(int line); // 0x1012be30
    int RemoveBreakPoint(int line); // 0x1012bff0
    int RemoveAllBreakPoints(); // 0x1012c100
    int M_1012c720(); // 0x1012c720
    int M_1012c900(); // 0x1012c900
    int M_1012cb50(); // 0x1012cb50
    int M_1012cdb0(int line); // 0x1012cdb0
    int M_1012d250(char *name); // 0x1012d250
    int M_1012d310(); // 0x1012d310
    int M_1012d520(); // 0x1012d520
    int M_1012d690(); // 0x1012d690
    int M_1012db50(); // 0x1012db50
    int M_1012dce0(int chk); // 0x1012dce0
    int M_1012dd80(int chk); // 0x1012dd80
    int M_1012de20(int chk); // 0x1012de20
    int M_1012e410(char *val); // 0x1012e410
};

// what the search dialog edits
struct s_SdbFind {
    char *m_text;               // +0x00
    int m_matchCase;            // +0x04
    int m_wholeWord;            // +0x08
};

extern SDB_LIST g_1106f940;
extern HWND g_102418e0;
extern HWND g_102418f4;
extern RECT g_1024169c;
extern s_SdbFind g_101742d0;
extern char g_101740d8[];
extern char g_102411a0[];
extern char g_102411a8[];
extern char g_1024139c[];
extern char g_102417dc[];

BOOL CALLBACK LOG_1001e170(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1001e170
int LOG_1001e3f0(int n); // 0x1001e3f0
void LOG_1001e4e0(HWND list, int a); // 0x1001e4e0
void LOG_1001e610(HWND wnd); // 0x1001e610
void LOG_1001e760(HWND wnd); // 0x1001e760
void LOG_1001e8e0(char *s); // 0x1001e8e0
BOOL CALLBACK LOG_1001e9b0(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x1001e9b0
BOOL CALLBACK LOG_1001ed70(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x1001ed70
int LOG_10020060(HWND list, char *str, int back, int matchCase, int wholeWord); // 0x10020060
void INP_Clear(int block); // 0x101378a0
void INP_ClearAllDevices(); // 0x10137a20

#define ID_SRC 0x3e9
#define ID_VAR 0x3ea

// builds the list of variables again
static __forceinline void RefreshVars(HWND h, int line)
{
    HWND list = GetDlgItem(h, ID_VAR);
    while (g_1106f940.M_1012dce0(0) == 1)
        ;
    while (g_1106f940.M_1012dd80(0) == 1)
        ;
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    LOG_1001e4e0(list, 0);
    LOG_1001e3f0(line);
    SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)g_102411a0);
}

// FUNCTION: LOGS 0x1001ef60
BOOL CALLBACK LOG_1001ef60(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_INITDIALOG: {
        g_102418f4 = g_102418e0;
        g_102418e0 = h;
        MoveWindow(h, g_1024169c.left, g_1024169c.top, g_1024169c.right - g_1024169c.left, g_1024169c.bottom - g_1024169c.top, 1);
        SendDlgItemMessageA(h, ID_SRC, LB_SETHORIZONTALEXTENT, 5000, 0);
        SendDlgItemMessageA(h, ID_VAR, LB_SETHORIZONTALEXTENT, 1000, 0);
        int tabVar = 0x74;
        SendDlgItemMessageA(h, ID_VAR, LB_SETTABSTOPS, 1, (LPARAM)&tabVar);
        LOG_1001e610(h);
        if (g_1106f940.M_1012bd90() == 1)
            SendDlgItemMessageA(h, ID_SRC, LB_SETSEL, 1, g_1106f940.M_1012c720() - 1);
        if (g_1106f940.M_1012c720() < 0) {
            g_1106f940.M_1012c900();
            int line = g_1106f940.M_1012c720() - 1;
            SendDlgItemMessageA(h, ID_SRC, LB_SETCARETINDEX, line, line);
        }
        if (g_1106f940.M_1012bd50())
            g_1106f940.M_1012d520();
        RefreshVars(h, 0);
        SendDlgItemMessageA(h, ID_VAR, LB_SETCARETINDEX, 0, 0);
        int tabSrc = 0xf;
        SendDlgItemMessageA(h, ID_SRC, LB_SETTABSTOPS, 1, (LPARAM)&tabSrc);
        LOG_1001e760(h);
        return 1;
    }
    case WM_WINDOWPOSCHANGED: {
        RECT rc;
        GetWindowRect(h, &g_1024169c);
        GetClientRect(h, &rc);
        MoveWindow(GetDlgItem(h, ID_SRC), 0, 0, rc.right * 2 / 3, rc.bottom, 1);
        MoveWindow(GetDlgItem(h, ID_VAR), rc.right * 2 / 3, 0, rc.right - rc.right * 2 / 3, rc.bottom, 1);
        return 0;
    }
    case WM_KEYDOWN:
        switch (GetDlgCtrlID(GetFocus())) {
        case ID_VAR:
            SetActiveWindow(GetDlgItem(h, ID_VAR));
            switch (w) {
            case VK_RETURN: {
                int sel = SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0);
                SendDlgItemMessageA(h, ID_VAR, LB_GETTEXT, sel, (LPARAM)g_102411a8);
                int i;
                for (i = 0; g_102411a8[i]; i++) {
                    g_102417dc[i] = g_102411a8[i];
                    if (g_102411a8[i] == '|') {
                        while (g_102417dc[i] == ' ' || g_102417dc[i] == '\t' || g_102417dc[i] == '|')
                            i--;
                        g_102417dc[i + 1] = 0;
                        strcpy(g_102411a8, g_102417dc);
                        goto done;
                    }
                }
                g_102411a8[0] = 0;
done:
                if (LOG_1001e3f0(sel) >= sel && g_1106f940.M_1012de20(0))
                    break;
                if (DialogBoxParamA(GetModuleHandleA(0), (char *)0x6a, h, LOG_1001e170, (LPARAM)g_102411a8) != 1)
                    break;
                int last = SendDlgItemMessageA(h, ID_VAR, LB_GETCOUNT, 0, 0) - 1;
                if (g_102411a8[0]) {
                    while (g_1106f940.M_1012dce0(0))
                        ;
                    g_1106f940.M_1012d250(g_102411a8);
                    if (sel < last && g_1106f940.M_1012dd80(0) == 1)
                        g_1106f940.M_1012d310();
                    RefreshVars(h, sel);
                } else if (sel < last) {
                    g_1106f940.M_1012d310();
                    RefreshVars(h, sel);
                }
                SendDlgItemMessageA(h, ID_VAR, LB_SETCARETINDEX, sel, sel);
                break;
            }
            case VK_DELETE: {
                int sel = SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0);
                if (g_1106f940.M_1012db50() > 0) {
                    RefreshVars(h, sel);
                    SendDlgItemMessageA(h, ID_VAR, LB_SETCARETINDEX, sel, sel);
                } else
                    LOG_1001e3f0(sel);
                break;
            }
            case VK_INSERT: {
                int sel = SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0);
                if (g_1106f940.M_1012d690() > 0) {
                    RefreshVars(h, sel);
                    SendDlgItemMessageA(h, ID_VAR, LB_SETCARETINDEX, sel, sel);
                } else
                    LOG_1001e3f0(sel);
                break;
            }
            case VK_F4:
                if (g_1106f940.M_1012bd50() == 1) {
                    int sel = SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0);
                    SendDlgItemMessageA(h, ID_VAR, LB_GETTEXT, sel, (LPARAM)g_1024139c);
                    LOG_1001e8e0(g_1024139c);
                    if (LOG_1001e3f0(sel) == sel
                        && DialogBoxParamA(GetModuleHandleA(0), (char *)0x6a, h, LOG_1001e170, (LPARAM)g_1024139c) == 1) {
                        SetActiveWindow(h);
                        if (g_1024139c[0]) {
                            g_1106f940.M_1012e410(g_1024139c);
                            RefreshVars(h, sel);
                            SendDlgItemMessageA(h, ID_VAR, LB_SETCARETINDEX, sel, sel);
                        }
                    }
                }
                break;
            case VK_F1:
                MessageBoxA(h, "VARIABLES HELP:\n  F1 - this help\n  ENTER - write variable name dialog\n"
                               "  INSERT - show subitems, if any\n  DELETE - hide subitems, if shown\n"
                               "  ARROWS - window movement\n  F4 - change value dialog\n  ESC - run/exit\n", "Debuger Help", 0);
                SetActiveWindow(h);
                break;
            }
            break;
        case ID_SRC:
            SetActiveWindow(GetDlgItem(h, ID_SRC));
            switch (w) {
            case VK_RETURN:
                DialogBoxParamA(GetModuleHandleA(0), (char *)0x6c, h, LOG_1001e9b0, 0);
                SetActiveWindow(h);
                if (g_1024139c[0]) {
                    g_1106f940.M_1012ba80(g_1024139c);
                    LOG_1001e610(h);
                    LOG_1001e760(h);
                }
                break;
            case VK_F9:
                if (g_1106f940.M_1012bd50() == 1) {
                    g_1106f940.M_1012cdb0(SendDlgItemMessageA(h, ID_SRC, LB_GETCARETINDEX, 0, 0) + 1);
                    int line = g_1106f940.M_1012c720();
                    RefreshVars(h, line);
                    LOG_1001e760(h);
                    line = g_1106f940.M_1012c720() - 1;
                    SendDlgItemMessageA(h, ID_SRC, LB_SETCARETINDEX, line, line);
                }
                break;
            case VK_F10:
                if (g_1106f940.M_1012bd50() == 1) {
                    char before[260];
                    char after[260];
                    g_1106f940.M_1012b980(before);
                    if (g_1106f940.M_1012cb50() == -5) {
                        MessageBoxA(h, "Script is executed!", "Debuger Help", 0);
                        SetActiveWindow(h);
                    }
                    g_1106f940.M_1012b980(after);
                    if (strcmp(before, after))
                        LOG_1001e610(h);
                    int line = g_1106f940.M_1012c720();
                    RefreshVars(h, line);
                    LOG_1001e760(h);
                    line = g_1106f940.M_1012c720() - 1;
                    SendDlgItemMessageA(h, ID_SRC, LB_SETCARETINDEX, line, line);
                }
                break;
            case VK_F11:
                if (g_1106f940.M_1012bd50() == 1) {
                    char after[260];
                    char before[260];
                    g_1106f940.M_1012b980(before);
                    if (g_1106f940.M_1012c900() == -5) {
                        MessageBoxA(h, "Script is executed!", "Debuger Help", 0);
                        SetActiveWindow(h);
                    }
                    g_1106f940.M_1012b980(after);
                    if (strcmp(before, after))
                        LOG_1001e610(h);
                    int line = g_1106f940.M_1012c720();
                    RefreshVars(h, line);
                    LOG_1001e760(h);
                    line = g_1106f940.M_1012c720() - 1;
                    SendDlgItemMessageA(h, ID_SRC, LB_SETCARETINDEX, line, line);
                }
                break;
            case VK_F3:
                if ((GetKeyState(VK_CONTROL) & 0x4000)
                    && !DialogBoxParamA(GetModuleHandleA(0), (char *)0xd2, h, LOG_1001ed70, (LPARAM)&g_101742d0))
                    break;
                for (;;) {
                    int r;
                    if (GetKeyState(VK_SHIFT) & 0x4000)
                        r = LOG_10020060(GetDlgItem(h, ID_SRC), g_101740d8, 1, g_101742d0.m_matchCase, g_101742d0.m_wholeWord);
                    else
                        r = LOG_10020060(GetDlgItem(h, ID_SRC), g_101740d8, 0, g_101742d0.m_matchCase, g_101742d0.m_wholeWord);
                    if (r == -999) {
                        MessageBoxA(h, "Not found.", "Search result", 0);
                        break;
                    }
                    if (r == -1) {
                        MessageBoxA(h, "Passed end of file.", "Search information", 0);
                        continue;
                    }
                    if (r >= 0)
                        SendDlgItemMessageA(h, ID_SRC, LB_SETCARETINDEX, r, 0);
                    break;
                }
                break;
            case VK_F2: {
                g_1106f940.RemoveAllBreakPoints();
                for (int i = 0; i < SendDlgItemMessageA(h, ID_SRC, LB_GETCOUNT, 0, 0); i++)
                    SendDlgItemMessageA(h, ID_SRC, LB_SETSEL, 0, i);
                break;
            }
            case VK_F1:
                MessageBoxA(h, "SOURCE CODE HELP:\n  F1 - this help\n  ARROWS - window movement\n  ENTER - select file\n"
                               "  SPACE - insert/remove breakpoint\n  F2 - remove all breakpoints\n  F9 - jump\n"
                               "  F10 - big step\n  F11 - step\n  Ctrl+F3 - set string to search for\n"
                               "  F3 - find next occurence of string to search for\n"
                               "  Shift+F3 - find previous occurence of string to search for\n  ESC - run/exit\n", "Debuger Help", 0);
                SetActiveWindow(h);
                break;
            }
            break;
        }
        if (w == VK_ESCAPE) {
            g_102418e0 = g_102418f4;
            EndDialog(h, 1);
            INP_ClearAllDevices();
            INP_Clear(1);
            return 1;
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(w)) {
        case ID_VAR:
            switch (HIWORD(w)) {
            case LBN_SELCHANGE:
                if (SendDlgItemMessageA(h, ID_VAR, LB_GETSELCOUNT, 0, 0) > 0)
                    SendDlgItemMessageA(h, ID_VAR, LB_SETSEL, 0, SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0));
                else
                    LOG_1001e3f0(SendDlgItemMessageA(h, ID_VAR, LB_GETCARETINDEX, 0, 0));
                return 0;
            }
            break;
        case ID_SRC:
            switch (HIWORD(w)) {
            case LBN_SELCHANGE: {
                LOG_1001e760(h);
                int n = SendDlgItemMessageA(h, ID_SRC, LB_GETSELCOUNT, 0, 0);
                if (n != g_1106f940.M_1012bbb0()) {
                    int i = SendDlgItemMessageA(h, ID_SRC, LB_GETCARETINDEX, 0, 0);
                    if (g_1106f940.M_1012bc60(i + 1) == 1) {
                        if (g_1106f940.M_1012bc00(i + 1) == 1)
                            g_1106f940.RemoveBreakPoint(i + 1);
                        else
                            g_1106f940.InsertBreakPoint(i + 1);
                        return 0;
                    }
                    SendDlgItemMessageA(h, ID_SRC, LB_SETSEL, 0, i);
                }
                break;
            }
            }
            break;
        }
        break;
    }
    return 0;
}
