// Builds the animation phases, bone angles and placement of a player's skeleton and renders the model.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
struct s_sphere { c_Vector3 pos; float radius; };
struct s_GAM_mat44 {
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
    float m[16];
};

struct s_NOD {
    unsigned char _0[0x58];
    int m_58;                               // +0x58
};
class c_ske_skelet;
class c_SPO_Walker;

struct s_GAM_animInfo { int _00[2]; float m_fps; int m_frames; };
struct s_GAM_animW {
    float m_0;
    s_GAM_animInfo **m_4;
};
extern s_GAM_animW *g_10804014[][1005];

// One phase of the skeleton animation (SIZE 0xc).
struct s_ISKE_phase {
    s_GAM_animInfo **m_anim;
    float m_t;
    float m_w;
};
struct s_GAM_7c { int m[7]; };
struct s_GAM_2i { int a, b; };

class c_ISKE {
public:
    void SetRot(const s_GAM_mat44 &w)
    {
        s_GAM_mat44 m = w;
        m_rz = (float)asin(-m.m[1]);
        m_ry = (float)atan2(m.m[2], m.m[0]);
        m_rx = (float)atan2(m.m[9], m.m[5]);
    }

    c_ske_skelet *m_0;                      // +0x0
    unsigned char _4[0x4];
    unsigned int m_num;                     // +0x8
    s_ISKE_phase *m_ph;                     // +0xc
    c_Vector3 m_pos;                        // +0x10
    float m_rx;                             // +0x1c
    float m_ry;                             // +0x20
    float m_rz;                             // +0x24
    unsigned char _28[0x4];
    c_Vector3 *m_2c;                        // +0x2c
    c_Vector3 m_30;                         // +0x30
    float *m_ang;                           // +0x3c
    unsigned char _40[0x5c];
    void *m_9c;                             // +0x9c
    unsigned char _a0[0x4];
    float m_a4;                             // +0xa4
    int m_a8;                               // +0xa8
    float m_ac[2];                          // +0xac
    int m_b4;                               // +0xb4
    unsigned char _b8[0xa4];
    unsigned int m_15c;                     // +0x15c
    s_GAM_7c m_160[6];                      // +0x160
    unsigned char _208[0xc];
    int m_214;                              // +0x214
    int m_218;                              // +0x218
    int m_21c;                              // +0x21c
    int m_220;                              // +0x220
};

__declspec(dllimport) void BES_RenderNOD(s_NOD *n, unsigned long a);
__declspec(dllimport) void BES_RenderNOD_iske(s_NOD *n, c_ISKE *s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_SNEAK_GetSphere(void *s, unsigned long i, s_sphere *out);
__declspec(dllimport) void ISKE_SetForceLOD(c_ISKE *s, unsigned long lod);
__declspec(dllimport) void ISKE_SetWalkerAttObjs(c_ISKE *s, c_SPO_Walker *w);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *s, float dt);
__declspec(dllimport) void ISKE_Skelet_SetGlobalRotation(c_ske_skelet *s, unsigned long bone, float a, float x, float y, float z);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) void SPO_UpdateNodSPOWalker(s_NOD *n, c_SPO_Walker *w);
__declspec(dllimport) void SPO_WALKER_Teleport(c_SPO_Walker *w, c_Vector3 *pos, float a);

s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b); // 0x10033250
void ED_MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520

struct s_GAM_poseKey { int m_0; int m_4; };
struct s_GAM_poseSet {
    int _00;
    s_GAM_poseKey m_4;
    void Set(int a, int b)
    {
        s_GAM_poseKey *k = &m_4;
        k->m_0 = a;
        k->m_4 = b;
    }
};
extern s_GAM_poseSet *g_10804fb4[5];

struct s_GAM_xform { c_Vector3 m_pos; c_Vector3 m_rot; c_Vector3 m_scale; };

