// Weapon definition record, filled by the weapon file parser (0x101c2b20). Field names follow the commands of the
// weapon files (weap.txt, `w_*, `w_b_*, `m_*). Include after <windows.h>; angles are kept in radians.
#ifndef GAM_WEAPDEF_H
#define GAM_WEAPDEF_H

struct s_NOD;
struct s_GAM_anim;
class c_ske_stream;

struct s_WEAP_accur {               // w_b_accur_*
    float m_max;
    float m_min;
    float m_absMax;                 // not given for run, walk and aimmove
    float m_time;                   // from max to absolute max
};

struct s_WEAP_force {               // w_b_shot_force_*
    float m_x;
    float m_y;
    float m_invTime;                // 1 / time
    float m_aimX;
    float m_aimY;
    float m_aimInvTime;
};

struct s_WEAP_shot {                // w_b_shot, 0xa4 bytes
    float m_phase;
    int m_missile;
    float m_spread;
    int m_snd;                      // w_b_shot_snd
    int m_sndRev;                   // w_b_shot_snd_rev
    float m_flash;                  // w_b_shot_flash, default 0.05
    float m_lightR, m_lightG, m_lightB;             // w_b_shot_light
    float m_lightRadius, m_lightRadiusRnd;
    float m_lightConst, m_lightConstRnd;
    float m_lightLinear, m_lightLinearRnd;
    float m_lightTime, m_lightTimeRnd;
    s_WEAP_force m_forceStand;      // +0x44
    s_WEAP_force m_forceCrouch;     // +0x5c
    s_WEAP_force m_forceLie;        // +0x74
    s_WEAP_force m_forceMove;       // +0x8c
};

struct s_WEAP_aiUse {               // w_b_ai_use
    float m_minDist;
    float m_maxDist;
    float m_firstAimTime;
    float m_shootTime;
    float m_pauseTime;
    int m_shootings;
};

enum {
    WEAP_BF_CONTFIRE = 1,           // w_b_new
    WEAP_BF_DANGER = 2,             // w_b_heardist
    WEAP_BF_AGRESSIVE = 4
};

struct s_WEAP_batch {               // w_b_new, 0xc4 bytes
    int m_flags;
    int m_descId;
    float m_perSec;                 // w_b_repeat
    float m_fullRepeatTime;
    short m_magazine;               // w_b_magazine
    short m_ammos;
    int m_snd;                      // w_b_snd
    float m_hearDist;               // w_b_heardist
    s_WEAP_accur m_run;             // +0x1c
    s_WEAP_accur m_walk;
    s_WEAP_accur m_stand;
    s_WEAP_accur m_crouch;
    s_WEAP_accur m_lie;
    s_WEAP_accur m_aimMove;
    s_WEAP_accur m_aimStand;
    s_WEAP_accur m_aimCrouch;
    s_WEAP_accur m_aimLie;
    float m_fireChng;               // +0xac
    float m_timeChng;
    unsigned int m_shotNum;         // +0xb4
    s_WEAP_shot *m_shots;
    unsigned int m_aiUseNum;        // +0xbc
    s_WEAP_aiUse *m_aiUse;
};

struct s_WEAP_mag {                 // w_magazine, 0x34 bytes
    short m_size;
    short m_ammoType;
    float m_reloadTime;
    int m_reloadNum;                // w_mag_reload
    float m_reloadAt[8];
    char m_reloadCnt[8];            // 0 = all
};

struct s_WEAP_bayonet {             // w_bayonet, 0xd4 bytes
    float m_setTime;
    float m_removeTime;
    float m_showTime;
    float m_hideTime;
    s_WEAP_batch m_batch;           // w_b_new_bayonet
};

enum {
    WEAP_F_USED = 1,                // set by w_new
    WEAP_F_NOWATER = 2,             // w_use
    WEAP_F_NOAIMSLOW = 4,
    WEAP_F_MP_NODROP = 8,           // w_mp
    WEAP_F_MP_NOSELECT = 0x10,
    WEAP_F_MP_NOSPECEQP = 0x20
};

struct s_WEAP_def {                 // w_new, 0x260 bytes
    int m_id;
    int m_nameNr;
    int m_descId;
    char m_model[0x14];             // w_model
    void *m_20;                     // allocated, freed with the record
    char m_eqpBes[0x28];            // w_eqp
    char m_eqpName[0x28];
    int m_item;                     // w_item, 0 = weapon
    unsigned int m_animGroup;       // w_animgroup, 0 = A
    int m_flags;
    float m_aimRotSpeed;            // w_ext
    float m_aimZoom;
    float m_slowdown;               // stored divided by 1234
    float m_obstacle;               // w_obstacle, default 0.7
    int m_noReloadInMiddle;         // w_ext
    char m_slot[0x14];              // w_slot, 1 where the weapon fits
    s_WEAP_mag m_mag[2];            // +0xa8
    unsigned int m_batchNum;        // +0x110
    s_WEAP_batch *m_batches;
    float m_swingSize[3];           // w_aimswing: stand, crouch, lie
    float m_swingTime[3];
    float m_swingFullTime;
    int m_hudIsWeapon;              // w_hud
    int m_hudMagIcon;
    int m_hudAmmoIcon;
    int m_hudCross;
    int m_pickInfo[3];              // w_pickinfo
    s_NOD *m_nod150;                // +0x150, scenes loaded for the weapon
    void *m_154;
    s_NOD *m_nod158;
    void *m_15c;
    s_NOD *m_nod160;
    void *m_164;
    s_NOD *m_nod168;
    int m_16c;
    int m_script;                   // +0x170
    int m_174;
    c_ske_stream *m_178[33];
    s_GAM_anim *m_anim3pv[16];      // +0x1fc, by stance; 10-15 bayonet on / off
    void *m_23c;
    float m_flashRot;               // w_flashrot
    float m_reloadHearDist;         // w_reload_signal
    float m_reloadHearTime;
    float m_aiPistolDist;           // w_use
    int m_tracerInterval;           // w_tracer
    int m_tracerColor;              // 0xrrggbb
    float m_tracerAlpha;
    s_WEAP_bayonet *m_bayonet;      // +0x25c
};

struct s_WEAP_missile {             // m_new, 0x5c bytes
    char m_model[0x14];             // m_model
    float m_damage;                 // m_damage
    float m_distMult;
    float m_pruraz;                 // what is left behind a vest or helmet
    float m_explodeHp;              // m_explode
    float m_explodeRad;
    float m_timeLimit;              // m_timelimit
    float m_range;                  // m_fly
    float m_speed;                  // 0 = instant
    int m_specType;                 // m_spectype
    int m_dropExt;                  // m_dropext
    float m_lineWidth;              // m_line
    float m_lineTime;
    float m_lineAlpha;
    int m_lineColor;                // 0xrrggbb
    int m_group;                    // m_group
    int m_piercing;                 // m_piercing
    float m_weight;                 // m_weight, default 0.005
    s_NOD *m_nod;
};

struct s_WEAP_ammoType {            // a_ammotype
    short m_nameNr;
    short m_max;
};

#endif
