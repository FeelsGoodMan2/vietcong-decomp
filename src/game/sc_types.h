// Structures passed between level scripts and game.dll (SC_* functions).
// Names and layout follow Pterodon's scripting interface. Include after c_Vector3 is defined.
#ifndef SC_TYPES_H
#define SC_TYPES_H

struct s_SC_P_getinfo {
    float cur_hp, max_hp;
    unsigned int side;
    unsigned int group;
    unsigned int member_id;
};

struct s_SC_P_CreateEqp {
    char *bes;
    char *eqp;
};

struct s_SC_P_Create {
    unsigned int type;              // +0x00
    unsigned int side;
    unsigned int group;
    unsigned int member_id;
    unsigned int name_nr;           // +0x10
    unsigned int debrief_group;
    char *inifile;
    void *recover_pos;
    char *icon_name;                // +0x20
    unsigned int flags;
    int weap_knife;                 // +0x28
    int weap_pistol;
    int weap_main1;
    int weap_main2;
    int weap_slot1;
    int weap_slot6;
    int weap_slot7;
    int weap_slot8;
    int weap_slot9;
    int weap_slot10;
    unsigned int force_sel_slot;    // +0x50
    unsigned int eqps;
    s_SC_P_CreateEqp *eqp;
    // followed by the arrays of valid head and body models
};

struct s_SC_P_intel {
    int intel[10];
};

struct s_SC_OBJ_dynamic {
    c_Vector3 velocity;
    float rot_speed;
    c_Vector3 rot_axis;
};

struct s_SC_NOD_transform {
    c_Vector3 loc;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_SC_systime {
    int hours;
    int minutes;
    int seconds;
    int msec;
};

struct s_SC_light {
    float r, g, b;
    float rad;
    c_Vector3 pos;
    float time;
    int decrease_radius;
};

struct s_SC_BombInfo {
    unsigned int chats[9];
    unsigned int radistmarks;
    unsigned int radiomarks;
};

struct s_SC_MissionSave {
    unsigned int savename_id;
    unsigned int description_id;
    int disable_info;
};

struct s_SC_DebriefInfo {
    float missionTime;
    int difficulty;
    int missionStatus;
    int SF;                         // killed, by kind
    int LLDB;
    int CIDG;
    int Heli;
    int Jeep;
    int VC;
    int Gaz;
    int Boobytrap;                  // found
    int Caches;
    int Tunnels;
    int Facilities;
    int Intelligence;
    int Bangs;                      // team members lost
    int Defort;
    int Hornster;
    int Nhut;
    int Bronson;
    int Crocker;
};

struct s_SC_MP_hud {
    unsigned int title;
    int use_sides;
    int disableUSside;
    int disableVCside;
    unsigned int side_name[2];
    unsigned int side_color[2];
    unsigned int pl_mask;
    unsigned int side_mask;
    unsigned int sort_by[5];
};

struct s_SC_MP_SRV_settings {
    unsigned int coop_respawn_time;
    unsigned int coop_respawn_limit;
    unsigned int dm_weap_resp_time;
    unsigned int atg_class_limit[6];
};

struct s_SC_MP_EnumPlayers {
    void *id;                       // player handle
    int side;
    int status;
    char *name;
};

#endif
