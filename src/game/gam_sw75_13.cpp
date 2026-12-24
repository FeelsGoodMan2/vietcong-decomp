// debug dialog: list the players, show their state, jump the camera to one or take it over
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
};
class c_GAM_ply8;
class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
};
struct s_GAM_camState;
struct s_GAM_dbgLine { unsigned int m_0; char *m_4; char *m_8; };
struct s_GAM_textRes;

__declspec(dllimport) void COM_message(char *fmt, ...);
int GAM_DbgPlayers(s_GAM_dbgLine *out, unsigned int *num);      // 0x100d22e0
void GAM_DlgFillText(HWND h, int id, s_GAM_textRes *t);         // 0x100d2600

extern unsigned int g_102039a8;
extern s_GAM_dbgLine g_106ad8f0[];
extern char g_106adcf8[];
extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern c_GAM_player *g_1080d45c;
extern HANDLE g_1077774c;
extern s_GAM_camState g_10778120;
extern c_Vector3 g_10778178;
extern float g_10777648, g_107781bc;

inline void GAM_DbgFree()
{
    unsigned int n = g_102039a8;
    for (unsigned int i = 0; i < n; i++) {
        if (g_106ad8f0[i].m_4) {
            HeapFree(g_1077774c, 0, g_106ad8f0[i].m_4);
            g_106ad8f0[i].m_4 = 0;
        }
        if (g_106ad8f0[i].m_8) {
            HeapFree(g_1077774c, 0, g_106ad8f0[i].m_8);
            g_106ad8f0[i].m_8 = 0;
        }
    }
}

inline void GAM_DbgCamera(unsigned int sel)
{
    if (g_106ad8f0[sel].m_0 < g_1080c770) {
        g_10778178 = ((c_GAM_player *)g_1080c774[g_106ad8f0[sel].m_0])->Get_d0();
        g_10778178.z += 3.0f;
        g_107781bc = 0;
        g_10777648 = 1.0f;
        g_10778178.y -= 2.0f;
        ((c_GAM_cam *)&g_10778120)->SetMode(0);
    }
}

inline void GAM_DbgTake(unsigned int sel)
{
    if (g_106ad8f0[sel].m_0 < g_1080c770)
        g_1080d45c = (c_GAM_player *)g_1080c774[g_106ad8f0[sel].m_0];
}

inline unsigned int GAM_DbgCaret(HWND h)
{
    unsigned int n = g_102039a8;
    SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, SendDlgItemMessageA(h, 0x4dc, LB_GETCARETINDEX, 0, 0),
                        (LPARAM)g_106adcf8);
    unsigned int i;
    for (i = 0; i < n; i++)
        if (!strcmp(g_106adcf8, g_106ad8f0[i].m_4))
            break;
    return i;
}

// FUNCTION: GAME 0x100d26a0
BOOL CALLBACK GAM_DbgPlayerDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    static unsigned int s_sel = g_102039a8;

    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x40c:
            if (s_sel >= g_102039a8) {
                COM_message("ERROR: No player selected!");
                return FALSE;
            }
            EndDialog(h, 0);
            GAM_DbgCamera(s_sel);
            GAM_DbgFree();
            return FALSE;
        case IDCANCEL:
            EndDialog(h, 0);
            GAM_DbgFree();
            return FALSE;
        case 0x40e:
            if (s_sel >= g_102039a8) {
                COM_message("ERROR: No player selected!");
                return FALSE;
            }
            EndDialog(h, 0);
            GAM_DbgTake(s_sel);
            GAM_DbgFree();
            return FALSE;
        case IDOK:
        case 0x4f0:
            if (s_sel >= g_102039a8) {
                COM_message("ERROR: No player selected!");
                return FALSE;
            }
            EndDialog(h, 0);
            GAM_DbgCamera(s_sel);
            GAM_DbgTake(s_sel);
            GAM_DbgFree();
            return FALSE;
        case 0x4dc: {
            unsigned int i = GAM_DbgCaret(h);
            if (i != s_sel) {
                s_sel = i;
                if (i >= g_102039a8)
                    GAM_DlgFillText(h, 0x4f1, 0);
                else
                    GAM_DlgFillText(h, 0x4f1, (s_GAM_textRes *)&g_106ad8f0[i]);
            }
            return FALSE;
        }
        }
        break;
    case WM_INITDIALOG: {
        if (!GAM_DbgPlayers(g_106ad8f0, &g_102039a8)) {
            COM_message("ERROR: GAM_PLSINFO_Get() - FAILED!");
            EndDialog(h, 0);
            return FALSE;
        }
        if (!g_102039a8) {
            COM_message("TERMINATING: No players detected!");
            EndDialog(h, 0);
            return FALSE;
        }
        SendDlgItemMessageA(h, 0x4dc, LB_RESETCONTENT, 0, 0);
        SendDlgItemMessageA(h, 0x4f1, LB_SETHORIZONTALEXTENT, 0x3e8, 0);
        for (unsigned int k = 0; k < g_102039a8; k++)
            SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)g_106ad8f0[k].m_4);
        SendDlgItemMessageA(h, 0x4dc, LB_SETCURSEL, 0, 0);
        unsigned int i = GAM_DbgCaret(h);
        s_sel = i;
        if (i >= g_102039a8)
            GAM_DlgFillText(h, 0x4f1, 0);
        else
            GAM_DlgFillText(h, 0x4f1, (s_GAM_textRes *)&g_106ad8f0[i]);
        SetFocus(GetDlgItem(h, 0x4dc));
        break;
    }
    }
    return FALSE;
}
