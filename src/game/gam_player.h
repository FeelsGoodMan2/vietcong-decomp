// game.dll - players (c_GAM_player) and the player list.
#ifndef GAME_GAM_PLAYER_H
#define GAME_GAM_PLAYER_H

#include <logs.h>

#define GAM_PL_AMMO_TYPES 32

// Animation set of a player (only the fields used so far).
struct s_GAM_PL_anims {
    unsigned char _00[0x78];
    int m_animStyle;                // +0x78
};

struct s_GAM_PL_animRef {
    s_GAM_PL_anims *m_anims;        // +0x00
};

// Collision helper of a player (only the fields used so far).
struct s_GAM_PL_col {
    unsigned char _00[0x40];
    c_ISKE_COL *m_iskeCol;          // +0x40
};

struct s_GAM_PL_2d0 {
    unsigned char _00[0x08];
    float m_08;                     // +0x08
    unsigned long _0c;
    float m_10;                     // +0x10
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
    void Func_1018d770();                           // 0x1018d770
    int GetAnimStyle(int from);                     // 0x1018ddb0
    void Reset_49c();                               // 0x10190a50
    void Max_b34(float v);                          // 0x101912c0

    unsigned char _000[0xd0];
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
    unsigned char _2d4[0x3c];
    int m_phase;                    // +0x310
    unsigned char _314[0x14];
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
    s_GAM_PL_col *m_col;            // +0x378
    unsigned char _37c[0xcc];
    s_GAM_PL_animRef *m_animRef;    // +0x448
    unsigned char _44c[0x08];
    short m_ammo[GAM_PL_AMMO_TYPES]; // +0x454
    unsigned char _494[0x08];
    s_GAM_PL_49c *m_49c;            // +0x49c
    unsigned char _4a0[0x694];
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

void GAM_PL_CurPlayer_1018d770();                   // 0x1018ec70

#endif
