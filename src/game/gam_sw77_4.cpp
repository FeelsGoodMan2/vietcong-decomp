// Swarm 77, part 4: registers the SC_* functions a script may call.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

class c_COM_Car;
class c_COM_Heli;
class c_COM_Ship;
class c_GAM_PL_18;
class c_GAM_manm;
class c_GAM_plyC;
class c_MANM_Animation;
class c_SC_posObj;
class c_Vector3;
struct s_COM_wp_blocker;
struct s_EFF;
struct s_GAM_PL_10c;
struct s_GAM_col70;
struct s_GAM_manmTgt;
struct s_GAM_mpP;
struct s_GAM_netP;
struct s_GAM_nodW;
struct s_GAM_pl20;
struct s_GAM_plB;
struct s_GAM_shell14;
struct s_GAM_sphere;
struct s_GAM_spkRef;
struct s_GAM_twInit;
struct s_GAM_v3;
struct s_GAM_v3f;
struct s_GAM_v3m;
struct s_GAM_v3pk;
struct s_GAM_vec4;
struct s_NOD;
struct s_SC_10c;
struct s_SC_2d98;
struct s_SC_2f68;
struct s_SC_5c;
struct s_SC_9fd0;
struct s_SC_BombInfo;
struct s_SC_Car_AddEntry;
struct s_SC_Car_AddWheel;
struct s_SC_Car_Init;
struct s_SC_DebriefInfo;
struct s_SC_Heli_Init;
struct s_SC_MP_EnumPlayers;
struct s_SC_MP_SRV_settings;
struct s_SC_MP_hud;
struct s_SC_MissionSave;
struct s_SC_NOD_transform;
struct s_SC_OBJ_dynamic;
struct s_SC_PHS_IWantToFloat;
struct s_SC_P_Create;
struct s_SC_P_getinfo;
struct s_SC_P_intel;
struct s_SC_Ship_Init;
struct s_SC_entPos;
struct s_SC_flags58;
struct s_SC_light;
struct s_SC_obj08;
struct s_SC_obj0c;
struct s_SC_objHas04;
struct s_SC_plHandle;
struct s_SC_plHandle0;
struct s_SC_plHandleG;
struct s_SC_plHandleN;
struct s_SC_plHandleV;
struct s_SC_plRef;
struct s_SC_plRef2;
struct s_SC_posRef;
struct s_SC_sndSrc;
struct s_SC_sph;
struct s_SC_systime;
struct s_SC_vaEnt;
struct s_sphere;

__declspec(dllimport) int SCR_EnableFnToScript(int h, char *name, void *fn);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) int COM_WP_GetRnd(s_sphere *s, c_Vector3 *pos, int a);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *a, unsigned short *b);

