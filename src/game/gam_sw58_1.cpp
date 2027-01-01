// Player animation tick: chooses the movement animation and blends the layers.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <float.h>

struct s_COM_COL_sphdo { int _00[14]; void *m_38; };
class c_ISKE;
__declspec(dllimport) void IK_UpdateObject(void *o, float dt);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *o);
__declspec(dllimport) void ISKE_DTH_Init(c_ISKE *s, int a);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
extern HANDLE g_1077774c;

#define GAM_SRAND() (rand() * (2.0f / RAND_MAX) - 1.0f)

class c_Vector3 {
public:
    float Len() const { return (float)sqrt(x * x + y * y + z * z); }
    float Len2() const { return (float)sqrt(x * x + y * y); }
    float x, y, z;
    c_Vector3() {}
};
inline float V_LenSq(const c_Vector3 &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW {
    float Len() { return (*m_4)->m_frames / (*m_4)->m_fps; }
    float Last() { return ((*m_4)->m_frames - 1) / (*m_4)->m_fps; }
    float m_0;
    s_GAM_animInfo **m_4;
};
extern s_GAM_animW *g_10804014[][1005];
struct s_GAM_animFl { int m_0; int m_4; };
extern s_GAM_animFl g_10800a78[1005];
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
extern int g_1077906c;
extern int g_10779070;
extern unsigned int g_10210d70[3];
extern int g_10210d7c[3][15];

struct s_GAM_pose { int m_0; int m_4; int m_8; int _0c; };

// SIZE 0x20
struct s_GAM_layer {
    int m_flags;                    // +0x00  1 fade in, 2 fade out, 4 full, 0x10 play once, 0x20 moving
    int m_grp;                      // +0x04
    unsigned int m_anim;            // +0x08
    float m_t;                      // +0x0c
    float m_10;                     // +0x10  fade time left
    float m_14;                     // +0x14  fade length
    float m_18;                     // +0x18  weight
    float m_speed;                  // +0x1c
};
// SIZE 0x10
struct s_GAM_animAdd { int m_0; float m_4; float m_8; float m_c; };

// Animation state of a player, at +0x4b8.
struct s_GAM_PL_animSt {
    void *m_ik;                     // +0x000
    int m_move;                     // +0x004  low bits: direction keys, 0x10 run
    int _008[16];
    unsigned int m_num;             // +0x048
    s_GAM_layer m_l[6];             // +0x04c
    unsigned int m_numAdd;          // +0x10c
    s_GAM_animAdd m_add[6];         // +0x110
    int m_style;                    // +0x170
    int m_anim;                     // +0x174
    float m_178;                    // +0x178
    float m_17c;                    // +0x17c
    int m_dead;                     // +0x180
    float m_184;                    // +0x184
};

struct s_GAM_plBase { int _00[0x217]; float m_85c; };

struct s_GAM_PL_678 {
    int GetE2c() { if (m_e1c != 2) return 0; return m_e2c; }
    int GetSpecAnim()
    {
        switch (m_e04) {
        case 0:
            return 0;
        case 1:
            return m_0->m_85c > 0.7f ? 0x38d : 0x38f;
        case 2:
            return m_0->m_85c > 0.7f ? 0x38d : 0x38e;
        case 3:
            return m_0->m_85c > 0.7f ? 0x38d : 0x390;
        case 10:
            return 0x394;
        case 11:
            return 0x395;
        case 12:
            return 0x396;
        case 13:
            return 0x397;
        }
        return 0;
    }
    void SetE74(float h) { m_e74 = 1; }
    int MapAnim(int id)
    {
        if (m_e74 && m_e80 == id && m_e78 == 1)
            return m_e84;
        return id;
    }
    s_GAM_plBase *m_0;              // +0x000
    int _004[0xc9];
    int m_328;                      // +0x328
    int m_32c;                      // +0x32c
    int _330[0x202];
    float m_b38;                    // +0xb38
    int _b3c[0xb2];
    int m_e04;                      // +0xe04
    int _e08[2];
    float m_e10;                    // +0xe10
    float m_e14;                    // +0xe14
    int m_e18;                      // +0xe18
    int m_e1c;                      // +0xe1c
    int _e20[3];
    int m_e2c;                      // +0xe2c
    int _e30[17];
    int m_e74;                      // +0xe74
    int m_e78;                      // +0xe78
    int _e7c;
    int m_e80;                      // +0xe80
    int m_e84;                      // +0xe84
};
struct s_GAM_weapDefA { int _00[30]; int m_78; int m_7c; };
struct s_GAM_plCol { int _00[2]; float m_8; int _0c; float m_10; };
struct s_GAM_pl10c {
    void SetTime() { m_2fd0 = timeGetTime(); }
    void SetOn(int a) { m_2fd4 = a; }
    int _00[0xbf4]; unsigned long m_2fd0; int m_2fd4; };

class c_GAM_animPl {
public:
    void Update(float dt);                          // 0x10173400
};
class c_GAM_ply7 {
public:
    int GetText(int id, int *txt);                  // 0x10180e00
};

class c_GAM_player {
public:
    void DoTick_Anim(float dt);
    int GetTurnAnim(int id);                        // 0x1018de00
    void TickAnimBones(float dt);                   // 0x101757f0

    void SetPoses()
    {
        for (unsigned int j = 0; j < 5; j++)
            if (m_a1c[j].m_0)
                g_10804fb4[j]->Set(m_a1c[j].m_0, m_a1c[j].m_8);
    }
    int GetPosture()
    {
        return m_328 == 2.0f ? 2 : m_328 >= 1.0f ? 1 : 0;
    }
    int GetWeapStyle() { return m_448 ? (*m_448)->m_78 : 1; }
    int GetAnimStyle(int s)
    {
        if (s == -1)
            return GetWeapStyle();
        if (s == 0) {
            LG(2, "c_GAM_player::GetAnimStyle: from 0");
            return 0;
        }
        return s == 6 ? 1 : 0;
    }
    int LADDER_GetAnim()
    {
        switch (m_b0c) {
        case 0:
            return -1;
        case 1:
            return 0;
        case 2:
            return m_b18 == 0.0f ? 0x3a2 : 0x3a4;
        case 3:
            return m_b18 == 0.0f ? 0x3a3 : 0x3a5;
        case 4:
            return 0x3a8;
        case 5:
            return 0x3a6;
        case 6:
            return 0x3a7;
        }
        COM_message("c_GAM_player::LADDER_GetAnim() failed");
        return -1;
    }
    int SPC_GetAnimId(int id)
    {
        switch (m_688) {
        case 0:
            return id;
        case 1:
            return m_690;
        case 2:
            if (V_DistSq(m_694->m_d0, m_d0) > 2.6f)
                return id;
            return m_690;
        case 3:
            if (V_DistSq(m_694->m_d0, m_d0) > 2.6f)
                return id;
            return m_690;
        }
        COM_message("c_GAM_player::SPC_GetAnimId : unknown type");
        return id;
    }
    int GetDir()
    {
        switch (m_st.m_move & 0xf) {
        case 1:
            return 1;
        case 2:
            return 5;
        case 8:
            return 3;
        case 4:
            return 7;
        case 9:
            return 2;
        case 5:
            return 8;
        case 10:
            return 4;
        case 6:
            return 6;
        }
        return 0;
    }
    float GetMovePhase()
    {
        for (unsigned int i = 0; i < m_st.m_num; i++)
            if (m_st.m_l[i].m_flags & 0x20)
                return m_st.m_l[i].m_t / g_10804014[m_st.m_l[i].m_grp][m_st.m_l[i].m_anim]->Len();
        return 0.0f;
    }
    int IsAiming(int dir) { return m_324 != 0.0f && (!dir || (m_448 && !((*m_448)->m_7c & 4))); }
    int IsWalkSlow() { return m_678 && !m_678->m_32c && m_85c > 1.3f && m_85c < 1.6f; }
    void FreeSph()
    {
        COM_COL_SphDO_Remove(m_304);
        if (m_304->m_38)
            HeapFree(g_1077774c, 0, m_304->m_38);
        if (m_304) {
            HeapFree(g_1077774c, 0, m_304);
            m_304 = 0;
        }
    }

    int _000;
    unsigned int m_4;               // +0x004
    int _008[0x30];
    int m_c8;                       // +0x0c8
    int _0cc;
    c_Vector3 m_d0;                 // +0x0d0
    c_Vector3 m_dc;                 // +0x0dc
    c_Vector3 m_e8;                 // +0x0e8
    int _0f4[6];
    s_GAM_pl10c *m_10c;             // +0x10c
    int _110[0x70];
    s_GAM_plCol *m_2d0;             // +0x2d0
    int _2d4[12];
    s_COM_COL_sphdo *m_304;         // +0x304
    int _308[2];
    int m_310;                      // +0x310
    int _314;
    float m_318;                    // +0x318
    char m_31c;                     // +0x31c
    char _31d[7];
    float m_324;                    // +0x324
    float m_328;                    // +0x328
    int _32c[3];
    int m_338;                      // +0x338
    int _33c[15];
    c_ISKE *m_378;                  // +0x378
    int _37c[0x33];
    s_GAM_weapDefA **m_448;         // +0x448
    int _44c[0x1b];
    s_GAM_PL_animSt m_st;           // +0x4b8
    int _640[14];
    s_GAM_PL_678 *m_678;            // +0x678
    int _67c[3];
    unsigned int m_688;             // +0x688
    int _68c;
    int m_690;                      // +0x690
    c_GAM_player *m_694;            // +0x694
    int _698[0x13];
    unsigned int m_6e4;             // +0x6e4
    int m_6e8;                      // +0x6e8
    int _6ec[0x5c];
    float m_85c;                    // +0x85c
    int _860[2];
    float m_868;                    // +0x868
    int m_86c;                      // +0x86c
    int _870[0x6b];
    s_GAM_pose m_a1c[5];            // +0xa1c
    int _a6c[3];
    float m_a78;                    // +0xa78
    int m_a7c;                      // +0xa7c
    float m_a80;                    // +0xa80
    int _a84[0x1f];
    int m_b00;                      // +0xb00
    int m_b04;                      // +0xb04
    int _b08;
    unsigned int m_b0c;             // +0xb0c
    int _b10[2];
    float m_b18;                    // +0xb18
    int _b1c[0x14];
    float m_b6c;                    // +0xb6c
    int _b70[5];
    float m_b84;                    // +0xb84
};

inline int GAM_HasFull(s_GAM_PL_animSt *s)
{
    for (unsigned int j = 1; j < s->m_num; j++)
        if (s->m_l[j].m_flags && s->m_l[j].m_18 == 1.0f)
            return 1;
    return 0;
}

#define ANG 0.785398163f
// Leaning (m_318 is the lean, m_31c its direction) and turning on the spot; the last branch is the idle animation.
#define LEAN(id)                              \
    if (m_318 < 0.0f) {                       \
        if (m_31c) {                          \
            s->m_anim = id;                   \
            start = -m_318;                   \
        } else {                              \
            start = m_318 + 1.0f;             \
            s->m_anim = id + 2;               \
        }                                     \
    } else if (m_318 > 0.0f) {                \
        if (m_31c) {                          \
            s->m_anim = id + 1;               \
            start = m_318;                    \
        } else {                              \
            start = 1.0f - m_318;             \
            s->m_anim = id + 3;               \
        }                                     \
    } else if (m_310)                         \
        s->m_anim = GetTurnAnim(m_310 - 1);

#define IFC8(a, b)         \
    if (m_c8 & 8)          \
        s->m_anim = a;     \
    else                   \
        s->m_anim = b;
#define RUN(a, b, c, d)    \
    if (run) {             \
        if (m_6e4)         \
            s->m_anim = a; \
        else               \
            s->m_anim = b; \
    } else {               \
        if (m_6e4)         \
            s->m_anim = c; \
        else               \
            s->m_anim = d; \
    }

// Walking or running forwards.
#define FORWARD \
    if (IsWalkSlow()) { \
        s->m_style = 0; \
        s->m_anim = 0xb6; \
    } else if (run) { \
        switch (m_6e4) { \
        default: \
            s->m_anim = 0x8c; \
            break; \
        case 2: \
            if (!s->m_style) \
                s->m_anim = 0xaa; \
            else \
                s->m_anim = 0x8c; \
            break; \
        case 3: \
            if (!s->m_style) \
                s->m_anim = 0xab; \
            else \
                s->m_anim = 0x8c; \
            break; \
        case 0: \
            s->m_anim = 0x96; \
            break; \
        } \
    } else if (m_6e4) { \
        if (m_678 && !m_678->m_328) \
            s->m_anim = 0xb3; \
        else \
            s->m_anim = 0x64; \
    } else \
        s->m_anim = 0x66;

// STUB: GAME 0x101736e0 complete; COM_message is kept in edi in the original (constant 2 here), id stays in memory
void c_GAM_player::DoTick_Anim(float dt)
{
    s_GAM_PL_animSt *s = &m_st;
    float start;
    float a, b;
    float t;
    int last, found, dir, run;
    unsigned int i, j;
    if (s->m_ik) {
        IK_UpdateObject(s->m_ik, dt);
        return;
    }
    SetPoses();
    ((c_GAM_animPl *)this)->Update(dt);
    start = FLT_MAX;
    last = 0;
    switch (m_4) {
    case 1:
    case 2:
    case 4:
        m_6e4 = 0;
    }
    run = s->m_move & 0x10;
    switch (m_4) {
    case 2:
    case 4:
        if (-m_2d0->m_10 < m_2d0->m_8)
            break;
    case 3:
        if (m_678)
            m_678->m_e74 = 0;
    case 1:
        s->m_style = g_1077906c ? g_1077906c - 1 : GetWeapStyle();
        if (!g_10779070) {
            if (s->m_dead) {
                switch (s->m_dead) {
                case 7:
                    if ((m_338 & 1) && m_dc.Len() <= 2.0f) {
                        m_b00 = 0;
                        if (m_304)
                            FreeSph();
                        ISKE_DTH_Init(m_378, 1);
                        m_10c->SetTime();
                        m_10c->SetOn(1);
                        s->m_dead = 8;
                    } else {
                        s->m_anim = m_b04;
                        break;
                    }
                case 8:
                    s->m_anim = m_b04 + 1;
                    break;
                case 2:
                    if (m_a1c[4].m_0 && !m_a1c[4].m_4)
                        s->m_anim = 0x3ec;
                    else
                        s->m_anim = g_10210d7c[m_a7c][rand() % g_10210d70[m_a7c]];
                    s->m_dead = 4;
                    break;
                case 1:
                    s->m_anim = 0x348;
                    s->m_dead = 3;
                    break;
                case 3:
                    if (s->m_num != 1 || !(g_10804014[s->m_l[0].m_grp][s->m_l[0].m_anim]->Last() <= s->m_l[0].m_t))
                        break;
                    s->m_dead = 5;
                case 5:
                    if (-m_2d0->m_10 >= m_2d0->m_8)
                        s->m_anim = 0x35f;
                    else if (m_2d0->m_8 > 0.0f && m_a78 >= 0.0f && m_a78 != 100.0f)
                        s->m_anim = 0x35c;
                    else
                        s->m_anim = 0x352;
                    break;
                case 4:
                    if (s->m_num != 1 || !(g_10804014[s->m_l[0].m_grp][s->m_l[0].m_anim]->Last() <= s->m_l[0].m_t))
                        break;
                    s->m_dead = 6;
                case 6:
                    if (-m_2d0->m_10 >= m_2d0->m_8)
                        last = 1;
                    break;
                }
            } else if (m_b84 > 0.0f) {
                switch (GetPosture()) {
                case 2:
                    s->m_anim = 0x38c;
                    break;
                case 1:
                    s->m_anim = 0x38e;
                    break;
                case 0:
                    s->m_anim = 0x38d;
                    break;
                }
            } else if (LADDER_GetAnim() != -1)
                s->m_anim = LADDER_GetAnim();
            else if (m_868 > 0.0f)
                s->m_anim = m_86c;
            else if (m_a80 >= 0.1f && V_LenSq(m_dc) >= 0.001f && m_328 <= 1.0f && !m_310)
                s->m_anim = 0x27;
            else {
                dir = GetDir();
                a = 0.0f;
                b = 0.0f;
                if (m_678 && m_678->GetE2c()) {
                    s->m_style = 0;
                    s->m_anim = m_678->GetE2c();
                } else if (m_678 && m_678->GetSpecAnim()) {
                    s->m_style = 0;
                    s->m_anim = m_678->GetSpecAnim();
                } else if (m_678 && m_678->m_e10 > 0.0f && m_678->m_e14 <= 0.0f) {
                    s->m_style = 0;
                    s->m_anim = m_678->m_e18;
                } else if (dir == 0 && m_a1c[0].m_0 && !m_a1c[0].m_4) {
                    s->m_anim = 0x3e8;
                    s->m_style = 0;
                } else if (dir == 1 && run && m_a1c[2].m_0 && !m_a1c[2].m_4) {
                    s->m_anim = 0x3ea;
                    s->m_style = 0;
                } else if (dir == 1 && !run && m_a1c[3].m_0 && !m_a1c[3].m_4) {
                    s->m_anim = 0x3eb;
                    s->m_style = 0;
                } else {
                    if (m_678 && !dir && m_328 != 2.0f)
                        m_678->SetE74(m_328);
                    switch (GetPosture()) {
                    case 2:
                        if (IsAiming(dir)) {
                            switch (dir) {
                            case 0:
                                LEAN(0x1fa)
                                else
                                    s->m_anim = 0x1c2;
                                break;
                            case 2:
                            case 6:
                                a = ANG;
                                b = -ANG;
                            case 1:
                            case 5:
                                s->m_anim = 0x1c2;
                                break;
                            case 3:
                                s->m_anim = 0x1f9;
                                break;
                            case 4:
                            case 8:
                                a = -ANG;
                                b = ANG;
                                s->m_anim = 0x1c2;
                                break;
                            case 7:
                                s->m_anim = 0x1f8;
                                break;
                            }
                        } else {
                            switch (dir) {
                            case 0:
                                LEAN(0x1fa)
                                else
                                    s->m_anim = 0x190;
                                break;
                            case 2:
                                a = ANG;
                                b = -ANG;
                            case 1:
                                s->m_anim = 0x1f4;
                                break;
                            case 3:
                                s->m_anim = 0x1f7;
                                break;
                            case 4:
                                a = -ANG;
                                b = ANG;
                            case 5:
                                s->m_anim = 0x1f5;
                                break;
                            case 6:
                                a = ANG;
                                b = -ANG;
                                s->m_anim = 0x1f5;
                                break;
                            case 7:
                                s->m_anim = 0x1f6;
                                break;
                            case 8:
                                a = -ANG;
                                b = ANG;
                                s->m_anim = 0x1f4;
                                break;
                            }
                        }
                        break;
                    case 1:
                        if (IsAiming(dir)) {
                            switch (dir) {
                            case 0:
                                LEAN(0x14a)
                                else {
                                    int id;
                                    if (m_6e4 < 100 || m_6e4 > 104 || !((c_GAM_ply7 *)this)->GetText(m_6e4, &id))
                                        id = 0xfa;
                                    s->m_anim = SPC_GetAnimId(id);
                                }
                                break;
                            case 2:
                                a = ANG;
                                b = -ANG;
                                goto crouchAimF;
                            case 3:
                                IFC8(0x161, 0x149)
                                break;
                            case 4:
                                a = -ANG;
                                b = ANG;
                                goto crouchAimB;
                            case 6:
                                a = ANG;
                                b = -ANG;
                            case 5:
                            crouchAimB:
                                IFC8(0x15f, 0x141)
                                break;
                            case 7:
                                IFC8(0x160, 0x148)
                                break;
                            case 8:
                                a = -ANG;
                                b = ANG;
                            case 1:
                            crouchAimF:
                                IFC8(0x15e, 0x140)
                                break;
                            }
                        } else {
                            switch (dir) {
                            case 0:
                                LEAN(0x14a)
                                else {
                                    int id;
                                    if (!m_6e4)
                                        id = 0xc9;
                                    else if (m_6e4 > 99 && m_6e4 <= 104) {
                                        if (!((c_GAM_ply7 *)this)->GetText(m_6e4, &id))
                                            id = 0xc9;
                                    } else if (m_678 && m_678->m_b38 <= 0.1f && !(m_c8 & 8))
                                        id = 0xc8;
                                    else
                                        id = 0xcb;
                                    s->m_anim = SPC_GetAnimId(id);
                                }
                                break;
                            case 2:
                                a = ANG;
                                b = -ANG;
                                goto crouchF;
                            case 3:
                                RUN(0x157, 0x161, 0x133, 0x135)
                                break;
                            case 4:
                                a = -ANG;
                                b = ANG;
                                goto crouchB;
                            case 6:
                                a = ANG;
                                b = -ANG;
                            case 5:
                            crouchB:
                                RUN(0x155, 0x15f, 0x12d, 0x12f)
                                break;
                            case 7:
                                RUN(0x156, 0x160, 0x132, 0x134)
                                break;
                            case 8:
                                a = -ANG;
                                b = ANG;
                            case 1:
                            crouchF:
                                RUN(0x154, 0x15e, 0x12c, 0x12e)
                                break;
                            }
                        }
                        break;
                    case 0:
                        if (IsAiming(dir)) {
                            switch (dir) {
                            case 0:
                                LEAN(0x82)
                                else {
                                    int id;
                                    if (!((c_GAM_ply7 *)this)->GetText(m_6e4, &id))
                                        id = 0x32;
                                    s->m_anim = SPC_GetAnimId(id);
                                }
                                break;
                            case 2:
                                a = ANG;
                                b = -ANG;
                                s->m_anim = 0x78;
                                break;
                            case 3:
                                s->m_anim = 0x81;
                                break;
                            case 4:
                                a = -ANG;
                                b = ANG;
                                s->m_anim = 0x79;
                                break;
                            case 6:
                                a = ANG;
                                b = -ANG;
                            case 5:
                                s->m_anim = 0x79;
                                break;
                            case 7:
                                s->m_anim = 0x80;
                                break;
                            case 8:
                                a = -ANG;
                                b = ANG;
                            case 1:
                                s->m_anim = 0x78;
                                break;
                            }
                        } else {
                            switch (dir) {
                            case 0:
                                LEAN(0x82)
                                else if (IsWalkSlow()) {
                                    s->m_style = 0;
                                    s->m_anim = 0xb7;
                                } else {
                                    int id;
                                    if (m_6e4) {
                                        if (!((c_GAM_ply7 *)this)->GetText(m_6e4, &id))
                                            id = 0;
                                    } else
                                        id = 1;
                                    s->m_anim = SPC_GetAnimId(id);
                                }
                                break;
                            case 2:
                                a = ANG;
                                b = -ANG;
                                goto standF;
                            case 3:
                                RUN(0x8f, 0x99, 0x6b, 0x6d)
                                break;
                            case 4:
                                a = -ANG;
                                b = ANG;
                                goto standB;
                            case 6:
                                a = ANG;
                                b = -ANG;
                            case 5:
                            standB:
                                RUN(0x8d, 0x97, 0x65, 0x67)
                                break;
                            case 7:
                                RUN(0x8e, 0x98, 0x6a, 0x6c)
                                break;
                            case 8:
                                a = -ANG;
                                b = ANG;
                            case 1:
                            standF:
                                FORWARD
                                break;
                            }
                        }
                        break;
                    }
                    if (m_678)
                        s->m_anim = m_678->MapAnim(s->m_anim);
                }
                if (a != s->m_17c) {
                    if (a < s->m_17c) {
                        s->m_17c -= dt * 2.0f;
                        if (s->m_17c < a)
                            s->m_17c = a;
                    } else {
                        s->m_17c += dt * 2.0f;
                        if (s->m_17c > a)
                            s->m_17c = a;
                    }
                }
                if (b != s->m_178) {
                    if (b < s->m_178) {
                        s->m_178 -= dt * 2.0f;
                        if (s->m_178 < b)
                            s->m_178 = b;
                    } else {
                        s->m_178 += dt * 2.0f;
                        if (s->m_178 > b)
                            s->m_178 = b;
                    }
                }
                TickAnimBones(dt);
            }
        } else
            s->m_anim = g_10779070;
    }
    SetPoses();
    while (!g_10804014[s->m_style][s->m_anim]) {
        s->m_style = GetAnimStyle(s->m_style);
        if (!s->m_style)
            break;
    }
    found = 0;
    t = 0.0f;
    for (i = 0; i < s->m_num; i++) {
        s_GAM_layer *l = &s->m_l[i];
        float k, len;
        if (!s->m_l[i].m_flags)
            continue;
        if ((m_st.m_move & 0xf) && m_b6c > 0.1f && g_10800a78[s->m_l[i].m_anim].m_4 != -1 && m_328 < 1.5f && !g_10800a78[s->m_l[i].m_anim].m_0) {
            c_Vector3 v = m_e8;
            k = v.Len2() / m_b6c;
            if (k < 0.5f)
                k = 0.5f;
        } else
            k = 1.0f;
        l->m_t += g_10804014[s->m_l[i].m_grp][s->m_l[i].m_anim]->m_0 * l->m_speed * k * dt;
        if (s->m_l[i].m_flags & 0x10) {
            len = g_10804014[s->m_l[i].m_grp][s->m_l[i].m_anim]->Last();
            if (len < l->m_t) {
                l->m_t = len;
                if (s->m_l[i].m_anim >= 0x2bd && s->m_l[i].m_anim <= 0x2be && m_6e4 >= 100)
                    m_6e8 = 0;
            }
        } else {
            len = g_10804014[s->m_l[i].m_grp][s->m_l[i].m_anim]->Len();
            if (len <= l->m_t) {
                do
                    l->m_t -= len;
                while (l->m_t >= len);
            }
        }
        if (s->m_l[i].m_anim != s->m_anim || s->m_l[i].m_grp != s->m_style) {
            if (!(s->m_l[i].m_flags & 2)) {
                if (s->m_l[i].m_flags & 1) {
                    s->m_l[i].m_flags = s->m_l[i].m_flags & ~1 | 2;
                    l->m_10 = 0.3f - l->m_10;
                    l->m_14 = 0.3f;
                } else {
                    s->m_l[i].m_flags = s->m_l[i].m_flags & ~4 | 2;
                    l->m_10 = 0.3f;
                    l->m_14 = 0.3f;
                }
            }
        }
        if (s->m_l[i].m_flags & 1) {
            l->m_10 -= g_10804014[s->m_l[i].m_grp][s->m_l[i].m_anim]->m_0 * dt;
            if (l->m_10 < 0.0f) {
                l->m_10 = 0.0f;
                s->m_l[i].m_flags = s->m_l[i].m_flags & ~1 | 4;
                l->m_18 = 1.0f;
            } else
                l->m_18 = (l->m_14 - l->m_10) / l->m_14;
        } else if (s->m_l[i].m_flags & 2) {
            l->m_10 -= g_10804014[s->m_l[i].m_grp][s->m_l[i].m_anim]->m_0 * dt;
            if (l->m_10 < 0.0f) {
                s->m_l[i].m_flags = 0;
                l->m_18 = 0.0f;
            } else
                l->m_18 = 1.0f - (l->m_14 - l->m_10) / l->m_14;
        }
        if (s->m_l[i].m_anim == s->m_anim && s->m_l[i].m_grp == s->m_style) {
            if (s->m_l[i].m_flags) {
                found = 1;
                if (last)
                    l->m_t = len;
            } else
                t = l->m_t;
        }
    }
    for (i = 0; i < s->m_num; i++) {
        if (!s->m_l[i].m_flags && (i || GAM_HasFull(s))) {
            s->m_num--;
            for (j = i; j < s->m_num; j++)
                s->m_l[j] = s->m_l[j + 1];
            i--;
        }
    }
    if (!found) {
        if (s->m_num == 6)
            LG(1, "c_GAM_player::DoTick_Anim: too many move buffers");
        else {
            s_GAM_animW *w = g_10804014[s->m_style][s->m_anim];
            if (w && w->m_4) {
                t = start != FLT_MAX ? w->Last() * start : t;
                s_GAM_layer *l = &s->m_l[s->m_num];
                s->m_num++;
                l->m_anim = s->m_anim;
                l->m_grp = s->m_style;
                l->m_speed = GAM_SRAND() * 0.05f + 1.0f;
                if (last)
                    l->m_t = g_10804014[s->m_style][s->m_anim]->Last();
                else
                    l->m_t = t;
                l->m_flags = 1;
                if (s->m_move & 0xf)
                    l->m_flags = 0x21;
                if (g_10800a78[l->m_anim].m_0)
                    l->m_flags |= 0x10;
                l->m_18 = 0.0f;
                l->m_10 = 0.3f;
                l->m_14 = 0.3f;
            }
        }
    }
    float ph = 0.0f;
    if (m_st.m_move & 0xf)
        ph = (float)sin(GetMovePhase() * 6.28318531f);
    float k = dt > 0.1f ? 1.0f : dt * 10.0f;
    m_st.m_184 = (1.0f - k) * m_st.m_184 + ph * k;
    for (i = 0; i < s->m_numAdd; i++) {
        s_GAM_animAdd *e = &s->m_add[i];
        e->m_4 += e->m_c * dt;
        if (s->m_add[i].m_4 >= e->m_8) {
            s->m_add[i] = s->m_add[--s->m_numAdd];
            i--;
        }
    }
}
