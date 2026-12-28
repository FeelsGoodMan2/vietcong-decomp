// Swarm worker 85: per-frame tick of a player or soldier.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>

struct c_Vector3 {
    float x, y, z;
    void Zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    void Scale(float k)
    {
        x *= k;
        y *= k;
        z *= k;
    }
    float LenSq() const { return x * x + y * y + z * z; }
};
struct s_sphere { c_Vector3 m_0; float m_c; };
class c_GAM_vec3f {
public:
    c_GAM_vec3f Add(float a, float b, float c) const; // 0x10020a10
    void Normalize();                               // 0x10025020
    float x, y, z;
};
struct s_ED_mat { float m[16]; };
struct s_GAM_matrix { float m[16]; };
struct s_GAM_nodeCol { int _0[3]; float m_c; int _10; float m_14; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 ToWorld(c_Vector3 v);                 // 0x1017a8b0
    __forceinline c_Vector3 GetPos()
    {
        c_Vector3 r;
        s_GAM_matrix t;
        s_ED_mat *p;
        GetWorld(&t);
        p = &m_c;
        if (!p) {
            r.Zero();
        } else {
            float w = 1.0f / p->m[15];
            r.x = p->m[12] * w;
            r.y = p->m[13] * w;
            r.z = p->m[14] * w;
        }
        return r;
    }
    int _0[3];
    s_ED_mat m_c;                                   // +0xc
    int _4c[4];
    s_GAM_nodeCol *m_5c;                            // +0x5c
};
struct s_GAM_vehObj { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_drvCmd { int m_0; float m_4, m_8, m_c, m_10, m_14, m_18; };
class c_GAM_player;
class c_GAM_mwp {
public:
    void Clear();                                   // 0x101cf730
    void Turn(float dy, float dx);                  // 0x101cf740
    void GetBarrel(c_GAM_player *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int d); // 0x101d03d0
    int Fire();                                     // 0x101d07d0
    int _0[0x27];
    float m_9c, m_a0;                               // +0x9c
    int _a4[9];
    unsigned short m_c8;                            // +0xc8 network id
};
struct s_GAM_veh85 {
    s_GAM_vehObj *m_0;
    int _4[10];
    s_GAM_drvCmd m_2c;                              // +0x2c ship controls
    int _48[0x20];
    unsigned short m_c8;                            // +0xc8 network id
    unsigned short _ca;
    int _cc[0x36];
    s_GAM_drvCmd m_1a4;                             // +0x1a4 car controls
};
struct s_COM_Car_Entry {
    int m_0;                                        // occupied
    int _4[3];
    int m_10;                                       // +0x10 1 driver
    int _14[2];
    c_Vector3 m_1c;                                 // +0x1c where to get out
    int _28[2];
    c_Vector3 m_30;                                 // +0x30 seat
    c_Vector3 m_3c;                                 // +0x3c eyes
    float m_48, m_4c, m_50, m_54;                   // +0x48 view limits
    int _58[4];
    int m_68;
    int _6c[0xd];
    c_GAM_mwp *m_a0;                                // +0xa0 gun
};
struct s_GAM_input {
    float m_0;                                      // speed of looking
    float m_4, m_8, m_c, m_10;                      // +0x4 left/right, up/down
    int m_14;                                       // look straight
    int m_18, m_1c, m_20, m_24;                     // +0x18 forward, back, left, right
    int m_28;
    int m_2c, m_30;                                 // +0x30 jump
    int m_34, m_38, m_3c, m_40;                     // +0x34 crouch, crouch toggle, prone, prone toggle
    int m_44, m_48;                                 // +0x44 lean left, right
    int m_4c, m_50;                                 // walk, walk toggle
    int m_54;                                       // aim
    int _58;
    int m_5c;
    int _60;
    int m_64, m_68;                                 // +0x64 use, drop
    int _6c[2];
    int m_74, m_78, m_7c, m_80;                     // +0x74 fire
    int m_84, m_88;                                 // +0x84 reload, bayonet
    int m_8c, m_90, m_94;
    int _98[2];
    int m_a0, m_a4;                                 // +0xa0
    int m_a8[11];                                   // +0xa8 weapon slots
    int m_d4;
    float m_d8;                                     // +0xd8 speed limit
    c_Vector3 m_dc;                                 // +0xdc aim direction
};
typedef char sz_input[sizeof(s_GAM_input) == 0xe8 ? 1 : -1];

class c_BES_BarAnim { public: int m_0; int m_4[1]; };
class c_BES_Ladder { public: int _0[0x2f]; float m_bc; };
class c_cface { public: int _0[9]; c_Vector3 m_24; };
struct s_COL_obj { int _0[3]; c_Vector3 m_c; };
struct s_COL_past_info {
    unsigned int m_0;
    c_cface *m_4[0x20];
    c_Vector3 m_84[0x20];
    int m_204;
};
struct s_COM_COL_sphdo {
    int m_0;
    c_Vector3 m_4;
    int m_10;
    c_Vector3 m_14;                                 // +0x14 push
    float m_20;                                     // +0x20 damage
    int _24[5];
    void *m_38;
};
struct s_GAM_animS { int _0[2]; float m_8; unsigned int m_c; };
struct s_GAM_animW { float m_0; s_GAM_animS **m_4; };
struct s_GAM_barEnt { struct { int _0[3]; int m_c; } *m_0; int _4[3]; };
struct s_GAM_wpnDef {
    int m_0;
    int _4[0x1c];
    int m_74;
    int _78;
    unsigned int m_7c;
    int _80[2];
    float m_88;
    int _8c[0x74];
    int m_25c;
};
class c_GAM_wpnT { public: int Check(); };          // 0x101c5770
class c_weap {
public:
    void DoTick(float dt, int press);               // 0x101c7970
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    int HasBayonet();                               // 0x101c7950
    void ToggleBayonet();                           // 0x101c99a0
    void Melee();                                   // 0x101c9b60
    void StartReload(int first);                    // 0x101c9c50
    void Func_101ca7f0();                           // 0x101ca7f0
    void Trigger(int fire, int alt, int click, c_Vector3 *dir); // 0x101ca890
    s_GAM_wpnDef *m_0;
    int _4[0xf];
    float m_40;                                     // +0x40
};
class c_GAM_ai {
public:
    void Tick(float dt);                            // 0x1019b440
    void Recoil(float dt, float a);                 // 0x1019b1e0
    void FillSeatCmd(s_GAM_input *in, float dt);    // 0x101a0b60
    void FillCmd(s_GAM_input *in, float dt);        // 0x101a0de0
    int GetDrive(s_GAM_drvCmd *cmd);                // 0x101a4750
    c_GAM_player *m_0;
    int _4[0x7];
    int m_20;
    c_Vector3 m_24;
    int _30[0xbe];
    int m_328;
    int _32c[0x236];
    unsigned int m_c04;
    int _c08[0x71];
    int m_dcc;
    int _dd0[0x13];
    int m_e1c;
    int _e20[0x3];
    int m_e2c;
    int _e30[0xa];
    int m_e58;
    int _e5c[0x2];
    int m_e64;
};
class s_GAM_PL_stats {
public:
    void Func_10192080(int a);                      // 0x10192080
    c_GAM_player *m_0;
    int _4;
    float m_8;                                      // +0x8 health
    int _c;
    float m_10;                                     // +0x10 full health
};
struct s_GAM_net10c {
    int m_0;
    int _4[0x7];
    int m_20;
    int _24[1];
    char m_28[0x10];
    int _38[0x38];
    float m_118;
    float m_11c;
    int _120[0x3];
    float m_12c;
    float m_130;
    c_Vector3 m_134;
    float m_140;
    float m_144;
    float m_148;
    float m_14c;
    int _150[1];
    float m_154;
    int _158[1];
    unsigned char m_15c;
    char _15d[1];
    unsigned short m_15e;
    char _160[14];
    char m_16e[0x4];
    char _172[86];
    unsigned char m_1c8;
    char _1c9[3];
    float m_1cc;
    float m_1d0;
    c_Vector3 m_1d4;
    float m_1e0;
    float m_1e4;
    float m_1e8;
    float m_1ec;
    int _1f0[1];
    float m_1f4;
    int _1f8[1];
    unsigned char m_1fc;
    char _1fd[1];
    unsigned short m_1fe;
    unsigned short m_200;
    unsigned short m_202;
    unsigned char m_204;
    char _205[9];
    char m_20e[0x4];
};
class c_ISKE;
class c_GAM_poseQ {
public:
    int Tick(float dt, c_GAM_player *p);            // 0x1017dd20
};
class c_GAM_shake {
public:
    void Tick(float dt);                            // 0x1017f2b0
};
class c_GAM_fade1c {
public:
    void Tick(float dt);                            // 0x1017b5a0
    int _0[7];
};
class c_GAM_waterChk {
public:
    void Tick(float dt, c_GAM_player *p);           // 0x101b52f0
};
class s_GAM_1017f7e0 {
public:
    void Tick(float dt);                            // 0x1017f8c0
};
class s_GAM_blink {
public:
    void Update(float dt);                          // 0x1017dc40
};
class c_SC_anim4b8 {
public:
    float Play(char *name, int a, int b, int c);    // 0x101b0520
};
class c_GAM_a18 {
public:
    void Tick(float dt, c_GAM_player *p);           // 0x1017ee00
};
class c_GAM_c7c {
public:
    void Lerp(char *a, char *b, float ka, float kb); // 0x10187510
};
struct s_GAM_tim { char m_0; float m_4; };
struct s_GAM_evCf {
    int m_0, m_4;
    int m_8;
    c_Vector3 m_c, m_18;
    float m_24, m_28, m_2c, m_30, m_34, m_38;
    int m_3c, m_40;
};
class c_GAM_ev40 {
public:
    c_GAM_ev40();                                   // 0x100256e0
    s_GAM_evCf m_0;
};
class c_GAM_evq {
public:
    int GetType();                                  // 0x10187500
    void Push(s_GAM_evCf *e);                       // 0x10112070
};
class c_GAM_cam {
public:
    unsigned int Get04();                           // 0x10102d30
    void SetMode(int m);                            // 0x10128c80
};
class c_GAM_ruleD {
public:
    int CanLeave(c_GAM_player *p);                  // 0x100c5b60
};
class c_SW37_report {
public:
    void Say(c_Vector3 *pos);                       // 0x100d2de0
};
class c_GAM_mapView {
public:
    void Toggle(int on);                            // 0x1011aec0
    void Drag(float dx, float dy);                  // 0x1011af80
    int Project(float *ox, float *oy);              // 0x1011b960
};
class s_GAM_side {
public:
    void AddOccHD(short v);                         // 0x100c6f40
    void RemOccHD(unsigned short v);                // 0x100c6f80
    int HasOcc(short v);                            // 0x100c6fe0
    int _0[7];
};
struct s_GAM_animFl { int m_0, m_4; };

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void ISKE_DoTick(c_ISKE *s, float dt, int a);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_PROF2_Begin(unsigned long id);
__declspec(dllimport) void COM_PROF2_End(unsigned long id);
__declspec(dllimport) void COM_WP_GetInRange(s_sphere *s, unsigned short *ids, unsigned long *num);
__declspec(dllimport) unsigned long COM_WP_GetFlags(short id);
__declspec(dllimport) void COM_WP_GetPos(short id, c_Vector3 *v);
__declspec(dllimport) int COM_WP_GetNearest(s_sphere *s, c_Vector3 *v, int a);
__declspec(dllimport) unsigned long COM_COL_GetSphereCollisionsMinZNormal(s_sphere *s, float z, c_cface **f);
__declspec(dllimport) int COM_COL_SphereCollide(s_sphere *s);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *s);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) c_Vector3 COL_OBJ_GetPos(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_SetDir(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) c_Vector3 COL_OBJ_GetDir(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float f, s_COM_COL_sphdo *s, char *name);
__declspec(dllimport) void COM_SNEAK_GetLookVector(void *s, c_Vector3 *v);
__declspec(dllimport) void COM_SNEAK_Release(void *s);
__declspec(dllimport) void COM_SNEAK_GetPos(void *s, c_Vector3 *v);
__declspec(dllimport) float COM_SNEAK_GetRz(void *s);
__declspec(dllimport) void COM_SNEAK_Move(void *s, c_Vector3 *d, float turn, float dt, s_COL_past_info *p);
__declspec(dllimport) c_BES_BarAnim *COM_BARANIM_Get(s_sphere *s, int *idx, c_Vector3 *pos, c_Vector3 *dir, float f);
__declspec(dllimport) c_BES_Ladder *COM_LADDER_Get(c_Vector3 *p, c_Vector3 *o, c_Vector3 *dir, int *top);
__declspec(dllimport) c_BES_Ladder *COM_LADDER_GetForAI(c_Vector3 *p, c_Vector3 *to, int *top);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);

