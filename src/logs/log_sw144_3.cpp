// logs.dll: script debugger configuration (dev\compiler\dbg.cfg) and its list boxes and file selector.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct s_DBG_10241598 {
    char m_name[0x104];         // +0x00
    RECT m_rc[3];               // +0x104
    RECT m_rc4;                 // +0x134

    int M_1001dda0(); // 0x1001dda0
    int M_1001dea0(); // 0x1001dea0
};

struct SDB_LIST {
    int M_1012b850(); // 0x1012b850
    int M_1012b8c0(int i, char *out); // 0x1012b8c0
    int M_1012b980(char *out); // 0x1012b980
    int M_1012bc00(int line); // 0x1012bc00
    int M_1012dce0(int chk); // 0x1012dce0
    int M_1012dd30(int chk); // 0x1012dd30
    int M_1012dd80(int chk); // 0x1012dd80
    int M_1012ddd0(int chk); // 0x1012ddd0
    void M_1012df10(char *out); // 0x1012df10
    void M_1012df70(char *out); // 0x1012df70
};

extern s_DBG_10241598 g_10241598;
extern SDB_LIST g_1106f940;
extern char g_102411a8[];
extern char g_1024139c[];
extern HWND g_102418e0;
extern HWND g_102418ec;

void COM_TXT_ReleativeToDir(char *s, char *dir); // 0x101387c0
void INP_ClearAllDevices(); // 0x10137a20
void INP_Clear(int block); // 0x101378a0

inline void DBG_SetRect(RECT &rc, int l, int t, int r, int b)
{
    rc.left = l;
    rc.top = t;
    rc.right = r;
    rc.bottom = b;
}

inline void DBG_Reset()
{
    RECT def = { 0, 0, 0x280, 0x1e0 };
    g_10241598.m_rc[0] = def;
    g_10241598.m_rc[1] = def;
    g_10241598.m_rc[2] = def;
    DBG_SetRect(g_10241598.m_rc4, 0, 0, 0x172, 0x4b);
}

// FUNCTION: LOGS 0x1001e070
void LOG_1001e070()
{
    g_10241598.m_name[0] = 0;
    DBG_Reset();
}

// FUNCTION: LOGS 0x1001dfc0
void LOG_1001dfc0()
{
    strcpy(g_10241598.m_name, "dev\\compiler\\dbg.cfg");
    DBG_Reset();
    atexit(LOG_1001e070);
}

// FUNCTION: LOGS 0x1001dda0
int s_DBG_10241598::M_1001dda0()
{
    char path[260];
    GetCurrentDirectoryA(0x103 - strlen(m_name), path);
    if (m_name[0] != '\\')
        strcat(path, "\\");
    strcat(path, m_name);
    FILE *f = fopen(path, "rb");
    if (f) {
        fread(&m_rc[0], sizeof(RECT), 1, f);
        fread(&m_rc[1], sizeof(RECT), 1, f);
        fread(&m_rc[2], sizeof(RECT), 1, f);
        fread(&m_rc4, sizeof(RECT), 1, f);
        fclose(f);
    }
    return -1;
}

// FUNCTION: LOGS 0x1001dea0
int s_DBG_10241598::M_1001dea0()
{
    char path[260];
    GetCurrentDirectoryA(0x103 - strlen(m_name), path);
    if (m_name[0] != '\\')
        strcat(path, "\\");
    strcat(path, m_name);
    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(&m_rc[0], sizeof(RECT), 1, f);
        fwrite(&m_rc[1], sizeof(RECT), 1, f);
        fwrite(&m_rc[2], sizeof(RECT), 1, f);
        fwrite(&m_rc4, sizeof(RECT), 1, f);
        fclose(f);
        return 0;
    }
    return -1;
}

// FUNCTION: LOGS 0x1001e4e0
void LOG_1001e4e0(HWND h, int depth)
{
    int i;
    for (i = 0; i < depth * 2; i++)
        g_102411a8[i] = ' ';
    char *p = &g_102411a8[i];
    g_1106f940.M_1012df10(p);
    if (*p) {
        g_1106f940.M_1012df70(g_1024139c);
        if (g_1024139c[0]) {
            strcat(g_102411a8, "\t| ");
            strcat(g_102411a8, g_1024139c);
        }
        SendMessageA(h, LB_ADDSTRING, 0, (LPARAM)g_102411a8);
    }
    if (g_1106f940.M_1012dd30(0) == 1) {
        LOG_1001e4e0(h, depth + 1);
        g_1106f940.M_1012dce0(0);
    }
    if (g_1106f940.M_1012ddd0(0) == 1) {
        LOG_1001e4e0(h, depth);
        g_1106f940.M_1012dd80(0);
    }
}

