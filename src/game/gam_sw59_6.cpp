// Main frame of the game: console, menu, game step and drawing.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: float x, y, z; };
struct s_CNS_execommand { int m_00; int _04[11]; };
struct s_REN_VideoOpt { int _00[17]; float m_44; };
struct s_COM_LDR_DownloadInfo;
struct s_COM_Car_Entry;

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) int CNS_GetCommand(s_CNS_execommand *c);
__declspec(dllimport) void CNS_RelCommand(s_CNS_execommand *c);
__declspec(dllimport) int CNS_IsOpen();
__declspec(dllimport) void CNS_Render(float dt);
__declspec(dllimport) void UTXT_SetNrWrite(int a);
__declspec(dllimport) void INP_Check(float t, unsigned long a);
__declspec(dllimport) void COM_LDR_SetForceLoading(int a);
__declspec(dllimport) int COM_LDR_Check(float dt);
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdTxt(char *t);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_RenderDownload(s_COM_LDR_DownloadInfo *i);
__declspec(dllimport) void COM_RenderFacesOverScreen(unsigned long color);
__declspec(dllimport) void COM_SndExt_PlayPlayers();
__declspec(dllimport) void COM_SndExt_PausePlayers();
__declspec(dllimport) void COM_SndExt_PlayerFade_All(float a, float b);
__declspec(dllimport) void COM_SndExt_PlayerFade_SetAll(float v);
__declspec(dllimport) void COM_PROF2_DoTick(float dt);
__declspec(dllimport) void COM_PROF2_Begin(unsigned long a);
__declspec(dllimport) void COM_PROF2_End(unsigned long a);
__declspec(dllimport) void COM_GRASS_SetParams(void *g, float a, float b, float c);
__declspec(dllimport) void COM_CARS_RenderShadow(s_COM_Car_Entry *c);
__declspec(dllimport) void COM_FLRs_Render();
__declspec(dllimport) void COM_SPO_Update();
__declspec(dllimport) void BES_REN_Clear();
__declspec(dllimport) void BES_REN_Render();
__declspec(dllimport) void REN_DB_Update(int a, int b);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();

class c_GAM_drv {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10();
    virtual void V14(); virtual void V18();
    virtual int V1c();                            // +0x1c
    virtual int V20();                            // +0x20
    virtual void V24();
    virtual void Clear(int x, int y, int w, int h, int what, int color, float z);// +0x28
    virtual void V2c(); virtual void V30(); virtual void V34(); virtual void V38();
    virtual unsigned int GetW();                  // +0x3c
    virtual unsigned int GetH();                  // +0x40
    virtual void V44(); virtual void V48();
    virtual void SetTitle(char *s);               // +0x4c
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c(); virtual void V60();
    virtual void V64(); virtual void V68(); virtual void V6c();
    virtual c_Vector3 *GetCam();                  // +0x70
    virtual void V74(); virtual void V78(); virtual void V7c(); virtual void V80(); virtual void V84();
    virtual void V88(); virtual void V8c(); virtual void V90(); virtual void V94(); virtual void V98();
    virtual void V9c(); virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();                           // +0xb4
    virtual void Vb8(); virtual void Vbc(); virtual void Vc0();
    virtual void SetEvtProc(int (*f)(int));       // +0xc4
    virtual void Vc8(); virtual void Vcc(); virtual void Vd0(); virtual void Vd4();
    virtual void Vd8(int a);                      // +0xd8
    virtual void Vdc(); virtual void Ve0(); virtual void Ve4(); virtual void Ve8(); virtual void Vec();
    virtual void Vf0(); virtual void Vf4(); virtual void Vf8();
    virtual void __cdecl Print(float x, float y, int z, float sx, float sy, int color, char *fmt, ...);// +0xfc
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10c(); virtual void V110();
    virtual void V114(); virtual void V118(); virtual void V11c(); virtual void V120(); virtual void V124();
    virtual void V128(int a);                     // +0x128
    virtual void V12c(); virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13c();
    virtual void V140(int a);                     // +0x140
    virtual void V144(); virtual void V148();
    virtual int V14c();                           // +0x14c
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15c(); virtual void V160();
    virtual void V164(); virtual void V168(); virtual void V16c(); virtual void V170(); virtual void V174();
    virtual void V178(); virtual void V17c(); virtual void V180(); virtual void V184(); virtual void V188();
    virtual void V18c(); virtual void V190(); virtual void V194(); virtual void V198(); virtual void V19c();
    virtual void V1a0(); virtual void V1a4(); virtual void V1a8(); virtual void V1ac(); virtual void V1b0();
    virtual void V1b4(); virtual void V1b8(); virtual void V1bc(); virtual void V1c0(); virtual void V1c4();
    virtual void V1c8(); virtual void V1cc(); virtual void V1d0(); virtual void V1d4(); virtual void V1d8();
    virtual void V1dc();
    virtual void V1e0();                          // +0x1e0
    virtual void V1e4();
    virtual int V1e8();                           // +0x1e8
    virtual void V1ec(int a);                     // +0x1ec
    virtual void V1f0(); virtual void V1f4(); virtual void V1f8(); virtual void V1fc(); virtual void V200();
    virtual void V204(); virtual void V208(); virtual void V20c(); virtual void V210(); virtual void V214();
    virtual void V218(); virtual void V21c(); virtual void V220(); virtual void V224(); virtual void V228();
    virtual void V22c(); virtual void V230(); virtual void V234(); virtual void V238();
    virtual void V23c();                          // +0x23c
    virtual void V240();                          // +0x240
    virtual void V244(); virtual void V248(); virtual void V24c(); virtual void V250(); virtual void V254();
    virtual void V258(); virtual void V25c(); virtual void V260(); virtual void V264(); virtual void V268();
    virtual void V26c(); virtual void V270(); virtual void V274(); virtual void V278(); virtual void V27c();
    virtual void V280(); virtual void V284(); virtual void V288(); virtual void V28c(); virtual void V290();
    virtual void V294(); virtual void V298(); virtual void V29c(); virtual void V2a0(); virtual void V2a4();
    virtual void V2a8(); virtual void V2ac();
    virtual void V2b0();                          // +0x2b0
    virtual void V2b4();
    virtual void V2b8();                          // +0x2b8
};
extern c_GAM_drv *g_1077748c;