c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0
void GAM_CliSend(int id, char *buf, int len, int rel, float d); // 0x1014b640
int GAM_10163170(int to, float v);                  // 0x10163170
int GAM_10165da0(int to, const float *v);           // 0x10165da0
void GAM_GetInput(s_GAM_input *in, float dt);       // 0x10175ef0
int GAM_PL_InputIsIdle(s_GAM_input *in);            // 0x10175d40
c_GAM_mwp *GAM_MWP_FindC8(short v);                 // 0x101d0b20

extern c_GAM_ruleD g_106adef0;
extern s_GAM_side g_106ae080[];
extern int g_106b456c;
extern c_SW37_report g_106b4570;
extern c_GAM_evq g_1071d050;
extern c_GAM_mapView g_1071d7e8;
extern HANDLE g_1077774c;
extern unsigned int g_10777d30;
extern c_GAM_cam g_10778120;
extern float g_10778334;
extern int g_10778fe4;
extern float g_107c0fb0;
extern s_GAM_animFl g_10800a78[1005];
extern s_GAM_barEnt g_10802a20[];
extern unsigned short g_10803f6c[];
extern s_GAM_animW *g_10804014[][1005];
extern c_GAM_player *g_1080d458;
extern int g_1020da7c;

#define PROC(n) COM_EXCP_SetProc(0, n)
#define G_PI 3.14159274f
#define G_2PI 6.28318548f

class c_GAM_player {
public:
    void Tick(float dt, int a, int b, int c);       // 0x10181510
    void SphDO_Add();                               // 0x10172480
    void SphDo_Update();                            // 0x101725c0
    void WpnRecoilTick(float dt);                   // 0x101728b0
    void DoTick_Anim(float dt);                     // 0x101736e0
    float GetBreathHeal();                          // 0x10176fb0
    void StepSound(int idx);                        // 0x10177110
    void LayerSounds(float dt);                     // 0x101774d0
    void UpdateCover(float dt);                     // 0x10177850
    void UpdateSoundArea(c_Vector3 *prev);          // 0x10177b60
    void DropWeapon();                              // 0x10177d60
    void USE_Do(int a);                             // 0x10179d90
    void SeeTick(float dt);                         // 0x1017b800
    void FadesTick(float dt);                       // 0x1017b960
    void Shout(int id, unsigned int num, float a, float b, float c); // 0x1017ba70
    void ShoutTick(float dt);                       // 0x1017bbf0
    void UpdateMove(float dt);                      // 0x1017bff0
    void CarFlipped();                              // 0x1017c840
    int LeaveSeat();                                // 0x1017cf20
    int LeaveSeatTo(c_Vector3 *pos);                // 0x1017d070
    int LeaveHeli(int now, c_Vector3 *pos);         // 0x1017d320
    void Reset_1017d660();                          // 0x1017d660
    void StartSneak(c_Vector3 *pos, float ang, int keep); // 0x1017d680
    void UpdateIdleLook(float dt);                  // 0x1017d940
    void UpdateBreath(float dt);                    // 0x1017e090
    void UpdateBurn(float dt);                      // 0x1017e3d0
    void HideTick(float dt);                        // 0x1017e7b0
    void Eqp3pv_Add(unsigned int slot, unsigned int plb, char *eqp); // 0x1017e920
    void Eqp3pv_Remove(unsigned int slot);          // 0x1017ea80
    void DeadTick(float dt);                        // 0x1017f090
    void FilterInput(s_GAM_input *in);              // 0x1017f3c0
    int LADDER_DoTick(float dt, int a);             // 0x1017fcc0
    int Func_10180a70(float *out);                  // 0x10180a70
    void UpdateSpheres_80b90();                           // 0x10180b90
    void Func_10180f30(float dt);                   // 0x10180f30
    void SayAll();                                  // 0x10181170
    void SetRadioEar(int off);                      // 0x101812a0
    int *Get_85c();                                 // 0x101874f0
    s_sphere *GetSphere(unsigned int set, unsigned int i); // 0x10187780
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    void Func_10187d70(float dt);                   // 0x10187d70
    void SetHp(float hp, int by, int a, float t, int b); // 0x10188e70
    int StartBarAnim(c_BES_BarAnim *a, int idx, c_Vector3 *pos); // 0x101894d0
    c_Vector3 GetOff(int a, float b, float c, float d, int e); // 0x1018c4a0
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930
    void PoseSpheres();                             // 0x1018d290
    c_weap *EnsureWeapon();                         // 0x1018d510
    int GetAnimId(int id);                          // 0x1018de00
    void UpdateBlocked(float dt);                   // 0x1018df60
    void UpdateWeaponSwitch(float dt);              // 0x1018e2e0
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    void ChangeNetWeap(unsigned int id);            // 0x1018e570
    void ShowRecoil(int on);                        // 0x101b63c0
    void RecoilTick(float dt);                      // 0x101b6500

