// Script API (SC_*) functions implemented in game.dll.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <logs.h>
#include "gam_player.h"
#include "gam_plscript.h"
#include "sc_types.h"

#define SC_GLOBALS 0x1000

// GLOBAL: GAME 0x1080d5e0
float g_scFloats[SC_GLOBALS];

// GLOBAL: GAME 0x108115e0
char g_scFloatWatch[SC_GLOBALS];

void SC_101627f0(unsigned int id);                  // 0x101627f0

// FUNCTION: GAME 0x101b8c30
void SC_sgf(unsigned int id, float v)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return;
    }
    g_scFloats[id] = v;
    if (g_scFloatWatch[id])
        SC_101627f0(id);
}

// FUNCTION: GAME 0x101b8c80
float SC_ggf(unsigned int id)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return 0.0f;
    }
    return g_scFloats[id];
}

// FUNCTION: GAME 0x101b8c70
void SC_MP_Gvar_SetSynchro(unsigned int id) { g_scFloatWatch[id] = 1; }

// FUNCTION: GAME 0x101b8cb0
void SC_ZeroMem(void *p, unsigned int size) { memset(p, 0, size); }

// FUNCTION: GAME 0x101b8ff0
float SC_sqrt(float x) { return (float)sqrt(x); }

// FUNCTION: GAME 0x101b9000
float SC_fmod(float a, float b) { return (float)fmod(a, b); }

// FUNCTION: GAME 0x101b9010
float SC_sin(float x) { return (float)sin(x); }

// FUNCTION: GAME 0x101b9020
float SC_cos(float x) { return (float)cos(x); }

// FUNCTION: GAME 0x101b9030
float SC_atan2(float y, float x) { return (float)atan2(y, x); }

// FUNCTION: GAME 0x101b9080
s_GAM_PL_10c *SC_PC_Get()
{
    if (!g_curPlayer)
        return NULL;
    return g_curPlayer->m_10c;
}

// FUNCTION: GAME 0x101b90a0
void SC_PC_SetControl(int v) { g_10778120.m_0c = v; }

// FUNCTION: GAME 0x101b9270
float SC_PC_PlayFpvAnim(int a) { return g_10803618.Func_101ad300(a, 0, 0, 0); }

// FUNCTION: GAME 0x101b92b0
int SC_PC_PlayFpvLooped(int a) { return g_10803618.Func_101ad490(a); }

// FUNCTION: GAME 0x101b9370
int SC_KeyJustPressed(unsigned long key) { return INP_GetKeyJustPressed(key); }

// FUNCTION: GAME 0x101b9380
int SC_KeyPressed(unsigned long key) { return INP_GetKey(key); }

// FUNCTION: GAME 0x101b9390
int SC_MissionCompleted() { return g_10777d28.Func_10136670(0); }

// FUNCTION: GAME 0x101b93a0
int SC_MissionFailed() { return g_10777d28.Func_101366e0(0); }

// FUNCTION: GAME 0x101b93e0
int SC_MissionDone() { return g_10777d28.Func_10136800(); }

// FUNCTION: GAME 0x101b93f0
int SC_TheEnd() { return g_10777d28.Func_101366b0(); }

void GAM_1011a8b0();                                // 0x1011a8b0
void GAM_1011a8f0();                                // 0x1011a8f0
void GAM_1011a960();                                // 0x1011a960
void GAM_1011a9a0();                                // 0x1011a9a0
void GAM_1011aa00(int a);                            // 0x1011aa00
void GAM_1011aa20(int a);                            // 0x1011aa20
int GAM_101d0ae0(int a);                            // 0x101d0ae0
int SC_SetViewAnimEx(int a, int b, int c, int d, int e); // 0x101b9400

class c_GAM_1083010c {
public:
    int Func_101c5790(int a);                       // 0x101c5790
};

// GLOBAL: GAME 0x10777350
int g_10777350;
// GLOBAL: GAME 0x10777354
int g_10777354;
// GLOBAL: GAME 0x10777358
int g_10777358;
// GLOBAL: GAME 0x106b451c
int g_106b451c;
// GLOBAL: GAME 0x106ae198
int g_106ae198;
// GLOBAL: GAME 0x1083010c
c_GAM_1083010c *g_1083010c;
// GLOBAL: GAME 0x10213994
char g_10213994[] = "Use SC_Wtxt";

// FUNCTION: GAME 0x101b96f0
void SC_RadioBatch_Begin() { GAM_1011a8b0(); }

// FUNCTION: GAME 0x101b9700
void SC_RadioBatch_End() { GAM_1011a8f0(); }

// FUNCTION: GAME 0x101b9710
void SC_RadistBatch_Begin() { GAM_1011a960(); }

// FUNCTION: GAME 0x101b9720
void SC_RadistBatch_End() { GAM_1011a9a0(); }

// FUNCTION: GAME 0x101b9730
void SC_RadioSet2D(int v) { g_10777350 = v; }

// FUNCTION: GAME 0x101b9740
void SC_RadioSet3DButDistanceLimit(int v) { g_10777358 = v; }

// FUNCTION: GAME 0x101b9750
void SC_SpeechSet3Dto3Dincamera(int v) { g_10777354 = v; }

// FUNCTION: GAME 0x101b9760
void SC_RadioBreak_Set(int a) { GAM_1011aa00(a); }

// FUNCTION: GAME 0x101b9770
void SC_RadioBreak_Get(int a) { GAM_1011aa20(a); }

// FUNCTION: GAME 0x101b9780
void SC_RadioSetDist(int v) { g_106b451c = v; }

// FUNCTION: GAME 0x101b9820
void SC_ArtillerySupport(int v) { g_106ae198 = v; }

// FUNCTION: GAME 0x101b9850
int SC_SetMapFpvModel(int a) { return g_1083010c->Func_101c5790(a); }

// FUNCTION: GAME 0x101b9870
int SC_MWP_Create(int a) { return GAM_101d0ae0(a); }

// FUNCTION: GAME 0x101b9c40
char *SC_Utxt() { return g_10213994; }

// FUNCTION: GAME 0x101b9c50
unsigned short *SC_Wtxt(unsigned long id) { return WTXT_Get(id); }

struct s_SC_9fd0 {
    unsigned char _00[0x28];
    int m_28;                       // +0x28
};

// FUNCTION: GAME 0x101b9fd0
int *SC_P_GetName(s_SC_9fd0 *p)
{
    if (!p)
        return NULL;
    return &p->m_28;
}

// FUNCTION: GAME 0x101b9290
float SC_PC_PlayFpvAnim2(int a, int b, int c, int d) { return g_10803618.Func_101ad300(a, b, c, d); }

// FUNCTION: GAME 0x101b9500
int SC_SetViewAnim(int a, int b, int c, int d) { return SC_SetViewAnimEx(a, b, c, d, 0); }

// FUNCTION: GAME 0x101b8f70
float SC_VectorLen(c_Vector3 *v) { return v->Length(); }

