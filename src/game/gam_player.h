// game.dll - players (c_GAM_player) and the player list.
#ifndef GAME_GAM_PLAYER_H
#define GAME_GAM_PLAYER_H

#include <logs.h>

#define GAM_PL_AMMO_TYPES 32
#define GAM_PI 3.14159265f

// Random float in [0, 1].
#define GAM_FRAND() (rand() * (1.0f / RAND_MAX))

// Random float in [-1, 1].
#define GAM_SRAND() (rand() * (2.0f / RAND_MAX) - 1.0f)

class c_GAM_player;

// One level of a player stat (SIZE 0x1c).
extern HANDLE g_heap;

struct s_GAM_PL_statLevel {
    char m_level;                   // +0x00
    unsigned char _01[3];
    float m_threshold;              // +0x04
    float m_08;                     // +0x08
    unsigned char _0c[0x08];
    int m_14;                       // +0x14
    unsigned long _18;
};

// One player stat (SIZE 0x1c).
struct s_GAM_PL_stat {
    int UpdateLevel();                              // 0x10191f00
    void AddValue(float *add, int *out);            // 0x10191e40

    char m_key;                     // +0x00
    unsigned char _01[0x07];
    int m_08;                       // +0x08
    unsigned int m_numLevels;       // +0x0c
    float m_value;                  // +0x10
    char m_level;                   // +0x14
    char m_15;                      // +0x15
    unsigned char _16[0x02];
    s_GAM_PL_statLevel *m_levels;   // +0x18

    void Reset()
    {
        m_15 = 0;
        m_level = 0;
        m_value = 0;
    }

    void FreeLevels()
    {
        if (m_levels) {
            HeapFree(g_heap, 0, m_levels);
            m_levels = NULL;
        }
    }
};

// Health and stats of a player.
struct s_GAM_PL_stats {
    void SaveGlobals(unsigned int id);              // 0x101711a0
    void LoadGlobals(unsigned int id);              // 0x101711d0
    void Load(char *buf, int *pos);                 // 0x10171210
    int IsBelowLimit();                             // 0x10191f80
    void Func_10191fa0();                           // 0x10191fa0
    int IsWounded();                                // 0x10191fd0
    void Func_10192000();                           // 0x10192000
    s_GAM_PL_stat *Find(char key);                  // 0x10192040
    void Func_10192080(int a);                      // 0x10192080

    c_GAM_player *m_owner;          // +0x00
    unsigned long _04;
    float m_health;                 // +0x08
    float m_maxHealth;              // +0x0c
    float m_10;                     // +0x10
    int m_14;                       // +0x14
    unsigned int m_numEntries;      // +0x18
    s_GAM_PL_stat *m_entries;       // +0x1c

    void Free();                                    // 0x10192120
};

struct s_GAM_c5e00 {
    int Func_100c7510(float a, int b);              // 0x100c7510
    int Func_100c7df0(int a, int b, int c);         // 0x100c7df0
    int Func_100c7eb0(int a);                       // 0x100c7eb0

    unsigned long _000;
    unsigned int m_04;              // +0x004
    unsigned long _008;
    int m_0c;                       // +0x00c
    unsigned char _010[0x73c];
    int m_74c;                      // +0x74c
    int m_750;                      // +0x750
    unsigned char _754[0x144];
    int m_898;                      // +0x898
};

struct s_GAM_PL_678_slot {
    int m_id;                       // +0x00
    float m_time;                   // +0x04
    int m_val;                      // +0x08
};

// SIZE 0x20
struct s_GAM_PL_678_pt {
    c_Vector3 m_pos;                // +0x00
    int m_id;                       // +0x0c
    unsigned char _10[0x10];
};

struct s_GAM_vec4 {
    c_Vector3 p;
    float w;
};

struct s_GAM_PL_678 {
    void ResetPts()
    {
        m_320 = 0;
        m_318 = m_owner;
        m_numPts = 0;
    }

    int FindPt(int id, c_Vector3 *out);             // 0x101a5ac0
    void ClearCC4() { m_cc4 = 0; }
    void ResetState4() { if (m_1dc == 4) m_1dc = 0; }
    void SetMode(int mode, c_Vector3 *pos)
    {
        m_20c = mode;
        if (pos) m_21c = *pos;
    }

    void Follow(c_GAM_player *p)
    {
        ClearCC4();
        ResetState4();
        m_218 = p;
        m_20c = 3;
    }

