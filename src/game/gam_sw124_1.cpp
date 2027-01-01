// Swarm 124, part 1: AI player orders (follow/visit), burning, resupply, looking around.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdio.h>

class c_Vector2 {
public:
    float x, y;
};
class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return z * z + y * y + x * x;
}
struct s_sphere { c_Vector3 m_pos; float m_r; };
class c_ske_skelet;
class c_ske_stream;
class c_ISKE;
class c_GAM_aiS;
class c_GAM_player;

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_BURN_GetBurning(s_sphere *s);
__declspec(dllimport) int COM_WP_GetNearestWithoutFire(s_sphere *s, float r, c_Vector3 *v);
__declspec(dllimport) void ISKE_BURN_ClearArea(c_ISKE *iske, unsigned long area);
__declspec(dllimport) int COM_MSHDEF_GetEyeTexShift(c_ske_skelet *s, c_Vector3 *dir, c_Vector2 *out);
__declspec(dllimport) void COM_MSHDEF_GetEyeTexShiftRanges(c_Vector2 *lo, c_Vector2 *hi);

struct s_GAM_wdef124 { int _00[0x1d]; int m_74; };
struct s_GAM_wpn124 { s_GAM_wdef124 *m_0; };
struct s_GAM_life124 { int _00[2]; float m_8; float m_c; float m_10; };
class c_SC_anim4b8 {
public:
    float Func_101b0520(char *name, c_ske_stream *s, int b, int c); // 0x101b0520
};
struct s_GAM_iske124 { c_ske_skelet *m_0; };

class c_GAM_player {
public:
    void USE_DoHeal(c_GAM_player *who, unsigned int n);   // 0x1017a9a0
    void USE_GiveAmmo(c_GAM_player *who);                 // 0x1017ab70
    void Resupply(int full, int extra);                   // 0x10187fe0
    float AmmoRatio();                                    // 0x101b59d0
    int SameId(c_GAM_player *p) { return m_8 == p->m_8 && m_c == p->m_c; }
    int m_0;
    int m_4;
    int m_8, m_c;
    int m_10;
    int _14[0x2d];
    unsigned int m_c8, m_cc;
    c_Vector3 m_d0;
    int _dc[6];
    int m_f4, m_f8;
    int _fc[0x75];
    s_GAM_life124 *m_2d0;           // +0x2d0
    int _2d4[0x29];
    s_GAM_iske124 *m_378;           // +0x378
    int _37c[0x1f];
    s_GAM_wpn124 *m_3f8[20];        // +0x3f8
    int _448[0x1c];
    char m_4b8[0x1c0];              // +0x4b8 animation
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0xc3];
    int m_988[6];                   // +0x988
};
extern c_GAM_player *g_1080d458;
extern c_GAM_player *g_1080c774[];
extern unsigned int g_1080c770;
extern char *g_10211044[];

struct s_GAM_group { int _00[3]; unsigned int m_num; c_GAM_player **m_arr; int _14[579]; };
struct s_GAM_groups { s_GAM_group *m_0; int _04[6]; };
extern s_GAM_groups g_106ae090[];
extern float g_106adef0[10][10];

void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

// Random number from -1 to 1.
#define RND() (rand() * 6.10370189e-05f - 1.0f)

struct s_GAM_seenEnt { c_GAM_player *p; unsigned int n; };

class c_GAM_aiS {
public:
    int Func_101975d0(float dt);                    // 0x101975d0
    int Follow(c_GAM_player *p, int first);         // 0x10197ea0
    int FollowPlayer(int first);                    // 0x10197fb0
    int Visit(c_GAM_player *p, int first);          // 0x101980d0
    void Func_10197c60();                           // 0x10197c60
    void Func_101981e0(float dt);                   // 0x101981e0
    void Func_10199c60(float dt);                   // 0x10199c60
    void Func_1019a850(float dt);                   // 0x1019a850
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void Disturb(c_GAM_player *p, int a);           // 0x101a3b20
    void UpdateOcc();                               // 0x101a4040

    __forceinline void Stop()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
    }

    c_GAM_player *m_0;                  // +0x0
    int _04[7];
    int m_20;                           // +0x20
    int _24[11];
    int m_50;                           // +0x50
    int _54[3];
    int m_60;                           // +0x60
    int _64[0x43];
    int m_170;                          // +0x170
    int _174[0x1a];
    int m_1dc;                          // +0x1dc
    c_GAM_player *m_1e0;                // +0x1e0
    int _1e4[0x1b];
    int m_250;                          // +0x250
    int m_254;                          // +0x254
    float m_258;                        // +0x258
    int _25c[0x33];
    int m_328;                          // +0x328
    int _32c[0x251];
    int m_c70;                          // +0xc70
    int _c74;
    float m_c78;                        // +0xc78
    unsigned int m_c7c;                 // +0xc7c
    s_GAM_seenEnt m_c80[8];             // +0xc80
    int _cc0[0x33];
    int m_d8c;                          // +0xd8c
    float m_d90;                        // +0xd90
    c_Vector3 m_d94;                    // +0xd94
    c_Vector3 m_da0;                    // +0xda0
    int _dac[0x3a];
    float m_e94;                        // +0xe94
};