    __forceinline c_weap *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    __forceinline void RemoveWeapon(c_weap *w)
    {
        if (w) {
            for (unsigned int i = 0; i < 20; i++) {
                if (m_3f8[i] == w) {
                    if (m_448 == w) {
                        w->Func_101ca7f0();
                        w->Func_101c6c60();
                        m_448 = 0;
                        m_44c = 0;
                    }
                    if (m_3f8[i]) {
                        m_3f8[i]->Release();
                        m_3f8[i] = 0;
                    }
                    m_3a8[i] = 0;
                    break;
                }
            }
        }
    }
    __forceinline int BodyMode()
    {
        if (m_328 == 2.0f)
            return 2;
        if (m_328 >= 1.0f)
            return 1;
        return 0;
    }
    __forceinline void StopSneak()
    {
        if (m_308) {
            c_Vector3 v;
            COM_SNEAK_GetLookVector(m_308, &v);
            m_f4 += -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
            COM_SNEAK_Release(m_308);
            m_308 = 0;
        }
    }
    __forceinline float AnimLen(int id)
    {
        s_GAM_animW *w = g_10804014[m_628][GetAnimId(id)];
        if (!w)
            return 0.1f;
        s_GAM_animS *s = *w->m_4;
        return (float)(s->m_c - 1) / s->m_8 / w->m_0;
    }
    __forceinline int BodyFits(unsigned int set)
    {
        COL_OBJ_SetPos(m_498, &m_d0);
        COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(set));
        return COL_OBJ_NoCollideStatic(m_498, 1);
    }
    __forceinline void ReleaseSphDO()
    {
        if (m_304) {
            COM_COL_SphDO_Remove(m_304);
            if (m_304->m_38)
                HeapFree(g_1077774c, 0, m_304->m_38);
            if (m_304) {
                HeapFree(g_1077774c, 0, m_304);
                m_304 = 0;
            }
        }
    }
    __forceinline void EnterLadder(c_BES_Ladder *l, int top)
    {
        m_b08 = l;
        m_b0c = 1;
        if (top)
            m_b18 = l->m_bc - 5.0f;
        else
            m_b18 = 0;
        m_b1c = m_b18;
        m_b10 = 0;
        m_b24 = 0;
        m_b20 = m_f4;
        m_c8 |= 0x400;
        ReleaseSphDO();
    }
    __forceinline void ReadSeatInput(s_GAM_input *in, float dt, int a)
    {
        switch (m_4) {
        case 1:
            if (a) {
                GAM_GetInput(in, dt);
                if (GAM_PL_InputIsIdle(in))
                    g_107c0fb0 += dt;
                else
                    g_107c0fb0 = 0;
                FilterInput(in);
                return;
            }
            break;
        case 3:
            COM_PROF2_Begin(4);
            m_678->FillSeatCmd(in, dt);
            COM_PROF2_End(4);
            return;
        }
        memset(in, 0, sizeof(*in));
    }

    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    unsigned int m_14;
    s_GAM_veh85 *m_18;
    s_COM_Car_Entry *m_1c;
    int _20[0x3];
    float m_2c;
    float m_30;
    c_Vector3 m_34;
    c_Vector3 m_40;
    c_Vector3 m_4c;
    int _58[0x2];
    int m_60;
    int _64[0x19];
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    c_Vector3 m_e8;
    float m_f4;
    float m_f8;
    float m_fc;
    float m_100;
    float m_104;
    int _108[1];
    s_GAM_net10c *m_10c;
    int _110[0x70];
    s_GAM_PL_stats *m_2d0;
    c_Vector3 m_2d4;
    float m_2e0;
    int _2e4[0x8];
    s_COM_COL_sphdo *m_304;
    void *m_308;
    int m_30c;
    unsigned int m_310;
    float m_314;
    float m_318;
    char m_31c;
    char _31d[3];
    float m_320;
    float m_324;
    float m_328;
    int m_32c;
    float m_330;
    int _334[1];
    unsigned int m_338;
    float m_33c;
    float m_340;
    float m_344;
    float m_348;
    int _34c[0x7];
    float m_368;
    int _36c[0x3];
    c_ISKE *m_378;
    int _37c[0xb];
    int m_3a8[0x14];
    c_weap *m_3f8[0x14];
    c_weap *m_448;
    unsigned int m_44c;
    int _450[0x12];
    s_COL_obj *m_498;
    s_COL_past_info *m_49c;
    c_Vector3 m_4a0;
    c_Vector3 m_4ac;
    int m_4b8;
    unsigned int m_4bc;
    int _4c0[0x10];
    int m_500;
    int m_504;
    int m_508;
    int m_50c;
    int m_510;
    int m_514;
    float m_518;
    float m_51c;
    float m_520;
    int _524[0x41];
    int m_628;
    int m_62c;
    int _630[0x4];
    float m_640;
    int _644[0x9];
    float m_668;
    int _66c[0x3];
    c_GAM_ai *m_678;
    int _67c[0x3];
    unsigned int m_688;
    float m_68c;
    int _690[0x2];
    float m_698;
    int _69c[0x3];
    float m_6a8;
    int _6ac[0x7];
    int m_6c8;
    int _6cc[0x2];
    int m_6d4;
    float m_6d8;
    int _6dc[1];
    char m_6e0[0x2];
    char _6e2[2];
    int m_6e4;
    float m_6e8;
    int _6ec[0x29];
    int m_790;
    int _794[0x2c];
    float m_844;
    float m_848;
    float m_84c;
    float m_850;
    float m_854;
    float m_858;
    float m_85c;
    int _860[1];
    float m_864;
    float m_868;
    int _86c[1];
    unsigned int m_870;
    int _874[0x3e];
    c_Vector3 m_96c;
    int _978[0x10];
    float m_9b8;
    float m_9bc;
    int _9c0[0x2];
    s_GAM_tim m_9c8[0x2];
    int _9d8[0x10];
    int m_a18;
    int _a1c[0x15];
    float m_a70;
    int _a74[1];
    float m_a78;
    int _a7c[1];
    float m_a80;
    int _a84[1];
    int m_a88;
    int _a8c[0xb];
    float m_ab8;
    int _abc[1];
    int m_ac0;
    float m_ac4;
    int m_ac8;
    int m_acc;
    int _ad0[0x9];
    float m_af4;
    unsigned int m_af8;
    int _afc[1];
    int m_b00;
    int _b04[1];
    c_BES_Ladder *m_b08;
    int m_b0c;
    float m_b10;
    int _b14[1];
    float m_b18;
    float m_b1c;
    float m_b20;
    float m_b24;
    int _b28[1];
    float m_b2c;
    float m_b30;
    float m_b34;
    float m_b38;
    int _b3c[0xc];
    float m_b6c;
    float m_b70;
    int _b74[1];
    int m_b78;
    float m_b7c;
    float m_b80;
    float m_b84;
    int _b88[1];
    float m_b8c[0x2];
    c_GAM_fade1c m_b94[0x6];
    float m_c3c;
    float m_c40;
    float m_c44;
    float m_c48;
    int m_c4c;
    int _c50[0x5];
    float m_c64;
    float m_c68;
    char *m_c6c;
    unsigned int m_c70;
    float m_c74;
    int _c78[1];
    int m_c7c;
    int _c80[0xa];
    float m_ca8;
    float m_cac;
    int _cb0[0x2];
    float m_cb8;
    float m_cbc[0x40];
};

// a - b as an angle between -PI and PI
__forceinline float GAM_AngDiff(float a, float b)
{
    float n = COM_hlp_SetZero2Pi(a);
    float d = n - COM_hlp_SetZero2Pi(b);
    if (d <= -G_PI)
        d += G_2PI;
    if (d > G_PI)
        d -= G_2PI;
    return d;
}
// v follows a: the difference is kept under lim
__forceinline float GAM_Follow(float a, float *v, float lim)
{
    float d = GAM_AngDiff(a, *v);
    if (d > lim) {
        *v = a - lim;
        return lim;
    }
    if (d < -lim) {
        *v = a + lim;
        return -lim;
    }
    return d;
}
__forceinline void GAM_UnwrapTo(float *v, const float &a)
{
    if ((float)fabs(a - *v) > G_PI) {
        if (*v < a) {
            while ((float)fabs(a - *v) > G_PI) {
                *v += G_2PI;
                if (!(*v < a))
                    break;
            }
        } else if (*v > a) {
            while ((float)fabs(a - *v) > G_PI) {
                *v -= G_2PI;
                if (!(*v > a))
                    break;
            }
        }
    }
}
__forceinline float GAM_LerpAng(float a, float b, float ka, float kb)
{
    float x = (float)fmod(a, 6.2831854820251465);
    if (x < 0.0f)
        x += G_2PI;
    float y = (float)fmod(b, 6.2831854820251465);
    if (y < 0.0f)
        y += G_2PI;
    if ((float)fabs(x - y) > G_PI) {
        if (x < y)
            x += G_2PI;
        else
            y += G_2PI;
    }
    float r = x * ka + y * kb;
    if (r > G_PI)
        r -= G_2PI;
    return r;
}
__forceinline c_Vector3 GAM_TransformDir(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f;
    r.x = (m[0] * v.x + m[8] * v.z + m[4] * v.y) * w;
    r.y = (m[1] * v.x + m[9] * v.z + m[5] * v.y) * w;
    r.z = (m[2] * v.x + m[10] * v.z + m[6] * v.y) * w;
    return r;
}
// direction v from the space of the node to the world
__forceinline void GAM_NodeDir(c_GAM_wnode *n, c_Vector3 *v)
{
    s_GAM_matrix t;
    c_Vector3 p = n->GetPos();
    c_Vector3 a = *v;
    n->GetWorld(&t);
    c_Vector3 r = ED_TransformPoint(&a, &n->m_c);
    v->x = r.x - p.x;
    v->y = r.y - p.y;
    v->z = r.z - p.z;
}
// animations that are not kept while the next network state comes in
__forceinline int GAM_IsPassAnim(unsigned int a)
{
    switch (a) {
    case 0: case 1: case 50:
    case 130: case 131: case 132: case 133:
    case 160: case 161: case 162: case 163:
    case 200: case 201: case 203:
    case 250:
    case 330: case 331: case 332: case 333:
    case 360: case 361: case 362: case 363:
    case 400: case 450:
        return 1;
    }
    return 0;
}

