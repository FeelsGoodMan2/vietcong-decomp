// logs.dll: script debugger: search in the script list and the selector dialog.
#include <windows.h>
#include <string.h>
#include <ctype.h>

struct SDB_LIST {
    int M_1012b3a0(char *name); // 0x1012b3a0
    int M_1012b7a0(); // 0x1012b7a0
    int M_1012b7d0(char *out); // 0x1012b7d0
    int M_1012b810(); // 0x1012b810
};

extern SDB_LIST g_1106f940;
extern HWND g_102418e0;
extern HWND g_102418f8;
extern RECT g_102416ac;
extern char g_102411a8[];
extern char g_1024139c[];

BOOL CALLBACK LOG_1001ef60(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x1001ef60
void INP_ClearAllDevices();

// next item of the list box after (or before) the selected one that contains str; -999 if there is none
// FUNCTION: LOGS 0x10020060
int LOG_10020060(HWND list, char *str, int back, int matchCase, int wholeWord)
{
    char pattern[500];
    char item[1500];
    int i;
    for (i = 0; str[i]; i++) {
        if (i == 499)
            break;
        if (!matchCase)
            pattern[i] = toupper(str[i]);
        else
            pattern[i] = str[i];
    }
    pattern[i] = 0;
    int caret = SendMessageA(list, 0x19f, 0, 0);
    if (caret < 0)
        caret = 0;
    if (!back) {
        int start = caret + 1;
        int k = start;
        do {
            if (SendMessageA(list, LB_GETTEXT, k, (LPARAM)item) == -1) {
                k = 0;
                SendMessageA(list, LB_GETTEXT, k, (LPARAM)item);
            }
            if (!matchCase)
                for (int j = 0; item[j]; j++)
                    item[j] = toupper(item[j]);
            if (!wholeWord) {
                if (strstr(item, pattern))
                    return k;
            } else {
                char *p = strstr(item, pattern);
                if (p) {
                    if (p > item) {
                        if (!isalnum(p[-1]) && p[-1] != '_') {
                            p += strlen(pattern);
                            if (!isalnum(*p) && p[-1] != '_')
                                return k;
                        }
                    } else {
                        p += strlen(pattern);
                        if (!isalnum(*p) && p[-1] != '_')
                            return k;
                    }
                }
            }
            k++;
        } while (k != start);
    } else {
        int start = caret - 1;
        int k = start;
        do {
            if (k < 0)
                k = SendMessageA(list, LB_GETCOUNT, 0, 0) - 1;
            SendMessageA(list, LB_GETTEXT, k, (LPARAM)item);
            if (!matchCase)
                for (int j = 0; item[j]; j++)
                    item[j] = toupper(item[j]);
            if (!wholeWord) {
                if (strstr(item, pattern))
                    return k;
            } else {
                char *p = strstr(item, pattern);
                if (p) {
                    if (p > item) {
                        if (!isalnum(p[-1]) && p[-1] != '_') {
                            p += strlen(pattern);
                            if (!isalnum(*p) && *p != '_')
                                return k;
                        }
                    } else {
                        p += strlen(pattern);
                        if (!isalnum(*p) && *p != '_')
                            return k;
                    }
                }
            }
            k--;
        } while (k != start);
    }
    return -999;
}

// FUNCTION: LOGS 0x10020370
BOOL CALLBACK LOG_10020370(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_102418f8 = g_102418e0;
        g_102418e0 = h;
        MoveWindow(h, g_102416ac.left, g_102416ac.top, g_102416ac.right - g_102416ac.left, g_102416ac.bottom - g_102416ac.top, 1);
        SetWindowTextA(h, "Selector-{loaded scripts}");
        SendDlgItemMessageA(h, 0x407, LB_SETHORIZONTALEXTENT, 5000, 0);
        if (g_1106f940.M_1012b7a0()) {
            do {
                g_1106f940.M_1012b7d0(g_102411a8);
                SendDlgItemMessageA(h, 0x407, LB_ADDSTRING, 0, (LPARAM)g_102411a8);
            } while (g_1106f940.M_1012b810() == 1);
        }
        return 1;
    case WM_WINDOWPOSCHANGED: {
        RECT rc;
        GetWindowRect(h, &g_102416ac);
        GetClientRect(h, &rc);
        MoveWindow(GetDlgItem(h, 0x407), 0, 0, rc.right, rc.bottom, 1);
        return 0;
    }
    case WM_KEYDOWN:
        if (GetDlgCtrlID(GetFocus()) == 0x407) {
            switch (w) {
            case VK_F1:
                MessageBoxA(h, "SCRIPT SELECTOR HELP:\n  F1 - this help\n  ARROWS - window movement\n  ENTER - select script\n  ESC - run/exit\n",
                            "Debuger Help", 0);
                SetActiveWindow(h);
                return 0;
            case VK_RETURN: {
                int sel = SendDlgItemMessageA(h, 0x407, 0x19f, 0, 0);
                SendDlgItemMessageA(h, 0x407, LB_GETTEXT, sel, (LPARAM)g_1024139c);
                int r = g_1106f940.M_1012b3a0(g_1024139c);
                if (!r) {
                    DialogBoxParamA(GetModuleHandleA(0), (LPCSTR)0x65, h, LOG_1001ef60, 0);
                    SetActiveWindow(h);
                }
                return 0;
            }
            }
        }
        if (w == VK_ESCAPE) {
            g_102418e0 = g_102418f8;
            EndDialog(h, 1);
            INP_ClearAllDevices();
            return 1;
        }
        break;
    case WM_COMMAND:
        if (LOWORD(w) == 0x407) {
            switch (HIWORD(w)) {
            case 1: {
                int sel = SendDlgItemMessageA(h, 0x407, 0x19f, 0, 0);
                SendDlgItemMessageA(h, 0x407, LB_SETSEL, 0, sel);
                break;
            }
            }
        }
        break;
    }
    return 0;
}
