// What an AI player has seen or heard.
#include <math.h>
#include <stdlib.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_cam { int _00[5]; float m_14; };
class c_GAM_drv7 {
public:
#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
    VT10(0) VT10(1)
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam();                    // +0x70
#undef VT10
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_aiItem;
class c_SC_anim4b8 {
public:
    float Func_101b0520(float f, int a, int b, int c); // 0x101b0520
    int m_0;
};
struct s_GAM_animHdr { int _00[2]; float m_08; unsigned int m_0c; };
struct s_GAM_life { int _0[2]; float m_8; };
class c_GAM_aiS;
struct c_GAM_ply8 {
    int _00[2];
    int m_8;                        // side
    int m_c;                        // group
    int _10;
    int m_14;                       // vehicle
    int _18[0x2e];
    c_Vector3 m_d0;                 // +0xd0
    int _dc[6];
    int m_f4, m_f8;
    int _fc[0x75];
    s_GAM_life *m_2d0;              // +0x2d0
    int _2d4[0x15];
    float m_328;                    // +0x328
    int _32c[0x63];
    c_SC_anim4b8 m_4b8;             // +0x4b8
    int _4bc[0x6f];
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0xec];
    s_GAM_animHdr **m_a2c;          // +0xa2c
    int _a30[0xe];
    int m_a68, m_a6c;
};

class c_GAM_aiS {
public:
    void UpdateOcc();                               // 0x101a4040
    __forceinline void Stop()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
    }
    c_GAM_ply8 *m_0;
    int _04[7];
    int m_20;
    int _24[0xb];
    int m_50;
    int _54[3];
    int m_60;
    int _64[0x43];
    int m_170;
    int _174[0x42];
    int m_27c;
    int _280[8];
    float m_2a0, m_2a4;
    int _2a8[0x1b];
    int m_314;
    int _318[0x20b];
    float m_b44;
    int _b48[9];
    float m_b6c;
    int _b70[0xc];
    float m_ba0;
    float m_ba4;
    int _ba8[0x78];
    float m_d88;
    int m_d8c;
    float m_d90;
    c_Vector3 m_d94;
    c_Vector3 m_da0;
};

class c_GAM_noises {
public:
    void Add(int id, c_Vector3 *pos);               // 0x100c87d0
    int m_0;
};
struct s_GAM_e920 {
    int _00[8];
    c_GAM_noises m_20;
};
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
    float m_rel[10][10];
};
extern c_GAM_e920Tab g_106adef0;

struct s_GAM_animRef { int m_anim; float m_04; };
extern s_GAM_animRef g_1080bf58[2][32];
extern unsigned int g_1080c874[2];

void GAM_AiSay(c_GAM_ply8 *p, int what, float a, float b, int c); // 0x101c1fa0

class c_GAM_aiMask {
public:
    int Accepts(s_GAM_aiItem *it);                  // 0x101928c0
};

struct s_GAM_seenEnt {
    c_Vector3 m_pos;                // +0x00
    c_GAM_ply8 *m_who;              // +0x0c
    float m_a;                      // +0x10
    float m_b;                      // +0x14
    float m_t;                      // +0x18
    float m_t2;                     // +0x1c
};

#define GAM_MIN(a, b) ((a) < (b) ? (a) : (b))

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return z * z + y * y + x * x;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return (float)sqrt(z * z + y * y + x * x);
}

class c_GAM_seen : public c_GAM_aiMask {
public:
    int Add(c_Vector3 *pos, c_GAM_ply8 *who, float a, float b, int c, int d, int e); // 0x10192980

    c_GAM_ply8 *m_0;
    int _04[2];
    unsigned int m_c;               // +0x0c
    int m_10;                       // +0x10
    int _14;
    s_GAM_seenEnt m_e[0x40];        // +0x18
};

