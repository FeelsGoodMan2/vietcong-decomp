// Screen fade after death, AI cover reaction, path point advance.
#include <windows.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };

__declspec(dllimport) void COM_SndExt_PlayerFade_All(float a, float b);
__declspec(dllimport) int SNDS_Music_PauseAll(unsigned long t);
__declspec(dllimport) int SNDS_Music_UnPauseAll(unsigned long t);
__declspec(dllimport) void COM_SndExt_PausePlayers();
__declspec(dllimport) void COM_SndExt_PlayPlayers();
struct s_INP_UniControl;
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *c);

class c_GAM_ply8 {
public:
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
};
extern c_GAM_ply8 *g_1080d458;
extern float g_10778448;                            // fade out time left
extern int g_1077844c;
extern int g_10777d30;
extern int g_107790e8, g_107790ec, g_107790f0;      // pending save
extern int g_10777858, g_10777d28, g_10777d2c, g_10777fd0;
extern unsigned int g_10777d40;
extern int g_10778084;                              // quick saves left
extern int g_1077733c;
extern s_INP_UniControl g_10777c1c, g_10777c20;
void GAM_101b89d0();                                // 0x101b89d0, quick save
int GAM_101b7660(char *name, int *info);            // 0x101b7660
void GAM_10115f40(int v);                           // 0x10115f40
int GAM_101b8ad0(int testOnly);                     // 0x101b8ad0, quick load

// STUB: GAME 0x101368c0 block layout, logic complete
void GAM_101368c0(float dt)
{
    if (g_10778448 > 0.0f) {
        if (g_10778448 == 0.2f)
            COM_SndExt_PlayerFade_All(0.2f, 0.05f);
        g_10778448 -= dt;
        if (g_10778448 <= 0.0f) {
            SNDS_Music_PauseAll(0);
            COM_SndExt_PausePlayers();
            if (g_1077844c) {
                if (!g_10777d30)
                    GAM_101b89d0();
            } else {
                if (g_1080d458 && !g_1080d458->Is_2d0_08_NotPositive() && !g_10777d30) {
                    GAM_101b7660(0, &g_107790e8);
                    if (!g_107790f0)
                        GAM_10115f40(0x84a);
                }
                g_107790e8 = 0;
                g_107790ec = 0;
                g_107790f0 = 0;
            }
            COM_SndExt_PlayPlayers();
            SNDS_Music_UnPauseAll(0);
            COM_SndExt_PlayerFade_All(0.4f, 1.0f);
        }
    }
    if (g_107790e8 && g_10778448 <= 0.0f) {
        if (!g_10777d30) {
            g_10778448 = 0.2f;
            g_1077844c = 0;
            if (!g_107790f0)
                GAM_10115f40(0x1b7f);
        } else {
            g_107790e8 = 0;
            g_107790ec = 0;
            g_107790f0 = 0;
        }
    }
    if (g_10777858 == 2 && g_10777d28 != 1 && g_10777d2c != 7 && (g_10777d2c != 2 || g_10777d40 < 0xf0000000)
        && g_1080d458 && g_10778448 <= 0.0f) {
        if (INP_UC_GetStatusJustPressed(&g_10777c1c) && !g_10777d30 && !g_10777fd0) {
            if ((unsigned int)g_10778084 > 0) {
                if (g_10778084 != -1)
                    g_10778084--;
                g_10778448 = 0.2f;
                g_1077844c = 1;
                GAM_10115f40(0x1b7f);
            } else
                GAM_10115f40(0x7db);
        }
        if (g_1077733c || INP_UC_GetStatusJustPressed(&g_10777c20)) {
            g_1077733c = 0;
            GAM_101b8ad0(0);
        }
    }
}

// ---- AI -------------------------------------------------------------------
struct c_GAM_ply9 {
    unsigned char _00[0xd0];
    c_Vector3 m_d0;
    unsigned char _dc[0x85c - 0xdc];
    float m_85c;
};

