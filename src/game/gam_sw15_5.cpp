// Weapon resupply, hit animations, file send queue, breath under water.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
inline float GAM_Rnd(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
class c_ISKE;
__declspec(dllimport) void ISKE_FlyOff_AttHead(c_ISKE *s);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long k);

extern HANDLE g_1077774c;
extern int g_10777d28;

struct s_GAM_ammoMax { short m_max; short _02; };
extern s_GAM_ammoMax g_1082f95a[];
struct s_GAM_wpMode { short m_ammo; short _02[25]; };
struct s_GAM_wpInfo {
    int m_0;
    int _04[28];
    int m_74;
    int _78[3];
    float m_84;
    int _88[8];
    short _a8;
    s_GAM_wpMode m_aa[2];
};
class c_GAM_weapon {
public:
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0
    s_GAM_wpInfo *m_0;
};
class c_GAM_mpPl {
public:
    int Func_10157640(int a);                       // 0x10157640
    int m_id;
    int _04[3];
    int m_10;
};
struct s_GAM_state { int _00[2]; float m_8; float m_c; float m_10; };
struct s_GAM_ai { int _00[903]; int m_e1c; };
struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW { int _00; s_GAM_animInfo **m_4; };
extern s_GAM_animW *g_10804014[];
class c_GAM_shake { public: void Add(float v); };   // 0x101c2770
extern c_GAM_shake g_108125f0;
class c_GAM_player;
extern c_GAM_player *g_1080d458;
extern float g_106adef0[][10];
c_GAM_weapon *GAM_WEAP_Create(c_GAM_player *pl, int id, int arg); // 0x101c6940
int GAM_UsesAmmo(int id);                           // 0x101d0e50
int GAM_10163170(int to, float v);                  // 0x10163170
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800

class c_GAM_player {
public:
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    c_Vector3 GetViewOffs(int a) { float t = m_328; return GetViewOffset(t, a); }
    void RemoveWeapon(c_GAM_weapon *w)
    {
        for (unsigned int i = 0; i < 20; i++) {
            if (m_3f8[i] == w) {
                if (m_448 == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_448 = 0;
                    m_44c = 0;
                }
                if (m_3f8[i]) {
                    m_3f8[i]->Release();
                    m_3f8[i] = 0;
                }
                m_3a8[i] = 0;
                return;
            }
        }
    }
    void GiveWeapon(int slot, int id)
    {
        if (m_3f8[slot])
            RemoveWeapon(m_3f8[slot]);
        m_3a8[slot] = id;
        c_GAM_weapon *w = GAM_WEAP_Create(this, id, 0);
        m_3f8[slot] = w;
        if (w && w->m_0->m_84 < 1.0f)
            w->m_0->m_84 = 2.0f;
    }
    void SetHitAnim(int id, int n);
    void Resupply(int full, int extra);
    void PlayHitAnim(int part);
    void UpdateBreath(float dt);

    int _00;
    int m_4;
    int m_8;
    int _0c[48];
    unsigned int m_cc;
    int _d0[15];
    c_GAM_mpPl *m_10c;
    int _110[112];
    s_GAM_state *m_2d0;
    int _2d4[21];
    float m_328;
    int _32c[19];
    c_ISKE *m_378;
    int _37c[11];
    int m_3a8[20];
    c_GAM_weapon *m_3f8[20];
    c_GAM_weapon *m_448;
    int m_44c;
    int _450;
    short m_454[32];
    int _494[27];
    int m_500;
    int _504[93];
    s_GAM_ai *m_678;
    int _67c[114];
    float m_844;
    float m_848;
    float m_84c;
    float m_850;
    float m_854;
    float m_858;
    float m_85c;
    int _860[2];
    float m_868;
    int m_86c;
    int m_870;
    int _874[65];
    float m_978;
    float m_97c;
    int _980[78];
    float m_ab8;
};

