// global hotkeys (console, camera speed, quick load, ESC menu, profiler)
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_INP_UniControl { int m_0; };
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long k);
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *u);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int CNS_IsOpen();
__declspec(dllimport) void CNS_Open(int a);
__declspec(dllimport) void CNS_Close(int a);
__declspec(dllimport) int SNDS_Music_StopAll();
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) int SNDS_GetEnvironment(unsigned long *a, unsigned long *b, float *c);
__declspec(dllimport) void COM_SndExt_PlayPlayers();
__declspec(dllimport) void COM_SndExt_PausePlayers();
__declspec(dllimport) void COM_PROF_Init();
__declspec(dllimport) void COM_PROF_Stop();
__declspec(dllimport) void COM_PROF_OutputResults(char *file);

int GAM_1016d660(int *out);                         // 0x1016d660
int GAM_NewestSave();                               // 0x100ceb50
int GAM_PLAY_LoadSavedGame(int slot);               // 0x100ce5f0
void GAM_1013c240(int a, int b, int c, int d);      // 0x1013c240
int GAM_10127160();                                 // 0x10127160
void GAM_10127190();                                // 0x10127190
int GAM_10118040();                                 // 0x10118040
void GAM_1011aa40();                                // 0x1011aa40
int GAM_10118050();                                 // 0x10118050
void GAM_101186e0(int v);                           // 0x101186e0
int GAM_1011ed40();                                 // 0x1011ed40
void GAM_1011ed30();                                // 0x1011ed30
void GAM_OpenVoteMenu();                            // 0x1011aa80
void GAM_MenuShutdown();                            // 0x100e64c0
void GAM_SetMusicName(const char *s);               // 0x100e6920
int GAM_100e5dd0(unsigned int id, int b, int *c, int *d);   // 0x100e5dd0
void GAM_100ead10(int a, unsigned short *text, unsigned short *cap); // 0x100ead10
int GAM_100896b0(unsigned long magic);              // 0x100896b0

struct s_GAM_vote;
class c_GAM_voteCl {
public:
    void OnEvent(int ev);                           // 0x1016d590
    int _00[0x88];
};
class s_SC_save {
public:
    void Load();                                    // 0x100d2d30
};
class c_GAM_misEnd {
public:
    void Tick2();                                   // 0x10135d00
};
struct s_GAM_f4a0 {
    void Reset();                                   // 0x1013f4a0
    int m_00;
};
struct s_GAM_mpInfo;
class c_GAM_3d530 {
public:
    int GetInfo(s_GAM_mpInfo *out);                 // 0x1013d530
};
class c_GAM_joinMenu {
public:
    int m_0;
};
class c_GAM_kickDlg12 {
public:
    int m_0;
};
class c_GAM_10826d80 {
public:
    int m_0;
};
class c_GAM_progress {
public:
    void GetNews(unsigned short **title, unsigned short **txt); // 0x101d3930
};
class c_GAM_ply8;
class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                 // +0x4c
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();                          // +0x60
};

extern c_GAM_drv7 *g_1077748c;
extern c_GAM_voteCl g_107ad080[];
extern s_SC_save g_106b0320;
extern c_GAM_kickDlg12 g_10794330;
extern c_GAM_joinMenu g_107965d8;
extern int g_10797180;
extern c_GAM_10826d80 g_10826d80;
extern c_GAM_ply8 *g_1080d458;
extern int g_1080d608;
extern float g_10778f90;
extern int g_10779264;
extern int g_10777858;
extern int g_10777d28;
extern int g_10777d2c;
extern unsigned int g_10777d30;
extern float g_10777d34;
extern int g_10777d3c;
extern float g_10777ff0;
extern int g_10777fb8;
extern int g_10778008;
extern int g_10778084;
extern s_INP_UniControl g_10777bd8[];
extern int g_10779274;
extern float g_10777644;
extern int g_10777710;
extern int *g_10777728;
extern int g_10779260;
extern int g_1077846c;
extern int g_1020da5c;
extern int g_10778450;
extern float g_10778458;
extern char g_10778340[];

