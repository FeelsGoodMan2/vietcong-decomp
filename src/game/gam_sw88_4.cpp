// Dedicated server window: edit control subclass and the dialog procedure.
#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

__declspec(dllimport) void CNS_Close(int a);
__declspec(dllimport) void CNS_Open(int a);
__declspec(dllimport) int CNS_GetHistoryline(int n, char *out, int max);
__declspec(dllimport) void CNS_AddCmdTxt(char *s);
__declspec(dllimport) int CNS_HistoryCmdCrsBack();
__declspec(dllimport) int CNS_HistoryCmdCrsNext();
__declspec(dllimport) void CNS_GetCmdCrsHistoryLine(char *out, int max);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

void GAM_LimitText(unsigned short *out, const char *sep, int brief); // 0x101259e0
void GAM_CNS_Process();                             // 0x10136840
void GAM_SrvDlgText(int line, unsigned short *text); // 0x1013fe70

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24();
    virtual HINSTANCE GetInstance();                // +0x64
};
extern c_GAM_drv7 *g_1077748c;
extern int g_1020da5c;
extern int g_1075cde0;
extern int g_10777db0;
extern int g_10779348;
extern int g_107965d0;
extern char g_1079690c[];
extern HWND g_10797dd0;
extern int g_1079ca70;
extern HICON g_1079ca74;
extern unsigned int g_1079e0e8;
extern int g_107bdcd8[0x994];
extern unsigned int g_107bddf0;
extern unsigned int g_107bf210;

// STUB: GAME 0x1013ff50 case block layout and default tail differ (emutest OK)
LRESULT CALLBACK GAM_1013ff50(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_KEYDOWN:
        switch (wp) {
        case VK_UP:
            SendMessageA(GetParent(hwnd), 0x402, 0, 0);
            return 0;
        case VK_DOWN:
            SendMessageA(GetParent(hwnd), 0x403, 0, 0);
            return 0;
        case VK_PRIOR:
            SendMessageA(GetParent(hwnd), 0x404, 0, 0);
            return 0;
        case VK_NEXT:
            SendMessageA(GetParent(hwnd), 0x405, 0, 0);
            return 0;
        case VK_RETURN:
            SendMessageA(GetParent(hwnd), 0x401, 0, 0);
            return 0;
        }
        break;
    case WM_CHAR:
        if (wp == VK_RETURN)
            return 0;
        break;
    }
    return CallWindowProcA((WNDPROC)GetWindowLongA(hwnd, GWL_USERDATA), hwnd, msg, wp, lp);
}

inline void GAM_Tray88(DWORD op, HWND hwnd, HICON icon, const unsigned short *tip)
{
    NOTIFYICONDATAW d;
    d.cbSize = sizeof(d);
    d.hWnd = hwnd;
    d.uID = 9999;
    d.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    d.uCallbackMessage = 0x464;
    d.hIcon = icon;
    if (tip) {
        if (wcslen(tip) > 0x3f)
            ((unsigned short *)tip)[0x3f] = 0;
        wcscpy(d.szTip, tip);
    } else {
        d.szTip[0] = 0;
        d.szTip[1] = 0;
    }
    Shell_NotifyIconW(op, &d);
}

inline void GAM_SrvRestore88(HWND hwnd)
{
    GAM_Tray88(NIM_DELETE, hwnd, 0, 0);
    ShowWindow(hwnd, SW_RESTORE);
    SetForegroundWindow(hwnd);
}

inline void GAM_SrvShowHistory88(HWND hwnd)
{
    CNS_GetCmdCrsHistoryLine(g_1079690c, 200);
    SetWindowTextA(GetDlgItem(hwnd, 0x41c), g_1079690c);
    SendMessageA(GetDlgItem(hwnd, 0x41c), WM_KEYDOWN, VK_END, 0);
}

