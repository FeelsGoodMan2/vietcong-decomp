// swarm worker 122: player animation state, collision sphere, speech
#include <windows.h>
#include <stdlib.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_COM_COL_sphdo { int _00[14]; void *m_38; };
__declspec(dllimport) int COM_COL_SphDO_CollideStatic(s_COM_COL_sphdo *s, unsigned long n);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *o);

struct s_GAM_animInfo122b { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW122b { int m_0; s_GAM_animInfo122b **m_4; };
extern s_GAM_animW122b *g_10804014[];
extern HANDLE g_1077774c;
extern int g_1020da7c;

struct s_GAM_2d0_122 { int _00[2]; float m_8; };
struct s_GAM_ply122b {
    int _000[0xb4];
    int m_2d0_pad;                                  // +0x2d0
};

struct s_GAM_PL_678b {
    int _000[8];
    int m_20;
    int _024[0x85];
    int m_238;
    int _23c[0x10];
    int m_27c;
    int _280[0x2a];
    int m_328;
    int _32c[0x2cb];
    int m_e58;
};

struct s_GAM_b08 {
    int _00[0x2b];
    c_Vector3 m_ac;
    int _b8[2];
    float m_c0;
};

class c_GAM_player {
public:
    int Func_1017fad0(int a);                       // 0x1017fad0
    void Func_10180f30(float dt);                   // 0x10180f30
    void SphDO_Add();                               // 0x10172480

    void SetMax(int id, float v)
    {
        if (m_6e4 == id)
            m_6e8 = m_6e8 > v ? m_6e8 : v;
        else {
            m_6e4 = id;
            m_6e8 = v;
        }
    }

