// Swarm 60, part 5: burning hands effect.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 operator+(c_Vector3 v) const;         // 0x10020a10
};
c_Vector3 V_Scale(float s, const c_Vector3 &v);     // 0x10020f80
struct c_POS;
struct s_EFF;
class c_ske_skelet;
class c_ISKE;
__declspec(dllimport) void COM_MSHDEF_GetHandFireZone(c_ske_skelet *s, c_Vector3 *v);
__declspec(dllimport) void ISKE_BURN_ClearAll(c_ISKE *s);
__declspec(dllimport) float PTC_GetRepeat(unsigned long id);
__declspec(dllimport) s_EFF *PTC_Create(unsigned long id, c_POS *pos, float a, float b);

struct s_GAM_part605 {
    c_Vector3 m_0;
};
struct s_GAM_nod605 {
    int _00[23];
    s_GAM_part605 *m_5c;            // +0x5c
    int _60;
    unsigned int m_64;              // +0x64
    void SetPos(const c_Vector3 &v)
    {
        m_5c->m_0 = v;
        m_64 |= 4;
    }
};
class c_GAM_ply8 {
public:
    int _00[0x32];
    unsigned int m_c8;              // +0xc8
    int _cc[0xab];
    c_ISKE *m_378;                  // +0x378
    int _37c[0x181];
    int m_980[9];                   // +0x980
};
extern c_GAM_ply8 *g_1080d458;
class c_GAM_cursor {
public:
    unsigned int Get04();                           // 0x10102d30
    int m_00, m_04;
};
struct s_GAM_camState { c_GAM_cursor m_0; };
extern s_GAM_camState g_10778120;
struct s_GAM_seq605 { int _00[2]; float m_08; unsigned int m_0c; };
struct s_GAM_str605 { s_GAM_seq605 *m_0; };

class c_GAM_burn {
public:
    void Update(float dt);
    int _00[0x11];
    c_ske_skelet **m_44;            // +0x44
    int m_48, m_4c, m_50, m_54, m_58, m_5c;
    float m_60;
    int m_64, m_68, _6c;
    float m_70;                     // +0x70
    float m_74[8];                  // +0x74
    s_GAM_nod605 *m_94[8];          // +0x94
    int m_b4;
    int m_b8[0x58];                 // +0xb8
    int m_218;
    int m_21c[0x58];                // +0x21c
    int m_37c;
    int m_380[0x50];                // +0x380
    int _4c0[4];
    s_GAM_str605 *m_4d0;            // +0x4d0
};

inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

static __forceinline c_Vector3 V_AddB(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 V_MulB(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static __forceinline c_Vector3 V_SubBA(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: GAME 0x101ad540
void c_GAM_burn::Update(float dt)
{
    if (!g_1080d458 || !(g_1080d458->m_c8 & 0x100))
        return;
    if (g_10778120.m_0.Get04() != 3) {
        m_70 = 0;
        return;
    }
    if (m_70 <= 1.0f && dt + m_70 > 1.0f) {
        m_54 = 0;
        m_48 = 0;
        m_4c = 0;
        m_50 = 0;
        m_58 = 0;
        m_5c = 0;
        m_60 = 0;
        m_64 = 0;
        m_68 = 0;
        m_b4 = 0;
        memset(m_b8, 0, sizeof m_b8);
        m_218 = 0;
        memset(m_21c, 0, sizeof m_21c);
        m_37c = 0;
        memset(m_380, 0, sizeof m_380);
        if (!m_54) {
            m_54 = 1;
            m_5c = 0;
            m_60 = 0.2f;
            m_58 = 4;
        }
    }
    m_70 += dt;
    s_GAM_seq605 *s = m_4d0->m_0;
    if (m_70 > (float)(s->m_0c - 1) / s->m_08) {
        c_GAM_ply8 *p = g_1080d458;
        p->m_c8 &= ~0x100;
        memset(p->m_980, 0, sizeof p->m_980);
        ISKE_BURN_ClearAll(p->m_378);
        m_70 = 0;
        return;
    }
    c_Vector3 v[4];
    COM_MSHDEF_GetHandFireZone(*m_44, v);
    c_Vector3 pts[8];
    memcpy(pts, v, sizeof v);
    c_Vector3 d = V_SubBA(v[1], v[0]);
    pts[4] = V_AddB(v[0], V_MulB(d, 0.33f));
    pts[5] = V_AddB(v[0], V_MulB(d, 0.66f));
    c_Vector3 e = V_SubBA(v[3], v[2]);
    pts[6] = V_AddB(v[2], V_MulB(e, 0.33f));
    pts[7] = v[2] + V_Scale(0.66f, e);
    for (int i = 0; i < 8; i++) {
        m_94[i]->SetPos(pts[i]);
        m_74[i] -= dt;
        if (m_74[i] < 0.0f) {
            float r = rand() * 6.103701889514923e-05f - 1.0f;
            m_74[i] += PTC_GetRepeat(1) / (r * 0.2f + 2.0f);
            PTC_Create(1, (c_POS *)m_94[i], 0.3f, 1.0f);
        }
    }
}