    void ResetMove()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        Func_101a4040();
    }

    void Func_101a3780(c_GAM_player *p);            // 0x101a3780
    void Func_101a5070(int i, int id, float t, int v); // 0x101a5070
    void Func_101a5340(c_Vector3 *pos, int a);      // 0x101a5340
    void SetE94Sq(float v);                         // 0x101973f0
    void Func_10197410();                           // 0x10197410
    void Func_10198cb0(float *a);                   // 0x10198cb0
    void Func_10197430(int a);                      // 0x10197430
    void Func_10199c50();                           // 0x10199c50
    void Func_1019e9e0(int a);                      // 0x1019e9e0
    void Func_101a2900(int mode, c_Vector3 *pos);   // 0x101a2900
    void Func_101a38c0();                           // 0x101a38c0
    void Func_101a4040();                           // 0x101a4040
    void Func_101a4240();                           // 0x101a4240
    void Func_101a5b20(c_GAM_player *p, int a, int b); // 0x101a5b20
    void Func_101a3960(int a, int b, int c);        // 0x101a3960
    void Func_101a9fb0(int a, int b, int c, int d); // 0x101a9fb0
    void Func_101a4610(int a);                      // 0x101a4610
    void Func_101a4d10(int a);                      // 0x101a4d10
    void Func_101a4eb0(int a);                      // 0x101a4eb0
    void Func_101a9df0(int a, int b);               // 0x101a9df0
    int Func_101a9f10(int a);                       // 0x101a9f10
    void Set27c(int v);                             // 0x101a4cc0
    void EnterCar(c_COM_Car *c, int a, s_GAM_vec4 *t); // 0x101a41c0
    void EnterHeli(c_COM_Heli *h, int a);           // 0x101a4270
    void Func_101a38e0(int a, int b);               // 0x101a38e0
    int Func_101a37d0();                            // 0x101a37d0
    void Func_10199bc0();                           // 0x10199bc0
    int Func_101a5ac0(int a, int b);                // 0x101a5ac0
    int Get27c();                                   // 0x101a4cd0
    void Set2b0(int v);                             // 0x101a4ce0
    void Set304(int v);                             // 0x101a4cf0
    void Set308(int v);                             // 0x101a4d00
    void Set314(int v);                             // 0x101a4fe0
    void Func_101a4ff0(c_Vector3 *pos);             // 0x101a4ff0
    int Func_101a5300();                            // 0x101a5300
    void SetDac(int a, int b);                      // 0x101a5050
    int IsCur();
    int IsCurPlayer();                              // 0x101a52d0
    void SetC6c(int v);                             // 0x101a5330
    void Func_101a76b0();                           // 0x101a76b0
    void RemovePlayer(int id);                      // 0x101b5450

    c_GAM_player *m_owner;          // +0x000
    unsigned char _004[0x1c];
    int m_20;                       // +0x020
    unsigned char _024[0x2c];
    int m_50;                       // +0x050
    unsigned char _054[0xc];
    int m_60;                       // +0x060
    unsigned char _064[0x10c];
    int m_170;                      // +0x170
    unsigned char _174[0x68];
    int m_1dc;                      // +0x1dc
    unsigned char _1e0[0x2c];
    int m_20c;                      // +0x20c
    unsigned char _210[0x8];
    c_GAM_player *m_218;            // +0x218
    c_Vector3 m_21c;                // +0x21c
    int m_228;                      // +0x228
    c_Vector3 m_22c;                // +0x22c
    int m_238;                      // +0x238
    int m_23c;                      // +0x23c
    unsigned char _240[0xc];
    int m_24c;                      // +0x24c
    int m_250;                      // +0x250
    void *m_254;                    // +0x254
    int m_258;                      // +0x258
    s_GAM_vec4 m_25c;               // +0x25c
    unsigned char _26c[0x10];
    int m_27c;                      // +0x27c
    unsigned char _280[0x30];
    int m_2b0;                      // +0x2b0
    int m_2b4;                      // +0x2b4
    int m_2b8;                      // +0x2b8
    c_Vector3 m_2bc;                // +0x2bc
    float m_2c8;                    // +0x2c8
    c_Vector3 m_2cc;                // +0x2cc
    int m_2d8;                      // +0x2d8
    unsigned char _2dc[0x28];
    int m_304;                      // +0x304
    int m_308;                      // +0x308
    int m_30c;                      // +0x30c
    float m_310;                    // +0x310
    int m_314;                      // +0x314
    c_GAM_player *m_318;            // +0x318
    unsigned long _31c;
    int m_320;                      // +0x320
    unsigned int m_numPts;          // +0x324
    unsigned int m_328;             // +0x328
    int m_32c;                      // +0x32c
    s_GAM_PL_678_pt m_pts[64];      // +0x330
    float m_b30;                    // +0xb30
    c_GAM_player *m_b34;            // +0xb34
    float m_b38;                    // +0xb38
    float m_b3c;                    // +0xb3c
    int m_b40;                      // +0xb40
    unsigned char _b44[0xc0];
    unsigned int m_c04;             // +0xc04
    unsigned long _c08;
    int m_c0c;                      // +0xc0c
    c_Vector3 m_c10;                // +0xc10
    unsigned char _c1c[0x14];
    c_Vector3 m_c30;                // +0xc30
    unsigned long _c3c;
    s_GAM_PL_678_slot m_slots[3];   // +0xc40
    int m_c64;                      // +0xc64
    int m_c68;                      // +0xc68
    int m_c6c;                      // +0xc6c
    int m_c70;                      // +0xc70
    unsigned char _c74[0x50];
    int m_cc4;                      // +0xcc4
    unsigned char _cc8[0xe4];
    int m_dac;                      // +0xdac
    int m_db0;                      // +0xdb0
    int m_db4;                      // +0xdb4
    unsigned char _db8[0x54];
    int m_e0c;                      // +0xe0c
    unsigned char _e10[0x50];
    float m_e60;                    // +0xe60
    unsigned char _e64[0x28];
    float m_e8c;                    // +0xe8c
    unsigned long _e90;
    float m_e94;                    // +0xe94
};

