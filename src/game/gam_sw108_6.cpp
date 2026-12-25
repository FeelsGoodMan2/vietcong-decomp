// Starts the game in the loaded scene, or ends it and goes back to the state before (GAM_ChangeEditor_Game).
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
struct s_NOD;
struct s_COM_GAM_props { int m_0; };
struct s_SNDS_WorldParams { int _00[6]; float m_18; };
struct s_bound { float m[6]; };
struct s_PHS_Init { s_bound m_0; int m_18; };
struct s_REN_VideoOpt { int _00[15]; int m_3c; };
struct t_NetGameInit { int m_0; int _4; char *m_8; void *m_c; int _10[3]; int m_1c; };
struct s_GAM_3buf;
struct s_GAM_host86 { char m_0[0x20]; char m_20[0x14]; int m_34, m_38, m_3c; };

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_SndExt_PlayerFade_ZeroAll();
__declspec(dllimport) void COM_SndExt_PausePlayers();
__declspec(dllimport) int SNDS_GetWorldParams(s_SNDS_WorldParams *p);
__declspec(dllimport) int SNDS_SetWorldParams(s_SNDS_WorldParams *p);
__declspec(dllimport) int SNDS_PreloadSound(unsigned long id, int a);
__declspec(dllimport) void COM_LDR_SetForceLoading(int a);
__declspec(dllimport) int PTC_Release(int a);
__declspec(dllimport) unsigned long PTC_GetSound(unsigned long i);
__declspec(dllimport) void COM_SetGameMode(int a);
__declspec(dllimport) void COM_WAY_RecalculateLengths();
__declspec(dllimport) void COM_WP_Build_WPH();
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) void REN_Set_COM_GAM_props(s_COM_GAM_props *p);
__declspec(dllimport) void COM_BARANIM_Tree_Create(s_NOD *n);
__declspec(dllimport) void COM_EVENTS_Tree_Build();
__declspec(dllimport) void COM_LADDER_Tree_Create(s_NOD *n);
__declspec(dllimport) void COM_BURNLIGHT_Init();
__declspec(dllimport) int COL_CFaces_GetSceneBound(s_bound *b);
__declspec(dllimport) int PHS_Init(s_PHS_Init *p);
__declspec(dllimport) void *COM_GRASS_Create(char *name, unsigned long n);

#define VF(n) virtual void V##n();
class c_GAM_drv7 {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16) VF(17) VF(18)
    virtual void SetTitle(char *s);                 // +0x4c
    VF(20) VF(21) VF(22) VF(23) VF(24) VF(25) VF(26) VF(27) VF(28) VF(29) VF(30) VF(31) VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39) VF(40) VF(41) VF(42) VF(43) VF(44) VF(45) VF(46) VF(47) VF(48) VF(49) VF(50) VF(51) VF(52) VF(53) VF(54) VF(55) VF(56) VF(57) VF(58) VF(59) VF(60) VF(61) VF(62) VF(63) VF(64) VF(65) VF(66) VF(67) VF(68) VF(69)
    VF(70) VF(71) VF(72) VF(73) VF(74) VF(75) VF(76) VF(77) VF(78) VF(79) VF(80) VF(81) VF(82) VF(83) VF(84) VF(85) VF(86) VF(87) VF(88) VF(89) VF(90) VF(91) VF(92) VF(93) VF(94) VF(95) VF(96) VF(97) VF(98) VF(99) VF(100) VF(101) VF(102) VF(103) VF(104) VF(105) VF(106) VF(107) VF(108) VF(109) VF(110) VF(111) VF(112) VF(113) VF(114) VF(115) VF(116) VF(117) VF(118) VF(119) VF(120) VF(121) VF(122)
    virtual void V123(int a);                       // +0x1ec
};
extern c_GAM_drv7 *g_1077748c;

