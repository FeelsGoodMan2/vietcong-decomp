// Swarm 79, part 5: tick of an AI player: timers, orders, following waypoints, shooting.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

class c_Vector2;
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }
inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return z * z + y * y + x * x;
}
inline float V_Dist(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return (float)sqrt(z * z + y * y + x * x);
}
inline void V_Norm(c_Vector3 *a)
{
    float l = (float)sqrt(a->z * a->z + a->y * a->y + a->x * a->x);
    if (l > 0.0f) {
        l = 1.0f / l;
        a->x *= l;
        a->y *= l;
        a->z *= l;
    }
}

struct s_COM_wp_blocker;
class c_ske_skelet;
class c_COM_Car;
class c_COM_Heli;
class c_GAM_player;
struct s_COM_Car_Entry {            // seat of a vehicle
    int m_0;
    c_GAM_player *m_4;
    int _8[9];
    float m_2c;                     // +0x2c radius, squared
};
struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int m_0[3];
    s_GAM_matrix m_c;               // +0xc
};
c_Vector3 GAM_Dehomogenize(const s_GAM_matrix *m);  // 0x100499d0
struct s_GAM_wpEnt { int m_0; c_GAM_wnode *m_4; };
class c_COM_WP {
public:
    c_Vector3 *Pos()
    {
        if (m_c & 4) {              // attached to a moving object
            s_GAM_matrix m;
            c_GAM_wnode *n = m_14->m_4;
            n->GetWorld(&m);
            m_0 = GAM_Dehomogenize(&n->m_c);
            m_c &= ~4;
        }
        return &m_0;
    }
    c_Vector3 m_0;
    unsigned int m_c;
    int m_10;
    s_GAM_wpEnt *m_14;
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lev, char *fmt, ...);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) int REN_sphere_visible(c_Vector3 *v, float r);
__declspec(dllimport) int COM_WP_Blockers_CollideLine(c_Vector3 *a, c_Vector3 *b, unsigned long n, s_COM_wp_blocker *w);
__declspec(dllimport) void COM_WP_GetPos(short id, c_Vector3 *v);
__declspec(dllimport) unsigned long COM_WP_GetFlags(short id);
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);
__declspec(dllimport) short COM_WAY_GetNearestVisible(c_Vector3 *p, int a);
__declspec(dllimport) unsigned long COM_WAY_Search(c_Vector3 *a, c_Vector3 *b, short *w, int *n);
__declspec(dllimport) int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r);
__declspec(dllimport) s_COM_Car_Entry *COM_CAR_GetWorldEntryPos(c_COM_Car *c, unsigned long i, c_Vector3 *v);
__declspec(dllimport) s_COM_Car_Entry *COM_HELI_GetWorldEntryPos(c_COM_Heli *c, unsigned long i, c_Vector3 *v);

int GAM_CanWalkTo(c_Vector2 *a, c_Vector2 *b, unsigned long n, s_COM_wp_blocker *w); // 0x101921a0
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

struct s_GAM_weapDef {
    int _0[0x1d];
    int m_74;                       // +0x74 kind
    int _78[0xc];
    unsigned short _a8, m_aa;       // +0xaa ammunition
};
class c_GAM_weapon {
public:
    s_GAM_weapDef *m_0;
    int _4[0xf];
    float m_40;                     // +0x40 time to the next shot
};
struct s_GAM_life { int _0[2]; float m_8; int _c; float m_10; };
struct s_GAM_iske { c_ske_skelet *m_0; };
struct s_GAM_10c { int _0[10]; char m_28[4]; };
class c_GAM_aiS;
class c_GAM_player {
public:
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void EnterCar(void *h, s_COM_Car_Entry *s);     // 0x1017cc80
    void EnterHeli(void *h, s_COM_Car_Entry *s, int a); // 0x1017d1d0
    int AddAmmo(short type, int count);             // 0x10188310
    void RemoveWeapon(c_GAM_weapon *w);             // 0x1018d4a0
    s_GAM_weapDef *EnsureWeaponDef();               // 0x1018d570
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int Teleport(c_Vector3 *pos);                   // 0x101b5540
    __forceinline c_GAM_weapon *GetWeapon();
    int SameId(c_GAM_player *p) { return m_8 == p->m_8 && m_c == p->m_c; }
    int m_0;
    int m_4;
    int m_8, m_c;                   // side, group
    int _10;
    int m_14;                       // +0x14 vehicle kind
    int _18[0x2c];
    unsigned int m_c8, m_cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0xc];
    s_GAM_10c *m_10c;               // +0x10c
    int _110[0x70];
    s_GAM_life *m_2d0;              // +0x2d0
    int _2d4[0x19];
    unsigned int m_338;
    int _33c[0xf];
    s_GAM_iske *m_378;
    int _37c[0x26];
    c_GAM_weapon *m_414;            // +0x414 medikit
    int _418[0xc];
    c_GAM_weapon *m_448;
    int _44c[0x8b];
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0x3b];
    float m_768, m_76c;
    int _770[0x3b];
    float m_85c;                    // +0x85c
    int _860[0x96];
    float m_ab8;                    // +0xab8
    int _abc[0x1f];
    float m_b38;                    // +0xb38
};
extern c_GAM_player *g_1080d458;