// FUNCTION: GAME 0x10187fe0
void c_GAM_player::Resupply(int full, int extra)
{
    if (full && g_10777d28 == 1) {
        if (!m_8) {
            if (!m_3f8[4] && m_10c->Func_10157640(4) && m_10c->m_10 != 2)
                GiveWeapon(4, 0x3b);
        } else {
            if (!m_3f8[5] && m_10c->Func_10157640(5) && m_10c->m_10 != 2)
                GiveWeapon(5, 0x32);
        }
    }
    for (unsigned int i = 0; i < 20; i++) {
        for (unsigned int j = 0; j < 2; j++) {
            if (!m_3f8[i])
                continue;
            switch (m_3f8[i]->m_0->m_74) {
            case 5:
                if (full && m_10c->Func_10157640(4))
                    m_454[19] = g_1082f95a[19].m_max;
                break;
            case 11:
                if (full && m_10c->Func_10157640(5))
                    m_454[23] = g_1082f95a[23].m_max;
                break;
            case 8:
                if (g_10777d28 == 1 && !extra)
                    break;
                if (full)
                    m_454[20] = g_1082f95a[20].m_max;
                break;
            case 9:
                if (full)
                    m_454[22] = g_1082f95a[22].m_max;
                break;
            default:
                if (full || GAM_UsesAmmo(m_3f8[i]->m_0->m_0) || g_10777d28 == 1) {
                    short t = m_3f8[i]->m_0->m_aa[j].m_ammo;
                    if (t)
                        m_454[t] = g_1082f95a[t].m_max;
                }
                break;
            }
        }
    }
}

inline float GAM_AnimLen(int id) { return ((*g_10804014[id]->m_4)->m_frames - 1) / (*g_10804014[id]->m_4)->m_fps; }

inline void c_GAM_player::SetHitAnim(int id, int n)
{
    float t;
    if (!g_10804014[id])
        return;
    if (m_86c)
        m_500 = 0;
    m_86c = id;
    m_870 = n;
    t = m_848 = m_868 = GAM_AnimLen(id);
    m_844 = t;
    m_84c = GAM_Rnd1() * t * 0.4f;
    m_850 = GAM_Rnd1() * t * 0.4f;
    if (m_848 > 0.0f) {
        float k = m_848 / m_844;
        m_854 = k * m_84c;
        m_858 = k * m_850;
    }
    m_ab8 = m_868 < m_ab8 ? m_ab8 : m_868;
    if (this == g_1080d458)
        g_108125f0.Add(100.0f);
}

// STUB: GAME 0x1017b270 play block placed after the switches instead of after the first case
void c_GAM_player::PlayHitAnim(int part)
{
    int id, n;
    if (part == 6 && !(m_cc & 4))
        ISKE_FlyOff_AttHead(m_378);
    if ((m_cc & 8) || m_4 != 3 || m_2d0->m_8 <= 0.0f || m_678->m_e1c == 2)
        return;
    id = -1;
    if (m_328 == 0.0f) {
        switch (part) {
        case 0: id = 0x353; break;
        case 1: id = 0x35d; break;
        case 2: id = 0x32b; break;
        case 3: id = 0x335; break;
        case 4: id = 0x33f; break;
        case 5: id = 0x349; break;
        case 6: id = 0x360; break;
        }
    } else if (m_328 <= 1.0f) {
        switch (part) {
        case 0: id = m_86c ? 0x35b : 0x361; break;
        case 1: id = m_86c ? 0x362 : 0x35e; break;
        case 2: id = m_86c ? 0x359 : 0x32c; break;
        case 3: id = m_86c ? 0x35a : 0x336; break;
        case 4: id = m_86c ? 0x357 : 0x340; break;
        case 5: id = m_86c ? 0x35b : 0x34a; break;
        case 6: id = 0x361; break;
        }
    } else {
        id = 0x355;
        n = 2;
        goto play;
    }
    n = 1;
    if (id == -1)
        return;
play:
    SetHitAnim(id, n);
}

#define GAM_BreathSnd(p, who, id) \
    SNDS_PlaySound(who, id, COM_SndCtrl_Create(p, 6, 0), 6, (unsigned long)p, 0x80000e00, 0, 0)

static __forceinline float Rnd1()
{
    float r = (float)rand();
    r *= 6.103701889514923e-05f;
    return r - 1.0f;
}

static __forceinline float RndAround(float mid, float amp)
{
    return Rnd1() * amp + mid;
}