// FUNCTION: GAME 0x101b8fa0
float SC_VectorLen2(c_Vector3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

// FUNCTION: GAME 0x101b8fd0
float SC_rndf(float max) { return (rand() * (2.0f / 32767.0f) - 1.0f) * max; }

// FUNCTION: GAME 0x101b9c00
int SC_PreloadSound(unsigned long id, int a) { return SNDS_PreloadSound(id, a); }

// FUNCTION: GAME 0x101b9c20
void SC_FadeSoundPlayer(unsigned long a, float b, float c) { COM_SndExt_PlayerFade_Set(a, 0, b, c); }

// FUNCTION: GAME 0x101b9540
s_EFF *SC_CreatePtc(unsigned long id, c_Vector3 *pos) { return PTC_Create_Static(id, pos, 1.0f, 1.0f); }

// GLOBAL: GAME 0x106b4580
s_SC_BombInfo g_106b4580;

// FUNCTION: GAME 0x101b9830
void SC_SetBombInfo(s_SC_BombInfo *p) { g_106b4580 = *p; }

// GLOBAL: GAME 0x107790e8
s_SC_MissionSave g_107790e8;

// FUNCTION: GAME 0x101b9790
void SC_MissionSave(s_SC_MissionSave *p) { g_107790e8 = *p; }

void GAM_100c4490(int a);                           // 0x100c4490
int GAM_100c4430(void *p, int b);                   // 0x100c4430
int GAM_101aa1d0(int a, int b);                     // 0x101aa1d0
void GAM_10115f10(int a);                           // 0x10115f10

struct s_SC_obj0c {
    unsigned char _00[0xc];
    int m_0c;                       // +0x0c
};

struct s_SC_2f68 {
    void Func_101634e0(int a, int b);               // 0x101634e0
    int Func_10157640(int a);                       // 0x10157640

    int m_00;                       // +0x00
    unsigned long _04;
    unsigned long _08;
    unsigned int m_0c;              // +0x0c
    int m_10;                       // +0x10
    int m_14;                       // +0x14
    unsigned char _0018[0x2d64];
    int m_2d7c;                     // +0x2d7c
    unsigned char _2d80[0x8];
    int m_2d88;                     // +0x2d88
    unsigned char _2d8c[0xc];
    int *m_2d98;                    // +0x2d98
    unsigned char _2d9c[0x1cc];
    int m_2f68;                     // +0x2f68
    int m_2f6c;                     // +0x2f6c
    int m_2f70;                     // +0x2f70
};

// GLOBAL: GAME 0x10777fd0
int g_10777fd0;
// GLOBAL: GAME 0x10777330
int g_10777330;
// GLOBAL: GAME 0x10800a4c
float g_10800a4c;
// GLOBAL: GAME 0x10800a54
float g_10800a54;
// GLOBAL: GAME 0x107cfc4c
int g_107cfc4c;
// GLOBAL: GAME 0x107cfc50
int g_107cfc50;
// GLOBAL: GAME 0x107c0f44
unsigned int g_107c0f44;
// GLOBAL: GAME 0x10777d90
int g_10777d90;

// FUNCTION: GAME 0x101bf1a0
void SC_EnableQuickSave(int v) { g_10777fd0 = v == 0; }

// FUNCTION: GAME 0x101bf210
void SC_Fauna_DoSoundAlert(int a) { GAM_100c4490(a); }

// FUNCTION: GAME 0x101bf220
int SC_Fauna_KillThemAll(s_SC_obj0c *p) { return GAM_100c4430(p, p->m_0c); }

// FUNCTION: GAME 0x101bf240
c_COM_Car *SC_CAR_Create(s_NOD *nod, s_SC_Car_Init *init) { return COM_Car_Create(nod, init); }

// FUNCTION: GAME 0x101bf4e0
int SC_MP_P_GetClass(s_SC_2f68 *p) { return p->m_2f68; }

// FUNCTION: GAME 0x101bf4f0
int SC_MP_P_GetAfterRecoverClass(s_SC_2f68 *p) { return p->m_2f6c; }

// FUNCTION: GAME 0x101bf500
int SC_MP_AddPlayerScript(int a) { return GAM_101aa1d0(a, 0); }

// FUNCTION: GAME 0x101bf8d0
void SC_SetCommandMenu(int v) { g_10777330 = v; }

// FUNCTION: GAME 0x101bf8e0
float SC_GetVisibility() { return g_10800a4c; }

// FUNCTION: GAME 0x101bf8f0
float SC_GetPCZoom() { return g_10800a54; }

// FUNCTION: GAME 0x101bfc80
void SC_MP_SetInstantRecovery(int v) { g_107cfc4c = v; }

// FUNCTION: GAME 0x101bfc90
void SC_MP_SetItemsNoDisappear(int v) { g_107cfc50 = v; }

// FUNCTION: GAME 0x101bfb10
void SC_GameInfoW(int a) { GAM_10115f10(a); }

// FUNCTION: GAME 0x101bfbe0
int SC_MP_GetHandleofPl(int *p)
{
    if (!p)
        return 0;
    return *p;
}

// FUNCTION: GAME 0x101bffe0
int SC_MP_GetAmmoBoxesEnabled() { return (g_107c0f44 >> 4) & 1; }

// FUNCTION: GAME 0x101bfee0
int SC_MP_SRV_GetAutoTeamBalance() { return g_10777d90; }

struct s_REN_VideoOpt {
    unsigned long _00;
    int m_04;                       // +0x04
};

class c_GAM_10797de0 {
public:
    int Func_1013f030(int a, int b);                // 0x1013f030
};

int GAM_100d9da0(int a, int b);                     // 0x100d9da0

// GLOBAL: GAME 0x107cfc54
int g_107cfc54;
// GLOBAL: GAME 0x1020dc10
int g_1020dc10;
// GLOBAL: GAME 0x107ad074
int g_107ad074;
// GLOBAL: GAME 0x107cfc58
int g_107cfc58;
// GLOBAL: GAME 0x1080d468
int g_1080d468;
// GLOBAL: GAME 0x10779294
int g_10779294;
// GLOBAL: GAME 0x10777fc0
int g_10777fc0;
// GLOBAL: GAME 0x10777fc4
int g_10777fc4;
// GLOBAL: GAME 0x10777fc8
int g_10777fc8;
// GLOBAL: GAME 0x10797de0
c_GAM_10797de0 g_10797de0;

// FUNCTION: GAME 0x101bfca0
void SC_MP_EnableBotsFromScene(int v) { g_107cfc54 = v; }

// FUNCTION: GAME 0x101bfcb0
void SC_MP_SetChooseValidSides(int v) { g_1020dc10 = v; }

// FUNCTION: GAME 0x101bfcc0
void SC_MP_EnableC4weapon(int v) { g_107ad074 = v; }

// FUNCTION: GAME 0x101bfcd0
int SC_MP_LoadNextMap() { return g_10777d28.Func_10135c40(1, 0xff); }

// FUNCTION: GAME 0x101bfcf0
void SC_MP_SetTeamGame(int v) { g_107cfc58 = v; }

// FUNCTION: GAME 0x101bfd00
void SC_Ai_SetShootOnHeardEnemyColTest(int v) { g_1080d468 = v; }

// FUNCTION: GAME 0x101bfd10
void SC_SetMovieBorders(int v) { g_10779294 = v; }

// FUNCTION: GAME 0x101bfd20
void SC_EnableBloodWhenHit(int v) { g_10777fc0 = v == 0; }

// FUNCTION: GAME 0x101bfde0
void SC_EnableCharacterLOD(int v) { REN_GetVideoOpt()->m_04 = v; }

// FUNCTION: GAME 0x101bfe20
void SC_PC_EnableHitByAllies(int v) { g_10777fc4 = v == 0; }

// FUNCTION: GAME 0x101bfe40
void SC_PC_EnablePickup(int v) { g_10777fc8 = v; }

// FUNCTION: GAME 0x101bf260
void SC_CAR_WheelAdd(c_COM_Car *car, s_NOD *nod, s_SC_Car_AddWheel *w) { COM_CAR_WheelAdd(car, nod, w); }

// FUNCTION: GAME 0x101bf280
void SC_CAR_EntryAdd(c_COM_Car *car, s_SC_Car_AddEntry *e) { COM_CAR_EntryAdd(car, e); }

// FUNCTION: GAME 0x101bf2c0
c_COM_Ship *SC_SHIP_Create(s_NOD *nod, s_SC_Ship_Init *init, s_SC_PHS_IWantToFloat *f) { return COM_Ship_Create(nod, init, f); }

// FUNCTION: GAME 0x101bf2e0
void SC_SHIP_EntryAdd(c_COM_Ship *ship, s_SC_Car_AddEntry *e) { COM_SHIP_EntryAdd(ship, e); }

// FUNCTION: GAME 0x101bf6d0
int SC_MP_EndRule_SetTimeLeft(int a, int b) { return g_10797de0.Func_1013f030(a, b); }

// FUNCTION: GAME 0x101bf7a0
int SC_SphereIsVisible(s_sphere *s) { return REN_sphere_visible(s); }

// FUNCTION: GAME 0x101bf860
int SC_PreloadBES(int a, int b) { return GAM_100d9da0(a, b); }

extern unsigned int g_difficulty;
void GAM_10165480(const char *name);                // 0x10165480
int GAM_10165650(void *a, int b, int c, int d);     // 0x10165650
int GAM_1011df90(int a, int b);                     // 0x1011df90

class c_GAM_107bdcd4 {
public:
    int Func_1014f350(int a, int b);                // 0x1014f350
};

// GLOBAL: GAME 0x107bdcd4
c_GAM_107bdcd4 g_107bdcd4;

struct s_SC_2d98 {
    unsigned char _0000[0x14];
    int m_14;                       // +0x14
    unsigned char _0018[0x2d80];
    int *m_2d98;                    // +0x2d98
};

// GLOBAL: GAME 0x107c0be8
s_SC_MP_SRV_settings g_107c0be8;

// GLOBAL: GAME 0x106b45b0
s_SC_DebriefInfo g_106b45b0;

struct s_SC_flags58 {
    unsigned char _00[0x58];
    unsigned int m_58;              // +0x58
};

// FUNCTION: GAME 0x101bf2a0
void SC_CAR_SetAirResistance(c_COM_Car *car, float a, float b, float c) { COM_CAR_SetAirResistance(car, a, b, c); }

// FUNCTION: GAME 0x101bf300
c_COM_Heli *SC_HELI_Create(s_NOD *nod, s_SC_Heli_Init *init) { return COM_HELI_Create(nod, init); }

// FUNCTION: GAME 0x101bf320
void SC_HELI_EntryAdd(c_COM_Heli *heli, s_SC_Car_AddEntry *e) { COM_HELI_EntryAdd(heli, e); }

// FUNCTION: GAME 0x101bf470
int SC_MP_RestartMission()
{
    GAM_10165480("SC_MP_RestartMission");
    return g_10777d28.Func_10135ba0();
}

// FUNCTION: GAME 0x101bf4c0
int SC_MP_P_GetAfterRecoverSide(s_SC_2d98 *p)
{
    if (p->m_2d98)
        return *p->m_2d98;
    return p->m_14;
}

// FUNCTION: GAME 0x101bf6f0
void SC_MP_GetSRVsettings(s_SC_MP_SRV_settings *out) { *out = g_107c0be8; }

// FUNCTION: GAME 0x101bf710
int SC_MP_SRV_P_SetSideClass(void *a, int b, int c)
{
    if (!a)
        return 0;
    return GAM_10165650(a, b, c, 1);
}

// FUNCTION: GAME 0x101bf830
void SC_MakeBurning(s_sphere *s)
{
    if (g_10777d28.m_00 == 0) {
        COM_BURN_List_TryToIgnite(s, 0);
        GAM_PL_ProximityCheck(s);
    }
}

// FUNCTION: GAME 0x101bf930
int SC_FadeTo(int a, int b) { return GAM_1011df90(a, b); }

// FUNCTION: GAME 0x101bf950
void SC_Debrief_Clear() { memset(&g_106b45b0, 0, sizeof(g_106b45b0)); }

// FUNCTION: GAME 0x101bfac0
void SC_Debrief_Get(s_SC_DebriefInfo *out)
{
    g_106b45b0.difficulty = g_difficulty;
    *out = g_106b45b0;
}

// FUNCTION: GAME 0x101bfbf0
unsigned long SC_MP_GetPlofHandle(void *pl)
{
    if (!pl)
        return 0;
    return GAM_1014b590(pl);
}

// FUNCTION: GAME 0x101bfc10
void SC_MP_SRV_P_SetObtainedDamageMult(s_SC_2f68 *p, int v)
{
    if (p)
        p->m_2f70 = v;
}

// FUNCTION: GAME 0x101bfc60
int SC_MP_ScriptMessage(int a, int b) { return g_107bdcd4.Func_1014f350(a, b); }

// FUNCTION: GAME 0x101bfdf0
void SC_EnableObjectScriptWhileUnipage(s_SC_flags58 *p, int on)
{
    if (on)
        p->m_58 |= 0x200000;
    else
        p->m_58 &= ~0x200000;
}

int GAM_10089f30(int a, void *b, void *c);          // 0x10089f30

struct s_SC_obj08 {
    unsigned char _00[0x8];
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
};

// GLOBAL: GAME 0x10777fb8
int g_10777fb8;
// GLOBAL: GAME 0x1082ba9c
unsigned int g_1082ba9c;
// GLOBAL: GAME 0x10777324
int g_10777324;
// GLOBAL: GAME 0x10777fcc
int g_10777fcc;

// FUNCTION: GAME 0x101bd240
void SC_StorySkipEnable(int v) { g_10777fb8 = v; }

// FUNCTION: GAME 0x101bd250
int SC_NET_FillRecover(s_SC_obj08 *a, int b) { return GAM_10089f30(b, a, &a->m_0c); }

// FUNCTION: GAME 0x101bd490
unsigned int SC_GetQFStep() { return g_1082ba9c; }

// FUNCTION: GAME 0x101bd4a0
void SC_DisplayBinocular(int v) { g_10777324 = v; }

// FUNCTION: GAME 0x101bd4b0
void SC_DeathCamera_Enable(int v) { g_10777fcc = v == 0; }

// FUNCTION: GAME 0x101bd7b0
void SC_SND_SetHearableRatio(float r) { SNDS_SetHearableRatio(r); }

// FUNCTION: GAME 0x101bd7c0
void SC_SND_PlayMusic(unsigned long id) { COM_message("SC_SND_PlayMusic(%d) is obsolete ! remove it !", id); }

// FUNCTION: GAME 0x101bd7e0
void SC_SND_MusicPlay(unsigned long a, unsigned long b) { SNDS_Music_Play(a, b, (void *)1); }

// FUNCTION: GAME 0x101bd800
void SC_SND_MusicStop(unsigned long a) { SNDS_Music_Stop(a); }

// FUNCTION: GAME 0x101bd810
void SC_SND_MusicStopFade(unsigned long a, unsigned long b) { SNDS_Music_StopFade(a, b); }

// FUNCTION: GAME 0x101bd870
int *SC_NOD_GetName(s_SC_obj08 *p) { return &p->m_08; }

// FUNCTION: GAME 0x101bcbc0
void SC_Ai_SetFormationType() { COM_message("SC_Ai_SetFormationType"); }

// FUNCTION: GAME 0x101bcbd0
void SC_Ai_SetFormationSize() { COM_message("SC_Ai_SetFormationSize"); }

// FUNCTION: GAME 0x101bcec0
s_COM_wp_blocker *SC_Ai_Blocker_Add(void *p) { return COM_WP_Blocker_Create(4, p); }

// FUNCTION: GAME 0x101bcee0
void SC_Ai_Blocker_Remove(s_COM_wp_blocker *b) { COM_WP_Blocker_Release(b); }

// FUNCTION: GAME 0x101bcf80
int SC_GetWp(int a, void *b) { return GAM_10089f30(a, b, NULL); }

void GAM_10161ad0(void *a);                         // 0x10161ad0
void GAM_100cc760(void *a, int b, int c);           // 0x100cc760
int GAM_101c24a0(int a, int b, int c, int d);       // 0x101c24a0
int SC_Ai_SetBattleModeExt(int a, int b, int c, int d);        // 0x101bc920

class c_GAM_106ad4b8 {
public:
    int Func_100c5030(int a, int b);                // 0x100c5030
};
// GLOBAL: GAME 0x106ad4b8
c_GAM_106ad4b8 g_106ad4b8;

class c_GAM_10826d80 {
public:
    void Func_101d38c0();                           // 0x101d38c0
};
// GLOBAL: GAME 0x10826d80
c_GAM_10826d80 g_10826d80;

// SIZE 0x1c
class c_GAM_106ae080 {
public:
    int Func_100c6dd0(int a);                       // 0x100c6dd0
    int Func_100c6f10(int *a);                      // 0x100c6f10

    unsigned long d[7];
};
// GLOBAL: GAME 0x106ae080
c_GAM_106ae080 g_106ae080[1];

struct s_SC_plHandle {
    unsigned char _00[0xf4];
    c_GAM_player *m_pl;             // +0xf4
};

// FUNCTION: GAME 0x101bd200
void SC_SRV_Item_Release(void *a)
{
    GAM_10161ad0(a);
    GAM_100cc760(a, 0, 0);
}

// FUNCTION: GAME 0x101bd220
int SC_LevScr_Event(int a, int b) { return g_106ad4b8.Func_100c5030(a, b); }

// FUNCTION: GAME 0x101bd470
void SC_SetQFStep(unsigned int v)
{
    if (v > g_1082ba9c) {
        g_1082ba9c = v;
        g_10826d80.Func_101d38c0();
    }
}

// FUNCTION: GAME 0x101bd4d0
int SC_SND_SetEnvironment(unsigned long a, unsigned long b, float c) { return SNDS_SetEnvironment(a, b, c); }

// FUNCTION: GAME 0x101bd680
int SC_SND_PlaySound2D(unsigned long id) { return SNDS_PlaySound(0, id, NULL, 5, 0, 0xf00, 0, 0); }

// FUNCTION: GAME 0x101bd830
int SC_SND_MusicFadeVolume(unsigned long a, unsigned long b, unsigned long c) { return SNDS_Music_FadeVolume(a, b, c); }

// FUNCTION: GAME 0x101bd850
int SC_SND_CreateCurveSound(int a, int b, int c, int d) { return GAM_101c24a0(a, b, c, d); }

// FUNCTION: GAME 0x101bcff0
int SC_InitSide(int i, int b) { return g_106ae080[i].Func_100c6dd0(b); }

// FUNCTION: GAME 0x101bd010
int SC_InitSideGroup(int *p) { return g_106ae080[*p].Func_100c6f10(p); }

// FUNCTION: GAME 0x101bca30
int SC_Ai_SetBattleMode(int a, int b, int c) { return SC_Ai_SetBattleModeExt(a, b, c, 0); }

// FUNCTION: GAME 0x101bc120
unsigned int SC_P_Ai_GetEnemies(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    return h->m_pl->m_678->m_328;
}

// FUNCTION: GAME 0x101bc140
int SC_P_Ai_GetSureEnemies(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    return h->m_pl->m_678->m_32c;
}

// FUNCTION: GAME 0x101bc220
void SC_P_Ai_StepOutCar(s_SC_plHandle *h)
{
    if (h)
        h->m_pl->m_678->Func_101a4240();
}

// FUNCTION: GAME 0x101bc350
int SC_P_Ai_GetPreferedWeaponSlot(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    return h->m_pl->m_678->m_c6c;
}

// FUNCTION: GAME 0x101bc480
int SC_P_Ai_GetStaticMode(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    return h->m_pl->m_678->m_c70;
}

// FUNCTION: GAME 0x101bc7d0
int SC_P_Ai_GetIgnoreFlags(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    return h->m_pl->m_678->m_320;
}

// FUNCTION: GAME 0x101bc160
void SC_P_Ai_LookAt(s_SC_plHandle *h, c_Vector3 *a)
{
    if (h)
        h->m_pl->m_678->Func_101a4ff0(a);
}

// FUNCTION: GAME 0x101bc180
void SC_P_Ai_EnableSituationUpdate(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Set314(a);
}

// FUNCTION: GAME 0x101bc0b0
void SC_P_Ai_GetProps(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Func_101a4eb0(a);
}

// FUNCTION: GAME 0x101bc0d0
void SC_P_Ai_SetProps(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Func_101a4d10(a);
}

// FUNCTION: GAME 0x101bbff0
void SC_P_Ai_EnableShooting(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Set2b0(a);
}

// FUNCTION: GAME 0x101bc010
void SC_P_Ai_SetMoveMode(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Set304(a);
}

// FUNCTION: GAME 0x101bc030
void SC_P_Ai_SetMovePos(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Set308(a);
}

// FUNCTION: GAME 0x101bc330
void SC_P_Ai_SetPreferedWeaponSlot(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->SetC6c(a);
}

// FUNCTION: GAME 0x101bc520
void SC_P_Ai_Drive(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->m_678->Func_101a4610(a);
}

// FUNCTION: GAME 0x101bc370
void SC_P_Ai_ShootAt(s_SC_plHandle *h, c_Vector3 *a, int b)
{
    if (h)
        h->m_pl->m_678->Func_101a5340(a, b);
}

// FUNCTION: GAME 0x101bc3c0
void SC_P_Ai_HideYourself(s_SC_plHandle *h, int a, int b)
{
    if (h)
        h->m_pl->m_678->Func_101a9df0(a, b);
}

// FUNCTION: GAME 0x101bc090
void SC_P_Ai_Stop(s_SC_plHandle *h)
{
    if (h)
        h->m_pl->m_678->Func_101a38c0();
}

// FUNCTION: GAME 0x101bbfc0
int SC_P_Ai_GetSpecTask(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    s_GAM_PL_678 *ai = h->m_pl->m_678;
    if (!ai)
        return 0;
    return ai->m_1dc;
}

// FUNCTION: GAME 0x101bc3f0
int SC_P_Ai_LookingAt(s_SC_plHandle *h, int a)
{
    if (!h)
        return 0;
    s_GAM_PL_678 *ai = h->m_pl->m_678;
    return ai->Func_101a9f10(a);
}

// FUNCTION: GAME 0x101bc770
void SC_P_Ai_GetEnemyShotAround(s_SC_plHandle *h, int v)
{
    if (h)
        h->m_pl->m_678->m_db4 = v;
}

// FUNCTION: GAME 0x101bc790
void SC_P_Ai_JumpInNextFrame(s_SC_plHandle *h)
{
    if (h)
        h->m_pl->m_c8 |= 0x40000;
}

// FUNCTION: GAME 0x101bc7b0
void SC_P_Ai_SetIgnoreFlags(s_SC_plHandle *h, int v)
{
    if (h)
        h->m_pl->m_678->m_320 = v;
}

// FUNCTION: GAME 0x101bc8b0
void SC_P_Ai_SetMedicIngMaxActiveDist(s_SC_plHandle *h, float v)
{
    s_GAM_PL_678 *ai = h->m_pl->m_678;
    if (ai)
        ai->SetE94Sq(v);
}

// FUNCTION: GAME 0x101bc240
int SC_P_Ai_KnowsAboutPl(s_SC_plHandle *h, s_SC_plHandle *other)
{
    if (!h)
        return 0;
    s_GAM_PL_678 *ai = h->m_pl->m_678;
    return ai->FindPt((int)other->m_pl, NULL);
}

// FUNCTION: GAME 0x101bc300
float SC_P_Ai_GetDanger(s_SC_plHandle *h)
{
    if (!h)
        return 0.0f;
    return h->m_pl->m_678->m_b38;
}

// FUNCTION: GAME 0x101bc410
void SC_P_Ai_ShouldLookAt(s_SC_plHandle *h, int a, int b)
{
    if (h)
        h->m_pl->m_678->Func_101a9fb0(a, b, 0, 10);
}

// FUNCTION: GAME 0x101bc2c0
int SC_P_Ai_GetShooting(s_SC_plHandle *h, int *out)
{
    if (!h)
        return 0;
    *out = h->m_pl->m_678->m_c68;
    return h->m_pl->m_678->m_c64;
}

// FUNCTION: GAME 0x101bc440
void SC_P_Ai_SetStaticMode(s_SC_plHandle *h, int v)
{
    if (h) {
        h->m_pl->m_678->m_c70 = v;
        if (v)
            h->m_pl->m_678->Func_101a38c0();
    }
}

// FUNCTION: GAME 0x101bc5b0
float SC_P_Ai_GetNearestEnemyDist(s_SC_plHandle *h)
{
    if (h && h->m_pl && h->m_pl->m_678 && h->m_pl->m_678->m_328)
        return h->m_pl->m_678->m_b30;
    return 3.4028235e+38f;
}

// FUNCTION: GAME 0x101bc7f0
void SC_P_Ai_EnableSayTo(s_SC_plHandle *h, int on)
{
    if (h) {
        c_GAM_player *pl = h->m_pl;
        unsigned int f = pl->m_c8;
        if (on)
            f &= ~0x800000;
        else
            f |= 0x800000;
        pl->m_c8 = f;
    }
}

// FUNCTION: GAME 0x101bc870
void SC_P_Ai_WalkThruAIs(s_SC_plHandle *h, int on)
{
    if (h) {
        if (on)
            h->m_pl->m_cc |= 0x100;
        else
            h->m_pl->m_cc &= ~0x100;
    }
}

// FUNCTION: GAME 0x101bc050
void SC_P_Ai_Go(s_SC_plHandle *h, int a)
{
    if (h) {
        h->m_pl->m_678->Func_101a76b0();
        h->m_pl->m_678->Func_101a3960(a, -1, 0);
    }
}

// FUNCTION: GAME 0x101bc0f0
void SC_P_Ai_GetGrenateProps(s_SC_plHandle *h, c_Vector3 *out)
{
    if (h)
        *out = h->m_pl->m_678->m_c30;
}

// FUNCTION: GAME 0x101bbb80
void SC_P_SetLinkedView(s_SC_plHandle *h, int b, int c)
{
    h->m_pl->m_2c = c;
    h->m_pl->m_30 = b;
}

// FUNCTION: GAME 0x101bba90
void SC_P_WriteHealthToGlobalVar(s_SC_plHandle *h, unsigned int id) { h->m_pl->m_2d0->SaveGlobals(id); }

// FUNCTION: GAME 0x101bbab0
void SC_P_ReadHealthFromGlobalVar(s_SC_plHandle *h, unsigned int id) { h->m_pl->m_2d0->LoadGlobals(id); }

int GAM_101b07b0(int a, int b, int c);              // 0x101b07b0

// GLOBAL: GAME 0x106b4514
int g_106b4514;
// GLOBAL: GAME 0x106b4518
int g_106b4518;

// FUNCTION: GAME 0x101bb1c0
int SC_P_ExitSceneMwp(s_SC_plHandle *h) { return h->m_pl->Func_1017cb00(); }

// FUNCTION: GAME 0x101bb200
int SC_P_GetCurWeap(s_SC_plHandle *h) { return h->m_pl->m_curWeaponId; }

// FUNCTION: GAME 0x101bb5a0
void SC_P_SetSelWeapon(s_SC_plHandle *h, unsigned int slot) { h->m_pl->SelectWeapon(slot); }

// FUNCTION: GAME 0x101bb780
int SC_P_GetInvisibleForAi(s_SC_plHandle *h) { return h->m_pl->m_cc & 1; }

// FUNCTION: GAME 0x101bb990
int SC_P_UsesBinocular(s_SC_plHandle *h) { return (h->m_pl->m_c8 >> 17) & 1; }

// FUNCTION: GAME 0x101bb0d0
void SC_P_ExitShip(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->Func_1017d070(a);
}

// FUNCTION: GAME 0x101bb0f0
void SC_P_ExitHeli(s_SC_plHandle *h, int a)
{
    if (h)
        h->m_pl->Func_1017d320(1, a);
}

// FUNCTION: GAME 0x101bac10
void SC_P_SetChat(s_SC_plHandle *h, float v)
{
    if (h && h->m_pl)
        h->m_pl->m_6a8 = v;
}

// FUNCTION: GAME 0x101babf0
void SC_P_SetSpeachDist(s_SC_plHandle *h, int v)
{
    if (h)
        h->m_pl->m_6dc = v;
}

// FUNCTION: GAME 0x101bad60
void SC_Radio_Disable(int v)
{
    if (!g_106b4518 && g_106b4514 == v)
        g_106b4514 = 0;
}

// FUNCTION: GAME 0x101badf0
int SC_P_GetBySideGroupMember(int a, int b, int c) { return GAM_101b07b0(a, b, c); }

// FUNCTION: GAME 0x101baee0
c_GAM_PL_18 *SC_P_IsInCar(s_SC_plHandle *h)
{
    if (h && h->m_pl->m_14 == 1)
        return h->m_pl->m_18;
    return NULL;
}

// FUNCTION: GAME 0x101baf30
c_GAM_PL_18 *SC_P_IsInHeli(s_SC_plHandle *h)
{
    if (h && h->m_pl->m_14 == 3)
        return h->m_pl->m_18;
    return NULL;
}

// FUNCTION: GAME 0x101baf50
c_GAM_PL_18 *SC_P_IsInShip(s_SC_plHandle *h)
{
    if (h && h->m_pl->m_14 == 2)
        return h->m_pl->m_18;
    return NULL;
}

float GAM_10118e30(c_GAM_player *pl);               // 0x10118e30
int GAM_10118d80(c_GAM_player *pl);                 // 0x10118d80

// FUNCTION: GAME 0x101bb300
float SC_P_GetWillTalk(s_SC_plHandle *h)
{
    if (!h)
        return 0.0f;
    c_GAM_player *pl = h->m_pl;
    if (!pl)
        return 0.0f;
    return GAM_10118e30(pl);
}

// FUNCTION: GAME 0x101bb330
int SC_P_GetTalking(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    c_GAM_player *pl = h->m_pl;
    if (!pl)
        return 0;
    return GAM_10118d80(pl);
}

// FUNCTION: GAME 0x101bb350
void SC_P_EnableLonelyWolfKiller(s_SC_plHandle *h, int v)
{
    if (h && h->m_pl)
        h->m_pl->m_9c0 = v;
    else
        COM_message("SC_P_EnableLonelyWolfKiller() failed");
}

// FUNCTION: GAME 0x101bb440
void SC_P_UnLink3pvEqp(s_SC_plHandle *h, unsigned int slot)
{
    if (h && h->m_pl)
        h->m_pl->Eqp3pv_Remove(slot);
    else
        COM_message("SC_P_UnLink3pvEqp() failed");
}

// FUNCTION: GAME 0x101bb6f0
void SC_P_SetActive(s_SC_plHandle *h, int on)
{
    if (h && h->m_pl)
        h->m_pl->SetCollide(on);
    else
        COM_message("SC_P_SetActive() failed");
}

// FUNCTION: GAME 0x101bb850
void SC_P_SetRadarColor(s_SC_plHandle *h, int v)
{
    if (h && h->m_pl)
        h->m_pl->m_a74 = v;
    else
        COM_message("SC_P_SetRadarColor() failed");
}

// FUNCTION: GAME 0x101bb880
void SC_P_SetNoAmmo(s_SC_plHandle *h)
{
    if (h && h->m_pl)
        h->m_pl->ClearAmmo();
    else
        COM_message("SC_P_SetNoAmmo() failed");
}

// FUNCTION: GAME 0x101bb8b0
void SC_P_CloseEyes(s_SC_plHandle *h, int v)
{
    if (h && h->m_pl)
        h->m_pl->m_a84 = v;
    else
        COM_message("SC_P_CloseEyes() failed");
}

// FUNCTION: GAME 0x101bb960
void SC_P_SetAmmo(s_SC_plHandle *h, unsigned int type, int count)
{
    if (h && h->m_pl)
        h->m_pl->SetAmmo(type, count);
    else
        COM_message("SC_P_SetAmmo() failed");
}

// FUNCTION: GAME 0x101bb750
void SC_P_SetInvisibleForAi(s_SC_plHandle *h, int on)
{
    if (on)
        h->m_pl->m_cc |= 1;
    else
        h->m_pl->m_cc &= ~1;
}

// FUNCTION: GAME 0x101bba00
void SC_P_EnableHeadEqpFlyOff(s_SC_plHandle *h, int on)
{
    if (on)
        h->m_pl->m_cc &= ~4;
    else
        h->m_pl->m_cc |= 4;
}

// FUNCTION: GAME 0x101bba30
void SC_P_EnableHitAnimations(s_SC_plHandle *h, int on)
{
    if (on)
        h->m_pl->m_cc &= ~8;
    else
        h->m_pl->m_cc |= 8;
}

// FUNCTION: GAME 0x101bba60
void SC_P_EnableSearchDeathBodies(s_SC_plHandle *h, int on)
{
    if (on)
        h->m_pl->m_cc &= ~16;
    else
        h->m_pl->m_cc |= 16;
}

// FUNCTION: GAME 0x101bb720
int SC_P_GetActive(s_SC_plHandle *h)
{
    if (h && h->m_pl)
        return (~h->m_pl->m_c8 >> 13) & 1;
    return 0;
}

class c_GAM_ai {
public:
    int CanSee(c_GAM_player *o, float dist, int need); // 0x101a5b20
};

// FUNCTION: GAME 0x101bbba0
int SC_P_Ai_CanSeePlayer(s_SC_plHandle *h, s_SC_plHandle *other, float dist, int need)
{
    c_GAM_player *pl = h->m_pl;
    c_GAM_ai *ai = (c_GAM_ai *)pl->m_678;
    return ai->CanSee(other->m_pl, dist, need);
}

// FUNCTION: GAME 0x101bad30
int SC_Radio_Get(int *out)
{
    if (g_106b4514 && !g_106b4518) {
        *out = g_106b4514;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x101bac60
void SC_P_SetHp(s_SC_plHandle *h, float a)
{
    if (h && h->m_pl)
        h->m_pl->Func_10188e70(a, 0, 0, -1.0f, 0);
}

// FUNCTION: GAME 0x101baf00
c_GAM_PL_18 *SC_P_IsInCarEx(s_SC_plHandle *h, int *out)
{
    if (h && h->m_pl->m_14 == 1) {
        *out = h->m_pl->m_1c->m_0c;
        return h->m_pl->m_18;
    }
    return NULL;
}

void GAM_10163d80(s_SC_plHandle *h, int a);         // 0x10163d80

// FUNCTION: GAME 0x101bb380
void SC_P_SetFaceStatus(s_SC_plHandle *h, int a, int b)
{
    if (h && h->m_pl)
        h->m_pl->Func_1017ba70(a, 200, b, 0.2f, 0.2f);
    else
        COM_message("SC_P_SetFaceStatus() failed");
}

// FUNCTION: GAME 0x101bb3c0
void SC_P_SetHandVariation(s_SC_plHandle *h, unsigned int hand, char var, float f)
{
    if (h && h->m_pl)
        h->m_pl->SetHandVariation(hand, var, f);
    else
        COM_message("SC_P_SetHandVariation() failed");
}

// FUNCTION: GAME 0x101bb400
void SC_P_Link3pvEqp(s_SC_plHandle *h, unsigned int slot, int type, const char *name)
{
    if (h && h->m_pl)
        h->m_pl->Eqp3pv_Add(slot, type, name);
    else
        COM_message("SC_P_Link3pvEqp() failed");
}

// FUNCTION: GAME 0x101bb4a0
void SC_P_AddAllAmmo(s_SC_plHandle *h)
{
    if (h && h->m_pl) {
        GAM_10163d80(h, 0);
        h->m_pl->Func_10187fe0(1, 0);
    } else
        COM_message("SC_P_AddAllAmmo() failed");
}

// FUNCTION: GAME 0x101bb4e0
void SC_P_AddAmmoNoGrenade(s_SC_plHandle *h)
{
    if (h && h->m_pl) {
        GAM_10163d80(h, 0);
        h->m_pl->Func_10187fe0(0, 0);
    } else
        COM_message("SC_P_AddAmmoNoGrenade() failed");
}

// FUNCTION: GAME 0x101bb5c0
float SC_P_GetPhase(s_SC_plHandle *h)
{
    if (h && h->m_pl)
        return h->m_pl->GetPhaseTime();
    COM_message("SC_P_GetPhase() failed");
    return 0.0f;
}

// FUNCTION: GAME 0x101bbbd0
int SC_P_IsInSpecStativ(s_SC_plHandle *h)
{
    if (h && h->m_pl) {
        if (h->m_pl->m_a1c && !h->m_pl->m_a20)
            return 1;
    } else
        COM_message("SC_P_SetSpecAnims() failed");
    return 0;
}

// FUNCTION: GAME 0x101bb030
int SC_P_HasWeapon(s_SC_plHandle *h, int id)
{
    if (h) {
        for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++)
            if (h->m_pl->m_weaponIds[i] == id)
                return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x101bb1d0
unsigned long SC_P_GetHasShoot(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    c_GAM_player *pl = h->m_pl;
    unsigned long f = pl->m_c8;
    pl->m_c8 = f & ~0x80;
    return f & 0x80;
}

// FUNCTION: GAME 0x101bac30
int SC_P_CanChat(s_SC_plHandle *h)
{
    if (h && h->m_pl && h->m_pl->m_6a8 <= 0.0f)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101bac90
void SC_P_Heal(s_SC_plHandle *h)
{
    if (h && h->m_pl) {
        c_GAM_player *pl = h->m_pl;
        pl->m_2d0->Func_10192000();
        pl->m_2d0->Func_10192000();
        pl->m_2d0->Func_10192000();
        pl->m_2d0->Func_10192000();
        pl->m_2d0->Func_10192000();
    }
}

int GAM_10089680(int a, int b);                     // 0x10089680
int SC_101bed30(int a, int b, float *out);          // 0x101bed30
int SC_101bef90(int a, int b, float *out);          // 0x101bef90

class c_GAM_manm {
public:
    ~c_GAM_manm();                                  // 0x10033580
    int GetIndex(const char *name);                 // 0x100338e0
    float Func_10033940(int a);                     // 0x10033940
};

// GLOBAL: GAME 0x10779138
c_Vector3 g_10779138;
// GLOBAL: GAME 0x1022fc90
s_NOD *g_1022fc90;

// FUNCTION: GAME 0x101b9520
int SC_SetMissileTrace(int a, int b) { return GAM_10089680(a, b); }

// FUNCTION: GAME 0x101b9880
void SC_SetSceneVisibilityMult(float x, float y, float z)
{
    g_10779138.x = x;
    g_10779138.y = y;
    g_10779138.z = z;
}

// FUNCTION: GAME 0x101ba240
void SC_P_SetRot(s_SC_plHandle *h, float v)
{
    if (h)
        h->m_pl->Set_fc(v);
}

// FUNCTION: GAME 0x101ba260
float SC_P_GetRot(s_SC_plHandle *h)
{
    if (!h)
        return 0.0f;
    return h->m_pl->Get_fc();
}

// FUNCTION: GAME 0x101ba320
void SC_P_DoKill(s_SC_plHandle *h)
{
    if (h)
        h->m_pl->m_2d0->Func_10191fa0();
}

// FUNCTION: GAME 0x101badd0
int SC_P_Radio_Used(int a, int v)
{
    if (g_106b4514 == v && g_106b4518)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101be440
s_NOD *SC_NOD_GetNoMessage_Entity(char *name)
{
    if (g_1022fc90)
        return BES_GetNodEntity(g_1022fc90, name);
    return NULL;
}

// FUNCTION: GAME 0x101be540
void SC_NOD_Hide(s_SC_flags58 *p, int on)
{
    if (p) {
        if (on)
            p->m_58 |= 1;
        else
            p->m_58 &= ~1;
    }
}

// FUNCTION: GAME 0x101be990
void SC_DUMMY_Set_DoNotRenHier2(s_SC_flags58 *p, int on)
{
    if (on)
        p->m_58 |= 0x8000;
    else
        p->m_58 &= ~0x8000;
}

// FUNCTION: GAME 0x101be870
void SC_MANM_Release(c_GAM_manm *m) { delete m; }

// FUNCTION: GAME 0x101be890
int SC_MANM_GetIndex(c_GAM_manm *m, const char *name)
{
    int i = m->GetIndex(name);
    if (i == -1) {
        COM_message("SC_MANM_GetIndex(): obj '%s' not found", name);
        return 0;
    }
    return i;
}

// FUNCTION: GAME 0x101be8c0
float SC_MANM_GetLength(c_GAM_manm *m, int a) { return m->Func_10033940(a); }

// FUNCTION: GAME 0x101bef60
float SC_DOBJ_CameraLooksAtCollision(int a, int b)
{
    float f = 1.0f;
    SC_101bed30(a, b, &f);
    return f;
}

// FUNCTION: GAME 0x101bf120
float SC_DOBJ_CameraLooksAt(int a, int b)
{
    float f = 1.0f;
    SC_101bef90(a, b, &f);
    return f;
}

struct s_SC_10c {
    unsigned char _000[0x10c];
    int m_10c;                      // +0x10c
    int m_110;                      // +0x110
    int m_114;                      // +0x114
};

// FUNCTION: GAME 0x101bf490
void SC_MP_P_SetRecoverTime(s_SC_10c *p, int v)
{
    if (p) {
        p->m_10c = 1;
        p->m_110 = 6;
        p->m_114 = v;
    }
}

class c_COM_event {
public:
    unsigned char _00[0xc];
    int m_0c;                       // +0x0c
    unsigned char _10[0x10];
    float m_20;                     // +0x20
};

// FUNCTION: GAME 0x101b8b90
void SC_ClearGlobals()
{
    // Slot 10 holds the difficulty, which survives the reset.
    unsigned int d = ((unsigned int *)g_scFloats)[10];
    memset(g_scFloats, 0, sizeof(g_scFloats));
    memset(g_scFloatWatch, 0, sizeof(g_scFloatWatch));
    ((unsigned int *)g_scFloats)[10] = d;
}

// FUNCTION: GAME 0x101b8c00
int SC_ggi(unsigned int id)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return 0;
    }
    return ((int *)g_scFloats)[id];
}

// FUNCTION: GAME 0x101b9300
void SC_EventImpuls(char *name)
{
    c_COM_event *e = COM_EVLIST_Find(name);
    if (e)
        e->m_0c = 1;
    else
        LG(2, "SC_EventImpuls: event not found: %s", name);
}

// FUNCTION: GAME 0x101b93b0
int SC_MissionFailedEx(unsigned long a, unsigned long b)
{
    SNDS_Music_Play(a, b, (void *)1);
    return g_10777d28.Func_101366e0(0);
}

// FUNCTION: GAME 0x101b9560
void SC_CreatePtc_Ext(unsigned long id, s_NOD *nod, float a, float b, float c, float d)
{
    COM_Create_PtcExt(id, nod, a, b, c, d, 0, NULL);
}

// FUNCTION: GAME 0x101b9590
void SC_CreatePtcVec_Ext(unsigned long id, c_Vector3 *pos, float a, float b, float c, float d)
{
    COM_Create_PtcExt(id, NULL, a, b, c, d, 0, pos);
}

// FUNCTION: GAME 0x101b95c0
void SC_CreatePtcInNodSpace_Ext(unsigned long id, s_NOD *nod, float a, float b, float c, float d)
{
    COM_Create_PtcExt(id, nod, a, b, c, d, 1, NULL);
}

// FUNCTION: GAME 0x101b9fa0
int SC_P_IsReady(s_SC_plHandle *h)
{
    if (h && h->m_pl && h->m_pl->m_000 == 1 && !h->m_pl->Is_2d0_08_NotPositive())
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101ba190
void SC_P_GetDir(s_SC_plHandle *h, c_Vector3 *out)
{
    if (h)
        *out = h->m_pl->m_dc;
}

// FUNCTION: GAME 0x101bbad0
void SC_P_WriteAmmoToGlobalVar(s_SC_plHandle *h, unsigned int a, unsigned int b) { h->m_pl->SaveAmmo(a, b); }

// FUNCTION: GAME 0x101bbaf0
void SC_P_ReadAmmoFromGlobalVar(s_SC_plHandle *h, unsigned int a, unsigned int b) { h->m_pl->LoadAmmo(a, b); }

// FUNCTION: GAME 0x101b9040
int SC_PC_GetPos(c_Vector3 *out)
{
    if (g_curPlayer) {
        *out = g_curPlayer->Get_d0();
        return 1;
    }
    return 0;
}

static __forceinline void DisableC8(c_GAM_player *p, int on, unsigned long bit)
{
    unsigned long f = p->m_c8;
    if (on)
        f &= ~bit;
    else
        f |= bit;
    p->m_c8 = f;
}

// FUNCTION: GAME 0x101b91b0
void SC_PC_EnableExit(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableExit() failed");
        return;
    }
    DisableC8(g_curPlayer, on, 0x10);
}

// FUNCTION: GAME 0x101b91f0
void SC_PC_EnableEnter(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableEnter() failed");
        return;
    }
    DisableC8(g_curPlayer, on, 0x20);
}

// FUNCTION: GAME 0x101ba090
void SC_P_SetForceClassName(s_SC_plHandle *h, int v)
{
    if (h && h->m_pl)
        h->m_pl->m_ca4 = v;
    else
        COM_message("SC_P_SetForceClassName(%d,%d) failed", h, v);
}

// FUNCTION: GAME 0x101ba150
void SC_P_GetPos(s_SC_plHandle *h, c_Vector3 *out)
{
    if (h)
        *out = h->m_pl->Get_d0();
}

// FUNCTION: GAME 0x101ba280
void SC_P_GetHeadPos(s_SC_plHandle *h, c_Vector3 *out)
{
    if (h)
        *out = h->m_pl->GetWorldNeckPos();
}

// FUNCTION: GAME 0x101bc5f0
s_GAM_PL_10c *SC_P_Ai_GetNearestEnemy(s_SC_plHandle *h)
{
    if (h && h->m_pl && h->m_pl->m_678 && h->m_pl->m_678->m_328 && h->m_pl->m_678->m_b34)
        return h->m_pl->m_678->m_b34->m_10c;
    return NULL;
}

// FUNCTION: GAME 0x101bc830
void SC_P_Ai_SetPointmanBreaks(s_SC_plHandle *h, int a, int b)
{
    if (h) {
        h->m_pl->m_c50 = a;
        h->m_pl->m_c54 = b;
        h->m_pl->m_c58 = 0;
    }
}

// FUNCTION: GAME 0x101bcd60
int SC_Ai_GetStealthMode(int side, int group)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        return g->m_74c;
    COM_message("SC_Ai_GetStealthMode(), group not found %d / %d", side, group);
    return 0;
}

// FUNCTION: GAME 0x101bcd30
void SC_Ai_StopDanger(int side, int group, float a)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        g->Func_100c7510(a, 1);
}

class c_PHS_do {
public:
    unsigned char _00[0x14];
    int m_14;                       // +0x14
};

struct s_NOD {
    unsigned char _00[0x8];
    char m_name[0x84];              // +0x08
    c_PHS_do *m_dobj;               // +0x8c
    c_COM_BURN_obj *m_burn;         // +0x90
};

// SIZE 0x2c
class c_GAM_item {
public:
    void Preload(int id);                           // 0x100ca360

    unsigned long d[11];
};

c_GAM_item g_106bf1a8[0xe6];

void GAM_1008abb0(s_NOD *n);                        // 0x1008abb0
void GAM_1008c0e0(s_NOD *n);                        // 0x1008c0e0

// FUNCTION: GAME 0x101bd030
int SC_GetGroupPlayers(int side, int group)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        return g->m_0c;
    COM_message("SC_GetGroupPlayers(%d,%d) - group not defined", side, group);
    return 0;
}