struct s_GAM_e920 { int _0[3]; unsigned int m_c; c_GAM_player **m_10; };
struct s_GAM_ent920 { int _0[5]; c_GAM_player *m_14; int _18[0x1cd]; int m_74c; };
class c_GAM_follow {
public:
    c_GAM_player *GetLeader(c_GAM_player *p);       // 0x100c81a0
    int m_0;
};
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    float m_rel[10][10];            // below zero for enemies
};
extern c_GAM_e920Tab g_106adef0;
extern unsigned int g_108029f4, g_108029f8, g_108029fc, g_10802a00; // looks per frame: allowed and done
extern c_Vector3 g_10210ce0[12];                    // where to look for a way out

class c_GAM_seen {
public:
    void DropDead();                                // 0x10193310
    void Refresh();                                 // 0x101933f0
    void Tick(float dt);                            // 0x10193760
};
class c_GAM_ai199e70 { public: void Tick(float dt); }; // 0x10199e70
class c_GAM_fireSeq { public: void Tick(float dt); }; // 0x1019e870

struct s_GAM_aiCmd { unsigned int m_0; int m_4, m_8, m_c; };

// Random number from -1 to 1.
#define RND() (rand() * 6.10370189e-05f - 1.0f)

class c_GAM_aiS {
public:
    void Tick(float dt);                            // 0x1019b440
    void Func_10196120(c_GAM_player *p, int a);     // 0x10196120
    int Func_10196b60(int a);                       // 0x10196b60
    void WakeNear();                                // 0x101972c0
    void EndOrder(int use);                         // 0x10197430
    int Func_101975d0(float dt);                    // 0x101975d0
    void FollowPoint();                             // 0x101977d0
    void FindPatient();                             // 0x10197940
    void Func_10197c60();                           // 0x10197c60
    int FollowPlayer(int first);                    // 0x10197fb0
    void Func_101981e0(float dt);                   // 0x101981e0
    void Func_10198400(float dt);                   // 0x10198400
    void BotFire(float dt);                         // 0x101993f0
    void Func_101996c0(float dt);                   // 0x101996c0
    void Func_10199bc0();                           // 0x10199bc0
    void Func_10199c60(float dt);                   // 0x10199c60
    int ForcedJumpTick(float dt);                   // 0x1019a050
    void Func_1019a850(float dt);                   // 0x1019a850
    void Func_1019aa70(float dt);                   // 0x1019aa70
    void IdleTick(float dt);                        // 0x1019b2a0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void UpdateOcc();                               // 0x101a4040
    void Func_101a50d0(float dt);                   // 0x101a50d0
    int EnemyNear();                                // 0x101a53a0
    void Look();                                    // 0x101a5f30
    void Look2();                                   // 0x101a6390
    void UpdateBody(float dt);                      // 0x101a76c0
    int Func_101a7ac0(float dt);                    // 0x101a7ac0
    void Func_101a8200();                           // 0x101a8200
    void TakeCover();                               // 0x101a94b0
    void Func_101a9650();                           // 0x101a9650
    void LookAt(c_Vector3 *v, float t, int a, int b); // 0x101a9fb0