struct s_COM_COL_sphdo_ex {
    class c_GAM_player *m_owner;    // +0x00
    int m_04;                       // +0x04
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    float m_10;                     // +0x10
    c_Vector3 m_14;                 // +0x14
    unsigned char _20[0x14];
    int m_34;                       // +0x34
    void *m_38;                     // +0x38
};

struct s_GAM_animData {
    unsigned char _00[0x08];
    float m_fps;                    // +0x08
    unsigned int m_frames;          // +0x0c
};

struct s_GAM_anim {
    s_GAM_animData *m_data;         // +0x00
};

// SIZE 0x10
struct s_GAM_PL_anim {
    s_GAM_anim *m_anim;             // +0x00
    float m_time;                   // +0x04
    float m_length;                 // +0x08
    float m_speed;                  // +0x0c
};

class c_GAM_weapon;

class c_GAM_PL_18 {
public:
    void Func_101cf730();                           // 0x101cf730

    unsigned char _00[0xa8];
    c_GAM_weapon *m_a8;             // +0xa8
};

struct s_GAM_PL_1c {
    unsigned char _00[0xc];
    int m_0c;                       // +0x0c
    unsigned char _10[0x90];
    c_GAM_PL_18 *m_a0;              // +0xa0
};

struct s_BES_ladderInfo {
    unsigned char _00[0x08];
    char m_name[1];                 // +0x08
};

struct s_BES_ladderData {
    s_BES_ladderInfo *m_info;       // +0x00
};

class c_BES_Ladder {
public:
    s_BES_ladderData *m_data;       // +0x00
};

// SIZE 0x24
struct s_GAM_player_ladder {
    void Save();                                    // 0x101722a0
    void Load(char *buf, unsigned long &pos);       // 0x10172350

    c_BES_Ladder *m_ladder;         // +0x00
    int m_04;                       // +0x04
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    int m_1c;                       // +0x1c
    int m_20;                       // +0x20
};

// A value that blends to a target over time or decays to zero.
struct s_GAM_fade {
    void Update(float dt);                          // 0x1017b5a0

    unsigned long _00;
    float m_value;                  // +0x04
    float m_target;                 // +0x08
    float m_from;                   // +0x0c
    float m_time;                   // +0x10
    float m_duration;               // +0x14
    float m_decay;                  // +0x18
};

// Eye blinking.
struct s_GAM_blink {
    void Update(float dt);                          // 0x1017dc40

    float m_lid;                    // +0x00
    float m_timer;                  // +0x04
    int m_state;                    // +0x08
};

// SIZE 0x10
struct s_GAM_eqpSlot {
    unsigned long _00;
    void *m_obj;                    // +0x04
    int m_release;                  // +0x08
    unsigned long _0c;
};

struct s_GAM_eqp3pv {
    void Set(void **objs);                          // 0x1017edb0
    void SetSlot(int slot, void *obj);              // 0x1017ec30

    s_GAM_eqpSlot m_slots[5];       // +0x00
    int m_50;                       // +0x50
};

struct s_GAM_1017f1d0 {
    void Set(c_Vector3 *v, float a);                // 0x1017f1d0
    void Set2(c_Vector3 *v, float a, int b);        // 0x1017f200

    float m_00;                     // +0x00
    float m_04;                     // +0x04
    c_Vector3 m_08;                 // +0x08
    float m_14;                     // +0x14
    float m_18;                     // +0x18
    int m_1c;                       // +0x1c
    int m_20;                       // +0x20
    c_Vector3 m_24;                 // +0x24
};

struct s_GAM_timedVec {
    int Get(c_Vector3 *out);                        // 0x1017f240

    float m_time;                   // +0x00
    float m_duration;               // +0x04
    c_Vector3 m_vec;                // +0x08
};

struct s_GAM_PL_10c {
    int m_00;                       // +0x00
    unsigned char _04[0x24];
    c_Vector3 m_28;                 // +0x28
    unsigned char _34[0x14];
    c_Vector3 m_48;                 // +0x48
};

struct s_SNDS_SpeechInfo {
    int m_00;                       // +0x00
    int m_lang;                     // +0x04
};

class c_GAM_1017f040_obj;

// Loaded player animation (SIZE 0xc).
struct s_GAM_animEntry {
    unsigned long _00;
    c_ske_stream *m_anim;           // +0x04
    c_GAM_1017f040_obj *m_obj;      // +0x08
};

// Animation stream plus its optional .sto data.
struct s_GAM_animSto {
    void Load(char *name);                          // 0x10191670

    c_ske_stream *m_anim;           // +0x00
    c_GAM_1017f040_obj *m_sto;      // +0x04
};