// FUNCTION: GAME 0x1017e090
void c_GAM_player::UpdateBreath(float dt)
{
    if (m_2d0->m_8 < 0.0f)
        return;
    switch (m_4) {
    case 3: {
        float t;
        if (g_1080d458 && !(g_106adef0[g_1080d458->m_8][m_8] < 0.0f))
            return;
        m_97c -= dt;
        if (m_97c > 0.0f)
            return;
        m_97c = RndAround(3.2f, 0.2f);
        t = m_328;
        if (GetViewOffset(t, 1).z + 0.06f < m_85c) {
            m_978 -= m_97c;
            if (m_978 < 0.0f)
                GAM_10163170(m_10c->m_id, m_2d0->m_10 * 0.24f);
        } else
            m_978 = 24.0f;
        break; }
    case 1: {
        float t = m_328;
        if (GetViewOffset(t, 1).z < m_85c) {
            if (m_978 > 3.0f && m_978 - dt <= 3.0f)
                GAM_BreathSnd(this, COM_SndExt_GetPlayer(4), 0x2ab1);
            if (m_978 > 8.0f && m_978 - dt <= 8.0f)
                GAM_BreathSnd(this, COM_SndExt_GetPlayer(4), 0x2ab1);
            m_978 -= dt;
            if (m_978 < 0.0f) {
                m_97c -= dt;
                if (m_97c < 0.0f) {
                    float k = Rnd1() * 0.2f + 1.0f; m_97c = k * 1.6f;
                    GAM_BreathSnd(this, COM_SndExt_GetPlayer(4), 0x2aae);
                    GAM_10163170(m_10c->m_id, m_2d0->m_10 * 0.12f);
                }
            }
        } else {
            if (m_978 < 12.0f)
                SNDS_PlaySound(0, 0x2ab0, COM_SndCtrl_Create(this, 6, 0), 6, (unsigned long)this, 0x80000e00, 0, 0);
            m_978 = 24.0f;
        }
        break; }
    }
}

struct s_GAM_msg3 { char m_0; char m_1; char m_2; };
extern s_GAM_msg3 g_1079ca84;
class c_GAM_fileSend {
public:
    void Reset();                                   // 0x1016c090
    int SendPart(unsigned int max);                 // 0x1016cb10
    void Tick(float dt)
    {
        if (m_0 && m_10 == 4) {
            m_50 -= dt;
            if (m_50 < 0.0f) {
                g_1079ca84.m_0 = (char)0x80;
                g_1079ca84.m_1 = 3;
                g_1079ca84.m_2 = (char)m_8;
                GAM_NetSend(m_c, &g_1079ca84, 3, 1, 0);
                m_10 = 5;
            }
        }
        if (!m_0)
            m_68 += dt;
    }
    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int _14[15];
    float m_50;
    int _54[5];
    float m_68;
    int _6c[6];
};
class c_GAM_sendQueue {
public:
    void Update(float dt);
    int _00;
    unsigned int m_num;
    c_GAM_fileSend *m_arr;
    c_GAM_fileSend *m_c;
    unsigned int m_10;
    int m_14[128];
    unsigned int m_214;
    float m_218;
    float m_21c;
};

// STUB: GAME 0x1016d180 max() loads one operand instead of both
void c_GAM_sendQueue::Update(float dt)
{
    unsigned int i;
    for (i = 0; i < m_num; i++)
        m_arr[i].Tick(dt);
    if (m_c)
        m_c->Tick(dt);
    for (unsigned int n = 0; n < m_num; n++) {
        if (m_arr[n].m_10 == 5) {
            m_arr[n].Reset();
            m_num--;
            m_arr[n] = m_arr[m_num];
            n--;
        }
    }
    if (m_c && m_c->m_10 == 5) {
        m_c->Reset();
        if (m_c) {
            HeapFree(g_1077774c, 0, m_c);
            m_c = 0;
        }
    }
    if (m_num) {
        m_214 = (unsigned int)m_218 / m_num;
        if (m_214 < 0x400)
            m_214 = 0x400;
        else if (m_214 > 0x2800)
            m_214 = 0x2800;
    }
    for (i = 0; i < m_num; i++) {
        if (m_10 < 128 && m_arr[i].m_10 == 2) {
            m_14[m_10] = m_arr[i].m_c;
            m_10++;
            m_arr[i].m_10 = 3;
        }
    }
    if (((float)m_214 > m_218 ? (float)m_214 : m_218) * 1.2f > m_21c)
        m_21c += dt * m_218;
    while (m_10 && m_214 < m_21c) {
        for (i = 0; i < m_num; i++) {
            if (m_arr[i].m_c == m_14[0]) {
                if (m_arr[i].SendPart(m_214)) {
                    if (m_arr[i].m_10 != 5)
                        m_arr[i].m_10 = 4;
                } else
                    m_arr[i].m_10 = 2;
            }
        }
        m_10--;
        memcpy(m_14, m_14 + 1, m_10 * 4);
        m_21c -= m_214;
    }
}
