// Swarm 35, part 1: the weapon file parser (weapons, missiles, multiplayer classes, quick fight).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gam_weapdef.h"

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int CRP_GetFilename(char *n, char *out, int a);
__declspec(dllimport) unsigned long CRP_ReadFile(char *n, char *buf, unsigned long len);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned long BF_FileSize(char *name);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);

extern HANDLE g_1077774c;

void GAM_Parse_GetWord(char *out);                  // 0x101c2990
int GAM_FindScriptName(char *s);                    // 0x101c2a90

class c_WEAP_def : public s_WEAP_def {
public:
    void Clear() { memset(this, 0, sizeof(*this)); }
    s_WEAP_batch *AddBatch()
    {
        s_WEAP_batch *n = (s_WEAP_batch *)HeapAlloc(g_1077774c, 0, (m_batchNum + 1) * sizeof(s_WEAP_batch));
        if (m_batchNum > 0) {
            memcpy(n, m_batches, m_batchNum * sizeof(s_WEAP_batch));
            if (m_batches) {
                HeapFree(g_1077774c, 0, m_batches);
                m_batches = 0;
            }
        }
        m_batches = n;
        s_WEAP_batch *r = &n[m_batchNum++];
        memset(r, 0, sizeof(s_WEAP_batch));
        return r;
    }
    void Release();                                 // 0x101c55c0
};

class c_WEAP_missile : public s_WEAP_missile {
public:
    void Clear() { memset(this, 0, sizeof(*this)); }
    void FreeScene()
    {
        if (m_nod) {
            BES_ReleaseNOD(m_nod);
            XBES_Remove_Scene(m_nod);
        }
    }
};
class c_WEAP_batch : public s_WEAP_batch {
public:
    s_WEAP_aiUse *AddAiUse()
    {
        s_WEAP_aiUse *n = (s_WEAP_aiUse *)HeapAlloc(g_1077774c, 0, (m_aiUseNum + 1) * sizeof(s_WEAP_aiUse));
        if (m_aiUseNum > 0) {
            memcpy(n, m_aiUse, m_aiUseNum * sizeof(s_WEAP_aiUse));
            if (m_aiUse) {
                HeapFree(g_1077774c, 0, m_aiUse);
                m_aiUse = 0;
            }
        }
        m_aiUse = n;
        s_WEAP_aiUse *r = &n[m_aiUseNum++];
        memset(r, 0, sizeof(s_WEAP_aiUse));
        return r;
    }
    s_WEAP_shot *AddShot()
    {
        s_WEAP_shot *n = (s_WEAP_shot *)HeapAlloc(g_1077774c, 0, (m_shotNum + 1) * sizeof(s_WEAP_shot));
        if (m_shotNum > 0) {
            memcpy(n, m_shots, m_shotNum * sizeof(s_WEAP_shot));
            if (m_shots) {
                HeapFree(g_1077774c, 0, m_shots);
                m_shots = 0;
            }
        }
        m_shots = n;
        s_WEAP_shot *s = &n[m_shotNum++];
        memset(s, 0, sizeof(s_WEAP_shot));
        return s;
    }
};

// multiplayer class
class c_WEAP_mpClass {
public:
    void Reset();                                   // 0x1014afa0
    void Set(int i, unsigned int v);                // 0x1014ae40
    void Set2(int i, unsigned int v);               // 0x1014ae80
    int m_id;
    int m_4, m_8;
    char m_c;
    int m_10;
    float m_14[29];
    float m_88, m_8c;
    unsigned int m_menuNum;
    char m_ini[0x40];
    char m_eqpName[0x20];
};

