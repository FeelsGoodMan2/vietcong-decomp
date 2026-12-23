// Swarm 39, part 1: per-frame update of the held weapon.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gam_weapdef.h"

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void SetMul(float a, float b, float c, float f)
    {
        x = a * f;
        y = b * f;
        z = c * f;
    }

    void Scale(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f)
            Scale(1.0f / l);
    }
};
void GAM_WEAP_AngDir(c_Vector3 *out, float spread, float heading, float pitch); // 0x101c75f0
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
inline float GAM_RndR(float r) { return GAM_Rnd1() * r; }
inline float GAM_RndZ(float r)
{
    if (r == 0.0f)
        return 0.0f;
    return GAM_Rnd1() * r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

class c_ske_skelet;
struct s_lig_light {
    float m_r, m_g, m_b;
    float m_radius;
    float m_10, m_14;
    float m_const;
    float m_linear;
    int m_type;                     // +0x20
    int m_24;
    c_Vector3 m_pos;
    float m_34[3];
    int m_40;
};
struct s_REN_VideoOpt { int _00[0xd]; int m_34; };
struct s_COM_sarea { unsigned char m_flags; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int a, ...);
__declspec(dllimport) char *SCR_GetExecError(int a);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) void COM_ExLight_Add(s_lig_light *l, float time, unsigned long flags);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);

inline void GAM_PlaySndAt(unsigned long id, void *pos, unsigned long kind, unsigned long area, void *own, unsigned long fl)
{
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(pos, kind, area), kind, (unsigned long)own, fl, 0, 0);
}

struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_GAM_matrix m_c;
};
struct s_GAM_ent { int m_0; c_GAM_wnode *m_4; };
inline c_Vector3 GAM_MatPos(s_GAM_matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
inline c_Vector3 GAM_NodPos(s_GAM_ent *n)
{
    s_GAM_matrix wm;
    c_GAM_wnode *w = n->m_4;
    w->GetWorld(&wm);
    return GAM_MatPos(&w->m_c);
}

class c_weap;
class c_GAM_aimSt {
public:
    int _00[0x307];
    c_Vector3 m_c1c;                // throw direction
    int m_c28;
    float m_c2c;                    // throw time
    int _c30[0x24];
    float m_cc0;
};
struct s_GAM_timedVec {
    void Set(c_Vector3 *v, float a);                // 0x1017f1d0
    int m_0;
};
class c_GAM_player {
public:
    void AddAnim(s_GAM_anim *anim);                 // 0x10172ca0
    void Shout(int id, unsigned int num, float a, float b, float c); // 0x1017ba70
    void SetAction(int type, int net);              // 0x1017f6b0
    void RemoveAmmo(short type, short count);       // 0x10188360
    short GetAmmo(short type);                      // 0x101883a0
    c_Vector3 Get_d0();                             // 0x1018b9a0
    void Set_34c(const c_Vector3 *v);               // 0x1018ba50
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
    c_Vector3 GetWorldNeckPos();                    // 0x1018bcb0
    c_Vector3 GetAimPos(int a);                     // 0x1018bd00
    float Get_364();                                // 0x1018c7c0
    void Add_364(float v);                          // 0x1018c7e0
    float GetPhaseTime();                           // 0x1018c880
    int Get_328State();                             // 0x1018c890
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930
    void RemoveWeapon(c_weap *w);                   // 0x1018d4a0
    c_weap *EnsureWeapon();                         // 0x1018d510
    float Get_324();                                // 0x1018d5e0
    void Max_b34(float v);                          // 0x101912c0
    int GetNetId() { return *m_10c; }

    void NeckPos(c_Vector3 *p) { *p = GetWorldNeckPos(); }
    void ViewPos(c_Vector3 *p, int a) { *p = GetViewPos(a); }
    void AimPos(c_Vector3 *p, int a) { *p = GetAimPos(a); }
    float Speed() { return V_Len(m_dc.x, m_dc.y, m_dc.z); }
    int m_0;
    int m_kind;
    int m_side;                     // +0x08
    int m_group;
    int _10;
    unsigned int m_link;            // +0x14, 1 and 2 = sits at a car or a mounted weapon
    int _18[7];
    c_Vector3 m_34;                 // shot position and direction of the link
    c_Vector3 m_40;
    int _4c[0x1f];
    int m_c8;
    int _cc[4];
    c_Vector3 m_dc;                 // speed
    int _e8[9];
    int *m_10c;
    int _110[0x82];
    float m_318;
    int _31c;
    float m_320;
    int _324[0x15];
    c_ske_skelet **m_378;
    int _37c[0xbc];
    unsigned int m_66c;             // sound area
    int _670[2];
    c_GAM_aimSt *m_678;
    int _67c[0x13];
    int m_6c8;
    int _6cc[0xef];
    s_GAM_timedVec m_a88;
};
class c_GAM_sway {
public:
    void Tick(float dt, c_weap *w);                 // 0x101c77c0
    int _00[7];
};
class c_GAM_flash {
public:
    void Start(float t, float ang);                 // 0x101ce370
    unsigned int m_num[2];
    s_GAM_ent *m_ent[2][3];
};
struct s_GAM_n78 {
    s_GAM_n78 *m_0;
    int _04[0x15];
    int m_flags;                    // +0x58
    int _5c[7];
    int m_script;                   // +0x78
};
struct s_SCR_nodMsg {
    int m_0;
    s_GAM_n78 *m_4;
    int _08[5];
    int m_1c;
};
s_GAM_n78 *GAM_FindN78(s_GAM_n78 *p);               // 0x101d07f0

class c_GAM_mwp {                   // mounted weapon
public:
    void GetBarrel(c_GAM_player *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int d); // 0x101d03d0
    void StartFlash(float t)
    {
        m_flash = t;
        m_flashLeft = t;
        if (m_flashRot == 0.0f)
            m_flashAng = GAM_Rnd1() * 3.14159274f;
        else if (m_flashRot > 3.14159274f)
            m_flashAng = 0;
        else
            m_flashAng = rand() % 100 * m_flashRot;
    }
    void MakeShotScript()
    {
        s_GAM_n78 *n = m_48;
        if (!n->m_script) {
            if (n->m_flags & 8)
                return;
            n = GAM_FindN78(n->m_0);
        }
        if (n) {
            s_SCR_nodMsg msg;
            memset(&msg, 0, sizeof(msg));
            msg.m_0 = 8;
            msg.m_1c = 0;
            msg.m_4 = n;
            COM_EXCP_SetProc(0, 0x63e804);
            COM_EXCP_SetProc(7, 0x63e804);
            void *r = SCR_ExecScript(n->m_script, &msg);
            COM_EXCP_SetProc(0, 0x63e805);
            COM_EXCP_SetProc(7, 0x63e805);
            if (!r)
                COM_message("c_GAM_mwp::MakeShotScript error\n\n%s", SCR_GetExecError(n->m_script));
        }
    }
    int _00[0x12];
    s_GAM_n78 *m_48;
    int _4c[5];
    s_GAM_ent *m_60;                // muzzle node
    int _64[9];
    float m_flash;                  // +0x88
    float m_flashLeft;
    float m_flashAng;
    int _94;
    float m_flashRot;               // +0x98
    int _9c[2];
    int m_who;                      // +0xa4, who holds it
    c_weap *m_weap;
};
struct s_GAM_mpPl { int _00[0x3d]; c_GAM_player *m_f4; };
struct s_GAM_misNew {
    int m_id;
    int m_snd;
    float m_hearDist;
    c_GAM_player *m_who;
    c_Vector3 m_from;
    c_Vector3 m_dir;                // +0x1c
    float m_speed;
    int m_weap;
    int m_send;                     // +0x30
};
struct s_GAM_throwMsg {
    float m_time;
    int m_who;
};
class c_GAM_sndQ {
public:
    float Play(int a, int *b);                      // 0x101ac350
};
struct s_GAM_camState { unsigned int Get04(); };    // 0x10102d30
struct s_GAM_mobj { int m_0, m_id; int _08[3]; int m_own; };
struct s_GAM_clayEnt { int m_0, m_id, m_own; };
struct s_GAM_ent920 { int _00[0x1d3]; int m_74c; };
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    int m_0;
};
class c_GAM_LevelScript {
public:
    void LoudShot(c_GAM_player *s, const c_Vector3 *pos); // 0x100c4f60
    void LightStick_Used();                         // 0x100c5360
    int m_0;
};
class c_GAM_radioScr {
public:
    void RadioUsed();                               // 0x100cdde0
    int m_0;
};
struct s_SC_sph {
    c_Vector3 m_pos;
    float m_r;
};