// World node of a vehicle.
class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsHidden();                                 // 0x100332c0

    // Inline copy of GetWorld.
    const s_GAM_mat44 &World()
    {
        if (!(m_flags & 2) && IsHidden()) {
            for (unsigned int i = 0; i < m_num; i++)
                *m_ch[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 l;
                    ED_MatFromAngles(&l, m_xf->m_rot.x, m_xf->m_rot.y, m_xf->m_rot.z, m_xf->m_scale.x, m_xf->m_scale.y,
                        m_xf->m_scale.z, m_xf->m_pos.x, m_xf->m_pos.y, m_xf->m_pos.z);
                    m_world = GAM_MatMul(m_parent->GetWorld(), l);
                } else
                    m_world = GAM_MatMul(m_parent->GetWorld(), *m_local);
            } else {
                if (m_xf)
                    ED_MatFromAngles(&m_world, m_xf->m_rot.x, m_xf->m_rot.y, m_xf->m_rot.z, m_xf->m_scale.x, m_xf->m_scale.y,
                        m_xf->m_scale.z, m_xf->m_pos.x, m_xf->m_pos.y, m_xf->m_pos.z);
                else
                    m_world = *m_local;
            }
        }
        return m_world;
    }

    c_GAM_wnode *m_parent;                  // +0x0
    unsigned int m_num;                     // +0x4
    int **m_ch;                             // +0x8
    s_GAM_mat44 m_world;                    // +0xc
    unsigned char _4c[0x10];
    s_GAM_xform *m_xf;                      // +0x5c
    unsigned char _60[0x4];
    int m_flags;                            // +0x64
    s_GAM_mat44 *m_local;                   // +0x68
};

struct s_GAM_vehObj { int _00; c_GAM_wnode *m_node; };

// Vehicle or mounted weapon (m_18 of a player).
struct s_GAM_veh {
    s_GAM_vehObj *m_0;                      // +0x0
    unsigned char _4[0x6c];
    float m_70;                             // +0x70
    float m_74;                             // +0x74
    float m_78;                             // +0x78
    float m_7c;                             // +0x7c
    unsigned char _80[0x1c];
    float m_9c;                             // +0x9c
    float m_a0;                             // +0xa0
    unsigned char _a4[0x18];
    s_GAM_animInfo **m_bc;                  // +0xbc
    s_GAM_animInfo **m_c0;                  // +0xc0
    s_GAM_animInfo **m_c4;                  // +0xc4
    unsigned char _c8[0xd8];
    float m_1a0;                            // +0x1a0
};
s_GAM_veh *GAM_MWP_FindC8(short v);                 // 0x101d0b20

// Seat of a vehicle.
struct s_GAM_seat {
    unsigned char _0[0x10];
    int m_10;                               // +0x10
    unsigned char _14[0x60];
    s_GAM_animInfo **m_anims[11];           // +0x74
    s_GAM_veh *m_mwp;                       // +0xa0
};

// SIZE 0x1c
struct s_GAM_PL_stat {
    char m_key;
    char _01[0x15];
    char m_16;                      // +0x16
    char _17[5];
};
struct s_GAM_PL_stats {
    s_GAM_PL_stat *Find(char key)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_ent[i].m_key == key)
                return &m_ent[i];
        return NULL;
    }
    void SetHealthAreaVariation(char key, char v)
    {
        s_GAM_PL_stat *e = Find(key);
        if (!e)
            COM_message("c_GAM_player_AI::SetHealthAreaVariation error");
        else
            e->m_16 = v;
    }
    unsigned char _0[0x8];
    float m_8;                              // +0x8
    unsigned char _c[0x4];
    float m_10;                             // +0x10
    unsigned char _14[0x4];
    unsigned int m_num;                     // +0x18
    s_GAM_PL_stat *m_ent;                   // +0x1c
};

struct s_GAM_pl10c {
    unsigned char _0[0x1c8];
    unsigned char m_1c8;                    // +0x1c8
};

struct s_GAM_PL_678 {
    unsigned char _0[0xc04];
    unsigned int m_c04;                     // +0xc04
    unsigned char _c08[0x1e4];
    float m_dec;                            // +0xdec
    float m_df0[2];                         // +0xdf0
};

class c_GAM_flash {
public:
    void Draw(int k);                               // 0x101ce440
    int m_00;
};
class c_GAM_weapon {
public:
    unsigned char _0[0x10];
    s_NOD *m_10;                            // +0x10
    unsigned char _14[0x50];
    c_GAM_flash m_64;                       // +0x64
};

struct s_BES_ladder {
    unsigned char _0[0xc4];
    float m_c4;                             // +0xc4
};

struct s_GAM_pose { s_GAM_animInfo **m_0; int m_4; int m_8; int _0c; };