// STUB: GAME 0x10181510 complete, registers, stack slots and block order differ; emutest OK with rules pt.py - pt4.py
void c_GAM_player::Tick(float dt, int a, int b, int c)
{
    s_GAM_input in;
    c_Vector3 move;                                 // step wanted; also other vectors
    c_Vector3 prevPos;
    s_sphere sph;
    c_cface *face;
    int jumped, jumped2, haveInput;
    unsigned int i, k;
    int id, top, pose, idx;
    float len, t, u, oldZ, yaw, d, speed, vmax, step, turn;
    char buf[4];

    jumped2 = 0;
    jumped = 0;
    if (!b && (m_c8 & 0x2000))
        return;
    if (m_cc & 2)
        return;

    prevPos = m_d0;
    PROC(0x2508f50);
    face = 0;
    ISKE_DoTick(m_378, dt, this == g_1080d458 && g_10778120.Get04() == 3);
    PROC(0x2508f51);
    haveInput = 0;
    m_ab8 -= dt;
    m_ac4 -= dt;
    m_b38 -= dt;
    m_b34 -= dt;
    m_b80 -= dt;
    m_c74 -= dt;
    if (m_dc.LenSq() < 0.05f * 0.05f)
        m_ca8 += dt;
    else
        m_ca8 = 0;
    if (m_368 > 0.0f) {
        m_368 -= dt;
        if (m_368 < 0.0f)
            m_368 = 0;
    }
    if (m_b78 && dt > 0.0f) {
        if (g_10778334 > 0.1f)
            m_b7c += 0.1f;
        else
            m_b7c += g_10778334;
    }
    if (m_864 > 0.0f) {
        m_864 -= dt;
        if (m_864 <= 0.0f && -m_2d0->m_10 < m_2d0->m_8) {
            if (m_2d0->m_8 <= 0.0f)
                m_2d0->m_0->m_a78 = -5.0f;
            m_2d0->Func_10192080(0);
        }
    }
    m_c8 &= ~0x20000;
    if (m_848 > 0.0f) {
        m_848 -= dt;
        if (m_848 > 0.0f) {
            float q = m_848 / m_844;
            m_854 = q * m_84c;
            m_858 = q * m_850;
        } else {
            m_858 = 0;
            m_854 = 0;
        }
    }
    ((c_GAM_shake *)&m_a88)->Tick(dt);
    for (i = 0; i < 6; i++)
        m_b94[i].Tick(dt);
    PROC(0x2508f52);
    DeadTick(dt);
    UpdateIdleLook(dt);
    if (m_c3c > 0.0f) {
        m_c3c -= dt;
        if (m_c3c > 0.0f) {
            float q = m_c3c / m_c40;
            m_c44 = q * m_c48 + (1.0f - q);
        } else {
            m_c3c = 0;
            m_c44 = 1.0f;
        }
    }
    ShoutTick(dt);
    FadesTick(dt);
    PROC(0x2508f53);
    UpdateWeaponSwitch(dt);

    // bleeding to death
    {
        s_GAM_PL_stats *s = m_2d0;
        if (s->m_8 < 0.0f) {
            float lim = -s->m_10;
            if (s->m_8 > lim) {
                c_GAM_player *g = g_1080d458;
                c_GAM_ai *ai = s->m_0->m_678;
                if (ai && g && g->m_8 == ai->m_0->m_8 && g->m_c == ai->m_0->m_c)
                    s->m_8 -= dt;
                else
                    s->m_8 -= s->m_10 * 0.0666666701f * dt;
                if (s->m_8 < lim) {
                    s->m_8 = 0;
                    s->m_0->SetHp(lim, 0, 0, -1.0f, 0);
                }
            }
        }
    }
    m_6e8 -= dt;
    if (m_6e8 <= 0.0f) {
        m_6e4 = rand() % 3 + 1;
        m_6e8 = ((float)rand() * 6.10370189e-05f - 1.0f) * 9.0f + 30.0f;
    }
    if (!m_6e4)
        Shout(2, 500, 0.7f, 0.2f, 0.2f);
    ((c_GAM_waterChk *)&m_85c)->Tick(dt, this);
    RecoilTick(dt);
    HideTick(dt);
    for (i = 0; i < 2; i++) {
        if (m_9c8[i].m_4 > 0.0f) {
            m_9c8[i].m_4 -= dt;
            if (m_9c8[i].m_4 <= 0.0f)
                m_9c8[i].m_0 = 0;
        }
    }
    UpdateBlocked(dt);
    PROC(0x2508f54);
    if (m_cac > 0.0f) {
        float q = m_cac + dt;
        m_cac = q;
        if (q > 0.1f) {
            if (q < 0.7f && (m_338 & 1) && m_cb8 + 0.4f < m_d0.z) {
                m_b2c = 0;
                m_cac = 0;
            }
        }
        if (m_cac > 1.0f)
            m_cac = 0;
    }
    if (m_b2c > 0.0f) {
        m_b2c -= dt * 0.7f;
        if (m_b2c <= 0.0f)
            m_b2c = 0;
    }
    Func_10180f30(dt);
    if (m_c64 > 0.0f) {
        m_c64 -= dt;
        if (m_c64 <= 0.0f)
            Eqp3pv_Add(3, m_c70, m_c6c);
    } else if (m_c68 > 0.0f) {
        m_c68 -= dt;
        if (m_c68 <= 0.0f && m_c6c) {
            Eqp3pv_Remove(3);
            m_c6c = 0;
            m_c68 = 0;
            m_c64 = 0;
        }
    }
    if (g_1020da7c != 2) {
        if (m_b84 > 0.0f) {
            m_b84 -= dt;
            if (m_b84 <= 0.0f) {
                m_b84 = 0;
                m_c8 &= 0xbfbfffff;
                SelectSlot(9, 0, 0);
                GAM_10165da0(m_10c->m_0, m_b8c);
            }
        }
        SetRadioEar(0);
    }
    PROC(0x2508f55);
    for (i = 0; i < 0x40; i++)
        m_cbc[i] -= dt;
    UpdateSpheres_80b90();
    ((s_GAM_1017f7e0 *)&m_acc)->Tick(dt);
    if (m_68c > 0.0f) {
        m_68c -= dt;
        if (m_68c < 0.0f) {
            if (m_678 && m_688 > 0 && m_688 <= 2) {
                SelectWeapon(2);
                GetWeapon();
            }
            m_68c = 0;
            m_688 = 0;
        }
    } else {
        m_688 = 0;
    }
    if (m_af8) {
        m_af4 -= dt;
        if (m_af4 <= 0.0f) {
            RemoveWeapon(m_3f8[m_af8]);
            m_af8 = 0;
        }
    }
    PROC(0x2508f56);
    if (m_868 > 0.0f) {
        m_868 -= dt;
        if (m_868 <= 0.0f) {
            m_328 = (float)m_870;
            if (m_328 < 0.0f || m_328 > 2.0f) {
                COM_message("cur_phase error 1");
                m_328 = 1.0f;
            }
            m_310 = 0;
            m_320 = 0;
            m_324 = 0;
            m_318 = 0;
            m_31c = (char)0xd8;
        }
    }
    m_698 += dt;
    m_6a8 -= dt;
    PROC(0x2508f57);
    if (!b) {
        if (m_640 > 0.0f)
            m_640 -= dt;
        if (m_0 == 1) {
            if (m_678) {
                if (m_2d0->m_8 > 0.0f) {
                    COM_PROF2_Begin(4);
                    m_678->Tick(dt);
                    COM_PROF2_End(4);
                }
            } else if (m_4 == 1 || m_4 == 4) {
                // the player occupies the nearest hiding waypoint
                m_6d8 -= dt;
                if (m_6d8 < 0.0f) {
                    s_sphere s;
                    unsigned long n;
                    float best;
                    int wp;
                    if (m_6d4 != -1) {
                        g_106ae080[m_8].RemOccHD((unsigned short)m_6d4);
                        m_6d4 = -1;
                    }
                    s.m_0 = m_d0;
                    s.m_c = 1.0f;
                    n = 0x40;
                    COM_WP_GetInRange(&s, g_10803f6c, &n);
                    best = FLT_MAX;
                    for (i = 0; i < n; i++) {
                        if (COM_WP_GetFlags(g_10803f6c[i]) & 2) {
                            c_Vector3 v;
                            COM_WP_GetPos(g_10803f6c[i], &v);
                            c_Vector3 q = m_d0;
                            float dx = v.x - q.x, dy = v.y - q.y, dz = v.z - q.z;
                            float dd = dx * dx + dy * dy + dz * dz;
                            if (dd < best) {
                                best = dd;
                                wp = g_10803f6c[i];
                            }
                        }
                    }
                    if (best != FLT_MAX && !g_106ae080[m_8].HasOcc((short)wp)) {
                        m_6d4 = wp;
                        g_106ae080[m_8].AddOccHD((unsigned short)wp);
                    } else {
                        m_6d4 = -1;
                    }
                    m_6d8 = 0.5f;
                }
            }
        }
    }
    PROC(0x2508f58);
    LayerSounds(dt);
    PROC(0x2508f59);
    UpdateCover(dt);
    if (m_0 == 1)
        ((s_GAM_blink *)&m_790)->Update(dt);
    PROC(0x2508f5a);
    if (LADDER_DoTick(dt, a)) {
        DoTick_Anim(dt);
        goto weapons;
    }
    if (m_60) {
        UpdateMove(dt);
        m_4bc &= ~0x20;
        m_320 = 0;
        m_324 = 0;
        goto weapons;
    }
    if (m_678 && m_678->m_e1c == 2 && m_678->m_e2c) {
        DoTick_Anim(dt);
        goto weapons;
    }
    m_338 &= ~4;
    PROC(0x2508f5b);

    // sitting in a vehicle or behind a mounted gun
    {
        c_GAM_mwp *gun;
        s_GAM_veh85 *veh;
        s_GAM_vehObj *obj;
        s_COM_Car_Entry *seat;

        switch (m_14) {
        case 4:
            gun = (c_GAM_mwp *)m_18;
            break;
        case 1:
        case 2:
        case 3:
            veh = m_18;
            obj = veh->m_0;
            SeeTick(dt);
            if (!((c_GAM_poseQ *)&m_14)->Tick(dt, this))
                goto body;
            seat = m_1c;
            if (seat->m_10 == 1)
                m_c8 |= 0x400;
            if (m_14 == 1) {
                c_Vector3 up;
                up.x = 0;
                up.y = 0;
                up.z = 1.0f;
                GAM_NodeDir(obj->m_4, &up);
                if (up.z < 0.35f) {
                    CarFlipped();
                    goto weapons;
                }
            }
            {
                s_GAM_matrix m;
                c_Vector3 v = seat->m_30;
                c_GAM_wnode *n = obj->m_4;
                n->GetWorld(&m);
                m_d0 = ED_TransformPoint(&v, &n->m_c);
            }
            if (m_14 != 2) {
                m_fc = m_104 = m_100 = obj->m_4->m_5c->m_14;
                m_f8 = m_f4 = obj->m_4->m_5c->m_c;
            } else {
                m_fc = 0;
                m_104 = 0;
                m_100 = 0;
                m_f8 = 0;
                m_f4 = 0;
            }
            gun = seat->m_a0;
            break;
        default:
            PROC(0x2508f5c);
            goto body;
        }

        if (m_14 == 4 || gun) {
            m_c8 |= 0x400;
            ReadSeatInput(&in, dt, a);
            haveInput = 1;
            if (in.m_54) {
                m_324 += dt * 5.0f;
                if (m_324 > 1.0f)
                    m_324 = 1.0f;
            } else {
                m_324 -= dt * 5.0f;
                if (m_324 < 0.0f)
                    m_324 = 0;
            }
            gun->Turn((in.m_4 - in.m_8) * 0.01f, (in.m_c - in.m_10) * 0.01f);
            gun->GetBarrel(this, &m_34, &m_40, &m_4c, 1);
            if (in.m_74)
                gun->Fire();
            if (!in.m_64)
                goto weapons;
            if (m_c8 & 0x10)
                goto weapons;
            m_c8 &= ~0x400;
            switch (m_14) {
            case 1:
                if (m_4 == 1)
                    g_10778120.SetMode(3);
                LeaveSeat();
                break;
            case 2:
                LeaveSeatTo(0);
                break;
            case 3:
                LeaveHeli(0, 0);
                break;
            case 4:
                buf[0] = 0x7a;
                *(unsigned short *)(buf + 1) = m_18->m_c8;
                GAM_CliSend(m_10c->m_0, buf, 3, 1, 0);
                m_14 = 0;
                m_328 = 0;
                SphDO_Add();
                ((c_GAM_mwp *)m_18)->Clear();
                break;
            }
            in.m_64 = 0;
            goto body;
        }

        {
            s_GAM_matrix m;
            c_Vector3 v = seat->m_3c;
            c_GAM_wnode *n = obj->m_4;
            n->GetWorld(&m);
            m_34 = ED_TransformPoint(&v, &n->m_c);
        }
        ReadSeatInput(&in, dt, a);
        haveInput = 1;
        m_30 = m_30 - (in.m_4 - in.m_8) * 0.01f;
        if (in.m_14)
            m_2c = 0;
        else
            m_2c = m_2c - (in.m_c - in.m_10) * 0.01f;
        m_30 = m_30 < seat->m_54 ? m_30 : seat->m_54;
        m_30 = seat->m_50 < m_30 ? m_30 : seat->m_50;
        m_2c = seat->m_4c > m_2c ? m_2c : seat->m_4c;
        m_2c = seat->m_48 < m_2c ? m_2c : seat->m_48;
        {
            float m[16];
            float az = m_30;
            float cx = (float)cos(m_2c);
            m_40.x = 0;
            m_40.y = 1.0f;
            m_40.z = 0;
            m_4c.x = 0;
            m_4c.y = 0;
            m_4c.z = 1.0f;
            float cy = (float)cos(0.0);
            float cz = (float)cos(az);
            float sx = (float)sin(m_2c);
            float sy = (float)sin(0.0);
            float sz = (float)sin(az);
            m[0] = cz * cy;
            m[1] = -(sz * cy);
            m[2] = sy;
            m[4] = sy * sx * cz + sz * cx;
            m[5] = cz * cx - sx * (sz * sy);
            m[6] = -(sx * cy);
            m[8] = sz * sx - sy * cz * cx;
            m[9] = cx * (sz * sy) + sx * cz;
            m[10] = cy * cx;
            m_40 = GAM_TransformDir(m_40, m);
            m_4c = GAM_TransformDir(m_4c, m);
        }
        GAM_NodeDir(obj->m_4, &m_40);
        GAM_NodeDir(obj->m_4, &m_4c);
        if (seat->m_10 == 1) {
            // driving
            s_GAM_drvCmd drv;
            if (m_4 == 1) {
                memset(&drv, 0, sizeof(drv));
                if (in.m_20)
                    drv.m_4 = 1.0f;
                if (in.m_24)
                    drv.m_8 = 1.0f;
                if (in.m_18)
                    drv.m_c = 1.0f;
                if (in.m_1c)
                    drv.m_14 = 1.0f;
            } else {
                if (!m_678)
                    goto driven;
                if (!m_678->GetDrive(&drv)) {
                    memset(&drv, 0, sizeof(drv));
                    drv.m_10 = 1.0f;
                }
            }
            if (m_14 == 1)
                veh->m_1a4 = drv;
            else if (m_14 == 2)
                veh->m_2c = drv;
            if (in.m_28) {
                if (g_10778120.Get04() == 3)
                    g_10778120.SetMode(2);
                else
                    g_10778120.SetMode(3);
            }
        }
driven:
        if (in.m_64) {
            USE_Do(1);
            if (!(m_c8 & 0x10)) {
                m_c8 &= ~0x400;
                switch (m_14) {
                case 1:
                    {
                        c_Vector3 v;
                        if (m_4 == 1)
                            g_10778120.SetMode(3);
                        v = m_18->m_0->m_4->ToWorld(m_1c->m_1c);
                        m_14 = 0;
                        m_d0 = v;
                        m_dc.Zero();
                        m_dc.z = -1.0f;
                        m_498->m_c = v;
                        m_310 = 0;
                        m_328 = 0;
                        SphDO_Add();
                        m_1c->m_0 = 0;
                    }
                    break;
                case 2:
                    LeaveSeatTo(0);
                    break;
                case 3:
                    LeaveHeli(0, 0);
                    break;
                case 4:
                    buf[0] = 0x7a;
                    *(unsigned short *)(buf + 1) = m_18->m_c8;
                    GAM_CliSend(m_10c->m_0, buf, 3, 1, 0);
                    Reset_1017d660();
                    break;
                }
                in.m_64 = 0;
                goto body;
            }
        }
        m_51c = 1.0f;
        m_520 = 1.0f;
        m_518 = 1.0f;
        m_500 = 1;
        m_50c = 0x383;
        m_510 = 0;
        m_504 = 0;
        m_514 = 0;
        m_508 = 0;
        m_628 = 0;
        m_62c = 0;
        if (in.m_54)
            m_4bc = 0x20;
        else
            m_4bc = 0;
        if (seat->m_68)
            goto hands;
        goto weapons;
    }

body:
    UpdateBreath(dt);
    UpdateBurn(dt);
    m_a70 -= dt;
    switch (m_4) {
    case 1:
    case 3:
        PROC(0x2508f5d);
        if (!m_0)
            goto tail;
        // the input
        if (m_0 == 1 && !b && m_2d0->m_8 > 0.0f) {
            if (!haveInput) {
                switch (m_4) {
                case 1:
                    if (a) {
                        GAM_GetInput(&in, dt);
                        if (GAM_PL_InputIsIdle(&in))
                            g_107c0fb0 += dt;
                        else
                            g_107c0fb0 = 0;
                        FilterInput(&in);
                        if (m_308 && m_320 < 1.0f) {
                            c_weap *w = GetWeapon();
                            if (w && w->m_0 && ((c_GAM_wpnT *)w->m_0)->Check()) {
                                in.m_78 = 0;
                                in.m_74 = 0;
                            }
                        }
                    } else {
                        memset(&in, 0, sizeof(in));
                    }
                    break;
                case 3:
                    COM_PROF2_Begin(4);
                    m_678->FillCmd(&in, dt);
                    FilterInput(&in);
                    COM_PROF2_End(4);
                    if ((m_c8 & 1) && m_678 && m_678->m_e64 == 1 && m_85c < 0.7f)
                        in.m_34 = 1;
                    break;
                }
            }
        } else {
            memset(&in, 0, sizeof(in));
            if (b && c == 1)
                in.m_34 = 1;
        }
        PROC(0x2508f5e);
        if (m_c8 & 3) {
            in.m_54 = 0;
            in.m_68 = 0;
            in.m_84 = 0;
            in.m_88 = 0;
            in.m_80 = 0;
            in.m_7c = 0;
            in.m_78 = 0;
            in.m_74 = 0;
            memset(in.m_a8, 0, sizeof(in.m_a8));
            in.m_d4 = 0;
            in.m_8c = 0;
            in.m_90 = 0;
            in.m_28 = 0;
        }
        if (in.m_a4)
            m_c4c = m_c4c == 0;
        if ((((m_c4c && !in.m_a0) || (!m_c4c && in.m_a0)) && !(m_c8 & 0x80000000) || m_b30 > 0.0f) && !g_10777d30) {
            m_c8 |= 0x20000;
            in.m_0 = 0.1f;
            in.m_84 = 0;
            in.m_80 = 0;
            in.m_7c = 0;
            in.m_78 = 0;
            in.m_74 = 0;
            in.m_88 = 0;
            in.m_5c = 0;
            m_320 = 0;
            if (m_b30 == 0.0f)
                m_b30 = 0.4f;
            else
                m_b30 -= dt;
        } else {
            m_b30 = 0;
        }
        PROC(0x2508f5f);
        if (in.m_54)
            Shout(0, 600, 0.4f, 0.2f, 0.2f);
        if (this == g_1080d458 && m_320 == 1.0f && m_448 && m_448->m_0->m_74 == 6) {
            // the map is in the hands
            g_1071d7e8.Toggle(1);
            if (g_106adef0.CanLeave(this)) {
                g_1071d7e8.Drag(in.m_8 - in.m_4, in.m_10 - in.m_c);
                in.m_4 = 0;
                in.m_8 = 0;
                in.m_c = 0;
                in.m_10 = 0;
                if (in.m_78 && g_1071d7e8.Project(&move.x, &move.y)) {
                    if (g_1020da7c == 2) {
                        g_106b4570.Say(&move);
                        in.m_a8[9] = 1;
                    } else {
                        m_b80 = 120.0f;
                        SayAll();
                        m_b8c[0] = move.x;
                        m_b8c[1] = move.y;
                    }
                }
            }
        }
        PROC(0x2508f60);
        if (!(-m_2d0->m_10 < m_2d0->m_8))
            Shout(1, 2000, 2.0f, 0.2f, 0.2f);
        else if (m_2d0->m_8 <= 0.0f)
            Shout(4, 900, 2.0f, 0.2f, 0.2f);

        sph.m_0.x = m_d0.x + m_2d4.x;
        sph.m_0.y = m_d0.y + m_2d4.y;
        sph.m_0.z = m_d0.z + m_2d4.z;
        sph.m_0.z -= 0.05f;
        sph.m_c = m_2e0 - 0.02f;
        if (m_dc.z < -70.0f) {
            // fell out of the level
            switch (m_4) {
            case 3:
                {
                    s_sphere s;
                    COM_message("player %s [%d/%d/%d] falling down at %2.1f , %2.1f , %2.1f", m_10c->m_28, m_8, m_c, m_10, m_d0.x, m_d0.y, m_d0.z);
                    LG(1, "player %s [%d/%d/%d] falling down at %2.1f , %2.1f , %2.1f", m_10c->m_28, m_8, m_c, m_10, m_d0.x, m_d0.y, m_d0.z);
                    m_dc.Zero();
                    s.m_0 = m_d0;
                    s.m_c = 25.0f;
                    if (COM_WP_GetNearest(&s, &m_d0, 1)) {
                        m_d0.z += 0.2f;
                        m_328 = 1.0f;
                        m_30c = 0;
                        m_310 = 0;
                        m_314 = 0;
                        m_318 = 0;
                        m_31c = 0;
                        m_320 = 0;
                        m_324 = 0;
                        if (m_328 < 0.0f || m_328 > 2.0f) {
                            COM_message("cur_phase error 3");
                            m_328 = 1.0f;
                        }
                        COM_message("Player %s [%d/%d/%d] placed back to %2.1f %2.1f %2.1f", m_10c->m_28, m_8, m_c, m_10, m_d0.x, m_d0.y, m_d0.z);
                    } else {
                        m_c8 |= 0x10000000;
                    }
                }
                break;
            case 1:
                GAM_10163170(m_10c->m_0, m_2d0->m_10 * 3.0f);
                break;
            }
        }
        PROC(0x2508f61);
        {
            float tilt = 0.4f;
            if (!m_678)
                tilt = 0.64f;
            k = COM_COL_GetSphereCollisionsMinZNormal(&sph, tilt, &face);
        }
        if (k == 1 || (m_c8 & 0x10000000))
            m_338 = (m_338 & ~8) | 1;
        else if (k == 2)
            m_338 = (m_338 & ~1) | 8;
        else
            m_338 = m_338 & ~9;
        if (m_338 & 1)
            m_a80 = 0;
        else
            m_a80 += dt;
        m_338 &= ~2;
        move.Zero();
        m_4bc = 0;
        oldZ = m_dc.z;
        if ((m_338 & 1) && !b) {
            if (m_dc.z > 1.5f && m_dc.z < 6.01027012f)
                m_dc.z = 1.5f;
        } else {
            if (m_328 < 2.0f)
                m_dc.z -= dt * 25.0f;
            else
                m_dc.z -= dt * 1.10000002f;
        }
        if (m_85c > 0.300000012f) {
            // slower in water
            float q = 5.0f - ((m_85c < 1.29999995f ? m_85c : 1.29999995f) - 0.300000012f) * 4.0f;
            float l = (float)sqrt(m_dc.LenSq());
            if (l > q)
                m_dc.Scale(q / l);
        }
        PROC(0x2508f62);

        // leaning
        if (in.m_44) {
            if (this == g_1080d458) {
                c_Vector3 o = GetOff(BodyMode(), m_320, -1.0f, m_fc, 0);
                s_sphere s;
                s.m_0.x = o.x + m_d0.x;
                s.m_0.y = o.y + m_d0.y;
                s.m_0.z = o.z + m_d0.z;
                s.m_c = 0.209999993f;
                if (COM_COL_SphereCollide(&s))
                    goto leanBack;
            }
            m_4bc |= 0x80;
            m_318 -= dt * 5.0f;
            if (m_318 < -1.0f)
                m_318 = -1.0f;
            m_31c = 1;
        } else if (in.m_48) {
            if (this == g_1080d458) {
                c_Vector3 o = GetOff(BodyMode(), m_320, 1.0f, m_fc, 0);
                s_sphere s;
                s.m_0.x = o.x + m_d0.x;
                s.m_0.y = o.y + m_d0.y;
                s.m_0.z = o.z + m_d0.z;
                s.m_c = 0.209999993f;
                if (COM_COL_SphereCollide(&s))
                    goto leanBack;
            }
            m_4bc |= 0x100;
            m_318 += dt * 5.0f;
            if (m_318 > 1.0f)
                m_318 = 1.0f;
            m_31c = 1;
        } else {
leanBack:
            if (m_318 != 0.0f) {
                m_31c = 0;
                if (m_318 < 0.0f) {
                    m_318 += dt * 5.0f;
                    if (m_318 > 0.0f)
                        m_318 = 0;
                } else {
                    m_318 -= dt * 5.0f;
                    if (m_318 < 0.0f)
                        m_318 = 0;
                }
            }
        }

        // pose wanted: 0 standing, 1 crouching, 2 lying
        if (in.m_40)
            m_30c = m_30c == 2 ? 0 : 2;
        else if (in.m_38)
            m_30c = m_30c != 1;
        if (in.m_3c) {
            pose = 2;
            m_30c = 0;
        } else if (in.m_34) {
            pose = 1;
            m_30c = 0;
        } else {
            pose = m_30c;
        }
        PROC(0x2508f63);
        if (pose == 2 && m_328 <= 1.0f && !(m_338 & 1)) {
            if (m_328 == 1.0f)
                pose = 1;
            else
                pose = 0;
        }
        if (!(m_c8 & 0x4000)) {
            switch (pose) {
            case 2:
                if (m_328 != 2.0f && !m_310) {
                    StartSneak(0, 0, 0);
                    if (m_308) {
                        if (m_328 == 0.0f)
                            m_310 = 3;
                        else
                            m_310 = 5;
                    }
                }
                break;
            case 1:
                if (m_328 != 1.0f) {
                    switch (m_310) {
                    case 0:
                        if (BodyFits(1)) {
                            StopSneak();
                            if (m_328 == 2.0f)
                                m_310 = 6;
                            else
                                m_310 = 1;
                        }
                        break;
                    case 2:
                        if (BodyFits(1)) {
                            StopSneak();
                            m_310 = 1;
                            t = m_314 / AnimLen(1);
                            if (t > 1.0f)
                                m_314 = 0;
                            else {
                                len = AnimLen(0);
                                m_314 = (float)(pow(1.0 - pow(t, 0.4000000059604645), 2.4999999627470975) * len);
                            }
                            if (m_314 < 0.0f || m_314 > 50.0f)
                                COM_message("2 cur_phase_change_time: %2.2f\nmult: %2.2f", m_314, t);
                        }
                        break;
                    }
                }
                break;
            case 0:
                if (m_328 != 0.0f) {
                    switch (m_310) {
                    case 0:
                        if (BodyFits(0)) {
                            StopSneak();
                            if (m_328 == 1.0f)
                                m_310 = 2;
                            else
                                m_310 = 4;
                        }
                        break;
                    case 1:
                        if (BodyFits(0)) {
                            StopSneak();
                            m_310 = 2;
                            t = m_314 / AnimLen(0);
                            if (t > 1.0f)
                                m_314 = 0;
                            else {
                                len = AnimLen(1);
                                m_314 = (float)(pow(1.0 - pow(t, 0.4000000059604645), 2.4999999627470975) * len);
                            }
                            if (m_314 < 0.0f || m_314 > 50.0f)
                                COM_message("1 cur_phase_change_time: %2.2f\nmult: %2.2f", m_314, t);
                        }
                        break;
                    }
                }
                break;
            }
        }
        PROC(0x2508f64);
        if (m_310 >= 3 && m_310 <= 6)
            in.m_54 = 0;
        {
            float dx = m_d0.x - m_96c.x, dy = m_d0.y - m_96c.y;
            if (dx * dx + dy * dy > 0.25f) {
                m_96c = m_d0;
                if (m_328 > 0.0f && m_328 < 2.0f) {
                    s_sphere s;
                    s.m_0 = m_d0;
                    s.m_0.z += 0.980000019f;
                    s.m_c = 0.319999993f;
                    if (COM_COL_SphereCollide(&s))
                        m_c8 |= 8;
                    else
                        m_c8 &= ~8;
                } else {
                    m_c8 &= ~8;
                }
            }
        }
        if (m_310) {
            // the pose is changing
            if (!in.m_18 && !in.m_1c && !in.m_20 && !in.m_24)
                m_314 += dt;
            else if (m_678)
                m_314 = 1000.0f;
            else
                m_314 += dt * 4.0f;
            len = AnimLen(m_310 - 1);
            if (len < m_314)
                t = 1.0f;
            else
                t = m_314 / len;
            switch (m_310) {
            case 1:
                m_328 = t;
                break;
            case 2:
                m_328 = 1.0f - t;
                break;
            case 3:
                m_328 = t + t;
                break;
            case 4:
                m_328 = 2.0f - (t + t);
                break;
            case 5:
                m_328 = t + 1.0f;
                break;
            case 6:
                m_328 = 2.0f - t;
                break;
            }
            if (m_328 < 0.0f || m_328 > 2.0f) {
                COM_message("cur_phase error 2, %d  %2.2f  %2.2f", m_310, m_314, len);
                m_328 = 1.0f;
                t = 1.0f;
            }
            PoseSpheres();
            if (t == 1.0f) {
                m_314 = 0;
                m_310 = 0;
            }
        }

        // jumping
        if (in.m_30) {
            if (m_338 & 1) {
                m_dc.z = 9.76540184f;
                jumped = 1;
            }
        } else if (in.m_28 || in.m_2c) {
            if ((m_4 == 1 || in.m_2c) && !(m_328 > 1.0f)) {
                // over an obstacle
                s_sphere s;
                c_Vector3 dir;
                float tol;
                c_BES_BarAnim *an;
                s.m_0 = m_d0;
                s.m_c = 0.5f;
                idx = 0;
                if (m_4 == 3) {
                    dir.x = m_678->m_24.x - m_d0.x;
                    dir.y = m_678->m_24.y - m_d0.y;
                    dir.z = m_678->m_24.z - m_d0.z;
                    tol = 0;
                } else {
                    GetDir(&dir, 0, 0);
                    tol = 0.4f;
                }
                dir.z = 0;
                {
                    float l = (float)sqrt(dir.y * dir.y + dir.x * dir.x);
                    if (l > 0.0f) {
                        l = 1.0f / l;
                        dir.z = 0;
                        dir.x *= l;
                        dir.y *= l;
                    }
                }
                an = COM_BARANIM_Get(&s, &idx, &move, &dir, tol);
                if (an) {
                    if ((m_678 && !m_678->m_328) || !g_10802a20[an->m_4[idx]].m_0->m_c) {
                        if (StartBarAnim(an, idx, &move))
                            goto jumpDone;
                    }
                }
            }
            if (!in.m_2c || (m_4 != 1 && !in.m_2c)) {
                if (m_328 < 1.0f && ((m_338 & 1) || m_ca8 > 0.2f || m_dc.LenSq() < 9.99999975e-06f)) {
                    if (Func_10180a70(&m_dc.z)) {
                        StepSound(7);
                        m_368 = 0.800000012f;
                        jumped2 = 1;
                    }
                }
            }
        }
jumpDone:
        PROC(0x2508f65);

        // looking around
        if (in.m_14)
            m_f4 = 0;
        else
            m_f4 += (in.m_0 * in.m_c * -0.00999999978f + in.m_0 * in.m_10 * 0.00999999978f) * m_c44 * m_c44;
        yaw = (in.m_0 * in.m_4 * -0.00999999978f + in.m_0 * in.m_8 * 0.00999999978f) * m_c44 * m_c44;
        if (m_678)
            m_678->Recoil(dt, yaw);
        m_f8 += GAM_Follow(m_f4, &m_f8, 0.942477882f) * dt * 10.0f;
        if (!m_60 && m_328 <= 1.0f) {
            m_fc += yaw;
            d = GAM_Follow(m_fc, &m_104, 0.628318548f);
            if (m_dc.x * m_dc.x + m_dc.y * m_dc.y > 0.01)
                m_104 += d * dt * 4.0f;
            d = GAM_Follow(m_fc, &m_100, 0.628318548f);
            GAM_UnwrapTo(&m_100, m_fc);
            GAM_UnwrapTo(&m_104, m_fc);
            m_100 += d * dt * 10.0f;
        }
        PROC(0x2508f66);
        {
            float lo, hi, v = m_f4;
            if (!(m_328 > 1.0f)) {
                lo = -1.54999995f;
                hi = 1.54999995f;
            } else {
                float q = 2.0f - m_328;
                float aim = m_320;
                float w = 1.0f - q;
                float hip = 1.0f - m_320;
                lo = (hip * -0.25f + aim * -0.449999988f) * w - q * 1.54999995f;
                hi = (hip * 0.150000006f + aim * 0.600000024f) * w + q * 1.54999995f;
            }
            if (v > hi)
                v = hi;
            else if (v < lo)
                v = lo;
            m_f4 = v;
        }

        // the step wanted
        {
            float q;
            if (m_338 & 8)
                q = 0.00999999978f;
            else if (!(m_338 & 1) && m_328 != 2.0f)
                q = 0.1f;
            else
                q = m_668;
            move.x *= q;
            move.y *= q;
            if (m_328 <= 1.0f) {
                if (in.m_50)
                    m_6e0[0] = !m_6e0[0];
                if (in.m_4c)
                    m_6e0[1] = !m_6e0[0];
                else
                    m_6e0[1] = m_6e0[0];
            } else {
                m_6e0[1] = 0;
            }
            q = m_6e0[1] ? 7.0f : 25.0f;
            if (m_338 & 8)
                q *= 0.00999999978f;
            else if (!(m_338 & 1) && m_328 != 2.0f)
                q *= 0.1f;
            if (in.m_18) {
                m_4bc |= 1;
                move.y += q;
                if (m_4 == 1)
                    move.y += 9.99999997e-07f;
            }
            if (in.m_1c) {
                m_4bc |= 2;
                move.y -= q;
            }
            if (in.m_20) {
                m_4bc |= 4;
                move.x -= q * 0.7f;
            }
            if (in.m_24) {
                m_4bc |= 8;
                move.x += q * 0.7f;
            }
        }
        if ((move.x != 0.0f || move.y != 0.0f) && !m_b00)
            m_338 |= 2;
        if (!(m_c8 & 8)) {
            if (in.m_54) {
                m_4bc |= 0x20;
                if (m_448 && !(m_448->m_0->m_7c & 4))
                    m_32c = 1;
            } else if (!m_6e0[1] && in.m_d8 == 0.0f) {
                m_32c = 0;
            } else {
                m_4bc |= 0x10;
                m_32c = 1;
            }
        } else {
            m_4bc |= 0x10;
            m_32c = 1;
        }
        if ((m_4bc & 0xf) && m_ab8 <= 0.0f && !(m_c8 & 0x400000) && !(m_c8 & 9)) {
            m_330 += dt * 8.0f;
            if (m_330 > 1.0f)
                m_330 = 1.0f;
        } else {
            m_330 -= dt * 8.0f;
            if (m_330 < 0.0f)
                m_330 = 0;
        }
        {
            // rotation about z; the original goes through a whole matrix
            float cs = (float)cos(m_fc);
            float sn = (float)sin(m_fc);
            c_Vector3 r;
            r.x = cs * move.x + sn * move.y;
            r.y = cs * move.y + move.x * -sn;
            r.z = move.z;
            move = r;
        }
        m_dc.x += move.x * dt;
        m_dc.y += move.y * dt;
        speed = (float)sqrt(m_dc.y * m_dc.y + m_dc.x * m_dc.x);
        if (m_b00) {
            vmax = 10000.0f;
        } else if (m_32c == 2) {
            vmax = 200.0f;
        } else {
            vmax = 0.5f;
            switch (BodyMode()) {
            case 0:
                switch (m_32c) {
                case 0:
                    vmax = 5.0f;
                    break;
                case 1:
                    vmax = 1.79999995f;
                    break;
                }
                break;
            case 1:
                switch (m_32c) {
                case 0:
                    vmax = 2.5f;
                    break;
                case 1:
                    vmax = 1.10000002f;
                    break;
                }
                break;
            case 2:
                switch (m_32c) {
                case 0:
                    vmax = 0.75f;
                    break;
                case 1:
                    vmax = 0.5f;
                    break;
                }
                break;
            }
            if (m_678 && m_678->m_dcc)
                vmax *= 1.20000005f;
        }
        if (m_448 && m_4 == 1)
            vmax = vmax * m_448->m_0->m_88 * 1234.0f;
        if (in.m_d8 != 0.0f && !(vmax < in.m_d8))
            vmax = in.m_d8;
        switch (m_4bc & 0xf) {
        case 2:
        case 6:
        case 10:
        case 14:
            vmax = vmax * 0.800000012f;
            break;
        default:
            vmax = vmax * 1.0f;
            break;
        }
        m_b6c = vmax;
        vmax = vmax * m_668 * m_c44;
        if (m_cc & 0x10000000)
            vmax = vmax * 0.300000012f;
        if (speed > vmax && m_9b8 <= 0.0f) {
            float q = vmax / speed;
            m_dc.x *= q;
            m_dc.y *= q;
        }
        m_b70 = vmax;
        PROC(0x2508f67);

        if (m_304) {
            if ((float)sqrt(m_304->m_14.LenSq()) > 0.0f) {
                // hit by a car or thrown away
                if (g_1020da7c == 2) {
                    float l = (float)sqrt(m_304->m_14.LenSq());
                    m_dc.x += m_304->m_14.x * 1.20000005f;
                    m_dc.y += m_304->m_14.y * 1.20000005f;
                    m_dc.z += m_304->m_14.z * 1.20000005f;
                    m_9b8 = l * 0.300000012f;
                    if (m_9bc <= 0.0f) {
                        m_f8 = 0;
                        m_f4 = 0;
                        m_9bc = ((c_SC_anim4b8 *)&m_4b8)->Play("g\\characters\\anims\\spec\\dobj_hit_front.stg", 0, 0, 0);
                    }
                    if (m_304->m_20 > 2.0f)
                        SetHp(m_2d0->m_8 - m_304->m_20 * 10.0f, 0, 0, -1.0f, 0);
                    if (m_2d0->m_8 <= 0.0f)
                        m_dc.Zero();
                }
            } else {
                m_9b8 -= dt;
                m_9bc -= dt;
                if (m_9b8 < 0.0f)
                    m_9b8 = 0;
            }
            if (m_c8 & 1) {
                m_dc.Zero();
                m_4bc &= ~0xf;
            }
            if (m_308) {
                // crawling
                PROC(0x2508f68);
                if (!(m_dc.LenSq() <= 0.00100000005f) || yaw != 0.0f || m_a70 != 0.0f) {
                    c_Vector3 p1, p2;
                    float l, best, kk;
                    float ang = yaw + m_fc;
                    int n;
                    c_GAM_vec3f up, add;
                    d = GAM_AngDiff(ang, m_104);
                    if ((float)fabs(d) <= 0.628318548f) {
                        m_fc = ang;
                        yaw = 0;
                    } else if (d < 0.0f) {
                        m_fc = m_104 - 0.628318548f;
                    } else {
                        m_fc = m_104 + 0.628318548f;
                    }
                    move = m_dc;
                    move.z = 0;
                    if (move.x * move.x + move.y * move.y <= 0.00100000005f && m_a70 <= 0.0f) {
                        turn = yaw / dt;
                    } else {
                        turn = GAM_AngDiff(m_fc, m_104) / dt;
                        if (m_a70 > 0.0f && (float)fabs(turn) < 0.01)
                            m_a70 = 0;
                    }
                    if (m_a70 > 0.0f) {
                        if (turn <= -4.0f)
                            turn = -4.0f;
                        else if (turn >= 4.0f)
                            turn = 4.0f;
                    } else {
                        if (turn <= -2.0f)
                            turn = -2.0f;
                        else if (turn >= 2.0f)
                            turn = 2.0f;
                    }
                    COM_SNEAK_GetPos(m_308, &p1);
                    l = (float)sqrt(m_dc.LenSq());
                    if (l > 0.0f)
                        m_dc.Scale(1.0f / l);
                    m_dc.Scale(0.75f);
                    COM_SNEAK_Move(m_308, &m_dc, turn, dt, m_49c);
                    COM_SNEAK_GetPos(m_308, &p2);
                    m_104 = m_100 = COM_SNEAK_GetRz(m_308);
                    m_dc.x = (p2.x - p1.x) / dt;
                    m_dc.y = (p2.y - p1.y) / dt;
                    m_dc.z = (p2.z - p1.z) / dt;
                    m_dc.y = 0;
                    m_dc.x = 0;
                    if (m_dc.z > 0.0f)
                        m_dc.z = 0;
                    SphDo_Update();
                    // the flattest ground under the body
                    best = 0.600000024f;
                    n = -1;
                    for (i = 0; i < m_49c->m_0; i++) {
                        if (best < m_49c->m_4[i]->m_24.z) {
                            n = i;
                            best = m_49c->m_4[i]->m_24.z;
                        }
                    }
                    if (n == -1) {
                        up.x = 0;
                        up.y = 0;
                        up.z = 1.0f;
                    } else {
                        *(c_Vector3 *)&up = m_49c->m_4[n]->m_24;
                    }
                    kk = (float)pow(0.5, dt);
                    l = 1.0f - kk;
                    up.x = up.x * l;
                    up.y = up.y * l;
                    up.z = up.z * l;
                    add.x = kk * m_4a0.x;
                    add.y = kk * m_4a0.y;
                    add.z = kk * m_4a0.z;
                    *(c_GAM_vec3f *)&m_4ac = add.Add(up.x, up.y, up.z);
                    ((c_GAM_vec3f *)&m_4ac)->Normalize();
                    m_4a0 = m_4ac;
                }
            } else {
                float v2;
                PROC(0x2508f69);
                COL_OBJ_SetPos(m_498, &m_d0);
                v2 = m_dc.LenSq();
                if (v2 > 0.00100000005f) {
                    if ((m_338 & 1) && m_dc.z < 4.0f && !(m_338 & 2) && m_9b8 < 1.0f) {
                        // braking
                        float l = (float)sqrt(v2);
                        float n = l - (1.0f - m_9b8) * dt * 10.0f;
                        if (n > 0.0f)
                            m_dc.Scale(n / l);
                        else {
                            m_dc.Zero();
                            goto moved;
                        }
                    }
                    COL_OBJ_SetDir(m_498, &m_dc);
                    SphDo_Update();
                    if (m_328 < 1.0f)
                        COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(0));
                    else if (m_328 > 1.0f)
                        COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(2));
                    else
                        COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(1));
                    COL_OBJ_DoTick(m_498, dt, m_49c, 0, m_304, m_10c->m_28);
                    if (face && m_49c->m_0 < 0x20) {
                        s_COL_past_info *p = m_49c;
                        for (i = 0; i < p->m_0; i++) {
                            if (p->m_4[i] == face)
                                break;
                        }
                        if (i >= p->m_0) {
                            p->m_4[p->m_0] = face;
                            m_49c->m_84[m_49c->m_0] = m_d0;
                            m_49c->m_0++;
                        }
                    }
                    m_dc = COL_OBJ_GetDir(m_498);
                    m_dc.Scale(1.0f / dt);
                } else {
                    m_dc.Zero();
                }
            }
        } else {
            m_dc.Zero();
        }
