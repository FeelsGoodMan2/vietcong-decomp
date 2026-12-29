// Swarm 124, part 4: weapon release, animation queries, spread direction.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
struct s_NOD;
class c_ISKE;
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *iske, s_NOD *n, void *h);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void EQP_Release(void *p);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void LG(unsigned long lev, char *fmt, ...);
extern HANDLE g_1077774c;
extern c_ISKE *g_1080365c;

struct s_GAM_magId { unsigned char _00[0x10]; short m_10; unsigned char _12[0xb2]; };
struct s_GAM_ammoSlot124 { short m_00; unsigned short m_02; unsigned char _04[0x30]; };
struct s_GAM_wpDesc124 {
    unsigned char _00[0x74];
    int m_74;                       // +0x74
    unsigned char _78[0x30];
    s_GAM_ammoSlot124 m_a8[1];      // +0xa8
    unsigned char _dc[0x34];
    unsigned int m_110;             // +0x110
    s_GAM_magId *m_114;             // +0x114
    unsigned char _118[0x3c];
    void *m_154;                    // +0x154
    int _158;
    void *m_15c;                    // +0x15c
    int _160;
    void *m_164;                    // +0x164
    int _168[2];
    int m_170;                      // +0x170
};
class c_GAM_player {
public:
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
    int Get_328State();                             // 0x1018c890
    short GetAmmo(short type);                      // 0x101883a0
    int m_0;
    int m_4;
    int _08[0x30];
    unsigned char m_c8;
    int _cc[0xab];
    c_ISKE *m_378;                  // +0x378
};
class s_GAM_eqpAtt {
public:
    void Detach(c_GAM_player *pl);                  // 0x100cdc50
};
extern s_GAM_eqpAtt g_106b4508;
class c_GAM_pair2 { public: void Clear(); };        // 0x1011bbb0
extern c_GAM_pair2 g_10770ec8;
void GAM_1011a6a0();                                // 0x1011a6a0

struct s_GAM_animMsg {
    int m_0;
    s_NOD *m_4;
    s_GAM_wpDesc124 *m_8;
    int m_c;
    int m_10;
    int m_14;
    c_Vector3 m_18;
    int m_24;
    int m_28;
    int m_2c;
    float m_30;
    int m_34;
    int m_38;
    int m_3c;
};

class c_GAM_weapon {
public:
    void Release();                                 // 0x101c69f0
    int SCR_GetAnimLen(int a, float *t, float fps); // 0x101c7210
    int SCR_GetAnimTime(int a, float *t, float fps); // 0x101c7400
    __forceinline short GetCurBatchMagazineId()
    {
        s_GAM_wpDesc124 *d = m_0;
        if (d->m_74)
            return 0;
        if (m_2c >= d->m_110) {
            LG(2, "c_weap::GetCurBatchMagazineId error");
            return 0;
        }
        return d->m_114[m_2c].m_10;
    }
    __forceinline int Flags()
    {
        if (m_0->m_74 != 0xc)
            return (-m_e4 << 31) + m_e8;
        return m_c0 < 2 ? 0 : 0x80000000;
    }
    __forceinline int IsSecond()
    {
        if (m_0->m_74 == 0xc && m_c0 >= 2)
            return 1;
        return 0;
    }
    __forceinline void FillMsg(s_GAM_animMsg &m, int cmd, int a, int t, float fps)
    {
        m.m_0 = cmd;
        m.m_4 = m_c;
        m.m_8 = m_0;
        m.m_c = a;
        m.m_10 = t;
        m.m_14 = 0;
        m.m_18 = m_4->GetViewPos(0);
        m.m_24 = m_2c;
        m.m_2c = m_4->Get_328State();
        m.m_34 = Flags();
        m.m_38 = IsSecond();
        m.m_30 = fps;
        short id = GetCurBatchMagazineId();
        if (m_0->m_a8[id].m_00 > 0)
            m.m_28 = m_3c[id];
        else
            m.m_28 = m_4->GetAmmo(m_0->m_a8[id].m_02);
    }

    s_GAM_wpDesc124 *m_0;           // +0x00
    c_GAM_player *m_4;              // +0x04
    int _08;
    s_NOD *m_c;                     // +0x0c
    s_NOD *m_10;                    // +0x10
    s_NOD *m_14;                    // +0x14
    s_NOD *m_18;                    // +0x18
    void *m_1c;                     // +0x1c
    int m_20;                       // +0x20
    int _24[2];
    unsigned int m_2c;              // +0x2c
    int _30[3];
    short m_3c[0x10];               // +0x3c
    char m_5c;                      // +0x5c
    char m_5d;                      // +0x5d
    char _5e[2];
    int m_60;                       // +0x60
    int _64[0x17];
    unsigned int m_c0;              // +0xc0
    int _c4[8];
    int m_e4;                       // +0xe4
    int m_e8;                       // +0xe8
};