    int _000[0x32];
    unsigned int m_c8;                              // +0xc8
    int _0cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _0e8[5];
    float m_fc, m_100, m_104;
    int _108[0x7f];
    s_COM_COL_sphdo *m_304;                         // +0x304
    int _308[8];
    float m_328;
    int _32c[0x48];
    int m_44c;
    int _450[0xa0];
    s_GAM_2d0_122 *m_2d0_unused;                    // +0x6d0 (unused)
    int _6d4[4];
    int m_6e4;
    float m_6e8;
    int _6ec[0x2bb];
};

// The fields past 0x2d0 are reached through helpers below.
#define F(T, off) (*(T *)((char *)this + (off)))

class c_GAM_ply7 {
public:
    int GetText(int id, int *txt);                  // 0x10180e00
};

static __forceinline c_Vector3 VecScale(const c_Vector3 &v, float s)
{
    c_Vector3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

static __forceinline c_Vector3 VecNeg(const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

static __forceinline void VecSubEq(c_Vector3 &a, const c_Vector3 &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

static __forceinline void VecScaleEq(c_Vector3 &a, float s)
{
    a.x *= s;
    a.y *= s;
    a.z *= s;
}

// FUNCTION: GAME 0x1017fad0
int c_GAM_player::Func_1017fad0(int a)
{
    c_Vector3 old = m_d0;
    VecSubEq(m_d0, VecScale(F(s_GAM_b08 *, 0xb08)->m_ac, 0.5f));
    SphDO_Add();
    unsigned long mask = 5;
    if (g_1020da7c == 2)
        mask = 7;
    if (COM_COL_SphDO_CollideStatic(m_304, mask)) {
        if (m_304) {
            COM_COL_SphDO_Remove(m_304);
            if (m_304->m_38)
                HeapFree(g_1077774c, 0, m_304->m_38);
            if (m_304) {
                HeapFree(g_1077774c, 0, m_304);
                m_304 = 0;
            }
        }
        m_d0 = old;
        return 0;
    }
    m_dc = VecNeg(F(s_GAM_b08 *, 0xb08)->m_ac);
    if (a)
        VecScaleEq(m_dc, 2.0f);
    s_GAM_PL_678b *s = F(s_GAM_PL_678b *, 0x678);
    *(int *)&m_dc.z = 0x40d05422;
    if (s)
        s->m_e58 = 0;
    float v = F(s_GAM_b08 *, 0xb08)->m_c0;
    m_c8 &= ~0x400;
    F(int, 0xb08) = 0;
    F(int, 0xb0c) = 0;
    m_104 = m_100 = m_fc = v + F(float, 0xb24) + 3.14159274f;
    return 1;
}

// STUB: GAME 0x10180f30 register allocation
void c_GAM_player::Func_10180f30(float dt)
{
    if (F(float, 0xc54) == 0.0f)
        return;

    s_GAM_PL_678b *s = F(s_GAM_PL_678b *, 0x678);
    if (s->m_27c == 1 && !s->m_328 && s->m_238 == 2) {
        if (F(float, 0xc58) == 0.0f) {
            F(float, 0xc58) =
                (F(float, 0xc54) - F(float, 0xc50)) *
                ((float)rand() * (1.0f / 32767.0f)) + F(float, 0xc50);
            return;
        }

        if (F(float, 0xc58) > 0.0f) {
            if (F(float, 0xab8) > 0.0f)
                return;
            if (s->m_20 != 1)
                return;

            F(float, 0xc58) -= dt;
            if (F(float, 0xc58) > 0.0f)
                return;

            int n = rand() % 4 + 0x65;
            int id;
            if (((c_GAM_ply7 *)this)->GetText(n, &id)) {
                s_GAM_animW122b *a = g_10804014[id];
                if (a) {
                    s_GAM_animInfo122b *info = *a->m_4;
                    F(float, 0xc58) =
                        (float)(info->m_frames - 1) / info->m_fps;

                    if (F(int, 0x6e4) == n) {
                        if (F(float, 0x6e8) > F(float, 0xc58))
                            F(float, 0x6e8) = F(float, 0x6e8);
                        else
                            F(float, 0x6e8) = F(float, 0xc58);
                    } else {
                        F(int, 0x6e4) = n;
                        F(float, 0x6e8) = F(float, 0xc58);
                    }

                    F(float, 0xc58) = -0.5f - F(float, 0xc58);
                    F(float, 0xab8) = -F(float, 0xc58);
                    return;
                }
            }
            F(float, 0xc58) = 0;
        } else {
            F(float, 0xc58) += dt;
            if (F(float, 0xc58) > 0.0f)
                F(float, 0xc58) = 0;
        }
        return;
    }

    if (F(float, 0xc58) < 0.0f) {
        if (F(int, 0x6e4) == 0) {
            if (F(float, 0x6e8) > 1.0f)
                F(float, 0x6e8) = F(float, 0x6e8);
            else
                F(float, 0x6e8) = 1.0f;
        } else {
            F(int, 0x6e4) = 0;
            F(float, 0x6e8) = 1.0f;
        }
        F(float, 0xab8) = 0;
    }
    F(float, 0xc58) = 0;
}

struct s_GAM_ply122c {
    int _000[0xca];
    float m_328;
    int _32c[0x48];
    int m_44c;
    int _450[0x60];
    s_GAM_2d0_122 *m_5d0_unused;
};

class s_GAM_1017f7e0 {
public:
    void Tick(float dt);                            // 0x1017f8c0

    int Stance()
    {
        if (*(int *)&m_0->m_328 == 0x40000000)
            return 2;
        if (!(m_0->m_328 < 1.0f))
            return 1;
        return 0;
    }

    s_GAM_ply122c *m_0;
    int m_4;
    int m_8;
    int m_c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
    int m_24;
};

// FUNCTION: GAME 0x1017f8c0
void s_GAM_1017f7e0::Tick(float dt)
{
    int st = m_4;
    if (!st)
        return;
    m_14 = dt * m_10 + m_14;
    float t = m_14;
    switch (st) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        m_c = Stance() * 5 + m_8;
        break;
    case 6:
    case 7:
        m_c = m_8 + Stance();
        break;
    default:
        m_c = Stance() + m_8;
        if (!g_10804014[m_c]) {
            m_4 = 0;
            m_c = 0;
            return;
        }
        break;
    }
    s_GAM_animInfo122b *info = *g_10804014[m_c]->m_4;
    float len = (float)(info->m_frames - 1) / info->m_fps;
    if (!(t < len)) {
        if (!m_24) {
            m_4 = 0;
            return;
        }
        m_14 = len;
    }
    float w;
    if (m_14 < m_1c)
        w = m_14 / m_1c;
    else
        w = 1.0f;
    float v;
    if (!m_24) {
        float d = len - m_14;
        if (d < m_20)
            v = d / m_20;
        else
            v = 1.0f;
    } else {
        v = 1.0f;
    }
    m_18 = w < v ? w : v;
    if (st == 2 || st == 4) {
        if ((m_0->m_44c != 0x3b && m_0->m_44c != 0x32) || !((*(s_GAM_2d0_122 **)((char *)m_0 + 0x2d0))->m_8 > 0.0f))
            m_4 = 0;
    }
}