// SIZE 0x20
struct s_GAM_layer {
    int m_flags;
    int m_grp;                      // +0x04
    int m_anim;                     // +0x08
    float m_t;                      // +0x0c
    float m_10;
    float m_14;
    float m_w;                      // +0x18
    float m_speed;
};
// SIZE 0x10
struct s_GAM_animAdd { s_GAM_animInfo **m_anim; float m_t; float m_8; float m_c; };
// SIZE 0x20
struct s_GAM_animEx {
    s_GAM_animInfo **m_anim;
    int _04;
    float m_t;                      // +0x08
    int _0c[2];
    float m_w;                      // +0x14
    int _18[2];
};
// Bone angle offset (SIZE 0x1c).
struct s_GAM_boneAdd { int m_bone; float m_v; int _08[5]; };


class c_GAM_player;
extern int g_1020da7c;
extern int g_107776d0;
extern float g_10777714;
extern int g_10778fd4;
extern int g_10779068;
extern int g_1077907c;
extern c_GAM_player *g_1080d458;

class c_GAM_poseP {                             // c_GAM_player +0x14
public:
    int GetPose(int *ids, float *w);                // 0x1017df30
};
class c_GAM_player {
public:
    void Func_1018a2b0(int a);
    int CheckLod(int *out);                         // 0x10179550
    void UpdateStats();                             // 0x1018d170
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0

    c_GAM_weapon *EnsureWeapon()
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
    void SetPoses()
    {
        for (unsigned int j = 0; j < 5; j++)
            if (m_a1c[j].m_0)
                g_10804fb4[j]->Set((int)m_a1c[j].m_0, m_a1c[j].m_8);
    }
    // Second phase that leans the gunner of a mounted weapon.
    void SetPhase1(s_GAM_animInfo **an, float w)
    {
        m_378->m_ph[1].m_anim = an;
        m_378->m_ph[1].m_t = m_378->m_ph[0].m_t;
        m_378->m_ph[1].m_w = w;
        m_378->m_num = 2;
    }
    void SetMwpPhase0(s_GAM_veh *w, s_GAM_animInfo **an)
    {
        m_378->m_ph[0].m_anim = an;
        m_378->m_ph[0].m_t = (w->m_a0 - w->m_70) / (w->m_74 - w->m_70) *
            ((float)(unsigned int)((*m_378->m_ph[0].m_anim)->m_frames - 1) / (*m_378->m_ph[0].m_anim)->m_fps);
    }
    void SetMwpPhases(s_GAM_veh *w)
    {
        SetMwpPhase0(w, w->m_c0);
        if (w->m_9c > 0.0f && w->m_c4) {
            float f = w->m_9c / w->m_7c;
            if (f > 1.0f)
                f = 1.0f;
            SetPhase1(w->m_c4, f);
        } else if (w->m_9c < 0.0f && w->m_bc) {
            float f = w->m_9c / w->m_78;
            if (f > 1.0f)
                f = 1.0f;
            SetPhase1(w->m_bc, f);
        } else
            m_378->m_num = 1;
    }

