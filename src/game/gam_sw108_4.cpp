// Start of the game: GAM_Init.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct c_Vector3 { float x, y, z; };
struct s_NOD;
struct s_GAM_Init {
    HINSTANCE m_0;
    int _04[3];
    int m_10, m_14, m_18;
    int m_1c;                                       // wide console lines
    int m_20;
};
struct I3D_CameraProp {
    c_Vector3 m_pos;
    float m_fov;                                    // +0x0c
    float m_near, m_far, m_18, m_1c, m_20;
    c_Vector3 m_dir;                                // +0x24
    c_Vector3 m_up;                                 // +0x30
    void *m_water;                                  // +0x3c
};
struct s_CNS_init_info { float m_width; int m_lines; float m_speed; int m_maxLine; };
struct s_W_Init { int m_0; char *m_4; HINSTANCE m_8; };
struct s_GUI_OPT_GENERAL_Settings { int m[11]; };
struct s_GAM_drvCfg { int _00[11]; int m_2c, m_30, m_34; };

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_Register_ED_UD_function(void *(*f)(s_NOD *, unsigned long, void *));
__declspec(dllimport) void COM_Register_GAM_CurveSndFce(void (*f)(void *, unsigned long));
__declspec(dllimport) void COM_Register_GAM_PlayerAddRefRelease(void (*f)(void *, int));
__declspec(dllimport) void COM_EXPC_SetGnetVersion(unsigned long v);
__declspec(dllimport) void OSI_Init();
__declspec(dllimport) int COM_SPO_Initialize();
__declspec(dllimport) void SKE_Init();
__declspec(dllimport) void COM_SPO_CameraTeleported();
__declspec(dllimport) void COM_ColMat_Init();
__declspec(dllimport) void BES_REN_Init();
__declspec(dllimport) void COL_Init();
__declspec(dllimport) void WAT_Init();
__declspec(dllimport) void COM_SndExt_CreatePlayers(void *cb);
__declspec(dllimport) int PTC_Init();
__declspec(dllimport) void COM_FLR_TypesInit();
__declspec(dllimport) void COM_BURN_Init();
__declspec(dllimport) void PHS_RenderInit();
__declspec(dllimport) void COM_SDWO_Init();
__declspec(dllimport) void CNS_Init(s_CNS_init_info *i);

#define VF(n) virtual void V##n();
class c_GAM_drv7 {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11)
    virtual void GetCfg(s_GAM_drvCfg *c);               // +0x30
    VF(13) VF(14)
    virtual unsigned int GetW();                        // +0x3c
    VF(16) VF(17) VF(18)
    virtual void SetTitle(char *s);                     // +0x4c
    VF(20) VF(21) VF(22) VF(23) VF(24) VF(25) VF(26)
    virtual void SetCam(I3D_CameraProp *c);             // +0x6c
    VF(28) VF(29) VF(30) VF(31) VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39)
    virtual int IsFull();                               // +0xa0
    VF(41) VF(42) VF(43) VF(44) VF(45) VF(46) VF(47) VF(48) VF(49) VF(50) VF(51) VF(52) VF(53) VF(54) VF(55) VF(56) VF(57) VF(58) VF(59)
    virtual float TextW(int font, float scale, char *text);// +0xf0
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_cam {
public:
    void SetMode(int m)
    {
        if (m_4 != m) {
            COM_SPO_CameraTeleported();
            m_4 = m;
        }
    }
    int m_0;
    int m_4;
    int _08[7];
    int m_24;
};
struct s_SC_trip5 { void Set(unsigned int i, int a, int b, int c); }; // 0x100d35d0
class c_GAM_fjump { public: void Build(); };        // 0x101b6c10
class c_GAM_spwiz { public: void ResetOff(); };     // 0x100d99e0
class c_GAM_marks { public: void Init(); };         // 0x101ac080
struct s_GAM_1c7 { void Init(float v); };           // 0x1016e9e0
class c_GAM_AEG { public: void Init(char *file); }; // 0x100da7a0
class c_GAM_pgst { public: void Load(); };          // 0x101d22a0
class c_GAM_banList { public: void Load(); };       // 0x10141380
class c_GAM_binds12 { public: int Load(); };        // 0x1014a540

