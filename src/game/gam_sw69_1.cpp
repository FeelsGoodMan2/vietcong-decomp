// Swarm 69, part 1: AI forced jump (FJ) tick.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
class c_Vector2;
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) int COM_MAI_Get(float x, float y, float *z);
__declspec(dllimport) int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r);
class c_GAM_player;
int GAM_PL_IsNearLine(c_Vector3 *a, c_Vector3 *b, float r, c_GAM_player *skip);    // 0x1018ee40

class c_GAM_1080c540 {
public:
    unsigned int m_0[12];
    int m_30[12][10];
};
extern c_GAM_1080c540 g_1080c540;

struct s_GAM_2d0 { int _00[2]; float m_8; };
struct s_GAM_aiS;
class c_GAM_player {
public:
    float ClampPitch(float x)
    {
        float lo, hi;
        if (m_328 <= 1.0f) {
            lo = -1.55f;
            hi = 1.55f;
        } else {
            float u = 2.0f - m_328;
            float t = m_320;
            float v = 1.0f - u;
            float w = 1.0f - m_320;
            float a = w * -0.25f;
            float b = t * -0.45f;
            lo = (a + b) * v - u * 1.55f;
            hi = (w * 0.15f + t * 0.6f) * v + u * 1.55f;
        }
        if (x > hi)
            x = hi;
        else if (x < lo)
            x = lo;
        return x;
    }
    void ResetPhase(float t)
    {
        m_328 = t;
        m_30c = 0;
        m_310 = 0;
        m_314 = 0;
        m_318 = 0;
        m_31c = 0;
        m_320 = 0;
        m_324 = 0;
    }
    void SetAng(float a)
    {
        m_fc = a;
        m_100 = a;
        m_104 = a;
    }
    void Set_dc(float x, float y, float z)
    {
        m_dc = x;
        m_e0 = y;
        m_e4 = z;
    }

    int _00[2];
    int m_8, m_c, m_10;
    int _14[45];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    float m_dc, m_e0, m_e4;         // +0xdc
    int _e8[3];
    float m_f4;                     // +0xf4
    int _f8;
    float m_fc, m_100, m_104;       // +0xfc
    int _108[0x72];
    s_GAM_2d0 *m_2d0;               // +0x2d0
    int _2d4[14];
    int m_30c, m_310, m_314, m_318; // +0x30c
    char m_31c;
    char _31d[3];
    float m_320;                    // +0x320
    int m_324;
    float m_328;                    // +0x328
    int _32c[3];
    unsigned char m_338;            // +0x338
    char _339[3];
    int _33c[0x71];
    int m_500;                      // +0x500
    int _504[2];
    int m_50c;                      // +0x50c
    float m_510;
    int _514[2];
    float m_51c;                    // +0x51c
    int _520[3];
    int m_52c;                      // +0x52c
    float m_530;
    int _534[2];
    float m_53c;                    // +0x53c
    int _540[0x4e];
    s_GAM_aiS *m_678;               // +0x678
    int _67c[0x10f];
    float m_ab8;                    // +0xab8
    int _abc[0x1f];
    float m_b38;                    // +0xb38
};

struct s_GAM_aiS {
    void UpdateOcc();                               // 0x101a4040
    void Func_1019a550(int anim, float ang);        // 0x1019a550
    int ForcedJumpTick(float dt);                   // 0x1019a050

    c_GAM_player *m_0;
    int _04[7];
    int m_20;                       // +0x20
    int _24[11];
    int m_50;                       // +0x50
    int _54[3];
    int m_60;                       // +0x60
    int _64[0x43];
    int m_170;                      // +0x170
    int _174[0x324];
    int m_e04;                      // +0xe04
    int _e08[5];
    int m_e1c;                      // +0xe1c
    c_Vector3 m_e20;                // +0xe20
    int m_e2c;                      // +0xe2c
    float m_e30, m_e34, m_e38;      // +0xe30
    c_Vector3 m_e3c;                // +0xe3c
    c_Vector3 m_e48;                // +0xe48
};

static __forceinline bool GAM_FjBlocked(c_GAM_player *p)
{
    return p->m_ab8 > 0.0f || p->m_b38 > 0.0f || (p->m_c8 & 0x404000) || p->m_2d0->m_8 <= 0.0f
        || (p->m_678 && p->m_678->m_e04);
}

static __forceinline c_Vector3 V_AddA(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: GAME 0x1019a050
int s_GAM_aiS::ForcedJumpTick(float dt)
{
    if (GAM_FjBlocked(m_0)) {
        switch (m_e1c) {
        case 2:
            m_e1c = 0;
            break;
        }
        return 0;
    }
    switch (m_e1c) {
    case 2: {
        m_e30 = dt + m_e30;
        if (m_e30 < m_e34) {
            float t = m_e30 / m_e34;
            m_0->m_d0 = V_AddA(V_Mul(m_e3c, t), m_e48);
            char text[128];
            sprintf(text, "AN: %d/%2.2f/%2.3f %d/%2.2f/%2.3f FJ: %d  %2.2f/%2.2f", m_0->m_50c, m_0->m_51c,
                    m_0->m_510, m_0->m_52c, m_0->m_53c, m_0->m_530, m_e2c, m_e30, m_e34);
            m_0->SetAng(m_e38);
            m_0->m_f4 = m_0->ClampPitch(0.0f);
            return 1;
        }
        LG(3, "Fjump done: %d/%d/%d:  %2.2f %2.2f %2.2f", m_0->m_8, m_0->m_c, m_0->m_10, m_e20.x, m_e20.y,
           m_e20.z);
        c_Vector3 p = m_e20;
        m_0->m_d0 = p;
        m_e1c = 0;
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
        m_0->m_500 = 0;
        m_0->ResetPhase(1.0f);
        m_0->Set_dc(0, 0, 0);
        break;
    }
    case 1: {
        if (!(m_0->m_338 & 1))
            break;
        c_Vector3 d = V_Sub(m_e20, m_0->m_d0);
        if ((float)fabs(d.z) <= 0.5f) {
            float l = (float)sqrt(d.x * d.x + d.y * d.y);
            if (l < 6.0f) {
                int k = (int)(l + l);
                if (g_1080c540.m_0[k]) {
                    int anim = g_1080c540.m_30[k][rand() % g_1080c540.m_0[k]];
                    if (anim) {
                        float ang = COM_hlp_SetZero2Pi((float)atan2(d.x, d.y));
                        float z;
                        if (COM_MAI_Get(m_0->m_d0.x, m_0->m_d0.y, &z) && (float)fabs(m_0->m_d0.z - z) < 0.3f
                            && COM_MAI_CanWalk((c_Vector2 *)&m_0->m_d0, (c_Vector2 *)&m_e20, 0.4f)
                            && !GAM_PL_IsNearLine(&m_0->m_d0, &m_e20, 0.8f, m_0))
                            Func_1019a550(anim, ang);
                    }
                }
            }
        }
        break;
    }
    }
    return 0;
}