// FUNCTION: LOGS 0x1001e610
void LOG_1001e610(HWND h)
{
    SendDlgItemMessageA(h, 0x3e9, LB_RESETCONTENT, 0, 0);
    g_1106f940.M_1012b980(g_1024139c);
    FILE *f = fopen(g_1024139c, "rb");
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = new char[size + 1];
    fread(buf, size, 1, f);
    fclose(f);
    int line, start;
    line = start = 0;
    int i;
    for (i = 0; i < size; i++) {
        if (buf[i] == '\r')
            buf[i] = 0;
        if (buf[i] == '\n') {
            buf[i] = 0;
            SendDlgItemMessageA(h, 0x3e9, LB_ADDSTRING, 0, (LPARAM)(buf + start));
            if (g_1106f940.M_1012bc00(line + 1) == 1)
                SendDlgItemMessageA(h, 0x3e9, LB_SETSEL, 1, line);
            start = i + 1;
            line++;
        }
    }
    buf[i] = 0;
    SendDlgItemMessageA(h, 0x3e9, LB_ADDSTRING, 0, (LPARAM)(buf + start));
    delete buf;
}

// FUNCTION: LOGS 0x1001e9b0
BOOL CALLBACK LOG_1001e9b0(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    RECT rc;
    switch (msg) {
    case WM_INITDIALOG: {
        g_102418ec = g_102418e0;
        g_102418e0 = h;
        MoveWindow(h, g_10241598.m_rc[2].left, g_10241598.m_rc[2].top,
            g_10241598.m_rc[2].right - g_10241598.m_rc[2].left,
            g_10241598.m_rc[2].bottom - g_10241598.m_rc[2].top, TRUE);
        SetWindowTextA(h, "Selector-{source files of selected scripts}");
        SendDlgItemMessageA(h, 0x407, LB_SETHORIZONTALEXTENT, 0x1388, 0);
        char dir[261];
        GetCurrentDirectoryA(0x104, dir);
        _strlwr(dir);
        for (int i = 0; i < g_1106f940.M_1012b850(); i++) {
            g_1106f940.M_1012b8c0(i, g_1024139c);
            COM_TXT_ReleativeToDir(g_1024139c, dir);
            SendDlgItemMessageA(h, 0x407, LB_ADDSTRING, 0, (LPARAM)g_1024139c);
        }
        return 1;
    }
    case WM_WINDOWPOSCHANGED: {
        GetWindowRect(h, &g_10241598.m_rc[2]);
        GetClientRect(h, &rc);
        MoveWindow(GetDlgItem(h, 0x407), 0, 0, rc.right, rc.bottom, TRUE);
        break;
    }
    case WM_KEYDOWN: {
        int id = GetDlgCtrlID(GetFocus());
        int key = w;
        if (id != VK_F1) {
            if (id == 0x407) {
                if (key == VK_RETURN) {
                    int sel = SendDlgItemMessageA(h, id, LB_GETCARETINDEX, 0, 0);
                    GetCurrentDirectoryA(0x104, g_1024139c);
                    _strlwr(g_1024139c);
                    char name[260];
                    SendDlgItemMessageA(h, 0x407, LB_GETTEXT, sel, (LPARAM)name);
                    strcat(g_1024139c, name);
                    g_102418e0 = g_102418ec;
                    EndDialog(h, 1);
                    return 1;
                }
            }
        } else {
            MessageBoxA(h, "SOUCE FILE SELECTOR HELP:\n  F1 - this help\n  ARROWS - window movement\n"
                "  ENTER - select file\n  ESC - back\n", "Debuger Help", 0);
            SetActiveWindow(h);
        }
        if (key == VK_ESCAPE) {
            g_1024139c[0] = 0;
            g_102418e0 = g_102418ec;
            EndDialog(h, 1);
            INP_ClearAllDevices();
            INP_Clear(1);
            return 1;
        }
        break;
    }
    case WM_COMMAND:
        if (LOWORD(w) == 0x407) {
            switch (HIWORD(w)) {
            case 1: {
                int sel = SendDlgItemMessageA(h, 0x407, LB_GETCARETINDEX, 0, 0);
                SendDlgItemMessageA(h, 0x407, LB_SETSEL, 0, sel);
            }
            }
        }
        break;
    }
    return 0;
}