class c_GAM_player {
public:
    int _00[5];
    int m_14;
    int _18;
    s_COM_Car_Entry *m_1c;
    int _20[0x2a];
    unsigned int m_c8;
};
extern c_GAM_player *g_1080d458;

class c_GAM_mode {
public:
    int Tick(float dt);                             // 0x10134330
    void End()
    {
        if (m_00 != 1 && !m_08) {
            m_08 = 2;
            m_0c = -1.0f;
            m_10 = 0.0f;
        }
    }
    int m_00;
    int m_04;
    int m_08;
    float m_0c;
    float m_10;
};
extern c_GAM_mode g_10777d28;
class c_GAM_timer { public: void Tick(); };         // 0x101498d0
extern c_GAM_timer g_10797dd8;
class c_GAM_SoundScript { public: void SceneInit(); }; // 0x100d1a50
extern c_GAM_SoundScript g_106ad4ac;
class c_GAM_cb { public: void Call(int *e); };      // 0x10112070
extern c_GAM_cb g_1071d050;
class c_GAM_progress { public: void GetNews(unsigned short **title, unsigned short **txt); }; // 0x101d3930
extern c_GAM_progress g_10826d80;
class c_GAM_dlSlot {
public:
    s_COM_LDR_DownloadInfo *Info();                 // 0x1016d580
    int _00[0x88];
};
extern c_GAM_dlSlot g_107ad080[3];

class c_GAM_treeObj {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10();
    virtual void V14(); virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24();
    virtual void V28();
    virtual void Set(int a, int b); // +0x2c
};
struct s_GAM_tree {
    int _00[0x1a];
    unsigned int m_num;             // +0x68
    s_GAM_tree **m_kids;
    int _70[3];
    int m_7c;
    c_GAM_treeObj *m_80;
};
extern s_GAM_tree *g_1022fc90;

extern int g_1020da5c;
extern int g_1054c3bc;
extern int g_1054c434;
extern int g_1054c484;
extern int g_1054d2e4;
extern unsigned int g_106aa320;
extern void *g_1071ba94;
extern float g_10777484;
extern float g_10777488;
extern float g_10777644;
extern int g_107776d0;
extern int g_10777710;
extern float g_10777714;
extern int g_10777728;
extern int g_10777858;
extern float g_10777940[10];
extern float g_1077796c;
extern float g_10777970;
extern float g_10777b78;
extern int g_10777d94;
extern int g_10777f7c;
extern unsigned int g_10777fbc;
extern int g_10777fdc;
extern int g_10778124;
extern int g_1077812c;
extern float g_1077815c;
extern float g_10778160;
extern float g_10778334;
extern char g_10778340[];
extern float g_10778440;
extern float g_1077845c;
extern int g_1077846c;
extern int g_10779090;
extern int g_10779094;
extern int g_107790b8;
extern int g_10779150;
extern int g_10779254;
extern int g_10779260;
extern int g_10779274;
extern int g_10779284;
extern unsigned int g_107792a4;