moved:
        PROC(0x2508f6a);

        // landing
        if (oldZ < -0.5f) {
            float fall = -oldZ;
            if (fall + m_dc.z > 0.5f && m_340 == 0.0f) {
                m_340 = 9.99999975e-05f;
                m_33c = oldZ * -0.0500000007f;
                if (m_33c > 0.300000012f)
                    m_33c = 0.300000012f;
                m_344 = 1.0f / (0.200000003f - oldZ * 0.0399999991f);
                if (!b) {
                    if (oldZ < -1.5f)
                        StepSound(8);
                    if (g_1080d458 == this && oldZ < -13.0f) {
                        GAM_10163170(m_10c->m_0, (fall - 13.0f) * (m_2d0->m_10 * 0.200000003f));
                        if (oldZ < -16.0f)
                            SNDS_PlaySound(0, 0x2aa9, COM_SndCtrl_Create(0, 0xe, 0), 0xe, 0, 0x80002000, 0, 0);
                    }
                }
            }
        }
        PROC(0x2508f6b);
        if (-m_2d0->m_10 < m_2d0->m_8) {
            float q = GetBreathHeal();
            if (q > 0.0f)
                GAM_10163170(m_10c->m_0, q * dt);
        }
        if (m_340 != 0.0f) {
            float q = dt * m_344 + m_340;
            m_340 = q;
            if (q < 0.300000012f) {
                m_348 = (float)sqrt(q * 3.33333325f) * m_33c;
            } else if (q < 1.0f) {
                m_348 = (1.0f - (float)sqrt((q - 0.300000012f) * 1.42857146f)) * m_33c;
            } else {
                m_340 = 0;
                m_348 = 0;
            }
        }
        if (m_338 & 1) {
            float q = 1.0f / (float)pow(100.0, dt);
            m_dc.x *= q;
            m_dc.y *= q;
        }
        if (!g_10778fe4) {
            c_Vector3 prev = m_d0;
            if (m_308) {
                COM_SNEAK_GetPos(m_308, &m_d0);
                m_d0.z -= GetSphere(0, 0)->m_c;
            } else if (m_304) {
                m_d0 = COL_OBJ_GetPos(m_498);
            }
            m_e8.x = (m_d0.x - prev.x) / dt;
            m_e8.y = (m_d0.y - prev.y) / dt;
            m_e8.z = (m_d0.z - prev.z) / dt;
            UpdateSoundArea(&prev);
        }
        PROC(0x2508f6c);
        if (m_304) {
            m_304->m_4 = m_dc;
            if (m_dc.x < -100000.0f || m_dc.x > 100000.0f || m_dc.y < -100000.0f || m_dc.y > 100000.0f || m_dc.z < -100000.0f || m_dc.z > 100000.0f) {
                COM_message("Kurna, zavolej erika\nx: %2.2f y: %2.2f z: %2.2f", m_dc.x, m_dc.y, m_dc.z);
                m_dc.x = 0;
                m_dc.y = 0;
                m_dc.z = 0;
                m_304->m_4 = m_dc;
            }
            m_304->m_14.Zero();
            SphDo_Update();
        }
        if (m_dc.LenSq() > 0.0399999991f)
            m_338 |= 4;
        if (m_318 > 0.0f && m_318 < 1.0f)
            m_338 |= 4;
        if (m_310 > 0)
            m_338 |= 4;
        PROC(0x2508f6d);
        ((c_GAM_a18 *)&m_a18)->Tick(dt, this);
        DoTick_Anim(dt);
        PROC(0x2508f6e);
        if (in.m_64)
            USE_Do(0);
        if (in.m_68)
            DropWeapon();

        // onto a ladder
        if (!m_308) {
            c_BES_Ladder *l;
            switch (m_4) {
            case 1:
                if (!m_448 || m_448->m_40 <= 0.0f) {
                    if (in.m_18) {
                        c_Vector3 dir;
                        GetDir(&dir, 0, 0);
                        float n = (float)sqrt(dir.LenSq());
                        if (n > 0.0f)
                            dir.Scale(1.0f / n);
                        l = COM_LADDER_Get(&m_d0, &prevPos, &dir, &top);
                    } else {
                        l = COM_LADDER_Get(&m_d0, &prevPos, 0, &top);
                    }
                    if (l)
                        EnterLadder(l, top);
                }
                break;
            case 3:
                {
                    c_GAM_ai *ai = m_678;
                    if (ai->m_20 == 1 && !((float)fabs(ai->m_0->m_d0.z - ai->m_24.z) < 1.5f)) {
                        l = COM_LADDER_GetForAI(&ai->m_0->m_d0, &ai->m_24, &id);
                        if (l) {
                            if (id)
                                ai->m_e58 = 1;
                            else
                                ai->m_e58 = 2;
                            ai->m_0->EnterLadder(l, id == 0);
                        }
                    }
                }
                break;
            }
        }
        if (in.m_94)
            ShowRecoil((~m_c8 >> 9) & 1);