// quick fight
struct s_QF_mapTeam {
    int m_id;
    int m_num;
    int m_weap[6];
};
struct s_QF_mapT {
    int _00[5];
    s_QF_mapTeam m_team[2][4];
};
struct s_QF_pcWeap { int m_id, m_num; };
struct s_QF_allyW {
    char *m_ini, *m_name;
    int m_weap[11];
    int m_eqpNum;
    char *m_eqp[8][2];
};
struct s_QF_enemyGroup {
    int m_id, m_nr;
    int _08[91];
    int m_weapNum[4];
    int m_weap[4][6];
};
class c_QF_side {
public:
    void AddAlly(unsigned int id, int a, char *ini, char *name);    // 0x101d2570
    void AddAllyEqp(char *a, char *b);              // 0x101d2690
    void AddEnemyToGroup(char *name, int val);      // 0x101d27a0
    void AddEnemyToGroupEqp(char *a, char *b);      // 0x101d2860
    void AddPcWeap(int slot, int id, int num)
    {
        if (m_pcWeapNum[slot] == 0x14) {
            COM_message("s_QF_Side::AddPcWeap() - limit");
            return;
        }
        m_pcWeap[slot][m_pcWeapNum[slot]].m_num = num;
        m_pcWeap[slot][m_pcWeapNum[slot]].m_id = id;
        m_pcWeapNum[slot]++;
    }
    void AddAllyWeap(int slot, int id) { m_ally[m_allyCur].m_weap[slot] = id; }
    void AddEnemyGroup(int id, int nr)
    {
        if (m_groupNum == 8) {
            COM_message("s_QF_Side::AddEnemyGroup() limit");
            return;
        }
        m_group[m_groupNum].m_id = id;
        m_group[m_groupNum].m_nr = nr;
        m_groupNum++;
    }
    void AddEnemyWeap(unsigned int cls, int id)
    {
        if (cls > 3) {
            COM_message("s_QF_Side::AddEnemyWeap() class_id");
            return;
        }
        int k = m_groupNum - 1;
        if (m_group[k].m_weapNum[cls] == 6) {
            COM_message("s_QF_Side::AddEnemyWeap() limit");
            return;
        }
        int n = m_group[k].m_weapNum[cls]++;
        m_group[k].m_weap[cls][n] = id;
    }
    int m_id;
    char m_name[0x80];
    int m_pcWeapNum[2];
    s_QF_pcWeap m_pcWeap[2][20];
    s_QF_allyW m_ally[6];
    int m_groupNum;
    s_QF_enemyGroup m_group[8];
    int m_allyCur;
};
class c_QF {
public:
    void AddMap(int a, int b, int c, char *name, char *thumb);      // 0x101d2190
    s_QF_mapT *CurMap() { return &m_map[m_mapNum - 1]; }
    int _00[2];
    c_QF_side m_side[2];
    int m_mapNum;
    s_QF_mapT m_map[32];
};

extern HANDLE g_1077774c;
extern int g_1082cab4;              // size of the file
extern char *g_1082caac;            // its text
extern int g_1082f9d8;              // position
extern unsigned long g_1082caa8;    // line
extern int g_1082f16c;              // a command is expected
extern c_WEAP_def *g_10830024[0xa0];
extern c_WEAP_missile *g_1082cec4[0x20];
extern s_WEAP_ammoType g_1082f958[];
extern c_WEAP_mpClass g_10797df0[2][40];
extern c_QF g_10826d80;

#define WEAP_DEG 0.0174532924f
#define WORD_() GAM_Parse_GetWord(word)
#define INT_(x) GAM_Parse_GetWord(word); x = atoi(word)
#define FLT_(x) GAM_Parse_GetWord(word); x = (float)atof(word)
#define DEG_(x) GAM_Parse_GetWord(word); x = (float)atof(word) * WEAP_DEG
#define COL_(x) GAM_Parse_GetWord(word); x = (float)atof(word) * 0.00392156886f
#define INV_(x) GAM_Parse_GetWord(word); x = 1.0f / (float)atof(word)
#define FORCE_(f) GAM_Parse_GetWord(word); v = (float)atof(word) * WEAP_DEG; shot->f.m_x = v; DEG_(shot->f.m_y); INV_(shot->f.m_invTime); \
    DEG_(shot->f.m_aimX); DEG_(shot->f.m_aimY); INV_(shot->f.m_aimInvTime)