int GAM_100cd610(int a, int b);                     // 0x100cd610
s_GAM_mpPl *GAM_MP_FindPlayer(int id);              // 0x1014b590
void GAM_SendHit(int *p, int a, char *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2,
                 c_Vector3 *v3, int f, int loc, int fl); // 0x10161300
int GAM_10161b30(int to, c_Vector3 *v, int a, int b, int c); // 0x10161b30
void GAM_AiNoise(c_GAM_player *p, c_Vector3 *pos, float r); // 0x1018f5d0
void SC_Ai_StopDanger(int side, int group, float a); // 0x101bcd30
int GAM_NewMissile(s_GAM_misNew *n);                // 0x101cc000


extern c_GAM_LevelScript g_106ad4b8;
extern c_GAM_teamTab g_106adef0;
extern c_GAM_radioScr g_106b4508;
extern int g_106b4514;
extern int g_106b4518;
extern int g_10777d2c;
extern s_GAM_camState g_10778120;
extern int g_10802a10;
extern c_GAM_sndQ g_10803618;
extern int g_10803680;
extern c_GAM_player *g_1080d458;
extern float g_102198d4;
extern s_GAM_mobj *g_1082cab8[];
extern s_WEAP_missile *g_1082cec4[0x20];
extern int g_1082df90;
extern float g_1082dfec;
extern unsigned int g_1082ed64;
extern unsigned int g_1082ed68;
extern s_GAM_clayEnt *g_1082ed6c[];
extern int g_1082f940;              // a script waits for a loud shot
extern s_SC_sph g_1082f944;

inline s_GAM_mobj *GAM_FindMobj(int own, int id)
{
    for (unsigned int i = 0; i < g_1082ed64; i++)
        if (g_1082cab8[i]->m_own == own && g_1082cab8[i]->m_id == id)
            return g_1082cab8[i];
    return 0;
}
inline s_GAM_clayEnt *GAM_FindClay(int own, int id)
{
    for (unsigned int i = 0; i < g_1082ed68; i++)
        if (g_1082ed6c[i]->m_own == own && g_1082ed6c[i]->m_id == id)
            return g_1082ed6c[i];
    return 0;
}

class c_weap {
public:
    void Scr3pv_Shot(c_GAM_player *who);            // 0x101c64d0
    void Scr3pv_SetBayonet(c_GAM_player *who);      // 0x101c66d0
    void Reload(unsigned int n);                    // 0x101c9920
    void StartReload(int first);                    // 0x101c9c50
    void DoTick(float dt, int press);
    short GetBatchMagazineId()
    {
        if (m_curBatch >= m_def->m_batchNum) {
            LG(2, "c_weap::GetCurBatchMagazineId error");
            return 0;
        }
        return m_def->m_batches[m_curBatch].m_magazine;
    }
    // rotation of a thrown grenade: axis and angle speeds
    void ThrowSpin(const c_Vector3 &dir, c_Vector3 *spin, c_Vector3 *rot)
    {
        if (m_c8 == 1 && m_def->m_item == 11) {
            rot->x = 0;
            rot->y = 0;
            rot->z = (float)atan2(dir.x, dir.y);
            spin->x = -(float)cos(rot->z);
            spin->y = (float)sin(rot->z);
            spin->z = 0;
            spin->Scale(-(GAM_Rnd1() * 3.0f + 10.0f));
        } else {
            spin->x = GAM_Rnd1() * 15.0f;
            spin->y = GAM_Rnd1() * 15.0f;
            spin->z = GAM_Rnd1() * 15.0f;
            memset(rot, 0, sizeof(*rot));
        }
    }

