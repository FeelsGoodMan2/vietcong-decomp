#include <windows.h>
#include <stdio.h>
#include <string.h>

struct INP_MouseProp { int m[7]; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) char *LOG_GetRegistryRoot();
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void INP_SetMouseProp(INP_MouseProp *p);
__declspec(dllimport) int SNDS_Music_StopFade(unsigned long id, unsigned long ms);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) int CNS_IsOpen();
__declspec(dllimport) void CNS_KeyPressed(int key);
__declspec(dllimport) void CNS_KeyDown(int key);
__declspec(dllimport) void COM_WIN_ChangeDword(unsigned long *p);
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
__declspec(dllimport) void BES_DEV_Set_DSTRtest(float v);
__declspec(dllimport) void REN_DB_SetSize(unsigned long n);

#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();

struct s_GAM_box6 { float m[6]; };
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
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    VD(3) VD(4) VD(5) VD(6) VD(7) VD(8) VD(9)
    VD(10)
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124();
    virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129();
    virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134();
    virtual void V135(); virtual void V136(); virtual void V137();
    virtual void GetBox(int a, s_GAM_box6 *in, s_GAM_box6 *out, int b, int c);      // +0x228
};
class c_GAM_drvFree {
public:
    VD(0) VD(1) VD(2) VD(3) VD(4) VD(5) VD(6) VD(7) VD(8) VD(9)
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void FreeTex(int tex);                                      // +0x19c
};
extern c_GAM_drv7 *g_1077748c;
extern int g_10777858;
extern char g_10778340[];
extern char g_10778474[];
extern char g_106aa2d0[];
extern char g_107781c0[];
extern HINSTANCE g_10778170;