extern HINSTANCE g_10778170;
extern s_GAM_Init g_107776f0;
extern int g_1020da58;
extern double g_10778460;                           // ticks of the timer per second
extern c_GAM_cam g_10778120;
extern c_GAM_fjump g_1080c540;
extern c_GAM_spwiz g_106c90d8;
extern int g_10777858;
extern char g_10778340[];                           // window title
extern s_SC_trip5 g_106b4378;
extern c_GAM_marks g_10803618;
extern float g_10779138, g_1077913c, g_10779140;
extern s_GAM_1c7 g_108029e8;
extern c_GAM_AEG g_106c2e10;
extern int g_107776ec, g_10777968, g_10778174;
extern int g_10779288;
extern int g_106b4548, g_106b454c, g_106b4550, g_106b4554, g_106b4558, g_106b455c, g_106b4560, g_106b4564, g_106b4568, g_106b456c;
extern void *g_10778468;                            // address of NtQueryPerformanceCounter
extern void *g_10778150;                            // address of QueryPerformanceCounter
extern c_GAM_pgst g_10826d80;
extern c_GAM_banList g_107793a0;
extern c_GAM_binds12 g_107943c8;

void *ED_UserDef(s_NOD *n, unsigned long cmd, void *data); // 0x1007a580
void GAM_CurveSnds_Fce(void *p, unsigned long op);  // 0x101c2700
void GAM_101297b0(void *p, int inc);                // 0x101297b0
int GAM_SNDS_Callback(unsigned long flags, void *data, int type, void *out); // 0x10128d00
unsigned long W_Init(s_W_Init *init);               // 0x10023e10
void GAM_LoadDropTex();                             // 0x101ce0d0
void GAM_LF_Add(char *s);                           // 0x10138500
int GAM_PL_LIST_ReleasePlayers();                   // 0x1018e710
void GAM_WEAP_Init();                               // 0x101c4f30
void GAM_HudLoadTex();                              // 0x10112760
void GAM_CryptDefinitions();                        // 0x10003180
void GAM_101913c0(char *dir);                       // 0x101913c0
void GAM_ANM_LoadFlags();                           // 0x101b6e90
void ED_Start();                                    // 0x1004d3f0
void GAM_ResetSpeech();                             // 0x1011a1c0
void GAM_101b13f0();                                // 0x101b13f0
void GAM_LoadSpeech();                              // 0x101c1cd0
int GAM_GuiInit();                                  // 0x100e4320
void GAM_OPT_SetControlsStart();                    // 0x101b41e0
void SC_InitXset();                                 // 0x101b4240
void GAM_100cf000();                                // 0x100cf000
void GAM_LoadSeAnims();                             // 0x101b6620
void GAM_100d9eb0();                                // 0x100d9eb0
void GAM_100ca100();                                // 0x100ca100
void GAM_InitRanges();                              // 0x101a8d60
void GAM_MP_LoadIni();                              // 0x1013cc90
void GAM_SetCursor();                               // 0x10129ec0
void GAM_ApplyVideoOpt();                           // 0x1013c9c0
int GUI_OPT_GENERAL_GetSettings(s_GUI_OPT_GENERAL_Settings *o); // 0x1010ef40
void *GAM_101297e0();                               // 0x101297e0
void *GAM_10139500();                               // 0x10139500
void GAM_LoadComco();                               // 0x1013e770
void GAM_GEFF_Load();                               // 0x100dcd00
void GAM_10141dc0();                                // 0x10141dc0
int GAM_InitStamp();                                // 0x10140d70