void SC_sgi(unsigned int id, int v);                // 0x101b8bc0
int SC_ggi(unsigned int id);                        // 0x101b8c00
void SC_sgf(unsigned int id, float v);              // 0x101b8c30
float SC_ggf(unsigned int id);                      // 0x101b8c80
void SC_MP_Gvar_SetSynchro(unsigned int id);        // 0x101b8c70
void SC_ZeroMem(void *p, unsigned int size);        // 0x101b8cb0
float SC_GetLineDist(c_Vector3 *p, c_Vector3 *a, c_Vector3 *b); // 0x101b8cd0
float SC_GetLineDistXY(c_Vector3 *p, c_Vector3 *a, c_Vector3 *b); // 0x101b8d80
int SC_IsNear2D(c_Vector3 *a, c_Vector3 *b, float r); // 0x101b8e70
int SC_IsNear3D(const c_Vector3 *a, const c_Vector3 *b, float r); // 0x101b8eb0
float SC_2VectorsDist(c_Vector3 *a, c_Vector3 *b);  // 0x101b8f20
float SC_VectorLen(c_Vector3 *v);                   // 0x101b8f70
float SC_VectorLen2(c_Vector3 *v);                  // 0x101b8fa0
float SC_rndf(float max);                           // 0x101b8fd0
float SC_sqrt(float x);                             // 0x101b8ff0
float SC_fmod(float a, float b);                    // 0x101b9000
float SC_sin(float x);                              // 0x101b9010
float SC_cos(float x);                              // 0x101b9020
float SC_atan2(float y, float x);                   // 0x101b9030
void SC_EventImpuls(char *name);                    // 0x101b9300
void SC_EventEnable(char *name, int on);            // 0x101b9330
int SC_KeyJustPressed(unsigned long key);           // 0x101b9370
int SC_KeyPressed(unsigned long key);               // 0x101b9380
int SC_MissionCompleted();                          // 0x101b9390
int SC_MissionFailed();                             // 0x101b93a0
int SC_MissionFailedEx(unsigned long a, unsigned long b); // 0x101b93b0
int SC_MissionDone();                               // 0x101b93e0
int SC_TheEnd();                                    // 0x101b93f0
int SC_SetViewAnim(int a, int b, int c, int d);     // 0x101b9500
void SC_SetViewAnimEx(char *file, int a, int b, int c, s_SC_vaEnt *e); // 0x101b9400
int SC_SetMissileTrace(int a, int b);               // 0x101b9520
s_EFF *SC_CreatePtc(unsigned long id, c_Vector3 *pos); // 0x101b9540
void SC_CreatePtc_Ext(unsigned long id, s_NOD *nod, float a, float b, float c, float d); // 0x101b9560
void SC_CreatePtcVec_Ext(unsigned long id, c_Vector3 *pos, float a, float b, float c, float d); // 0x101b9590
void SC_CreatePtcInNodSpace_Ext(unsigned long id, s_NOD *nod, float a, float b, float c, float d); // 0x101b95c0
void SC_Fnt_Write(float a, float b, char *c, float d, unsigned long e); // 0x101b95f0
int SC_Fnt_GetWidth(int a, int b);                  // 0x101b9620
void SC_Fnt_WriteW(float a, float b, unsigned short *c, float d, unsigned long e); // 0x101b9640
int SC_Fnt_GetWidthW(int a, int b);                 // 0x101b9670
void SC_GetScreenRes(float *w, float *h);           // 0x101b9690
void SC_RadioBatch_Begin();                         // 0x101b96f0
void SC_RadioBatch_End();                           // 0x101b9700
void SC_RadistBatch_Begin();                        // 0x101b9710
void SC_RadistBatch_End();                          // 0x101b9720
void SC_RadioSet2D(int v);                          // 0x101b9730
void SC_RadioSet3DButDistanceLimit(int v);          // 0x101b9740
void SC_SpeechSet3Dto3Dincamera(int v);             // 0x101b9750
void SC_RadioBreak_Set(int a);                      // 0x101b9760
void SC_RadioBreak_Get(int a);                      // 0x101b9770
void SC_RadioSetDist(int v);                        // 0x101b9780
void SC_MissionSave(s_SC_MissionSave *p);           // 0x101b9790
void SC_DoExplosion(s_GAM_v3m *pos, int a);         // 0x101b97b0
void SC_ArtillerySupport(int v);                    // 0x101b9820
void SC_SetBombInfo(s_SC_BombInfo *p);              // 0x101b9830
int SC_SetMapFpvModel(int a);                       // 0x101b9850
int SC_MWP_Create(int a);                           // 0x101b9870
void SC_SetSceneVisibilityMult(float x, float y, float z); // 0x101b9880
void SC_SetObjectScript(char *a, char *b);          // 0x101b98a0
void SC_CreateMissile(unsigned int id, c_GAM_plyC *p, c_Vector3 *pos, c_Vector3 *dst); // 0x101b9ac0
int SC_PreloadSound(unsigned long id, int a);       // 0x101b9c00
void SC_FadeSoundPlayer(unsigned long a, float b, float c); // 0x101b9c20
char *SC_Utxt();                                    // 0x101b9c40
unsigned short *SC_Wtxt(unsigned long id);          // 0x101b9c50
s_GAM_mpP *SC_GetNearestPlayer(c_Vector3 *p, float *dist); // 0x101b9c60
void SC_SwitchSceneSCS(char *name, float t);        // 0x101b9d40
void GAM_ITEMS_Remove(s_sphere *s, int id);         // 0x100cd650
void SC_Ai_SetShootOnHeardEnemyColTest(int v);      // 0x101bfd00
void SC_SetMovieBorders(int v);                     // 0x101bfd10
void SC_EnableBloodWhenHit(int v);                  // 0x101bfd20
void SC_CreateLight(s_SC_light *d);                 // 0x101bfd40
void SC_EnableCharacterLOD(int v);                  // 0x101bfde0
void SC_EnableObjectScriptWhileUnipage(s_SC_flags58 *p, int on); // 0x101bfdf0
void SC_PC_EnableHitByAllies(int v);                // 0x101bfe20
void SC_PC_EnablePickup(int v);                     // 0x101bfe40
void SC_PC_GetIntel(s_SC_P_intel *info);            // 0x101bfe90
void SC_PC_SetIntel(s_SC_P_intel *info);            // 0x101bfe50
void SC_SpeachRadio(unsigned long id, unsigned long snd, float *time); // 0x101ba890
void SC_SpeachRadioMes(unsigned long id, unsigned long snd, float *time, int c); // 0x101ba7b0
void SC_SpeechRadio2(unsigned long id, float *time); // 0x101bab20
void SC_SpeechRadioMes2(unsigned long id, float *time, int c); // 0x101baa50
void SC_Radio_Enable(int v);                        // 0x101bace0
void SC_Radio_Disable(int v);                       // 0x101bad60
float SC_RadioGetWillTalk();                        // 0x10118db0
int SC_Radio_Get(int *out);                         // 0x101bad30
int SC_PC_GetPos(c_Vector3 *out);                   // 0x101b9040
s_GAM_PL_10c *SC_PC_Get();                          // 0x101b9080
void SC_PC_SetControl(int v);                       // 0x101b90a0
void SC_PC_EnableMovementAndLooking(int on);        // 0x101b90b0
void SC_PC_EnableMovement(int on);                  // 0x101b90f0
void SC_PC_EnablePronePosition(int on);             // 0x101b9130
void SC_PC_EnableWeaponsUsing(int on);              // 0x101b9170
void SC_PC_EnableExit(int on);                      // 0x101b91b0
void SC_PC_EnableEnter(int on);                     // 0x101b91f0
void SC_PC_EnableRadioBreak(int on);                // 0x101b9230
float SC_PC_PlayFpvAnim(int a);                     // 0x101b9270
float SC_PC_PlayFpvAnim2(int a, int b, int c, int d); // 0x101b9290
int SC_PC_PlayFpvLooped(int a);                     // 0x101b92b0
void SC_PC_EnableFlashLight(int on);                // 0x101b92c0
unsigned long SC_P_Create(s_SC_P_Create *a);        // 0x101b9db0
int SC_P_IsReady(s_SC_plHandle *h);                 // 0x101b9fa0
int *SC_P_GetName(s_SC_9fd0 *p);                    // 0x101b9fd0
void SC_P_ChangeSideGroupMemId(s_SC_plHandleG *h, int side, int group, int mem); // 0x101b9fe0
void SC_P_SetForceClassName(s_SC_plHandle *h, int v); // 0x101ba090
int SC_P_GetWeapons(s_SC_plHandle *h, s_SC_P_Create *out); // 0x101ba0d0
void SC_P_GetPos(s_SC_plHandle *h, c_Vector3 *out); // 0x101ba150
void SC_P_SetPos(s_SC_plRef *pl, c_Vector3 *pos);   // 0x101ba1c0
void SC_P_SetRot(s_SC_plHandle *h, float v);        // 0x101ba240
float SC_P_GetRot(s_SC_plHandle *h);                // 0x101ba260
void SC_P_GetHeadPos(s_SC_plHandle *h, c_Vector3 *out); // 0x101ba280
void SC_P_GetDir(s_SC_plHandle *h, c_Vector3 *out); // 0x101ba190
void GAM_CryptDefinitions();                        // 0x10003180
void SC_P_GetInfo(s_SC_plHandle *h, s_SC_P_getinfo *out); // 0x101ba2c0
void SC_P_DoKill(s_SC_plHandle *h);                 // 0x101ba320
void SC_P_Speach(s_GAM_spkRef *pl, unsigned long id, unsigned long snd, float *time); // 0x101ba430
void SC_P_SpeachMes(s_GAM_spkRef *pl, unsigned long id, unsigned long snd, float *time, int c); // 0x101ba340
void SC_P_Speech2(s_GAM_spkRef *pl, unsigned long id, float *time); // 0x101ba6c0
void SC_P_SpeechMes2(s_GAM_spkRef *pl, unsigned long id, float *time, int c); // 0x101ba520
void SC_P_SpeechMes3W(s_SC_plRef2 *pl, unsigned short *txt, float *time, int c); // 0x101ba610
void SC_P_SpeachRadio(int a, unsigned long id, unsigned long snd, float *time); // 0x101ba970
void SC_P_SetSpeachDist(s_SC_plHandle *h, int v);   // 0x101babf0
void SC_P_SetChat(s_SC_plHandle *h, float v);       // 0x101bac10
int SC_P_CanChat(s_SC_plHandle *h);                 // 0x101bac30
void SC_P_SetHp(s_SC_plHandle *h, float a);         // 0x101bac60
void SC_P_Heal(s_SC_plHandle *h);                   // 0x101bac90
void SC_P_Radio_Enable(int a, int v);               // 0x101bad80
int SC_P_Radio_Used(int a, int v);                  // 0x101badd0
int SC_P_GetBySideGroupMember(int a, int b, int c); // 0x101badf0
void SC_P_DoAnim(s_SC_plHandleV *h, float f);       // 0x101bae10
void SC_P_DoAnimLooped(s_SC_plHandleV *h, float f); // 0x101bae50
void SC_P_ScriptMessage(unsigned long id, unsigned long p1, unsigned long p2); // 0x101bae90
c_GAM_PL_18 *SC_P_IsInCar(s_SC_plHandle *h);        // 0x101baee0
c_GAM_PL_18 *SC_P_IsInCarEx(s_SC_plHandle *h, int *out); // 0x101baf00
c_GAM_PL_18 *SC_P_IsInHeli(s_SC_plHandle *h);       // 0x101baf30
c_GAM_PL_18 *SC_P_IsInShip(s_SC_plHandle *h);       // 0x101baf50
void SC_P_Release(s_SC_plHandle0 *h);               // 0x101baf70
void SC_P_SetToHeli(s_SC_plHandle *h, char *name, unsigned int i); // 0x101bafc0
int SC_P_HasWeapon(s_SC_plHandle *h, int id);       // 0x101bb030
void SC_P_SetToShip(s_SC_plHandle *h, char *name, unsigned int i); // 0x101bb060
void SC_P_ExitShip(s_SC_plHandle *h, int a);        // 0x101bb0d0
void SC_P_ExitHeli(s_SC_plHandle *h, int a);        // 0x101bb0f0
void SC_P_SetToCar(s_SC_plHandle *h, char *name, unsigned int i); // 0x101bb110
void SC_P_SetToSceneMwp(s_SC_plHandle *h, char *name); // 0x101bb180
int SC_P_ExitSceneMwp(s_SC_plHandle *h);            // 0x101bb1c0
unsigned long SC_P_GetHasShoot(s_SC_plHandle *h);   // 0x101bb1d0
int SC_P_GetCurWeap(s_SC_plHandle *h);              // 0x101bb200
void SC_P_Recover(s_SC_plHandle *h, float *pos, int b); // 0x101bb220
void SC_P_Recover2(s_SC_plHandle *h, float *pos, int b, int c); // 0x101bb290
float SC_P_GetWillTalk(s_SC_plHandle *h);           // 0x101bb300
int SC_P_GetTalking(s_SC_plHandle *h);              // 0x101bb330
void SC_P_EnableLonelyWolfKiller(s_SC_plHandle *h, int v); // 0x101bb350
void SC_P_SetFaceStatus(s_SC_plHandle *h, int a, int b); // 0x101bb380
void SC_P_SetHandVariation(s_SC_plHandle *h, unsigned int hand, char var, float f); // 0x101bb3c0
void SC_P_Link3pvEqp(s_SC_plHandle *h, unsigned int slot, int type, const char *name); // 0x101bb400
void SC_P_UnLink3pvEqp(s_SC_plHandle *h, unsigned int slot); // 0x101bb440
void SC_P_SetSpecAnims(s_SC_plHandleV *h, int a);   // 0x101bb470
void SC_P_AddAllAmmo(s_SC_plHandle *h);             // 0x101bb4a0
void SC_P_AddAmmoNoGrenade(s_SC_plHandle *h);       // 0x101bb4e0
void SC_P_ChangeWeapon(s_SC_plHandleN *h, int a, int b); // 0x101bb520
void SC_P_SetSelWeapon(s_SC_plHandle *h, unsigned int slot); // 0x101bb5a0
float SC_P_GetPhase(s_SC_plHandle *h);              // 0x101bb5c0
void SC_P_SetPhase(s_SC_plHandle *h, unsigned int phase); // 0x101bb5f0
float SC_P_GetDistance(s_SC_plHandle *a, s_SC_plHandle *b); // 0x101bb650
void SC_P_SetActive(s_SC_plHandle *h, int on);      // 0x101bb6f0
int SC_P_GetActive(s_SC_plHandle *h);               // 0x101bb720
void SC_P_SetInvisibleForAi(s_SC_plHandle *h, int on); // 0x101bb750
int SC_P_GetInvisibleForAi(s_SC_plHandle *h);       // 0x101bb780
void SC_P_DoHit(s_SC_plHandle *h, char key, float dmg); // 0x101bb7a0
void SC_P_SetRadarColor(s_SC_plHandle *h, int v);   // 0x101bb850
void SC_P_SetNoAmmo(s_SC_plHandle *h);              // 0x101bb880
void SC_P_CloseEyes(s_SC_plHandle *h, int v);       // 0x101bb8b0
void SC_P_RemoveAllSpeech(s_SC_plHandle *h);        // 0x101bb8e0
void SC_P_RemoveAllSpeechEx(s_SC_plHandle *h, int a); // 0x101bb920
void SC_P_SetAmmo(s_SC_plHandle *h, unsigned int type, int count); // 0x101bb960
int SC_P_UsesBinocular(s_SC_plHandle *h);           // 0x101bb990
void SC_P_EnableBinocular(s_SC_plHandle *h, int on); // 0x101bb9b0
void SC_P_EnableHeadEqpFlyOff(s_SC_plHandle *h, int on); // 0x101bba00
void SC_P_EnableHitAnimations(s_SC_plHandle *h, int on); // 0x101bba30
void SC_P_EnableSearchDeathBodies(s_SC_plHandle *h, int on); // 0x101bba60
void SC_P_WriteHealthToGlobalVar(s_SC_plHandle *h, unsigned int id); // 0x101bba90
void SC_P_ReadHealthFromGlobalVar(s_SC_plHandle *h, unsigned int id); // 0x101bbab0
void SC_P_WriteAmmoToGlobalVar(s_SC_plHandle *h, unsigned int a, unsigned int b); // 0x101bbad0
void SC_P_ReadAmmoFromGlobalVar(s_SC_plHandle *h, unsigned int a, unsigned int b); // 0x101bbaf0
int SC_P_GetAmmoInWeap(s_SC_plHandle *h, int i);    // 0x101bbb10
void SC_P_SetAmmoInWeap(s_SC_plHandle *h, int slot, unsigned int n); // 0x101bbb30
void SC_P_SetLinkedView(s_SC_plHandle *h, int b, int c); // 0x101bbb80
int SC_P_Ai_CanSeePlayer(s_SC_plHandle *h, s_SC_plHandle *other, float dist, int need); // 0x101bbba0
int SC_P_IsInSpecStativ(s_SC_plHandle *h);          // 0x101bbbd0
void SC_P_DisableSpeaking(s_SC_plHandle *h, int on); // 0x101bbc10
void SC_P_Ai_SetMode(s_SC_plHandle *h, int mode);   // 0x101bbc70
int SC_P_Ai_GetMode(s_SC_plHandle *h);              // 0x101bbcd0
void SC_P_Ai_SetBattleMode(s_SC_plHandle *h, int mode); // 0x101bbde0
int SC_P_Ai_GetBattleMode(s_SC_plHandle *h);        // 0x101bbe70
void SC_P_Ai_SetBattleModeExt(s_SC_plHandle *h, int mode, c_Vector3 *pos); // 0x101bbd20
void SC_P_Ai_SetPeaceMode(s_SC_plHandle *h, int mode); // 0x101bbee0
int SC_P_Ai_GetPeaceMode(s_SC_plHandle *h);         // 0x101bbf60
int SC_P_Ai_GetSpecTask(s_SC_plHandle *h);          // 0x101bbfc0
void SC_P_Ai_EnableShooting(s_SC_plHandle *h, int a); // 0x101bbff0
void SC_P_Ai_Go(s_SC_plHandle *h, int a);           // 0x101bc050
void SC_P_Ai_Stop(s_SC_plHandle *h);                // 0x101bc090
void SC_P_Ai_SetMoveMode(s_SC_plHandle *h, int a);  // 0x101bc010
void SC_P_Ai_SetMovePos(s_SC_plHandle *h, int a);   // 0x101bc030
void SC_P_Ai_GetProps(s_SC_plHandle *h, int a);     // 0x101bc0b0
void SC_P_Ai_SetProps(s_SC_plHandle *h, int a);     // 0x101bc0d0
void SC_P_Ai_GetGrenateProps(s_SC_plHandle *h, c_Vector3 *out); // 0x101bc0f0
unsigned int SC_P_Ai_GetEnemies(s_SC_plHandle *h);  // 0x101bc120
int SC_P_Ai_GetSureEnemies(s_SC_plHandle *h);       // 0x101bc140
void SC_P_Ai_LookAt(s_SC_plHandle *h, c_Vector3 *a); // 0x101bc160
void SC_P_Ai_EnableSituationUpdate(s_SC_plHandle *h, int a); // 0x101bc180
void SC_P_Ai_EnterCar(s_SC_plHandle *h, char *name, int a, s_GAM_vec4 *b); // 0x101bc1a0
void SC_P_Ai_StepOutCar(s_SC_plHandle *h);          // 0x101bc220
int SC_P_Ai_KnowsAboutPl(s_SC_plHandle *h, s_SC_plHandle *other); // 0x101bc240
void SC_P_Ai_SetBattleProps(s_SC_plHandle *h, c_Vector3 *pos); // 0x101bc270
int SC_P_Ai_GetShooting(s_SC_plHandle *h, int *out); // 0x101bc2c0
float SC_P_Ai_GetDanger(s_SC_plHandle *h);          // 0x101bc300
void SC_P_Ai_SetPreferedWeaponSlot(s_SC_plHandle *h, int a); // 0x101bc330
int SC_P_Ai_GetPreferedWeaponSlot(s_SC_plHandle *h); // 0x101bc350
void SC_P_Ai_ShootAt(s_SC_plHandle *h, c_Vector3 *a, int b); // 0x101bc370
void SC_P_Ai_ForgetEnemies(s_SC_plHandle *h);       // 0x101bc3a0
void SC_P_Ai_HideYourself(s_SC_plHandle *h, int a, int b); // 0x101bc3c0
int SC_P_Ai_LookingAt(s_SC_plHandle *h, int a);     // 0x101bc3f0
void SC_P_Ai_ShouldLookAt(s_SC_plHandle *h, int a, int b); // 0x101bc410
void SC_P_Ai_SetStaticMode(s_SC_plHandle *h, int v); // 0x101bc440
int SC_P_Ai_GetStaticMode(s_SC_plHandle *h);        // 0x101bc480
void SC_P_Ai_EnterHeli(s_SC_plHandle *h, char *name, int a); // 0x101bc4a0
void SC_P_Ai_Drive(s_SC_plHandle *h, int a);        // 0x101bc520
int SC_P_Ai_ThrowGrenade(s_SC_plHandle *h, c_Vector3 *pos, float f); // 0x101bc540
float SC_P_Ai_GetNearestEnemyDist(s_SC_plHandle *h); // 0x101bc5b0
s_GAM_PL_10c *SC_P_Ai_GetNearestEnemy(s_SC_plHandle *h); // 0x101bc5f0
void SC_P_Ai_SetPointmanBreaks(s_SC_plHandle *h, int a, int b); // 0x101bc830
void SC_P_Ai_WalkThruAIs(s_SC_plHandle *h, int on); // 0x101bc870
void SC_P_Ai_SetMedicIngMaxActiveDist(s_SC_plHandle *h, float v); // 0x101bc8b0
void SC_Ai_SetFormationType();                      // 0x101bcbc0
void SC_Ai_SetFormationSize();                      // 0x101bcbd0
int SC_Ai_SetBattleMode(int a, int b, int c);       // 0x101bca30
void SC_Ai_SetBattleModeExt(int side, int group, int mode, c_Vector3 *pos); // 0x101bc920
void SC_Ai_SetPeaceMode(int side, int group, int mode); // 0x101bca50
void SC_Ai_SetPointRuns(int side, int group, int on); // 0x101bcb70
void SC_Ai_ClearCheckPoints(int side, int grp);     // 0x101bcbe0
void SC_Ai_AddCheckPoint(int side, int grp, float *pos, int d); // 0x101bcc10
int SC_Ai_GetCurCheckPoint(unsigned long a, unsigned long b, c_Vector3 *c); // 0x101bcc70
int SC_Ai_SetPlFollow(int side, int grp, int a, int b, int c, int d, int e); // 0x101bcca0
void SC_Ai_PointStopDanger(int side, int group);    // 0x101bccf0
void SC_Ai_StopDanger(int side, int group, float a); // 0x101bcd30
int SC_Ai_GetStealthMode(int side, int group);      // 0x101bcd60
void SC_Ai_SetStealthMode(int side, int group, int v); // 0x101bcda0
void SC_Ai_SetStealthModeOff(int side, int group, int v); // 0x101bcde0
void SC_Ai_SetGroupEnemyUpdate(int side, int group, int v); // 0x101bce30
void SC_Ai_EnableRelaxWalk(int side, int group, int on); // 0x101bce70
s_COM_wp_blocker *SC_Ai_Blocker_Add(void *p);       // 0x101bcec0
void SC_Ai_Blocker_Remove(s_COM_wp_blocker *b);     // 0x101bcee0
void SC_Ai_FakeEnemy_Add(int side, int group, int a, int b, int c); // 0x101bcef0
void SC_Ai_FakeEnemy_Remove(int side, int group, int a); // 0x101bcf40
void GAM_FEDA_Add(const int *v, int x);             // 0x100d1320
void SC_Ai_SetPointmanNormalWalking(int side, int group, int on); // 0x101bc8d0
void SC_P_Ai_Script_WatchPlayer(s_SC_plHandle *h, s_SC_plHandle *target, int a); // 0x101bc630
void SC_P_Ai_UpdateSituation(s_GAM_plB *a, s_GAM_plB *b, int kind); // 0x101bc690
void SC_P_Ai_GetEnemyShotAround(s_SC_plHandle *h, int v); // 0x101bc770
void SC_P_Ai_JumpInNextFrame(s_SC_plHandle *h);     // 0x101bc790
void SC_P_Ai_SetIgnoreFlags(s_SC_plHandle *h, int v); // 0x101bc7b0
int SC_P_Ai_GetIgnoreFlags(s_SC_plHandle *h);       // 0x101bc7d0
void SC_P_Ai_EnableSayTo(s_SC_plHandle *h, int on); // 0x101bc7f0
int SC_GetWp(int a, void *b);                       // 0x101bcf80
void SC_SetSideAlly(unsigned int s1, unsigned int s2, int v); // 0x101bcfa0
int SC_InitSide(int i, int b);                      // 0x101bcff0
int SC_InitSideGroup(int *p);                       // 0x101bd010
int SC_GetGroupPlayers(int side, int group);        // 0x101bd030
void SC_Item_Create(int a, s_GAM_v3m *pos);         // 0x101bd070
void SC_Item_Create2(int id, const s_GAM_v3pk *a, const s_GAM_v3pk *b); // 0x101bd0c0
void SC_Item_Preload(unsigned int id);              // 0x101bd130
int SC_Item_GetPos(int id, c_Vector3 *out);         // 0x101bd170
void SC_SRV_Item_Release(void *a);                  // 0x101bd200
int SC_Item_Find(int v);                            // 0x100cd5d0
int SC_LevScr_Event(int a, int b);                  // 0x101bd220
void SC_StorySkipEnable(int v);                     // 0x101bd240
int SC_NET_FillRecover(s_SC_obj08 *a, int b);       // 0x101bd250
void SC_GetPls(s_GAM_sphere *s, int **out, unsigned int *count); // 0x101bd270
void SC_GetPlsInLine(c_Vector3 *from, c_Vector3 *dir, void **out, unsigned int *num); // 0x101bd340
void SC_SetQFStep(unsigned int v);                  // 0x101bd470
unsigned int SC_GetQFStep();                        // 0x101bd490
void SC_DisplayBinocular(int v);                    // 0x101bd4a0
void SC_DeathCamera_Enable(int v);                  // 0x101bd4b0
int SC_SND_SetEnvironment(unsigned long a, unsigned long b, float c); // 0x101bd4d0
int SC_SND_Ambient_Play(unsigned long id);          // 0x101bd4f0
float SC_SND_GetSoundLen(unsigned long id);         // 0x101bd530
void SC_SND_PlaySound3D(unsigned long id, void *pos); // 0x101bd580
int SC_SND_PlaySound2D(unsigned long id);           // 0x101bd680
void SC_SND_PlaySound3Dpl(unsigned long id, s_SC_plHandle *h, unsigned long a); // 0x101bd6a0
void SC_SND_PlaySound3DSpec(unsigned long id, void *pos, int kind); // 0x101bd6f0
void SC_SND_PlaySound2DSpec(unsigned long id, int side); // 0x101bd770
void SC_SND_PlaySound3Dlink(unsigned long id, s_SC_sndSrc *src, float *t); // 0x101bd5e0
void SC_SND_SetHearableRatio(float r);              // 0x101bd7b0
int SC_SND_CreateCurveSound(int a, int b, int c, int d); // 0x101bd850
void SC_SND_PlayMusic(unsigned long id);            // 0x101bd7c0
void SC_SND_MusicPlay(unsigned long a, unsigned long b); // 0x101bd7e0
void SC_SND_MusicStop(unsigned long a);             // 0x101bd800
void SC_SND_MusicStopFade(unsigned long a, unsigned long b); // 0x101bd810
int SC_SND_MusicFadeVolume(unsigned long a, unsigned long b, unsigned long c); // 0x101bd830
int SC_AGS_Set(int v);                              // 0x100d22d0
int *SC_NOD_GetName(s_SC_obj08 *p);                 // 0x101bd870
void SC_NOD_SetDSTR(int id, char *a, char *b);      // 0x101bd900
void SC_NOD_ResetDSTR(s_NOD *root, char *name);     // 0x101bdbe0
void SC_NOD_GetPivotWorld(s_SC_posRef *r, c_Vector3 *out); // 0x101bd880
void SC_NOD_Detach(s_NOD *root, char *name);        // 0x101bdc20
void SC_NOD_AddDynamic(s_NOD *root, char *name, s_SC_OBJ_dynamic *a); // 0x101bdc60
void SC_NOD_GetWorldPos(void *a, c_Vector3 *b);     // 0x101bdd50
int SC_NOD_GetCollision(s_NOD *root, char *name, int clear); // 0x101be020
int SC_NOD_GetCollision2(s_GAM_col70 *p, int clr);  // 0x101bdfd0
int SC_DOBJ_IsBurning(s_NOD *n, float f);           // 0x101be090
int SC_DOBJ_IsBurning2(s_NOD *n);                   // 0x101be0d0
void SC_DOBJ_StopBurning(s_NOD *n, int a);          // 0x101be100
void SC_DOBJ_ClearDamagedHP(s_NOD *n);              // 0x101be140
void SC_NOD_GetDummySph(s_NOD *n, char *name, s_sphere *out); // 0x101be170
void SC_DOBJ_BurnCreateBlockers(s_NOD *n, s_sphere *s, unsigned long a); // 0x101be330
void SC_DOBJ_SetFrozenFlag(s_NOD *n, int on);       // 0x101be370
s_NOD *SC_NOD_Get(s_NOD *root, char *name);         // 0x101be3a0
s_NOD *SC_NOD_GetNoMessage(s_NOD *root, char *name); // 0x101be400
s_NOD *SC_NOD_GetNoMessage_Entity(char *name);      // 0x101be440
void SC_NOD_GetTransform(s_SC_objHas04 *p, s_SC_5c *out); // 0x101be460
void SC_NOD_SetTransform(s_NOD *n, s_SC_NOD_transform *m); // 0x101be4b0
void SC_NOD_Hide(s_SC_flags58 *p, int on);          // 0x101be540
void SC_NOD_GetPosInOtherSpace(void *a, void *b, c_Vector3 *c); // 0x101be570
c_MANM_Animation *SC_MANM_Create(char *name);       // 0x101be800
void SC_MANM_Release(c_GAM_manm *m);                // 0x101be870
int SC_MANM_GetIndex(c_GAM_manm *m, const char *name); // 0x101be890
void SC_MANM_Set(c_GAM_manm *m, int idx, s_GAM_manmTgt *t, int d); // 0x101be8d0
float SC_MANM_GetLength(c_GAM_manm *m, int a);        // 0x101be8c0
void SC_DUMMY_Set_DoNotRenHier(char *name, int on); // 0x101be940
void SC_DUMMY_Set_DoNotRenHier2(s_SC_flags58 *p, int on); // 0x101be990
float SC_NOD_GetWorldRotZ(s_GAM_nodW *n);           // 0x101be9c0
void SC_NOD_SetFromANM(char *name, float time, s_NOD *n); // 0x101beb40
float SC_ANM_GetFrameTime(int a, int b);            // 0x101bed00
int SC_NOD_GetPosFromANM(int id, float t, c_Vector3 *out); // 0x101beac0
float SC_DOBJ_CameraLooksAt(int a, int b);          // 0x101bf120
float SC_DOBJ_CameraLooksAtCollision(int a, int b); // 0x101bef60
void SC_ACTIVE_Add(float x, float y, float z);      // 0x101bf150
void SC_GetCameraPos(s_GAM_v3 *out);                // 0x101bf180
void SC_EnableQuickSave(int v);                     // 0x101bf1a0
void SC_GetSystemTime(s_SC_systime *out);           // 0x101bf1c0
void SC_Fauna_DoSoundAlert(int a);                  // 0x101bf210
int SC_Fauna_KillThemAll(s_SC_obj0c *p);            // 0x101bf220
void SC_FPV_AttachMagazine(int on);                 // 0x101be7c0
void SC_FPV_FlyOffCartridge(s_GAM_shell14 *d);      // 0x100da0f0
c_COM_Car *SC_CAR_Create(s_NOD *nod, s_SC_Car_Init *init); // 0x101bf240
void SC_CAR_WheelAdd(c_COM_Car *car, s_NOD *nod, s_SC_Car_AddWheel *w); // 0x101bf260
void SC_CAR_EntryAdd(c_COM_Car *car, s_SC_Car_AddEntry *e); // 0x101bf280
void SC_CAR_SetAirResistance(c_COM_Car *car, float a, float b, float c); // 0x101bf2a0
c_COM_Ship *SC_SHIP_Create(s_NOD *nod, s_SC_Ship_Init *init, s_SC_PHS_IWantToFloat *f); // 0x101bf2c0
void SC_SHIP_EntryAdd(c_COM_Ship *ship, s_SC_Car_AddEntry *e); // 0x101bf2e0
c_COM_Heli *SC_HELI_Create(s_NOD *nod, s_SC_Heli_Init *init); // 0x101bf300
void SC_HELI_EntryAdd(c_COM_Heli *heli, s_SC_Car_AddEntry *e); // 0x101bf320
void SC_HELI_ChangeEntryStativ(c_COM_Heli *h, unsigned int i, char *s); // 0x101bf340
int SC_MP_EnumPlayers(s_SC_MP_EnumPlayers *out, unsigned int *max, int side); // 0x101bf390
int SC_MP_RestartMission();                         // 0x101bf470
void SC_MP_P_SetRecoverTime(s_SC_10c *p, int v);    // 0x101bf490
int SC_MP_P_GetAfterRecoverSide(s_SC_2d98 *p);      // 0x101bf4c0
int SC_MP_P_GetClass(s_SC_2f68 *p);                 // 0x101bf4e0
int SC_MP_P_GetAfterRecoverClass(s_SC_2f68 *p);     // 0x101bf4f0
int SC_MP_AddPlayerScript(int a);                   // 0x101bf500
void SC_MP_SRV_SetForceSide(int v);                 // 0x1013e340
void GAM_MP_SRV_SetClassLimits(unsigned int i, int v); // 0x1013e2f0
void SC_MP_SRV_SetClassLimitsForDM();               // 0x1013e320
int SC_MP_SRV_GetBestDMrecov(s_sphere *rec, unsigned int num, float *used, float time); // 0x101bf510
void SC_MP_SRV_InitWeaponsRecovery(float a);        // 0x100d1490
void SC_MP_HUD_SetTabInfo(const s_SC_MP_hud *p);    // 0x101259c0
void SC_MP_HUD_SelectPl(int a, int b);              // 0x10125dd0
int SC_MP_EndRule_SetTimeLeft(int a, int b);        // 0x101bf6d0
void SC_MP_GetSRVsettings(s_SC_MP_SRV_settings *out); // 0x101bf6f0
int SC_MP_SRV_P_SetSideClass(void *a, int b, int c); // 0x101bf710
void SC_GameInfo(int id, char *text);               // 0x101bfae0
void SC_GameInfoW(int a);                           // 0x101bfb10
void SC_P_MP_AddPoints(s_SC_2f68 *p, int v);        // 0x101bfb20
s_SC_2f68 *SC_MP_GetMaxPointsPl(int *out);          // 0x101bfb60
s_SC_2f68 *SC_MP_GetMaxFragsPl(int *out);           // 0x101bfba0
int SC_MP_GetHandleofPl(int *p);                    // 0x101bfbe0
unsigned long SC_MP_GetPlofHandle(void *pl);        // 0x101bfbf0
void SC_HUD_RadarShowPlayer(int a, int b);          // 0x10125df0
void SC_HUD_RadarShowPos(const int *v, int b);      // 0x10125e10
void SC_MP_SRV_P_SetObtainedDamageMult(s_SC_2f68 *p, int v); // 0x101bfc10
void SC_MP_SetSideStats(int side, int a, int b);    // 0x101bfc30
int SC_MP_ScriptMessage(int a, int b);              // 0x101bfc60
void SC_MP_AllowStPwD(int v);                       // 0x1013e730
void SC_MP_AllowFriendlyFireOFF(int v);             // 0x1013e740
void SC_MP_SRV_DoExplosion(s_GAM_v3m *pos, int a);  // 0x101bff40
void GAM_UP_Open(int a, int b);                     // 0x101bf730
void SC_ClearImpossibleWayTargets();                // 0x101bf760
int SC_SphereIsVisible(s_sphere *s);                // 0x101bf7a0
void SC_GetPos_VecRz(c_SC_posObj *p, c_Vector3 *out, float *rot); // 0x101bf7b0
void SC_MakeBurning(s_sphere *s);                   // 0x101bf830
int SC_PreloadBES(int a, int b);                    // 0x101bf860
void SC_SetObjectives(unsigned int n, void *src);   // 0x1011bcf0
void SC_SetObjectivesNoSound(unsigned int n, const void *src); // 0x1011bd70
void SC_GetLoudShot(s_SC_sph *s);                   // 0x101bf880
void SC_SetCommandMenu(int v);                      // 0x101bf8d0
float SC_GetVisibility();                           // 0x101bf8e0
float SC_GetPCZoom();                               // 0x101bf8f0
void SC_PreloadWeapon(unsigned int id, int a);      // 0x101bf900
int SC_FadeTo(int a, int b);                        // 0x101bf930
void SC_ShowHelp(int *ids, unsigned int n, float t); // 0x1011bdc0
void GAM_AAE_SetAmmo(unsigned int i, int v);        // 0x101d0e20
void SC_ShowMovieInfo(unsigned long *ids);          // 0x1011e810
void SC_Debrief_Clear();                            // 0x101bf950
void SC_Debrief_Add(s_SC_DebriefInfo *s);           // 0x101bf970
void SC_Debrief_Get(s_SC_DebriefInfo *out);         // 0x101bfac0
void SC_HUD_DisableRadar(int v);                    // 0x1011e890
void SC_MP_SetIconHUD(const void *src, unsigned int n); // 0x101263b0
void SC_MP_SetInstantRecovery(int v);               // 0x101bfc80
void SC_MP_SetItemsNoDisappear(int v);              // 0x101bfc90
void SC_MP_EnableBotsFromScene(int v);              // 0x101bfca0
void SC_MP_SetChooseValidSides(int v);              // 0x101bfcb0
void SC_MP_EnableC4weapon(int v);                   // 0x101bfcc0
int SC_MP_LoadNextMap();                            // 0x101bfcd0
void SC_MP_SetTeamGame(int v);                      // 0x101bfcf0
void SC_MP_RecoverAllNoAiPlayers();                 // 0x101651b0
void SC_MP_RecoverAllAiPlayers();                   // 0x10165230
int SC_MP_RecoverAiPlayer(s_GAM_netP *p, s_GAM_v3f *pos, float yaw); // 0x10165310
int SC_MP_SRV_GetAutoTeamBalance();                 // 0x101bfee0
int SC_MP_SRV_GetTeamsNrDifference(int useAlt);     // 0x101bfef0
void SC_MP_SRV_ClearPlsStats();                     // 0x10169310
void SC_MP_SRV_InitGameAfterInactive();             // 0x101bffa0
int SC_MP_GetAmmoBoxesEnabled();                    // 0x101bffe0
void SC_MP_SRV_GetAtgSettings(float *out);          // 0x101bfff0
void SC_MP_SetSpectatorCameras(char v);             // 0x101c0060
void SC_MP_GetRecovers(int a, int b, int *c);       // 0x101c0170
void SC_MP_RecoverPlayer(s_GAM_pl20 *p);            // 0x10165150
void SC_Set_GoToPC_snd(unsigned int i, int a, int b, int c); // 0x101c0200
void SC_Set_RadioMan_RunDist(int v);                // 0x101c0240
int SC_GetScriptHelper(char *name, s_SC_entPos *out); // 0x101c0250
int SC_MissionFailedDeathPlayer(s_SC_plHandle *h);  // 0x101c0300
int SC_MP_FpvMapSign_Load(int a);                   // 0x101c01c0
int SC_MP_FpvMapSign_Unload(int a);                 // 0x101c01d0
int SC_MP_FpvMapSign_Set(int a, int b);             // 0x101c01e0
void SC_HUD_TextWriterInit(s_GAM_twInit *p);        // 0x101c0330
void SC_HUD_TextWriterRelease(int v);               // 0x101c04b0