// FUNCTION: GAME 0x101c69f0
void c_GAM_weapon::Release()
{
    switch (m_0->m_74) {
    case 6:
        if (m_4 && m_4->m_4 == 1)
            g_10770ec8.Clear();
        break;
    case 4:
        g_106b4508.Detach(m_4);
        break;
    }
    if (m_0->m_74 == 4 && (m_4->m_c8 & 2))
        GAM_1011a6a0();
    if (m_5c) {
        m_5c = 0;
        ISKE_RemAttObjExt(g_1080365c, m_c, m_0->m_154);
    }
    if (m_5d) {
        m_5d = 0;
        ISKE_RemAttObjExt(m_4->m_378, m_10, m_0->m_15c);
    }
    if (m_14 && m_60) {
        ISKE_RemAttObjExt(g_1080365c, m_14, m_0->m_164);
        m_60 = 0;
    }
    if (m_18) {
        ISKE_RemAttObjExt(m_4->m_378, m_18, m_1c);
        BES_ReleaseNOD(m_18);
        m_18 = 0;
        EQP_Release(m_1c);
        m_1c = 0;
    }
    if (m_20) {
        SCR_DeleteScript(m_20);
        m_20 = 0;
    }
    s_NOD *n = m_c;
    if (n) {
        if (m_0->m_170) {
            s_GAM_animMsg m;
            memset(&m, 0, sizeof m);
            m.m_0 = 3;
            m.m_8 = m_0;
            m.m_4 = n;
            COM_EXCP_SetProc(0, 0x63d6fc);
            COM_EXCP_SetProc(7, 0x63d6fc);
            void *r = SCR_ExecScript(m_0->m_170, &m);
            COM_EXCP_SetProc(0, 0x63d6fd);
            COM_EXCP_SetProc(7, 0x63d6fd);
            if (!r)
                COM_message("c_weap::SCR_Init: %s", SCR_GetExecError(m_0->m_170));
        }
        BES_ReleaseNOD(m_c);
    }
    if (m_14)
        BES_ReleaseNOD(m_14);
    if (m_10)
        BES_ReleaseNOD(m_10);
    c_GAM_weapon *t = this;
    if (t)
        HeapFree(g_1077774c, 0, t);
}

// STUB: GAME 0x101c7210 register allocation
int c_GAM_weapon::SCR_GetAnimLen(int a, float *t, float fps)
{
    if (m_0->m_170) {
        s_GAM_animMsg m;
        FillMsg(m, 4, a, 0, fps);
        COM_EXCP_SetProc(0, 0x63d6f6);
        COM_EXCP_SetProc(7, 0x63d6f6);
        char *r = (char *)SCR_ExecScript(m_0->m_170, &m);
        COM_EXCP_SetProc(0, 0x63d6f7);
        COM_EXCP_SetProc(7, 0x63d6f7);
        if (!r)
            COM_message("c_weap::SCR_ValidateAnim: %s", SCR_GetExecError(m_0->m_170));
        else if (*r) {
            *t = m.m_30;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x101c7400
int c_GAM_weapon::SCR_GetAnimTime(int a, float *t, float fps)
{
    if (m_0->m_170) {
        s_GAM_animMsg m;
        m.m_0 = 5;
        m.m_8 = m_0;
        m.m_4 = m_c;
        m.m_c = a;
        m.m_10 = *(int *)t;
        m.m_14 = 0;
        m.m_18 = m_4->GetViewPos(0);
        m.m_24 = m_2c;
        m.m_2c = m_4->Get_328State();
        m.m_34 = Flags();
        m.m_38 = IsSecond();
        m.m_30 = fps;
        short id = GetCurBatchMagazineId();
        if (m_0->m_a8[id].m_00 > 0)
            m.m_28 = m_3c[id];
        else
            m.m_28 = m_4->GetAmmo(m_0->m_a8[id].m_02);
        COM_EXCP_SetProc(0, 0x63d6f8);
        COM_EXCP_SetProc(7, 0x63d6f8);
        char *r = (char *)SCR_ExecScript(m_0->m_170, &m);
        COM_EXCP_SetProc(0, 0x63d6f9);
        COM_EXCP_SetProc(7, 0x63d6f9);
        if (!r)
            COM_message("c_weap::SCR_GetAnimTime: %s", SCR_GetExecError(m_0->m_170));
        else if (*r) {
            *t = m.m_30;
            return 1;
        }
    }
    return 0;
}

struct s_GAM_mat4 { float m[16]; };
s_GAM_mat4 GAM_MatMul(s_GAM_mat4 a, s_GAM_mat4 b);  // 0x10033250
s_GAM_mat4 GAM_RotZ(float a);                       // 0x100d6f60

static inline s_GAM_mat4 GAM_Ident4()
{
    s_GAM_mat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i * 5] = 1.0f;
    return r;
}
static inline s_GAM_mat4 GAM_RotX(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m = GAM_Ident4();
    m.m[5] = c;
    m.m[10] = c;
    m.m[6] = -s;
    m.m[9] = s;
    return m;
}
inline c_Vector3 GAM_Transform(const c_Vector3 &v, const s_GAM_mat4 *m)
{
    if (!m)
        return v;
    float w = 1.0f / (v.x * m->m[3] + v.y * m->m[7] + v.z * m->m[11] + m->m[15]);
    c_Vector3 r;
    r.x = (v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12]) * w;
    r.y = (v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13]) * w;
    r.z = (v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]) * w;
    return r;
}
#define RND() (rand() * 6.10370189e-05f - 1.0f)

void GAM_WEAP_AngDir(c_Vector3 *out, float spread, float heading, float pitch); // 0x101c75f0

// STUB: GAME 0x101c75f0 one matrix temporary more
void GAM_WEAP_AngDir(c_Vector3 *out, float spread, float heading, float pitch)
{
    float a, b;
    if (spread > 0.0f) {
        a = RND() * spread;
        b = RND() * spread;
    } else {
        a = 0.0f;
        b = 0.0f;
    }
    s_GAM_mat4 m = GAM_MatMul(GAM_RotZ(a + heading), GAM_RotX(b + pitch));
    *out = GAM_Transform(c_Vector3(0.0f, 1.0f, 0.0f), &m);
}
