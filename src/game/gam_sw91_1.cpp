// Swarm 91, part 1: AI, pick a grenade target.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline void operator+=(c_Vector3 v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
    }
};
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline float V_DistSq(c_Vector3 a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
__forceinline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
__forceinline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
__forceinline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_PHS_do;
class c_cface;
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);
__declspec(dllimport) int COL_GetFirstLineCollision(c_Vector3 *p, c_Vector3 *d, float *t, c_cface **f, unsigned long a, int b);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

struct s_GAM_cam91 { int _00[5]; float m_14; };     // +0x14 far plane
class c_GAM_drv7 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12) VX4(16) VX4(20) VX4(24)
    virtual s_GAM_cam91 *GetCamera();               // +0x70
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_state91 { int _00[2]; float m_8; };    // +0x08 health
class c_weap { public: int CanReload(); };          // 0x101ca6a0
class c_GAM_player {
public:
    c_Vector3 GetViewOffset(float ph, int flags);   // 0x1018be50
    __forceinline c_Vector3 ViewPos()
    {
        if (m_14)
            return m_34;
        c_Vector3 r = m_d0;
        float t = m_328;
        r += GetViewOffset(t, 1);
        return r;
    }
    __forceinline int Stance()                      // 0 stands, 1 squats, 2 lies
    {
        if (m_328 == 2.0f)
            return 2;
        return m_328 < 1.0f ? 0 : 1;
    }
    int m_0;                        // 1 in use
    int _04;
    unsigned int m_8;               // side
    int m_c;                        // group
    int _10;
    int m_14;
    int _18[7];
    c_Vector3 m_34;
    int _40[0x22];
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;                 // speed
    int _e8[5];
    float m_fc;                     // direction
    int _100[0x74];
    s_GAM_state91 *m_2d0;
    int _2d4[0x15];
    float m_328;
    int _32c[0x47];
    c_weap *m_448;
    int _44c[0x107];
    float m_868;
    int _86c[0x85];
    float m_a80;
};
extern c_GAM_player *g_1080d458;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern int g_1080d478[2];           // throw tests per side
extern int g_1080d480;              // number of collision tests

struct s_GAM_ent920 { int _00[0x1d3]; int m_74c; };
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    float m_0[10][10];
};
extern c_GAM_teamTab g_106adef0;

class c_GAM_seen {
public:
    int Add(c_Vector3 *pos, c_GAM_player *who, float a, float b, int c, int d, int e); // 0x10192980
};

class c_GAM_ai {
public:
    int Func_1019ea00(int force, float range);
    void SetSpread(float amp, float dist, int none); // 0x10196800
    __forceinline void Aim(int mode, c_GAM_player *who, const c_Vector3 &pos)
    {
        m_2bc = pos;
        m_2bc.z -= 0.1f;
        m_2b4 = mode;
        m_2b8 = who;
        m_2c8 = m_0->m_328;
    }

    c_GAM_player *m_0;
    int _04[7];
    int m_20;
    int _24[0x5a];
    unsigned int m_18c;             // +0x18c
    int _190[0x3b];
    int m_27c;                      // +0x27c
    int _280[0xc];
    int m_2b0;                      // +0x2b0
    int m_2b4;                      // +0x2b4 1 at a player seen, 2 at a position
    c_GAM_player *m_2b8;
    c_Vector3 m_2bc;                // +0x2bc where to throw
    float m_2c8;
    int _2cc[0x13];
    c_GAM_seen m_318;               // +0x318
    int _31c[3];
    int m_328;                      // +0x328
    int _32c[0x206];
    float m_b44, m_b48, m_b4c;      // +0xb44 range; chance near and far
    int _b50[2];
    float m_b58;
    int _b5c[0x1d];
    float m_bd0;
    int _bd4[0x6d];
    float m_d88;
    int _d8c[0xf];
    float m_dc8;                    // +0xdc8 time to the next test
};