#define GAM_ANIM_SETS 8
#define GAM_ANIM_IDS 1005

// Third-person equipment model.
struct s_GAM_eqpModel {
    unsigned char _00[0x104];
    s_NOD *m_nod;                   // +0x104
    unsigned char _108[0x08];
    void *m_xdata;                  // +0x110
};

struct s_GAM_eqpModels {
    void Release();                                 // 0x101917f0

    unsigned int m_count;           // +0x00
    s_GAM_eqpModel *m_items[1];     // +0x04
};

class c_SPO_Walker {
public:
    unsigned char _00[0x08];
    c_Vector3 m_pos;                // +0x08
};

int Func_100d9da0(int type, const char *name);

// SIZE 0x920
struct s_GAM_group {
    unsigned char _000[0x0c];
    unsigned int m_numMembers;      // +0x00c
    c_GAM_player **m_members;       // +0x010
    unsigned char _014[0x90c];
};

// SIZE 0x1c
struct s_GAM_side {
    s_GAM_group *m_groups;          // +0x00
    unsigned char _04[0x18];
};

// Third-person equipment slot (SIZE 0x10).
struct s_GAM_PL_eqp {
    void *m_mem;                    // +0x00
    int m_04;                       // +0x04
    void *m_eqp;                    // +0x08
    s_NOD *m_nod;                   // +0x0c
};

// Animation sound track (.sto) data.
class c_GAM_1017f040_obj {
public:
    void *Destroy(unsigned int flags);              // 0x10085f80
    void Func_10085fc0();                           // 0x10085fc0
    void Load(char *name);                          // 0x10085ff0

    int m_00;                       // +0x00
    int m_04;                       // +0x04
};

struct s_GAM_1017f040 {
    void Release();                                 // 0x1017f040

    void *m_mem;                    // +0x00
    c_ske_stream *m_anim;           // +0x04
    int m_08;                       // +0x08
    c_GAM_1017f040_obj *m_obj;      // +0x0c
};

// SIZE 0x28
struct s_GAM_1017f7e0 {
    void Set(int type);                             // 0x1017f7e0
    void Func_1017f8c0(int a);                      // 0x1017f8c0

    unsigned long _00;
    int m_type;                     // +0x04
    int m_id;                       // +0x08
    unsigned long _0c;
    float m_10;                     // +0x10
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    float m_1c;                     // +0x1c
    float m_20;                     // +0x20
    int m_24;                       // +0x24
};

// SIZE 0x8
struct s_GAM_PL_hand {
    char m_variation;               // +0x00
    unsigned char _01[3];
    float m_f;                      // +0x04
};

// Weapon type (only the fields used so far).
struct s_GAM_weapDef {
    float Blend84(float t) { return 1.0f - t + t / m_84; }

    int m_00;                       // +0x00
    unsigned char _04[0x70];
    int m_type;                     // +0x74
    int m_animStyle;                // +0x78
    unsigned char _7c[0x08];
    float m_84;                     // +0x84
    unsigned char _88[0x20];
    short m_a8;                     // +0xa8 magazine size
    unsigned char _aa[0x86];
    float m_130;                    // +0x130
    unsigned char _134[0x20];
    void *m_154;                    // +0x154
    unsigned long _158;
    void *m_15c;                    // +0x15c
    unsigned long _160;
    void *m_164;                    // +0x164
    unsigned char _168[0x34];
    s_GAM_anim *m_19c;              // +0x19c
    unsigned char _1a0[0xac];
    float m_24c;                    // +0x24c
};

// Weapon instance held by a player (only the fields used so far).
class c_GAM_weapon {
public:
    void Func_101c69a0();                           // 0x101c69a0
    void Release();                                 // 0x101c69f0
    void Func_101c98c0();                           // 0x101c98c0
    void Func_101c6bf0();                           // 0x101c6bf0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0
    void Func_101c6d00();                           // 0x101c6d00
    void Func_101c6d40();                           // 0x101c6d40

    s_GAM_weapDef *m_def;           // +0x00
    class c_GAM_player *m_owner;    // +0x04
    unsigned long _08;
    s_NOD *m_0c;                    // +0x0c
    s_NOD *m_10;                    // +0x10
    s_NOD *m_14;                    // +0x14
    s_NOD *m_nod;                   // +0x18
    void *m_eqp;                    // +0x1c
    unsigned char _20[0x1c];
    int m_3c;                       // +0x3c
    unsigned char _40[0x1c];
    unsigned char m_5c;             // +0x5c
    unsigned char m_5d;             // +0x5d
    unsigned char _5e[2];
    int m_60;                       // +0x060
    unsigned char _64[0x3c];
    float m_a0;                     // +0x0a0
    float m_a4;                     // +0x0a4
    unsigned char _a8[0x18];
    int m_c0;                       // +0x0c0
    unsigned long _c4;
    int m_c8;                       // +0x0c8
    unsigned char _cc[0x2c];
    int m_f8;                       // +0x0f8
    float m_fc;                     // +0x0fc
};

#define GAM_PL_WEAPONS 20