// FUNCTION: GAME 0x101bd130
void SC_Item_Preload(unsigned int id)
{
    if (id > 0 && id < 0xe6)
        g_106bf1a8[id].Preload(id);
    else
        COM_message("SC_Item_Preload(%d) - id out of range", id);
}

// FUNCTION: GAME 0x101bd4f0
int SC_SND_Ambient_Play(unsigned long id)
{
    return SNDS_PlaySound(COM_SndExt_GetPlayer(5), id, COM_SndCtrl_Create(NULL, 4, 0), 4, 0, 0x8000, 0, 0);
}

// FUNCTION: GAME 0x101bdbe0
void SC_NOD_ResetDSTR(s_NOD *root, char *name)
{
    s_NOD *n = BES_GetNod(root, name);
    if (!n)
        COM_message("SC_NOD_ResetDSTR: [ %s ] not found", name);
    else
        GAM_1008abb0(n);
}

// FUNCTION: GAME 0x101bdc20
void SC_NOD_Detach(s_NOD *root, char *name)
{
    s_NOD *n = BES_GetNod(root, name);
    if (!n)
        COM_message("SC_NOD_Detach: [ %s ] not found", name);
    else
        GAM_1008c0e0(n);
}

// FUNCTION: GAME 0x101be090
int SC_DOBJ_IsBurning(s_NOD *n, float f)
{
    if (!n->m_burn) {
        COM_message("%s is not burnable", n->m_name);
        return 0;
    }
    return COM_BURNOBJ_IsBurning(n->m_burn, f);
}