    unsigned char _0[0x4];
    int m_4;                                // +0x4
    unsigned char _8[0xc];
    int m_14;                               // +0x14
    s_GAM_veh *m_18;                        // +0x18
    s_GAM_seat *m_1c;                       // +0x1c
    int m_20;                               // +0x20
    float m_24;                             // +0x24
    unsigned char _28[0x38];
    int m_60;                               // +0x60
    int m_64;                               // +0x64
    float m_68;                             // +0x68
    unsigned char _6c[0x18];
    s_GAM_animInfo **m_84;                  // +0x84
    unsigned char _88[0x40];
    int m_c8;                               // +0xc8
    unsigned char _cc[0x4];
    c_Vector3 m_d0;                         // +0xd0
    unsigned char _dc[0x18];
    float m_f4;                             // +0xf4
    float m_f8;                             // +0xf8
    float m_fc;                             // +0xfc
    float m_100;                            // +0x100
    float m_104;                            // +0x104
    unsigned char _108[0x4];
    s_GAM_pl10c *m_10c;                     // +0x10c
    unsigned char _110[0x1c0];
    s_GAM_PL_stats *m_2d0;                  // +0x2d0
    unsigned char _2d4[0x34];
    void *m_308;                            // +0x308
    unsigned char _30c[0x1c];
    float m_328;                            // +0x328
    unsigned char _32c[0x40];
    s_NOD *m_36c;                           // +0x36c
    unsigned char _370[0x8];
    c_ISKE *m_378;                          // +0x378
    unsigned char _37c[0xcc];
    c_GAM_weapon *m_448;                    // +0x448
    unsigned char _44c[0x60];
    c_Vector3 m_4ac;                        // +0x4ac
    void *m_ik;                             // +0x4b8
    unsigned char _4bc[0x4];
    s_GAM_animEx m_4c0[2];                  // +0x4c0
    unsigned int m_numL;                    // +0x500
    s_GAM_layer m_l[6];                     // +0x504
    unsigned int m_numAdd;                  // +0x5c4
    s_GAM_animAdd m_add[4];                 // +0x5c8
    int m_608;                              // +0x608
    unsigned char _60c[0xc];
    int m_618;                              // +0x618
    int m_61c;                              // +0x61c
    float m_620;                            // +0x620
    float m_624;                            // +0x624
    unsigned char _628[0x8];
    float m_630;                            // +0x630
    float m_634;                            // +0x634
    unsigned char _638[0x40];
    s_GAM_PL_678 *m_678;                    // +0x678
    unsigned char _67c[0x1c];
    int m_698;                              // +0x698
    unsigned char _69c[0x8];
    int m_6a4;                              // +0x6a4
    unsigned char _6a8[0xe8];
    float m_790;                            // +0x790
    unsigned char _794[0x8];
    int m_79c;                              // +0x79c
    unsigned int m_7a0;                     // +0x7a0
    s_GAM_7c m_7a4[6];                      // +0x7a4
    unsigned char _84c[0x17c];
    char m_9c8;                             // +0x9c8
    unsigned char _9c9[0x7];
    char m_9d0;                             // +0x9d0
    unsigned char _9d1[0x4b];
    s_GAM_pose m_a1c[4];                    // +0xa1c
    s_GAM_animInfo **m_a5c;                 // +0xa5c
    unsigned char _a60[0x4];
    int m_a64;                              // +0xa64
    int m_a68;                              // +0xa68
    float m_a6c;                            // +0xa6c
    unsigned char _a70[0x14];
    int m_a84;                              // +0xa84
    unsigned char _a88[0x48];
    int m_ad0;                              // +0xad0
    unsigned char _ad4[0x4];
    int m_ad8;                              // +0xad8
    unsigned char _adc[0x4];
    float m_ae0;                            // +0xae0
    float m_ae4;                            // +0xae4
    unsigned char _ae8[0x20];
    s_BES_ladder *m_b08;                    // +0xb08
    int m_b0c;                              // +0xb0c
    unsigned char _b10[0x18];
    float m_b28;                            // +0xb28
    unsigned char _b2c[0x4c];
    int m_b78;                              // +0xb78
    int m_b7c;                              // +0xb7c
    unsigned char _b80[0x14];
    s_GAM_boneAdd m_b94[6];                 // +0xb94
    unsigned char _c3c[0x24];
    c_SPO_Walker *m_c60;                    // +0xc60
    unsigned char _c64[0x18];
    c_Vector3 m_c7c;                        // +0xc7c
    c_Vector3 m_c88;                        // +0xc88
    c_Vector3 m_c94;                        // +0xc94
};