// Ammo type table (only the fields used so far).
struct s_GAM_ammoType {
    short _00;
    short m_max;                    // +0x02
};

struct s_GAM_PL_49c {
    int m_000;                      // +0x000
    unsigned char _004[0x200];
    int m_204;                      // +0x204
};

// Names without a source string are provisional and say which fields they touch.
class c_GAM_player {
public:
    void SelectWeaponSlot(int i, int a, int b);     // 0x1018e3b0
    int FindWeaponDef(int id);                      // 0x101ae8f0
    void EnableC8Bit(int on, unsigned long bit, char *err)
    {
        if (!this) {
            COM_message(err);
            return;
        }
        if (on)
            m_c8 |= bit;
        else
            m_c8 &= ~bit;
    }
    void SetC8Bit(int on, unsigned long bit)
    {
        if (on)
            m_c8 |= bit;
        else
            m_c8 &= ~bit;
    }
    void RemoveAmmo(short type, int count);         // 0x10188360
    short GetAmmo(short type);                      // 0x101883a0
    void SetAmmo(unsigned int type, int count);     // 0x101883b0
    void Set_d0(float x, float y, float z);         // 0x1018b980
    c_Vector3 Get_d0();                             // 0x1018b9a0
    void Set_dc(float x, float y, float z);         // 0x1018b9e0
    void Set_fc(float v);                           // 0x1018ba10
    void Set_34c(const c_Vector3 *v);               // 0x1018ba50
    float Get_364();                                // 0x1018c7c0
    void Add_364(float v);                          // 0x1018c7e0
    int Get_328State();                             // 0x1018c890
    int GetNextPhaseInt();                          // 0x1018c8c0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int Is_2d0_Inside();                            // 0x1018cca0
    int LineCollideThru(s_ISKE_COL_info *info);     // 0x1018d140
    void ReleaseWeaponAfterTime(c_GAM_weapon *w, float time); // 0x1018d430
    int Get_2d0Entry(char key);                     // 0x1018d240
    void UpdateColObj();                            // 0x1018ccc0
    void ResetPhase(float t);                       // 0x1018c800
    c_Vector3 GetWorldNeckPos();                    // 0x1018bcb0
    int AddAmmo(short type, int count);             // 0x10188310
    void UpdateWeapons();                           // 0x101883e0
    void SetWeapon_f8(int id, int v);               // 0x10187c30
    s_sphere *Func_10187a30(int a);                 // 0x10187a30
    void Func_1018a2b0(int a);                      // 0x1018a2b0
    c_Vector3 *GetStanceSize(int stance);    // 0x101876e0
    void Func_1018d170();                           // 0x1018d170
    void SetWeapon(int slot, int id, int arg);      // 0x1018d360
    void RemoveWeapon(c_GAM_weapon *w);             // 0x1018d4a0
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    s_GAM_weapDef *EnsureWeaponDef();               // 0x1018d570
    int GetLookPoints(c_Vector3 *out, unsigned char flags); // 0x1018dcf0
    int GetAnimId(int id);                          // 0x1018de00
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    void SetC8Flag(int on, unsigned long bit)
    {
        if (on)
            m_c8 &= ~bit;
        else
            m_c8 |= bit;
    }
    void SaveAmmo(unsigned int id, unsigned int last); // 0x101ae850
    void LoadAmmo(unsigned int id, unsigned int last); // 0x101ae8a0
    int Func_1017cb00();                            // 0x1017cb00
    void Func_1017d070(int a);                      // 0x1017d070
    void Func_1017d320(int a, int b);               // 0x1017d320
    void SetToSceneMwp(void *mwp);                  // 0x1017d550
    void Func_10189b40(int a);                      // 0x10189b40
    void Func_1017e6e0(int a);                      // 0x1017e6e0
    void PICK_DoAmmo(int id);                       // 0x10178c30
    void SetHandVariation(unsigned int hand, char var, float f); // 0x1017e8e0
    void AttachObj(const char *bes, const char *eqp); // 0x10172430
    void UpdateWeaponSwitch(float dt);              // 0x1018e2e0
    void ReleaseAttObjs();                          // 0x10172460
    void ReleaseSphDO();                            // 0x10172560
    void AddAnim(s_GAM_anim *anim);                 // 0x10172ca0
    void Func_10188e70(float a, int b, int c, float d, int e); // 0x10188e70
    void Func_101893a0(int key, float v, int c);    // 0x101893a0
    float GetSAreaValue();                          // 0x10177ce0
    int GetWeaponClass();                           // 0x10179710
    void FindNear(c_GAM_player **list, unsigned int *count, float a, float b); // 0x1017af90
    int FindNearWoundedFriend(c_GAM_player **out);  // 0x1017b110
    int FindNear_1017b1c0(c_GAM_player **out);      // 0x1017b1c0
    void Func_1017b720(c_GAM_player **out, unsigned int *n, int a); // 0x1017b720
    float Func_101b59d0();                          // 0x101b59d0
    void StartWobble(int a);                        // 0x1017b670
    void GetGroupMembers(c_GAM_player **out, unsigned int *count, int excludeSelf); // 0x1017b720
    void Set_830(int v);                            // 0x1017bd00
    float GetWeapon_a0();                           // 0x1017bf10
    float GetWeapon_a4();                           // 0x1017bf80
    void Reset_1017d660();                          // 0x1017d660
    void SphDO_Add();                               // 0x10172480
    void ReleaseSneak(int keep);                    // 0x1017d820
    float GetSneakPitch();                          // 0x1017d890
    void SetMax_6e8(unsigned int id, float v);      // 0x1017d8d0
    int Is_6e4_Valid();                             // 0x1017d920
    void Eqp3pv_Remove(unsigned int slot);          // 0x1017ea80
    int Func_10180a70(float *out);                  // 0x10180a70
    void CurWeapon_101c98c0();                      // 0x10180b80
    void ReleaseSpeech(int id);                     // 0x10180dc0
    void LoadSpeech(int id);                        // 0x10180cc0
    void Sabotage();                                // 0x10181340
    c_Vector3 *Get_10c_48();                        // 0x101814f0
    c_Vector3 *Get_10c_28();                        // 0x10181500
    void Func_10178070(int a);                      // 0x10178070
    void *Get_85c();                                // 0x101874f0
    int GetType();                                  // 0x10187500
    c_Vector3 *GetPos();                            // 0x1018b9d0
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40
    float GetPhaseTime();                           // 0x1018c880
    void Func_1017ba70(int a, int b, int c, float d, float e); // 0x1017ba70
    void Func_10187fe0(int a, int b);               // 0x10187fe0
    float Get_2ec();                                // 0x1018c920
    float Get_324();                                // 0x1018d5e0
    float Get_320();                                // 0x1018d5f0
    int Get_ac0();                                  // 0x1018df50
    s_sphere *GetSphere(unsigned int set, unsigned int i); // 0x10187780
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    void Func_101725c0();                           // 0x101725c0
    void UpdateSpheres();                           // 0x1018d290
    float GetWeaponFactor();                        // 0x1018dec0
    void Eqp3pv_Add(unsigned int slot, int type, const char *name); // 0x1017e920
    void SetRadioEar(int off);                      // 0x101812a0
    void UpdateWalker(int teleport);                // 0x101813f0
    void Func_1011a6a0();                           // 0x1011a6a0
    void Func_1017d1d0(c_COM_Heli *h, s_GAM_PL_1c *e, int a); // 0x1017d1d0
    void Func_1017cdf0(c_COM_Ship *s, s_GAM_PL_1c *e); // 0x1017cdf0
    void Func_1017cc80(c_COM_Car *c, s_GAM_PL_1c *e); // 0x1017cc80
    void Func_10190a70(void *r);                    // 0x10190a70
    void Func_10176d70(int a, int b);               // 0x10176d70
    int GetSneakNormals(char *out);                 // 0x10187c80
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    void Burn(int count);                           // 0x1017e6e0
    void ClearAmmo();                               // 0x1017eb50
    void SetCollide(int on);                        // 0x1017eb90
    void AI_RemovePlayer(int id)
    {
        if (m_678)
            m_678->RemovePlayer(id);
    }
    void Func_1018d770();                           // 0x1018d770
    int GetAnimStyle(int from);                     // 0x1018ddb0
    void Reset_49c();                               // 0x10190a50
    void Max_b34(float v);                          // 0x101912c0

