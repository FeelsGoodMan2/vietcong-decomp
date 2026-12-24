// AI: the friendly soldier's follow order (point man and squad members keep formation with the player).
#include <windows.h>
#include <math.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) int REN_sphere_visible(c_Vector3 *pos, float r);
inline float V_DistSq(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_SW37_vol;
struct s_GAM_corpse;
struct s_GAM_route80 {
    unsigned int m_n;
    c_Vector3 m_p[10];
    c_Vector3 m_end;
};
class c_SW37_vols {
public:
    int Find(c_Vector3 *pos, unsigned int *count, s_SW37_vol **out); // 0x100c8040
};
class c_GAM_ai7;
struct s_GAM_hp80 {
    int _00[2];
    float m_8;
};
class c_GAM_player {
public:
    int Teleport(c_Vector3 *p, s_GAM_corpse *h);    // 0x101b56d0
    int _00[2];
    int m_8;                        // +0x08
    int m_c;                        // +0x0c
    int _10[0x2e];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0x7d];
    s_GAM_hp80 *m_2d0;              // +0x2d0
    int _2d4[0x15];
    float m_328;                    // +0x328
    int m_32c;                      // +0x32c
    int _330[0xd2];
    c_GAM_ai7 *m_678;               // +0x678
    int _67c[3];
    int m_688;                      // +0x688
    int _68c[0x18];
    int m_6ec;                      // +0x6ec
    c_Vector3 m_6f0[10];            // +0x6f0
    int _768[0x3d];
    float m_85c;                    // +0x85c
    int _860[0x96];
    float m_ab8;                    // +0xab8
    int _abc[0x1f];
    float m_b38;                    // +0xb38
};
extern c_GAM_player *g_1080d458;

struct s_GAM_pos {
    c_Vector3 m_p;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};
class c_GAM_e920Tab {
public:
    c_SW37_vols *Get(int side, unsigned int i);     // 0x100c5dc0
    int Func_100c6020(c_GAM_player *p, c_Vector3 *pos, int *mode, int *run, int *a, s_GAM_route80 *route); // 0x100c6020
};
class s_GAM_plRef {
public:
    c_GAM_player *Get();                            // 0x100cdfa0
};
extern float g_106adef0[10][10];
extern s_GAM_plRef g_106b4508;
extern int g_106b4514;
extern int g_106b4518;

class c_GAM_ai7 {
public:
    int Func_101a7ac0(float dt);                    // 0x101a7ac0
    void Func_101a69c0(float dt, unsigned int n, s_SW37_vol **vols); // 0x101a69c0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    int LeaderMode()
    {
        if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c) {
            if (g_1080d458->m_328 == 2.0f)
                return 2;
            if (!(g_1080d458->m_328 < 1.0f))
                return 1;
        }
        return 0;
    }
    void SetState(int s, float t)
    {
        if (m_c44 > 0.0f && t > m_c44 && m_c40 == s)
            return;
        m_c40 = s;
        m_c44 = t;
        m_c48 = 0;
    }

    c_GAM_player *m_0;
    int _004[0x5b];
    int m_170;                      // +0x170
    int _174[3];
    c_Vector3 m_180;                // +0x180
    int _18c[0x14];
    int m_1dc;                      // +0x1dc
    int _1e0[0x16];
    int m_238;                      // +0x238
    float m_23c;                    // +0x23c
    int m_240;                      // +0x240
    int _244[2];
    int m_24c;                      // +0x24c
    int _250[0x25];
    int m_2e4;                      // +0x2e4
    int m_2e8;                      // +0x2e8
    int m_2ec;                      // +0x2ec
    int _2f0[0xe];
    int m_328;                      // +0x328
    int _32c[0x219];
    int m_b90;                      // +0xb90
    int _b94[0x2b];
    int m_c40;                      // +0xc40
    float m_c44;                    // +0xc44
    int m_c48;                      // +0xc48
    int _c4c[9];
    int m_c70;                      // +0xc70
    int _c74[0x56];
    int m_dcc;                      // +0xdcc
    int _dd0[0xd];
    int m_e04;                      // +0xe04
    int _e08[0x20];
    int m_e88;                      // +0xe88
};