hands:
        PROC(0x2508f6f);
        Func_10187d70(dt);

        // choosing a weapon
        if (!(m_c8 & 0x40000000)) {
            if (in.m_d4) {
                int want = m_ac8;
                if (want && !(m_448 && m_448->m_0->m_0 == want)) {
                    for (i = 0; i < 20; i++) {
                        if (m_3f8[i] && m_3f8[i]->m_0->m_0 == want)
                            break;
                    }
                    if (i != 20)
                        SelectSlot(i, 0, 0);
                }
            } else {
                for (i = 0; i < 11; i++) {
                    if (in.m_a8[i]) {
                        if (i < 10) {
                            SelectSlot(i, 0, 0);
                        } else {
                            for (k = 10; k < 20; k++) {
                                if (m_3f8[k] == m_448)
                                    break;
                            }
                            if (k == 20) {
                                SelectSlot(10, 0, 0);
                            } else {
                                unsigned int first = k;
                                do {
                                    k++;
                                    if (k == 20)
                                        k = 10;
                                } while (k != first && !m_3f8[k]);
                                if (k != first)
                                    SelectSlot(k, 0, 1);
                            }
                        }
                    }
                }
            }
        }
        PROC(0x2508f70);

        // aiming
        if (in.m_54 && GetWeapon() && m_448->m_40 <= 0.0f && !m_ac0) {
            step = dt * 5.0f;
            m_320 += step;
            if (m_320 > 1.0f)
                m_320 = 1.0f;
        } else {
            step = dt * 5.0f;
            m_320 -= step;
            if (m_320 < 0.0f)
                m_320 = 0;
        }
        if (in.m_54 && GetWeapon() && m_448->m_40 <= 0.0f && !(m_c8 & 8)) {
            m_324 += step;
            if (m_324 > 1.0f)
                m_324 = 1.0f;
        } else {
            m_324 -= step;
            if (m_324 < 0.0f)
                m_324 = 0;
        }

        // firing
        if (m_448) {
            int fire = 0, alt = 0;
            if (in.m_78)
                fire = 1;
            else if (in.m_74)
                fire = 2;
            if (in.m_80)
                alt = 1;
            else if (in.m_7c)
                alt = 2;
            if (m_4 == 1) {
                if (g_106b456c == 1 && m_448->m_0->m_25c && m_448->HasBayonet() && fire == 1 && !in.m_5c) {
                    if (!m_6c8)
                        m_448->Melee();
                } else {
                    m_448->Trigger(fire, alt, in.m_5c, 0);
                }
            } else {
                m_448->Trigger(fire, alt, in.m_54, &in.m_dc);
            }
            if (in.m_84)
                m_448->StartReload(1);
            if (in.m_88)
                m_448->ToggleBayonet();
        }
        WpnRecoilTick(dt);
        PROC(0x2508f71);
        break;

    case 2:
    case 4:
        {
            // moved by the network: between the last two states
            s_GAM_net10c *n;
            PROC(0x2508f72);
            n = m_10c;
            if (!n)
                goto tail;
            if (m_4 != 2 && n->m_20 != 5 && n->m_20 != 6)
                goto tail;
            PROC(0x2508f73);
            n = m_10c;
            n->m_118 += dt;
            if (n->m_118 > n->m_11c)
                t = 1.0f;
            else
                t = n->m_118 / n->m_11c;
            u = 1.0f - t;
            m_d0.x = u * n->m_134.x + t * n->m_1d4.x;
            m_d0.y = u * n->m_134.y + t * n->m_1d4.y;
            m_d0.z = u * n->m_134.z + t * n->m_1d4.z;
            m_f4 = GAM_LerpAng(n->m_140, n->m_1e0, u, t);
            m_f8 = GAM_LerpAng(n->m_144, n->m_1e4, u, t);
            m_fc = u * n->m_148 + t * n->m_1e8;
            m_100 = u * n->m_14c + t * n->m_1ec;
            m_104 = u * n->m_154 + t * n->m_1f4;
            if (n->m_1c8) {
                if (!(-m_2d0->m_10 < m_2d0->m_8)) {
                    n->m_1c8 = 0;
                } else {
                    c_GAM_mwp *g = GAM_MWP_FindC8(n->m_1c8);
                    if (g) {
                        g->m_9c = u * n->m_12c + t * n->m_1cc;
                        g->m_a0 = u * n->m_130 + t * n->m_1d0;
                        g->Turn(0, 0);
                    }
                }
            }
            ((c_GAM_c7c *)&m_c7c)->Lerp(n->m_16e, n->m_20e, u, t);
            if (-m_2d0->m_10 < m_2d0->m_8) {
                if (!GAM_IsPassAnim(n->m_15e) && GAM_IsPassAnim(n->m_1fe) && n->m_118 + 0.300000012f < n->m_11c) {
                    m_62c = n->m_15e;
                    m_628 = n->m_15c;
                } else {
                    m_62c = n->m_1fe;
                    m_628 = n->m_1fc;
                }
            }
            if (n->m_11c + 0.300000012f < n->m_118) {
                int next = g_10800a78[m_62c].m_4;
                if (next != -1)
                    m_62c = next;
            }
            PROC(0x2508f74);
            DoTick_Anim(dt);
            PROC(0x2508f75);
            SphDo_Update();
            if (m_44c != n->m_200)
                ChangeNetWeap(n->m_200);
            GetWeapon();
            if (m_448 && m_448->HasBayonet() != n->m_204)
                EnsureWeapon()->ToggleBayonet();
            m_328 = (float)(int)n->m_202;
        }
        break;
    }