// STUB: GAME 0x10129980 zeros of the default camera stored from a register, logic complete
int GAM_Init(s_GAM_Init *init)
{
    s_CNS_init_info cns;
    LARGE_INTEGER freq;
    s_W_Init w;
    s_GAM_drvCfg cfg;

    g_10778170 = init->m_0;
    g_107776f0 = *init;
    COM_Register_ED_UD_function(ED_UserDef);
    {
        I3D_CameraProp cam = {
            { 0, 0, 0 }, 0.785398185f, 1, 100, 1, 1, 1, { 0, 1, 0 }, { 0, 0, 1 }, 0
        };
        if (g_1077748c)
            g_1077748c->SetCam(&cam);
    }
    w.m_8 = init->m_0;
    w.m_0 = sizeof(w);
    w.m_4 = "w_gam.log";
    if (W_Init(&w))
        return 0;
    COM_Register_GAM_CurveSndFce(GAM_CurveSnds_Fce);
    COM_Register_GAM_PlayerAddRefRelease(GAM_101297b0);
    COM_EXPC_SetGnetVersion(g_1020da58);
    OSI_Init();

    if (!QueryPerformanceFrequency(&freq)) {
        LG(10, "QueryPerformanceFrequency");
        return 0;
    }
    g_10778460 = (double)freq.HighPart * 4294967296.0 + (double)freq.LowPart;
    LG(3, "GAM_HighTimer %f", g_10778460);
    COM_SPO_Initialize();
    SKE_Init();
    g_10778120.m_24 = 0;
    g_10778120.SetMode(0);
    COM_ColMat_Init();
    GAM_LoadDropTex();
    BES_REN_Init();
    COL_Init();
    WAT_Init();
    GAM_LF_Add(0);
    GAM_PL_LIST_ReleasePlayers();
    GAM_WEAP_Init();
    GAM_HudLoadTex();
    GAM_CryptDefinitions();
    GAM_101913c0("G\\Characters\\Anims");
    GAM_ANM_LoadFlags();
    g_1080c540.Build();
    COM_SndExt_CreatePlayers(GAM_SNDS_Callback);
    g_106c90d8.ResetOff();
    if (!PTC_Init())
        return 0;
    COM_FLR_TypesInit();
    ED_Start();
    g_10777858 = 1;
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
    GAM_ResetSpeech();
    g_106b4378.Set(2, init->m_10, init->m_14, init->m_18);
    COM_BURN_Init();
    GAM_101b13f0();
    GAM_CryptDefinitions();
    GAM_LoadSpeech();
    GAM_GuiInit();
    GAM_OPT_SetControlsStart();
    SC_InitXset();
    GAM_100cf000();
    g_10803618.Init();
    g_10779138 = 1.0f;
    g_1077913c = 1.0f;
    g_10779140 = 1.0f;
    g_108029e8.Init(0.05f);
    GAM_LoadSeAnims();
    GAM_100d9eb0();
    g_106c2e10.Init("ini\\eqp.txt");
    GAM_100ca100();
    PHS_RenderInit();
    if (g_107776f0.m_20 > 1)
        return 0;
    g_106b4378.Set(1, g_10778174, g_10777968, g_107776ec);
    COM_SDWO_Init();
    GAM_InitRanges();
    GAM_MP_LoadIni();
    if (g_1077748c->IsFull()) {
        g_10779288 = 1;
        GAM_SetCursor();
    } else
        g_10779288 = 0;
    GAM_ApplyVideoOpt();
    {
        s_GUI_OPT_GENERAL_Settings o;
        GUI_OPT_GENERAL_GetSettings(&o);
        g_106b4550 = o.m[5];
        g_106b4554 = o.m[6];
        g_106b454c = o.m[1];
        g_106b4548 = o.m[0];
        g_106b4558 = o.m[7];
        g_106b455c = o.m[8];
        g_106b4560 = o.m[2];
        g_106b4564 = o.m[3];
        g_106b4568 = o.m[4];
        g_106b456c = o.m[10];
    }
    g_10778468 = GAM_101297e0();
    if (!g_10778468)
        g_10778150 = GAM_10139500();
    COM_SPO_CameraTeleported();
    GAM_LoadComco();
    g_10826d80.Load();
    memset(&cfg, 0, sizeof(cfg));
    g_1077748c->GetCfg(&cfg);
    if (cfg.m_34)
        g_106b4378.Set(3, cfg.m_2c, cfg.m_30, cfg.m_34);
    GAM_GEFF_Load();
    cns.m_width = (float)g_1077748c->GetW();
    cns.m_lines = 18;
    cns.m_speed = 1200.0f;
    if (init->m_1c)
        cns.m_maxLine = 120;
    else
        cns.m_maxLine = (int)(cns.m_width / g_1077748c->TextW(6, 1.0f, "A")) - 1;
    CNS_Init(&cns);
    GAM_10141dc0();
    GAM_InitStamp();
    g_107793a0.Load();
    g_107943c8.Load();
    return 1;
}