    s_WEAP_def *m_def;
    c_GAM_player *m_own;
    c_GAM_mwp *m_8;
    int _0c[6];
    float m_24;                     // ready for the next batch at 1
    int _28;
    unsigned int m_curBatch;        // +0x2c
    int _30[3];
    short m_mag[2];                 // +0x3c
    float m_reloadLeft;             // +0x40
    float m_reloadTime;
    float m_hearLeft;               // +0x48, time to the reload signal
    float m_switchLeft;             // +0x4c
    c_Vector3 m_target;             // +0x50
    int _5c[2];
    c_GAM_flash m_flash;            // +0x64
    float m_84;                     // falls to m_88
    float m_88;
    float m_8c;
    int _90[4];
    c_GAM_sway m_sway;              // +0xa0
    float m_time;                   // +0xbc, timer of the state
    int m_state;                    // +0xc0
    float m_holdTime;               // +0xc4, how long the grenade has been held
    int m_c8;                       // grenade: kind of the throw, traps: id
    float m_revLeft;                // +0xcc, time to the reverb sound
    int m_revSnd;
    int _d4[2];
    float m_removeLeft;             // +0xdc
    int m_tracerCnt;                // +0xe0
    int m_bayonet;
    int _e8;
    float m_stabLeft;               // +0xec
    float m_bayonetLeft;            // +0xf0
    float m_f4;
    int m_mine;                     // +0xf8
    float m_swing;                  // +0xfc
};

