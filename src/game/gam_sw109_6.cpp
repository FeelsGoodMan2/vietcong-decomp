#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) int CNS_IsOpen();
__declspec(dllimport) void CNS_KeyPressed(int key);
__declspec(dllimport) void CNS_KeyDown(int key);
__declspec(dllimport) void COM_WIN_ChangeDword(unsigned long *p);
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
__declspec(dllimport) void BES_DEV_Set_DSTRtest(float v);
__declspec(dllimport) void REN_DB_SetSize(unsigned long n);

#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();

class c_GAM_drv7 {
public:
    VD(0)
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                                     // +0x4c
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual void Flip();                                                // +0x5c
    virtual HWND GetWnd();                                              // +0x60
    virtual HINSTANCE GetInst();                                        // +0x64
};
extern c_GAM_drv7 *g_1077748c;
extern HINSTANCE g_10778170;
extern HMODULE g_10777490;

void SC_ClearGlobals();                                                 // 0x101b8b90
void GAM_10030f50();                                                    // 0x10030f50
void GAM_10031020();                                                    // 0x10031020
int GAM_DoTick(int active, int *quit);                                  // 0x10136b10
void ED_CloseTexWin();                                                  // 0x1005d2c0
BOOL CALLBACK GAM_DbgPlayerDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp);    // 0x100d26a0
int CALLBACK GAM_100cd960(HWND h, UINT msg, WPARAM wp, LPARAM lp);      // 0x100cd960
BOOL CALLBACK GAM_TexOptimDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);   // 0x1013ab60
BOOL CALLBACK GAM_PatchDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1013b670
int CALLBACK GAM_WeaponDlgProc(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x10138790

extern int g_10778084;
extern int g_10777d28, g_10777d2c, g_10777d30, g_10777d3c, g_10777d40, g_10777d48;

// FUNCTION: GAME 0x1013bd00
void GAM_Reinit_GAM_Status()
{
    g_10778084 = 0x30a;
    SC_ClearGlobals();
    g_10777d2c = 0;
    g_10777d28 = 0;
    g_10777d3c = 0;
    g_10777d30 = 0;
    g_10777d40 = 0;
}

// FUNCTION: GAME 0x1013ac00
void GAM_TexOptim()
{
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_GAM_TEXOPTIM", g_1077748c->GetWnd(), GAM_TexOptimDlgProc, 0);
}

// FUNCTION: GAME 0x100d2cd0
void GAM_PLSINFO_SelectPayerProps()
{
    DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xb8), g_1077748c->GetWnd(), GAM_DbgPlayerDlg, 0);
}

// FUNCTION: GAME 0x100cdbc0
void GAM_WaypointsTester()
{
    DialogBoxParamA(g_1077748c->GetInst(), "IDD_GAM_WPTEST", g_1077748c->GetWnd(), (DLGPROC)GAM_100cd960, 0);
}

// FUNCTION: GAME 0x10128340
int GAM_ReleaseI3D()
{
    if (g_10777490)
        FreeLibrary(g_10777490);
    g_10777490 = 0;
    g_1077748c = 0;
    return 1;
}

class c_GAM_kickDlg12 {
public:
    void Key(int key);                              // 0x1013e380
};
extern c_GAM_kickDlg12 g_10794330;

// FUNCTION: GAME 0x1013bcd0
void GAM_WM_Char(int c)
{
    if (CNS_IsOpen())
        CNS_KeyPressed(c);
    else
        g_10794330.Key(c);
}

extern int g_10779258;

// FUNCTION: GAME 0x10139ab0
void GAM_CameraAnimation()
{
    g_10779258 = !g_10779258;
    if (g_10779258)
        GAM_10030f50();
    else
        GAM_10031020();
}

// FUNCTION: GAME 0x1013b780
void GAM_PatchDataCreate()
{
    DialogBoxParamA(g_10778170, "IDD_PATCHER", 0, GAM_PatchDlgProc, 0);
}

struct s_GAM_exVal { int m[0x18]; };
extern s_GAM_exVal g_107774c0;