// FUNCTION: GAME 0x101be0d0
int SC_DOBJ_IsBurning2(s_NOD *n)
{
    if (!n->m_burn) {
        COM_message("%s is not burnable", n->m_name);
        return 0;
    }
    return COM_BURNOBJ_IsBurning(n->m_burn);
}

// FUNCTION: GAME 0x101be100
void SC_DOBJ_StopBurning(s_NOD *n, int a)
{
    if (!n->m_burn) {
        COM_message("SC_DOBJ_StopBurning : %s is not burnable", n->m_name);
        return;
    }
    COM_BURNOBJ_StopBurning(n->m_burn, a);
}

// FUNCTION: GAME 0x101be140
void SC_DOBJ_ClearDamagedHP(s_NOD *n)
{
    if (!n->m_dobj) {
        COM_message("SC_DOBJ_ClearDamagedHP: '%s' is not dobj", n->m_name);
        return;
    }
    n->m_dobj->m_14 = 0;
}

// FUNCTION: GAME 0x101be370
void SC_DOBJ_SetFrozenFlag(s_NOD *n, int on)
{
    if (n->m_dobj)
        PHS_SetObjectFrozenFlag(n->m_dobj, on);
    else
        COM_message("SC_DOBJ_SetFrozenFlag() nod has no dobj");
}

struct s_GAM_cfc60 {
    unsigned long _00;
    void *m_04;                     // +0x04
};

s_GAM_cfc60 *GAM_100cfc60(int a);                   // 0x100cfc60
float GAM_10032b80(void *p, int b);                 // 0x10032b80
int GAM_1001d330(int a, int b);                     // 0x1001d330

// GLOBAL: GAME 0x106ae1f8
c_Vector3 g_106ae1f8;

// FUNCTION: GAME 0x101b8bc0
void SC_sgi(unsigned int id, int v)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return;
    }
    ((int *)g_scFloats)[id] = v;
    if (g_scFloatWatch[id])
        SC_101627f0(id);
}

// FUNCTION: GAME 0x101b8e70
int SC_IsNear2D(c_Vector3 *a, c_Vector3 *b, float r)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    if (dx * dx + dy * dy < r * r)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101bcda0
void SC_Ai_SetStealthMode(int side, int group, int v)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        g->m_74c = v;
    else
        COM_message("SC_Ai_SetStealthMode(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101bce30
void SC_Ai_SetGroupEnemyUpdate(int side, int group, int v)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        g->m_750 = v;
    else
        COM_message("SC_Ai_SetGroupEnemyUpdate(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101be330
void SC_DOBJ_BurnCreateBlockers(s_NOD *n, s_sphere *s, unsigned long a)
{
    if (!n->m_burn) {
        COM_message("SC_DOBJ_BurnCreateBlockers() %s is not burnable", n->m_name);
        return;
    }
    COM_BURNOBJ_CreateBlockers(n->m_burn, s, a);
}

// FUNCTION: GAME 0x101be400
s_NOD *SC_NOD_GetNoMessage(s_NOD *root, char *name)
{
    if (root)
        return BES_GetNod(root, name);
    if (g_1022fc90)
        return BES_GetNod(g_1022fc90, name);
    return NULL;
}

// FUNCTION: GAME 0x101be7c0
void SC_FPV_AttachMagazine(int on)
{
    if (g_curPlayer && g_curPlayer->EnsureWeapon()) {
        if (on)
            g_curPlayer->EnsureWeapon()->Func_101c6d00();
        else
            g_curPlayer->EnsureWeapon()->Func_101c6d40();
    }
}

// FUNCTION: GAME 0x101bed00
float SC_ANM_GetFrameTime(int a, int b)
{
    s_GAM_cfc60 *p = GAM_100cfc60(a);
    if (p && p->m_04)
        return GAM_10032b80(p->m_04, b);
    return 0.0f;
}

// FUNCTION: GAME 0x101bf150
void SC_ACTIVE_Add(float x, float y, float z)
{
    if (y < g_106ae1f8.y) {
        g_106ae1f8.x = x;
        g_106ae1f8.y = y;
        g_106ae1f8.z = z;
    }
}

// FUNCTION: GAME 0x101bf730
void GAM_UP_Open(int a, int b)
{
    if (GAM_1001d330(a, b))
        COM_message("GAM_UP_Open(%d,%d) failed", a, b);
}

// FUNCTION: GAME 0x101bf760
void SC_ClearImpossibleWayTargets()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        s_GAM_PL_678 *ai = g_plList.m_players[i]->m_678;
        if (ai)
            ai->Func_10199c50();
    }
}

// GLOBAL: GAME 0x107ae9c8
s_SC_2f68 *g_mpPlayers[64];

// FUNCTION: GAME 0x101bf900
void SC_PreloadWeapon(unsigned int id, int a)
{
    if (id < 0xa0 && g_pickDescs[id])
        g_pickDescs[id]->Preload(a);
    else
        COM_message("SC_PreloadWeapon() failed");
}

// FUNCTION: GAME 0x101bfb20
void SC_P_MP_AddPoints(s_SC_2f68 *p, int v)
{
    if (p && v) {
        p->m_2d88 += v;
        p->Func_101634e0(1, 0);
        p->Func_101634e0(0, 1);
    }
}

// FUNCTION: GAME 0x101bfb60
s_SC_2f68 *SC_MP_GetMaxPointsPl(int *out)
{
    int best = 0xf0000001;
    s_SC_2f68 *ret = NULL;
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++) {
        if (*p && (*p)->m_2d88 > best) {
            ret = *p;
            best = (*p)->m_2d88;
        }
    }
    if (out)
        *out = best;
    return ret;
}

// FUNCTION: GAME 0x101bfba0
s_SC_2f68 *SC_MP_GetMaxFragsPl(int *out)
{
    int best = 0xf0000001;
    s_SC_2f68 *ret = NULL;
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++) {
        if (*p && (*p)->m_2d7c > best) {
            ret = *p;
            best = (*p)->m_2d7c;
        }
    }
    if (out)
        *out = best;
    return ret;
}

// FUNCTION: GAME 0x101b90b0
void SC_PC_EnableMovementAndLooking(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableMovementAndLooking() failed");
        return;
    }
    if (on)
        g_curPlayer->m_c8 &= ~0x4000;
    else
        g_curPlayer->m_c8 |= 0x4000;
}

// FUNCTION: GAME 0x101b9130
void SC_PC_EnablePronePosition(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnablePronePosition() failed");
        return;
    }
    if (on)
        g_curPlayer->m_c8 &= ~0x100000;
    else
        g_curPlayer->m_c8 |= 0x100000;
}

// FUNCTION: GAME 0x101b9170
void SC_PC_EnableWeaponsUsing(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableWeaponsUsing() failed");
        return;
    }
    if (on)
        g_curPlayer->m_cc &= ~0x200;
    else
        g_curPlayer->m_cc |= 0x200;
}

// FUNCTION: GAME 0x101b90f0
void SC_PC_EnableMovement(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableMovementAndLooking() failed");
        return;
    }
    if (on)
        g_curPlayer->m_c8 &= ~0x400000;
    else
        g_curPlayer->m_c8 |= 0x400000;
}

// FUNCTION: GAME 0x101b9330
void SC_EventEnable(char *name, int on)
{
    c_COM_event *e = COM_EVLIST_Find(name);
    if (e) {
        if (on)
            e->m_20 = 0.01f;
        else
            e->m_20 = 3.4028235e+38f;
    } else
        LG(2, "SC_EventEnable: event not found: %s", name);
}

// FUNCTION: GAME 0x101bace0
void SC_Radio_Enable(int v)
{
    g_106b4514 = v;
    g_106b4518 = 0;
    SNDS_PlaySound(0, 0x2aaf, COM_SndCtrl_Create(NULL, 5, 0), 5, 0, 0x2000, 0, 0);
}

// FUNCTION: GAME 0x101bad80
void SC_P_Radio_Enable(int a, int v)
{
    g_106b4514 = v;
    g_106b4518 = 0;
    SNDS_PlaySound(0, 0x2aaf, COM_SndCtrl_Create(NULL, 5, 0), 5, 0, 0x2000, 0, 0);
}

extern c_GAM_PlScript *g_plScripts[1];
extern unsigned int g_numPlScripts;

// FUNCTION: GAME 0x101bae90
void SC_P_ScriptMessage(unsigned long id, unsigned long p1, unsigned long p2)
{
    for (unsigned int i = 0; i < g_numPlScripts; i++) {
        if (g_plScripts[i]->m_param3 == id) {
            g_plScripts[i]->Message(p1, p2);
            return;
        }
    }
    COM_message("SC_P_ScriptMessage() failed");
}

// FUNCTION: GAME 0x101bb9b0
void SC_P_EnableBinocular(s_SC_plHandle *h, int on)
{
    // Reads the local player's flags but writes them to h's player.
    if (on)
        h->m_pl->m_c8 = g_curPlayer->m_c8 & ~0x80000000;
    else
        h->m_pl->m_c8 = g_curPlayer->m_c8 | 0x80000000;
}

// STUB: GAME 0x101bb7a0 register allocation of the inlined stat search differs
void SC_P_DoHit(s_SC_plHandle *h, char key, float dmg)
{
    if (h && h->m_pl) {
        c_GAM_player *pl = h->m_pl;
        s_GAM_PL_stat *e = pl->m_2d0->m_entries;
        unsigned int i;
        for (i = 0; i < pl->m_2d0->m_numEntries; i++)
            if (e[i].m_key == key)
                goto found;
        return;
    found:
        pl->Func_101893a0(key, dmg + e[i].m_value, 0);
        pl->Func_10188e70(pl->m_2d0->m_health - dmg * *(float *)&pl->m_2d0->m_entries[i]._01[3],
                          0, 0, -1.0f, 0);
        return;
    }
    COM_message("SC_P_DoHit() failed");
}

// FUNCTION: GAME 0x101bbc10
void SC_P_DisableSpeaking(s_SC_plHandle *h, int on)
{
    if (!h) {
        COM_message("SC_P_DisableSpeaking, error 1");
        return;
    }
    if (h->m_pl) {
        if (on)
            h->m_pl->m_cc |= 0x10000;
        else
            h->m_pl->m_cc &= ~0x10000;
    } else
        COM_message("SC_P_DisableSpeaking, error 2");
}

// FUNCTION: GAME 0x101bbcd0
int SC_P_Ai_GetMode(s_SC_plHandle *h)
{
    if (!h) {
        COM_message("SC_P_Ai_GetMode() error");
        return 0;
    }
    switch (h->m_pl->m_678->Get27c()) {
    case 0:
        return 0;
    case 1:
        return 1;
    }
    COM_message("SC_P_Ai_GetMode: unknown mode");
    return 0;
}

// FUNCTION: GAME 0x101bbd20
void SC_P_Ai_SetBattleModeExt(s_SC_plHandle *h, int mode, c_Vector3 *pos)
{
    if (!h)
        return;
    int v;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    case 5:
        v = 5;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 4;
        break;
    case 4:
        h->m_pl->m_678->m_218 = g_curPlayer;
        v = 3;
        break;
    default:
        COM_message("SC_P_Ai_SetBattleMode: unknown mode: %d", mode);
        return;
    }
    h->m_pl->m_678->SetMode(v, pos);
}

// FUNCTION: GAME 0x101bbe70
int SC_P_Ai_GetBattleMode(s_SC_plHandle *h)
{
    if (h) {
        switch (h->m_pl->m_678->m_20c) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 5:
            return 5;
        case 2:
            return 2;
        case 3:
            return 4;
        case 4:
            return 3;
        default:
            COM_message("SC_P_Ai_GetBattleMode: unknown mode: %d", h->m_pl->m_678->m_20c);
        }
    }
    return 0;
}

// FUNCTION: GAME 0x101bbee0
void SC_P_Ai_SetPeaceMode(s_SC_plHandle *h, int mode)
{
    if (!h)
        return;
    int v;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 3;
        break;
    default:
        COM_message("SC_P_Ai_SetPeaceMode: unknown mode: %d", mode);
        return;
    }
    h->m_pl->m_678->Func_1019e9e0(v);
    h->m_pl->m_678->Func_101a38c0();
}

// FUNCTION: GAME 0x101bbc70
void SC_P_Ai_SetMode(s_SC_plHandle *h, int mode)
{
    if (!h)
        return;
    int v;
    switch (mode) {
    case 1:
        v = 1;
        break;
    case 0:
        v = 0;
        h->m_pl->m_678->Func_10197430(v);
        break;
    default:
        COM_message("SC_P_Ai_SetMode: unknown mode: %d", mode);
        return;
    }
    h->m_pl->m_678->Set27c(v);
}

// FUNCTION: GAME 0x101bc270
void SC_P_Ai_SetBattleProps(s_SC_plHandle *h, c_Vector3 *pos)
{
    if (h) {
        s_GAM_PL_678 *ai = h->m_pl->m_678;
        if (pos) {
            ai->m_228 = 1;
            ai->m_22c = *pos;
        } else
            ai->m_228 = 0;
    }
}

// FUNCTION: GAME 0x101bc8d0
void SC_Ai_SetPointmanNormalWalking(int side, int group, int on)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g) {
        if (on)
            g->m_04 |= 4;
        else
            g->m_04 &= ~4;
    } else
        COM_message("SC_Ai_SetPointmanNormalWalking(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101bcb70
void SC_Ai_SetPointRuns(int side, int group, int on)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (!g) {
        COM_message("SC_Ai_SetPointRuns(%d,%d,) - no group", side, group);
        return;
    }
    if (on)
        g->m_04 |= 2;
    else
        g->m_04 &= ~2;
}

// FUNCTION: GAME 0x101bccf0
void SC_Ai_PointStopDanger(int side, int group)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g)
        g->Func_100c7510(7.0f, 0);
    else
        COM_message("SC_Ai_PointStopDanger(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101bcde0
void SC_Ai_SetStealthModeOff(int side, int group, int v)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g) {
        g->m_74c = 0;
        g->m_898 = v;
    } else
        COM_message("SC_Ai_SetStealthModeOff(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101bce70
void SC_Ai_EnableRelaxWalk(int side, int group, int on)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (g) {
        if (!on)
            g->m_04 |= 1;
        else
            g->m_04 &= ~1;
    } else
        COM_message("SC_Ai_EnableRelaxWalk(), group not found %d / %d", side, group);
}