// STUB: GAME 0x1018a2b0 complete; matrix temporaries take more stack than in the original (frame 0x198, not 0x114), equal tails merged differently
void c_GAM_player::Func_1018a2b0(int a)
{
    int moving = 0;
    int fixed;
    int onMwp;
    float rz;
    c_Vector3 sn[3];
    unsigned int i;
    c_GAM_weapon *wp;

    if (!(~m_c8 & 0x2000))
        return;
    fixed = 0;
    onMwp = 0;
    if (m_d0.x == 0.0f && m_d0.y == 0.0f)
        return;
    if (!m_36c)
        return;
    if (m_ik) {
        if (a & 1)
            return;
        if (!g_10778fd4)
            return;
        c_GAM_weapon *w = EnsureWeapon();
        if (w)
            w->m_64.Draw(1);
        BES_RenderNOD_iske(m_36c, m_378);
        return;
    }
    if (m_378) {
    SetPoses();
    UpdateStats();

    if (g_1020da7c != 2 && m_10c->m_1c8 && m_2d0->m_8 > -m_2d0->m_10) {
        s_GAM_veh *w = GAM_MWP_FindC8(m_10c->m_1c8);
        if (!w || !w->m_c0)
            goto move;
        onMwp = 1;
        SetMwpPhases(w);
    } else if (m_14 == 1 && m_1c->m_anims[0]) {
        unsigned int n;
        float t;
        int id[4];
        float w[4];
        m_f8 = 0.0f;
        m_f4 = 0.0f;
        t = 0.0f;
        if (m_2d0->m_8 > 0.0f) {
            n = ((c_GAM_poseP *)&m_14)->GetPose(id, w);
            if (m_1c->m_10 == 1) {
                id[0] = 0;
                fixed = 1;
                t = (float)(unsigned int)((*m_1c->m_anims[0])->m_frames - 1) / (*m_1c->m_anims[0])->m_fps *
                    (0.5f + 0.5f * m_18->m_1a0);
            }
        } else {
            n = 1;
            id[0] = 9;
            w[0] = 1.0f;
        }
        for (i = 0; i < n; i++) {
            m_378->m_ph[i].m_anim = m_1c->m_anims[id[i]];
            m_378->m_ph[i].m_w = w[i];
            m_378->m_ph[i].m_t = t;
            if (!m_378->m_ph[i].m_anim)
                m_378->m_ph[i].m_anim = m_1c->m_anims[0];
        }
        m_378->m_num = n;
    } else if (m_14 == 2 && m_1c->m_anims[0]) {
        unsigned int n;
        float w[4];
        int id[4];
        if (m_2d0->m_8 > 0.0f)
            n = ((c_GAM_poseP *)&m_14)->GetPose(id, w);
        else {
            n = 1;
            id[0] = 9;
            w[0] = 1.0f;
        }
        for (i = 0; i < n; i++) {
            m_378->m_ph[i].m_anim = m_1c->m_anims[id[i]];
            if (!m_378->m_ph[i].m_anim)
                m_378->m_ph[i].m_anim = m_1c->m_anims[0];
            m_378->m_ph[i].m_w = w[i];
            if (n == 1)
                m_378->m_ph[i].m_t = m_24;
            else
                m_378->m_ph[i].m_t = 0.0f;
        }
        m_378->m_num = n;
    } else if (m_14 == 4 && m_18->m_c0) {
        SetMwpPhases(m_18);
    } else if (m_14 == 3) {
        m_378->m_num = 1;
        fixed = 1;
        switch (m_20) {
        case 2:
            m_378->m_ph[0].m_anim = m_1c->m_anims[1];
            m_378->m_ph[0].m_t = m_24;
            break;
        case 1: {
            s_GAM_seat *s = m_1c;
            s_GAM_veh *w = s->m_mwp;
            if (w && s->m_anims[4]) {
                fixed = 0;
                SetMwpPhase0(w, s->m_anims[4]);
                if (w->m_9c > 0.0f && s->m_anims[5]) {
                    float f = w->m_9c / w->m_7c;
                    if (f > 1.0f)
                        f = 1.0f;
                    SetPhase1(s->m_anims[5], f);
                } else if (w->m_9c < 0.0f && s->m_anims[3]) {
                    float f = w->m_9c / w->m_78;
                    if (f > 1.0f)
                        f = 1.0f;
                    SetPhase1(s->m_anims[3], f);
                }
            } else {
                m_378->m_ph[0].m_anim = s->m_anims[2];
                m_378->m_ph[0].m_t = m_24;
            }
            break;
        }
        case 0:
            m_378->m_ph[0].m_anim = m_1c->m_anims[0];
            m_378->m_ph[0].m_t = m_24;
            break;
        }
        m_378->m_ph[0].m_w = 1.0f;
    } else if (m_60 && m_64 == 1) {
        m_378->m_num = 1;
        m_378->m_ph[0].m_anim = m_84;
        m_378->m_ph[0].m_t = m_68;
        m_378->m_ph[0].m_w = 1.0f;
    } else if (m_a68 != -1) {
        m_378->m_num = 1;
        m_378->m_ph[0].m_anim = m_a1c[m_a68].m_0;
        m_378->m_ph[0].m_t = m_a6c;
        m_378->m_ph[0].m_w = 1.0f;
    } else {
    move:
        moving = 1;
        for (i = 0; i < m_numL; i++) {
            m_378->m_ph[i].m_anim = g_10804014[m_l[i].m_grp][m_l[i].m_anim]->m_4;
            if (!m_378->m_ph[i].m_anim) {
                m_378->m_ph[i].m_anim = g_10804014[0][0]->m_4;
                m_378->m_ph[i].m_t = 0.0f;
                break;
            }
            switch (g_10779068) {
            case 0:
                m_378->m_ph[i].m_t = m_l[i].m_t;
                break;
            case 1:
                m_378->m_ph[i].m_t = 0.0f;
                break;
            }
            if (i == 0)
                m_378->m_ph[0].m_w = 1.0f;
            else
                m_378->m_ph[i].m_w = m_l[i].m_w;
        }
        m_378->m_num = m_numL;
        if (m_2d0->m_8 > 0.0f) {
            if (m_608 && m_620 != 0.0f) {
                m_378->m_ph[m_378->m_num].m_anim = g_10804014[m_618][m_61c]->m_4;
                m_378->m_ph[m_378->m_num].m_t = m_620;
                m_378->m_ph[m_378->m_num].m_w = m_624;
                m_378->m_num++;
            }
            for (i = 0; i < m_numAdd; i++) {
                m_378->m_ph[m_378->m_num].m_anim = m_add[i].m_anim;
                m_378->m_ph[m_378->m_num].m_t = m_add[i].m_t;
                m_378->m_ph[m_378->m_num].m_w = 1.0f;
                m_378->m_num++;
            }
            if (m_ad0 && m_ae4 > 0.0f) {
                m_378->m_ph[m_378->m_num].m_anim = g_10804014[0][m_ad8]->m_4;
                m_378->m_ph[m_378->m_num].m_t = m_ae0;
                m_378->m_ph[m_378->m_num].m_w = m_ae4;
                m_378->m_num++;
            }
        }
        for (i = 0; i < 2; i++) {
            if (m_4c0[i].m_anim) {
                m_378->m_ph[m_378->m_num].m_anim = m_4c0[i].m_anim;
                m_378->m_ph[m_378->m_num].m_t = m_4c0[i].m_t;
                m_378->m_ph[m_378->m_num].m_w = m_4c0[i].m_w;
                moving = 0;
                m_378->m_num++;
            }
        }
    }

    if (!m_378->m_num) {
        m_378->m_num = 1;
        m_378->m_ph[0].m_anim = g_10804014[0][0]->m_4;
        m_378->m_ph[0].m_t = 0.0f;
        m_378->m_ph[0].m_w = 1.0f;
    }
    if (m_2d0->m_8 > 0.0f && m_60 && !m_64) {
        m_378->m_ph[m_378->m_num].m_anim = m_84;
        m_378->m_ph[m_378->m_num].m_t = 0.0f;
        m_378->m_ph[m_378->m_num].m_w = m_68 * 5.0f;
        m_378->m_num++;
    }

    m_378->m_pos = m_d0;
    switch (m_14) {
    default:
        switch (m_b0c) {
        case 4:
        case 5:
        case 6:
            m_378->m_rx = m_b08->m_c4;
            break;
        case 2:
        case 3:
            m_378->m_rx = m_b28;
            break;
        default:
            m_378->m_rx = 0.0f;
            break;
        }
        m_378->m_ry = 0.0f;
        m_378->m_rz = m_634 + m_104;
        break;
    case 3: {
        const s_GAM_mat44 &w = m_18->m_0->m_node->World();
        m_378->SetRot(w);
        break;
    }
    case 2:
        m_378->SetRot(m_18->m_0->m_node->GetWorld());
        break;
    case 1:
        m_378->SetRot(m_18->m_0->m_node->GetWorld());
        break;
    }
    if (!(m_2d0->m_8 > 0.0f)) {
        m_100 = m_104 = m_fc;
        m_f8 = 0.0f;
        m_630 = 0.0f;
    }

    {
        float k = (2.0f - m_328) * 0.5f;
        memset(m_378->m_ang, 0, 0x150);
        float p = m_f8;
        if (p < -0.8f)
            p = -0.8f;
        p *= k;
        m_378->m_ang[33] = -p;
        m_378->m_ang[66] = 0.0f;
        p -= m_f4;
        if (p < -0.2f)
            p = -0.2f;
        m_378->m_ang[69] = p;
        float d = m_100 - m_104;
        rz = m_630 + d * 0.7f;
        m_378->m_ang[68] += d * 0.3f;
        m_378->m_ang[71] += m_fc - m_100;
    }
    if (m_678) {
        *(s_GAM_2i *)m_378->m_ac = *(s_GAM_2i *)m_678->m_df0;
        m_378->m_a8 = 1;
        if (!(m_678->m_dec > 0.0f) && moving) {
            m_378->m_ang[71] += m_378->m_ac[0] * 0.5f;
            rz += m_378->m_ac[0] * 0.2f;
        }
    }
    if (!m_14) {
        for (i = 0; i < 6; i++)
            if (m_b94[i].m_v != 0.0f)
                m_378->m_ang[m_b94[i].m_bone] += m_b94[i].m_v;
    }
    ISKE_SetForceLOD(m_378, g_1077907c == 0 ? -1 : g_1077907c - 1);
    if (m_6a4) {
        if (m_6a4 == -1) {
            m_6a4 = 0;
            m_698 = 0;
        }
        m_378->m_9c = &m_698;
    } else
        m_378->m_9c = NULL;

    if (m_308) {
        s_sphere s;
        COM_SNEAK_GetSphere(m_308, 0, &s);
        sn[0] = s.pos;
        COM_SNEAK_GetSphere(m_308, 1, &s);
        sn[1] = s.pos;
        COM_SNEAK_GetSphere(m_308, 2, &s);
        sn[2] = s.pos;
        m_378->m_2c = sn;
        m_378->m_30 = m_4ac;
    } else if (m_328 == 2.0f && (m_4 == 4 || m_4 == 2)) {
        sn[0] = V_Add(m_d0, m_c7c);
        sn[2] = V_Add(m_d0, m_c88);
        sn[1] = m_d0;
        m_378->m_30 = m_c94;
        m_378->m_2c = sn;
    } else
        m_378->m_2c = NULL;
    if (m_a84)
        m_378->m_a4 = 1.0f;
    else
        m_378->m_a4 = m_790;
    m_378->m_b4 = m_79c;
    m_378->m_218 = m_b78;
    m_378->m_21c = m_b7c;
    m_378->m_15c = m_7a0;
    for (i = 0; i < m_7a0; i++)
        m_378->m_160[i] = m_7a4[i];

    if (m_378->m_num > 10)
        COM_message("this->iske->phases>GAM_PL_ISKE_ALLOC_PHASES");
    ISKE_Skelet_SetGlobalRotation(m_378->m_0, 11, rz, 0.0f, 0.0f, 1.0f);
    ISKE_Skelet_Set(m_378, g_10777714);
    if (m_c60) {
        c_Vector3 p;
        if (!SKE_GetBoneEndLoc(m_378->m_0, 0, &p))
            COM_message("c_GAM_player::B_HIPS failed");
        else {
            SPO_WALKER_Teleport(m_c60, &p, 1.0f);
            SPO_UpdateNodSPOWalker(m_36c, m_c60);
            COM_EXCP_SetProc(0, 0x156d2b1c);
            ISKE_SetWalkerAttObjs(m_378, m_c60);
        }
    }
    m_2d0->SetHealthAreaVariation(2, m_9c8);
    m_2d0->SetHealthAreaVariation(3, m_9d0);

    m_378->m_220 = fixed && this == g_1080d458 && (a & 1) && !g_107776d0 ? 1 : 0;
    if ((a & 1) && !fixed && !g_107776d0)
        return;
    if (!g_10778fd4)
        return;
    if (!CheckLod(&m_378->m_214))
        return;
    wp = EnsureWeapon();
    if (wp) {
        wp->m_64.Draw(1);
        if (EnsureWeapon()->m_10) {
            if (!(m_c8 & 0x400) && !onMwp)
                EnsureWeapon()->m_10->m_58 &= ~0x8000;
            else
                EnsureWeapon()->m_10->m_58 |= 0x8000;
        }
    }
    BES_RenderNOD_iske(m_36c, m_378);
    } else if (g_10778fd4)
        BES_RenderNOD(m_36c, 0);
}