// STUB: GAME 0x101a7ac0 register choice and store order
int c_GAM_ai7::Func_101a7ac0(float dt)
{
    m_dcc = 0;
    if (m_1dc)
        return 1;
    c_GAM_player *p = m_0;
    if (p->m_688)
        return 1;
    if (m_c70)
        return 1;
    if (p->m_ab8 > 0.0f)
        return 1;
    if (p->m_b38 > 0.0f)
        return 1;
    if (p->m_c8 & 0x404000)
        return 1;
    if (!(p->m_2d0->m_8 > 0.0f))
        return 1;
    if (p->m_678 && p->m_678->m_e04)
        return 1;
    if (!m_328 && !g_106b4518 && g_106b4514 && g_106b4508.Get() == m_0 && !m_c70 && g_1080d458) {
        ((s_GAM_pos *)&g_1080d458->m_d0)->Dist2(m_0->m_d0);
        return 1;
    }
    unsigned int n;
    s_SW37_vol *vols[8];
    c_SW37_vols *gr = ((c_GAM_e920Tab *)g_106adef0)->Get(m_0->m_8, m_0->m_c);
    if (gr) {
        n = 8;
        if (!gr->Find(&m_0->m_d0, &n, vols))
            COM_message("gr->FakeEnemy_Get() error");
    } else
        n = 0;
    if (n) {
        if (m_238 == 3)
            m_238 = 1;
        m_24c = 1;
        Func_101a69c0(dt, n, vols);
        return 1;
    }
    m_24c = 0;
    c_Vector3 to;
    if (m_238) {
        if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c) {
            to = g_1080d458->m_d0;
            if ((float)sqrt(((s_GAM_pos *)&m_0->m_d0)->Dist2(g_1080d458->m_d0)) > 35.0f) {
                to.z += 0.2f;
                MoveTo(&to, -1, 0.0f);
                m_23c = 10.0f;
                return 0;
            }
        }
    }
    int mode;
    int run;
    int a;
    s_GAM_route80 route;
    switch (m_238) {
    case 0: {
        c_GAM_player *q = m_0;
        q->m_6ec = 0;
        for (int i = 0; i < 10; i++)
            q->m_6f0[i] = q->m_d0;
        return 1;
    }
    case 1:
        mode = m_0->m_678->LeaderMode();
        switch ((unsigned int)mode) {
        case 0:
            m_0->m_678->SetState(2, GAM_Rnd1() * 2.0f + 3.0f);
            break;
        case 1:
        case 2:
            m_0->m_678->SetState(3, GAM_Rnd1() * 2.0f + 3.0f);
            break;
        }
        if (!((c_GAM_e920Tab *)g_106adef0)->Func_100c6020(m_0, &to, &mode, &run, &a, &route))
            return 1;
        if (V_DistSq(m_0->m_d0, to) > 100.0f && !REN_sphere_visible(&m_0->m_d0, 4.0f)
            && !REN_sphere_visible(&to, 4.0f)) {
            to.z += 0.05f;
            if (m_0->Teleport(&to, (s_GAM_corpse *)&route))
                return 1;
        }
        m_2ec = a;
        if (g_1080d458 && g_1080d458->m_32c) {
            if (run)
                m_2e4 = 2;
            else {
                m_dcc = 1;
                m_2e4 = 0;
            }
        } else {
            if (!run)
                m_dcc = 1;
            m_2e4 = 0;
        }
        if (m_170 == 1 && (float)fabs(to.x - m_180.x) < 1.0f && (float)fabs(to.y - m_180.y) < 1.0f
            && (float)fabs(to.z - m_180.z) < 1.0f)
            break;
        MoveTo(&to, -1, 0.0f);
        m_e88 = 1;
        break;
    case 2:
        if (!((c_GAM_e920Tab *)g_106adef0)->Func_100c6020(m_0, &to, &mode, &run, &a, &route))
            return 1;
        if (route.m_n < 10 && V_DistSq(m_0->m_d0, to) > 225.0f && !REN_sphere_visible(&m_0->m_d0, 4.0f)
            && !REN_sphere_visible(&to, 4.0f)) {
            if (m_0->Teleport(&to, (s_GAM_corpse *)&route))
                return 1;
        }
        if (mode == 2)
            mode = 1;
        if ((mode && !(m_0->m_85c < 0.7f)) || m_b90)
            mode = 0;
        m_2ec = a;
        m_240 = mode;
        m_2e8 = mode;
        if (run)
            m_2e4 = 2;
        else
            m_2e4 = 0;
        if (m_170 == 1 && (float)fabs(to.x - m_180.x) < 1.0f && (float)fabs(to.y - m_180.y) < 1.0f
            && (float)fabs(to.z - m_180.z) < 1.0f)
            break;
        if (route.m_n < 10)
            MoveTo(&to, -1, 0.0f);
        else
            MoveTo(&to, -1, 0.0f);
        m_e88 = 1;
        break;
    case 3:
        return 1;
    }
    return 1;
}