struct s_SC_save { void Save(); };                  // 0x100d2d00
struct s_GAM_13e050 { void Init(); };               // 0x1013e050
struct s_GAM_d2dd0 { void Clear0c(); };             // 0x100d2dd0
class c_GAM_spwiz { public: void Reset(); };        // 0x100d9970
struct s_SC_dc440 { void Init(); };                 // 0x100dc440
struct s_GAM_1c7 { void Init(float v); };           // 0x1016e9e0
class c_GAM_levInfo { public: void Load(int flags); }; // 0x100d8d50
class c_GAM_hgrps { public: void HideBelow(int level); }; // 0x10088830
class c_GAM_pair2 { public: void Clear(); };        // 0x1011bbb0
struct s_GAM_HackLog { void MissionInit(); };       // 0x100d1750

extern int g_10777858;                              // 1 editor, 2 game
extern int g_10777d28;                              // kind of game
extern int g_10777d30;
extern c_Vector3 g_10778178;                        // camera position
extern int g_107792a4;
extern s_SC_save g_106b0320;
extern float g_10779138, g_1077913c, g_10779140;
extern int g_106ad6c8;
extern int g_10777fbc;
extern s_GAM_13e050 g_107965d8;
extern s_GAM_d2dd0 g_106b4570;
extern c_GAM_spwiz g_106c90d8;
extern s_SC_dc440 g_10718a60;
extern int g_1077812c;
extern int g_107cfc54;
extern float g_1020dc14;
extern s_GAM_1c7 g_108029e8;
extern c_GAM_levInfo g_106c4e10;
extern c_GAM_hgrps g_106a2cb0;
extern s_NOD *g_1022fc90;
extern int g_106a2c38;
extern char g_10778474[];                           // directory of the level
extern char g_106aa2d0[];                           // grass file
extern void *g_1071ba94;
extern c_GAM_pair2 g_108125f0;
extern s_GAM_HackLog g_106ae208;
extern char g_10778340[];                           // window title

void ED_AfterSave();                                // 0x10068090
void GAM_FindNorth();                               // 0x1011e110
void GAM_1014b580(int v);                           // 0x1014b580
int GNET_GAM_Create(s_GAM_host86 *p);               // 0x1014d840
int GAM_JoinLocal(t_NetGameInit *g);                // 0x1014d1c0
void GAM_Free3buf(s_GAM_3buf *s);                   // 0x1014d160
int GAM_1014ff40(void *m, int b, int skip);         // 0x1014ff40
void GAM_LoadShadowIni();                           // 0x101b6b00
void GAM_BuildStaticBounds();                       // 0x10079f80
void GAM_BuildOct();                                // 0x10079b80
void GAM_BuildOct(int a);                           // 0x10079b90
void GAM_100cf690();                                // 0x100cf690
void GAM_100cf6d0();                                // 0x100cf6d0
void ED_StoreDyn();                                 // 0x1008aa30
void GNET_NDO_Init(s_NOD *p);                       // 0x10160af0
void GAM_EffSph_Build();                            // 0x10087ca0
void GAM_SndSwInit();                               // 0x1008b990
int GAM_GameplayInit(int load, int force);          // 0x100c8b00
void GAM_Release(int a, int b);                     // 0x1013beb0
void ED_RegisterAllNames(int force);                // 0x1007b060
void GAM_1008bb10();                                // 0x1008bb10
void GAM_100d4b20();                                // 0x100d4b20
void GAM_100d8a80();                                // 0x100d8a80
int GAM_NetTabInit();                               // 0x100c43c0
int GAM_FxScanNodes(s_NOD *n);                      // 0x100c4870
void GAM_LoadMapFpv();                              // 0x101d5120
void GAM_StopAllPhys();                             // 0x100d16e0