// FUNCTION: GAME 0x10128a40
int GAM_InitExValues(unsigned long *p)
{
    g_107774c0 = *(s_GAM_exVal *)p;
    return 1;
}

extern unsigned int g_1082ba9c;
class c_GAM_QF {
public:
    void Save();                                    // 0x101d38c0
};
extern c_GAM_QF g_10826d80;

// FUNCTION: GAME 0x1013b810
void GAM_SetGameProgressValue()
{
    COM_WIN_ChangeDword((unsigned long *)&g_1082ba9c);
    g_10826d80.Save();
}

// FUNCTION: GAME 0x1013bcb0
void GAM_KeyDown(int key)
{
    if (CNS_IsOpen())
        CNS_KeyDown(key);
}

// FUNCTION: GAME 0x10136890
void GAM_DoTickDedicated()
{
    if (g_10777d28 == 1)
        GAM_DoTick(0, 0);
}

extern int g_10779280;

// FUNCTION: GAME 0x10128c60
void GAM_EnableCapture()
{
    g_10779280 = !g_10779280;
}

extern int g_10777858;

// FUNCTION: GAME 0x1013bea0
int GAM_IsGameMode()
{
    return g_10777858 == 2;
}

// FUNCTION: GAME 0x1013b7f0
void GAM_SetReleasing()
{
    g_10777858 = 0x12;
}

class c_GAM_timer {
public:
    void Init();                                    // 0x10149860
};
extern c_GAM_timer g_10797dd8;

// FUNCTION: GAME 0x10149ab0
void GAM_MP_InetStats_Init()
{
    g_10797dd8.Init();
}

// FUNCTION: GAME 0x1013b0b0
void GAM_Gvar_Init()
{
    SC_ClearGlobals();
}

// FUNCTION: GAME 0x10003190
int GAM_DED_Release() { return 1; }

// FUNCTION: GAME 0x10003180
void GAM_CryptDefinitions()
{
}

struct s_GAM_Properties {
    int _000[0x14];
    float m_50;
    int m_54;
    float m_58;
    int m_5c;
    int _060[0x3c];
    unsigned int m_150;
    int m_154, m_158;
    int m_15c;
    int m_160;
    int _164[3];
};
extern s_GAM_Properties g_10778f48;

// FUNCTION: GAME 0x10137de0
void GAM_set_I3D_Properties(s_GAM_Properties *p)
{
    int a = g_10778f48.m_160;
    int b = g_10778f48.m_15c;
    p->m_5c = g_10778f48.m_5c;
    g_10778f48 = *p;
    g_10778f48.m_58 = 90.0f;
    BES_DEV_Set_DSTRtest(p->m_50);
    REN_DB_SetSize(g_10778f48.m_150);
    if (a != g_10778f48.m_160 || b != g_10778f48.m_15c)
        ED_CloseTexWin();
}

extern int g_10779274;
extern float g_10777644;

// FUNCTION: GAME 0x1013bda0
void GAM_StartCampaignFrom()
{
    unsigned long v = 0;
    COM_WIN_ChangeDword(&v);
    int got = v;
    g_10779274 = 1;
    g_10777644 = -0.3f;
    COM_LDR_Start(0, 0);
    SC_ClearGlobals();
    g_10777d40 = got;
    g_10777d2c = 3;
    g_10777d28 = 0;
    g_10777d48 = 0;
}

class c_GAM_player {
public:
    void SetWeapon(int slot, int id, int arg);      // 0x1018d360
    void Resupply(int full, int extra);             // 0x10187fe0
};
extern c_GAM_player *g_1080d458;
extern int g_1020da7c;

// FUNCTION: GAME 0x10138900
void GAM_ChoosePlayerWeapon()
{
    if (g_1080d458 && g_1020da7c == 2) {
        g_1077748c->Flip();
        int r = DialogBoxParamA(g_10778170, "IDD_WEAPONS", g_1077748c->GetWnd(), (DLGPROC)GAM_WeaponDlgProc, 0);
        if (r) {
            g_1080d458->SetWeapon(0, r, 0);
            g_1080d458->Resupply(1, 1);
        }
    }
}