    int m_000;                      // +0x000
    int m_04;                       // +0x004
    int m_08;                       // +0x008
    int m_0c;                       // +0x00c
    unsigned int m_10;              // +0x010
    int m_14;                       // +0x014
    c_GAM_PL_18 *m_18;              // +0x018
    s_GAM_PL_1c *m_1c;              // +0x01c
    unsigned long _20;
    int m_24;                       // +0x024
    unsigned long _28;
    int m_2c;                       // +0x02c
    int m_30;                       // +0x030
    c_Vector3 m_34;                 // +0x034
    unsigned char _040[0x88];
    unsigned long m_c8;             // +0x0c8
    unsigned long m_cc;             // +0x0cc
    c_Vector3 m_d0;                 // +0x0d0
    c_Vector3 m_dc;                 // +0x0dc
    unsigned char _e8[0x0c];
    float m_f4;                     // +0x0f4
    unsigned long _f8;
    float m_fc;                     // +0x0fc
    float m_100;                    // +0x100
    float m_104;                    // +0x104
    unsigned char _108[0x04];
    s_GAM_PL_10c *m_10c;            // +0x10c
    unsigned char _110[0xd8];
    s_sphere m_1e8[3];              // +0x1e8
    s_sphere m_218[3];              // +0x218
    unsigned char _248[0x88];
    s_GAM_PL_stats *m_2d0;            // +0x2d0
    s_sphere m_2d4[3];              // +0x2d4
    s_COM_COL_sphdo_ex *m_sphdo;    // +0x304
    void *m_sneak;                  // +0x308
    int m_30c;                      // +0x30c
    int m_phase;                    // +0x310
    int m_314;                      // +0x314
    int m_318;                      // +0x318
    unsigned char m_31c;            // +0x31c
    unsigned char _31d[3];
    float m_320;                    // +0x320
    float m_324;                    // +0x324
    float m_phaseTime;              // +0x328
    unsigned char _32c[0x20];
    float m_34c;                    // +0x34c
    float m_350;                    // +0x350
    float m_354;                    // +0x354
    float m_358;                    // +0x358
    float m_35c;                    // +0x35c
    float m_360;                    // +0x360
    float m_364;                    // +0x364
    float m_368;                    // +0x368
    s_NOD *m_36c;                   // +0x36c
    unsigned char _370[0x08];
    c_ISKE *m_iske;                 // +0x378
    unsigned char _37c[0x2c];
    int m_weaponIds[GAM_PL_WEAPONS]; // +0x3a8
    c_GAM_weapon *m_weapons[GAM_PL_WEAPONS]; // +0x3f8
    c_GAM_weapon *m_curWeapon;      // +0x448
    int m_curWeaponId;              // +0x44c
    unsigned char _450[0x04];
    short m_ammo[GAM_PL_AMMO_TYPES]; // +0x454
    unsigned char _494[0x04];
    s_COL_obj *m_colObj;            // +0x498
    s_GAM_PL_49c *m_49c;            // +0x49c
    unsigned char _4a0[0x0c];
    c_Vector3 m_4ac;                // +0x4ac
    unsigned char _4b8[0x10c];
    unsigned int m_numAnims;        // +0x5c4
    s_GAM_PL_anim m_anims[4];       // +0x5c8
    unsigned char _608[0x24];
    int m_62c;                      // +0x62c
    unsigned char _630[0x10];
    float m_640;                    // +0x640
    float m_644;                    // +0x644
    float m_648;                    // +0x648
    int m_64c;                      // +0x64c
    int m_650;                      // +0x650
    int m_654;                      // +0x654
    int m_658;                      // +0x658
    unsigned char _65c[0x10];
    unsigned long m_sarea;          // +0x66c
    unsigned long m_sarea2;         // +0x670
    float m_sareaBlend;             // +0x674
    s_GAM_PL_678 *m_678;            // +0x678
    unsigned char _67c[0x2c];
    float m_6a8;                    // +0x6a8
    unsigned char _6ac[0x18];
    short m_pickAmmo[2];            // +0x6c4
    int m_6c8;                      // +0x6c8
    int m_6cc;                      // +0x6cc
    float m_6d0;                    // +0x6d0
    unsigned char _6d4[0x8];
    int m_6dc;                      // +0x6dc
    unsigned long _6e0;
    unsigned int m_6e4;             // +0x6e4
    float m_6e8;                    // +0x6e8
    unsigned char _6ec[0x88];
    int m_774;                      // +0x774
    int m_778;                      // +0x778
    unsigned char _77c[0x20];
    c_GAM_player *m_79c;            // +0x79c
    unsigned char _7a0[0x90];
    int m_830;                      // +0x830
    unsigned long _834;
    int m_838;                      // +0x838
    unsigned char _83c[0x20];
    unsigned char m_85c[0x12c];     // +0x85c
    float m_burn[6];                // +0x988
    unsigned char _9a0[0x20];
    int m_9c0;                      // +0x9c0
    unsigned long _9c4;
    s_GAM_PL_hand m_hands[2];       // +0x9c8
    s_GAM_PL_eqp m_eqp[4];          // +0x9d8
    unsigned long _a18;
    int m_a1c;                      // +0xa1c
    int m_a20;                      // +0xa20
    unsigned char _a24[0x50];
    int m_a74;                      // +0xa74
    float m_a78;                    // +0xa78
    unsigned char _a7c[0x8];
    int m_a84;                      // +0xa84
    unsigned char _a88[0x38];
    int m_ac0;                      // +0xac0
    unsigned char _ac4[0x04];
    int m_lastWeaponType;           // +0xac8
    unsigned char _acc[0x28];
    float m_releaseTime;            // +0xaf4
    unsigned int m_releaseSlot;     // +0xaf8
    unsigned char _afc[0x30];
    float m_b2c;                    // +0xb2c
    unsigned long _b30;
    float m_b34;                    // +0xb34
    unsigned char _b38[0x3c];
    int m_b74;                      // +0xb74
    void *m_b78;                    // +0xb78
    float m_b7c;                    // +0xb7c
    unsigned char _b80[0x08];
    int m_b88;                      // +0xb88
    unsigned char _b8c[0x08];
    int m_b94;                      // +0xb94
    float m_b98;                    // +0xb98
    float m_b9c;                    // +0xb9c
    float m_ba0;                    // +0xba0
    float m_ba4;                    // +0xba4
    float m_ba8;                    // +0xba8
    float m_bac;                    // +0xbac
    unsigned char _bb0[0xa0];
    int m_c50;                      // +0xc50
    int m_c54;                      // +0xc54
    int m_c58;                      // +0xc58
    unsigned long _c5c;
    c_SPO_Walker *m_c60;            // +0xc60
    unsigned char _c64[0x40];
    int m_ca4;                      // +0xca4
    unsigned long _ca8;
    float m_cac;                    // +0xcac
    c_Vector3 m_cb0;                // +0xcb0
};