// FUNCTION: GAME 0x101bcef0
void SC_Ai_FakeEnemy_Add(int side, int group, int a, int b, int c)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (!g) {
        COM_message("SC_Ai_FakeEnemy_Add(%d,%d,...) failed", side, group);
        return;
    }
    g->Func_100c7df0(a, b, c);
}

// FUNCTION: GAME 0x101bcf40
void SC_Ai_FakeEnemy_Remove(int side, int group, int a)
{
    s_GAM_c5e00 *g = g_106adef0.Find(side, group);
    if (!g) {
        COM_message("SC_Ai_FakeEnemy_Remove(%d,%d,...) failed", side, group);
        return;
    }
    g->Func_100c7eb0(a);
}

// FUNCTION: GAME 0x101bcfa0
void SC_SetSideAlly(unsigned int s1, unsigned int s2, int v)
{
    if (s1 >= 10) {
        COM_message("SC_SetSideAlly: s1>=%d", 10);
        return;
    }
    if (s2 >= 10) {
        COM_message("SC_SetSideAlly: s2>=%d", 10);
        return;
    }
    g_106adef0.SetSideAlly(s1, s2, v);
}

// FUNCTION: GAME 0x101bd530
float SC_SND_GetSoundLen(unsigned long id)
{
    unsigned long len;
    if (SNDS_GetSoundLength(id, &len))
        return len * 0.001f;
    return 0.0f;
}

// FUNCTION: GAME 0x101bd580
void SC_SND_PlaySound3D(unsigned long id, void *pos)
{
    if (!pos)
        SNDS_PlaySound(0, id, NULL, 0xe, 0, 0xc0001000, 0, 0);
    else
        SNDS_PlaySound(0, id, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80001000, 0, 0);
}

// FUNCTION: GAME 0x101bd6a0
void SC_SND_PlaySound3Dpl(unsigned long id, s_SC_plHandle *h, unsigned long a)
{
    if (h && h->m_pl)
        SNDS_PlaySound(0, id, COM_SndCtrl_Create(h->m_pl, 0x1a, a), 0x1a, 0, 0x80001000, 0, 0);
}

// FUNCTION: GAME 0x101bd770
void SC_SND_PlaySound2DSpec(unsigned long id, int side)
{
    unsigned long p;
    switch (side) {
    case 0:
        p = COM_SndExt_GetPlayer(6);
        break;
    case 1:
        p = COM_SndExt_GetPlayer(7);
        break;
    default:
        p = 0;
        break;
    }
    SNDS_PlaySound(p, id, NULL, 5, 0, 0xf00, 0, 0);
}

// FUNCTION: GAME 0x101be3a0
s_NOD *SC_NOD_Get(s_NOD *root, char *name)
{
    s_NOD *n;
    if (!root)
        root = g_1022fc90;
    if (!root)
        n = NULL;
    else
        n = BES_GetNod(root, name);
    if (!n)
        COM_message("SC_NOD_Get() not found: %s", name);
    return n;
}

// SIZE 0x24
struct s_SC_5c {
    c_Vector3 m_pos;                // +0x00
    unsigned long m_0c, m_10, m_14, m_18, m_1c, m_20;
};

struct s_SC_obj5c {
    unsigned char _00[0x5c];
    s_SC_5c *m_5c;                  // +0x5c
};

struct s_SC_objHas04 {
    unsigned long _00;
    s_SC_obj5c *m_04;               // +0x04
};

// FUNCTION: GAME 0x101be460
void SC_NOD_GetTransform(s_SC_objHas04 *p, s_SC_5c *out)
{
    s_SC_5c *src = p->m_04->m_5c;
    out->m_pos = src->m_pos;
    out->m_0c = src->m_0c;
    out->m_10 = src->m_10;
    out->m_14 = src->m_14;
    out->m_18 = src->m_18;
    out->m_1c = src->m_1c;
    out->m_20 = src->m_20;
}

// FUNCTION: GAME 0x101be940
void SC_DUMMY_Set_DoNotRenHier(char *name, int on)
{
    s_NOD *n = BES_GetNod(g_1022fc90, name);
    if (!n) {
        COM_message("SC_DUMMY_Set_DoNotRenHier: entity '%s' not found", name);
        return;
    }
    s_SC_flags58 *f = (s_SC_flags58 *)n;
    if (on)
        f->m_58 |= 0x8000;
    else
        f->m_58 &= ~0x8000;
}

// FUNCTION: GAME 0x101bf1c0
void SC_GetSystemTime(s_SC_systime *out)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    out->hours = st.wHour;
    out->minutes = st.wMinute;
    out->seconds = st.wSecond;
    out->msec = st.wMilliseconds;
}

struct s_SC_sph {
    c_Vector3 m_pos;                // +0x00
    float m_r;                      // +0x0c
};

// GLOBAL: GAME 0x1082f940
int g_1082f940;
// GLOBAL: GAME 0x1082f944
s_SC_sph g_1082f944;

// FUNCTION: GAME 0x101bf880
void SC_GetLoudShot(s_SC_sph *s)
{
    g_1082f940 = 1;
    g_1082f944 = *s;
    g_1082f944.m_r = g_1082f944.m_r * g_1082f944.m_r;
}

// FUNCTION: GAME 0x101bfe50
void SC_PC_SetIntel(s_SC_P_intel *info)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_SetIntel() failed");
        return;
    }
    for (unsigned int i = 0; i < 10; i++)
        g_curPlayer->SetWeapon(i + 10, info->intel[i], 0);
}

// FUNCTION: GAME 0x101bfe90
void SC_PC_GetIntel(s_SC_P_intel *info)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_GetIntel() failed");
        return;
    }
    for (int i = 0; i < 10; i++)
        info->intel[i] = g_curPlayer->m_weaponIds[10 + i];
}

// FUNCTION: GAME 0x101b8f20
float SC_2VectorsDist(c_Vector3 *a, c_Vector3 *b) { return (*a - *b).Length(); }

// FUNCTION: GAME 0x101ba2c0
void SC_P_GetInfo(s_SC_plHandle *h, s_SC_P_getinfo *out)
{
    if (h) {
        c_GAM_player *pl = h->m_pl;
        if (!pl) {
            memset(out, 0, sizeof(*out));
            return;
        }
        out->cur_hp = pl->m_2d0->m_health;
        out->max_hp = pl->m_2d0->m_10;
        out->side = pl->m_08;
        out->group = pl->m_0c;
        out->member_id = pl->m_10;
    }
}

// FUNCTION: GAME 0x101bbf60
int SC_P_Ai_GetPeaceMode(s_SC_plHandle *h)
{
    if (!h)
        return 0;
    int m = h->m_pl->m_678->m_238;
    switch (m) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    COM_message("SC_P_Ai_GetPeaceMode: unknown mode: %d", m);
    return 0;
}

// FUNCTION: GAME 0x101bc540
int SC_P_Ai_ThrowGrenade(s_SC_plHandle *h, c_Vector3 *pos, float f)
{
    if (!h)
        return 0;
    c_GAM_player *pl = h->m_pl;
    pl->m_678->m_c0c = 1;
    pl->m_678->m_c04 = 1;
    pl->m_678->m_c10 = *pos;
    s_GAM_PL_678 *ai = pl->m_678;
    return ai->Func_10198cb0(&f);
}

// FUNCTION: GAME 0x101bc630
void SC_P_Ai_Script_WatchPlayer(s_SC_plHandle *h, s_SC_plHandle *target, int a)
{
    if (!h) {
        COM_message("SC_P_Ai_Script_WatchPlayer() failed");
        return;
    }
    c_GAM_player *t = target ? target->m_pl : NULL;
    if (t)
        h->m_pl->m_678->Func_101a38c0();
    h->m_pl->m_678->SetDac((int)t, a);
}

// FUNCTION: GAME 0x101bfef0
int SC_MP_SRV_GetTeamsNrDifference(int useAlt)
{
    int n = 0;
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++) {
        if (*p && !((*p)->m_0c & 0x20) && (*p)->m_00) {
            int v;
            if (useAlt && (*p)->m_2d98)
                v = *(*p)->m_2d98;
            else
                v = (*p)->m_14;
            if (!v)
                n++;
            else
                n--;
        }
    }
    return n;
}

// FUNCTION: GAME 0x101bb5f0
void SC_P_SetPhase(s_SC_plHandle *h, unsigned int phase)
{
    if (phase < 2) {
        c_GAM_player *pl = h->m_pl;
        if (pl->m_sneak)
            pl->ReleaseSneak(0);
        pl->ResetPhase((float)phase);
        if (!phase)
            pl->m_30c = phase;
    }
}

// GLOBAL: GAME 0x10803658
s_NOD *g_10803658;

// FUNCTION: GAME 0x101ae6f0
void GAM_ReleaseScene()
{
    if (g_10803658) {
        XBES_Remove_Scene(g_10803658);
        BES_ReleaseNOD(g_10803658);
        g_10803658 = NULL;
    }
}

// SIZE 0x10
class c_GAM_10802a18 {
public:
    void Func_101b1310();                           // 0x101b1310

    unsigned long d[4];
};

// GLOBAL: GAME 0x10802a18
c_GAM_10802a18 g_10802a18[64];

// FUNCTION: GAME 0x101b1610
void GAM_101b1610()
{
    for (c_GAM_10802a18 *p = g_10802a18; p < g_10802a18 + 64; p++)
        p->Func_101b1310();
}

struct s_GAM_rgba {
    unsigned char m_0, m_1, m_2, m_3;
};

// FUNCTION: GAME 0x101b38d0
void GAM_CopyRgba(s_GAM_rgba *dst, s_GAM_rgba *src)
{
    dst->m_2 = src->m_2;
    dst->m_3 = src->m_3;
    dst->m_0 = src->m_0;
    dst->m_1 = src->m_1;
}

extern void *g_1080d464;

// FUNCTION: GAME 0x101b42d0
void GAM_ReleaseXSet()
{
    if (g_1080d464) {
        COM_MSHDEF_XSetRelease(g_1080d464);
        g_1080d464 = NULL;
    }
    COM_REN_Xset_Set(g_1080d464);
}

// SIZE 0x590
class c_GAM_1080c910 {
public:
    void AddTime(float t) { m_578 += t; }
    void AddTimeEx(float t);                        // 0x101b4c20
    void Func_101b4c40();                           // 0x101b4c40
    void Func_101b4300(int a);                      // 0x101b4300

    unsigned char _000[0x578];
    float m_578;                    // +0x578
    unsigned char _57c[0x14];
};

// GLOBAL: GAME 0x1080c910
c_GAM_1080c910 g_1080c910[2];

// FUNCTION: GAME 0x101b4c20
void c_GAM_1080c910::AddTimeEx(float t) { AddTime(t); }

// FUNCTION: GAME 0x101b52c0
void GAM_1080c910_Tick(float t)
{
    for (unsigned int i = 0; i < 2; i++) {
        g_1080c910[i].AddTime(t);
        g_1080c910[i].Func_101b4c40();
    }
}

// SIZE 0x30
class c_GAM_30 {
public:
    void Clear();                                   // 0x101b6d40

    unsigned long d[12];
};

// FUNCTION: GAME 0x101b6d40
void c_GAM_30::Clear() { memset(this, 0, sizeof(*this)); }

// GLOBAL: GAME 0x1080d488
char g_1080d488[256];
// GLOBAL: GAME 0x102535dc
char g_102535dc[256];

// FUNCTION: GAME 0x101b73f0
void GAM_SetRelPath(const char *s)
{
    strcpy(g_1080d488, s);
    COM_TXT_ReleativeToDir(g_1080d488, g_102535dc);
}

// FUNCTION: GAME 0x101b7d30
int GAM_ReadHeader(char *name, void *buf)
{
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0);
    BF_FileRead(f, buf, 0x28);
    BF_FileClose(f);
    return 1;
}

struct s_SC_save {
    void Save();                                    // 0x100d2d00
    void Load();                                    // 0x100d2d30
    void Extend();                                  // 0x100d2d60
    void Get(char *buf, unsigned long &pos);        // 0x100d2d90

    float m_vars[0x1000];           // +0x0000
    unsigned char m_ext[0x54];      // +0x4000
};

// FUNCTION: GAME 0x100d2d00
void s_SC_save::Save()
{
    memcpy(m_vars, g_scFloats, sizeof(m_vars));
    memcpy(m_ext, &g_106b45b0, sizeof(m_ext));
}

// FUNCTION: GAME 0x100d2d30
void s_SC_save::Load()
{
    memcpy(g_scFloats, m_vars, sizeof(m_vars));
    memcpy(&g_106b45b0, m_ext, sizeof(m_ext));
}

// FUNCTION: GAME 0x100d2d60
void s_SC_save::Extend()
{
    GAM_SAV_Extend(m_vars, sizeof(m_vars));
    GAM_SAV_Extend(m_ext, sizeof(m_ext));
}

struct s_SC_save2 {
    void Extend();                                  // 0x100d2f70
    void Get(char *buf, unsigned long &pos);        // 0x100d2fa0

    unsigned char m_00[0xc];
    unsigned char m_0c[4];
    unsigned char m_10[0x2c];
};

// FUNCTION: GAME 0x100d2f70
void s_SC_save2::Extend()
{
    GAM_SAV_Extend(m_00, sizeof(m_00));
    GAM_SAV_Extend(m_0c, sizeof(m_0c));
    GAM_SAV_Extend(m_10, sizeof(m_10));
}

struct s_SC_trip {
    int a, b, c;
    unsigned long _0c;
};

struct s_SC_trip5 {
    void Set(unsigned int i, int a, int b, int c);  // 0x100d35d0

    s_SC_trip m_e[5];
};

// FUNCTION: GAME 0x100d35d0
void s_SC_trip5::Set(unsigned int i, int a, int b, int c)
{
    if (i < 5) {
        m_e[i].a = a;
        m_e[i].b = b;
        m_e[i].c = c;
    }
}

struct s_SC_58 {
    unsigned char v[0x58];
};

// GLOBAL: GAME 0x106a5240
s_SC_58 g_106a5240;

struct s_SC_dc440 {
    void Init();                                    // 0x100dc440

    unsigned char _00[0xb8];
    int m_b8;                       // +0xb8
    s_SC_58 m_bc;                   // +0xbc
};

// FUNCTION: GAME 0x100dc440
void s_SC_dc440::Init()
{
    m_b8 = 1;
    m_bc = g_106a5240;
}

// FUNCTION: GAME 0x10163d30
int GAM_MP_IsPlayer(s_SC_2f68 *pl)
{
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++)
        if (*p == pl)
            return 1;
    return 0;
}

// FUNCTION: GAME 0x100d2d90
void s_SC_save::Get(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(m_vars, buf, pos, sizeof(m_vars));
    GAM_SAV_Get(m_ext, buf, pos, sizeof(m_ext));
}

// FUNCTION: GAME 0x100d2fa0
void s_SC_save2::Get(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(m_00, buf, pos, sizeof(m_00));
    GAM_SAV_Get(m_0c, buf, pos, sizeof(m_0c));
    GAM_SAV_Get(m_10, buf, pos, sizeof(m_10));
}

// FUNCTION: GAME 0x1014b590
s_SC_2f68 *GAM_MP_FindPlayer(int id)
{
    for (unsigned int i = 0; i < 64; i++) {
        if (g_mpPlayers[i] && g_mpPlayers[i]->m_00 == id)
            return g_mpPlayers[i];
    }
    return NULL;
}

// GLOBAL: GAME 0x1020da84
void *g_1020da84;

// FUNCTION: GAME 0x1015a830
void GAM_MP_DisconnectAll()
{
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++)
        if (*p && (*p)->m_10 == 1)
            NET_DisconnectPlayer(g_1020da84, (void *)(*p)->m_00);
}

// FUNCTION: GAME 0x10163370
int GAM_MP_CountRefs(int v)
{
    int n = 0;
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++)
        if (*p && ((*p)->m_2f68 == v || (*p)->m_2f6c == v))
            n++;
    return n;
}

// FUNCTION: GAME 0x10169310
void SC_MP_SRV_ClearPlsStats()
{
    for (s_SC_2f68 **p = g_mpPlayers; p < g_mpPlayers + 64; p++) {
        if (*p)
            memset(&(*p)->m_2d7c, 0, 16);
    }
}

class c_SC_anim4b8 {
public:
    float Func_101b0520(float f, int a, int b, int c); // 0x101b0520
};

class c_SC_a18 {
public:
    void Func_1017edb0(int a);                      // 0x1017edb0
};

struct s_SC_plView {
    unsigned char _000[0xf4];
    int m_f4;                       // +0xf4
    int m_f8;                       // +0xf8
    unsigned char _0fc[0x3bc];
    c_SC_anim4b8 m_4b8;             // +0x4b8
    unsigned char _4b9[0x55f];
    c_SC_a18 m_a18;                 // +0xa18
};

struct s_SC_plHandleV {
    unsigned char _00[0xf4];
    s_SC_plView *m_pl;              // +0xf4
};

// FUNCTION: GAME 0x101bae10
void SC_P_DoAnim(s_SC_plHandleV *h, float f)
{
    if (h) {
        s_SC_plView *p = h->m_pl;
        p->m_f8 = 0;
        p->m_f4 = 0;
        p->m_4b8.Func_101b0520(f, 0, 0, 1);
    }
}

