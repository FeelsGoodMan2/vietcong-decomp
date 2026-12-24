// Editor: sound area dialog.
#include <windows.h>
#include <string.h>

struct s_COM_sarea {
    unsigned int m_flags;
    char m_name[0x20];
    int m_24, m_28, m_2c;
    float m_30;
};
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long i);
__declspec(dllimport) void COM_message(char *fmt, ...);

extern unsigned int g_10253260;
extern unsigned int g_1054d9a4[];
extern int g_10551ba0;
void ED_SareaStore(HWND h);                         // 0x1008ada0
void ED_SareaShow(HWND h);                          // 0x1008af60

inline void ED_SareaFill(HWND wnd)
{
    HWND list = GetDlgItem(wnd, 0x48e);
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    int num = 0;
    unsigned int *map;
    unsigned int i;
    for (i = 0, map = g_1054d9a4; i < 0x40; i++) {
        if (COM_SAREA_Get(i)->m_name[0]) {
            SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)COM_SAREA_Get(i)->m_name);
            if (i == g_10253260)
                SendMessageA(list, LB_SETCURSEL, num, 0);
            *map = i;
            num++;
            map++;
        }
    }
}

// FUNCTION: GAME 0x1008b1b0
BOOL CALLBACK ED_SareaDlgProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 3: {
            unsigned int n;
            for (n = 1; n < 0x40; n++)
                if (!COM_SAREA_Get(n)->m_name[0])
                    break;
            if (n == 0x40) {
                COM_message("Sound areas limit reached");
                return 0;
            }
            s_COM_sarea *a = COM_SAREA_Get(n);
            strcpy(a->m_name, "area name");
            a->m_24 = 0;
            a->m_28 = 0;
            a->m_2c = 0;
            a->m_30 = 100.0f;
            g_10253260 = n;
            ED_SareaFill(wnd);
            ED_SareaShow(wnd);
            return 0;
        }
        case 4:
            if (COM_SAREA_Get(g_10253260)->m_name[0]) {
                COM_SAREA_Get(g_10253260)->m_name[0] = 0;
                ED_SareaFill(wnd);
                ED_SareaShow(wnd);
                return 0;
            }
            break;
        case 1:
            EndDialog(wnd, 1);
            return 0;
        case 2:
            EndDialog(wnd, 0);
            return 0;
        case 0x419: {
            s_COM_sarea *a = COM_SAREA_Get(g_10253260);
            if (a->m_name[0]) {
                if (a->m_flags & 1)
                    a->m_flags &= ~1;
                else
                    a->m_flags |= 1;
                return 0;
            }
            break;
        }
        case 0x48e: {
            HWND list = GetDlgItem(wnd, 0x48e);
            int r = SendMessageA(list, LB_GETCURSEL, 0, 0);
            if (r == -1) {
                g_10253260 = 0;
                ED_SareaShow(wnd);
                return 0;
            }
            g_10253260 = g_1054d9a4[r];
            ED_SareaShow(wnd);
            return 0;
        }
        case 0x48f:
        case 0x490:
        case 0x491:
        case 0x492:
        case 0x493:
            if (!g_10551ba0) {
                ED_SareaStore(wnd);
                return 0;
            }
            break;
        case 0x41a: {
            s_COM_sarea *a = COM_SAREA_Get(g_10253260);
            if (a->m_name[0]) {
                if (a->m_flags & 2)
                    a->m_flags &= ~2;
                else
                    a->m_flags |= 2;
                return 0;
            }
            break;
        }
        }
        break;
    case WM_INITDIALOG:
        ED_SareaFill(wnd);
        ED_SareaShow(wnd);
        break;
    }
    return 0;
}
