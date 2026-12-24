#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <io.h>

__declspec(dllimport) void COM_DrawImageHDC(HDC dc, char *name, int x, int y);

class c_GAM_drv66 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60();
    virtual HINSTANCE GetInstance();    // +0x64
};

extern c_GAM_drv66 *g_1077748c;
extern char *g_1054bb1c;

BOOL CALLBACK GAM_SceneWiz2Proc66(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);   // 0x10064420

// FUNCTION: GAME 0x10064850
BOOL CALLBACK GAM_SceneWiz1Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            EndDialog(hwnd, 0);
            break;
        case 1:
            GetWindowTextA(GetDlgItem(hwnd, 0x540), g_1054bb1c + 0x200, 0x63);
            if (!g_1054bb1c[0x200]) {
                MessageBoxA(hwnd, "Sub-level name expected.", "ERROR", MB_ICONHAND);
                return 0;
            }
            {
                int r = DialogBoxParamA(g_1077748c->GetInstance(), MAKEINTRESOURCEA(0xd8), hwnd,
                                        GAM_SceneWiz2Proc66, (LPARAM)g_1054bb1c);
                if (r == 1)
                    EndDialog(hwnd, r);
                SetActiveWindow(hwnd);
                SetFocus(GetDlgItem(hwnd, 0x540));
            }
            break;
        case 0x4dc:
            if (HIWORD(wp) == LBN_SELCHANGE) {
                char path[512];
                struct _finddata_t fd;
                SendDlgItemMessageA(hwnd, 0x4dc, LB_GETTEXT,
                                    SendDlgItemMessageA(hwnd, 0x4dc, LB_GETCURSEL, 0, 0), (LPARAM)g_1054bb1c);
                sprintf(path, "Levels\\%s\\*.sco", g_1054bb1c);
                SendDlgItemMessageA(hwnd, 0x4b3, LB_RESETCONTENT, 0, 0);
                long h = _findfirst(path, &fd);
                if (h != -1) {
                    do {
                        if (fd.name[0] != '.' && 0 == (fd.attrib & _A_SUBDIR)) {
                            strcpy(path, fd.name);
                            for (int i = strlen(path) - 1; i > 0; i--) {
                                if (path[i] == '.') {
                                    path[i] = 0;
                                    break;
                                }
                            }
                            SendDlgItemMessageA(hwnd, 0x4b3, LB_ADDSTRING, 0, (LPARAM)path);
                        }
                    } while (_findnext(h, &fd) != -1);
                    _findclose(h);
                }
            }
            break;
        case 0x540:
            GetWindowTextA(GetDlgItem(hwnd, 0x540), g_1054bb1c + 0x200, 0x63);
            break;
        }
        break;
    case WM_INITDIALOG: {
        char path[512];
        struct _finddata_t fd;
        g_1054bb1c = (char *)lp;
        g_1054bb1c[0] = 0;
        g_1054bb1c[0x200] = 0;
        g_1054bb1c[0x264] = 0;
        g_1054bb1c[0x2c8] = 0;
        long h = _findfirst("Levels\\*.*", &fd);
        if (h != -1) {
            do {
                if (fd.name[0] != '.' && 0 != (fd.attrib & _A_SUBDIR))
                    SendDlgItemMessageA(hwnd, 0x4dc, LB_ADDSTRING, 0, (LPARAM)fd.name);
            } while (_findnext(h, &fd) != -1);
            _findclose(h);
        }
        SendDlgItemMessageA(hwnd, 0x4dc, LB_SETCURSEL, 0, 0);
        SendDlgItemMessageA(hwnd, 0x4dc, LB_GETTEXT, 0, (LPARAM)g_1054bb1c);
        sprintf(path, "Levels\\%s\\*.sco", g_1054bb1c);
        h = _findfirst(path, &fd);
        if (h != -1) {
            do {
                if (fd.name[0] != '.' && 0 == (fd.attrib & _A_SUBDIR)) {
                    strcpy(path, fd.name);
                    for (int i = strlen(path) - 1; i > 0; i--) {
                        if (path[i] == '.') {
                            path[i] = 0;
                            break;
                        }
                    }
                    SendDlgItemMessageA(hwnd, 0x4b3, LB_ADDSTRING, 0, (LPARAM)path);
                }
            } while (_findnext(h, &fd) != -1);
            _findclose(h);
        }
        SetFocus(GetDlgItem(hwnd, 0x4dc));
        break;
    }
    case WM_DRAWITEM:
        if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x53f)
            COM_DrawImageHDC(((DRAWITEMSTRUCT *)lp)->hDC, "dev\\editor\\new_scene_wizard1.tga", 0, 0);
        break;
    }
    return 0;
}