HKEY GAM_RegCreate(const char *key);                                    // 0x100238e0
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len);      // 0x100238a0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v);                 // 0x10023820
LONG GAM_RegClose(HKEY h);                                              // 0x10023940
void GAM_LoadAudioCfg(int def);                                         // 0x1010b420
void SC_SND_MusicPlay(unsigned long a, unsigned long b);                // 0x101bd7e0
void GAM_10086be0();                                                    // 0x10086be0
void ED_AnimClose();                                                    // 0x10086d80
void GAM_10058160();                                                    // 0x10058160
void ED_InitA(int a);                                                   // 0x10064cf0
void ED_BESDIR_Set(char *name);                                         // 0x10067e70
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int a);        // 0x1004e1c0
void GAM_100e3e20(int a, int id);                                       // 0x100e3e20
void ED_CloseTexWin();                                                  // 0x1005d2c0
void SC_ClearGlobals();                                                 // 0x101b8b90
void GAM_10030f50();                                                    // 0x10030f50
void GAM_10031020();                                                    // 0x10031020
int GAM_DoTick(int active, int *quit);                                  // 0x10136b10
BOOL CALLBACK GAM_DbgPlayerDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp);    // 0x100d26a0
int CALLBACK GAM_100cd960(HWND h, UINT msg, WPARAM wp, LPARAM lp);      // 0x100cd960
BOOL CALLBACK GAM_TexOptimDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);   // 0x1013ab60
BOOL CALLBACK GAM_PatchDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1013b670
int CALLBACK GAM_WeaponDlgProc(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x10138790

// ---- logo screens -------------------------------------------------------
struct s_GAM_lgsTex { char *m_name; int m_tex; };
struct s_GAM_lgs { int m_00[12]; float m_t3; int _34[6]; };
extern s_GAM_lgsTex g_10209c78[5];
extern s_GAM_lgs g_10209ca0[8];
extern float g_10777494;
extern int g_10777498;
extern float g_1077749c;
extern float g_107774b0;

// FUNCTION: GAME 0x10128550
int GAM_LGS_DoTick(float dt)
{
    if (g_10777494 == 0.0f)
        SC_SND_MusicPlay(0x47, 0x64);
    g_10777494 += dt;
    if (g_10777498 == 1) {
        g_107774b0 += dt;
        if (!(g_107774b0 < g_1077749c))
            g_107774b0 = g_1077749c;
    }
    return 0;
}

// FUNCTION: GAME 0x10128960
int GAM_LGS_Release()
{
    for (int i = 0; i < 5; i++) {
        if (g_10209c78[i].m_tex) {
            ((c_GAM_drvFree *)g_1077748c)->FreeTex(g_10209c78[i].m_tex);
            g_10209c78[i].m_tex = 0;
        }
    }
    if (!g_10777498)
        SNDS_Music_StopFade(0x47, 1000);
    return 0;
}

// FUNCTION: GAME 0x101285c0
int GAM_LGS_SetBreak(float t)
{
    if (g_10777498 == 1)
        return -1;
    g_10777498 = 1;
    g_1077749c = t;
    g_107774b0 = 0.0f;
    SNDS_Music_StopFade(0x47, (int)(t * 1000.0f));
    return 0;
}

// FUNCTION: GAME 0x10128910
int GAM_LGS_WholeDone()
{
    if (g_10777498 == 1) {
        if (g_107774b0 < g_1077749c)
            return 0;
    } else {
        for (int i = 0; i < 8; i++)
            if (!(g_10777494 > g_10209ca0[i].m_t3))
                return 0;
    }
    return 1;
}

// ---- level names --------------------------------------------------------
extern int g_10779264;
extern char g_10777974[];

// STUB: GAME 0x10139310 layout of the early return
int GAM_GetSaveLevelBitmapStatus(char *out)
{
    if (!g_10779264)
        return 0;
    sprintf(out, "%s\\data\\%s", g_10778474, g_106aa2d0);
    strcat(out, "\\level.bmp");
    return 1;
}

// FUNCTION: GAME 0x101393c0
int GAM_GetLevelNameForPipa(char *out)
{
    if (g_10778474[0] && g_106aa2d0[0]) {
        sprintf(out, "%s_%s", g_10778474, g_106aa2d0);
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10139390
char *GAM_GetLevelSubDir()
{
    sprintf(g_10777974, "%s\\data\\%s", g_10778474, g_106aa2d0);
    return g_10777974;
}

// FUNCTION: GAME 0x10139370
void GAM_GetLevelSubDir(char *out)
{
    sprintf(out, "%s\\data\\%s", g_10778474, g_106aa2d0);
}

// FUNCTION: GAME 0x10139850
void GAM_Set_LoadedFilename(char *s)
{
    strcpy(g_107781c0, s);
}

// FUNCTION: GAME 0x10139820
void GAM_Get_LoadedFilename(char *s)
{
    strcpy(s, g_107781c0);
}

// FUNCTION: GAME 0x1012a0c0
void GAM_GetSubLevel(char *s)
{
    strcpy(s, g_106aa2d0);
}

// FUNCTION: GAME 0x1012a090
void GAM_SetSubLevel(char *s)
{
    strcpy(g_106aa2d0, s);
}

// FUNCTION: GAME 0x1012a060
void GAM_GetLevelDir(char *s)
{
    strcpy(s, g_10778474);
}

// FUNCTION: GAME 0x10137dc0
char *GAM_GetAppWindowName()
{
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    return g_10778340;
}

// ---- modes --------------------------------------------------------------
// FUNCTION: GAME 0x10139880
void GAM_SwitchToAnimEditor()
{
    switch (g_10777858) {
    case 6:
        g_10777858 = 1;
        ED_AnimClose();
        break;
    case 1:
        g_10777858 = 6;
        GAM_10086be0();
        break;
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

extern float g_106aa31c;

// FUNCTION: GAME 0x10139400
void GAM_SCN_PROP_Set_LBM_scale()
{
    s_GAM_box6 a, b;
    memset(&a, 0, sizeof(a));
    a.m[3] = 10.0f;
    g_1077748c->GetBox(2, &a, &b, 0, 0);
    g_106aa31c = (b.m[3] - b.m[0]) * 0.1f;
    GAM_10058160();
}

// FUNCTION: GAME 0x1013be10
int GAM_PTE_RUNS_Is()
{
    int v = 0;
    HKEY k = GAM_RegCreate(LOG_GetRegistryRoot());
    if (k) {
        if (GAM_RegQuery(k, "runs", (BYTE *)&v, 4))
            v = 0;
        GAM_RegClose(k);
    }
    return v;
}

// FUNCTION: GAME 0x1013be60
void GAM_PTE_RUNS_Set(unsigned long v)
{
    HKEY k = GAM_RegCreate(LOG_GetRegistryRoot());
    if (k) {
        GAM_RegSetDword(k, "runs", v);
        GAM_RegClose(k);
    }
}

// pointer to an imported function, stored with an offset added
struct s_GAM_hidden { int _00[2]; unsigned int m_8; };
extern s_GAM_hidden g_107776f0;
extern __int64 g_10779148;
extern float g_10777714;

// FUNCTION: GAME 0x101384b0
void GAM_ReturnedFromPause()
{
    INP_Clear(1);
    __int64 t;
    void *p = &t;
    __asm {
        push p
        mov eax, offset g_107776f0
        mov eax, [eax + 8]
        sub eax, 0xcb3445fa
        call eax
    }
    g_10779148 = t;
    g_10777714 = 0.0f;
}

class c_GAM_LevelScript {
public:
    void MusicDone(int a);                          // 0x100c52c0
};
extern c_GAM_LevelScript g_106ad4b8;

// FUNCTION: GAME 0x1013b7a0
void GAM_SNDS_CallbackMusic(unsigned long msg, unsigned long id, void *p)
{
    switch (msg) {
    case 1:
        switch ((int)p) {
        case 2:
            GAM_100e3e20(1, id);
            break;
        case 1:
            g_106ad4b8.MusicDone(id);
            break;
        }
        break;
    default:
        COM_message("GAM_SNDS_CallbackMusic() unknown MsgID: %d", msg);
        break;
    }
}

struct s_GAM_Controls { int m[0x69]; };
extern s_GAM_Controls g_10777b80;

// FUNCTION: GAME 0x10137ee0
void GAM_set_Controls_Properties(s_GAM_Controls *c)
{
    g_10777b80 = *c;
    INP_MouseProp prop;
    memset(&prop, 0, sizeof(prop));
    prop.m[6] = g_10777b80.m[0x41];
    INP_SetMouseProp(&prop);
}

extern int g_101fc370[];

// FUNCTION: GAME 0x1007b3b0
int GAM_CommandEnabled(unsigned long cmd)
{
    if (g_10777858 != 1) {
        for (int *p = g_101fc370; p < g_101fc370 + 21; p++) {
            if (cmd == (unsigned long)*p) {
                COM_message("Command supported in Editor mode only");
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: GAME 0x10138a00
void GAM_InitSoundTest()
{
    g_10777858 = 4;
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

// FUNCTION: GAME 0x101383d0
void GAM_TryToLoadEntity(char *name)
{
    ED_InitA(0);
    if (BF_FileExist(name)) {
        ED_BESDIR_Set(name);
        ED_OBJ_Insert(name, 0, 0);
    }
}

struct s_GUI_OPT_AUDIO_Settings { int m[14]; };
extern int g_1071d014;
extern s_GUI_OPT_AUDIO_Settings g_1071cbe8;

// FUNCTION: GAME 0x1010b640
int GUI_OPT_AUDIO_GetSettings(s_GUI_OPT_AUDIO_Settings *s)
{
    if (!g_1071d014)
        GAM_LoadAudioCfg(0);
    *s = g_1071cbe8;
    return 1;
}

struct s_GAM_evBF { int m_0; void *m_4; };
class c_GAM_evq {
public:
    void Push(s_GAM_evBF *e);                       // 0x10112070
};
extern c_GAM_evq g_1071d050;

// FUNCTION: GAME 0x100d3bb0
void GAM_BF_Callback(unsigned long msg, void *a, void *b)
{
    switch (msg) {
    case 1:
        {
            s_GAM_evBF e;
            e.m_0 = 9;
            e.m_4 = a;
            g_1071d050.Push(&e);
        }
        break;
    }
}