// FUNCTION: GAME 0x101c0500
void GAM_101c0500(int h)
{
    SCR_EnableFnToScript(h, "SC_sgi(unsignedlong,int)void", (void *)SC_sgi);
    SCR_EnableFnToScript(h, "SC_ggi(unsignedlong)int", (void *)SC_ggi);
    SCR_EnableFnToScript(h, "SC_sgf(unsignedlong,float)void", (void *)SC_sgf);
    SCR_EnableFnToScript(h, "SC_ggf(unsignedlong)float", (void *)SC_ggf);
    SCR_EnableFnToScript(h, "SC_MP_Gvar_SetSynchro(unsignedlong)void", (void *)SC_MP_Gvar_SetSynchro);
    SCR_EnableFnToScript(h, "SC_ZeroMem(*void,unsignedlong)void", (void *)SC_ZeroMem);
    SCR_EnableFnToScript(h, "SC_GetLineDist(*c_Vector3,*c_Vector3,*c_Vector3)float", (void *)SC_GetLineDist);
    SCR_EnableFnToScript(h, "SC_GetLineDistXY(*c_Vector3,*c_Vector3,*c_Vector3)float", (void *)SC_GetLineDistXY);
    SCR_EnableFnToScript(h, "SC_IsNear2D(*c_Vector3,*c_Vector3,float)int", (void *)SC_IsNear2D);
    SCR_EnableFnToScript(h, "SC_IsNear3D(*c_Vector3,*c_Vector3,float)int", (void *)SC_IsNear3D);
    SCR_EnableFnToScript(h, "SC_2VectorsDist(*c_Vector3,*c_Vector3)float", (void *)SC_2VectorsDist);
    SCR_EnableFnToScript(h, "SC_VectorLen(*c_Vector3)float", (void *)SC_VectorLen);
    SCR_EnableFnToScript(h, "SC_VectorLen2(*c_Vector3)float", (void *)SC_VectorLen2);
    SCR_EnableFnToScript(h, "SC_message(*char,...)void", (void *)COM_message);
    SCR_EnableFnToScript(h, "SC_Log(unsignedlong,*char,...)void", (void *)LG);
    SCR_EnableFnToScript(h, "SC_Osi(*char,...)void", (void *)OSI_Set);
    SCR_EnableFnToScript(h, "SC_StringSame(*char,*char)int", (void *)COM_TXT_strings_same);
    SCR_EnableFnToScript(h, "sprintf(*char,*constchar,...)int", (void *)sprintf);
    SCR_EnableFnToScript(h, "swprintf(*unsignedshort,*unsignedshort,...)int", (void *)swprintf);
    SCR_EnableFnToScript(h, "rand(void)int", (void *)rand);
    SCR_EnableFnToScript(h, "frnd(float)float", (void *)SC_rndf);
    SCR_EnableFnToScript(h, "sqrt(float)float", (void *)SC_sqrt);
    SCR_EnableFnToScript(h, "fmod(float,float)float", (void *)SC_fmod);
    SCR_EnableFnToScript(h, "sin(float)float", (void *)SC_sin);
    SCR_EnableFnToScript(h, "cos(float)float", (void *)SC_cos);
    SCR_EnableFnToScript(h, "atan2(float,float)float", (void *)SC_atan2);
    SCR_EnableFnToScript(h, "SC_EventImpuls(*char)void", (void *)SC_EventImpuls);
    SCR_EnableFnToScript(h, "SC_EventEnable(*char,int)void", (void *)SC_EventEnable);
    SCR_EnableFnToScript(h, "SC_KeyJustPressed(unsignedlong)int", (void *)SC_KeyJustPressed);
    SCR_EnableFnToScript(h, "SC_KeyPressed(unsignedlong)int", (void *)SC_KeyPressed);
    SCR_EnableFnToScript(h, "SC_MissionCompleted(void)void", (void *)SC_MissionCompleted);
    SCR_EnableFnToScript(h, "SC_MissionFailed(void)void", (void *)SC_MissionFailed);
    SCR_EnableFnToScript(h, "SC_MissionFailedEx(unsignedlong,unsignedlong)void", (void *)SC_MissionFailedEx);
    SCR_EnableFnToScript(h, "SC_MissionDone(void)void", (void *)SC_MissionDone);
    SCR_EnableFnToScript(h, "SC_TheEnd(void)void", (void *)SC_TheEnd);
    SCR_EnableFnToScript(h, "SC_SetViewAnim(*char,unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_SetViewAnim);
    SCR_EnableFnToScript(h, "SC_SetViewAnimEx(*char,unsignedlong,unsignedlong,unsignedlong,*void)void", (void *)SC_SetViewAnimEx);
    SCR_EnableFnToScript(h, "SC_SetMissileTrace(unsignedlong,float)void", (void *)SC_SetMissileTrace);
    SCR_EnableFnToScript(h, "SC_CreatePtc(unsignedlong,*c_Vector3)void", (void *)SC_CreatePtc);
    SCR_EnableFnToScript(h, "SC_CreatePtc_Ext(unsignedlong,*void,float,float,float,float)void", (void *)SC_CreatePtc_Ext);
    SCR_EnableFnToScript(h, "SC_CreatePtcVec_Ext(unsignedlong,*c_Vector3,float,float,float,float)void", (void *)SC_CreatePtcVec_Ext);
    SCR_EnableFnToScript(h, "SC_CreatePtcInNodSpace_Ext(unsignedlong,*void,float,float,float,float)void", (void *)SC_CreatePtcInNodSpace_Ext);
    SCR_EnableFnToScript(h, "SC_Fnt_Write(float,float,*char,float,unsignedlong)void", (void *)SC_Fnt_Write);
    SCR_EnableFnToScript(h, "SC_Fnt_GetWidth(*char,float)float", (void *)SC_Fnt_GetWidth);
    SCR_EnableFnToScript(h, "SC_Fnt_WriteW(float,float,*unsignedshort,float,unsignedlong)void", (void *)SC_Fnt_WriteW);
    SCR_EnableFnToScript(h, "SC_Fnt_GetWidthW(*unsignedshort,float)float", (void *)SC_Fnt_GetWidthW);
    SCR_EnableFnToScript(h, "SC_GetScreenRes(*float,*float)void", (void *)SC_GetScreenRes);
    SCR_EnableFnToScript(h, "SC_RadioBatch_Begin(void)void", (void *)SC_RadioBatch_Begin);
    SCR_EnableFnToScript(h, "SC_RadioBatch_End(void)void", (void *)SC_RadioBatch_End);
    SCR_EnableFnToScript(h, "SC_RadistBatch_Begin(void)void", (void *)SC_RadistBatch_Begin);
    SCR_EnableFnToScript(h, "SC_RadistBatch_End(void)void", (void *)SC_RadistBatch_End);
    SCR_EnableFnToScript(h, "SC_RadioSet2D(int)void", (void *)SC_RadioSet2D);
    SCR_EnableFnToScript(h, "SC_RadioSet3DButDistanceLimit(int)void", (void *)SC_RadioSet3DButDistanceLimit);
    SCR_EnableFnToScript(h, "SC_SpeechSet3Dto3Dincamera(int)void", (void *)SC_SpeechSet3Dto3Dincamera);
    SCR_EnableFnToScript(h, "SC_RadioBreak_Set(*s_SC_SpeachBreakProps)void", (void *)SC_RadioBreak_Set);
    SCR_EnableFnToScript(h, "SC_RadioBreak_Get(*s_SC_SpeachBreakProps)void", (void *)SC_RadioBreak_Get);
    SCR_EnableFnToScript(h, "SC_RadioSetDist(float)void", (void *)SC_RadioSetDist);
    SCR_EnableFnToScript(h, "SC_MissionSave(*s_SC_MissionSave)void", (void *)SC_MissionSave);
    SCR_EnableFnToScript(h, "SC_DoExplosion(*c_Vector3,unsignedlong)void", (void *)SC_DoExplosion);
    SCR_EnableFnToScript(h, "SC_ArtillerySupport(int)void", (void *)SC_ArtillerySupport);
    SCR_EnableFnToScript(h, "SC_SetBombInfo(*s_SC_BombInfo)void", (void *)SC_SetBombInfo);
    SCR_EnableFnToScript(h, "SC_SetMapFpvModel(*char)void", (void *)SC_SetMapFpvModel);
    SCR_EnableFnToScript(h, "SC_MWP_Create(*s_SC_MWP_Create)unsignedlong", (void *)SC_MWP_Create);
    SCR_EnableFnToScript(h, "SC_SetSceneVisibilityMult(float,float,float)void", (void *)SC_SetSceneVisibilityMult);
    SCR_EnableFnToScript(h, "SC_SetObjectScript(*char,*char)void", (void *)SC_SetObjectScript);
    SCR_EnableFnToScript(h, "SC_CreateMissile(unsignedlong,unsignedlong,*c_Vector3,*c_Vector3)void", (void *)SC_CreateMissile);
    SCR_EnableFnToScript(h, "SC_PreloadSound(unsignedlong,int)void", (void *)SC_PreloadSound);
    SCR_EnableFnToScript(h, "SC_FadeSoundPlayer(unsignedlong,float,float)void", (void *)SC_FadeSoundPlayer);
    SCR_EnableFnToScript(h, "SC_Utxt(unsignedlong)*char", (void *)SC_Utxt);
    SCR_EnableFnToScript(h, "SC_Wtxt(unsignedlong)*unsignedshort", (void *)SC_Wtxt);
    SCR_EnableFnToScript(h, "SC_GetNearestPlayer(*c_Vector3,*float)unsignedlong", (void *)SC_GetNearestPlayer);
    SCR_EnableFnToScript(h, "SC_SwitchSceneSCS(*char,float)void", (void *)SC_SwitchSceneSCS);
    SCR_EnableFnToScript(h, "SC_RemoveItems(*s_sphere,unsignedlong)void", (void *)GAM_ITEMS_Remove);
    SCR_EnableFnToScript(h, "SC_GetRndWp(*s_sphere,*c_Vector3)int", (void *)COM_WP_GetRnd);
    SCR_EnableFnToScript(h, "SC_Ai_SetShootOnHeardEnemyColTest(int)void", (void *)SC_Ai_SetShootOnHeardEnemyColTest);
    SCR_EnableFnToScript(h, "SC_SetMovieBorders(int)void", (void *)SC_SetMovieBorders);
    SCR_EnableFnToScript(h, "SC_EnableBloodWhenHit(int)void", (void *)SC_EnableBloodWhenHit);
    SCR_EnableFnToScript(h, "SC_CreateLight(*s_SC_light)void", (void *)SC_CreateLight);
    SCR_EnableFnToScript(h, "SC_EnableCharacterLOD(int)void", (void *)SC_EnableCharacterLOD);
    SCR_EnableFnToScript(h, "SC_EnableObjectScriptWhileUnipage(*void,int)void", (void *)SC_EnableObjectScriptWhileUnipage);
    SCR_EnableFnToScript(h, "SC_PC_EnableHitByAllies(int)void", (void *)SC_PC_EnableHitByAllies);
    SCR_EnableFnToScript(h, "SC_PC_EnablePickup(int)void", (void *)SC_PC_EnablePickup);
    SCR_EnableFnToScript(h, "SC_PC_GetIntel(*s_SC_P_intel)void", (void *)SC_PC_GetIntel);
    SCR_EnableFnToScript(h, "SC_PC_SetIntel(*s_SC_P_intel)void", (void *)SC_PC_SetIntel);
    SCR_EnableFnToScript(h, "SC_SpeachRadio(unsignedlong,unsignedlong,*float)void", (void *)SC_SpeachRadio);
    SCR_EnableFnToScript(h, "SC_SpeachRadioMes(unsignedlong,unsignedlong,*float,unsignedlong)void", (void *)SC_SpeachRadioMes);
    SCR_EnableFnToScript(h, "SC_SpeechRadio2(unsignedlong,*float)void", (void *)SC_SpeechRadio2);
    SCR_EnableFnToScript(h, "SC_SpeechRadioMes2(unsignedlong,*float,unsignedlong)void", (void *)SC_SpeechRadioMes2);
    SCR_EnableFnToScript(h, "SC_Radio_Enable(unsignedlong)void", (void *)SC_Radio_Enable);
    SCR_EnableFnToScript(h, "SC_Radio_Disable(unsignedlong)void", (void *)SC_Radio_Disable);
    SCR_EnableFnToScript(h, "SC_RadioGetWillTalk(void)float", (void *)SC_RadioGetWillTalk);
    SCR_EnableFnToScript(h, "SC_Radio_Get(*unsignedlong)int", (void *)SC_Radio_Get);
    SCR_EnableFnToScript(h, "SC_PC_GetPos(*c_Vector3)int", (void *)SC_PC_GetPos);
    SCR_EnableFnToScript(h, "SC_PC_Get(void)unsignedlong", (void *)SC_PC_Get);
    SCR_EnableFnToScript(h, "SC_PC_SetControl(int)void", (void *)SC_PC_SetControl);
    SCR_EnableFnToScript(h, "SC_PC_EnableMovementAndLooking(int)void", (void *)SC_PC_EnableMovementAndLooking);
    SCR_EnableFnToScript(h, "SC_PC_EnableMovement(int)void", (void *)SC_PC_EnableMovement);
    SCR_EnableFnToScript(h, "SC_PC_EnablePronePosition(int)void", (void *)SC_PC_EnablePronePosition);
    SCR_EnableFnToScript(h, "SC_PC_EnableWeaponsUsing(int)void", (void *)SC_PC_EnableWeaponsUsing);
    SCR_EnableFnToScript(h, "SC_PC_EnableExit(int)void", (void *)SC_PC_EnableExit);
    SCR_EnableFnToScript(h, "SC_PC_EnableEnter(int)void", (void *)SC_PC_EnableEnter);
    SCR_EnableFnToScript(h, "SC_PC_EnableRadioBreak(int)void", (void *)SC_PC_EnableRadioBreak);
    SCR_EnableFnToScript(h, "SC_PC_PlayFpvAnim(*char)float", (void *)SC_PC_PlayFpvAnim);
    SCR_EnableFnToScript(h, "SC_PC_PlayFpvAnim2(*char,unsignedlong,*char,*char)float", (void *)SC_PC_PlayFpvAnim2);
    SCR_EnableFnToScript(h, "SC_PC_PlayFpvLooped(*char)void", (void *)SC_PC_PlayFpvLooped);
    SCR_EnableFnToScript(h, "SC_PC_EnableFlashLight(int)void", (void *)SC_PC_EnableFlashLight);
    SCR_EnableFnToScript(h, "SC_P_Create(*s_SC_P_Create)unsignedlong", (void *)SC_P_Create);
    SCR_EnableFnToScript(h, "SC_P_IsReady(unsignedlong)int", (void *)SC_P_IsReady);
    SCR_EnableFnToScript(h, "SC_P_GetName(unsignedlong)*char", (void *)SC_P_GetName);
    SCR_EnableFnToScript(h, "SC_P_ChangeSideGroupMemId(unsignedlong,unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_ChangeSideGroupMemId);
    SCR_EnableFnToScript(h, "SC_P_SetForceClassName(unsignedlong,unsignedlong)void", (void *)SC_P_SetForceClassName);
    SCR_EnableFnToScript(h, "SC_P_GetWeapons(unsignedlong,*s_SC_P_Create)int", (void *)SC_P_GetWeapons);
    SCR_EnableFnToScript(h, "SC_P_GetPos(unsignedlong,*c_Vector3)void", (void *)SC_P_GetPos);
    SCR_EnableFnToScript(h, "SC_P_SetPos(unsignedlong,*c_Vector3)void", (void *)SC_P_SetPos);
    SCR_EnableFnToScript(h, "SC_P_SetRot(unsignedlong,float)void", (void *)SC_P_SetRot);
    SCR_EnableFnToScript(h, "SC_P_GetRot(unsignedlong)float", (void *)SC_P_GetRot);
    SCR_EnableFnToScript(h, "SC_P_GetHeadPos(unsignedlong,*c_Vector3)void", (void *)SC_P_GetHeadPos);
    SCR_EnableFnToScript(h, "SC_P_GetDir(unsignedlong,*c_Vector3)void", (void *)SC_P_GetDir);
    SCR_EnableFnToScript(h, "SC_P_AddAttObj(unsignedlong,*char,*char)void", (void *)GAM_CryptDefinitions);
    SCR_EnableFnToScript(h, "SC_P_GetInfo(unsignedlong,*s_SC_P_getinfo)void", (void *)SC_P_GetInfo);
    SCR_EnableFnToScript(h, "SC_P_DoKill(unsignedlong)void", (void *)SC_P_DoKill);
    SCR_EnableFnToScript(h, "SC_P_Speach(unsignedlong,unsignedlong,unsignedlong,*float)void", (void *)SC_P_Speach);
    SCR_EnableFnToScript(h, "SC_P_SpeachMes(unsignedlong,unsignedlong,unsignedlong,*float,unsignedlong)void", (void *)SC_P_SpeachMes);
    SCR_EnableFnToScript(h, "SC_P_Speech2(unsignedlong,unsignedlong,*float)void", (void *)SC_P_Speech2);
    SCR_EnableFnToScript(h, "SC_P_SpeechMes2(unsignedlong,unsignedlong,*float,unsignedlong)void", (void *)SC_P_SpeechMes2);
    SCR_EnableFnToScript(h, "SC_P_SpeechMes3(unsignedlong,*char,*float,unsignedlong)void", (void *)GAM_CryptDefinitions);
    SCR_EnableFnToScript(h, "SC_P_SpeechMes3W(unsignedlong,*unsignedshort,*float,unsignedlong)void", (void *)SC_P_SpeechMes3W);
    SCR_EnableFnToScript(h, "SC_P_SpeachRadio(unsignedlong,unsignedlong,unsignedlong,*float)void", (void *)SC_P_SpeachRadio);
    SCR_EnableFnToScript(h, "SC_P_SetSpeachDist(unsignedlong,float)void", (void *)SC_P_SetSpeachDist);
    SCR_EnableFnToScript(h, "SC_P_SetChat(unsignedlong,float)void", (void *)SC_P_SetChat);
    SCR_EnableFnToScript(h, "SC_P_CanChat(unsignedlong)int", (void *)SC_P_CanChat);
    SCR_EnableFnToScript(h, "SC_P_SetHp(unsignedlong,float)void", (void *)SC_P_SetHp);
    SCR_EnableFnToScript(h, "SC_P_Heal(unsignedlong)void", (void *)SC_P_Heal);
    SCR_EnableFnToScript(h, "SC_P_Radio_Enable(unsignedlong,unsignedlong)void", (void *)SC_P_Radio_Enable);
    SCR_EnableFnToScript(h, "SC_P_Radio_Used(unsignedlong,unsignedlong)int", (void *)SC_P_Radio_Used);
    SCR_EnableFnToScript(h, "SC_P_GetBySideGroupMember(unsignedlong,unsignedlong,unsignedlong)unsignedlong", (void *)SC_P_GetBySideGroupMember);
    SCR_EnableFnToScript(h, "SC_P_DoAnim(unsignedlong,*char)void", (void *)SC_P_DoAnim);
    SCR_EnableFnToScript(h, "SC_P_DoAnimLooped(unsignedlong,*char)void", (void *)SC_P_DoAnimLooped);
    SCR_EnableFnToScript(h, "SC_P_ScriptMessage(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_ScriptMessage);
    SCR_EnableFnToScript(h, "SC_P_IsInCar(unsignedlong)unsignedlong", (void *)SC_P_IsInCar);
    SCR_EnableFnToScript(h, "SC_P_IsInCarEx(unsignedlong,*unsignedlong)unsignedlong", (void *)SC_P_IsInCarEx);
    SCR_EnableFnToScript(h, "SC_P_IsInHeli(unsignedlong)unsignedlong", (void *)SC_P_IsInHeli);
    SCR_EnableFnToScript(h, "SC_P_IsInShip(unsignedlong)unsignedlong", (void *)SC_P_IsInShip);
    SCR_EnableFnToScript(h, "SC_P_Release(unsignedlong)void", (void *)SC_P_Release);
    SCR_EnableFnToScript(h, "SC_P_SetToHeli(unsignedlong,*char,unsignedlong)void", (void *)SC_P_SetToHeli);
    SCR_EnableFnToScript(h, "SC_P_HasWeapon(unsignedlong,unsignedlong)int", (void *)SC_P_HasWeapon);
    SCR_EnableFnToScript(h, "SC_P_SetToShip(unsignedlong,*char,unsignedlong)void", (void *)SC_P_SetToShip);
    SCR_EnableFnToScript(h, "SC_P_ExitShip(unsignedlong,*c_Vector3)void", (void *)SC_P_ExitShip);
    SCR_EnableFnToScript(h, "SC_P_ExitHeli(unsignedlong,*c_Vector3)void", (void *)SC_P_ExitHeli);
    SCR_EnableFnToScript(h, "SC_P_SetToCar(unsignedlong,*char,unsignedlong)void", (void *)SC_P_SetToCar);
    SCR_EnableFnToScript(h, "SC_P_SetToSceneMwp(unsignedlong,*char)void", (void *)SC_P_SetToSceneMwp);
    SCR_EnableFnToScript(h, "SC_P_ExitSceneMwp(unsignedlong)void", (void *)SC_P_ExitSceneMwp);
    SCR_EnableFnToScript(h, "SC_P_GetHasShoot(unsignedlong)int", (void *)SC_P_GetHasShoot);
    SCR_EnableFnToScript(h, "SC_P_GetCurWeap(unsignedlong)unsignedlong", (void *)SC_P_GetCurWeap);
    SCR_EnableFnToScript(h, "SC_P_Recover(unsignedlong,*c_Vector3,float)void", (void *)SC_P_Recover);
    SCR_EnableFnToScript(h, "SC_P_Recover2(unsignedlong,*c_Vector3,float,unsignedlong)void", (void *)SC_P_Recover2);
    SCR_EnableFnToScript(h, "SC_P_GetWillTalk(unsignedlong)float", (void *)SC_P_GetWillTalk);
    SCR_EnableFnToScript(h, "SC_P_GetTalking(unsignedlong)int", (void *)SC_P_GetTalking);
    SCR_EnableFnToScript(h, "SC_P_EnableLonelyWolfKiller(unsignedlong,float)void", (void *)SC_P_EnableLonelyWolfKiller);
    SCR_EnableFnToScript(h, "SC_P_SetFaceStatus(unsignedlong,unsignedlong,float)void", (void *)SC_P_SetFaceStatus);
    SCR_EnableFnToScript(h, "SC_P_SetHandVariation(unsignedlong,unsignedlong,unsignedlong,float)void", (void *)SC_P_SetHandVariation);
    SCR_EnableFnToScript(h, "SC_P_Link3pvEqp(unsignedlong,unsignedlong,unsignedlong,*char)void", (void *)SC_P_Link3pvEqp);
    SCR_EnableFnToScript(h, "SC_P_UnLink3pvEqp(unsignedlong,unsignedlong)void", (void *)SC_P_UnLink3pvEqp);
    SCR_EnableFnToScript(h, "SC_P_SetSpecAnims(unsignedlong,*s_SC_P_SpecAnims)void", (void *)SC_P_SetSpecAnims);
    SCR_EnableFnToScript(h, "SC_P_AddAllAmmo(unsignedlong)void", (void *)SC_P_AddAllAmmo);
    SCR_EnableFnToScript(h, "SC_P_AddAmmoNoGrenade(unsignedlong)void", (void *)SC_P_AddAmmoNoGrenade);
    SCR_EnableFnToScript(h, "SC_P_ChangeWeapon(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_ChangeWeapon);
    SCR_EnableFnToScript(h, "SC_P_SetSelWeapon(unsignedlong,unsignedlong)void", (void *)SC_P_SetSelWeapon);
    SCR_EnableFnToScript(h, "SC_P_GetPhase(unsignedlong)float", (void *)SC_P_GetPhase);
    SCR_EnableFnToScript(h, "SC_P_SetPhase(unsignedlong,unsignedlong)void", (void *)SC_P_SetPhase);
    SCR_EnableFnToScript(h, "SC_P_GetDistance(unsignedlong,unsignedlong)float", (void *)SC_P_GetDistance);
    SCR_EnableFnToScript(h, "SC_P_SetActive(unsignedlong,int)void", (void *)SC_P_SetActive);
    SCR_EnableFnToScript(h, "SC_P_GetActive(unsignedlong)int", (void *)SC_P_GetActive);
    SCR_EnableFnToScript(h, "SC_P_SetInvisibleForAi(unsignedlong,int)void", (void *)SC_P_SetInvisibleForAi);
    SCR_EnableFnToScript(h, "SC_P_GetInvisibleForAi(unsignedlong)int", (void *)SC_P_GetInvisibleForAi);
    SCR_EnableFnToScript(h, "SC_P_DoHit(unsignedlong,unsignedlong,float)void", (void *)SC_P_DoHit);
    SCR_EnableFnToScript(h, "SC_P_SetRadarColor(unsignedlong,unsignedlong)void", (void *)SC_P_SetRadarColor);
    SCR_EnableFnToScript(h, "SC_P_SetNoAmmo(unsignedlong)void", (void *)SC_P_SetNoAmmo);
    SCR_EnableFnToScript(h, "SC_P_CloseEyes(unsignedlong,int)void", (void *)SC_P_CloseEyes);
    SCR_EnableFnToScript(h, "SC_P_RemoveAllSpeech(unsignedlong)void", (void *)SC_P_RemoveAllSpeech);
    SCR_EnableFnToScript(h, "SC_P_RemoveAllSpeechEx(unsignedlong,int)void", (void *)SC_P_RemoveAllSpeechEx);
    SCR_EnableFnToScript(h, "SC_P_SetAmmo(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_SetAmmo);
    SCR_EnableFnToScript(h, "SC_P_UsesBinocular(unsignedlong)int", (void *)SC_P_UsesBinocular);
    SCR_EnableFnToScript(h, "SC_P_EnableBinocular(unsignedlong,int)void", (void *)SC_P_EnableBinocular);
    SCR_EnableFnToScript(h, "SC_P_EnableHeadEqpFlyOff(unsignedlong,int)void", (void *)SC_P_EnableHeadEqpFlyOff);
    SCR_EnableFnToScript(h, "SC_P_EnableHitAnimations(unsignedlong,int)void", (void *)SC_P_EnableHitAnimations);
    SCR_EnableFnToScript(h, "SC_P_EnableSearchDeathBodies(unsignedlong,int)void", (void *)SC_P_EnableSearchDeathBodies);
    SCR_EnableFnToScript(h, "SC_P_WriteHealthToGlobalVar(unsignedlong,unsignedlong)void", (void *)SC_P_WriteHealthToGlobalVar);
    SCR_EnableFnToScript(h, "SC_P_ReadHealthFromGlobalVar(unsignedlong,unsignedlong)void", (void *)SC_P_ReadHealthFromGlobalVar);
    SCR_EnableFnToScript(h, "SC_P_WriteAmmoToGlobalVar(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_WriteAmmoToGlobalVar);
    SCR_EnableFnToScript(h, "SC_P_ReadAmmoFromGlobalVar(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_ReadAmmoFromGlobalVar);
    SCR_EnableFnToScript(h, "SC_P_GetAmmoInWeap(unsignedlong,unsignedlong)unsignedlong", (void *)SC_P_GetAmmoInWeap);
    SCR_EnableFnToScript(h, "SC_P_SetAmmoInWeap(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_P_SetAmmoInWeap);
    SCR_EnableFnToScript(h, "SC_P_SetLinkedView(unsignedlong,float,float)void", (void *)SC_P_SetLinkedView);
    SCR_EnableFnToScript(h, "SC_P_Ai_CanSeePlayer(unsignedlong,unsignedlong,float,unsignedlong)int", (void *)SC_P_Ai_CanSeePlayer);
    SCR_EnableFnToScript(h, "SC_P_IsInSpecStativ(unsignedlong)int", (void *)SC_P_IsInSpecStativ);
    SCR_EnableFnToScript(h, "SC_P_DisableSpeaking(unsignedlong,int)void", (void *)SC_P_DisableSpeaking);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetMode(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetMode(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetBattleMode(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetBattleMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetBattleMode(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetBattleMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetBattleModeExt(unsignedlong,unsignedlong,*c_Vector3)void", (void *)SC_P_Ai_SetBattleModeExt);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetPeaceMode(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetPeaceMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetPeaceMode(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetPeaceMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetSpecTask(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetSpecTask);
    SCR_EnableFnToScript(h, "SC_P_Ai_EnableShooting(unsignedlong,int)void", (void *)SC_P_Ai_EnableShooting);
    SCR_EnableFnToScript(h, "SC_P_Ai_Go(unsignedlong,*c_Vector3)void", (void *)SC_P_Ai_Go);
    SCR_EnableFnToScript(h, "SC_P_Ai_Stop(unsignedlong)void", (void *)SC_P_Ai_Stop);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetMoveMode(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetMoveMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetMovePos(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetMovePos);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetProps(unsignedlong,*s_SC_P_AI_props)void", (void *)SC_P_Ai_GetProps);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetProps(unsignedlong,*s_SC_P_AI_props)void", (void *)SC_P_Ai_SetProps);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetGrenateProps(unsignedlong,*s_SC_P_Ai_Grenade)void", (void *)SC_P_Ai_GetGrenateProps);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetGrenateProps(unsignedlong,*s_SC_P_Ai_Grenade)void", (void *)SC_P_Ai_GetGrenateProps);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetEnemies(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetEnemies);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetSureEnemies(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetSureEnemies);
    SCR_EnableFnToScript(h, "SC_P_Ai_LookAt(unsignedlong,*c_Vector3)void", (void *)SC_P_Ai_LookAt);
    SCR_EnableFnToScript(h, "SC_P_Ai_EnableSituationUpdate(unsignedlong,int)void", (void *)SC_P_Ai_EnableSituationUpdate);
    SCR_EnableFnToScript(h, "SC_P_Ai_EnterCar(unsignedlong,*char,unsignedlong,*s_sphere)void", (void *)SC_P_Ai_EnterCar);
    SCR_EnableFnToScript(h, "SC_P_Ai_StepOutCar(unsignedlong)void", (void *)SC_P_Ai_StepOutCar);
    SCR_EnableFnToScript(h, "SC_P_Ai_KnowsAboutPl(unsignedlong,unsignedlong)int", (void *)SC_P_Ai_KnowsAboutPl);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetBattleProps(unsignedlong,*s_SC_P_Ai_BattleProps)void", (void *)SC_P_Ai_SetBattleProps);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetShooting(unsignedlong,*unsignedlong)int", (void *)SC_P_Ai_GetShooting);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetDanger(unsignedlong)float", (void *)SC_P_Ai_GetDanger);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetPreferedWeaponSlot(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetPreferedWeaponSlot);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetPreferedWeaponSlot(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetPreferedWeaponSlot);
    SCR_EnableFnToScript(h, "SC_P_Ai_ShootAt(unsignedlong,*c_Vector3,float)void", (void *)SC_P_Ai_ShootAt);
    SCR_EnableFnToScript(h, "SC_P_Ai_ForgetEnemies(unsignedlong)void", (void *)SC_P_Ai_ForgetEnemies);
    SCR_EnableFnToScript(h, "SC_P_Ai_HideYourself(unsignedlong,*c_Vector3,float)void", (void *)SC_P_Ai_HideYourself);
    SCR_EnableFnToScript(h, "SC_P_Ai_LookingAt(unsignedlong,*c_Vector3)int", (void *)SC_P_Ai_LookingAt);
    SCR_EnableFnToScript(h, "SC_P_Ai_ShouldLookAt(unsignedlong,*c_Vector3,float)void", (void *)SC_P_Ai_ShouldLookAt);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetStaticMode(unsignedlong,int)void", (void *)SC_P_Ai_SetStaticMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetStaticMode(unsignedlong)int", (void *)SC_P_Ai_GetStaticMode);
    SCR_EnableFnToScript(h, "SC_P_Ai_EnterHeli(unsignedlong,*char,unsignedlong)void", (void *)SC_P_Ai_EnterHeli);
    SCR_EnableFnToScript(h, "SC_P_Ai_StepOutHeli(unsignedlong)void", (void *)SC_P_Ai_StepOutCar);
    SCR_EnableFnToScript(h, "SC_P_Ai_Drive(unsignedlong,*char)void", (void *)SC_P_Ai_Drive);
    SCR_EnableFnToScript(h, "SC_P_Ai_ThrowGrenade(unsignedlong,*c_Vector3,float)int", (void *)SC_P_Ai_ThrowGrenade);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetNearestEnemyDist(unsignedlong)float", (void *)SC_P_Ai_GetNearestEnemyDist);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetNearestEnemy(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetNearestEnemy);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetPointmanBreaks(unsignedlong,float,float)void", (void *)SC_P_Ai_SetPointmanBreaks);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetPointmanBreaks(unsignedlong,float,float)void", (void *)SC_P_Ai_SetPointmanBreaks);
    SCR_EnableFnToScript(h, "SC_P_Ai_WalkThruAIs(unsignedlong,int)void", (void *)SC_P_Ai_WalkThruAIs);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetMedicIngMaxActiveDist(unsignedlong,float)void", (void *)SC_P_Ai_SetMedicIngMaxActiveDist);
    SCR_EnableFnToScript(h, "SC_Ai_SetFormationType(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_Ai_SetFormationType);
    SCR_EnableFnToScript(h, "SC_Ai_SetFormationSize(unsignedlong,unsignedlong,float)void", (void *)SC_Ai_SetFormationSize);
    SCR_EnableFnToScript(h, "SC_Ai_SetBattleMode(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_Ai_SetBattleMode);
    SCR_EnableFnToScript(h, "SC_Ai_SetBattleModeExt(unsignedlong,unsignedlong,unsignedlong,*c_Vector3)void", (void *)SC_Ai_SetBattleModeExt);
    SCR_EnableFnToScript(h, "SC_Ai_SetPeaceMode(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_Ai_SetPeaceMode);
    SCR_EnableFnToScript(h, "SC_Ai_SetPointRuns(unsignedlong,unsignedlong,int)void", (void *)SC_Ai_SetPointRuns);
    SCR_EnableFnToScript(h, "SC_Ai_ClearCheckPoints(unsignedlong,unsignedlong)void", (void *)SC_Ai_ClearCheckPoints);
    SCR_EnableFnToScript(h, "SC_Ai_AddCheckPoint(unsignedlong,unsignedlong,*c_Vector3,unsignedlong)void", (void *)SC_Ai_AddCheckPoint);
    SCR_EnableFnToScript(h, "SC_Ai_GetCurCheckPoint(unsignedlong,unsignedlong,*c_Vector3)int", (void *)SC_Ai_GetCurCheckPoint);
    SCR_EnableFnToScript(h, "SC_Ai_SetPlFollow(unsignedlong,unsignedlong,unsignedlong,*s_SC_Ai_PlFollow,*unsignedlong,*unsignedlong,unsignedlong)void", (void *)SC_Ai_SetPlFollow);
    SCR_EnableFnToScript(h, "SC_Ai_PointStopDanger(unsignedlong,unsignedlong)void", (void *)SC_Ai_PointStopDanger);
    SCR_EnableFnToScript(h, "SC_Ai_StopDanger(unsignedlong,unsignedlong,float)void", (void *)SC_Ai_StopDanger);
    SCR_EnableFnToScript(h, "SC_Ai_GetStealthMode(unsignedlong,unsignedlong)int", (void *)SC_Ai_GetStealthMode);
    SCR_EnableFnToScript(h, "SC_Ai_SetStealthMode(unsignedlong,unsignedlong,int)void", (void *)SC_Ai_SetStealthMode);
    SCR_EnableFnToScript(h, "SC_Ai_SetStealthModeOff(unsignedlong,unsignedlong,float)void", (void *)SC_Ai_SetStealthModeOff);
    SCR_EnableFnToScript(h, "SC_Ai_SetGroupEnemyUpdate(unsignedlong,unsignedlong,int)void", (void *)SC_Ai_SetGroupEnemyUpdate);
    SCR_EnableFnToScript(h, "SC_Ai_EnableRelaxWalk(unsignedlong,unsignedlong,int)void", (void *)SC_Ai_EnableRelaxWalk);
    SCR_EnableFnToScript(h, "SC_Ai_Blocker_Add(*s_sphere)unsignedlong", (void *)SC_Ai_Blocker_Add);
    SCR_EnableFnToScript(h, "SC_Ai_Blocker_Remove(unsignedlong)void", (void *)SC_Ai_Blocker_Remove);
    SCR_EnableFnToScript(h, "SC_Ai_FakeEnemy_Add(unsignedlong,unsignedlong,*c_Vector3,unsignedlong,*s_sphere)void", (void *)SC_Ai_FakeEnemy_Add);
    SCR_EnableFnToScript(h, "SC_Ai_FakeEnemy_Remove(unsignedlong,unsignedlong,*c_Vector3)void", (void *)SC_Ai_FakeEnemy_Remove);
    SCR_EnableFnToScript(h, "SC_Ai_FakeDanger(*s_sphere,float)void", (void *)GAM_FEDA_Add);
    SCR_EnableFnToScript(h, "SC_Ai_SetPointmanNormalWalking(unsignedlong,unsignedlong,int)void", (void *)SC_Ai_SetPointmanNormalWalking);
    SCR_EnableFnToScript(h, "SC_P_Ai_Script_WatchPlayer(unsignedlong,unsignedlong,float)void", (void *)SC_P_Ai_Script_WatchPlayer);
    SCR_EnableFnToScript(h, "SC_P_Ai_UpdateSituation(unsignedlong,unsignedlong,int)void", (void *)SC_P_Ai_UpdateSituation);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetEnemyShotAround(unsignedlong,float)void", (void *)SC_P_Ai_GetEnemyShotAround);
    SCR_EnableFnToScript(h, "SC_P_Ai_JumpInNextFrame(unsignedlong)void", (void *)SC_P_Ai_JumpInNextFrame);
    SCR_EnableFnToScript(h, "SC_P_Ai_SetIgnoreFlags(unsignedlong,unsignedlong)void", (void *)SC_P_Ai_SetIgnoreFlags);
    SCR_EnableFnToScript(h, "SC_P_Ai_GetIgnoreFlags(unsignedlong)unsignedlong", (void *)SC_P_Ai_GetIgnoreFlags);
    SCR_EnableFnToScript(h, "SC_P_Ai_EnableSayTo(unsignedlong,int)void", (void *)SC_P_Ai_EnableSayTo);
    SCR_EnableFnToScript(h, "SC_GetWp(*char,*c_Vector3)int", (void *)SC_GetWp);
    SCR_EnableFnToScript(h, "SC_SetSideAlly(unsignedlong,unsignedlong,float)void", (void *)SC_SetSideAlly);
    SCR_EnableFnToScript(h, "SC_InitSide(unsignedlong,*s_SC_initside)void", (void *)SC_InitSide);
    SCR_EnableFnToScript(h, "SC_InitSideGroup(*s_SC_initgroup)void", (void *)SC_InitSideGroup);
    SCR_EnableFnToScript(h, "SC_GetGroupPlayers(unsignedlong,unsignedlong)unsignedlong", (void *)SC_GetGroupPlayers);
    SCR_EnableFnToScript(h, "SC_Item_Create(unsignedlong,*c_Vector3)unsignedlong", (void *)SC_Item_Create);
    SCR_EnableFnToScript(h, "SC_Item_Create2(unsignedlong,*c_Vector3,*c_Vector3)unsignedlong", (void *)SC_Item_Create2);
    SCR_EnableFnToScript(h, "SC_Item_Preload(unsignedlong)void", (void *)SC_Item_Preload);
    SCR_EnableFnToScript(h, "SC_Item_GetPos(unsignedlong,*c_Vector3)int", (void *)SC_Item_GetPos);
    SCR_EnableFnToScript(h, "SC_SRV_Item_Release(unsignedlong)void", (void *)SC_SRV_Item_Release);
    SCR_EnableFnToScript(h, "SC_Item_Find(unsignedlong)unsignedlong", (void *)SC_Item_Find);
    SCR_EnableFnToScript(h, "SC_LevScr_Event(unsignedlong,unsignedlong)void", (void *)SC_LevScr_Event);
    SCR_EnableFnToScript(h, "SC_StorySkipEnable(int)void", (void *)SC_StorySkipEnable);
    SCR_EnableFnToScript(h, "SC_NET_FillRecover(*s_SC_MP_Recover,*char)int", (void *)SC_NET_FillRecover);
    SCR_EnableFnToScript(h, "SC_GetPls(*s_sphere,*unsignedlong,*unsignedlong)void", (void *)SC_GetPls);
    SCR_EnableFnToScript(h, "SC_GetPlsInLine(*c_Vector3,*c_Vector3,*unsignedlong,*unsignedlong)void", (void *)SC_GetPlsInLine);
    SCR_EnableFnToScript(h, "SC_SetQFStep(unsignedlong)void", (void *)SC_SetQFStep);
    SCR_EnableFnToScript(h, "SC_GetQFStep(void)unsignedlong", (void *)SC_GetQFStep);
    SCR_EnableFnToScript(h, "SC_DisplayBinocular(int)void", (void *)SC_DisplayBinocular);
    SCR_EnableFnToScript(h, "SC_DeathCamera_Enable(int)void", (void *)SC_DeathCamera_Enable);
    SCR_EnableFnToScript(h, "SC_SND_SetEnvironment(unsignedlong,unsignedlong,float)int", (void *)SC_SND_SetEnvironment);
    SCR_EnableFnToScript(h, "SC_SND_Ambient_Play(unsignedlong)void", (void *)SC_SND_Ambient_Play);
    SCR_EnableFnToScript(h, "SC_SND_Ambient_Stop(void)void", (void *)GAM_CryptDefinitions);
    SCR_EnableFnToScript(h, "SC_SND_GetSoundLen(unsignedlong)float", (void *)SC_SND_GetSoundLen);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3D(unsignedlong,*c_Vector3)void", (void *)SC_SND_PlaySound3D);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3Dex(unsignedlong,*c_Vector3,*float)void", (void *)SC_SND_PlaySound3D);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound2D(unsignedlong)void", (void *)SC_SND_PlaySound2D);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3Dpl(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_SND_PlaySound3Dpl);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3DSpec(unsignedlong,*c_Vector3,unsignedlong)void", (void *)SC_SND_PlaySound3DSpec);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3DexSpec(unsignedlong,*c_Vector3,*float,unsignedlong)void", (void *)SC_SND_PlaySound3DSpec);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound2DSpec(unsignedlong,unsignedlong)void", (void *)SC_SND_PlaySound2DSpec);
    SCR_EnableFnToScript(h, "SC_SND_PlaySound3Dlink(unsignedlong,*void,*float)void", (void *)SC_SND_PlaySound3Dlink);
    SCR_EnableFnToScript(h, "SC_SND_SetHearableRatio(float)void", (void *)SC_SND_SetHearableRatio);
    SCR_EnableFnToScript(h, "SC_SND_CreateCurveSound(*char,unsignedlong,float,int)void", (void *)SC_SND_CreateCurveSound);
    SCR_EnableFnToScript(h, "SC_SND_PlayMusic(unsignedlong)void", (void *)SC_SND_PlayMusic);
    SCR_EnableFnToScript(h, "SC_SND_MusicPlay(unsignedlong,unsignedlong)void", (void *)SC_SND_MusicPlay);
    SCR_EnableFnToScript(h, "SC_SND_MusicStop(unsignedlong)void", (void *)SC_SND_MusicStop);
    SCR_EnableFnToScript(h, "SC_SND_MusicStopFade(unsignedlong,unsignedlong)void", (void *)SC_SND_MusicStopFade);
    SCR_EnableFnToScript(h, "SC_SND_MusicFadeVolume(unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_SND_MusicFadeVolume);
    SCR_EnableFnToScript(h, "SC_AGS_Set(unsignedlong)unsignedlong", (void *)SC_AGS_Set);
    SCR_EnableFnToScript(h, "SC_NOD_GetName(*void)*char", (void *)SC_NOD_GetName);
    SCR_EnableFnToScript(h, "SC_NOD_SetDSTR(*void,*char,*char)void", (void *)SC_NOD_SetDSTR);
    SCR_EnableFnToScript(h, "SC_NOD_ResetDSTR(*void,*char)void", (void *)SC_NOD_ResetDSTR);
    SCR_EnableFnToScript(h, "SC_NOD_GetPivotWorld(*void,*c_Vector3)void", (void *)SC_NOD_GetPivotWorld);
    SCR_EnableFnToScript(h, "SC_NOD_Detach(*void,*char)void", (void *)SC_NOD_Detach);
    SCR_EnableFnToScript(h, "SC_NOD_AddDynamic(*void,*char,*s_SC_OBJ_dynamic)void", (void *)SC_NOD_AddDynamic);
    SCR_EnableFnToScript(h, "SC_NOD_GetWorldPos(*void,*c_Vector3)void", (void *)SC_NOD_GetWorldPos);
    SCR_EnableFnToScript(h, "SC_NOD_GetCollision(*void,*char,int)int", (void *)SC_NOD_GetCollision);
    SCR_EnableFnToScript(h, "SC_NOD_GetCollision2(*void,int)int", (void *)SC_NOD_GetCollision2);
    SCR_EnableFnToScript(h, "SC_DOBJ_IsBurning(*void,float)int", (void *)SC_DOBJ_IsBurning);
    SCR_EnableFnToScript(h, "SC_DOBJ_IsBurning2(*void)int", (void *)SC_DOBJ_IsBurning2);
    SCR_EnableFnToScript(h, "SC_DOBJ_StopBurning(*void,int)void", (void *)SC_DOBJ_StopBurning);
    SCR_EnableFnToScript(h, "SC_DOBJ_ClearDamagedHP(*void)void", (void *)SC_DOBJ_ClearDamagedHP);
    SCR_EnableFnToScript(h, "SC_NOD_GetDummySph(*void,*char,*s_sphere)void", (void *)SC_NOD_GetDummySph);
    SCR_EnableFnToScript(h, "SC_DOBJ_BurnCreateBlockers(*void,*s_sphere,unsignedlong)void", (void *)SC_DOBJ_BurnCreateBlockers);
    SCR_EnableFnToScript(h, "SC_DOBJ_SetFrozenFlag(*void,int)void", (void *)SC_DOBJ_SetFrozenFlag);
    SCR_EnableFnToScript(h, "SC_NOD_Get(*void,*char)*void", (void *)SC_NOD_Get);
    SCR_EnableFnToScript(h, "SC_NOD_GetNoMessage(*void,*char)*void", (void *)SC_NOD_GetNoMessage);
    SCR_EnableFnToScript(h, "SC_NOD_GetNoMessage_Entity(*char)*void", (void *)SC_NOD_GetNoMessage_Entity);
    SCR_EnableFnToScript(h, "SC_NOD_GetTransform(*void,*s_SC_NOD_transform)void", (void *)SC_NOD_GetTransform);
    SCR_EnableFnToScript(h, "SC_NOD_SetTransform(*void,*s_SC_NOD_transform)void", (void *)SC_NOD_SetTransform);
    SCR_EnableFnToScript(h, "SC_NOD_Hide(*void,int)void", (void *)SC_NOD_Hide);
    SCR_EnableFnToScript(h, "SC_NOD_GetPosInOtherSpace(*void,*void,*c_Vector3)void", (void *)SC_NOD_GetPosInOtherSpace);
    SCR_EnableFnToScript(h, "SC_MANM_Create(*char)unsignedlong", (void *)SC_MANM_Create);
    SCR_EnableFnToScript(h, "SC_MANM_Release(unsignedlong)void", (void *)SC_MANM_Release);
    SCR_EnableFnToScript(h, "SC_MANM_GetIndex(unsignedlong,*char)unsignedlong", (void *)SC_MANM_GetIndex);
    SCR_EnableFnToScript(h, "SC_MANM_Set(unsignedlong,unsignedlong,*void,float)void", (void *)SC_MANM_Set);
    SCR_EnableFnToScript(h, "SC_MANM_GetLength(unsignedlong,unsignedlong)float", (void *)SC_MANM_GetLength);
    SCR_EnableFnToScript(h, "SC_DUMMY_Set_DoNotRenHier(*char,int)void", (void *)SC_DUMMY_Set_DoNotRenHier);
    SCR_EnableFnToScript(h, "SC_DUMMY_Set_DoNotRenHier2(*void,int)void", (void *)SC_DUMMY_Set_DoNotRenHier2);
    SCR_EnableFnToScript(h, "SC_NOD_GetWorldRotZ(*void)float", (void *)SC_NOD_GetWorldRotZ);
    SCR_EnableFnToScript(h, "SC_NOD_SetFromANM(*char,float,*void)void", (void *)SC_NOD_SetFromANM);
    SCR_EnableFnToScript(h, "SC_ANM_GetFrameTime(*char,int)float", (void *)SC_ANM_GetFrameTime);
    SCR_EnableFnToScript(h, "SC_NOD_GetPosFromANM(*char,float,*c_Vector3)int", (void *)SC_NOD_GetPosFromANM);
    SCR_EnableFnToScript(h, "SC_DOBJ_CameraLooksAt(*void,float)float", (void *)SC_DOBJ_CameraLooksAt);
    SCR_EnableFnToScript(h, "SC_DOBJ_CameraLooksAtCollision(*void,float)float", (void *)SC_DOBJ_CameraLooksAtCollision);
    SCR_EnableFnToScript(h, "SC_ACTIVE_Add(*void,float,unsignedlong)void", (void *)SC_ACTIVE_Add);
    SCR_EnableFnToScript(h, "SC_GetCameraPos(*c_Vector3)void", (void *)SC_GetCameraPos);
    SCR_EnableFnToScript(h, "SC_EnableQuickSave(int)void", (void *)SC_EnableQuickSave);
    SCR_EnableFnToScript(h, "SC_GetSystemTime(*s_SC_systime)void", (void *)SC_GetSystemTime);
    SCR_EnableFnToScript(h, "SC_Fauna_DoSoundAlert(*c_Vector3)void", (void *)SC_Fauna_DoSoundAlert);
    SCR_EnableFnToScript(h, "SC_Fauna_KillThemAll(*s_sphere)void", (void *)SC_Fauna_KillThemAll);
    SCR_EnableFnToScript(h, "SC_FPV_AttachMagazine(int)void", (void *)SC_FPV_AttachMagazine);
    SCR_EnableFnToScript(h, "SC_FPV_FlyOffCartridge(*s_SC_FlyOffCartridge)void", (void *)SC_FPV_FlyOffCartridge);
    SCR_EnableFnToScript(h, "SC_CAR_Create(*void,*s_SC_Car_Init)*void", (void *)SC_CAR_Create);
    SCR_EnableFnToScript(h, "SC_CAR_WheelAdd(*void,*void,*s_SC_Car_AddWheel)void", (void *)SC_CAR_WheelAdd);
    SCR_EnableFnToScript(h, "SC_CAR_EntryAdd(*void,*s_SC_Car_AddEntry)void", (void *)SC_CAR_EntryAdd);
    SCR_EnableFnToScript(h, "SC_CAR_SetAirResistance(*void,float,float,float)void", (void *)SC_CAR_SetAirResistance);
    SCR_EnableFnToScript(h, "SC_SHIP_Create(*void,*s_SC_Ship_Init,*s_SC_PHS_IWantToFloat)*void", (void *)SC_SHIP_Create);
    SCR_EnableFnToScript(h, "SC_SHIP_EntryAdd(*void,*s_SC_Car_AddEntry)void", (void *)SC_SHIP_EntryAdd);
    SCR_EnableFnToScript(h, "SC_HELI_Create(*void,*s_SC_Heli_Init)*void", (void *)SC_HELI_Create);
    SCR_EnableFnToScript(h, "SC_HELI_EntryAdd(*void,*s_SC_Car_AddEntry)void", (void *)SC_HELI_EntryAdd);
    SCR_EnableFnToScript(h, "SC_HELI_ChangeEntryStativ(*void,unsignedlong,*char)void", (void *)SC_HELI_ChangeEntryStativ);
    SCR_EnableFnToScript(h, "SC_MP_EnumPlayers(*s_SC_MP_EnumPlayers,*unsignedlong,unsignedlong)int", (void *)SC_MP_EnumPlayers);
    SCR_EnableFnToScript(h, "SC_MP_RestartMission(void)void", (void *)SC_MP_RestartMission);
    SCR_EnableFnToScript(h, "SC_MP_P_SetRecoverTime(unsignedlong,float)void", (void *)SC_MP_P_SetRecoverTime);
    SCR_EnableFnToScript(h, "SC_MP_P_GetAfterRecoverSide(unsignedlong)unsignedlong", (void *)SC_MP_P_GetAfterRecoverSide);
    SCR_EnableFnToScript(h, "SC_MP_P_GetClass(unsignedlong)unsignedlong", (void *)SC_MP_P_GetClass);
    SCR_EnableFnToScript(h, "SC_MP_P_GetAfterRecoverClass(unsignedlong)unsignedlong", (void *)SC_MP_P_GetAfterRecoverClass);
    SCR_EnableFnToScript(h, "SC_MP_AddPlayerScript(*char)void", (void *)SC_MP_AddPlayerScript);
    SCR_EnableFnToScript(h, "SC_MP_SRV_SetForceSide(unsignedlong)void", (void *)SC_MP_SRV_SetForceSide);
    SCR_EnableFnToScript(h, "SC_MP_SRV_SetClassLimit(unsignedlong,unsignedlong)void", (void *)GAM_MP_SRV_SetClassLimits);
    SCR_EnableFnToScript(h, "SC_MP_SRV_SetClassLimitsForDM(void)void", (void *)SC_MP_SRV_SetClassLimitsForDM);
    SCR_EnableFnToScript(h, "SC_MP_SRV_GetBestDMrecov(*s_SC_MP_Recover,unsignedlong,*float,float)unsignedlong", (void *)SC_MP_SRV_GetBestDMrecov);
    SCR_EnableFnToScript(h, "SC_MP_SRV_InitWeaponsRecovery(float)void", (void *)SC_MP_SRV_InitWeaponsRecovery);
    SCR_EnableFnToScript(h, "SC_MP_HUD_SetTabInfo(*s_SC_MP_hud)void", (void *)SC_MP_HUD_SetTabInfo);
    SCR_EnableFnToScript(h, "SC_MP_HUD_SelectPl(unsignedlong,unsignedlong)void", (void *)SC_MP_HUD_SelectPl);
    SCR_EnableFnToScript(h, "SC_MP_EndRule_SetTimeLeft(float,int)void", (void *)SC_MP_EndRule_SetTimeLeft);
    SCR_EnableFnToScript(h, "SC_MP_GetSRVsettings(*s_SC_MP_SRV_settings)void", (void *)SC_MP_GetSRVsettings);
    SCR_EnableFnToScript(h, "SC_MP_SRV_P_SetSideClass(unsignedlong,unsignedlong,unsignedlong)int", (void *)SC_MP_SRV_P_SetSideClass);
    SCR_EnableFnToScript(h, "SC_GameInfo(unsignedlong,*char)void", (void *)SC_GameInfo);
    SCR_EnableFnToScript(h, "SC_GameInfoW(*unsignedshort)void", (void *)SC_GameInfoW);
    SCR_EnableFnToScript(h, "SC_P_MP_AddPoints(unsignedlong,int)void", (void *)SC_P_MP_AddPoints);
    SCR_EnableFnToScript(h, "SC_MP_GetMaxPointsPl(*int)unsignedlong", (void *)SC_MP_GetMaxPointsPl);
    SCR_EnableFnToScript(h, "SC_MP_GetMaxFragsPl(*int)unsignedlong", (void *)SC_MP_GetMaxFragsPl);
    SCR_EnableFnToScript(h, "SC_MP_GetHandleofPl(unsignedlong)unsignedlong", (void *)SC_MP_GetHandleofPl);
    SCR_EnableFnToScript(h, "SC_MP_GetPlofHandle(unsignedlong)unsignedlong", (void *)SC_MP_GetPlofHandle);
    SCR_EnableFnToScript(h, "SC_HUD_RadarShowPlayer(unsignedlong,unsignedlong)void", (void *)SC_HUD_RadarShowPlayer);
    SCR_EnableFnToScript(h, "SC_HUD_RadarShowPos(*c_Vector3,unsignedlong)void", (void *)SC_HUD_RadarShowPos);
    SCR_EnableFnToScript(h, "SC_MP_SRV_P_SetObtainedDamageMult(unsignedlong,float)void", (void *)SC_MP_SRV_P_SetObtainedDamageMult);
    SCR_EnableFnToScript(h, "SC_MP_SetSideStats(unsignedlong,int,int)void", (void *)SC_MP_SetSideStats);
    SCR_EnableFnToScript(h, "SC_MP_ScriptMessage(unsignedlong,unsignedlong)void", (void *)SC_MP_ScriptMessage);
    SCR_EnableFnToScript(h, "SC_MP_AllowStPwD(int)void", (void *)SC_MP_AllowStPwD);
    SCR_EnableFnToScript(h, "SC_MP_AllowFriendlyFireOFF(int)void", (void *)SC_MP_AllowFriendlyFireOFF);
    SCR_EnableFnToScript(h, "SC_MP_SRV_DoExplosion(*c_Vector3,unsignedlong)void", (void *)SC_MP_SRV_DoExplosion);
    SCR_EnableFnToScript(h, "SC_UP_Open(unsignedlong,unsignedlong)void", (void *)GAM_UP_Open);
    SCR_EnableFnToScript(h, "SC_ClearImpossibleWayTargets(void)void", (void *)SC_ClearImpossibleWayTargets);
    SCR_EnableFnToScript(h, "SC_SphereIsVisible(*s_sphere)int", (void *)SC_SphereIsVisible);
    SCR_EnableFnToScript(h, "SC_GetPos_VecRz(*void,*c_Vector3,*float)void", (void *)SC_GetPos_VecRz);
    SCR_EnableFnToScript(h, "SC_MakeBurning(*s_sphere)void", (void *)SC_MakeBurning);
    SCR_EnableFnToScript(h, "SC_PreloadBES(unsignedlong,*char)void", (void *)SC_PreloadBES);
    SCR_EnableFnToScript(h, "SC_SetObjectives(unsignedlong,*s_SC_Objective,float)void", (void *)SC_SetObjectives);
    SCR_EnableFnToScript(h, "SC_SetObjectivesNoSound(unsignedlong,*s_SC_Objective,float)void", (void *)SC_SetObjectivesNoSound);
    SCR_EnableFnToScript(h, "SC_GetLoudShot(*s_sphere)void", (void *)SC_GetLoudShot);
    SCR_EnableFnToScript(h, "SC_SetCommandMenu(unsignedlong)void", (void *)SC_SetCommandMenu);
    SCR_EnableFnToScript(h, "SC_GetVisibility(void)float", (void *)SC_GetVisibility);
    SCR_EnableFnToScript(h, "SC_GetPCZoom(void)float", (void *)SC_GetPCZoom);
    SCR_EnableFnToScript(h, "SC_PreloadWeapon(unsignedlong,int)void", (void *)SC_PreloadWeapon);
    SCR_EnableFnToScript(h, "SC_FadeTo(int,float)void", (void *)SC_FadeTo);
    SCR_EnableFnToScript(h, "SC_ShowHelp(*unsignedlong,unsignedlong,float)void", (void *)SC_ShowHelp);
    SCR_EnableFnToScript(h, "SC_SetAmmobagAmmo(unsignedlong,int)void", (void *)GAM_AAE_SetAmmo);
    SCR_EnableFnToScript(h, "SC_ShowMovieInfo(*unsignedlong)void", (void *)SC_ShowMovieInfo);
    SCR_EnableFnToScript(h, "SC_Debrief_Clear(void)void", (void *)SC_Debrief_Clear);
    SCR_EnableFnToScript(h, "SC_Debrief_Add(*s_SC_DebriefInfo)void", (void *)SC_Debrief_Add);
    SCR_EnableFnToScript(h, "SC_Debrief_Get(*s_SC_DebriefInfo)void", (void *)SC_Debrief_Get);
    SCR_EnableFnToScript(h, "SC_HUD_DisableRadar(int)void", (void *)SC_HUD_DisableRadar);
    SCR_EnableFnToScript(h, "SC_MP_SetIconHUD(*s_SC_HUD_MP_icon,unsignedlong)void", (void *)SC_MP_SetIconHUD);
    SCR_EnableFnToScript(h, "SC_MP_SetInstantRecovery(int)void", (void *)SC_MP_SetInstantRecovery);
    SCR_EnableFnToScript(h, "SC_MP_SetItemsNoDisappear(int)void", (void *)SC_MP_SetItemsNoDisappear);
    SCR_EnableFnToScript(h, "SC_MP_EnableBotsFromScene(int)void", (void *)SC_MP_EnableBotsFromScene);
    SCR_EnableFnToScript(h, "SC_MP_SetChooseValidSides(unsignedlong)void", (void *)SC_MP_SetChooseValidSides);
    SCR_EnableFnToScript(h, "SC_MP_EnableC4weapon(int)void", (void *)SC_MP_EnableC4weapon);
    SCR_EnableFnToScript(h, "SC_MP_LoadNextMap(void)void", (void *)SC_MP_LoadNextMap);
    SCR_EnableFnToScript(h, "SC_MP_SetTeamGame(int)void", (void *)SC_MP_SetTeamGame);
    SCR_EnableFnToScript(h, "SC_MP_RecoverAllNoAiPlayers(void)void", (void *)SC_MP_RecoverAllNoAiPlayers);
    SCR_EnableFnToScript(h, "SC_MP_RecoverAllAiPlayers(void)void", (void *)SC_MP_RecoverAllAiPlayers);
    SCR_EnableFnToScript(h, "SC_MP_RecoverAiPlayer(unsignedlong,*c_Vector3,float)int", (void *)SC_MP_RecoverAiPlayer);
    SCR_EnableFnToScript(h, "SC_MP_SRV_GetAutoTeamBalance(void)int", (void *)SC_MP_SRV_GetAutoTeamBalance);
    SCR_EnableFnToScript(h, "SC_MP_SRV_GetTeamsNrDifference(int)int", (void *)SC_MP_SRV_GetTeamsNrDifference);
    SCR_EnableFnToScript(h, "SC_MP_SRV_ClearPlsStats(void)void", (void *)SC_MP_SRV_ClearPlsStats);
    SCR_EnableFnToScript(h, "SC_MP_SRV_InitGameAfterInactive(void)void", (void *)SC_MP_SRV_InitGameAfterInactive);
    SCR_EnableFnToScript(h, "SC_MP_GetAmmoBoxesEnabled(void)int", (void *)SC_MP_GetAmmoBoxesEnabled);
    SCR_EnableFnToScript(h, "SC_MP_SRV_GetAtgSettings(*s_SC_MP_SRV_AtgSettings)void", (void *)SC_MP_SRV_GetAtgSettings);
    SCR_EnableFnToScript(h, "SC_MP_SetSpectatorCameras(char)void", (void *)SC_MP_SetSpectatorCameras);
    SCR_EnableFnToScript(h, "SC_MP_GetRecovers(unsignedlong,*s_SC_MP_Recover,*unsignedlong)void", (void *)SC_MP_GetRecovers);
    SCR_EnableFnToScript(h, "SC_MP_RecoverPlayer(unsignedlong)void", (void *)SC_MP_RecoverPlayer);
    SCR_EnableFnToScript(h, "SC_AnsiToUni(*char,*unsignedshort)*unsignedshort", (void *)UNI_AnsiToUni);
    SCR_EnableFnToScript(h, "SC_Set_GoToPC_snd(unsignedlong,unsignedlong,unsignedlong,unsignedlong)void", (void *)SC_Set_GoToPC_snd);
    SCR_EnableFnToScript(h, "SC_Set_RadioMan_RunDist(float)void", (void *)SC_Set_RadioMan_RunDist);
    SCR_EnableFnToScript(h, "SC_GetScriptHelper(*char,*s_sphere)int", (void *)SC_GetScriptHelper);
    SCR_EnableFnToScript(h, "SC_MissionFailedDeathPlayer(unsignedlong)void", (void *)SC_MissionFailedDeathPlayer);
    SCR_EnableFnToScript(h, "SC_MP_FpvMapSign_Load(*char)unsignedlong", (void *)SC_MP_FpvMapSign_Load);
    SCR_EnableFnToScript(h, "SC_MP_FpvMapSign_Unload(unsignedlong)int", (void *)SC_MP_FpvMapSign_Unload);
    SCR_EnableFnToScript(h, "SC_MP_FpvMapSign_Set(unsignedlong,*s_SC_FpvMapSign)void", (void *)SC_MP_FpvMapSign_Set);
    SCR_EnableFnToScript(h, "SC_HUD_TextWriterInit(*s_SC_HUD_TextWrite)void", (void *)SC_HUD_TextWriterInit);
    SCR_EnableFnToScript(h, "SC_HUD_TextWriterRelease(float)void", (void *)SC_HUD_TextWriterRelease);
}
