// Player, part 7: sneak and vehicle seats, shaking, shouts, area health.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <float.h>

struct s_COM_sarea { int m_flags; };
struct s_COM_COL_sphdo { int _00[14]; void *m_38; };
struct s_SNDS_SpeechInfo { unsigned int m_len; int _04; };
struct s_EFF;
class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *pos, float a, float b);
__declspec(dllimport) void COM_SNEAK_GetLookVector(void *s, c_Vector3 *v);
__declspec(dllimport) void COM_SNEAK_Release(void *s);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *o);
__declspec(dllimport) int SNDS_GetSpeechInfo(unsigned long id, s_SNDS_SpeechInfo *i);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
extern HANDLE g_1077774c;

struct s_GAM_stepSnd {
    int m_snd;
    int m_ptc;
    float m_noise;
};
struct s_GAM_matDef {
    int _00[0x3b0];
    s_GAM_stepSnd *m_ec0;
};
struct s_GAM_matObj {
    int _00[14];
    s_GAM_matDef *m_38;
};
struct s_GAM_matList {
    unsigned int m_num;
    s_GAM_matObj *m_obj[1];
};
struct s_GAM_seat {
    int m_0;
    int _04;
    int m_8;
    int _0c[15];
    float m_48;
    float m_4c;
    float m_50;
    float m_54;
};
class c_GAM_veh7 {
public:
    void Enter(int id);                             // 0x101cf700
    void GetSeat(c_Vector3 *pos, c_Vector3 *rot);   // 0x101d02f0
};
class c_GAM_hitArea {
public:
    int Heal(void *info, int *res);                 // 0x10191e40
    int _00[4];
    float m_10;
    char m_14;
    char m_15;
    int _18;
};
class c_GAM_ply7;
class c_GAM_plrHP {
public:
    void Kill();
    c_GAM_ply7 *m_0;
    int _04;
    float m_8;
    int _0c;
    float m_10;
    int _14;
    unsigned int m_18;
    c_GAM_hitArea *m_1c;
};
class c_GAM_ply7 {
public:
    void StepSound(int idx);                        // 0x10177110
    void ShoutTick(float dt);                       // 0x1017bbf0
    void Shout(int id, int num, float a, float b, float c); // 0x1017ba70
    void SitDown(int veh, s_GAM_seat *seat);        // 0x1017cdf0
    void EnterVeh(c_GAM_veh7 *veh);                 // 0x1017d550
    void HideTick(float dt);                        // 0x1017e7b0
    int GetText(int id, int *txt);                  // 0x10180e00
    void SayAll();                                  // 0x10181170
    void SetAnim(int a, int b, int c);              // 0x1018e3b0
    void SetAreaHP(unsigned int area, float hp, int quick); // 0x101893a0
    void Damage(float hp, int a, int b, float c, int d); // 0x10188e70
    void AreaA(int area);                           // 0x1017b270
    void AreaB(int area);                           // 0x1017b670
    void EndSneak()
    {
        if (m_308) {
            c_Vector3 v;
            COM_SNEAK_GetLookVector(m_308, &v);
            float a = -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
            m_f4 += a;
            COM_SNEAK_Release(m_308);
            m_308 = 0;
        }
        if (m_304) {
            COM_COL_SphDO_Remove(m_304);
            if (m_304->m_38)
                HeapFree(g_1077774c, 0, m_304->m_38);
            if (m_304) {
                HeapFree(g_1077774c, 0, m_304);
                m_304 = 0;
            }
        }
    }

    int _00;
    int m_4;
    unsigned int m_8;
    int m_c;
    int _10;
    int m_14;
    void *m_18;
    s_GAM_seat *m_1c;
    int _20[3];
    float m_2c;
    float m_30;
    int _34[9];
    float m_58;
    float m_5c;
    int _60[26];
    int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[6];
    float m_f4;
    float m_f8;
    float m_fc;
    float m_100;
    float m_104;
    int _108;
    int *m_10c;
    int _110[0x6e];
    int m_2c8;
    int _2cc;
    c_GAM_plrHP *m_2d0;
    int _2d4[12];
    s_COM_COL_sphdo *m_304;
    void *m_308;
    int _30c[7];
    float m_328;
    int _32c[0x5c];
    s_GAM_matList *m_49c;
    int _4a0[0x73];
    int m_66c;
    int _670[0x70];
    int m_830;
    int m_834;
    float m_838;
    int _83c[0x61];
    float m_9c0;
    float m_9c4;
    int _9c8[0x6f];
    float m_b84;
};
inline void c_GAM_plrHP::Kill()
{
    m_8 = 0.0f;
    m_0->Damage(-m_10, 0, 0, -1.0f, 0);
}
void GAM_AiNoise(c_GAM_ply7 *p, c_Vector3 *pos, float r); // 0x1018f5d0