class c_GAM_PL_LIST {
public:
    void AddPlayer(c_GAM_player *pl);               // 0x10191750
    void RemovePlayer(c_GAM_player *pl);            // 0x10191780

    unsigned int m_count;           // +0x00
    c_GAM_player *m_players[1];     // +0x04
};

extern c_GAM_player *g_curPlayer;
extern c_GAM_PL_LIST g_plList;
extern s_GAM_ammoType g_ammoTypes[GAM_PL_AMMO_TYPES];

struct s_GAM_106bf1cc {
    int m_00;                       // +0x00
    unsigned char _04[0x28];
};

extern s_GAM_106bf1cc g_106bf1cc[1];
extern signed char g_10779074[7];
extern c_Vector3 g_stanceSize[3];

c_GAM_weapon *GAM_WEAP_Create(c_GAM_player *pl, int id, int arg); // 0x101c6940
#define GAM_PL_NO_WEAPON 0x0fffffff

// Global objects not identified yet (only the methods used so far).
class c_GAM_10803618 {
public:
    float Func_101ac350(int a, int b);              // 0x101ac350
    int Func_101ad300(int a, int b, int c, int d);  // 0x101ad300
    int Func_101ad490(int a);                       // 0x101ad490
};
class c_GAM_10778120 {
public:
    int Func_10102d30();                            // 0x10102d30