// STUB: GAME 0x1019ea00 frame layout; emutest OK 115/120 branches
int c_GAM_ai::Func_1019ea00(int force, float range)
{
    c_GAM_player *list[64];
    float dist[64];
    unsigned int i, j, k, n;
    if (!force && m_dc8 > 0.0f)
        return 0;
    if (m_0->m_868 > 0.0f || m_2b4 || m_d88 > 0.0f || !m_0->m_448 || !m_0->m_448->CanReload())
        return 0;
    if (m_0->m_a80 > 0.1f && V_LenSq(m_0->m_dc.x, m_0->m_dc.y, m_0->m_dc.z) > 0.001f)
        return 0;
    if (!m_328 && m_0->m_8)
        return 0;
    m_dc8 = GAM_Rnd1() * 0.2f + 0.8f;
    if (!m_2b0)
        return 0;
    if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c && g_106adef0.Func_100c5e00()->m_74c)
        return 0;
    if (!force && m_27c == 1 && !m_20 && (m_18c < 3 || (m_18c > 6 && m_18c != 12)))
        return 0;
    if (m_0->m_8 < 2)
        g_1080d478[m_0->m_8]++;

    float r = m_b44 > g_1077748c->GetCamera()->m_14 ? g_1077748c->GetCamera()->m_14 : m_b44;
    r = r < range ? r : range;
    c_GAM_player *me = m_0;
    float lim = r * r;
    c_Vector3 pos = me->m_d0;
    n = 0;
    for (i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p->m_0 != 1 || !(p->m_2d0->m_8 > 0.0f) || !(~p->m_c8 & 0x2000) || (p->m_cc & 1))
            continue;
        float d = V_DistSq(p->m_d0, pos);
        if (!(d < lim) || !(g_106adef0.m_0[p->m_8][me->m_8] < 0.0f))
            continue;
        d = (float)sqrt(d);
        float chance;
        if (p->m_c8 & 0x200)
            chance = 1.0f;
        else {
            chance = (d / m_b44 * (m_b4c - m_b48) + m_b48) * m_bd0;
            switch (p->Stance()) {
            case 1:
                chance *= 0.7f;
                break;
            case 2:
                chance *= 0.4f;
                break;
            }
            float v = (float)sqrt(V_LenSq(p->m_dc.x, p->m_dc.y, p->m_dc.z)) * 0.5f;
            if (v > 1.0f)
                chance *= v;
        }
        if (!((GAM_Rnd1() + 1.0f) * 0.5f < chance))
            continue;
        c_Vector3 dir = V_Sub(p->m_d0, pos);
        float a = me->m_fc;
        float b = (float)atan2(dir.x, dir.y);
        b = COM_hlp_SetZero2Pi(b);
        a = COM_hlp_SetZero2Pi(a);
        if (!(fabs(COM_hlp_GetAnglesDiff(a, b)) < 0.392699093f))
            continue;
        list[n] = p;
        dist[n] = d;
        n++;
    }
    if (!n)
        return 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j + 1 < n; j++) {
            if (dist[j] > dist[j + 1]) {
                c_GAM_player *p = list[j];
                float d = dist[j];
                list[j] = list[j + 1];
                list[j + 1] = p;
                dist[j] = dist[j + 1];
                dist[j + 1] = d;
            }
        }
    }

    c_Vector3 eye = m_0->ViewPos();
    c_Vector3 to, d;
    for (i = 0; i < n; i++) {
        c_GAM_player *p = list[i];
        to = p->ViewPos();
        d = V_Sub(to, eye);
        g_1080d480++;
        if (!COL_GetLineCollision(&eye, &d, 1, 0, 0)) {
            Aim(1, p, to);
            SetSpread(m_b58, V_Dist(to, m_0->m_d0), p->m_c8 & 0x1000);
            m_318.Add(&to, p, -1.0f, 2.0f, 0, 0, 1);
            m_dc8 = 0;
            return 1;
        }
    }
    if (force) {
        for (k = 0; k < 2; k++) {
            for (i = 0; i < n; i++) {
                c_GAM_player *p = list[i];
                to = p->ViewPos();
                if (k)
                    to.z += 1.5f;
                d = V_Sub(to, eye);
                float t;
                g_1080d480++;
                COL_GetFirstLineCollision(&eye, &d, &t, 0, 1, 0);
                if (t > 0.7) {
                    Aim(2, 0, to);
                    SetSpread(m_b58, V_Dist(to, m_0->m_d0), p->m_c8 & 0x1000);
                    m_dc8 = 0;
                    return 1;
                }
            }
        }
    }
    if (n)
        m_dc8 = 0.3f;
    return 0;
}