class c_GAM_ai9 {
public:
    void Func_101a8b10(float d, c_Vector3 *p);      // 0x101a8b10
    c_GAM_ply9 *m_0;
    int _004[(0x228 - 4) / 4];
    int m_228;
    float m_22c, m_230, m_234;
    int _238[(0x2e4 - 0x238) / 4];
    int m_2e4, m_2e8, m_2ec;
    int _2f0;
    int m_2f4;
    c_Vector3 m_2f8;
};

#define RND01() ((float)rand() * (1.0f / 32767.0f))

// STUB: GAME 0x101a8b10 register use of the flag, logic complete
void c_GAM_ai9::Func_101a8b10(float d, c_Vector3 *p)
{
    int near_;
    if (p) {
        c_Vector3 t = *p;
        c_Vector3 *q = &m_0->m_d0;
        float dx = q->x - t.x, dy = q->y - t.y, dz = q->z - t.z;
        near_ = dx * dx + dy * dy + dz * dz < 196.0f ? 1 : 0;
    } else
        near_ = 0;
    m_2f4 = 0;
    if (m_228) {
        if (RND01() < m_22c && m_0->m_85c < 0.7f)
            m_2e8 = 1;
        else
            m_2e8 = 0;
        if (RND01() < m_230) {
            if (p) {
                m_2f4 = 1;
                m_2f8 = *p;
            }
            m_2ec = 1;
        } else
            m_2ec = 0;
        if (!(RND01() < m_234)) {
            m_2e4 = 2;
            return;
        }
    } else {
        double dd = d;
        if (((float)rand() * (2.0f / 32767.0f) - 1.0f) * 2.0f + 6.0 <= dd && !near_)
            m_2e8 = 0;
        else {
            if (p) {
                m_2f4 = 1;
                m_2f8 = *p;
            }
            m_2e8 = rand() % 2;
        }
        if (m_2e8 && !(m_0->m_85c < 0.7f))
            m_2e8 = 0;
        if (m_2f4 && RND01() < 0.3f) {
            m_2e4 = 0;
            m_2ec = 1;
            return;
        }
        m_2ec = 0;
    }
    m_2e4 = 0;
}

// ---- path points ----------------------------------------------------------
struct s_GAM_pt920 {
    c_Vector3 m_pos;
    int m_c;
};

class c_GAM_ent920sub {
public:
    void Func_100c8570(c_Vector3 *pos, int a);      // 0x100c8570
    unsigned char _00[0x328];
    s_GAM_pt920 m_pts[63];                          // +0x328
    unsigned char _718[0x724 - 0x718];
    unsigned int m_724;                             // number of points
    unsigned int m_728;                             // current point
};

inline void GAM_Norm2(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y);
    if (l > 0.0f) {
        float s = 1.0f / l;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

// STUB: GAME 0x100c8570 x87 order and temporaries, logic complete
void c_GAM_ent920sub::Func_100c8570(c_Vector3 *pos, int a)
{
    unsigned int best = m_728;
    float bestd = FLT_MAX;
    for (unsigned int i = a ? m_728 : 0; i < m_724; i++) {
        c_Vector3 p = m_pts[i].m_pos;
        float dx = pos->x - p.x, dy = pos->y - p.y, dz = pos->z - p.z;
        float d = dx * dx + dy * dy + dz * dz;
        if (d < bestd) {
            bestd = d;
            best = i;
        }
    }
    if (best + 1 < m_724) {
        c_Vector3 p = *pos;
        c_Vector3 v1, v2;
        v1.x = m_pts[best].m_pos.x - p.x;
        v1.y = m_pts[best].m_pos.y - p.y;
        v1.z = 0.0f;
        v2.x = m_pts[best + 1].m_pos.x - m_pts[best].m_pos.x;
        v2.y = m_pts[best + 1].m_pos.y - m_pts[best].m_pos.y;
        v2.z = 0.0f;
        GAM_Norm2(&v1);
        GAM_Norm2(&v2);
        if (v2.y * v1.y + v2.x * v1.x + v2.z * v1.z < 0.0f) {
            m_728 = best + 1;
            return;
        }
    }
    m_728 = best;
}