    __forceinline void Stop()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
    }
    // Go straight to a point.
    __forceinline int L0_Go(const c_Vector3 &v)
    {
        if (m_c70) {
            COM_message("L0_Go() static");
            return 0;
        }
        if (v.x == 0.0f && v.y == 0.0f) {
            COM_message("L0 go at 0");
            return 0;
        }
        m_24 = v;
        m_20 = 1;
        m_30 = 0;
        m_34 = V_Dist(m_0->m_d0, v) * 1.5f + 3.0f;
        return 1;
    }
    __forceinline void WpPos(int i, c_Vector3 *v)
    {
        short w = m_68[i];
        if (w != -1)
            COM_WP_GetPos(w, v);
        else
            *v = m_54;
    }
    __forceinline int LookTurn()    // is it our turn to look around
    {
        unsigned int lim;
        if (g_1080d458 && !(g_106adef0.m_rel[g_1080d458->m_8][m_0->m_8] < 0.0f))
            lim = g_108029f4;
        else
            lim = g_108029fc;
        if ((unsigned int)m_4 > lim)
            return 0;
        if (g_1080d458 && !(g_106adef0.m_rel[g_1080d458->m_8][m_0->m_8] < 0.0f))
            m_4 = ++g_108029f8;
        else
            m_4 = ++g_10802a00;
        return 1;
    }
    __forceinline int CanMove()
    {
        c_GAM_player *p = m_0;
        return !(p->m_ab8 > 0.0f) && !(p->m_b38 > 0.0f) && !(p->m_c8 & 0x404000) && p->m_2d0->m_8 > 0.0f
            && !(p->m_678 && p->m_678->m_e04);
    }
    __forceinline void WeaponReady()
    {
        if (!m_0->GetWeapon() || m_0->GetWeapon()->m_40 > 0.0f)
            m_1bc = 4;
    }

    c_GAM_player *m_0;                  // +0x0
    int m_4;                            // +0x4
    float m_8;                          // +0x8
    float m_c;                          // +0xc
    s_GAM_aiCmd m_10;                   // +0x10
    int m_20;                           // +0x20
    c_Vector3 m_24;                     // +0x24
    float m_30;                         // +0x30
    float m_34;                         // +0x34
    float m_38;                         // +0x38
    float m_3c;                         // +0x3c
    c_Vector3 m_40;                     // +0x40
    float m_4c;                         // +0x4c
    int m_50;                           // +0x50
    c_Vector3 m_54;                     // +0x54
    int m_60;                           // +0x60
    int m_64;                           // +0x64
    short m_68[128];                    // +0x68
    float m_168;                        // +0x168
    short m_16c;                        // +0x16c
    unsigned char _16e[0x2];
    int m_170;                          // +0x170
    c_Vector3 m_174;                    // +0x174
    unsigned char _180[0xc];
    int m_18c;                          // +0x18c
    float m_190;                        // +0x190
    s_GAM_aiCmd m_194;                  // +0x194
    s_GAM_aiCmd m_1a4;                  // +0x1a4
    unsigned char _1b4[0x4];
    c_GAM_fireSeq m_1b8;                // +0x1b8
    unsigned char _1b9[0x3];
    int m_1bc;                          // +0x1bc
    unsigned char _1c0[0xc];
    float m_1cc;                        // +0x1cc
    float m_1d0;                        // +0x1d0
    float m_1d4;                        // +0x1d4
    float m_1d8;                        // +0x1d8
    int m_1dc;                          // +0x1dc
    c_GAM_player *m_1e0;                // +0x1e0
    unsigned char _1e4[0x4];
    int m_1e8;                          // +0x1e8
    float m_1ec;                        // +0x1ec
    unsigned char _1f0[0x10];
    c_Vector3 m_200;                    // +0x200
    unsigned int m_20c;                 // +0x20c
    float m_210;                        // +0x210
    float m_214;                        // +0x214
    unsigned char _218[0x20];
    unsigned int m_238;                 // +0x238
    float m_23c;                        // +0x23c
    int m_240;                          // +0x240
    float m_244;                        // +0x244
    unsigned char _248[0x8];
    int m_250;                          // +0x250
    void *m_254;                        // +0x254
    unsigned int m_258;                 // +0x258
    c_Vector3 m_25c;                    // +0x25c
    float m_268;                        // +0x268
    s_COM_Car_Entry *m_26c;             // +0x26c
    unsigned char _270[0xc];
    int m_27c;                          // +0x27c
    c_GAM_player *m_280;                // +0x280
    float m_284;                        // +0x284
    float m_288;                        // +0x288
    float m_28c;                        // +0x28c
    int m_290;                          // +0x290
    unsigned char _294[0xc];
    float m_2a0;                        // +0x2a0
    float m_2a4;                        // +0x2a4
    float m_2a8;                        // +0x2a8
    float m_2ac;                        // +0x2ac
    unsigned char _2b0[0x4];
    int m_2b4;                          // +0x2b4
    unsigned char _2b8[0x4];
    c_Vector3 m_2bc;                    // +0x2bc
    unsigned char _2c8[0x10];
    float m_2d8;                        // +0x2d8
    unsigned char _2dc[0x8];
    s_GAM_aiCmd m_2e4;                  // +0x2e4
    unsigned char _2f4[0x20];
    int m_314;                          // +0x314
    c_GAM_seen m_318;                   // +0x318
    unsigned char _319[0x3];
    float m_31c;                        // +0x31c
    unsigned char _320[0x8];
    unsigned int m_328;                 // +0x328
    unsigned int m_32c;                 // +0x32c
    unsigned char _330[0x808];
    float m_b38;                        // +0xb38
    unsigned char _b3c[0x14];
    float m_b50;                        // +0xb50
    unsigned char _b54[0x88];
    float m_bdc;                        // +0xbdc
    float m_be0;                        // +0xbe0
    float m_be4;                        // +0xbe4
    unsigned char _be8[0x4];
    float m_bec;                        // +0xbec
    unsigned char _bf0[0x14];
    int m_c04;                          // +0xc04
    unsigned char _c08[0x68];
    int m_c70;                          // +0xc70
    float m_c74;                        // +0xc74
    unsigned char _c78[0x48];
    float m_cc0;                        // +0xcc0
    int m_cc4;                          // +0xcc4
    c_Vector3 m_cc8[16];                // +0xcc8
    float m_d88;                        // +0xd88
    unsigned char _d8c[0x20];
    int m_dac;                          // +0xdac
    float m_db0;                        // +0xdb0
    unsigned char _db4[0x4];
    short m_db8;                        // +0xdb8
    unsigned char _dba[0x2];
    c_Vector3 m_dbc;                    // +0xdbc
    float m_dc8;                        // +0xdc8
    unsigned char _dcc[0x4];
    float m_dd0;                        // +0xdd0
    float m_dd4;                        // +0xdd4
    c_GAM_ai199e70 m_dd8;               // +0xdd8
    unsigned char _dd9[0x2b];
    int m_e04;                          // +0xe04
    unsigned char _e08[0x4];
    int m_e0c;                          // +0xe0c
    unsigned char _e10[0xc];
    int m_e1c;                          // +0xe1c
    unsigned char _e20[0x34];
    int m_e54;                          // +0xe54
    int m_e58;                          // +0xe58
    float m_e5c;                        // +0xe5c
    float m_e60;                        // +0xe60
    unsigned char _e64[0xc];
    float m_e70;                        // +0xe70
    unsigned char _e74[0x14];
    int m_e88;                          // +0xe88
    float m_e8c;                        // +0xe8c
    unsigned int m_e90;                 // +0xe90
    unsigned char _e94[0x4];
    float m_e98;                        // +0xe98
};