tail:
    PROC(0x2508f76);
    SeeTick(dt);
weapons:
    PROC(0x2508f77);
    COM_PROF2_Begin(5);
    for (i = 0; i < 20; i++) {
        if (m_3f8[i])
            m_3f8[i]->DoTick(dt, m_3f8[i] == m_448);
    }
    COM_PROF2_End(5);
    PROC(0x2508f78);
    if (m_4 == 1 && g_1071d050.GetType()) {
        // tell the scripts and recorder about the player
        c_GAM_ev40 e;
        e.m_0.m_4 = m_0;
        e.m_0.m_c = m_d0;
        e.m_0.m_18 = m_dc;
        e.m_0.m_2c = m_f4;
        e.m_0.m_24 = m_fc;
        e.m_0.m_28 = m_100;
        e.m_0.m_0 = 0xcf;
        e.m_0.m_38 = m_2d0->m_8;
        e.m_0.m_34 = m_324;
        e.m_0.m_30 = m_328;
        e.m_0.m_3c = m_14;
        e.m_0.m_40 = *Get_85c();
        e.m_0.m_8 = 0;
        if (jumped2)
            e.m_0.m_8 = 2;
        if (jumped)
            e.m_0.m_8 |= 4;
        if (m_49c && m_49c->m_204)
            e.m_0.m_8 |= 8;
        if (m_b0c)
            e.m_0.m_8 |= 1;
        g_1071d050.Push(&e.m_0);
    }
}
