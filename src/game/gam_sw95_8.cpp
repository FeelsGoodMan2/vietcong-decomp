// Dialog procedure of the custom game type editor.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_GAM_gtype {
    char *m_0;                      // name
    char *m_4;
    char *m_8;
    char *m_c;
    char *m_10;                     // script
    int m_14;
    int m_18;                       // first ending condition on
    float m_1c, m_20, m_24;
    int m_28;                       // second ending condition on
    float m_2c, m_30, m_34;
    int m_38;                       // third ending condition on
    float m_3c, m_40, m_44;
};

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
class c_GAM_drv98 {
public:
    V16(A) V4(B) V4(C) virtual void D0();
    virtual HINSTANCE GetInst();    // +0x64
};

int CALLBACK GAM_ScriptDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);  // 0x10098980

extern s_GAM_gtype *g_1022cb14;
extern char *g_106aa2c8;
extern char g_104f57a8[];
extern char *g_101fde0c[10];
extern char g_1021e8fc[];
extern HANDLE g_1077774c;
extern c_GAM_drv98 *g_1077748c;

#define SET_STR(id, field)                                                      \
    GetDlgItemTextA(h, id, g_104f57a8, 0x1ff);                                  \
    if (g_1022cb14->field) {                                                    \
        if (!strcmp(g_1022cb14->field, g_104f57a8))                             \
            break;                                                              \
        HeapFree(g_1077774c, 0, g_1022cb14->field);                             \
        g_1022cb14->field = 0;                                                  \
        g_1022cb14->field = 0;                                                  \
    }                                                                           \
    if (g_104f57a8[0]) {                                                        \
        g_1022cb14->field = (char *)HeapAlloc(g_1077774c, 0, strlen(g_104f57a8) + 1); \
        if (!g_1022cb14->field) {                                               \
            COM_message("ERROR: Out of memory.");                               \
            return 0;                                                           \
        }                                                                       \
        strcpy(g_1022cb14->field, g_104f57a8);                                  \
    }

