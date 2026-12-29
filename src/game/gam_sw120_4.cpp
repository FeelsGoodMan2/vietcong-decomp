// Swarm 120, part 4: the effect test dialog and its keys.
#include <windows.h>
#include <stdio.h>

struct s_TEFF {
    char m_0[1];
    char _01[0x13];
    float m_14;                     // +0x14 repeat time
    int _18[6];
};
__declspec(dllimport) extern s_TEFF teff[200];
struct s_EFF;
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long a, float b, float c, float d, float e, float f);
__declspec(dllimport) int PTC_Init();
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) void INP_KeyboardSwitchCoopMode(int m);
__declspec(dllimport) void COM_WIN_ChangeDword(unsigned long *p);

struct s_GAM_effPos { int _00[2]; int m_8; int _c[11]; };
class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4)
    virtual void V08(); virtual void V09(); virtual void V10();
    virtual void SetEffPos(s_GAM_effPos *p);        // +0x2c
    virtual void GetEffPos(s_GAM_effPos *p);        // +0x30
    VX4(13) VX4(17)
    virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_GAM_drv8 *g_1077748c;

extern int g_10778320;
extern unsigned int g_10778324;
extern int g_10778318;
extern float g_1077831c, g_1077832c;
extern unsigned int g_10778328;
extern char g_10778330;
void GAM_FillEffList(HWND dlg);                     // 0x10138af0

// FUNCTION: GAME 0x10138bc0
int __stdcall GAM_10138bc0(HWND hwnd, unsigned int msg, unsigned int wp, long lp)
{
    char buf[1000];
    switch (msg) {
    case WM_INITDIALOG: {
        HWND lb = GetDlgItem(hwnd, 0x3f6);
        while (SendMessageA(lb, LB_DELETESTRING, 0, 0) > 0)
            ;
        int sel = 0, count = 0;
        for (unsigned int i = 0; i < 200; i++) {
            if (teff[i].m_0[0]) {
                sprintf(buf, "%d) %s", i, &teff[i]);
                SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
                if (i == g_10778320)
                    sel = count;
                count++;
            }
        }
        SendMessageA(lb, LB_SETCURSEL, sel, 0);
        GAM_FillEffList(hwnd);
        SetFocus(lb);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 1:
            EndDialog(hwnd, 1);
            return 0;
        case 2:
            EndDialog(hwnd, 0);
            return 0;
        case 0x3f6: {
            HWND h = GetDlgItem(hwnd, 0x3f6);
            int sel = SendMessageA(h, LB_GETCURSEL, 0, 0);
            int count = 0;
            for (unsigned int i = 0; i < 200; i++) {
                if (teff[i].m_0[0]) {
                    if (sel == count) {
                        g_10778320 = i;
                        GAM_FillEffList(hwnd);
                        return 0;
                    }
                    count++;
                }
            }
            goto done;
        }
        case 0x3f7: {
            HWND h = GetDlgItem(hwnd, 0x3f7);
            int sel = SendMessageA(h, LB_GETCURSEL, 0, 0);
            if (sel == -1)
                sel = 0;
            g_10778324 = sel;
            goto done;
        }
        default:
            goto done;
        }
    default:
        goto done;
    }
    done:
    return 0;
}

// FUNCTION: GAME 0x10138dc0
void GAM_10138dc0(float dt)
{
    s_GAM_effPos pos;
    if (INP_GetKeyJustPressed(0x13))
        PTC_Init();
    if (INP_GetKeyJustPressed(2))
        g_10778318 = 0;
    if (INP_GetKeyJustPressed(3))
        g_10778318 = 1;
    if (INP_GetKeyJustPressed(4))
        g_10778318 = 2;
    if (INP_GetKeyJustPressed(5))
        g_10778318 = 3;
    if (INP_GetKeyJustPressed(0xe))
        g_10778330 = !g_10778330;
    if (INP_GetKeyJustPressed(0x1a))
        g_1077832c *= 0.833333313f;
    if (INP_GetKeyJustPressed(0x1b))
        g_1077832c *= 1.20000005f;
    if (INP_GetKeyJustPressed(0x27) && g_10778328 > 0)
        g_10778328--;
    if (INP_GetKeyJustPressed(0x28))
        g_10778328++;
    if (INP_GetKeyJustPressed(0x1c)) {
        INP_KeyboardSwitchCoopMode(0);
        if ((unsigned int)g_10778318 < 3)
            DialogBoxParamA(g_1077748c->GetInst(), "IDD_CHOOSETEFF", g_1077748c->GetWnd(), (DLGPROC)GAM_10138bc0, 0);
        else
            COM_WIN_ChangeDword((unsigned long *)&g_10778328);
        INP_KeyboardSwitchCoopMode(1);
    }
    if (g_10778330) {
        g_1077831c += dt;
        if (!(g_1077831c < teff[g_10778320].m_14)) {
            g_1077831c = 0;
            PTC_Create_Static(g_10778320, 0, 0, 0, 1.0f, 1.0f);
        }
    } else if (INP_GetKeyJustPressed(0x39))
        PTC_Create_Static(g_10778320, 0, 0, 0, 1.0f, 1.0f);
    g_1077748c->GetEffPos(&pos);
    switch (g_10778318) {
    case 0:
        pos.m_8 = -1;
        break;
    case 1:
        pos.m_8 = g_10778324;
        break;
    default:
        pos.m_8 = -2;
        break;
    }
    g_1077748c->SetEffPos(&pos);
}