static __forceinline bool IsWounded_101975d0(s_GAM_life124 *hp)
{
    return (hp->m_8 > -hp->m_10 && hp->m_8 < 0.0f) || (hp->m_8 > 0.0f && hp->m_8 < hp->m_c);
}

// FUNCTION: GAME 0x101975d0
int c_GAM_aiS::Func_101975d0(float dt)
{
    switch (m_1dc) {
    default:
        return 0;
    case 4:
        if (V_DistSq(m_0->m_d0, m_1e0->m_d0) < 4.0f)
            return 0;
        return FollowPlayer(0);
    case 3: {
        c_GAM_player *p = m_1e0;
        if (V_DistSq(m_0->m_d0, p->m_d0) < 1.0f) {
            m_0->USE_GiveAmmo(p);
            return 1;
        }
        return Visit(p, 0);
    }
    case 1: {
        c_GAM_player *p = m_1e0;
        if (!IsWounded_101975d0(p->m_2d0))
            return 0;
        if (V_DistSq(m_0->m_d0, p->m_d0) < 1.0f) {
            m_0->USE_DoHeal(p, 2);
            return 1;
        }
        return Follow(p, 0);
    }
    }
}

// STUB: GAME 0x101981e0 frame 4 bytes off, block layout
void c_GAM_aiS::Func_101981e0(float dt)
{
    if (m_0->m_c8 & 0x100) {
        s_sphere s;
        s.m_pos = m_0->m_d0;
        s.m_r = 4.0f;
        if (COM_BURN_GetBurning(&s)) {
            if (m_170 != 1) {
                c_Vector3 v;
                s.m_r = 15.0f;
                if (COM_WP_GetNearestWithoutFire(&s, 5.0f, &v))
                    MoveTo(&v, -1, 0.0f);
            }
            return;
        }
        Stop();
    }
    if (m_250 == 4) {
        float t = m_258;
        float nt = t - dt;
        m_258 = nt;
        if (t > 0.5f && nt <= 0.5f) {
            ISKE_BURN_ClearArea((c_ISKE *)m_0->m_378, m_254);
            m_0->m_988[m_254] = 0;
        }
        if (nt < 0.0f)
            m_250 = 0;
    }
    if (m_250 == 0) {
        c_GAM_player *p = m_0;
        if (p->m_c8 & 0x100) {
            int i = rand() % 6;
            if (!(*(float *)&p->m_988[i] > 0.0f)) {
                int start = i;
                do {
                    if (++i == 6)
                        i = 0;
                    if (i == start)
                        return;
                } while (!(*(float *)&p->m_988[i] > 0.0f));
            }
            m_254 = i;
            m_250 = 4;
            char name[256];
            sprintf(name, "g\\characters\\anims\\spec\\%s.stg", g_10211044[i]);
            m_0->m_f8 = 0;
            m_0->m_f4 = 0;
            m_258 = ((c_SC_anim4b8 *)m_0->m_4b8)->Func_101b0520(name, 0, 0, 0);
        }
    }
}

// STUB: GAME 0x10197c60 register allocation
void c_GAM_aiS::Func_10197c60()
{
    if (m_1dc != 0 && m_1dc != 3)
        return;
    c_GAM_player *me = m_0;
    if (me->m_10 == 1 && me->m_678 && g_1080d458 && g_1080d458->SameId(me->m_678->m_0))
        return;
    for (unsigned int i = 0; i < 20; i++) {
        s_GAM_wpn124 *w = me->m_3f8[i];
        if (w) {
            switch (w->m_0->m_74) {
            case 2:
                return;
            case 3:
                goto found;
            }
        }
    }
    return;
found:
    me->Resupply(0, 0);
    if (m_c70)
        return;
    int side = m_0->m_8;
    int grp = m_0->m_c;
    int low = m_0->m_678->m_328 == 0;
    c_GAM_player *best = 0;
    float bestR = 1.0f;
    unsigned int n = g_106ae090[side].m_0[grp].m_num;
    for (unsigned int k = 0; k < n; k++) {
        c_GAM_player *p = g_106ae090[side].m_0[grp].m_arr[k];
        if (p == m_0)
            continue;
        if (p->m_4 != 3)
            continue;
        if (!(p->m_2d0->m_8 > 0.0f))
            continue;
        if (m_e94 != 0.0f && !(V_DistSq(m_0->m_d0, p->m_d0) < m_e94))
            continue;
        float r = p->AmmoRatio();
        if (r < bestR) {
            bestR = r;
            best = p;
        }
    }
    if ((low ? bestR <= 0.75f : bestR <= 0.3f) && best) {
        GAM_AiSay(best, 1, 0.0f, 0.0f, 0);
        Visit(best, 1);
        return;
    }
    m_1dc = 0;
}

static __forceinline float V_Dist2D(const c_Vector3 *b, const c_Vector3 *a)
{
    c_Vector3 t = *b;
    float x = a->x - t.x, y = a->y - t.y;
    return (float)sqrt(y * y + x * x);
}

