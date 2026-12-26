// logs.dll: script debugger, dialog procedure of the "find text" window.
#include <windows.h>

// what the search dialog edits
struct s_SdbFind {
    char *m_text;               // +0x00
    int m_matchCase;            // +0x04
    int m_wholeWord;            // +0x08
};

extern HWND g_102418e0;         // active debugger window
extern HWND g_102418f0;         // the one before the search dialog
extern s_SdbFind *g_10241590;

void INP_Clear(int block); // 0x101378a0
void INP_ClearAllDevices(); // 0x10137a20

#define ID_CASE 0x419
#define ID_WORD 0x41a
#define ID_TEXT 0x41c

// FUNCTION: LOGS 0x1001ed70
BOOL CALLBACK LOG_1001ed70(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_102418f0 = g_102418e0;
        g_102418e0 = h;
        g_10241590 = (s_SdbFind *)l;
        CheckDlgButton(h, ID_CASE, g_10241590->m_matchCase);
        CheckDlgButton(h, ID_WORD, g_10241590->m_wholeWord);
        SendDlgItemMessageA(h, ID_TEXT, WM_SETTEXT, (WPARAM)g_10241590->m_text, (LPARAM)g_10241590->m_text);
        SetFocus(GetDlgItem(h, ID_TEXT));
        return 1;
    case WM_COMMAND:
        switch (LOWORD(w)) {
        case IDOK:
            GetWindowTextA(GetDlgItem(h, ID_TEXT), g_10241590->m_text, 500);
            if (!g_10241590->m_text[0]) {
                MessageBoxA(h, "ERROR: Cannot search for empty text.", "Debuger error", 0);
                break;
            }
            g_102418e0 = g_102418f0;
            EndDialog(h, 1);
            return 1;
        case IDCANCEL:
            g_102418e0 = g_102418f0;
            EndDialog(h, 0);
            return 1;
        case ID_CASE:
            g_10241590->m_matchCase = !g_10241590->m_matchCase;
            break;
        case ID_WORD:
            g_10241590->m_wholeWord = !g_10241590->m_wholeWord;
            break;
        }
        break;
    case WM_KEYDOWN:
        if (GetDlgCtrlID(GetFocus()) == ID_TEXT && w == VK_F1) {
            MessageBoxA(h, "FIND TEXT HELP:\n  F1 - this help\n  ESC - cancel\n  Type the text to the editbox to search for\n  and push button 'Find'.", "Debuger Help", 0);
            SetActiveWindow(h);
        } else if (w == VK_ESCAPE) {
            g_102418e0 = g_102418f0;
            EndDialog(h, 0);
            INP_ClearAllDevices();
            INP_Clear(1);
            return 1;
        }
        break;
    }
    return 0;
}