int GAM_CNS_Exec(s_CNS_execommand *cmd, int a);     // 0x10145830
void GAM_101368c0(float dt);                        // 0x101368c0
void GAM_10131500();                                // 0x10131500
void GAM_1012aca0();                                // 0x1012aca0
int GAM_PushEvt9(int v);                            // 0x101314d0
int GAM_MenuCommand();                              // 0x1013b830
void GAM_MenuShutdown();                            // 0x100e64c0
int GAM_100e5dd0(unsigned int id, int b, int *c, int *d); // 0x100e5dd0
void GAM_RedrawSides();                             // 0x100e6860
void GAM_SetMusicName(const char *s);               // 0x100e6920
void GAM_100ead10(int a, unsigned short *text, unsigned short *cap); // 0x100ead10
void GNET_PROPS_Set_PcSide(int side);               // 0x10162300
void GAM_MainTick();                                // 0x10131f10
void GAM_1080c910_Tick(float t);                    // 0x101b52c0
void GAM_Tree1013bd50(s_GAM_tree *t);               // 0x1013bd50
void GAM_1012be00(float dt);                        // 0x1012be00
void GAM_10116400(c_GAM_player *p, float dt);       // 0x10116400
int GAM_ShowScore();                                // 0x10125ac0
void GAM_PL_UpdateAll();                            // 0x1018eaf0
void ED_Render(int scene);                          // 0x1004e790
void ED_AnimRender(int pass);                       // 0x10086ef0
void ED_RenderBurnAll();                            // 0x1008c260
void GAM_1009b5d0();                                // 0x1009b5d0
int GAM_FxDraw(int grass, int fx);                  // 0x100c44f0
void GAM_100c9530();                                // 0x100c9530
void GAM_RenderGlows();                             // 0x100cc860
void GAM_101d11a0();                                // 0x101d11a0
void GAM_10032c60();                                // 0x10032c60
void GAM_100d44a0(c_GAM_player *p);                 // 0x100d44a0
void GAM_TouchCells(int a);                         // 0x100d4d50
void GAM_100d8d40();                                // 0x100d8d40
void GAM_RenderSpecials();                          // 0x100dd150
void GAM_PL_UpdateTransforms(int a);                // 0x1018eb40
void GAM_PL_Func_1018ec00();                        // 0x1018ec00
void GAM_PL_CurPlayer_1018d770();                   // 0x1018ec70
void GAM_101aeba0(int a, int b);                    // 0x101aeba0
void GAM_DrawDrops(int pass);                       // 0x101c5370
void GAM_CryptDefinitions();                        // 0x10003180
void GAM_ReportMods(char *out);                     // 0x1013ac60
int GAM_1016d660(int *out);                         // 0x1016d660
void GAM_DrawFull();                                // 0x1011e420
void GAM_1012e880(float dt);                        // 0x1012e880