// FUNCTION: GAME 0x101bae50
void SC_P_DoAnimLooped(s_SC_plHandleV *h, float f)
{
    if (h) {
        s_SC_plView *p = h->m_pl;
        p->m_f8 = 0;
        p->m_f4 = 0;
        p->m_4b8.Func_101b0520(f, 0, 1, 1);
    }
}

// FUNCTION: GAME 0x101bb470
void SC_P_SetSpecAnims(s_SC_plHandleV *h, int a)
{
    if (h && h->m_pl)
        h->m_pl->m_a18.Func_1017edb0(a);
    else
        COM_message("SC_P_SetSpecAnims() failed");
}

void GAM_10115f40(int v);                           // 0x10115f40
void GAM_10115f10(const unsigned short *s);         // 0x10115f10

// FUNCTION: GAME 0x101bfae0
void SC_GameInfo(int id, char *text)
{
    if (id)
        GAM_10115f40(id);
    else
        GAM_10115f10(UNI_AnsiToUniBuf(text, 0));
}

void GAM_10119f10(int a);                           // 0x10119f10
void GAM_10119f90(int a);                           // 0x10119f90
void GAM_1011a0c0(c_GAM_player *p, int a);          // 0x1011a0c0

// FUNCTION: GAME 0x101bb8e0
void SC_P_RemoveAllSpeech(s_SC_plHandle *h)
{
    switch ((int)h) {
    case 0:
        GAM_10119f10(0);
        break;
    case 1:
        GAM_10119f90(0);
        break;
    default:
        GAM_1011a0c0(h->m_pl, 0);
    }
}

// FUNCTION: GAME 0x101bb920
void SC_P_RemoveAllSpeechEx(s_SC_plHandle *h, int a)
{
    switch ((int)h) {
    case 0:
        GAM_10119f10(a);
        break;
    case 1:
        GAM_10119f90(a);
        break;
    default:
        GAM_1011a0c0(h->m_pl, a);
    }
}

struct s_SC_side28 {
    int m_00;
    int m_04;
    unsigned char _08[0x14];
};

// STUB: GAME 0x101bfc30 index arithmetic is folded differently
void SC_MP_SetSideStats(int side, int a, int b)
{
    s_SC_side28 *t = (s_SC_side28 *)&g_106adef0;
    t[side + 15].m_00 = a;
    t[side + 15].m_04 = b;
}

void GAM_101d1330(int a);                           // 0x101d1330
void GAM_101d4460(int a);                           // 0x101d4460
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800
void GAM_100d1f60();                                // 0x100d1f60
void GAM_100cc8d0();                                // 0x100cc8d0

// FUNCTION: GAME 0x101bffa0
void SC_MP_SRV_InitGameAfterInactive()
{
    char msg;
    GAM_101d1330(1);
    GAM_101d4460(1);
    msg = (char)0x89;
    GAM_1014b800(2, &msg, 1, 1, 0);
    GAM_100d1f60();
    GAM_100cc8d0();
    GAM_10119f10(1);
}

struct s_SC_snd3 {
    int a, b, c;
};

// GLOBAL: GAME 0x10210e30
s_SC_snd3 g_10210e30[6];

// FUNCTION: GAME 0x101c0200
void SC_Set_GoToPC_snd(unsigned int i, int a, int b, int c)
{
    if (i >= 6) {
        COM_message("SC_Set_GoToPC_snd(%d,) failed", i);
        return;
    }
    g_10210e30[i].a = a;
    g_10210e30[i].b = b;
    g_10210e30[i].c = c;
}

// FUNCTION: GAME 0x101c0300
int SC_MissionFailedDeathPlayer(s_SC_plHandle *h)
{
    return g_10777d28.Func_101366e0(h ? (int)h->m_pl : 0);
}

// GLOBAL: GAME 0x1082df44
char g_1082df44[32];

// FUNCTION: GAME 0x101d0e20
void GAM_AAE_SetAmmo(unsigned int i, int v)
{
    if (i >= 32)
        COM_message("GAM_AAE_SetAmmo(%d) failed", i);
    else
        g_1082df44[i] = v != 0;
}

struct s_GAM_aae {
    unsigned char _00[0xaa];
    short m_aa;                     // +0xaa
};

// GLOBAL: GAME 0x10830024
s_GAM_aae *g_10830024[1];
// GLOBAL: GAME 0x10777d2c
int g_10777d2c;

// FUNCTION: GAME 0x101d0e50
int GAM_AAE_HasAmmo(int i)
{
    s_GAM_aae *p = g_10830024[i];
    if (!p)
        return 0;
    if (g_10777d2c == 7)
        return 1;
    return (unsigned char)g_1082df44[p->m_aa];
}

// SIZE 0xf4
class c_GAM_9a410 {
public:
    int Func_1014aec0(int a);                       // 0x1014aec0

    unsigned char _00[0xf4];
};

// GLOBAL: GAME 0x1079a410
c_GAM_9a410 g_1079a410[0x28];

// FUNCTION: GAME 0x10157640
int s_SC_2f68::Func_10157640(int a)
{
    if (g_10777d28.m_00 == 1 && m_10 != 2) {
        if ((unsigned int)m_2f68 >= 0x28)
            return 0;
        return g_1079a410[m_2f68].Func_1014aec0(a) != 0;
    }
    return 1;
}

void GAM_RemovePlayerFromLists(int id);             // 0x101b5e30

struct s_GAM_plEvent {
    int m_00, m_04, m_08, m_0c, m_10;
};

void GAM_1014e5a0(s_GAM_plEvent *e, int a);         // 0x1014e5a0

struct s_SC_plHandle0 {
    int m_00;
    unsigned char _04[0xf0];
    c_GAM_player *m_pl;             // +0xf4
};

// FUNCTION: GAME 0x101baf70
void SC_P_Release(s_SC_plHandle0 *h)
{
    if (h) {
        GAM_RemovePlayerFromLists((int)h->m_pl);
        s_GAM_plEvent e;
        memset(&e, 0, sizeof(e));
        e.m_08 = h->m_00;
        GAM_1014e5a0(&e, 0);
    }
}

// FUNCTION: GAME 0x101bbb30
void SC_P_SetAmmoInWeap(s_SC_plHandle *h, int slot, unsigned int n)
{
    c_GAM_weapon *w = h->m_pl->m_weapons[slot];
    if (w) {
        if (n > (unsigned int)w->m_def->m_a8) {
            COM_message("SC_P_SetAmmoInWeap(pl_id,%d,%d) mag size smaller (%d)", slot, n, w->m_def->m_a8);
            n = w->m_def->m_a8;
        }
        *(short *)&w->m_3c = (short)n;
    }
}

struct s_GAM_heliV {
    s_GAM_PL_1c *Entry(unsigned int i) { return i < m_0c ? &m_08[i] : NULL; }

    unsigned char _00[8];
    s_GAM_PL_1c *m_08;
    unsigned int m_0c;
};

struct s_GAM_carV {
    s_GAM_PL_1c *Entry(unsigned int i) { return i < m_1c4 ? &m_1c0[i] : NULL; }

    unsigned char _00[0x1c0];
    s_GAM_PL_1c *m_1c0;
    unsigned int m_1c4;
};

struct s_GAM_shipV {
    s_GAM_PL_1c *Entry(unsigned int i) { return i < m_4c ? &m_48[i] : NULL; }

    unsigned char _00[0x48];
    s_GAM_PL_1c *m_48;
    unsigned int m_4c;
};

// FUNCTION: GAME 0x101bf340
void SC_HELI_ChangeEntryStativ(c_COM_Heli *h, unsigned int i, char *s)
{
    COM_HELI_ChangeEntryStativ(h, i, s);
    s_GAM_heliV *v = (s_GAM_heliV *)h;
    GAM_PL_Clear_24((c_GAM_PL_18 *)h, i >= v->m_0c ? NULL : &v->m_08[i]);
}

int GAM_100cd610(int a, int b);                     // 0x100cd610

class c_GAM_c5860 {
public:
    void Func_101c5860(int a, int b);               // 0x101c5860
    void Func_101c59e0(int a);                      // 0x101c59e0
    void Func_101c58b0(int a);                      // 0x101c58b0

    int m_00;
};

// FUNCTION: GAME 0x101c5860
void c_GAM_c5860::Func_101c5860(int a, int b)
{
    if (!b) {
        Func_101c59e0(a);
        int r = GAM_100cd610(m_00, 0);
        if (r)
            g_106bf1a8[r].Preload(r);
    }
    Func_101c58b0(a);
}

// FUNCTION: GAME 0x101c69a0
void c_GAM_weapon::Func_101c69a0()
{
    if (m_nod) {
        ISKE_RemAttObjExt(m_owner->m_iske, m_nod, m_eqp);
        BES_ReleaseNOD(m_nod);
        m_nod = NULL;
        EQP_Release(m_eqp);
        m_eqp = NULL;
    }
}

// FUNCTION: GAME 0x101b07b0
unsigned int GAM_101b07b0(int a, int b, unsigned int c)
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *p = g_plList.m_players[i];
        if (p->m_10 == c && p->m_0c == b && p->m_08 == a) {
            unsigned int v = (unsigned int)g_plList.m_players[i]->m_10c;
            if (v < 10000)
                COM_message("A sakra: %d", v);
            return v;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x101bafc0
void SC_P_SetToHeli(s_SC_plHandle *h, char *name, unsigned int i)
{
    if (!h)
        return;
    c_COM_Heli *heli = COM_HELI_Get(name);
    if (!heli) {
        COM_message("SC_P_SetToHeli: %s not found", name);
        return;
    }
    s_GAM_PL_1c *e = ((s_GAM_heliV *)heli)->Entry(i);
    if (!e) {
        COM_message("SC_P_SetToHeli: index %d out of range", i);
        return;
    }
    h->m_pl->Func_1017d1d0(heli, e, 1);
}

// FUNCTION: GAME 0x101bb060
void SC_P_SetToShip(s_SC_plHandle *h, char *name, unsigned int i)
{
    if (!h)
        return;
    c_COM_Ship *ship = COM_SHIP_Get(name);
    if (!ship) {
        COM_message("SC_P_SetToShip: %s not found", name);
        return;
    }
    s_GAM_PL_1c *e = ((s_GAM_shipV *)ship)->Entry(i);
    if (!e) {
        COM_message("SC_P_SetToShip: index %d out of range", i);
        return;
    }
    h->m_pl->Func_1017cdf0(ship, e);
}

// FUNCTION: GAME 0x101bb110
void SC_P_SetToCar(s_SC_plHandle *h, char *name, unsigned int i)
{
    if (!h)
        return;
    c_COM_Car *car = COM_CAR_Get(name);
    if (!car) {
        COM_message("SC_P_SetToCar: %s not found", name);
        return;
    }
    s_GAM_PL_1c *e = ((s_GAM_carV *)car)->Entry(i);
    if (!e) {
        COM_message("SC_P_SetToCar: index %d out of range", i);
        return;
    }
    h->m_pl->Func_1017cc80(car, e);
}

struct s_GAM_recover {
    float m_pos[3];
    int m_0c;
    int m_10;
    int m_14;
};

// FUNCTION: GAME 0x101bb220
void SC_P_Recover(s_SC_plHandle *h, float *pos, int b)
{
    if (h && h->m_pl) {
        s_GAM_recover r;
        r.m_pos[0] = pos[0];
        r.m_pos[1] = pos[1];
        r.m_pos[2] = pos[2];
        r.m_0c = b;
        r.m_14 = h->m_pl->m_04 == 1;
        r.m_10 = 0;
        h->m_pl->Func_10190a70(&r);
        return;
    }
    COM_message("SC_P_Recover() failed");
}

// FUNCTION: GAME 0x101bb290
void SC_P_Recover2(s_SC_plHandle *h, float *pos, int b, int c)
{
    if (h && h->m_pl) {
        s_GAM_recover r;
        r.m_pos[0] = pos[0];
        r.m_pos[1] = pos[1];
        r.m_pos[2] = pos[2];
        r.m_0c = b;
        r.m_14 = h->m_pl->m_04 == 1;
        r.m_10 = c;
        h->m_pl->Func_10190a70(&r);
        return;
    }
    COM_message("SC_P_Recover() failed");
}

class c_GAM_plNet {
public:
    void Func_101690b0(int a, int b);               // 0x101690b0
};

struct s_SC_plHandleN {
    int m_00;
    unsigned char _04[0xf0];
    c_GAM_player *m_pl;             // +0xf4
    unsigned char _f8[0x2f3c];
    c_GAM_plNet m_3034;             // +0x3034
};

extern int g_1020da80;
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

#pragma pack(push, 1)
struct s_GAM_msgW {
    char m_type;
    char m_01;
    char m_02;
};
#pragma pack(pop)

// FUNCTION: GAME 0x101bb520
void SC_P_ChangeWeapon(s_SC_plHandleN *h, int a, int b)
{
    if (h && h->m_pl) {
        h->m_pl->Func_10176d70(a, b);
        if (g_1020da80) {
            h->m_3034.Func_101690b0(a, b);
        } else {
            s_GAM_msgW m;
            m.m_type = 0x59;
            m.m_01 = (char)a;
            m.m_02 = (char)b;
            GAM_1014b640(h->m_00, &m, 3, 1, 0);
        }
        return;
    }
    COM_message("SC_P_ChangeWeapon() failed");
}

// FUNCTION: GAME 0x101bc1a0
void SC_P_Ai_EnterCar(s_SC_plHandle *h, char *name, int a, s_GAM_vec4 *b)
{
    if (!h)
        return;
    c_COM_Car *car = COM_CAR_Get(name);
    if (!car) {
        COM_message("SC_P_Ai_EnterCar: %s not found", name);
        return;
    }
    h->m_pl->m_678->Func_101a38c0();
    h->m_pl->m_678->EnterCar(car, a, b);
    h->m_pl->m_678->Set27c(0);
}

// FUNCTION: GAME 0x101bc4a0
void SC_P_Ai_EnterHeli(s_SC_plHandle *h, char *name, int a)
{
    if (!h)
        return;
    c_COM_Heli *heli = COM_HELI_Get(name);
    if (!heli) {
        COM_message("SC_P_Ai_EnterHeli: %s not found", name);
        return;
    }
    h->m_pl->m_678->Func_101a38c0();
    h->m_pl->m_678->EnterHeli(heli, a);
    h->m_pl->m_678->Set27c(0);
}

struct s_GAM_pl3a8 {
    unsigned char _00[0x3a8];
    int m[10];
};

// FUNCTION: GAME 0x101ba0d0
int SC_P_GetWeapons(s_SC_plHandle *h, s_SC_P_Create *out)
{
    if (!h)
        return 0;
    s_GAM_pl3a8 *p = (s_GAM_pl3a8 *)h->m_pl;
    if (!p)
        return 0;
    out->weap_knife = p->m[0];
    out->weap_pistol = p->m[1];
    out->weap_main1 = p->m[2];
    out->weap_main2 = p->m[3];
    out->weap_slot1 = p->m[4];
    out->weap_slot6 = p->m[5];
    out->weap_slot7 = p->m[6];
    out->weap_slot8 = p->m[7];
    out->weap_slot9 = p->m[8];
    out->weap_slot10 = p->m[9];
    return 1;
}

// GLOBAL: GAME 0x1080365c
c_ISKE *g_1080365c;

// FUNCTION: GAME 0x101c6bf0
void c_GAM_weapon::Func_101c6bf0()
{
    if (!m_5d && m_10) {
        m_5d = 1;
        ISKE_AddAttObjExt(m_owner->m_iske, m_10, m_def->m_15c, 1);
    }
    if (m_owner->m_04 == 1 && !m_5c && m_0c) {
        m_5c = 1;
        ISKE_AddAttObjExt(g_1080365c, m_0c, m_def->m_154, 0);
    }
}

// FUNCTION: GAME 0x101abdc0
int GAM_101abdc0(c_GAM_player *self)
{
    int a = self->m_08;
    int b = self->m_0c;
    int r = 0;
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *p = g_plList.m_players[i];
        if (p != self && p->m_08 == a && p->m_0c == b && p->m_678 && (~p->m_c8 & 0x2000)
            && p->m_678->Func_101a37d0())
            r = 1;
    }
    return r;
}

// FUNCTION: GAME 0x101ac010
void GAM_ResetAiList(c_GAM_player **list, unsigned int n)
{
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_PL_678 *a = list[i]->m_678;
        if (a) {
            a->m_cc4 = 0;
            a->ResetMove();
            a->ResetState4();
            a->ClearCC4();
            a->m_238 = 0;
        }
    }
}

extern c_GAM_player *g_curPlayer;

// FUNCTION: GAME 0x101bbde0
void SC_P_Ai_SetBattleMode(s_SC_plHandle *h, int mode)
{
    if (!h)
        return;
    int v;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    case 5:
        v = 5;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 4;
        break;
    case 4:
        h->m_pl->m_678->m_218 = g_curPlayer;
        v = 3;
        break;
    default:
        COM_message("SC_P_Ai_SetBattleMode: unknown mode: %d", mode);
        return;
    }
    h->m_pl->m_678->SetMode(v, 0);
}

static __forceinline void SetC8Bit(c_GAM_player *p, int on, unsigned long bit)
{
    unsigned long f = p->m_c8;
    if (on)
        f |= bit;
    else
        f &= ~bit;
    p->m_c8 = f;
}

// FUNCTION: GAME 0x101b9230
void SC_PC_EnableRadioBreak(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableRadioBreak() failed");
        return;
    }
    SetC8Bit(g_curPlayer, on, 0x800);
}

// FUNCTION: GAME 0x101b92c0
void SC_PC_EnableFlashLight(int on)
{
    if (!g_curPlayer) {
        COM_message("SC_PC_EnableFlashLight() failed");
        return;
    }
    SetC8Bit(g_curPlayer, on, 0x10000);
}