// STUB: GAME 0x10177110 register rotation in the material lookup
void c_GAM_ply7::StepSound(int idx)
{
    if (!m_49c->m_num)
        return;
    int night = COM_SAREA_Get(m_66c)->m_flags & 1;
    unsigned int i = 0;
    unsigned int n = m_49c->m_num;
    for (; i < n; i++) {
        s_GAM_matObj *o = m_49c->m_obj[i];
        s_GAM_stepSnd *e;
        if (night && o->m_38->m_ec0)
            e = &o->m_38->m_ec0[m_2c8 * 32 + idx + 0x2f];
        else
            e = &((s_GAM_stepSnd *)o->m_38)[m_2c8 * 32 + idx + 0x2f];
        if (e && e->m_snd) {
            SNDS_PlaySound(0, e->m_snd, COM_SndCtrl_Create(&m_d0, 1, 0), 1, (unsigned long)this, 0x80000500, 0, 0);
            float r = e->m_noise;
            if (r > 0.0f)
                GAM_AiNoise(this, &m_d0, r);
            if (e->m_ptc)
                PTC_Create_Static(e->m_ptc, &m_d0, 1.0f, 1.0f);
            return;
        }
    }
}

struct s_GAM_dir3 { float x, y, z; };
// GLOBAL: GAME 0x1080bdc0
s_GAM_dir3 g_1080bdc0[8];

// FUNCTION: GAME 0x1017c500
void GAM_InitEdges()
{
#define V3(i, a, b, c) g_1080bdc0[i].x = a, g_1080bdc0[i].y = b, g_1080bdc0[i].z = c
    V3(0, 1.0f, 0.0f, 0.0f);
    V3(1, 0.0f, 1.0f, 0.0f);
    V3(2, -1.0f, 0.0f, 0.0f);
    V3(3, 0.0f, -1.0f, 0.0f);
    V3(4, 1.0f, 0.0f, 1.0f);
    V3(5, 0.0f, 1.0f, 1.0f);
    V3(6, -1.0f, 0.0f, 1.0f);
    V3(7, 0.0f, -1.0f, 1.0f);
}

extern int g_10210f5c[];
extern int g_10210fa4[];
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

// FUNCTION: GAME 0x1017bbf0
void c_GAM_ply7::ShoutTick(float dt)
{
    if (!m_830)
        return;
    m_838 -= dt;
    if (m_838 < 0.0f) {
        float r = GAM_Rnd1() * 0.015f + 0.07f;
        int id;
        m_834++;
        if (m_834 == 3)
            m_834 = 0;
        switch (m_834) {
        case 0:
        case 2:
            id = g_10210f5c[rand() % 5 + m_830 * 5];
            break;
        case 1:
            id = g_10210fa4[rand() % 2 + m_830 * 2];
            break;
        }
        Shout(id, 800, r * 3.0f, r, r);
        m_838 = r * 4.0f;
    }
}

// FUNCTION: GAME 0x1017cdf0
void c_GAM_ply7::SitDown(int veh, s_GAM_seat *seat)
{
    m_18 = (void *)veh;
    m_14 = 2;
    m_1c = seat;
    m_2c = (seat->m_4c + seat->m_48) * 0.5f;
    m_30 = (seat->m_54 + seat->m_50) * 0.5f;
    m_58 = m_5c = FLT_MAX;
    m_f4 = 0.0f;
    m_f8 = 0.0f;
    m_104 = m_100 = m_fc;
    EndSneak();
    seat->m_0 = 1;
    seat->m_8 = m_4 == 3;
}

// FUNCTION: GAME 0x1017d550
void c_GAM_ply7::EnterVeh(c_GAM_veh7 *veh)
{
    m_14 = 4;
    m_18 = veh;
    m_1c = 0;
    m_2c = 0.0f;
    m_30 = 0.0f;
    EndSneak();
    veh->Enter(*m_10c);
    veh->GetSeat(&m_d0, (c_Vector3 *)&m_fc);
    m_f8 = 0.0f;
    m_f4 = 0.0f;
    m_100 = m_104 = m_fc;
}

struct s_GAM_grp7 {
    int _00[3];
    unsigned int m_c;
    c_GAM_ply7 **m_10;
};
class c_GAM_grpMgr {
public:
    s_GAM_grp7 *Find(int side, int id);             // 0x100c5dc0
};
extern c_GAM_grpMgr g_106adef0;