// STUB: GAME 0x101c7970 complete logic; heading of the AI shot spilled in the original, scratch register rotation, a few swapped loads
void c_weap::DoTick(float dt, int press)
{
    c_GAM_player *pl;
    c_Vector3 pos;
    c_Vector3 spin;
    c_Vector3 rot;
    c_Vector3 dir;
    if (m_def->m_item == 9 && m_time > 0.0f) {
        float old = m_time;
        m_time -= dt;
        if (old > 0.3f && m_time < 0.3f) {
            pos = m_own->Get_d0();
            switch (m_own->Get_328State()) {
            case 2:
                pos.z += 0.3f;
                break;
            case 1:
                pos.z += 0.4f;
                break;
            case 0:
                pos.z += 0.9f;
                break;
            }
            spin.x = GAM_Rnd1() * 2.0f;
            spin.y = GAM_Rnd1() * 2.0f;
            spin.z = 0;
            rot.x = GAM_Rnd1() * 0.4f + 1.5f;
            rot.y = 0;
            rot.z = 1.5f;
            GAM_SendHit(m_own->m_10c, 0x8e, 0, 0, &pos, 0, 0, &spin, &rot, 0, 0, 0);
            g_106ad4b8.LightStick_Used();
        }
        if (m_time < 0.0f)
            m_time = 0;
    }
    if (m_removeLeft > 0.0f) {
        m_removeLeft -= dt;
        if (m_removeLeft <= 0.0f)
            m_own->RemoveWeapon(this);
        return;
    }
    if (m_own) {
        pl = m_own;
        m_sway.Tick(dt, this);
    } else {
        if (!m_8->m_who)
            return;
        s_GAM_mpPl *mp = GAM_MP_FindPlayer(m_8->m_who);
        if (!mp)
            return;
        pl = mp->m_f4;
        if (!pl)
            return;
    }
    if (m_revLeft > 0.0f) {
        m_revLeft -= dt;
        if (m_revLeft <= 0.0f)
            SNDS_PlaySound(0, m_revSnd, COM_SndCtrl_Create(0, 5, 0), 5, (unsigned long)this, 0x600, 0, 0);
    }
    switch (m_def->m_item) {
    case 0: {
        s_WEAP_batch *batch;
        int stab;
        int id = GetBatchMagazineId();
        if (m_mag[id] > m_def->m_mag[id].m_size)
            m_mag[id] = 0;
        if (m_own && m_own->EnsureWeapon() == this && !m_own->m_6c8 && m_24 >= 1.0f && m_reloadLeft <= 0.0f) {
            if (m_mag[id] < m_def->m_batches[m_curBatch].m_ammos &&
                m_own->GetAmmo(m_def->m_mag[m_def->m_batches[m_curBatch].m_magazine].m_ammoType) > 0)
                StartReload(1);
        }
        if (m_84 > 0.0f) {
            if (m_84 <= m_88)
                m_84 -= dt * m_8c;
            else
                m_84 = m_88;
        }
        if (m_hearLeft > 0.0f) {
            m_hearLeft -= dt;
            if (m_hearLeft <= 0.0f) {
                m_own->NeckPos(&pos);
                GAM_AiNoise(m_own, &pos, m_def->m_reloadHearDist);
            }
        }
        if (m_reloadLeft > 0.0f) {
            if (this == m_own->EnsureWeapon() && !m_own->m_6c8) {
                m_reloadLeft -= dt;
                if (m_reloadLeft <= 0.0f) {
                    m_24 = 1.0f;
                    Reload(0);
                    return;
                }
                float old = m_reloadTime;
                m_reloadTime += dt;
                int k = m_def->m_batches[m_curBatch].m_magazine;
                for (unsigned int i = 0; i < (unsigned int)m_def->m_mag[k].m_reloadNum; i++) {
                    if (m_def->m_mag[k].m_reloadAt[i] >= old && m_def->m_mag[k].m_reloadAt[i] < m_reloadTime)
                        Reload((unsigned char)m_def->m_mag[k].m_reloadCnt[i]);
                }
                return;
            }
            m_reloadLeft = 0;
            m_24 = 1.0f;
            return;
        }
        if (m_switchLeft > 0.0f) {
            m_switchLeft -= dt;
            return;
        }
        if (m_f4 > 0.0f) {
            m_f4 -= dt;
            if (m_f4 <= 0.0f)
                Scr3pv_SetBayonet(m_own);
        }
        if (m_bayonetLeft > 0.0f)
            m_bayonetLeft -= dt;
        if (m_stabLeft > 0.0f) {
            m_stabLeft -= dt;
            stab = 1;
            batch = &m_def->m_bayonet->m_batch;
        } else {
            if (!pl)
                return;
            if (pl->m_kind == 1 && pl->m_320 > 0.9f) {
                m_swing += dt;
                if (m_swing > m_def->m_swingFullTime)
                    m_swing = m_def->m_swingFullTime;
            } else {
                m_swing -= dt * m_def->m_swingFullTime * 0.33f;
                if (m_swing < 0.0f)
                    m_swing = 0;
            }
            if (m_24 >= 1.0f)
                return;
            batch = &m_def->m_batches[m_curBatch];
            stab = 0;
        }
        s_GAM_misNew nm;
        c_Vector3 muzzle;
        c_Vector3 shotDir;
        float old = m_24;
        int first = 1;
        int haveMuzzle = 0;
        m_24 += dt * batch->m_perSec;
        for (unsigned int i = 0; i < batch->m_shotNum; i++) {
            if (!(batch->m_shots[i].m_phase >= old && batch->m_shots[i].m_phase < m_24))
                continue;
            if (pl)
                pl->m_c8 |= 0x80;
            s_WEAP_shot *shot = &batch->m_shots[i];
            if (!stab) {
                if (m_8) {
                    m_8->StartFlash(shot->m_flash);
                    c_Vector3 v;
                    v.SetMul(GAM_Rnd1(), GAM_Rnd1(), GAM_Rnd1(), 0.01f);
                    if (pl)
                        pl->m_a88.Set(&v, 0.1f);
                    m_8->MakeShotScript();
                } else
                    m_flash.Start(shot->m_flash, m_def->m_flashRot);
            }
            pl->Shout(7, 700, 0.4f, 0.2f, 0.2f);
            nm.m_who = pl;
            nm.m_id = shot->m_missile;
            s_WEAP_missile *mis = g_1082cec4[nm.m_id];
            nm.m_snd = shot->m_snd;
            nm.m_hearDist = batch->m_hearDist;
            if (m_own) {
                switch (m_own->m_link) {
                case 1:
                case 2:
                    if (m_own->m_678) {
                        c_GAM_player *o = m_own;
                        if (!SKE_GetBoneEndLoc(*o->m_378, 0x12, &nm.m_from))
                            COM_message("GAM_PLAYER_LINK_AT_CAR: SKE_GetBoneEndLoc() failed");
                    } else
                        nm.m_from = m_own->m_34;
                    break;
                default:
                    COM_message("Shoot from unsupported link type");
                    break;
                case 0:
                    if (!haveMuzzle && m_flash.m_num[1]) {
                        muzzle = GAM_NodPos(m_flash.m_ent[1][0]);
                        haveMuzzle = 1;
                    }
                    if (haveMuzzle && (m_own != g_1080d458 || g_10778120.Get04() != 3 || m_def->m_id == 0x1b))
                        nm.m_from = muzzle;
                    else
                        m_own->ViewPos(&nm.m_from, 0);
                    break;
                }
            } else
                nm.m_from = GAM_NodPos(m_8->m_60);
            if (shot->m_lightRadius != 0.0f && REN_GetVideoOpt()->m_34 && !g_10802a10) {
                s_lig_light li;
                li.m_r = shot->m_lightR;
                li.m_g = shot->m_lightG;
                li.m_b = shot->m_lightB;
                li.m_radius = GAM_RndZ(shot->m_lightRadiusRnd) + shot->m_lightRadius;
                li.m_const = GAM_RndZ(shot->m_lightConstRnd) + shot->m_lightConst;
                li.m_linear = GAM_RndZ(shot->m_lightLinearRnd) + shot->m_lightLinear;
                li.m_type = 0;
                if (m_own) {
                    switch (m_own->m_link) {
                    case 1:
                    case 2:
                        li.m_pos = m_own->m_40;
                        break;
                    default:
                        COM_message("Shoot from unsupported link type");
                        break;
                    case 0:
                        m_own->GetDir(&li.m_pos, 0.1f, 0);
                        break;
                    }
                    m_own->GetDir(&li.m_pos, 0.1f, 0);
                    li.m_pos.x += nm.m_from.x;
                    li.m_pos.y += nm.m_from.y;
                    li.m_pos.z += nm.m_from.z;
                } else
                    li.m_pos = nm.m_from;
                li.m_40 = 0;
                COM_ExLight_Add(&li, GAM_RndZ(shot->m_lightTimeRnd) + shot->m_lightTime, 1);
            }
            if (first) {
                first = 0;
                if (m_own) {
                    if (!(g_1080d458 == m_own && g_10778120.Get04() == 3) && !stab)
                        Scr3pv_Shot(m_own);
                    if (pl->m_kind == 3) {
                        c_Vector3 d;
                        d = V_Sub(m_target, nm.m_from);
                        nm.m_dir = d;
                        float heading = (float)atan2(d.x, d.y);
                        GAM_WEAP_AngDir(&nm.m_dir, m_own->Get_364() * 0.5f, heading,
                                        -(float)atan2(d.z, sqrt(d.x * d.x + d.y * d.y)));
                    } else {
                        switch (m_own->m_link) {
                        case 1:
                        case 2:
                            nm.m_dir = m_own->m_40;
                            break;
                        default:
                            COM_message("Shoot from unsupported link type");
                            break;
                        case 0:
                            m_own->GetDir(&nm.m_dir, m_own->Get_364() * 0.5f, m_own == g_1080d458);
                            break;
                        }
                    }
                } else
                    m_8->GetBarrel(0, 0, &nm.m_dir, 0, 0);
                shotDir = nm.m_dir;
            }
            nm.m_dir = shotDir;
            if (shot->m_spread != 0.0f) {
                nm.m_dir.x += GAM_RndR(shot->m_spread);
                nm.m_dir.y += GAM_RndR(shot->m_spread);
                nm.m_dir.z += GAM_RndR(shot->m_spread);
            }
            nm.m_speed = mis->m_speed;
            if (m_8)
                nm.m_weap = m_8->m_weap->m_def->m_id;
            else
                nm.m_weap = 0;
            if (!stab && ++m_tracerCnt == m_def->m_tracerInterval) {
                m_tracerCnt = 0;
                nm.m_send = 1;
            } else
                nm.m_send = 0;
            if (m_own == g_1080d458 && g_10777d2c == 7) {
                switch (nm.m_id) {
                case 0x14:
                    break;
                default:
                    g_1082df90++;
                    break;
                case 0x15:
                    if (g_1082dfec > 0.0f)
                        COM_message("knife stats error");
                    g_1082dfec = 0.45f;
                    break;
                case 0x16:
                    break;
                }
            }
            GAM_NewMissile(&nm);
            if (nm.m_snd && (!pl->m_678 || pl->m_678->m_cc0 <= 0.0f)) {
                if (pl == g_1080d458 && g_10778120.Get04() == 3)
                    SNDS_PlaySound(0, nm.m_snd, COM_SndCtrl_Create(0, 14, 0), 14, (unsigned long)this, 0xc0000d00, 0, 0);
                else
                    SNDS_PlaySound(0, nm.m_snd, COM_SndCtrl_Create(&nm.m_from, 3, pl->m_66c), 3, (unsigned long)this, 0x80000d00, 0, 0);
            }
            if (pl == g_1080d458 && !stab && m_own) {
                if (!i) {
                    int l;
                    float t = g_10803618.Play(2, &l);
                    if (g_10803680 & 1)
                        m_own->Max_b34(t);
                    if (l)
                        m_24 = 1.0f - t * batch->m_perSec;
                }
                if (m_def->m_batches[m_curBatch].m_flags & WEAP_BF_DANGER)
                    SC_Ai_StopDanger(g_1080d458->m_side, g_1080d458->m_group, 5.0f);
                if (m_def->m_batches[m_curBatch].m_flags & WEAP_BF_AGRESSIVE) {
                    s_GAM_ent920 *e = g_106adef0.Func_100c5e00();
                    if (e)
                        e->m_74c = 0;
                    if (g_1082f940 && V_DistSq(nm.m_from, g_1082f944.m_pos) < g_1082f944.m_r) {
                        g_1082f940 = 0;
                        g_106ad4b8.LoudShot(nm.m_who, &nm.m_from);
                    }
                }
            }
            if (g_1082f940 && (batch->m_flags & WEAP_BF_AGRESSIVE) &&
                V_DistSq(nm.m_from, g_1082f944.m_pos) < g_1082f944.m_r) {
                g_1082f940 = 0;
                g_106ad4b8.LoudShot(nm.m_who, &nm.m_from);
            }
            if (m_own && !stab) {
                int k;
                switch (m_own->Get_328State()) {
                case 2:
                    k = 7;
                    break;
                case 1:
                    if (m_own->Get_324() == 1.0f)
                        k = 5;
                    else
                        k = 6;
                    break;
                case 0:
                    k = m_own->Get_324() == 1.0f ? 3 : 4;
                    break;
                }
                if (m_own->m_318 == 0.0f && V_LenSq(m_own->m_dc.x, m_own->m_dc.y, m_own->m_dc.z) < 0.01f &&
                    m_def->m_anim3pv[k])
                    m_own->AddAnim(m_def->m_anim3pv[k]);
                else {
                    switch ((unsigned int)m_def->m_id) {
                    case 0x1d:
                    case 0x1e:
                    case 0x21:
                        if (shot->m_phase == 0.0f)
                            m_own->SetAction(rand() % 2 + 6, 1);
                        break;
                    }
                }
            }
            if (m_own && g_1080d458 == m_own && shot->m_sndRev && !(COM_SAREA_Get(m_own->m_66c)->m_flags & 2)) {
                m_revLeft = 0.2f;
                m_revSnd = shot->m_sndRev;
            }
            if (m_own) {
                int aim;
                if (m_own->m_320 < 1.0f)
                    aim = 0;
                else
                    aim = 1;
                int st = m_own->Speed() > 0.5f ? 3 : m_own->Get_328State();
                m_own->Set_34c(&((c_Vector3 *)&shot->m_forceStand)[aim + st * 2]);
                m_own->Add_364(batch->m_fireChng);
            }
        }
        break;
    }
    case 4:
        // radio
        if (press && g_106b4514 && !g_106b4518)
            g_106b4508.RadioUsed();
        break;
    case 5:
        // grenades
    case 11: {
        int ammo = m_def->m_id == 0x3b ? 0x13 : 0x17;
        if (m_holdTime > 0.0f) {
            m_holdTime += g_102198d4 * dt;
            if (m_holdTime > 5.0f) {
                // held for too long
                m_own->RemoveAmmo(ammo, 1);
                m_own->ViewPos(&pos, 0);
                if (m_own->GetPhaseTime() <= 1.0f)
                    pos.z -= 0.4f;
                GAM_10161b30(m_own->GetNetId(), &pos, 1, m_own->GetNetId(), m_def->m_id);
                if (!m_own->GetAmmo(ammo)) {
                    m_own->RemoveWeapon(this);
                    return;
                }
                m_holdTime = 0;
                return;
            }
        }
        switch (m_state) {
        case 4:
            m_time -= dt;
            if (m_time <= 0.0f) {
                m_state = 0;
                m_time = 0;
            }
            break;
        case 2:
            m_time += dt;
            if (m_time < 1.0f)
                break;
        case 3: {
            if (m_own == g_1080d458)
                g_10803618.Play(5, 0);
            if (m_c8 != 2)
                m_own->SetAction(3, 1);
            else
                m_own->SetAction(5, 1);
            int item = GAM_100cd610(m_def->m_id, 0);
            if (item) {
                if (m_own->m_678) {
                    m_own->AimPos(&pos, 0);
                    dir = m_own->m_678->m_c1c;
                    ThrowSpin(dir, &spin, &rot);
                    s_GAM_throwMsg msg;
                    msg.m_time = m_own->m_678->m_c2c;
                    msg.m_who = *m_own->m_10c;
                    GAM_SendHit(m_own->m_10c, item, (char *)&msg, 8, &pos, 0, &dir, &spin, &rot, 0, 0, 0);
                } else {
                    switch (m_c8) {
                    default:
                        COM_message("unknown this->grenade_throw_type: %d", m_c8);
                        break;
                    case 2: {
                        m_own->AimPos(&pos, 1);
                        m_own->GetDir(&dir, 0, 0);
                        dir.z = 0;
                        dir.Normalize();
                        dir.Scale(m_time * 10.0f);
                        break;
                    }
                    case 1:
                        m_own->AimPos(&pos, 0);
                        m_own->GetDir(&dir, 0, 0);
                        dir.Scale(m_time * 20.0f);
                        break;
                    }
                    ThrowSpin(dir, &spin, &rot);
                    s_GAM_throwMsg msg;
                    msg.m_time = m_holdTime / g_102198d4;
                    msg.m_who = *m_own->m_10c;
                    GAM_SendHit(m_own->m_10c, item, (char *)&msg, 8, &pos, 0, &dir, &spin, &rot, 0, 1, 0);
                }
                m_own->m_c8 = pl->m_c8 | 0x80;
            } else
                COM_message("Grenade throw - no item found");
            m_own->RemoveAmmo(ammo, 1);
            if (m_own->GetAmmo(ammo) > 0) {
                m_time = 1.0f;
                m_state = 4;
                m_holdTime = 0;
            } else if (m_own == g_1080d458)
                m_removeLeft = 0.3f;
            else
                m_own->RemoveWeapon(this);
            break;
        }
        }
        break;
    }
    case 8:
        // booby trap
        switch (m_state) {
        case 3:
            m_time -= dt;
            if (m_time <= 0.0f) {
                m_own->RemoveAmmo(0x14, 1);
                if (m_own->GetAmmo(0x14) > 0)
                    m_state = 0;
                else
                    m_own->RemoveWeapon(this);
            }
            break;
        case 1:
            m_time -= dt;
            if (m_time <= 0.0f) {
                s_GAM_mobj *o = GAM_FindMobj(m_own->GetNetId(), m_c8);
                if (o && o->m_0)
                    m_state = 2;
            }
            break;
        }
        break;
    case 12:
        // claymore
        switch (m_state) {
        case 1:
            m_time -= dt;
            if (m_time <= 0.0f) {
                s_GAM_clayEnt *o = GAM_FindClay(m_own->GetNetId(), m_c8);
                if (o && o->m_0) {
                    m_state = 2;
                    if (m_own == g_1080d458)
                        g_10803618.Play(7, 0);
                }
            }
            break;
        }
        break;
    }
}