// STUB: GAME 0x10136b10 registers
int GAM_DoTick(int active, int *quit)
{
    if (g_10777fdc) {
        g_10777fdc = 0;
        *quit = 1;
        return 1;
    }
    g_107790b8 = active;
    if (active || g_10777d28.m_00 == 1 || g_10777858 == 1 || g_10777858 == 6)
        g_10779150 = 1;
    else
        g_10779150 = 0;
    g_10777488 = (float)g_1077748c->GetW();
    g_10777484 = (float)g_1077748c->GetH();
    s_CNS_execommand cmd;
    if (CNS_GetCommand(&cmd)) {
        if (!GAM_CNS_Exec(&cmd, 0))
            COM_message("GAM_CNS_Process() : unprocessed command: %d", cmd.m_00);
        CNS_RelCommand(&cmd);
    }
    COM_EXCP_SetProc(0, 0xa);
    GAM_101368c0(g_10777714);
    g_10797dd8.Tick();
    GAM_10131500();
    UTXT_SetNrWrite(g_1054c484);
    GAM_1012aca0();
    if (g_10777fbc > 0) {
        g_10777fbc--;
        if (g_10777fbc == 0) {
            int ev;
            COM_LDR_SetForceLoading(0);
            g_1077748c->GetCam();
            COM_SndExt_PlayPlayers();
            COM_SndExt_PlayerFade_All(0.5f, 1.0f);
            g_106ad4ac.SceneInit();
            g_1077748c->SetEvtProc(GAM_PushEvt9);
            ev = 10;
            g_1071d050.Call(&ev);
        }
        if (g_10777714 >= 0.0001f)
            g_10777714 = 0.0001f;
        if (g_10778160 >= 0.0001f)
            g_10778160 = 0.0001f;
    }
    COM_PROF2_DoTick(g_10778334);
    int skip = g_10777d28.Tick(g_10777b78) | (g_10777fbc > 2);
    skip |= g_10777f7c;
    COM_EXCP_SetProc(0, 0xb);
    switch (g_10777858) {
    case 0x11:
        switch (g_10779260) {
        case 0x1e:
            g_10777858 = 2;
            GAM_MenuShutdown();
            if (g_1080d458)
                g_1080d458->m_c8 |= 4;
            break;
        case 0x1d:
            g_10777858 = 2;
            GAM_MenuShutdown();
            g_10777d28.End();
            if (g_1080d458)
                g_1080d458->m_c8 |= 4;
            break;
        }
        break;
    case 0x10:
        switch (g_10779260) {
        case 0:
        case 1:
            break;
        case 0x1f:
        case 0x20:
            GNET_PROPS_Set_PcSide(g_10777728);
        default:
            g_10777858 = 2;
            GAM_MenuShutdown();
            break;
        }
        break;
    case 8:
        if (!GAM_MenuCommand()) {
            if (g_10777858 == 8) {
                GAM_MenuShutdown();
                g_10777858 = g_1077846c;
                COM_SndExt_PlayPlayers();
            } else {
                char ver[256];
                unsigned short *title;
                unsigned short *text;
                g_1077846c = g_10777858;
                g_10779260 = (g_10777858 == 2) + 1;
                COM_SndExt_PausePlayers();
                if (g_10777710)
                    strcpy(ver, "Multiplayer demo v1.60");
                else
                    sprintf(ver, "v%d.%02d", (unsigned int)g_1020da5c / 100, (unsigned int)g_1020da5c % 100);
                GAM_SetMusicName(ver);
                GAM_100e5dd0(2, 0, &g_10779260, &g_10777728);
                g_10777858 = 8;
                text = 0;
                title = 0;
                g_10826d80.GetNews(&title, &text);
                if (title || text)
                    GAM_100ead10(0, title, text);
            }
            sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
            g_1077748c->SetTitle(g_10778340);
        }
        break;
    }
    COM_EXCP_SetProc(0, 0xc);
    if (g_107790b8) {
        unsigned long f = 0;
        if (CNS_IsOpen())
            f = 2;
        INP_Check(g_10778334, f);
    }
    if (skip) {
        COM_EXCP_SetProc(0, 0xd);
        GAM_MainTick();
        return 0;
    }
    COM_PROF2_Begin(10);
    COM_EXCP_SetProc(0, 0xe);
    if (g_10777d28.m_00 == 1 && g_10777d94)
        g_1077748c->Clear(0, 0, (int)g_10777488, (int)g_10777484, 3, 0, 1.0f);
    else {
        if (!g_107790b8) {
            COM_EXCP_SetProc(0, 0xd);
            GAM_MainTick();
            return 0;
        }
        g_1077748c->Clear(0, 0, (int)g_10777488, (int)g_10777484, 2, 0, 1.0f);
    }
    COM_PROF2_End(10);
    if (g_10777858 == 8) {
        if (g_10779254) {
            g_10779254--;
            if (g_10779254 == 0)
                g_1077748c->V240();
            else
                g_1077748c->V23c();
        }
        GAM_RedrawSides();
        GAM_1080c910_Tick(g_10777714);
    }
    if (g_10777858 == 0x10) {
        GAM_RedrawSides();
        GAM_1080c910_Tick(g_10777714);
    }
    if (g_10777858 == 0x11)
        GAM_RedrawSides();
    COM_EXCP_SetProc(0, 0xf);
    if ((g_10777d28.m_00 != 1 || !g_10777d94) && g_10777fbc < 3)
        g_1077748c->Vb4();
    g_1077748c->V2b0();
    COM_PROF2_Begin(10);
    g_1077748c->V1c();
    COM_PROF2_End(10);
    g_1077815c += 1.0f;
    g_10777970 += g_10778334;
    if (g_10777970 > 1.0) {
        float fps = g_1077815c / g_10777970;
        g_1077815c = 0.0f;
        g_10777970 = 0.0f;
        g_1077845c = fps;
        for (unsigned int i = 0; i < 9; i++)
            g_10777940[i] = g_10777940[i + 1];
        g_10777940[9] = fps;
        g_1077796c = g_10778440 * 2.0f;
        g_10778440 = 0.0f;
    }
    if (g_107792a4 > 0) {
        g_107792a4--;
        if (g_107792a4 == 0) {
            if (g_1077748c->V1e8()) {
                g_1077748c->V1e0();
                s_GAM_tree *t = g_1022fc90;
                if (t) {
                    if (t->m_7c == 1 && t->m_80)
                        t->m_80->Set(0x21, 0);
                    for (unsigned int i = 0; i < t->m_num; i++)
                        GAM_Tree1013bd50(t->m_kids[i]);
                }
            }
            g_1077748c->V1ec(1);
            COM_SndExt_PlayerFade_SetAll(0.8f);
        }
    } else if (g_10777d28.m_00 == 1 && g_10777d94) {
        if (g_1054c3bc)
            GAM_1012be00(g_10777714);
        GAM_10116400(0, g_10777714);
        GAM_ShowScore();
        GAM_PL_UpdateAll();
    } else {
        g_1077748c->V128(1);
        COM_EXCP_SetProc(0, 0x10);
        switch (g_10777858) {
        case 1:
        case 2:
        case 7: {
            COM_PROF2_Begin(1);
            BES_REN_Clear();
            REN_DB_Update(g_10779090, g_10779094);
            ED_Render(1);
            COM_PROF2_End(1);
            COM_PROF2_Begin(12);
            COM_EXCP_SetProc(0, 0x11);
            GAM_RenderGlows();
            COM_EXCP_SetProc(0, 0x6a5);
            GAM_101d11a0();
            GAM_10032c60();
            COM_PROF2_End(12);
            if (g_10777858 == 2) {
                COM_PROF2_Begin(19);
                GAM_PL_UpdateTransforms(0);
                COM_PROF2_End(19);
                COM_PROF2_Begin(12);
                GAM_DrawDrops(0);
                COM_PROF2_End(12);
            }
            COM_PROF2_Begin(14);
            float mb = g_106aa320 * 0.49f;
            if (mb <= REN_GetVideoOpt()->m_44)
                GAM_TouchCells(1);
            GAM_RenderSpecials();
            COM_GRASS_SetParams(g_1071ba94, 0.5f, 2.5f, 3.0f);
            COM_PROF2_End(14);
            COM_EXCP_SetProc(0, 0x12);
            COM_PROF2_Begin(2);
            COM_EXCP_SetProc(0, 0x709);
            BES_REN_Render();
            COM_EXCP_SetProc(0, 0x70a);
            COM_PROF2_End(2);
            if (g_10777858 == 1)
                GAM_1009b5d0();
            if (g_10777858 == 2) {
                COM_PROF2_Begin(31);
                COM_EXCP_SetProc(0, 0x70b);
                GAM_FxDraw(0, 1);
                COM_EXCP_SetProc(0, 0x70c);
                COM_PROF2_End(31);
            }
            COM_PROF2_Begin(12);
            if (g_10777858 == 2) {
                COM_EXCP_SetProc(0, 0x70d);
                GAM_100c9530();
                COM_EXCP_SetProc(0, 0x70e);
            }
            COM_PROF2_End(12);
            COM_PROF2_Begin(15);
            COM_EXCP_SetProc(0, 0x713);
            GAM_100d8d40();
            COM_EXCP_SetProc(0, 0x714);
            COM_PROF2_End(15);
            COM_PROF2_Begin(12);
            COM_EXCP_SetProc(0, 0x718);
            if (g_10778124 != 3)
                GAM_100d44a0(0);
            else
                GAM_100d44a0(g_1080d458);
            COM_EXCP_SetProc(0, 0x719);
            COM_PROF2_End(12);
            COM_EXCP_SetProc(0, 0x13);
            if (g_10777858 == 2) {
                COM_PROF2_Begin(19);
                COM_PROF2_End(19);
                COM_PROF2_Begin(12);
                GAM_DrawDrops(1);
                COM_PROF2_End(12);
                COM_PROF2_Begin(13);
                GAM_PL_Func_1018ec00();
                COM_PROF2_End(13);
                COM_PROF2_Begin(30);
                if (g_1080d458 && g_1080d458->m_14 == 1 && g_10778124 == 3)
                    COM_CARS_RenderShadow(g_1080d458->m_1c);
                else
                    COM_CARS_RenderShadow(0);
                COM_PROF2_End(30);
                if (g_1054d2e4)
                    ED_RenderBurnAll();
            }
            COM_PROF2_Begin(17);
            ED_Render(0);
            COM_PROF2_End(17);
            COM_PROF2_Begin(16);
            int old = g_1077748c->V14c();
            g_1077748c->V140(0);
            COM_EXCP_SetProc(0, 0x14);
            g_1077748c->V128(1);
            COM_FLRs_Render();
            COM_PROF2_End(16);
            g_1077748c->Vd8(old);
            GAM_101aeba0(0, 1);
            COM_EXCP_SetProc(0, 0x15);
            if (g_10777858 == 2) {
                COM_PROF2_Begin(18);
                COM_EXCP_SetProc(0, 0xd2);
                if (g_1080d458 && g_10778124 == 3 && g_1077812c && !g_107776d0)
                    GAM_10116400(g_1080d458, g_10777714);
                else
                    GAM_10116400(0, g_10777714);
                COM_PROF2_End(18);
                COM_PROF2_Begin(12);
                COM_EXCP_SetProc(0, 0xd3);
                GAM_CryptDefinitions();
                COM_EXCP_SetProc(0, 0xd4);
                GAM_PL_CurPlayer_1018d770();
                COM_PROF2_End(12);
            } else
                GAM_10116400(0, g_10777714);
            COM_EXCP_SetProc(0, 0xd5);
            g_1077748c->V2b8();
            break;
        }
        case 3:
            BES_REN_Clear();
            REN_DB_Update(g_10779090, g_10779094);
            ED_Render(1);
            BES_REN_Render();
            g_1077748c->V140(0);
            g_1077748c->Vd8(0);
            break;
        case 6:
            BES_REN_Clear();
            ED_AnimRender(1);
            BES_REN_Render();
            ED_AnimRender(0);
            break;
        }
        COM_EXCP_SetProc(0, 0x1e);
        COM_PROF2_Begin(17);
        if (g_1054c434)
            GAM_ReportMods(0);
        COM_PROF2_End(17);
        if (g_10779284)
            g_1077748c->Print(5.0f, 15.0f, 1, 1.0f, 1.0f, -1, "fps: %3.1f   coord: %2.1f / %2.1f", g_1077845c,
                              g_1077748c->GetCam()->x, g_1077748c->GetCam()->y);
    }
    COM_EXCP_SetProc(0, 0x1f);
    switch (g_10779274) {
    default:
        COM_LDR_Check(g_10777714);
        break;
    case 1:
        if (!COM_LDR_Check(g_10777714)) {
            g_10777644 += g_10777714;
            if (g_10777644 >= 1.5f) {
                g_10779274 = 0;
                COM_LDR_Reinit(0, 0);
            } else {
                COM_LDR_UpdTxt("Starting game ...");
                if (g_10777644 <= 0.0f)
                    COM_RenderFacesOverScreen(0xff000000);
                else if (g_10777644 < 1.0f)
                    COM_RenderFacesOverScreen((unsigned long)((1.0f - g_10777644) * 255.0f) << 24);
                unsigned long a;
                if (g_10777644 < 0.5f)
                    a = 255;
                else
                    a = (unsigned long)((1.5f - g_10777644) * 255.0f);
                COM_LDR_UpdAlpha(a);
            }
        }
        break;
    }
    int slot;
    if (GAM_1016d660(&slot))
        COM_LDR_RenderDownload(g_107ad080[slot].Info());
    COM_PROF2_Begin(12);
    COM_EXCP_SetProc(0, 0x20);
    if (g_1080d458 && (g_1080d458->m_c8 & 0x20000) && g_10777858 == 2)
        GAM_DrawFull();
    if (CNS_IsOpen())
        CNS_Render(g_10778334);
    COM_PROF2_End(12);
    COM_PROF2_Begin(10);
    g_1077748c->V20();
    COM_PROF2_End(10);
    COM_EXCP_SetProc(0, 0x21);
    GAM_MainTick();
    COM_EXCP_SetProc(0, 0x22);
    if (g_10777858 == 2)
        GAM_1012e880(g_10777714);
    else
        GAM_1012e880(0.0f);
    COM_EXCP_SetProc(0, 0x23);
    COM_SPO_Update();
    return 1;
}