    unsigned char _00[0x0c];
    int m_0c;                       // +0x0c
};
class c_GAM_106adef0 {
public:
    void RemovePlayer(int id);                      // 0x100c5ab0
    int IsGroupValid(int side, int group);          // 0x100c5a70
    struct s_GAM_c5e00 *Func_100c5e00();            // 0x100c5e00
    struct s_GAM_c5e00 *Find(int side, int group);  // 0x100c5dc0
    void SetSideAlly(unsigned int s1, unsigned int s2, int v); // 0x100c58f0

    unsigned char _000[0x1a0];
    s_GAM_side m_sides[1];          // +0x1a0
};

// SIZE 0x34
struct s_GAM_pickAmmo {
    short m_type;                   // +0x00
    unsigned char _02[0x32];
};

// Pickup item description (only the fields used so far).
struct s_GAM_pickDesc {
    void Preload(int a);                            // 0x101c59e0

    unsigned char _00[0xaa];
    s_GAM_pickAmmo m_ammo[2];       // +0xaa
};

struct s_GAM_pickItem {
    int *GetDescIndex();                            // 0x100cb9e0
};

extern c_GAM_10803618 g_10803618;
extern HANDLE g_heap;
extern int g_10777d2c;
class c_GAM_10777d28 {
public:
    int Func_10136670(int a);                       // 0x10136670
    int Func_101366b0();                            // 0x101366b0
    int Func_101366e0(int a);                       // 0x101366e0
    int Func_10136800();                            // 0x10136800
    int Func_10135ba0();                            // 0x10135ba0
    int Func_10135c40(int a, int b);                // 0x10135c40

    int m_00;                       // +0x00
};

extern c_GAM_10777d28 g_10777d28;
extern int g_106b4558;
void GAM_1016ee70(c_ISKE *iske, const char *bes, const char *eqp, int c, int d, int e, int f); // 0x1016ee70
int GAM_IsAnimId_10173210(unsigned int id);                  // 0x10173210
void SC_sgf(unsigned int id, float v);              // 0x101b8c30
float SC_ggf(unsigned int id);                      // 0x101b8c80
extern c_GAM_106adef0 g_106adef0;
extern s_GAM_pickDesc *g_pickDescs[];
s_GAM_pickItem *GAM_100cd590(int id);               // 0x100cd590
extern c_GAM_10778120 g_10778120;

void GAM_PL_UpdateAll();
void GAM_PL_Func_1018ec00();                        // 0x1018ec00
c_GAM_player *GAM_PL_FindByNetId(unsigned int id);  // 0x1018ec80
void GAM_PL_ProximityCheck(s_sphere *s);            // 0x1018ecd0
void GAM_PL_Clear_24(c_GAM_PL_18 *a, s_GAM_PL_1c *b);                 // 0x1018ed80
void GAM_PL_GetPositions(c_Vector3 *out, unsigned int *count); // 0x1018edd0                            // 0x1018eaf0
int GAM_100cd610(int a, int b);                    // 0x100cd610
void GAM_HUD_1011bbc0(int a, int b, int c, int d, unsigned long color); // 0x1011bbc0

void GAM_PL_CurPlayer_1018d770();                   // 0x1018ec70
void GAM_PL_UpdateTransforms(int a);                        // 0x1018eb40
void GAM_PL_PutOnCannibalMasks();                           // 0x1018efb0
void GAM_PL_ReleaseAllWeapons();
void GAM_PL_ReleaseAnims();                                 // 0x101912e0                            // 0x1018f7e0

#endif