// FUNCTION: GAME 0x1013ac30
void GAM_1013ac30(unsigned int i, int a)
{
    if (i < 2)
        g_1080c910[i].Func_101b4300(a);
}

// FUNCTION: GAME 0x101bbb10
int SC_P_GetAmmoInWeap(s_SC_plHandle *h, int i)
{
    c_GAM_weapon *w = h->m_pl->m_weapons[i];
    if (!w)
        return 0;
    return (short)w->m_3c;
}

class c_GAM_pl318 {
public:
    void Func_101927d0();                           // 0x101927d0

    int _00[3];
    int m_0c;                       // +0x0c  number of known enemies
    int m_10;
    int m_14;
    int _18[0x200];
    float m_818;                    // +0x818
    int m_81c;                      // +0x81c
};

#pragma auto_inline(off)
// FUNCTION: GAME 0x101927d0
void c_GAM_pl318::Func_101927d0()
{
    m_10 = 0;
    m_0c = 0;
    m_14 = 0;
    m_818 = 3.402823466e+38f;
    m_81c = 0;
}
#pragma auto_inline(on)

// FUNCTION: GAME 0x101bc3a0
void SC_P_Ai_ForgetEnemies(s_SC_plHandle *h)
{
    if (h)
        ((c_GAM_pl318 *)&h->m_pl->m_678->m_318)->Func_101927d0();
}

class c_GAM_sav58 {
public:
    void Save();                                    // 0x100dc4c0

    float m_00;
    float m_04;
    s_SC_58 m_08;
    s_SC_58 m_60;
    int m_b8;
    s_SC_58 m_bc;
};

// FUNCTION: GAME 0x100dc4c0
void c_GAM_sav58::Save()
{
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_b8, 4);
    GAM_SAV_Extend(&m_bc, 0x58);
    if (m_04 != 0.0f) {
        GAM_SAV_Extend(this, 4);
        GAM_SAV_Extend(&m_08, 0x58);
        GAM_SAV_Extend(&m_60, 0x58);
    } else {
        GAM_SAV_Extend(&g_106a5240, 0x58);
    }
}

struct s_GAM_wmenu {
    int m_a0;
    int m_a4;
    int m_a8;
    float m_ac;
    unsigned int m_b0;
    unsigned int m_b4;
    int m_b8[1];
};

extern s_GAM_wmenu g_1075cda0;

// FUNCTION: GAME 0x1011eca0
void GAM_PickWeaponFromMenu()
{
    g_1075cda0.m_ac = 0.2f;
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (g_curPlayer->m_weaponIds[i] == g_1075cda0.m_b8[g_1075cda0.m_b0]) {
            g_curPlayer->SelectWeaponSlot(i, 0, 0);
            SNDS_PlaySound(0, 0x78b, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x2000, 0, 0);
            g_1075cda0.m_a4 = 3;
            return;
        }
    }
    g_1075cda0.m_a4 = 3;
}

struct s_SC_colFlags {
    unsigned char _00[0x10];
    unsigned int m_10;
};

struct s_SC_nodEx {
    unsigned char _00[0x8c];
    s_SC_colFlags *m_8c;
};

struct s_SC_nod70 {
    unsigned char _00[0x70];
    s_SC_nodEx *m_70;
};

// FUNCTION: GAME 0x101be020
int SC_NOD_GetCollision(s_NOD *root, char *name, int clear)
{
    s_SC_nod70 *n = (s_SC_nod70 *)BES_GetNod(root, name);
    if (!n) {
        COM_message("SC_NOD_GetCollision: [ %s ] not found", name);
        return 0;
    }
    int r;
    if (n->m_70 && n->m_70->m_8c) {
        s_SC_colFlags *c = n->m_70->m_8c;
        unsigned int f = c->m_10;
        r = f & 0x40;
        if (clear)
            c->m_10 = f & ~0x40;
    } else {
        r = 0;
        COM_message("SC_NOD_GetCollision2failed");
    }
    return r;
}

struct s_SC_m16 {
    float m[16];
};

class c_SC_posObj {
public:
    void Func_10032ee0(s_SC_m16 *m);                // 0x10032ee0

    unsigned char _00[0xc];
    s_SC_m16 m_0c;
};

struct s_SC_posRef {
    int _00;
    c_SC_posObj *m_04;
};

static inline void SC_MatPos(c_Vector3 *out, const s_SC_m16 *m)
{
    c_Vector3 r;
    if (!m)
        memset(&r, 0, sizeof(r));
    else {
        float w = 1.0f / m->m[15];
        r.x = w * m->m[12];
        r.y = w * m->m[13];
        r.z = w * m->m[14];
    }
    *out = r;
}

static inline void SC_GetObjPos(c_SC_posObj *p, c_Vector3 *out)
{
    s_SC_m16 tmp;
    p->Func_10032ee0(&tmp);
    SC_MatPos(out, &p->m_0c);
}

// FUNCTION: GAME 0x101bd880
void SC_NOD_GetPivotWorld(s_SC_posRef *r, c_Vector3 *out)
{
    c_SC_posObj *p = r->m_04;
    s_SC_m16 tmp;
    p->Func_10032ee0(&tmp);
    SC_MatPos(out, &p->m_0c);
}

class c_SC_plTp {
public:
    void Func_1018b980(c_Vector3 v);                // 0x1018b980
    void Func_101813f0(int teleport);               // 0x101813f0
    int Func_1018ccc0();                            // 0x1018ccc0
    void Func_1018c800(float t);                    // 0x1018c800

    int _00;
    int m_04;
    unsigned char _08[0x66c];
    int m_674;
};

struct s_SC_plRef {
    unsigned char _00[0xf4];
    c_SC_plTp *m_f4;
};

extern int g_10778140;

// FUNCTION: GAME 0x101ba1c0
void SC_P_SetPos(s_SC_plRef *pl, c_Vector3 *pos)
{
    if (!pl)
        return;
    pl->m_f4->Func_1018b980(*pos);
    pl->m_f4->Func_101813f0(1);
    if (!pl->m_f4->Func_1018ccc0())
        pl->m_f4->Func_1018c800(1.0f);
    c_SC_plTp *p = pl->m_f4;
    if (p->m_04 == 1) {
        p->m_674 = 0;
        g_10778140 = 2;
    }
}

extern void *g_1080d464;
extern int g_10777710;

// FUNCTION: GAME 0x101b4240
void SC_InitXset()
{
    char buf[0x100];
    if (!g_1080d464)
        g_1080d464 = COM_MSHDEF_XLoadSet("G\\Characters\\xset_01.xst");
    COM_REN_Xset_Set(g_1080d464);
    sprintf(buf, "de%sersi%sfam%smo%sg", "v\\v", "on\\", "pde", ".jp");
    if (BF_FileExist(buf)) {
        if (!g_10777710)
            g_10777710 = 2;
    } else {
        if (g_10777710)
            g_10777710 = 2;
    }
}

class c_SC_plSpk {
public:
    c_Vector3 *Func_101814f0();                     // 0x101814f0
};

struct s_SC_plRef2 {
    unsigned char _00[0xf4];
    c_SC_plSpk *m_f4;
};

unsigned int GAM_101d7632(const unsigned short *s);  // 0x101d7632
void GAM_10118ee0(unsigned short *txt, c_Vector3 *pos, c_SC_plSpk *p, int a, int b,
    float *t, float dur, int c, int d);              // 0x10118ee0

// STUB: GAME 0x101ba610 duration temp register choice (eax vs ecx)
void SC_P_SpeechMes3W(s_SC_plRef2 *pl, unsigned short *txt, float *time, int c)
{
    if (!pl)
        return;
    c_SC_plSpk *p = pl->m_f4;
    if (!p)
        return;
    float t;
    if (time)
        t = *time;
    else
        t = 0.0f;
    float dur;
    GAM_10118ee0(txt, p->Func_101814f0(), p, 0, 0, &t,
        dur = (float)(GAM_101d7632(txt) * 80 + 1000) * 0.001f, c, 0);
    if (time)
        *time = t + dur;
}

class c_SC_aiSt {
public:
    void Func_101a4040();                           // 0x101a4040

    unsigned char _00[0x20];
    int m_20;
    unsigned char _24[0x2c];
    int m_50;
    unsigned char _54[0xc];
    int m_60;
    unsigned char _64[0x10c];
    int m_170;
    unsigned char _174[0x68];
    int m_1dc;
    unsigned char _1e0[0x38];
    void *m_218;
    unsigned char _21c[0x1c];
    int m_238;
    unsigned char _23c[0xa88];
    int m_cc4;
};

struct s_SC_aiOwner {
    unsigned char _00[0x678];
    c_SC_aiSt *m_678;
};

// FUNCTION: GAME 0x101abf90
void SC_AI_ResetToPlayer(s_SC_aiOwner **list, unsigned int n)
{
    if (!g_curPlayer)
        return;
    if (n <= 0)
        return;

    while (n) {
        c_SC_aiSt *s = (*list)->m_678;
        if (s) {
            c_GAM_player *player = g_curPlayer;
            s->m_20 = 0;
            s->m_50 = 0;
            s->m_60 = 0;
            s->m_170 = 0;
            s->Func_101a4040();
            if (s->m_1dc == 4)
                s->m_1dc = 0;
            s->m_cc4 = 0;
            s->m_238 = 1;
            s->m_218 = player;
        }
        ++list;
        --n;
    }
}

struct s_SC_animHdr {
    int _00;
    int _04;
    float m_08;
    unsigned int m_0c;
};

class c_GAM_ad280 {
public:
    void Release();                                 // 0x101ad280
    void ForceAnim_DoStatic(char *name);            // 0x101ad490
    void Destroy();                                 // 0x101ac200

    unsigned char _00[0x54];
    int m_54;
    int m_58;
    int m_5c;
    float m_60;
    unsigned char _64[8];
    s_NOD *m_6c;
    unsigned char _70[0x24];
    struct s_SC_fpvRes *m_94[8];
    unsigned char _b4[0x40c];
    c_ske_stream *m_4c0[5];
    c_ske_stream *m_4d4;
};

// FUNCTION: GAME 0x101ad490
void c_GAM_ad280::ForceAnim_DoStatic(char *name)
{
    if (!name) {
        if (m_54 == 4) {
            m_5c = (int)name;
            m_54 = 3;
            m_60 = 0.2f;
        }
        return;
    }
    if (!BF_FileExist(name))
        COM_message("s_GAM_FPV::ForceAnim_DoStatic('%s') : file not found", name);
    Release();
    m_4d4 = SKE_LoadAnimData(name);
    if (m_4d4) {
        m_54 = 4;
        m_5c = 0;
        s_SC_animHdr *h = *(s_SC_animHdr **)m_4d4;
        float v = (float)(h->m_0c - 1) / h->m_08;
        m_58 = 5;
        m_60 = v;
    }
}

class c_SC_aiMem {
public:
    void Func_10193240(void *e);                    // 0x10193240
};

class c_SC_aiSt2 {
public:
    void Func_101a4040();                           // 0x101a4040
    void Forget(void *e);                           // 0x101b5450
};

#define AIF(o) (*(void **)((char *)this + (o)))
#define AII(o) (*(int *)((char *)this + (o)))

// FUNCTION: GAME 0x101b5450
void c_SC_aiSt2::Forget(void *e)
{
    ((c_SC_aiMem *)((char *)this + 0x318))->Func_10193240(e);
    if (AIF(0x280) == e)
        AIF(0x280) = 0;
    if (AIF(0x218) == e) {
        AIF(0x218) = 0;
        AII(0x20) = 0;
        AII(0x50) = 0;
        AII(0x60) = 0;
        AII(0x170) = 0;
        Func_101a4040();
    }
    if (AIF(0xe0c) == e) {
        AIF(0xe0c) = 0;
        AII(0x20) = 0;
        AII(0x50) = 0;
        AII(0x60) = 0;
        AII(0x170) = 0;
        Func_101a4040();
    }
    if (AIF(0x1e0) == e) {
        AIF(0x1e0) = 0;
        AII(0x1dc) = 0;
        AII(0x18c) = 0;
    }
    if (AII(0x2b4) == 1 && AIF(0x2b8) == e) {
        AII(0x2b4) = 0;
        AIF(0x2b8) = 0;
    }
    if (AII(0x1e8) && AIF(0x1f0) == e)
        AII(0x1e8) = 0;
    if (AIF(0xc68) == e) {
        AIF(0xc68) = 0;
        AII(0xc64) = 0;
    }
    if (AIF(0xdac) == e)
        AIF(0xdac) = 0;
}

class c_SC_resOwner {
public:
    void Func_10042730(void *p);                    // 0x10042730
};

struct s_SC_fpvRes {
    void Unref();

    c_SC_resOwner *m_00;
    int _04;
    void *m_08;
    unsigned char _0c[0x50];
    void *m_5c;
    int m_60;
    int m_64;
    void *m_68;
};

static inline void SC_HeapFreeP(void *p)
{
    if (p)
        HeapFree(g_heap, 0, p);
}

inline void s_SC_fpvRes::Unref()
{
    if (--m_60 == 0) {
        if (m_00)
            m_00->Func_10042730(&m_64);
        if (m_08) {
            HeapFree(g_heap, 0, m_08);
            m_08 = 0;
        }
        if (m_68) {
            HeapFree(g_heap, 0, m_68);
            m_68 = 0;
        }
        if (m_5c) {
            HeapFree(g_heap, 0, m_5c);
            m_5c = 0;
        }
        SC_HeapFreeP(this);
    }
}

// FUNCTION: GAME 0x101ac200
void c_GAM_ad280::Destroy()
{
    int i;
    Release();
    for (i = 0; i < 5; i++) {
        if (m_4c0[i]) {
            ISKE_Release_c_AnimData(m_4c0[i]);
            m_4c0[i] = 0;
        }
    }
    if (m_6c) {
        BES_ReleaseNOD(m_6c);
        m_6c = 0;
    }
    for (i = 0; i < 8; i++) {
        if (m_94[i]) {
            m_94[i]->Unref();
            m_94[i] = 0;
        }
    }
}

struct s_SC_tbl12 {
    int m_00;
    void *m_04;
    void *m_08;
};

// GLOBAL: GAME 0x108125e0
unsigned int g_108125e0;
// GLOBAL: GAME 0x108125e4
unsigned int g_108125e4;
// GLOBAL: GAME 0x108125e8
s_SC_tbl12 *g_108125e8;

// FUNCTION: GAME 0x101bda70
void SC_ClearTable(int freeAll)
{
    for (unsigned int i = 0; i < g_108125e4; i++) {
        g_108125e8[i].m_00 = 0;
        if (g_108125e8[i].m_04) {
            HeapFree(g_heap, 0, g_108125e8[i].m_04);
            g_108125e8[i].m_04 = 0;
        }
        if (g_108125e8[i].m_08) {
            HeapFree(g_heap, 0, g_108125e8[i].m_08);
            g_108125e8[i].m_08 = 0;
        }
    }
    g_108125e4 = 0;
    if (freeAll) {
        if (g_108125e8) {
            HeapFree(g_heap, 0, g_108125e8);
            g_108125e8 = 0;
        }
        g_108125e0 = 0;
    }
}

void GAM_1008be50(s_NOD *a, s_NOD *b, int c); // 0x1008be50

// FUNCTION: GAME 0x101bdb20
void SC_NOD_ApplyDSTR()
{
    for (unsigned int i = 0; i < g_108125e4; i++) {
        char *name = (char *)g_108125e8[i].m_04;
        s_NOD *root = (s_NOD *)g_108125e8[i].m_00;
        char *child = (char *)g_108125e8[i].m_08;
        s_NOD *n = BES_GetNod(root, name);
        if (!n) {
            COM_message("SC_NOD_SetDSTR: [ %s ] not found", name);
            return;
        }
        s_NOD *c;
        if (child) {
            if (COM_TXT_strings_same(name, child))
                c = n;
            else {
                c = BES_GetChild(n, child);
                if (!c) {
                    COM_message("SC_NOD_SetDSTR: child [ %s ] not found", child);
                    return;
                }
            }
        } else
            c = 0;
        GAM_1008be50(n, c, 1);
    }
    SC_ClearTable(0);
}

struct s_SC_sndSrc {
    int _00;
    c_Vector3 *m_04;
};

// FUNCTION: GAME 0x101bd5e0
void SC_SND_PlaySound3Dlink(unsigned long id, s_SC_sndSrc *src, float *t)
{
    float v;
    if (t)
        v = *t;
    else
        v = 0.0f;
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(src->m_04, 2, 0), 2, 0, 0x80001000, (int)(v * 1000.0f), 0);
    unsigned long len;
    if (id && t && SNDS_GetSoundLength(id, &len))
        *t += len * 0.001f;
}

struct s_SC_range;
float GAM_RangeLen(s_SC_range *r);                  // 0x10032bc0
int GAM_RangeSample(s_SC_range *r, float t, float *out, int f); // 0x10032460

struct s_SC_pathObj {
    int _00;
    s_SC_range *m_04;
};

s_SC_pathObj *SC_GetPathObj(int id);                // 0x100cfc60

// FUNCTION: GAME 0x101beac0
int SC_NOD_GetPosFromANM(int id, float t, c_Vector3 *out)
{
    struct {
        c_Vector3 pos;
        float rest[7];
    } buf;

    s_SC_pathObj *p = SC_GetPathObj(id);
    if (p && p->m_04) {
        float len = GAM_RangeLen(p->m_04);
        s_SC_range *r = p->m_04;
        if (GAM_RangeSample(r, (float)fmod(t, len), &buf.pos.x, 0)) {
            *out = buf.pos;
            return 1;
        }
    }
    return 0;
}