// STUB: GAME 0x10140090 full logic, frame 0x708 vs 0x7a0 (local slots overlap differently)
BOOL CALLBACK GAM_10140090(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_SETFOCUS:
        SetFocus(GetDlgItem(hwnd, 0x41c));
        return TRUE;
    case WM_SIZE:
        if (wp == SIZE_MINIMIZED) {
            CNS_Close(1);
            GAM_Tray88(NIM_ADD, hwnd, 0, 0);
            if (!g_1079ca74)
                g_1079ca74 = LoadIconA(g_1077748c->GetInstance(), (LPCSTR)0xae);
            unsigned short names[256];
            GAM_LimitText(names, "  ", 1);
            unsigned int num = g_1079e0e8;
            if (num >= g_107bddf0)
                num = g_107bddf0;
            unsigned int max = g_107bf210;
            if (num < max)
                max = num;
            unsigned short tip[512];
            swprintf(tip, UNI_AnsiToUniBuf("%s\nPlayers: %d / %d", 0), WTXT_Get(g_1075cde0), max, num);
            HICON icon = g_1079ca74;
            GAM_Tray88(NIM_MODIFY, g_10797dd0, icon, tip);
            if (icon)
                DestroyIcon(icon);
            ShowWindow(hwnd, SW_HIDE);
        }
        break;
    case WM_DESTROY:
        SetWindowLongA(GetDlgItem(hwnd, 0x41c), GWL_WNDPROC,
                       GetWindowLongA(GetDlgItem(hwnd, 0x41c), GWL_USERDATA));
        KillTimer(hwnd, 0xd5);
        break;
    case WM_INITDIALOG: {
        SetWindowLongA(GetDlgItem(hwnd, 0x41c), GWL_USERDATA,
                       GetWindowLongA(GetDlgItem(hwnd, 0x41c), GWL_WNDPROC));
        SetWindowLongA(GetDlgItem(hwnd, 0x41c), GWL_WNDPROC, (LONG)GAM_1013ff50);
        g_10797dd0 = hwnd;
        GAM_SrvDlgText(0, UNI_AnsiToUniBuf("", 0));
        GAM_SrvDlgText(1, UNI_AnsiToUniBuf("Loading scene", 0));
        GAM_SrvDlgText(2, UNI_AnsiToUniBuf("", 0));
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETHORIZONTALEXTENT, 0x320, 0);
        char title[256];
        sprintf(title, "Vietcong v%d.%02d : %s : %d", (unsigned int)g_1020da5c / 100,
                (unsigned int)g_1020da5c % 100, (char *)g_107bdcd8, g_10777db0);
        SetWindowTextA(hwnd, title);
        CNS_Open(0);
        SendDlgItemMessageA(hwnd, 0x4dc, LB_RESETCONTENT, 0, 0);
        g_10779348 = 0;
        while (CNS_GetHistoryline(g_10779348, g_1079690c, 200) <= 0) {
            SendDlgItemMessageA(hwnd, 0x4dc, LB_ADDSTRING, 0, (LPARAM)g_1079690c);
            g_10779348++;
        }
        g_107965d0 = SendDlgItemMessageA(hwnd, 0x4dc, LB_GETCOUNT, 0, 0) - 1;
        SetTimer(hwnd, 0xd5, 100, 0);
        break;
    }
    case WM_TIMER: {
        int trimmed = 0;
        int n = SendDlgItemMessageA(hwnd, 0x4dc, LB_GETCOUNT, 0, 0) - 1;
        if (n > 0x62) {
            trimmed = 1;
            for (int k = n - 0x62; k; k--)
                SendDlgItemMessageA(hwnd, 0x4dc, LB_DELETESTRING, 0, 0);
        }
        while (CNS_GetHistoryline(g_10779348, g_1079690c, 200) < 0)
            g_10779348++;
        int added = 0;
        while (CNS_GetHistoryline(g_10779348, g_1079690c, 200) == 0) {
            SendDlgItemMessageA(hwnd, 0x4dc, LB_ADDSTRING, 0, (LPARAM)g_1079690c);
            g_10779348++;
            added = 1;
        }
        if (added || trimmed == 1) {
            g_107965d0 = SendDlgItemMessageA(hwnd, 0x4dc, LB_GETCOUNT, 0, 0) - 1;
            SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, 0, 0);
            SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, g_107965d0, 0);
        }
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
        case 0x4dd:
            CNS_Close(1);
            g_1079ca70 = 2;
            DestroyWindow(hwnd);
            g_10797dd0 = 0;
            break;
        case 0x4de:
            CNS_Close(1);
            g_1079ca70 = 3;
            DestroyWindow(hwnd);
            g_10797dd0 = 0;
            break;
        case 0x9df2:
            GAM_SrvRestore88(hwnd);
            CNS_Open(0);
            SendDlgItemMessageA(hwnd, 0x4dc, LB_RESETCONTENT, 0, 0);
            g_10779348 = 0;
            while (CNS_GetHistoryline(g_10779348, g_1079690c, 200) <= 0) {
                SendDlgItemMessageA(hwnd, 0x4dc, LB_ADDSTRING, 0, (LPARAM)g_1079690c);
                g_10779348++;
            }
            break;
        case 0x9df3:
            CNS_Close(1);
            GAM_Tray88(NIM_DELETE, hwnd, 0, 0);
            g_1079ca70 = 2;
            DestroyWindow(hwnd);
            g_10797dd0 = 0;
            break;
        }
        break;
    case 0x401:
        GetWindowTextA(GetDlgItem(hwnd, 0x41c), g_1079690c, 200);
        CNS_AddCmdTxt(g_1079690c);
        GAM_CNS_Process();
        SetWindowTextA(GetDlgItem(hwnd, 0x41c), "");
        break;
    case 0x402:
        if (CNS_HistoryCmdCrsBack())
            GAM_SrvShowHistory88(hwnd);
        break;
    case 0x403:
        if (CNS_HistoryCmdCrsNext())
            GAM_SrvShowHistory88(hwnd);
        else
            SetWindowTextA(GetDlgItem(hwnd, 0x41c), "");
        break;
    case 0x404:
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, 0, 0);
        g_107965d0 -= 10;
        if (g_107965d0 < 0)
            g_107965d0 = 0;
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, g_107965d0, 0);
        break;
    case 0x405: {
        int n = SendDlgItemMessageA(hwnd, 0x4dc, LB_GETCOUNT, 0, 0) - 1;
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, n, 0);
        g_107965d0 += 10;
        if (g_107965d0 > n)
            g_107965d0 = n;
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, g_107965d0, 0);
        break;
    }
    case 0x464:
        switch (lp) {
        case WM_LBUTTONUP:
            GAM_SrvRestore88(hwnd);
            break;
        case WM_RBUTTONUP: {
            HMENU menu = GetSubMenu(LoadMenuA(g_1077748c->GetInstance(), (LPCSTR)0xb5), 0);
            POINT pt;
            GetCursorPos(&pt);
            SetForegroundWindow(hwnd);
            TrackPopupMenu(menu, 0, pt.x, pt.y, 0, hwnd, 0);
            break;
        }
        }
        break;
    }
    return FALSE;
}