#define ACCUR2_(f) DEG_(batch->f.m_max); DEG_(batch->f.m_min); batch->f.m_time = 0
#define ACCUR4_(f) DEG_(batch->f.m_max); DEG_(batch->f.m_min); DEG_(batch->f.m_absMax); FLT_(batch->f.m_time)

// FUNCTION: GAME 0x101c2b20
int WEAP_CompileFile(char *name, int side)
{
    char word[100];
    s_WEAP_missile *mis;
    s_WEAP_shot *shot;
    s_WEAP_batch *batch;
    unsigned int cls;
    int qside;
    float v;
    char buf[100];
    char path[256];
    c_WEAP_def *weap;

    if (*name) {
    LG(13, "WEAP Compile File : %s", name);
    CRP_GetFilename(name, path, 1);
    if (BF_FileExist(path)) {
    g_1082cab4 = BF_FileSize(path);
    g_1082caac = (char *)HeapAlloc(g_1077774c, 0, g_1082cab4);
    if (CRP_ReadFile(name, g_1082caac, g_1082cab4) != g_1082cab4)
        PostQuitMessage(0);
    g_1082f9d8 = 0;
    g_1082caa8 = 1;
    while (g_1082f9d8 < g_1082cab4) {
        g_1082f16c = 1;
        GAM_Parse_GetWord(word);
        g_1082f16c = 0;
        int cmd = GAM_FindScriptName(word);
        switch (cmd) {
        case -1:
            break;
        case 0: {                   // w_new
            unsigned int id;
            INT_(id);
            if (id && id < 0xa0) {
                if (g_10830024[id]) {
                    g_10830024[id]->Release();
                    g_10830024[id] = 0;
                }
                g_10830024[id] = (c_WEAP_def *)HeapAlloc(g_1077774c, 0, sizeof(s_WEAP_def));
                g_10830024[id]->Clear();
                g_10830024[id]->Clear();
            } else
                COM_message("w_new id : out of range (%d / %d)", id, 0xa0);
            weap = g_10830024[id];
            weap->m_aimRotSpeed = 0.5f;
            weap->m_id = id;
            memset(weap->m_slot, 0, sizeof(weap->m_slot));
            INT_(weap->m_nameNr);
            INT_(weap->m_descId);
            weap->m_flags |= WEAP_F_USED;
            weap->m_obstacle = 0.7f;
            weap->m_reloadHearDist = 0;
            weap->m_reloadHearTime = 0;
            weap->m_flashRot = WEAP_DEG;
            weap->m_slowdown = 1.0f / 1234.0f;
            break;
        }
        case 1:                     // w_model
            WORD_();
            word[0x13] = 0;
            strcpy(weap->m_model, word);
            break;
        case 2:                     // w_use
            WORD_();
            if (atoi(word) == 1)
                weap->m_flags |= WEAP_F_NOWATER;
            WORD_();
            if (atoi(word) == 1)
                weap->m_flags |= WEAP_F_NOAIMSLOW;
            FLT_(weap->m_aiPistolDist);
            break;
        case 3: {                   // w_magazine
            int i;
            INT_(i);
            memset(&weap->m_mag[i], 0, sizeof(s_WEAP_mag));
            INT_(weap->m_mag[i].m_ammoType);
            INT_(weap->m_mag[i].m_size);
            FLT_(weap->m_mag[i].m_reloadTime);
            break;
        }
        case 4:                     // w_ext
            FLT_(weap->m_aimRotSpeed);
            FLT_(weap->m_aimZoom);
            WORD_();
            weap->m_slowdown = (float)atof(word) * (1.0f / 1234.0f);
            INT_(weap->m_noReloadInMiddle);
            break;
        case 0x34: {                // w_aimswing
            for (int i = 0; i < 3; i++) {
                DEG_(weap->m_swingSize[i]);
                FLT_(weap->m_swingTime[i]);
            }
            FLT_(weap->m_swingFullTime);
            break;
        }
        case 5: {                   // a_ammotype
            int i;
            INT_(i);
            INT_(g_1082f958[i].m_nameNr);
            INT_(g_1082f958[i].m_max);
            break;
        }
        case 6:                     // w_item
            INT_(weap->m_item);
            break;
        case 7: {                   // w_slot
            WORD_();
            unsigned int i = atoi(word) - 1;
            if (i < 0x14)
                weap->m_slot[i] = 1;
            else
                COM_message("Invalid slot nr: %d", i);
            break;
        }
        case 8:                     // w_eqp
            WORD_();
            if (strlen(word) > 0x26) {
                COM_message("w_eqp: BES name to long: %s", word);
                word[0x27] = 0;
            }
            strcpy(weap->m_eqpBes, word);
            WORD_();
            if (strlen(word) > 0x26) {
                COM_message("w_eqp: EQP name to long: %s", word);
                word[0x27] = 0;
            }
            strcpy(weap->m_eqpName, word);
            if (!BF_FileExist(weap->m_eqpBes) || !BF_FileExist(weap->m_eqpName)) {
                COM_message("w_eqp: file not found (  %s  or  %s  )", weap->m_eqpBes, weap->m_eqpName);
                weap->m_eqpBes[0] = 0;
            }
            break;
        case 9:                     // w_animgroup
            WORD_();
            if (word[0] >= 'a' && word[0] <= 'z')
                word[0] += 'A' - 'a';
            weap->m_animGroup = word[0] - 'A';
            if (weap->m_animGroup >= 8) {
                COM_message("w_animgroup: wrong anim type: %s", word);
                weap->m_animGroup = 0;
            }
            break;
        case 0x36:                  // w_hud
            INT_(weap->m_hudIsWeapon);
            INT_(weap->m_hudAmmoIcon);
            INT_(weap->m_hudMagIcon);
            INT_(weap->m_hudCross);
            break;
        case 0x37:                  // w_obstacle
            FLT_(weap->m_obstacle);
            break;
        case 0x3b:                  // w_reload_signal
            FLT_(weap->m_reloadHearDist);
            FLT_(weap->m_reloadHearTime);
            break;
        case 0xa: {                 // w_b_new
            batch = weap->AddBatch();
            WORD_();
            if (atoi(word) == 1)
                batch->m_flags |= WEAP_BF_CONTFIRE;
            INT_(batch->m_descId);
            break;
        }
        case 0xb:                   // w_b_repeat
            FLT_(batch->m_perSec);
            FLT_(batch->m_fullRepeatTime);
            break;
        case 0xc:                   // w_b_magazine
            INT_(batch->m_magazine);
            INT_(batch->m_ammos);
            break;
        case 0xd:                   // w_b_snd
            INT_(batch->m_snd);
            break;
        case 0xe:                   // w_b_heardist
            FLT_(batch->m_hearDist);
            WORD_();
            if (atoi(word))
                batch->m_flags |= WEAP_BF_AGRESSIVE;
            WORD_();
            if (atoi(word))
                batch->m_flags |= WEAP_BF_DANGER;
            break;
        case 0xf:                   // w_b_accur_run
            ACCUR2_(m_run);
            break;
        case 0x10:                  // w_b_accur_walk
            ACCUR2_(m_walk);
            break;
        case 0x11:                  // w_b_accur_stand
            ACCUR4_(m_stand);
            break;
        case 0x12:                  // w_b_accur_crouch
            ACCUR4_(m_crouch);
            break;
        case 0x13:                  // w_b_accur_lie
            ACCUR4_(m_lie);
            break;
        case 0x14:                  // w_b_accur_firechng
            DEG_(batch->m_fireChng);
            break;
        case 0x15:                  // w_b_accur_timechng
            DEG_(batch->m_timeChng);
            break;
        case 0x16:                  // w_b_accur_aimmove
            ACCUR2_(m_aimMove);
            break;
        case 0x17:                  // w_b_accur_aimstand
            ACCUR4_(m_aimStand);
            break;
        case 0x18:                  // w_b_accur_aimcrouch
            ACCUR4_(m_aimCrouch);
            break;
        case 0x19:                  // w_b_accur_aimlie
            ACCUR4_(m_aimLie);
            break;
        case 0x1a: {                // w_b_ai_use
            s_WEAP_aiUse *u = ((c_WEAP_batch *)batch)->AddAiUse();
            FLT_(u->m_minDist);
            FLT_(u->m_maxDist);
            FLT_(u->m_firstAimTime);
            FLT_(u->m_shootTime);
            FLT_(u->m_pauseTime);
            INT_(u->m_shootings);
            break;
        }
        case 0x1b:                  // w_b_shot_snd_rev
            INT_(shot->m_sndRev);
            break;
        case 0x1c: {                // w_b_shot
            shot = ((c_WEAP_batch *)batch)->AddShot();
            shot->m_flash = 0.05f;
            FLT_(shot->m_phase);
            INT_(shot->m_missile);
            DEG_(shot->m_spread);
            WORD_();
            WORD_();
            break;
        }
        case 0x33:                  // w_b_shot_force_move
            FORCE_(m_forceMove);
            break;
        case 0x38:                  // w_b_shot_force_stand
            FORCE_(m_forceStand);
            break;
        case 0x39:                  // w_b_shot_force_crouch
            FORCE_(m_forceCrouch);
            break;
        case 0x3a:                  // w_b_shot_force_lie
            FORCE_(m_forceLie);
            break;
        case 0x1d:                  // w_b_shot_snd
            INT_(shot->m_snd);
            break;
        case 0x35:                  // w_b_shot_light
            COL_(shot->m_lightR);
            COL_(shot->m_lightG);
            COL_(shot->m_lightB);
            FLT_(shot->m_lightRadius);
            FLT_(shot->m_lightRadiusRnd);
            FLT_(shot->m_lightConst);
            FLT_(shot->m_lightConstRnd);
            FLT_(shot->m_lightLinear);
            FLT_(shot->m_lightLinearRnd);
            FLT_(shot->m_lightTime);
            FLT_(shot->m_lightTimeRnd);
            break;
        case 0x1e: {                // m_new
            unsigned int id;
            INT_(id);
            if (id && id < 0x20) {
                if (g_1082cec4[id]) {
                    g_1082cec4[id]->FreeScene();
                    if (g_1082cec4[id]) {
                        HeapFree(g_1077774c, 0, g_1082cec4[id]);
                        g_1082cec4[id] = 0;
                    }
                }
                g_1082cec4[id] = (c_WEAP_missile *)HeapAlloc(g_1077774c, 0, sizeof(s_WEAP_missile));
                g_1082cec4[id]->Clear();
                mis = g_1082cec4[id];
            } else {
                COM_message("m_new id : out of range (%d / %d)", id, 0x20);
                mis = 0;
            }
            mis->m_weight = 0.005f;
            mis->m_dropExt = 0;
            break;
        }
        case 0x1f:                  // m_damage
            FLT_(mis->m_damage);
            FLT_(mis->m_distMult);
            FLT_(mis->m_pruraz);
            break;
        case 0x20:                  // m_fly
            FLT_(mis->m_range);
            FLT_(mis->m_speed);
            break;
        case 0x21:                  // m_spectype
            INT_(mis->m_specType);
            break;
        case 0x22:                  // m_dropext
            INT_(mis->m_dropExt);
            break;
        case 0x23:                  // m_line
            FLT_(mis->m_lineWidth);
            FLT_(mis->m_lineTime);
            FLT_(mis->m_lineAlpha);
            WORD_();
            mis->m_lineColor = atoi(word) << 16;
            WORD_();
            mis->m_lineColor += atoi(word) << 8;
            WORD_();
            mis->m_lineColor += atoi(word);
            break;
        case 0x24:                  // m_model
            WORD_();
            word[0x13] = 0;
            strcpy(mis->m_model, word);
            break;
        case 0x25:                  // m_explode
            FLT_(mis->m_explodeHp);
            FLT_(mis->m_explodeRad);
            break;
        case 0x26:                  // m_timelimit
            FLT_(mis->m_timeLimit);
            break;
        case 0x27:                  // m_group
            INT_(mis->m_group);
            break;
        case 0x28:                  // m_piercing
            INT_(mis->m_piercing);
            break;
        case 0x29:                  // m_weight
            FLT_(mis->m_weight);
            break;
        case 0x2b:                  // w_b_new_bayonet
            if (!weap->m_bayonet) {
                COM_message("w_b_new_bayonet - no bayonet defined tweap_id: %d", weap->m_id);
                break;
            }
            batch = &weap->m_bayonet->m_batch;
            memset(batch, 0, sizeof(s_WEAP_batch));
            break;
        case 0x2c:                  // w_bayonet
            if (!weap->m_bayonet) {
                weap->m_bayonet = (s_WEAP_bayonet *)HeapAlloc(g_1077774c, 0, sizeof(s_WEAP_bayonet));
                memset(weap->m_bayonet, 0, sizeof(s_WEAP_bayonet));
            }
            FLT_(weap->m_bayonet->m_setTime);
            FLT_(weap->m_bayonet->m_removeTime);
            FLT_(weap->m_bayonet->m_showTime);
            FLT_(weap->m_bayonet->m_hideTime);
            break;
        case 0x2d: {                // w_mag_reload
            unsigned int i;
            INT_(i);
            if (i > 1)
                COM_message("w_mag_reload error");
            int n = weap->m_mag[i].m_reloadNum++;
            FLT_(weap->m_mag[i].m_reloadAt[n]);
            INT_(weap->m_mag[i].m_reloadCnt[n]);
            break;
        }
        case 0x2e:                  // w_mp
            WORD_();
            if (atoi(word))
                weap->m_flags |= WEAP_F_MP_NODROP;
            WORD_();
            if (atoi(word))
                weap->m_flags |= WEAP_F_MP_NOSELECT;
            WORD_();
            if (atoi(word))
                weap->m_flags |= WEAP_F_MP_NOSPECEQP;
            break;
        case 0x2f:                  // w_pickinfo
            INT_(weap->m_pickInfo[0]);
            INT_(weap->m_pickInfo[1]);
            INT_(weap->m_pickInfo[2]);
            break;
        case 0x30:                  // w_tracer
            INT_(weap->m_tracerInterval);
            WORD_();
            weap->m_tracerColor = atoi(word) << 16;
            WORD_();
            weap->m_tracerColor += atoi(word) << 8;
            WORD_();
            weap->m_tracerColor += atoi(word);
            FLT_(weap->m_tracerAlpha);
            break;
        case 0x31:                  // w_flashrot
            DEG_(weap->m_flashRot);
            break;
        case 0x32:                  // w_b_shot_flash
            FLT_(shot->m_flash);
            break;
        case 0x3c: {                // mp_class
            INT_(cls);
            if (cls < 1 || cls >= 0x28) {
                COM_message("mp_class %d - out of range", cls);
                break;
            }
            g_10797df0[side][cls].m_id = cls;
            INT_(g_10797df0[side][cls].m_4);
            INT_(g_10797df0[side][cls].m_8);
            WORD_();
            g_10797df0[side][cls].m_c = word[0];
            INT_(g_10797df0[side][cls].m_10);
            g_10797df0[side][cls].Reset();
            g_10797df0[side][cls].m_menuNum = 0;
            g_10797df0[side][cls].m_ini[0] = 0;
            break;
        }
        case 0x3d: {                // mp_class_w
            unsigned int slot;
            INT_(slot);
            if (slot < 1 || slot >= 0x14) {
                COM_message("mp_class_w %d - wrong slot (class %d)", slot, cls);
                break;
            }
            slot--;
            int id;
            INT_(id);
            if (slot == 2) {
                if (g_10797df0[side][cls].m_menuNum == 9) {
                    COM_message("mp_class %d - to menu weapons in slot 3", cls);
                    break;
                }
                g_10797df0[side][cls].Set2(g_10797df0[side][cls].m_menuNum, id);
                g_10797df0[side][cls].m_menuNum++;
            } else
                g_10797df0[side][cls].Set(slot, id);
            break;
        }
        case 0x3e:                  // mp_class_ini
            WORD_();
            if (strlen(word) >= 0x40) {
                COM_message("mp_class_ini, filename too long (max is 63 characters): %s", word);
                break;
            }
            strcpy(g_10797df0[side][cls].m_ini, word);
            break;
        case 0x3f:                  // mp_class_eqpname
            WORD_();
            if (strlen(word) >= 0x20) {
                COM_message("mp_class_eqpname, folder name too long (max is 31 characters): %s", word);
                break;
            }
            strcpy(g_10797df0[side][cls].m_eqpName, word);
            break;
        case 0x46:                  // qf_side
            INT_(qside);
            WORD_();
            sprintf(buf, "ini\\players\\%s", word);
            strcpy(g_10826d80.m_side[qside].m_name, buf);
            g_10826d80.m_side[qside].m_id = qside;
            break;
        case 0x47: {                // qf_pc_weap
            int slot, id, n;
            INT_(slot);
            INT_(id);
            INT_(n);
            g_10826d80.m_side[qside].AddPcWeap(slot, id, n);
            break;
        }
        case 0x48: {                // qf_ally
            int id, a;
            INT_(id);
            INT_(a);
            WORD_();
            GAM_Parse_GetWord(buf);
            g_10826d80.m_side[qside].AddAlly(id, a, word, buf);
            break;
        }
        case 0x49: {                // qf_ally_weap
            int slot, id;
            INT_(slot);
            INT_(id);
            g_10826d80.m_side[qside].AddAllyWeap(slot, id);
            break;
        }
        case 0x4a:                  // qf_ally_eqp
            WORD_();
            GAM_Parse_GetWord(buf);
            g_10826d80.m_side[qside].AddAllyEqp(word, buf);
            break;
        case 0x4c: {                // qf_enemy_group
            int id, n;
            INT_(id);
            INT_(n);
            g_10826d80.m_side[qside].AddEnemyGroup(id, n);
            break;
        }
        case 0x4d: {                // qf_enemy_inifile
            WORD_();
            GAM_Parse_GetWord(buf);
            int n = atoi(buf);
            sprintf(buf, "ini\\players\\%s", word);
            g_10826d80.m_side[qside].AddEnemyToGroup(buf, n);
            break;
        }
        case 0x4e:                  // qf_enemy_eqp
            WORD_();
            GAM_Parse_GetWord(buf);
            g_10826d80.m_side[qside].AddEnemyToGroupEqp(word, buf);
            break;
        case 0x4f: {                // qf_enemy_weap
            int c, id;
            INT_(c);
            INT_(id);
            g_10826d80.m_side[qside].AddEnemyWeap(c, id);
            break;
        }
        case 0x50: {                // qf_map
            int a, b, c;
            INT_(a);
            INT_(b);
            INT_(c);
            WORD_();
            GAM_Parse_GetWord(buf);
            g_10826d80.AddMap(a, b, c, word, buf);
            break;
        }
        case 0x51: {                // qf_map_team
            int t;
            unsigned int i;
            int j;
            INT_(t);
            for (i = 0; i < 4; i++)
                if (!g_10826d80.CurMap()->m_team[t][i].m_id)
                    break;
            if (i == 4) {
                COM_message("qf_map_team: team limit reached");
                break;
            }
            INT_(g_10826d80.m_map[g_10826d80.m_mapNum - 1].m_team[t][i].m_id);
            unsigned int k = 0;
            while (k < 6) {
                WORD_();
                j = atoi(word);
                g_10826d80.m_map[g_10826d80.m_mapNum - 1].m_team[t][i].m_weap[k] = j;
                k++;
                if (!j)
                    break;
            }
            g_10826d80.m_map[g_10826d80.m_mapNum - 1].m_team[t][i].m_num = k - 1;
            break;
        }
        default:
            LG(2, "Unknown command: %d", cmd);
            break;
        }
    }
    if (g_1082caac) {
        HeapFree(g_1077774c, 0, g_1082caac);
        g_1082caac = 0;
    }
    return 1;
    }
    }
    return 0;
}
