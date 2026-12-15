// game.dll - players (c_GAM_player) and the player list.
#ifndef GAME_GAM_PLAYER_H
#define GAME_GAM_PLAYER_H

#include <logs.h>

#define GAM_PL_AMMO_TYPES 32

// SIZE 0x1c
struct s_GAM_PL_2d0_entry {
    void Func_10191f00();                           // 0x10191f00

    char m_key;                     // +0x00
    unsigned char _01[0x07];
    int m_08;                       // +0x08
    unsigned char _0c[0x09];
    char m_15;                      // +0x15
    unsigned char _16[0x06];
};

struct s_GAM_PL_2d0 {
    unsigned char _00[0x08];
    float m_08;                     // +0x08
    unsigned long _0c;
    float m_10;                     // +0x10
    unsigned long _14;
    unsigned int m_numEntries;      // +0x18
    s_GAM_PL_2d0_entry *m_entries;  // +0x1c

    s_GAM_PL_2d0_entry *Find(char key)
    {
        for (unsigned int i = 0; i < m_numEntries; i++) {
            if (m_entries[i].m_key == key)
                return &m_entries[i];
        }
        return NULL;
    }
};

struct s_GAM_PL_678 {
    unsigned char _000[0x24c];
    int m_24c;                      // +0x24c
    unsigned char _250[0xd8];
    unsigned int m_328;             // +0x328
    unsigned char _32c[0x8d8];
    unsigned int m_c04;             // +0xc04
};

// Weapon type (only the fields used so far).
struct s_GAM_weapDef {
    int m_00;                       // +0x00
    unsigned char _04[0x70];
    int m_type;                     // +0x74
    int m_animStyle;                // +0x78
    unsigned char _7c[0x08];
    float m_84;                     // +0x84
};

// Weapon instance held by a player (only the fields used so far).
class c_GAM_weapon {
public:
    void Func_101c69a0();                           // 0x101c69a0
    void Release();                                 // 0x101c69f0
    void Func_101c6bf0();                           // 0x101c6bf0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0

    s_GAM_weapDef *m_def;           // +0x00
    unsigned char _04[0xc4];
    int m_c8;                       // +0x0c8
    unsigned char _cc[0x2c];
    int m_f8;                       // +0x0f8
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
    void Func_10189b40(int a);                      // 0x10189b40
    void Func_1017e6e0(int a);                      // 0x1017e6e0
    void Func_1018d770();                           // 0x1018d770
    int GetAnimStyle(int from);                     // 0x1018ddb0
    void Reset_49c();                               // 0x10190a50
    void Max_b34(float v);                          // 0x101912c0

    int m_000;                      // +0x000
    int m_04;                       // +0x004
    int m_08;                       // +0x008
    int m_0c;                       // +0x00c
    int m_10;                       // +0x010
    int m_14;                       // +0x014
    int m_18;                       // +0x018
    int m_1c;                       // +0x01c
    unsigned long _20;
    int m_24;                       // +0x024
    unsigned char _028[0xa0];
    unsigned long m_c8;             // +0x0c8
    unsigned long _cc;
    c_Vector3 m_d0;                 // +0x0d0
    float m_dc;                     // +0x0dc
    float m_e0;                     // +0x0e0
    float m_e4;                     // +0x0e4
    unsigned char _e8[0x14];
    float m_fc;                     // +0x0fc
    float m_100;                    // +0x100
    float m_104;                    // +0x104
    unsigned char _108[0x1c8];
    s_GAM_PL_2d0 *m_2d0;            // +0x2d0
    unsigned char _2d4[0x38];
    int m_30c;                      // +0x30c
    int m_phase;                    // +0x310
    int m_314;                      // +0x314
    int m_318;                      // +0x318
    unsigned char m_31c;            // +0x31c
    unsigned char _31d[3];
    int m_320;                      // +0x320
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
    unsigned char _36c[0x0c];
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
    unsigned char _4a0[0x1a0];
    float m_640;                    // +0x640
    float m_644;                    // +0x644
    float m_648;                    // +0x648
    int m_64c;                      // +0x64c
    int m_650;                      // +0x650
    int m_654;                      // +0x654
    int m_658;                      // +0x658
    unsigned char _65c[0x1c];
    s_GAM_PL_678 *m_678;            // +0x678
    unsigned char _67c[0x44c];
    int m_lastWeaponType;           // +0xac8
    unsigned char _acc[0x28];
    float m_releaseTime;            // +0xaf4
    unsigned int m_releaseSlot;     // +0xaf8
    unsigned char _afc[0x38];
    float m_b34;                    // +0xb34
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
};
class c_GAM_10778120 {
public:
    int Func_10102d30();                            // 0x10102d30
};
extern c_GAM_10803618 g_10803618;
extern c_GAM_10778120 g_10778120;

void GAM_PL_UpdateAll();
void GAM_PL_Func_1018ec00();                        // 0x1018ec00
c_GAM_player *GAM_PL_FindByNetId(int id);   // 0x1018ec80
void GAM_PL_ProximityCheck(s_sphere *s);            // 0x1018ecd0
void GAM_PL_Clear_24(int a, int b);                 // 0x1018ed80
void GAM_PL_GetPositions(c_Vector3 *out, unsigned int *count); // 0x1018edd0                            // 0x1018eaf0
int GAM_100cd610(int a, int b);                    // 0x100cd610
void GAM_HUD_1011bbc0(int a, int b, int c, int d, unsigned long color); // 0x1011bbc0

void GAM_PL_CurPlayer_1018d770();                   // 0x1018ec70

#endif