// FUNCTION: GAME 0x10199c60
void c_GAM_aiS::Func_10199c60(float dt)
{
    if (!m_d8c)
        return;
    if (m_c70)
        return;
    switch (m_d8c) {
    case 1:
        m_d90 -= dt;
        if (m_d90 < 0.0f) {
            m_d8c = 2;
            m_d90 = RND() * 2.0f + 8.0f;
        }
        break;
    case 2:
        m_d90 -= dt;
        if (m_d90 > 0.0f) {
            if (m_170 != 1)
                MoveTo(&m_da0, -1, 0.0f);
        } else {
            m_d8c = 3;
            m_d90 = RND() + 5.0f;
        }
        break;
    case 3:
        Stop();
        m_d90 -= dt;
        if (m_d90 <= 0.0f) {
            m_d8c = 4;
            m_d90 = 30.0f;
        }
        break;
    case 4:
        m_d90 -= dt;
        if (m_d90 > 0.0f) {
            if (m_170 == 1)
                return;
            c_Vector3 *home = &m_d94;
            if (V_Dist2D(home, &m_0->m_d0) > 0.6f) {
                MoveTo(home, -1, 0.2f);
                return;
            }
        }
        m_d8c = 0;
        break;
    }
}

struct s_GAM_eyeOwner { int _00[0xde]; s_GAM_iske124 *m_378; };
inline float V_Step(float d, float max)
{
    if (fabs(d) > max)
        return d < 0.0f ? -max : max;
    return d;
}
inline c_Vector2 V2_Sub(const c_Vector2 &a, c_Vector2 b)
{
    c_Vector2 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}
class c_GAM_ai199e70 {
public:
    void Tick(float dt);                            // 0x10199e70
    s_GAM_eyeOwner *m_0;
    unsigned char m_4;
    unsigned char _05[3];
    c_Vector3 m_8;                  // +0x8 forced direction
    float m_14;                     // +0x14 forced time
    c_Vector2 m_18;                 // +0x18 current shift
    c_Vector2 m_20;                 // +0x20 wanted shift
    float m_28;                     // +0x28
};

// STUB: GAME 0x10199e70 frame 4 bytes off
void c_GAM_ai199e70::Tick(float dt)
{
    if (m_14 > 0.0f) {
        m_14 -= dt;
        m_28 = 0.0f;
        if (m_8.x <= FLT_MAX && m_8.x >= -FLT_MAX)
            COM_MSHDEF_GetEyeTexShift(m_0->m_378->m_0, &m_8, &m_20);
        else {
            COM_message("Rekni Erikovi: 'chyba, pohyb oci v prubehu'");
            m_14 = 0.0f;
        }
    } else {
        m_28 -= dt;
        if (m_28 < 0.0f) {
            float t = RND() * 0.4f + 2.0f;
            m_28 = t;
            if (m_4 & 1)
                m_28 = t * 0.6f;
            c_Vector2 lo, hi;
            COM_MSHDEF_GetEyeTexShiftRanges(&lo, &hi);
            float range = hi.x - lo.x;
            float r = rand() * 3.05185094e-05f;
            m_20.y = 0.0f;
            m_20.x = range * 0.5f * r + range * 0.25f + lo.x;
        }
    }
    c_Vector2 d = V2_Sub(m_20, m_18);
    float sx = dt * 0.2f;
    if ((float)fabs(d.x) > sx)
        d.x = d.x < 0.0f ? -sx : sx;
    m_18.x += d.x;
    float sy = dt * 0.1f;
    if ((float)fabs(d.y) > sy)
        d.y = d.y < 0.0f ? -sy : sy;
    m_18.y += d.y;
}

// FUNCTION: GAME 0x1019a850
void c_GAM_aiS::Func_1019a850(float dt)
{
    m_c78 -= dt;
    if (m_c78 > 0.0f)
        return;
    m_c78 = RND() * 0.1f + 0.3f;
    int side = m_0->m_8;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p == m_0)
            continue;
        if (!((g_106adef0[side][p->m_8] > 0.0f) & !(p->m_c8 & 0x2000)))
            continue;
        if (!(V_DistSq(p->m_d0, m_0->m_d0) < 0.7f * 0.7f))
            continue;
        unsigned int j;
        for (j = 0; j < m_c7c; j++) {
            if (m_c80[j].p == p) {
                if (++m_c80[j].n == 5)
                    Disturb(p, 0);
                else
                    m_c80[j].n |= 0x80000000;
                break;
            }
        }
        if (j == m_c7c && j < 8) {
            m_c80[m_c7c].p = p;
            m_c80[m_c7c].n = 0x80000000;
            m_c7c++;
        }
    }
    for (unsigned int k = 0; k < m_c7c; k++) {
        if (m_c80[k].n < 0x80000000) {
            m_c80[k] = m_c80[--m_c7c];
            k--;
        } else
            m_c80[k].n &= 0x7fffffff;
    }
}