// STUB: GAME 0x10098a80 switch block order and shared tails
int CALLBACK GAM_10098a80(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    int sel;
    int i;

    switch (msg) {
    case WM_COMMAND:
        switch ((int)(wp & 0xffff)) {
        case 2:
            EndDialog(h, 0);
            break;
        case 1:
            if (!g_1022cb14->m_0) {
                COM_message("ERROR: Expected game type name.");
                return 0;
            }
            if (!g_1022cb14->m_10) {
                COM_message("ERROR: Expected game type script.");
                return 0;
            }
            if (!g_1022cb14->m_18 && !g_1022cb14->m_28 && !g_1022cb14->m_38) {
                COM_message("ERROR: Expected game type ending condition.");
                return 0;
            }
            EndDialog(h, 1);
            break;
        case 0x3ec:
            SET_STR(0x3ec, m_0);
            break;
        case 0x41a:
            g_1022cb14->m_28 = g_1022cb14->m_28 == 0;
            EnableWindow(GetDlgItem(h, 0x46a), g_1022cb14->m_28);
            EnableWindow(GetDlgItem(h, 0x46b), g_1022cb14->m_28);
            EnableWindow(GetDlgItem(h, 0x46c), g_1022cb14->m_28);
            break;
        case 0x419:
            g_1022cb14->m_18 = g_1022cb14->m_18 == 0;
            EnableWindow(GetDlgItem(h, 0x467), g_1022cb14->m_18);
            EnableWindow(GetDlgItem(h, 0x468), g_1022cb14->m_18);
            EnableWindow(GetDlgItem(h, 0x469), g_1022cb14->m_18);
            break;
        case 0x41b:
            g_1022cb14->m_38 = g_1022cb14->m_38 == 0;
            EnableWindow(GetDlgItem(h, 0x46d), g_1022cb14->m_38);
            EnableWindow(GetDlgItem(h, 0x46e), g_1022cb14->m_38);
            EnableWindow(GetDlgItem(h, 0x46f), g_1022cb14->m_38);
            break;
        case 0x462:
            SET_STR(0x462, m_4);
            break;
        case 0x463:
            SET_STR(0x463, m_8);
            break;
        case 0x464:
            SET_STR(0x464, m_c);
            break;
        case 0x466:
            g_1022cb14->m_14 = GetDlgItemInt(h, 0x466, 0, 0);
            break;
        case 0x467:
            g_1022cb14->m_1c = (float)GetDlgItemInt(h, 0x467, 0, 0);
            break;
        case 0x53e:
            if (wp >> 16 != CBN_SELCHANGE)
                break;
            sel = SendDlgItemMessageA(h, 0x53e, CB_GETCURSEL, 0, 0);
            if (sel == -1)
                break;
            SendDlgItemMessageA(h, 0x53e, CB_GETLBTEXT, sel, (LPARAM)g_104f57a8);
            if (strcmp(g_104f57a8, g_101fde0c[0])) {
                strcpy(g_104f57a8, "ini\\multiplayer\\scripts\\");
                SendDlgItemMessageA(h, 0x53e, CB_GETLBTEXT, sel, (LPARAM)(g_104f57a8 + strlen(g_104f57a8)));
            } else {
                strcpy(g_104f57a8, g_106aa2c8);
                strcat(g_104f57a8, "\\scripts\\");
                if (!DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCE(0xd5), h, GAM_ScriptDlgProc,
                                     (LPARAM)g_104f57a8)) {
                    if (g_1022cb14->m_10) {
                        HeapFree(g_1077774c, 0, g_1022cb14->m_10);
                        g_1022cb14->m_10 = 0;
                        g_1022cb14->m_10 = 0;
                    }
                    SendDlgItemMessageA(h, 0x53e, CB_SETCURSEL, -1, 0);
                    SetDlgItemTextA(h, 0x470, g_1021e8fc);
                    break;
                }
            }
            if (g_1022cb14->m_10) {
                if (!strcmp(g_1022cb14->m_10, g_104f57a8))
                    break;
                HeapFree(g_1077774c, 0, g_1022cb14->m_10);
                g_1022cb14->m_10 = 0;
                g_1022cb14->m_10 = 0;
            }
            g_1022cb14->m_10 = (char *)HeapAlloc(g_1077774c, 0, strlen(g_104f57a8) + 1);
            if (!g_1022cb14->m_10) {
                COM_message("ERROR: Out of memory.");
                return 0;
            }
            strcpy(g_1022cb14->m_10, g_104f57a8);
            SetDlgItemTextA(h, 0x470, g_1022cb14->m_10);
            break;
        case 0x468:
            g_1022cb14->m_20 = (float)GetDlgItemInt(h, 0x468, 0, 0);
            break;
        case 0x469:
            g_1022cb14->m_24 = (float)GetDlgItemInt(h, 0x469, 0, 0);
            break;
        case 0x46a:
            g_1022cb14->m_2c = (float)GetDlgItemInt(h, 0x46a, 0, 0);
            break;
        case 0x46b:
            g_1022cb14->m_30 = (float)GetDlgItemInt(h, 0x46b, 0, 0);
            break;
        case 0x46c:
            g_1022cb14->m_34 = (float)GetDlgItemInt(h, 0x46c, 0, 0);
            break;
        case 0x46d:
            g_1022cb14->m_3c = (float)GetDlgItemInt(h, 0x46d, 0, 0);
            break;
        case 0x46e:
            g_1022cb14->m_40 = (float)GetDlgItemInt(h, 0x46e, 0, 0);
            break;
        case 0x46f:
            g_1022cb14->m_44 = (float)GetDlgItemInt(h, 0x46f, 0, 0);
            break;
        }
        break;

    case WM_INITDIALOG:
        g_1022cb14 = *(s_GAM_gtype **)lp;
        g_106aa2c8 = ((char **)lp)[1];
        if (g_1022cb14->m_0)
            SetWindowTextA(GetDlgItem(h, 0x3ec), g_1022cb14->m_0);
        if (g_1022cb14->m_4)
            SetDlgItemTextA(h, 0x462, g_1022cb14->m_4);
        if (g_1022cb14->m_8)
            SetDlgItemTextA(h, 0x463, g_1022cb14->m_8);
        if (g_1022cb14->m_c)
            SetDlgItemTextA(h, 0x464, g_1022cb14->m_c);
        for (i = 0; i < 10; i++)
            SendDlgItemMessageA(h, 0x53e, CB_ADDSTRING, 0, (LPARAM)g_101fde0c[i]);
        if (g_1022cb14->m_10) {
            SetDlgItemTextA(h, 0x470, g_1022cb14->m_10);
            for (i = 1; i < 10; i++) {
                if (strstr(g_1022cb14->m_10, g_101fde0c[i])) {
                    SendDlgItemMessageA(h, 0x53e, CB_SELECTSTRING, -1, (LPARAM)g_101fde0c[i]);
                    break;
                }
            }
            if (i == 10)
                SendDlgItemMessageA(h, 0x53e, CB_SELECTSTRING, -1, (LPARAM)g_101fde0c[0]);
        }
        SetDlgItemInt(h, 0x466, g_1022cb14->m_14, 0);
        CheckDlgButton(h, 0x419, g_1022cb14->m_18);
        SetDlgItemInt(h, 0x467, (int)g_1022cb14->m_1c, 0);
        SetDlgItemInt(h, 0x468, (int)g_1022cb14->m_20, 0);
        SetDlgItemInt(h, 0x469, (int)g_1022cb14->m_24, 0);
        if (!g_1022cb14->m_18) {
            EnableWindow(GetDlgItem(h, 0x467), 0);
            EnableWindow(GetDlgItem(h, 0x468), 0);
            EnableWindow(GetDlgItem(h, 0x469), 0);
        }
        CheckDlgButton(h, 0x41a, g_1022cb14->m_28);
        SetDlgItemInt(h, 0x46a, (int)g_1022cb14->m_2c, 0);
        SetDlgItemInt(h, 0x46b, (int)g_1022cb14->m_30, 0);
        SetDlgItemInt(h, 0x46c, (int)g_1022cb14->m_34, 0);
        if (!g_1022cb14->m_28) {
            EnableWindow(GetDlgItem(h, 0x46a), 0);
            EnableWindow(GetDlgItem(h, 0x46b), 0);
            EnableWindow(GetDlgItem(h, 0x46c), 0);
        }
        CheckDlgButton(h, 0x41b, g_1022cb14->m_38);
        SetDlgItemInt(h, 0x46d, (int)g_1022cb14->m_3c, 0);
        SetDlgItemInt(h, 0x46e, (int)g_1022cb14->m_40, 0);
        SetDlgItemInt(h, 0x46f, (int)g_1022cb14->m_44, 0);
        if (!g_1022cb14->m_38) {
            EnableWindow(GetDlgItem(h, 0x46d), 0);
            EnableWindow(GetDlgItem(h, 0x46e), 0);
            EnableWindow(GetDlgItem(h, 0x46f), 0);
        }
        SetFocus(GetDlgItem(h, 0x3ec));
        break;
    }
    return 0;
}