// STUB: GAME 0x10192980 frame and block layout differ, logic complete
int c_GAM_seen::Add(c_Vector3 *pos, c_GAM_ply8 *who, float a, float b, int c, int d, int e)
{
    if (!m_0->m_678->m_314)
        return 0;

    {
        c_Vector3 dl;
        dl.x = pos->x - m_0->m_d0.x;
        dl.y = pos->y - m_0->m_d0.y;
        dl.z = pos->z - m_0->m_d0.z;
        float maxd = FLT_MAX;
        float range = GAM_MIN(maxd, g_1077748c->GetCam()->m_14);
        range = GAM_MIN(range, m_0->m_678->m_b44);
        if (range * range < dl.z * dl.z + dl.y * dl.y + dl.x * dl.x)
            return 0;
    }
    if (Accepts((s_GAM_aiItem *)who))
        return 0;

    c_GAM_aiS *ai = m_0->m_678;
    if (ai->m_27c == 1 && m_0->m_2d0->m_8 > 0.0f) {
      if (e && !(ai->m_d88 > 0.0f) && !m_10 && a < 0.0f && !m_0->m_14) {
        if ((ai->m_ba0 > 0.0f || m_0->m_a2c) && !ai->m_d8c) {
            if (m_0->m_a2c) {
                if (m_0->m_a68 != 1) {
                    m_0->m_a68 = 1;
                    m_0->m_a6c = 0;
                }
                s_GAM_animHdr *h = *m_0->m_a2c;
                m_0->m_678->m_d88 = (h->m_0c - 1) / h->m_08;
            } else {
                float t = ai->m_ba0;
                if (*(unsigned int *)&m_0->m_328 != 0x40000000) {
                    int g = m_0->m_328 < 1.0f ? 0 : 1;
                    s_GAM_animRef *best = 0;
                    float bestd = FLT_MAX;
                    for (unsigned int i = 0; i < g_1080c874[g]; i++) {
                        s_GAM_animRef *el = &g_1080bf58[g][i];
                        float dd = (float)fabs(t - el->m_04);
                        if (dd < bestd) {
                            bestd = dd;
                            best = el;
                        }
                    }
                    if (best) {
                        ai->m_d88 = best->m_04;
                        int anim = best->m_anim;
                        m_0->m_f8 = 0;
                        m_0->m_f4 = 0;
                        m_0->m_4b8.Func_101b0520(0.0f, anim, 0, 0);
                    }
                }
            }
            m_0->m_678->Stop();
        }
        if ((float)rand() * 3.05185094e-05f < m_0->m_678->m_ba4) {
            c_GAM_aiS *x = m_0->m_678;
            float len = x->m_d88;
            if (!x->m_d8c) {
                x->m_d8c = 1;
                x->m_da0 = *pos;
                x->m_d94 = x->m_0->m_d0;
                x->m_d90 = len;
                return 0;
            }
            if (x->m_d8c == 1)
                return 0;
            x->m_d8c = 0;
            x->Stop();
        }
      }
    }

    float r2 = 0.0f;
    if (who) {
        for (unsigned int i = 0; i < m_c; i++) {
            if (m_e[i].m_who == who) {
                s_GAM_seenEnt *p = &m_e[i];
                p->m_pos = *pos;
                p->m_b = b;
                p->m_a = a;
                if (b > 1.0f) {
                    p->m_t = p->m_t2 = 10.0f;
                    if (!(V_Dist(p->m_pos, m_0->m_d0) < 10.0f))
                        return 0;
                    return (int)p->m_who;
                }
                p->m_t = p->m_t2 = b * 8.0f + 2.0f;
                return 0;
            }
        }
    } else {
        float tol = V_Dist(*pos, m_0->m_d0) * m_0->m_678->m_b6c * 0.1f + 2.0f;
        r2 = tol * tol;
        for (unsigned int i = 0; i < m_c; i++) {
            if (!m_e[i].m_who)
                continue;
            if (V_DistSq(*pos, m_e[i].m_pos) < r2) {
                s_GAM_seenEnt *p = &m_e[i];
                if (!(p->m_a < 0.0f))
                    return 0;
                if (m_0->m_678->m_b6c < 0.1f)
                    p->m_pos = *pos;
                p->m_t = p->m_t2 = p->m_b * 8.0f + 2.0f;
                if (!(b > 1.0f)) {
                    p->m_t = p->m_t2 = b * 8.0f + 2.0f;
                    return 0;
                }
                p->m_t = p->m_t2 = 10.0f;
                if (!(V_Dist(p->m_pos, m_0->m_d0) < 10.0f))
                    return 0;
                return (int)p->m_who;
            }
        }
    }
    if (r2 == 0.0f) {
        float tol = V_Dist(*pos, m_0->m_d0) * m_0->m_678->m_b6c * 0.1f + 2.0f;
        r2 = tol * tol;
    }

    if (c)
        who = 0;
    for (unsigned int i = 0; i < m_c; i++) {
        if (m_e[i].m_who)
            continue;
        if (V_DistSq(*pos, m_e[i].m_pos) < r2) {
            s_GAM_seenEnt *p = &m_e[i];
            p->m_who = who;
            p->m_pos = *pos;
            p->m_b = b;
            p->m_a = a;
            p->m_t = p->m_t2 = b * 8.0f + 2.0f;
            return 0;
        }
    }
    if (!d && a < 0.0f && who)
        g_106adef0.Get(m_0->m_8, m_0->m_c)->m_20.Add((int)who, pos);
    if (m_c >= 0x40)
        return 0;
    s_GAM_seenEnt *p = &m_e[m_c];
    m_c++;
    p->m_who = who;
    if (a < 0.0f) {
        if (!m_10) {
            if (who)
                GAM_AiSay(m_0, 2, 3.0f, 0, 0);
        } else if (who) {
            GAM_AiSay(m_0, 3, 8.0f, 0, 0);
        }
    }
    p->m_pos = *pos;
    p->m_b = b;
    p->m_a = a;
    p->m_t = p->m_t2 = b * 8.0f + 2.0f;
    if (!(a < 0.8f))
        return 0;
    c_GAM_aiS *y = m_0->m_678;
    c_Vector3 q = y->m_0->m_d0;
    y->m_2a0 = (float)atan2(pos->x - q.x, pos->y - q.y);
    y->m_2a4 = (rand() * 6.10370189e-05f - 1.0f) * 0.6f + 2.0f;
    return 0;
}