// STUB: GAME 0x10131500 ctrl kept in ebp instead of ebx; logic complete
void GAM_10131500()
{
    int ctrl = INP_GetKey(0x9d);
    ctrl |= INP_GetKey(0x1d);
    int shift = INP_GetKey(0x36);
    shift |= INP_GetKey(0x2a);
    int slot;
    if (GAM_1016d660(&slot)) {
        if (INP_GetKeyJustPressed(1))
            g_107ad080[slot].OnEvent(1);
        if (INP_GetKeyJustPressed(0x1c))
            g_107ad080[slot].OnEvent(2);
        return;
    }
    if (INP_GetKeyJustPressed(0x4e) && !g_10779264) {
        g_10778f90 *= 1.5;
        OSI_Set("Camera speed: %4.2f m/s", g_10778f90);
    }
    if (INP_GetKeyJustPressed(0x4a) && !g_10779264) {
        g_10778f90 *= 1.0 / 1.5;
        OSI_Set("Camera speed: %4.2f m/s", g_10778f90);
    }
    if (g_10777858 != 1 && g_10777d2c != 8
        && (INP_GetKeyJustPressed(0x29) || (INP_GetKeyJustPressed(0x58) && !ctrl && !shift))) {
        if (CNS_IsOpen())
            CNS_Close(1);
        else
            CNS_Open(1);
    }
    if (INP_GetKeyJustPressed(0x3c))
        PostMessageA(g_1077748c->GetWnd(), 0x111, 0x9d70, 0);
    if (g_10794330.m_0)
        return;
    if (g_10777d30 == 1 && g_10777ff0 > 3.0f) {
        if (INP_GetKeyJustPressed(0x1c)) {
            if (g_10777d2c != 7) {
                GAM_1013c240(0, 1, 1, 0);
                g_106b0320.Load();
                GAM_1013c240(0, 1, 1, 0);
                switch (g_1080d608) {
                case 0:
                    g_10778084 = -1;
                    break;
                case 1:
                    g_10778084 = 6;
                    break;
                case 2:
                    g_10778084 = 5;
                    break;
                case 3:
                    g_10778084 = 4;
                    break;
                default:
                    COM_message("s_GAM_Status::SetQuickSavesNr() failed");
                    g_10778084 = 0;
                    break;
                }
                return;
            }
            g_10777d3c = 0;
            return;
        } else if (g_10778008 && INP_UC_GetStatusJustPressed(g_10777bd8)) {
            slot = GAM_NewestSave();
            if (slot == -1)
                g_10778008 = 0;
            else {
                SNDS_Music_StopAll();
                g_10779274 = 1;
                g_10777644 = -0.3f;
                COM_LDR_Start(0, 0);
                GAM_PLAY_LoadSavedGame(slot);
                COM_LDR_DecRefCount();
            }
        }
    }
    if (!g_10777fb8 && g_10777858 == 2 && INP_GetKeyJustPressed(1) && !ctrl && !shift) {
        if (g_10794330.m_0)
            return;
        if (GAM_10127160()) {
            GAM_10127190();
            return;
        }
        if (GAM_10118040()) {
            GAM_1011aa40();
            return;
        }
        if (GAM_10118050()) {
            GAM_101186e0((int)g_1080d458);
            return;
        }
        if (GAM_1011ed40()) {
            GAM_1011ed30();
            return;
        }
        if (g_10777d2c == 8) {
            ((c_GAM_misEnd *)&g_10777d28)->Tick2();
            return;
        }
        if (!g_10777d28) {
            switch (g_10777d30) {
            case 0: {
                SNDS_GetEnvironment((unsigned long *)&g_10778450, (unsigned long *)&g_10778450, &g_10778458);
                if (g_10777858 == 8) {
                    GAM_MenuShutdown();
                    g_10777858 = g_1077846c;
                    COM_SndExt_PlayPlayers();
                } else {
                    g_1077846c = g_10777858;
                    g_10779260 = (g_10777858 == 2) + 1;
                    COM_SndExt_PausePlayers();
                    char name[256];
                    if (g_10777710)
                        strcpy(name, "Multiplayer demo v1.60");
                    else
                        sprintf(name, "v%d.%02d", (unsigned int)g_1020da5c / 100, (unsigned int)g_1020da5c % 100);
                    GAM_SetMusicName(name);
                    GAM_100e5dd0(2, 0, &g_10779260, (int *)&g_10777728);
                    g_10777858 = 8;
                    unsigned short *txt = 0;
                    unsigned short *title = 0;
                    ((c_GAM_progress *)&g_10826d80)->GetNews(&title, &txt);
                    if (title || txt)
                        GAM_100ead10(0, title, txt);
                }
                sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
                g_1077748c->SetTitle(g_10778340);
                return;
            }
            case 1:
                g_10777d34 = -1.0f;
                return;
            default:
                return;
            }
        }
        if (g_10797180) {
            ((s_GAM_f4a0 *)&g_10797180)->Reset();
            return;
        }
        if (!((c_GAM_3d530 *)&g_107965d8)->GetInfo(0))
            GAM_OpenVoteMenu();
        return;
    }
    if (ctrl) {
        if (INP_GetKeyJustPressed(0x37)) {
            COM_PROF_Init();
            return;
        }
        if (INP_GetKeyJustPressed(0xb5)) {
            COM_PROF_Stop();
            COM_PROF_OutputResults("profile.txt");
            return;
        }
    }
    // the original passes both modifier states to the (empty) cheat handler
    ((int (*)(int, int))GAM_100896b0)(ctrl, shift);
}