// FUNCTION: GAME 0x1013c240
void GAM_ChangeEditor_Game(int force, int game, int phys, int load)
{
    s_COM_GAM_props props;
    props.m_0 = 0;
    switch (g_10777858) {
    case 1: {
        COM_EXCP_SetProc(0, 0xe09c1);
        if (g_10777d28 != 1)
            g_10778178.z += 100000.0f;
        g_107792a4 = 10;
        g_1077748c->V123(0);
        COM_SndExt_PlayerFade_ZeroAll();
        COM_SndExt_PausePlayers();
        ED_AfterSave();
        {
            s_SNDS_WorldParams w;
            SNDS_GetWorldParams(&w);
            w.m_18 = 200.0f;
            if (!game)
                w.m_18 = 0.0f;
            SNDS_SetWorldParams(&w);
        }
        COM_EXCP_SetProc(0, 0xe09c2);
        if (!load)
            g_106b0320.Save();
        g_10779138 = 1.0f;
        g_1077913c = 1.0f;
        g_10779140 = 1.0f;
        COM_EXCP_SetProc(0, 0xe09c3);
        g_106ad6c8 = game == 0;
        COM_EXCP_SetProc(0, 0xe09c4);
        g_10777d30 = 0;
        if (g_10777d28 == 0) {
            g_10777fbc = 8;
            COM_LDR_SetForceLoading(1);
        }
        g_107965d8.Init();
        g_106b4570.Clear0c();
        COM_EXCP_SetProc(0, 0xe09c5);
        COM_INFW_Create();
        COM_INFW_SetText("SpWiz init");
        COM_EXCP_SetProc(0, 0xe09c6);
        g_106c90d8.Reset();
        g_10718a60.Init();
        COM_EXCP_SetProc(0, 0xe09c7);
        g_1077812c = 1;
        GAM_FindNorth();
        COM_EXCP_SetProc(0, 0xe09c8);
        COM_INFW_SetText("Single game server");
        PTC_Release(0);
        COM_EXCP_SetProc(0, 0xe09c9);
        if (game) {
            s_GAM_host86 h;
            memset(&h, 0, sizeof(h));
            strcpy(h.m_0, "single");
            h.m_38 = 0x40;
            h.m_3c = 1;
            GAM_1014b580(2);
            g_107cfc54 = 1;
            if (GNET_GAM_Create(&h)) {
                t_NetGameInit g;
                memset(&g, 0, sizeof(g));
                g.m_1c = 0x40;
                g.m_0 = sizeof(g);
                g.m_8 = "single";
                g.m_c = 0;
                GAM_JoinLocal(&g);
                g.m_8 = 0;
                GAM_Free3buf((s_GAM_3buf *)&g);
                char msg[0x24];
                msg[0] = 0;
                g_1020dc14 = 1.0f;
                GAM_1014ff40(msg, 0, 0);
            } else {
                COM_message("Single player Dedicated server failed");
                COM_INFW_Release();
                return;
            }
        }
        COM_EXCP_SetProc(0, 0xe09ca);
        COM_INFW_SetText("AiWiz init");
        g_108029e8.Init(0.05f);
        COM_EXCP_SetProc(0, 0xe09cb);
        COM_SetGameMode(1);
        COM_EXCP_SetProc(0, 0xe09cc);
        COM_INFW_SetText("Load level bitmap");
        g_106c4e10.Load(7);
        COM_EXCP_SetProc(0, 0xe09cd);
        GAM_LoadShadowIni();
        COM_EXCP_SetProc(0, 0xe09ce);
        COM_INFW_SetText("Init searchway");
        COM_WAY_RecalculateLengths();
        COM_EXCP_SetProc(0, 0xe09cf);
        COM_WP_Build_WPH();
        COM_EXCP_SetProc(0, 0xe09d0);
        COM_INFW_SetText("Optimize hiearchy");
        GAM_BuildStaticBounds();
        COM_EXCP_SetProc(0, 0xe09d1);
        g_106a2cb0.HideBelow(REN_GetVideoOpt()->m_3c);
        COM_EXCP_SetProc(0, 0xe09d2);
        COM_INFW_SetText("Init barrier anims");
        COM_BARANIM_Tree_Create(g_1022fc90);
        COM_EXCP_SetProc(0, 0xe09d3);
        COM_INFW_SetText("Init event tree");
        COM_EVENTS_Tree_Build();
        COM_EXCP_SetProc(0, 0xe09d4);
        GAM_BuildOct();
        COM_EXCP_SetProc(0, 0xe09d5);
        if (phys) {
            COM_INFW_SetText("Init physics");
            COM_EXCP_SetProc(0, 0xe09d6);
            s_PHS_Init p;
            if (!COL_CFaces_GetSceneBound(&p.m_0)) {
                COM_EXCP_SetProc(0, 0xe09d7);
                memset(&p.m_0, 0, sizeof(p.m_0));
            } else
                COM_EXCP_SetProc(0, 0xe09d8);
            p.m_18 = 8;
            PHS_Init(&p);
            COM_EXCP_SetProc(0, 0xe09d9);
        }
        COM_INFW_SetText("Init physic objects");
        COM_EXCP_SetProc(0, 0xe09da);
        if (!load)
            GAM_100cf690();
        else
            GAM_100cf6d0();
        COM_EXCP_SetProc(0, 0xe09db);
        ED_StoreDyn();
        COM_EXCP_SetProc(0, 0xe09dc);
        COM_INFW_SetText("Init network physics");
        GNET_NDO_Init(g_1022fc90);
        COM_EXCP_SetProc(0, 0xe09dd);
        COM_INFW_SetText("Create collisions");
        GAM_BuildOct(g_106a2c38);
        COM_EXCP_SetProc(0, 0xe09de);
        COM_INFW_SetText("Init effsph");
        GAM_EffSph_Build();
        COM_EXCP_SetProc(0, 0xe09df);
        COM_INFW_SetText("Init sndsw");
        GAM_SndSwInit();
        COM_EXCP_SetProc(0, 0xe09e0);
        COM_INFW_SetText("Init gameplay");
        if (!GAM_GameplayInit(load, force)) {
            COM_EXCP_SetProc(0, 0xe09e1);
            COM_INFW_Release();
            COM_EXCP_SetProc(0, 0xe09e2);
            goto release;
        }
        COM_EXCP_SetProc(0, 0xe09e3);
        if (!load && g_107cfc54) {
            COM_EXCP_SetProc(0, 0xe09e4);
            COM_INFW_SetText("Init players");
            ED_RegisterAllNames(force);
        }
        COM_EXCP_SetProc(0, 0xe09e5);
        GAM_1008bb10();
        COM_EXCP_SetProc(0, 0xe09e6);
        COM_INFW_SetText("Init grow");
        GAM_100d4b20();
        COM_INFW_SetText("Init grass");
        {
            char path[260];
            sprintf(path, "%s\\data\\%s", g_10778474, g_106aa2d0);
            g_1071ba94 = COM_GRASS_Create(path, 10000);
        }
        COM_INFW_SetText("Init rain");
        COM_EXCP_SetProc(0, 0xe09e7);
        GAM_100d8a80();
        COM_EXCP_SetProc(0, 0xe09e8);
        GAM_NetTabInit();
        COM_EXCP_SetProc(0, 0xe09e9);
        GAM_FxScanNodes(g_1022fc90);
        COM_EXCP_SetProc(0, 0xe09ea);
        if (!load)
            GAM_LoadMapFpv();
        COM_EXCP_SetProc(0, 0x8c6325);
        COM_BURNLIGHT_Init();
        if (g_1022fc90) {
            COM_INFW_SetText("Init Ladders");
            COM_LADDER_Tree_Create(g_1022fc90);
        }
        SNDS_PreloadSound(PTC_GetSound(199), 1);
        COM_EXCP_SetProc(0, 0xe09ec);
        if (game)
            GAM_StopAllPhys();
        g_108125f0.Clear();
        COM_EXCP_SetProc(0, 0xe09ed);
        g_106ae208.MissionInit();
        COM_EXCP_SetProc(0, 0xe09ee);
        props.m_0 |= 1;
        g_10777858 = 2;
        COM_INFW_Release();
        COM_EXCP_SetProc(0, 0xe09ef);
        break;
    }
    case 2:
    release:
        GAM_Release(1, 1);
        g_10777858 = 1;
        break;
    }
    COM_EXCP_SetProc(0, 0xe09f0);
    REN_Set_COM_GAM_props(&props);
    COM_EXCP_SetProc(0, 0xe09f1);
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
    COM_EXCP_SetProc(0, 0xe09f2);
}