inline float GAM_Dist3(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

// FUNCTION: GAME 0x1017e7b0
void c_GAM_ply7::HideTick(float dt)
{
    if (m_9c0 == 0.0f) {
        m_c8 &= ~0x1000;
        return;
    }
    m_9c4 -= dt;
    if (m_9c4 < 0.0f) {
        m_9c4 = 4.0f;
        s_GAM_grp7 *g = g_106adef0.Find(m_8, m_c);
        if (g) {
            for (unsigned int i = 0; i < g->m_c; i++) {
                c_GAM_ply7 *p = g->m_10[i];
                if (p != this && p->m_2d0->m_8 > 0.0f && GAM_Dist3(p->m_d0, m_d0) < m_9c0) {
                    m_c8 &= ~0x1000;
                    return;
                }
            }
            m_c8 |= 0x1000;
        }
    }
}

// FUNCTION: GAME 0x10180e00
int c_GAM_ply7::GetText(int id, int *txt)
{
    switch (id) {
    case 100:
        if (m_328 == 0.0f) {
            *txt = 0x2bd;
        } else {
            *txt = 0x2be;
        }
        return 1;
    case 101:
        if (m_328 == 0.0f) {
            *txt = 0x2c7;
        } else {
            *txt = 0x2be;
        }
        return 1;
    case 102:
        if (m_328 == 0.0f) {
            *txt = 0x2c8;
        } else {
            *txt = 0x2be;
        }
        return 1;
    case 103:
        if (m_328 == 0.0f) {
            *txt = 0x2c9;
        } else {
            *txt = 0x2be;
        }
        return 1;
    case 104:
        if (m_328 == 0.0f) {
            *txt = 0x2ca;
        } else {
            *txt = 0x2be;
        }
        return 1;
    }
    return 0;
}

void GAM_SayBegin();                                // 0x1011a8b0
void GAM_SayEnd();                                  // 0x1011a8f0
void GAM_Say(int a, int b, c_GAM_ply7 *p, int c, int id, float *t, float len, int d, int e); // 0x10118ee0

static inline void PutF(float *p, float v) { *p = v; }

// FUNCTION: GAME 0x10181170
void c_GAM_ply7::SayAll()
{
    int tab[2][6] = {
        { 0x22c8, 0x22c9, 0x22ca, 0x22cb, 0x22cc, 0 },
        { 0x22c4, 0x22c5, 0x22c6, 0x22c7, 0, 0 },
    };
    if (m_8 <= 1) {
        float t = 1.0f;
        GAM_SayBegin();
        for (unsigned int i = 0; i < 6; i++) {
            int id = tab[m_8][i];
            if (id) {
                s_SNDS_SpeechInfo inf;
                float len;
                if (SNDS_GetSpeechInfo(id, &inf))
                    len = inf.m_len * 0.001f;
                else
                    len = 0.1f;
                GAM_Say(0, 0, this, 0, id, &t, len, 0, 0);
                t += len + 0.2f;
            }
        }
        GAM_SayEnd();
        SetAnim(3, 1, 0);
        m_c8 |= 0x400000;
        PutF(&m_b84, t);
        m_c8 |= 0x40000000;
    }
}

struct s_GAM_hitInfo {
    float m_hp;
    int _04[6];
};

// STUB: GAME 0x101893a0 health pointer stays in ebp and the area array is reloaded
void c_GAM_ply7::SetAreaHP(unsigned int area, float hp, int quick)
{
    c_GAM_plrHP *h = m_2d0;
    if (area >= h->m_18) {
        LG(2, "c_GAM_player::SetHealthAreaHP: area_id: %d (max is %d)", area, h->m_18);
        return;
    }
    if (h->m_1c[area].m_10 < hp) {
        s_GAM_hitInfo inf;
        int res;
        memset(&inf, 0, sizeof(inf));
        inf.m_hp = hp - h->m_1c[area].m_10;
        res = 0;
        if (h->m_1c[area].Heal(&inf, &res))
            AreaA(area);
        else if (quick)
            AreaA(area);
        else
            AreaB(area);
        switch (res) {
        case 1:
            m_2d0->Kill();
            break;
        }
    } else if (hp == 0.0f) {
        h->m_1c[area].m_10 = 0.0f;
        m_2d0->m_1c[area].m_15 = 0;
        m_2d0->m_1c[area].m_14 = 0;
    }
}

class c_GAM_shake {
public:
    void Tick(float dt);                            // 0x1017f2b0
    float m_0;
    float m_4;
    c_Vector3 m_8;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
};
inline float GAM_RndAmp(float a) { return (rand() * 6.103701889514923e-05f - 1.0f) * a; }

// FUNCTION: GAME 0x1017f2b0
void c_GAM_shake::Tick(float dt)
{
    m_0 -= dt;
    if (m_14 > 0.0f) {
        m_14 -= dt;
        m_1c -= dt;
        if (m_1c <= 0.0f) {
            c_Vector3 v;
            m_1c = m_20;
            v.x = GAM_RndAmp(m_24);
            v.y = GAM_RndAmp(m_28);
            v.z = GAM_RndAmp(m_2c);
            float k = m_14 / m_18;
            v.x *= k;
            v.y *= k;
            v.z *= k;
            m_8 = v;
            m_0 = m_4 = m_1c * 4.0f;
        }
    }
}