struct s_SC_light44 {
    c_Vector3 m_pos;
    float m_0c;
    float m_10, m_14, m_18;
    float m_1c;
    unsigned long m_20;
    int _24;
    c_Vector3 m_col;
    int _34[4];
};

// FUNCTION: GAME 0x101bfd40
void SC_CreateLight(s_SC_light *d)
{
    s_SC_light44 l;
    unsigned long fl;
    memset(&l, 0, sizeof(l));
    l.m_pos.x = d->r;
    l.m_pos.y = d->g;
    l.m_pos.z = d->b;
    l.m_0c = d->rad;
    l.m_10 = 0.0f;
    l.m_14 = 0.0f;
    l.m_18 = 0.0f;
    l.m_1c = 1.0f;
    l.m_20 = 0x80;
    l.m_col = d->pos;
    if (d->decrease_radius)
        fl |= 1;
    COM_ExLight_Add((s_lig_light *)&l, d->time, fl);
}


struct s_SC_nodEnt {
    int _00;
    c_SC_posObj *m_04;
    unsigned char _08[0x74];
    int m_7c;
    int *m_80;
};

struct s_SC_entPos {
    c_Vector3 m_pos;
    int m_0c;
};

// FUNCTION: GAME 0x101c0250
int SC_GetScriptHelper(char *name, s_SC_entPos *out)
{
    if (!g_1022fc90)
        return 0;
    s_SC_nodEnt *e = (s_SC_nodEnt *)BES_GetNodEntity(g_1022fc90, name);
    if (!e || e->m_7c != 0x10)
        return 0;
    c_SC_posObj *p = e->m_04;
    s_SC_m16 tmp;
    p->Func_10032ee0(&tmp);
    SC_MatPos(&out->m_pos, &p->m_0c);
    out->m_0c = *e->m_80;
    return 1;
}

struct s_SC_nodCore {
    int _00;
    unsigned int m_04;
    unsigned int **m_08;
    unsigned char _0c[0x50];
    s_SC_NOD_transform *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_SC_nodHdr {
    int _00;
    s_SC_nodCore *m_04;
};

// FUNCTION: GAME 0x101be4b0
void SC_NOD_SetTransform(s_NOD *n, s_SC_NOD_transform *m)
{
    s_SC_nodHdr *h = (s_SC_nodHdr *)n;
    s_SC_NOD_transform *d = h->m_04->m_5c;
    d->loc = m->loc;
    d->rot.x = m->rot.x;
    d->rot.y = m->rot.y;
    d->rot.z = m->rot.z;
    d->scale.x = m->scale.x;
    d->scale.y = m->scale.y;
    d->scale.z = m->scale.z;
    h->m_04->m_64 |= 0xc;
    s_SC_nodCore *c = h->m_04;
    for (unsigned int i = 0; i < c->m_04; i++)
        *c->m_08[i] |= 4;
    c_PHS_do *o = BES_GetFirstDobj(n);
    if (o)
        PHS_ObjectIsTeleported(o);
}

void *GAM_MWP_Find(char *name);                     // 0x101d0d30

// FUNCTION: GAME 0x101bb180
void SC_P_SetToSceneMwp(s_SC_plHandle *h, char *name)
{
    void *w = GAM_MWP_Find(name);
    if (!w) {
        COM_message("SC_P_SetToSceneMwp(,'%s'): mwp not found", name);
        return;
    }
    h->m_pl->SetToSceneMwp(w);
}

// FUNCTION: GAME 0x101bb650
float SC_P_GetDistance(s_SC_plHandle *a, s_SC_plHandle *b)
{
    if (a && a->m_pl && b && b->m_pl) {
        c_Vector3 p;
        p = b->m_pl->Get_d0();
        c_Vector3 d = *a->m_pl->GetPos() - p;
        return (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    }
    COM_message("SC_P_GetDistance() failed");
    return 3.4028235e38f;
}

struct s_SC_grpMem {
    unsigned char _00[8];
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
};

class c_SC_grp {
public:
    void AddPl(s_SC_grpMem *p);                     // 0x100c7660
    void RemPl(s_SC_grpMem *p);                     // 0x100c76c0
};

struct s_SC_plHandleG {
    unsigned char _00[0x14];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    int m_1c;                       // +0x1c
    unsigned char _20[0xd4];
    s_SC_grpMem *m_f4;              // +0xf4
};

// FUNCTION: GAME 0x101b9fe0
void SC_P_ChangeSideGroupMemId(s_SC_plHandleG *h, int side, int group, int mem)
{
    if (!h->m_f4) {
        COM_message("SC_P_ChangeSideGroupMemId() failed");
        return;
    }
    c_SC_grp *g = (c_SC_grp *)g_106adef0.Find(h->m_14, h->m_18);
    if (g)
        g->RemPl(h->m_f4);
    else
        COM_message("SC_P_ChangeSideGroupMemId() warning 1");
    s_SC_grpMem *p = h->m_f4;
    h->m_14 = side;
    h->m_18 = group;
    h->m_1c = mem;
    p->m_08 = side;
    p->m_0c = group;
    p->m_10 = mem;
    g = (c_SC_grp *)g_106adef0.Find(side, group);
    if (g)
        g->AddPl(h->m_f4);
    else
        COM_message("SC_P_ChangeSideGroupMemId() warning 2");
}

class c_SC_lightState {
public:
    void Load(char *buf, unsigned long &pos);

    int m_00;                       // +0x00
    float m_04;                     // +0x04
    s_SC_58 m_08;                   // +0x08
    s_SC_58 m_60;                   // +0x60
    int m_b8;                       // +0xb8
    s_SC_58 m_bc;                   // +0xbc
};

// FUNCTION: GAME 0x100dc530
void c_SC_lightState::Load(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_b8, buf, pos, 4);
    GAM_SAV_Get(&m_bc, buf, pos, 0x58);
    if (m_04 != 0.0f) {
        GAM_SAV_Get(&m_00, buf, pos, 4);
        GAM_SAV_Get(&m_08, buf, pos, 0x58);
        GAM_SAV_Get(&m_60, buf, pos, 0x58);
    } else {
        GAM_SAV_Get(&g_106a5240, buf, pos, 0x58);
        COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_106a5240);
        COM_REN_SetSceneLightFog((s_COM_SceneLightFog *)&g_106a5240.v[0x24]);
    }
}

struct s_SC_vaEnt {
    unsigned char _00[8];
    char m_name[0x50];              // +0x08
    unsigned char m_58;             // +0x58
};

struct s_SC_viewAnim {
    void Reset();                                   // 0x100d0230

    char m_name[0x80];              // +0x00
    s_GAM_cfc60 *m_80;              // +0x80
    int m_84;
    int m_88;
    int m_8c;
    s_SC_vaEnt *m_90;
    float m_94;
    float m_98;
};

// GLOBAL: GAME 0x10777650
s_SC_viewAnim g_10777650;

// FUNCTION: GAME 0x101b9400
void SC_SetViewAnimEx(char *file, int a, int b, int c, s_SC_vaEnt *e)
{
    g_10777650.Reset();
    if (!file)
        return;
    if (!BF_FileExist(file)) {
        COM_message("SC_SetViewAnimEx(%s) - file not found", file);
        return;
    }
    s_GAM_cfc60 *r = GAM_100cfc60((int)file);
    if (r) {
        g_10777650.m_80 = r;
        strcpy(g_10777650.m_name, file);
        g_10777650.m_84 = a;
        g_10777650.m_88 = b;
        g_10777650.m_8c = c;
        g_10777650.m_90 = e;
        if (e && !(e->m_58 & 8)) {
            COM_message("SC_SetViewAnimEx() - link_nod [%s] is not an entity", e->m_name);
            g_10777650.m_90 = 0;
        }
        void *m4 = r->m_04;
        g_10777650.m_94 = GAM_10032b80(m4, a);
        r = (s_GAM_cfc60 *)r->m_04;
        g_10777650.m_98 = GAM_10032b80(r, b);
    } else
        COM_message("SC_SetViewAnim( '%s' ) failed", file);
}

struct s_SC_dynView {
    unsigned char _00[0x10];
    c_Vector3 m_10;                 // +0x10
    int m_1c;                       // +0x1c
    float m_20;                     // +0x20
    unsigned char _24[0x4c];
    c_Vector3 m_70;                 // +0x70
    unsigned char _7c[0xf0];
};

struct s_SC_dynEnt {
    unsigned char _00[0x8c];
    c_PHS_do *m_8c;                 // +0x8c
};

struct s_SC_dynNod {
    unsigned char _00[0x70];
    s_SC_dynEnt *m_70;              // +0x70
};

// FUNCTION: GAME 0x101bdc60
void SC_NOD_AddDynamic(s_NOD *root, char *name, s_SC_OBJ_dynamic *a)
{
    s_SC_dynView d;
    s_SC_dynNod *n = (s_SC_dynNod *)BES_GetNod(root, name);
    if (!n) {
        COM_message("SC_NOD_AddDynamic: [ %s ] not found", name);
        return;
    }
    s_SC_dynEnt *e = n->m_70;
    if (e && e->m_8c) {
        PHS_GetObjectKinetics(e->m_8c, (c_PHS_dynamo *)&d);
        d.m_10 = a->velocity;
        if (a->rot_speed != 0.0f) {
            d.m_1c = 1;
            d.m_20 = a->rot_speed;
            d.m_70 = a->rot_axis;
        } else
            d.m_1c = 0;
        PHS_SetObjectKinetics(e->m_8c, (c_PHS_dynamo *)&d);
    } else
        COM_message("SC_NOD_AddDynamic failed");
}

// FUNCTION: GAME 0x101bc920
void SC_Ai_SetBattleModeExt(int side, int group, int mode, c_Vector3 *pos)
{
    unsigned int num = g_106adef0.m_sides[side].m_groups[group].m_numMembers;
    int v;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    case 5:
        v = 5;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 4;
        break;
    case 4:
        v = 3;
        break;
    default:
        COM_message("SC_P_Ai_SetBattleModeExt: unknown mode: %d", mode);
        return;
    }
    for (unsigned int i = 0; i < num; i++) {
        if (g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678) {
            g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678->SetMode(v, pos);
            if (v == 3)
                g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678->m_218 = g_curPlayer;
        }
    }
}

struct s_SC_itmNod {
    unsigned char _00[0x18];
    s_SC_posRef *m_18;
};

struct s_SC_posRef2 {
    int _00;
    s_SC_posRef *m_04;
};

// FUNCTION: GAME 0x101bd170
int SC_Item_GetPos(int id, c_Vector3 *out)
{
    s_SC_itmNod *it = (s_SC_itmNod *)GAM_100cd590(id);
    if (it) {
        SC_GetObjPos(((s_SC_posRef *)it->m_18->m_04)->m_04, out);
        return 1;
    }
    return 0;
}

struct s_SC_posObjEx {
    float GetRot() { return m_5c[5]; }

    unsigned char _00[0x5c];
    float *m_5c;
};

// FUNCTION: GAME 0x101bf7b0
void SC_GetPos_VecRz(c_SC_posObj *p, c_Vector3 *out, float *rot)
{
    if (out)
        SC_GetObjPos(p, out);
    if (rot)
        *rot = ((s_SC_posObjEx *)p)->GetRot();
}

struct s_SC_c5e00Ex {
    void Func_100c7710();                           // 0x100c7710

    unsigned char _00[0x14];
    c_GAM_player *m_14;
};

struct s_SC_teamTabEx {
    void Func_100c5d70(c_GAM_player *p);            // 0x100c5d70
};

// FUNCTION: GAME 0x101bca50
void SC_Ai_SetPeaceMode(int side, int group, int mode)
{
    int v;
    unsigned int num = g_106adef0.m_sides[side].m_groups[group].m_numMembers;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 3;
        break;
    default:
        COM_message("SC_Ai_SetPeaceMode: unknown mode: %d", mode);
        return;
    }
    for (unsigned int i = 0; i < num; i++) {
        if (g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678) {
            g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678->Func_1019e9e0(v);
            g_106adef0.m_sides[side].m_groups[group].m_members[i]->m_678->Func_101a38c0();
        }
    }
    if (mode == 2) {
        ((s_SC_c5e00Ex *)g_106adef0.Find(side, group))->Func_100c7710();
        c_GAM_player *lead = ((s_SC_c5e00Ex *)g_106adef0.Find(side, group))->m_14;
        ((s_SC_teamTabEx *)&g_106adef0)->Func_100c5d70(lead);
    }
}

struct s_GAM_glowEnt;
extern s_GAM_glowEnt **g_106ad2a8;
extern unsigned int g_106aff10;

struct s_SC_itmEnt {
    unsigned char _00[0x18];
    s_SC_posRef2 *m_18;
    int m_1c;
};

static inline c_Vector3 SC_ObjPosV(c_SC_posObj *p)
{
    s_SC_m16 tmp;
    p->Func_10032ee0(&tmp);
    c_Vector3 r;
    const s_SC_m16 *m = &p->m_0c;
    if (!m)
        memset(&r, 0, sizeof(r));
    else {
        float w = 1.0f / m->m[15];
        r.x = w * m->m[12];
        r.y = w * m->m[13];
        r.z = w * m->m[14];
    }
    return r;
}

// FUNCTION: GAME 0x100ce3a0
void SC_Items_InSphere(s_SC_itmEnt **out, unsigned int *count, s_sphere *s)
{
    float r2 = s->radius * s->radius;
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_SC_itmEnt *e = ((s_SC_itmEnt **)g_106ad2a8)[i];
        if (e->m_1c) {
            c_Vector3 d = SC_ObjPosV(e->m_18->m_04->m_04) - s->pos;
            if (d.x * d.x + d.y * d.y + d.z * d.z < r2) {
                *out = ((s_SC_itmEnt **)g_106ad2a8)[i];
                n++;
                out++;
                if (n == *count)
                    return;
            }
        }
    }
    *count = n;
}

extern int g_1020da7c;

struct s_SC_itmRm {
    int _00;
    void *m_04;
    int m_08;
    unsigned char _0c[0xc];
    s_SC_posRef2 *m_18;
};

// FUNCTION: GAME 0x100cd650
void GAM_ITEMS_Remove(s_sphere *s, int id)
{
    if (g_1020da7c != 2) {
        COM_message("GAM_ITEMS_Remove() valid in single game only");
        return;
    }
    float r2 = s->radius * s->radius;
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_SC_itmRm *e = ((s_SC_itmRm **)g_106ad2a8)[i];
        if (e->m_08 == id) {
            c_Vector3 d = s->pos - SC_ObjPosV(e->m_18->m_04->m_04);
            if (d.x * d.x + d.y * d.y + d.z * d.z < r2) {
                GAM_100cc760(((s_SC_itmRm **)g_106ad2a8)[i]->m_04, 0, 0);
                i--;
            }
        }
    }
}

struct s_SC_mapEnt {
    unsigned char _00[0xc];
    unsigned char _0c[0x50];
    c_Vector3 *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_SC_mapNod {
    int _00;
    s_SC_mapEnt *m_04;
    char m_name[0x60];              // +0x08
    unsigned int m_68;
    s_SC_mapNod **m_6c;
};

struct s_SC_mapPos {
    unsigned char _00[0xc];
    c_Vector3 m_0c;
    float m_18;
    float m_1c;
    int m_20;
    c_Vector3 m_24;
};

// FUNCTION: GAME 0x1011b320
void SC_CollectMapPos(s_SC_mapPos *out, unsigned int *n, s_SC_mapNod *nod)
{
    if (nod->m_name[0] == 'c' && nod->m_name[1] == '@') {
        out[*n].m_18 = (float)atof(nod->m_name + 2);
        int i = 2;
        while (nod->m_name[i] != ',' && nod->m_name[i])
            i++;
        if (nod->m_name[i]) {
            out[*n].m_1c = (float)atof(nod->m_name + i + 1);
            out[*n].m_20 = 0;
            s_SC_mapEnt *e = nod->m_04;
            e->m_5c->y = -0.009f;
            e->m_64 |= 4;
            out[*n].m_0c = SC_ObjPosV((c_SC_posObj *)nod->m_04);
            out[*n].m_24 = *nod->m_04->m_5c;
            (*n)++;
        } else
            COM_message("Wrong map position dummy: %s", nod->m_name);
    }
    for (unsigned int j = 0; j < nod->m_68; j++)
        SC_CollectMapPos(out, n, nod->m_6c[j]);
}

struct s_SC_iskeV {
    unsigned char _00[0xc];
    void *m_0c;
};

// FUNCTION: GAME 0x101ae720
void GAM_LoadHands(char *name)
{
    char buf[0x100];
    if (COM_TXT_strings_same((char *)&g_10803618, name))
        return;
    sprintf(buf, "g\\characters\\hands\\%s", name);
    if (!BF_FileExist(buf)) {
        COM_message("Hands not found: %s", buf);
        return;
    }
    if (g_10803658) {
        XBES_Remove_Scene(g_10803658);
        BES_ReleaseNOD(g_10803658);
        g_10803658 = NULL;
    }
    strcpy((char *)&g_10803618, name);
    g_10803658 = BES_Load(buf, 8, 0);
    if (g_10803658) {
        XBES_Add_Scene(g_10803658);
        g_1080365c = BES_GetFirst_ISKE(g_10803658);
        ((s_SC_iskeV *)g_1080365c)->m_0c = HeapAlloc(g_heap, 0, 0x120);
        BES_NOD_SetI3DobjFlags(g_10803658, 0xc00);
    }
    g_10803618.Func_101ac350(1, 0);
}