__forceinline c_GAM_weapon *c_GAM_player::GetWeapon()
{
    if (!m_448 && m_4 == 3 && (unsigned int)m_678->m_c04 < 2) {
        SelectWeapon(2);
        if (!m_448) {
            SelectWeapon(1);
            if (!m_448)
                SelectWeapon(0);
        }
    }
    return m_448;
}

// STUB: GAME 0x1019b440 vector temporaries, frame layout, order of blocks; emutest OK 575/638 branches
void c_GAM_aiS::Tick(float dt)
{
    c_Vector3 pos, v, d, from, to;
    int i, k;
    short w;
    s_COM_Car_Entry *e;

    m_c -= dt;
    if (m_c < 0.0f) {
        m_c = RND() * 0.5f + 2.0f;
        m_318.DropDead();
    }
    m_dd8.Tick(dt);
    m_318.Tick(dt);
    m_dd0 -= dt;
    if (m_dd0 < 0.0f) {
        if (g_1080d458 && g_1080d458->SameId(m_0))
            m_dd0 = RND() * 6.0f + 20.0f;
        else
            m_dd0 = 5.0f;
        s_GAM_weapDef *def = m_0->EnsureWeaponDef();
        if (def)
            m_0->AddAmmo(def->m_aa, 15);
    }
    if (m_280) {
        if (!m_328 || !(m_280->m_2d0->m_8 > 0.0f) || V_DistSq(m_280->m_d0, m_0->m_d0) > 400.0f)
            m_280 = 0;
    }
    UpdateBody(dt);
    m_e98 -= dt;
    if (m_1dc == 4) {
        if (V_DistSq(m_0->m_d0, m_1e0->m_d0) < 2.0f)
            EndOrder(1);
        else {
            m_e70 -= dt;
            if (!(m_e70 > 0.0f)) {
                m_e70 = RND() * 0.5f + 3.5f;
                FollowPlayer(0);
            }
        }
    }
    m_bec -= dt;
    if (m_e58)
        return;
    if (ForcedJumpTick(dt))
        return;
    Func_1019aa70(dt);
    IdleTick(dt);

    if (m_0->m_14) {                // in a vehicle: only look around
        m_d88 = 0;
        m_318.Refresh();
        if (LookTurn()) {
            if (m_314 && EnemyNear())
                Look2();
            return;
        }
        m_8 -= dt;
        if (m_8 > 0.0f)
            return;
        m_8 = RND() * 0.05f + 0.2f;
        if (m_314)
            Look();
        return;
    }

    m_d88 -= dt;
    if (m_d88 > 0.0f)
        return;
    Func_10199c60(dt);
    Func_1019a850(dt);
    Func_101a50d0(dt);
    m_be0 -= dt;
    if (m_be0 < 0.0f) {
        m_be0 = RND() + 5.0f;
        m_bdc = RND() * 0.2f + 0.8f;
    }
    Func_10199bc0();
    m_318.Refresh();
    if (LookTurn() && m_314) {
        if (EnemyNear())
            Look2();
        if (m_27c == 1) {
            FollowPoint();
            FindPatient();
            Func_10197c60();
            c_GAM_weapon *med = m_0->m_414;
            if (med && med->m_0->m_74 == 1 && m_32c > 1 && m_0->m_2d0->m_8 / m_0->m_2d0->m_10 < 0.2f) {
                m_0->USE_DoHeal(m_0, 1);
                m_0->RemoveWeapon(med);
            }
        }
    }
    if (m_27c == 1 && m_314) {
        if (m_c70)
            TakeCover();
        else
            Func_101a9650();
    }
    m_8 -= dt;
    if (!(m_8 > 0.0f)) {
        m_8 = RND() * 0.05f + 0.2f;
        if (m_314)
            Look();
    }
    m_284 -= dt;
    m_cc0 -= dt;
    m_dc8 -= dt;
    m_1cc -= dt;
    m_1d0 += dt;
    m_1d4 += dt;
    m_e60 -= dt;

    if (m_27c == 1 && !m_328 && m_238 == 2) {   // look at a companion now and then
        if (m_0->m_c8 & 0x40) {
            float t = dt + m_dd4;
            m_dd4 = t;
            if (t > 2.0f) {
                float r = (float)fmod(t, 5.0);
                if (r > 2.5f && !(r - dt > 2.5f)) {
                    s_GAM_e920 *tm = g_106adef0.Get(m_0->m_8, m_0->m_c);
                    if (tm) {
                        unsigned int n = tm->m_c;
                        if (n > 1) {
                            unsigned int j = (unsigned int)rand() % n;
                            if (tm->m_10[j] == m_0) {
                                n = tm->m_c;
                                do {
                                    j++;
                                    if (j == n)
                                        j = 0;
                                } while (tm->m_10[j] == m_0);
                            }
                            c_Vector3 neck;
                            if (!SKE_GetBoneEndLoc(tm->m_10[j]->m_378->m_0, 11, &neck))
                                COM_message("c_GAM_player::GetWorldNeckPos() failed");
                            v = neck;
                            LookAt(&v, 5.0f, 0, 4);
                        }
                    }
                }
            }
        } else
            m_dd4 = 0;
    }
    if (m_1d8 != 0.0f) {
        if (m_1d8 < 0.0f) {
            m_1d8 += dt;
            if (!(m_1d8 < 0.0f))
                m_1d8 = 6.0f;
        } else {
            m_1d8 -= dt;
            if (m_1d8 < 0.0f)
                m_1d8 = 0;
        }
    }
    if (m_18c == 3)
        m_190 -= dt;
    if (m_214 > 0.0f) {
        m_214 -= dt;
        m_10 = m_2e4;
        return;
    }
    if (m_dac && m_db0 > 0.0f) {
        m_db0 -= dt;
        if (!(m_db0 > 0.0f))
            m_dac = 0;
    }
    pos = m_0->m_d0;
    m_1b8.Tick(dt);
    if (m_27c == 1) {
        if (!g_1080d458 || !g_1080d458->SameId(m_0) || !g_106adef0.Func_100c5e00()->m_74c)
            BotFire(dt);
        Func_101981e0(dt);
    }
    Func_10198400(dt);
    if (m_328 > 0) {
        if (m_0->m_85c < 0.7f)
            m_10.m_4 = 1;
        else
            m_10.m_4 = 0;
    } else {
        m_10.m_4 = m_240;
        if (m_240 && !(m_0->m_85c < 0.7f)) {
            m_10.m_4 = 0;
            m_240 = 0;
        }
    }
    m_10.m_8 = 0;
    m_10.m_0 = 0;
    switch (m_2b4) {
    case 1:
        m_2b4 = 0;
        break;
    case 2:
        m_2d8 -= dt;
        if (m_2d8 < 0.0f)
            m_2b4 = 0;
        break;
    }
    if (m_27c) {
        if (!m_328) {
            m_1bc = 0;
            m_23c -= dt;
            m_244 += dt;
            if (m_238 > 0 && m_238 <= 2 && m_20 == 1) {
                c_GAM_player *l = ((c_GAM_follow *)g_106adef0.Get(m_0->m_8, m_0->m_c))->GetLeader(m_0);
                if (l && m_e88 && V_DistSq(l->m_d0, m_0->m_d0) < 2.25f) {
                    Stop();
                    m_e88 = 0;
                }
            }
            if (m_23c < 0.0f) {
                if (Func_101a7ac0(m_244)) {
                    float t = RND() * 0.2f + 1.0f;
                    m_23c = t;
                    if (m_238 == 1 && !m_170)
                        m_23c = t * 0.4f;
                }
                m_244 = 0;
            }
            if (m_c74 < 15.0f)
                m_c74 = rand() * 3.05185094e-05f * 30.0f + 15.0f;
        } else {
            m_c74 -= dt;
            if (!(m_c74 > 0.0f)) {
                GAM_AiSay(m_0, 7, 0, 0, 0);
                m_c74 = rand() * 3.05185094e-05f * 30.0f + 15.0f;
            }
        }
    } else if (m_250 == 2) {
        m_e8c -= dt;
        if (m_e8c < 0.0f && m_26c) {
            m_0->EnterHeli(m_254, m_26c, 0);
            m_250 = 0;
        }
    }

    // Where to look.
    m_28c = FLT_MAX;
    if (m_2b4 == 2) {
        d = V_Sub(m_2bc, m_0->m_d0);
        m_288 = (float)atan2(d.x, d.y);
        m_290 = 0;
    } else if (m_2a4 > 0.0f) {
        m_2a4 -= dt;
        m_288 = m_2a0;
    } else if (m_2ac > 0.0f) {
        m_2ac -= dt;
        m_288 = m_2a8;
    } else if (m_328 > 0 && !m_e04)
        m_288 = m_31c;
    else {
        m_288 = m_0->m_768;
        m_28c = m_0->m_76c;
    }

    m_4c -= dt;
    if (m_e90 > 2 && m_170 == 1 && m_50 == 1 && m_20 == 1 && m_64 >= 0) {
        w = m_68[m_64];             // stuck: jump there if nobody sees it
        if (w != -1) {
            COM_WP_GetPos(w, &v);
            if (!REN_sphere_visible(&m_0->m_d0, 4.0f) && !REN_sphere_visible(&v, 4.0f)) {
                m_0->Teleport(&v);
                m_e90 = 0;
            }
        }
    }

    // Level 0: straight to a point.
    switch (m_20) {
    case 0:
        break;
    case 1:
        if (!CanMove())
            goto done;
        m_10 = m_2e4;
        d = V_Sub(m_24, pos);
        if (fabs(d.x) < m_38 && fabs(d.y) < m_38) {
            m_20 = 0;
            break;
        }
        m_be4 -= dt;
        if (!(m_be4 > 0.0f)) {
            c_Vector3 a = pos;
            a.z = pos.z + 0.5f;
            if (COM_WP_Blockers_CollideLine(&a, &d, 5, 0)) { // the difference, not the point, in the original as well
                m_60 = -1;
                m_20 = 0;
                break;
            }
            m_be4 = RND() * 0.2f + m_be4 + 1.0f;
        }
        Func_101996c0(dt);
        if (fabs(m_40.x - pos.x) < 0.2f && fabs(m_40.y - pos.y) < 0.2f) {
            if (m_3c < 0.7f && !(dt + m_3c < 0.7f))
                WakeNear();
            m_3c += dt;
            if (m_3c > 3.0f) {      // does not get on
                m_3c = 0;
                if (++m_e90 <= 2) { // step back
                    d = V_Sub(m_24, m_0->m_d0);
                    d.z = 0;
                    V_Norm(&d);
                    v = V_Sub(m_0->m_d0, V_Mul(d, 2.0f));
                    v.z += 2.0f;
                    L0_Go(v);
                }
                if (m_e90 > 5)
                    Stop();
                goto done;
            }
        } else {
            m_40 = pos;
            m_3c = 0;
        }
        m_30 += dt;
        if (m_30 > m_34) {          // takes too long
            if (m_50 == 1) {
                if (!(m_30 > m_34 + 5.0f))
                    goto done;
                if (!REN_sphere_visible(&m_0->m_d0, 4.0f) && !REN_sphere_visible(&m_54, 4.0f)) {
                    if (m_0->Teleport(&m_54))
                        goto done;
                } else if (!(m_34 + 10.0f < m_30))
                    goto done;
            }
            Stop();
            w = COM_WAY_GetNearestVisible(&m_0->m_d0, 0);
            if (w) {
                c_Vector3 *p = COM_WP_Get(w)->Pos();
                if (L0_Go(*p))
                    m_38 = 0.8f;
            } else {
                c_Vector3 r = g_10210ce0[rand() % 12];
                r.x *= 0.3f;
                r.y *= 0.3f;
                r.z = 1.0f;
                v = V_Add(m_0->m_d0, r);
                L0_Go(v);
            }
            goto done;
        }
        // On the way: is a waypoint further on reachable already?
        if (!(m_0->m_338 & 1) || m_50 != 1)
            goto done;
        w = m_68[m_64];
        if (w != -1 && (COM_WP_GetFlags(w) & 1))
            goto done;
        m_168 += dt;
        if (!(m_168 > 0.2f))
            goto done;
        k = m_16c + m_64;
        m_168 = 0;
        if (k >= m_60) {
            m_16c = 1;
            goto done;
        }
        w = m_68[k];
        if (w != -1) {
            if (COM_WP_GetFlags(w) & 1) {
                m_16c = 1;
                goto done;
            }
            COM_WP_GetPos(w, &v);
        } else
            v = m_54;
        for (i = m_64; i < k; i++) {
            if (COM_WP_GetFlags(m_68[i]) & 1)
                goto done;
        }
        if (GAM_CanWalkTo((c_Vector2 *)&pos, (c_Vector2 *)&v, 5, 0)) {
            m_64 += m_16c;
            m_16c = 1;
            L0_Go(v);
        } else if (m_16c < 4)
            m_16c++;
        else
            m_16c = 1;
        goto done;
    default:
        goto done;
    }

    if (m_e1c == 2)
        goto done;
    switch (m_1e8) {
    case 1:
        m_1e8 = 2;
        m_1ec = 2.0f;
        return;
    case 2:
        if (CanMove()) {
            m_1ec -= dt;
            m_10 = m_2e4;
            if (m_1ec > 0.0f)
                return;
            if (m_200.x == FLT_MAX) {
                m_1e8 = 0;
                return;
            }
            L0_Go(m_200);
            m_1e8 = 3;
            return;
        }
    case 3:
        m_1e8 = 0;
        break;
    }

    // Level 1: a list of waypoints.
    switch (m_50) {
    case 0:
        switch (m_170) {
        case 0:
            goto order;
        case 1:
            break;
        default:
            goto done;
        }
        d = V_Sub(m_174, pos);
        if (fabs(d.x) < m_38 && fabs(d.y) < m_38) {
            m_170 = 0;
            UpdateOcc();
            goto done;
        }
        if (g_1080d458 && g_1080d458->SameId(m_0)
            && !(m_238 == 2 && m_0 == g_106adef0.Func_100c5e00()->m_14)) {
            float l = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
            if (l > 15.0f) {
                m_2e4.m_0 &= ~2;
                if (l > 30.0f)
                    m_2e4.m_8 = 0;
            }
        }
        if (m_c70)
            COM_message("L1_Go() static");
        else {
            m_54 = m_174;
            m_20 = 0;
            m_50 = 1;
            m_60 = -1;
            m_64 = 0;
            m_168 = 0;
            m_16c = 1;
        }
        break;
    case 1:
        break;
    default:
        goto done;
    }
    if (m_64 >= m_60) {
        m_60 = 0x80;
        switch (COM_WAY_Search(&pos, &m_54, m_68, &m_60)) {
        case 0:
            break;
        case 1:
            LG(3, "sw failed - from : %s", m_0->m_10c->m_28);
            m_20 = 0;
            m_50 = 0;
            m_60 = 0;
            goto done;
        case 2:
            for (i = 0; i < 12; i++) {
                v = m_54;
                v.x += g_10210ce0[i].x;
                v.y += g_10210ce0[i].y;
                v.z += g_10210ce0[i].z;
                switch (COM_WAY_Search(&pos, &v, m_68, &m_60)) {
                case 0:
                    m_54 = v;
                    m_174 = v;
                    goto found;
                case 2:
                    LG(2, "COM_WAY_Search: _noto: %2.2f %2.2f %2.2f", v.x, v.y, v.z);
                    break;
                case 1:
                case 3:
                    LG(2, "| totally failed");
                    i = 11;
                    break;
                }
            }
            LG(3, "sw failed ext : %s", m_0->m_10c->m_28);
            m_20 = 0;
            m_50 = 0;
            m_60 = 0;
            goto done;
        case 3:
            LG(3, "sw failed - noway : %s", m_0->m_10c->m_28);
            Stop();
            if (m_cc4 != 16) {
                m_cc8[m_cc4] = m_54;
                m_cc4++;
            }
            goto done;
        default:
            COM_message("sw failed");
            goto done;
        }
    found:
        if (m_e54) {
            if (m_60 > 1) {
                COM_WP_GetPos(m_68[m_60 - 2], &from);
                if (!COM_MAI_CanWalk((c_Vector2 *)&from, (c_Vector2 *)&m_174, 0.5f)) {
                    switch (m_e54) {
                    case 1:
                        Stop();
                        m_e0c = 0;
                        break;
                    case 0:
                        break;
                    default:
                        COM_message("c_GAM_player_AI::LPST_Failed: %d", m_e54);
                    }
                    m_e54 = 0;
                    Stop();
                    goto done;
                }
            }
            m_e54 = 0;
        }
        m_64 = 0;
        for (i = 0; i < m_60 - 1; i++) {
            w = m_68[i];
            if (w != -1 && (COM_WP_GetFlags(-1) & 1)) // not w, in the original as well
                break;
            if (w == m_db8) {       // do not go back to the last one
                COM_WP_GetPos(m_db8, &from);
                WpPos(i + 1, &to);
                d = V_Sub(to, from);
                if (V_Dot(d, m_dbc) > 0.95f)
                    i++;
                m_64 = i;
                break;
            }
        }
        if (!(m_0->m_338 & 1))
            goto done;
        for (i = m_64; i < m_60; i++) {
            w = m_68[i];
            if (w != -1 && (COM_WP_GetFlags(w) & 1)) {
                i++;
                break;
            }
        }
        for (i--; i >= m_64 + 1; i--) {     // the last one reachable straight away
            WpPos(i, &v);
            if (GAM_CanWalkTo((c_Vector2 *)&pos, (c_Vector2 *)&v, 5, 0)) {
                m_64 = i;
                L0_Go(v);
                break;
            }
        }
    }
    w = m_68[m_64];
    if (w != -1)
        COM_WP_GetPos(w, &v);
    else
        v = m_54;
    from = v;
    v = V_Sub(v, pos);
    if (fabs(v.x) < m_38 && fabs(v.y) < m_38) {     // got there
        if (w != -1) {
            m_db8 = w;
            WpPos(m_64 + 1, &to);
            m_dbc = V_Sub(to, from);
            m_dbc.z = 0;
            V_Norm(&m_dbc);
        }
        m_e90 = 0;
        m_64++;
        if (m_64 >= m_60)
            m_50 = 0;
    }
    if (m_50 == 1) {
        WpPos(m_64, &v);
        L0_Go(v);
    }
    goto done;

order:
    if (m_26c) {
        m_26c->m_4 = 0;
        m_26c = 0;
    }
    if (!m_27c) {                   // get into a vehicle
        switch (m_250) {
        case 1:
            e = COM_CAR_GetWorldEntryPos((c_COM_Car *)m_254, m_258, &v);
            if (!e) {
                LG(2, "Cannot entry car");
                goto done;
            }
            {
                float x = pos.x - v.x, y = pos.y - v.y;
                if (e->m_2c > y * y + x * x) {
                    m_0->EnterCar(m_254, e);
                    m_250 = 0;
                    goto done;
                }
            }
            {
                float x = m_25c.x - v.x, y = m_25c.y - v.y, z = m_25c.z - v.z;
                if (!(m_268 * m_268 > z * z + y * y + x * x))
                    goto done;
            }
            break;
        case 2:
            e = COM_HELI_GetWorldEntryPos((c_COM_Heli *)m_254, m_258, &v);
            if (!e) {
                LG(2, "Cannot entry heli");
                goto done;
            }
            {
                float x = pos.x - v.x, y = pos.y - v.y;
                if (e->m_2c > y * y + x * x) {
                    m_0->EnterHeli(m_254, e, 0);
                    m_250 = 0;
                    goto done;
                }
            }
            break;
        default:
            goto done;
        }
        MoveTo(&v, -1, 0.0f);
        e->m_4 = m_0;
        m_26c = e;
        goto done;
    }
    if (m_18c == 6 || m_18c == 13 || m_1dc) {
        if (m_18c != 13)
            m_18c = 13;
        if (!Func_101975d0(dt))
            EndOrder(1);
    }
    if (!m_328)
        m_20c = 1;
    else if (!m_e04) {
        if (g_1080d458 && m_0->SameId(g_1080d458) && !(m_0->m_cc & 0x10))
            m_238 = 3;
        if (m_1d8 == 0.0f && m_20c > 0 && m_20c <= 5) {
            m_210 -= dt;
            switch (m_18c) {
            case 0:
            case 1:
            case 2:
            case 10:
            case 11:
                if (m_210 < 0.0f) {
                    Func_101a8200();
                    m_210 = RND() * 1.6f + 4.0f;
                    goto done;
                }
                break;
            }
        }
        switch (m_18c) {
        case 1:
            m_10 = m_194;
            if (m_190 > 0.5f)
                m_190 = 0.5f;
            m_190 -= dt;
            if (m_190 < 0.0f)
                Func_10196b60(1);
            break;
        case 2:
            m_10 = m_1a4;
            m_2b4 = 1;
            WeaponReady();
            if (m_1bc == 4) {
                m_10 = m_194;
                m_18c = 1;
                m_190 = 0.2f;
            }
            break;
        case 3:
        case 4:
            m_18c = 10;
            m_190 = 0.3f;
            break;
        case 5:
            if (m_280)
                Func_10196120(m_280, 1);
            else
                m_18c = 0;
            break;
        case 10:
            m_10 = m_194;
            m_190 -= dt;
            if (m_190 < 0.0f && Func_10196b60(0))
                m_1cc = m_190 + 2.5f;
            break;
        case 11:
            m_10 = m_1a4;
            if (m_b50 < m_b38)
                m_1bc = 4;
            WeaponReady();
            m_2b4 = 1;
            if (m_1bc == 4) {
                m_18c = 10;
                m_10 = m_194;
                if (m_1d8 > 0.0f)
                    m_190 = 0.01f;
                else
                    m_190 = RND() + 2.5f;
            }
            break;
        case 12:
            m_10 = m_1a4;
            WeaponReady();
            m_2b4 = 1;
            if (m_1bc == 4) {
                m_280 = 0;
                m_18c = 10;
                m_10 = m_194;
                m_190 = RND() * 0.5f + 1.0f;
            }
            break;
        }
    }

done:
    if (m_10.m_4 == 2)
        m_e5c = 2.0f;
    else if (m_e5c > 0.0f) {
        m_e5c -= dt;
        m_10.m_4 = 2;
    }
}

