// Swarm 124, part 6: dedicated server start and tick, start-up check of the system.
#include <windows.h>
#include <stdio.h>

__declspec(dllimport) void COM_SndExt_PlayPlayers();
__declspec(dllimport) void COM_SndExt_PausePlayers();
class c_GAM_drv124 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);     // +0x4c
};
extern c_GAM_drv124 *g_1077748c;
extern int g_10777728, g_10777858, g_10777d28, g_1077846c, g_10779260, g_10779278, g_1079ca70;
extern char g_10777750[], g_10778340[], g_106c2c08;
struct s_GAM_Init;

int GAM_100e5900(int *out, char **outBuf, char *file); // 0x100e5900
void GAM_100e5d60();                                // 0x100e5d60
int GAM_100e5da0();                                 // 0x100e5da0
int GAM_DoTick(int active, int *quit);              // 0x10136b10
int GAM_MenuCommand();                              // 0x1013b830

__forceinline void GAM_OpenDedMenu(char *file)
{
    g_1077846c = g_10777858;
    g_10779260 = 1;
    COM_SndExt_PausePlayers();
    GAM_100e5900(&g_10779260, (char **)&g_10777728, file);
    g_10777858 = 0x13;
}
__forceinline void GAM_DedTitle()
{
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

// FUNCTION: GAME 0x10137990
unsigned long GAM_DED_DoTick(int a)
{
    switch (g_10777858) {
    case 0x13:
        if (!GAM_100e5da0()) {
            g_10777858 = 0x12;
            return 1;
        }
        if (!GAM_MenuCommand()) {
            if (g_10777858 == 0x13) {
                GAM_100e5d60();
                g_10777858 = g_1077846c;
                COM_SndExt_PlayPlayers();
            } else
                GAM_OpenDedMenu(0);
            GAM_DedTitle();
        }
        break;
    case 0x12:
        GAM_100e5d60();
        return 0;
    case 2:
        if (g_10777d28 == 1)
            GAM_DoTick(0, 0);
        switch (g_1079ca70) {
        case 2:
            return 0;
        case 3:
            return 2;
        }
        break;
    }
    return 1;
}

// FUNCTION: GAME 0x10137a90
int GAM_DED_Init(s_GAM_Init *init)
{
    g_10779278 = 1;
    g_10777858 = 2;
    GAM_OpenDedMenu(g_10777750);
    GAM_DedTitle();
    return 1;
}

int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940
FILE *GAM_FOpen(const char *name, const char *mode); // 0x101d5e87
int GAM_FClose(void *f);                            // 0x101d5cc2
BOOL CALLBACK ED_UserDlg(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x100db220

// STUB: GAME 0x100db440 byte stores and dialog branch
int GAM_InitPtcSysEx(HINSTANCE inst, unsigned char *out)
{
    char buf[256];
    GAM_sprintf(buf, "S%sTW%s\\Zbl%ssoft", "OF", "ARE", "eka");
    HKEY h = GAM_RegOpen(buf);
    if (h)
        GAM_RegClose(h);
    else {
        sprintf(buf, "\\aberverxvsiawin32bssssi22x.xls");
        buf[1] = '\\';
        buf[8] = '\\';
        buf[12] = '\\';
        buf[18] = '\\';
        buf[2] = 's';
        buf[11] = 's';
        buf[22] = 'p';
        buf[21] = 'a';
        buf[30] = 'l';
        buf[29] = 'l';
        buf[24] = '3';
        buf[28] = 'd';
        FILE *f = GAM_FOpen(buf, "rb");
        if (!f)
            goto dialog;
        GAM_FClose(f);
    }
    g_106c2c08 = (char)0xff;
    *out = 0xff;
    return 1;
dialog:
    return DialogBoxParamA(inst, "IDD_USERSEL", 0, (DLGPROC)ED_UserDlg, 0);
}
