// Swarm 79, part 1: first person hands, tick.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);

struct s_GAM_seq79 { int _00[2]; float m_8; unsigned int m_c; };       // frame rate, number of frames
struct s_GAM_str79 {
    s_GAM_seq79 *m_0;
    __forceinline float Len() { return (float)(m_0->m_c - 1) / m_0->m_8; }
};
struct s_GAM_weapDef {
    int _0[0x1d];
    int m_74;
    int _78;
    unsigned int m_7c;
    int _80[0x3e];
    s_GAM_str79 *m_178[34];         // +0x178 hand animations
};
class c_GAM_weapon {
public:
    int SCR_GetAnimLen(int a, float *t, float fps); // 0x101c7210
    int SCR_GetAnimTime(int a, float *t, float fps); // 0x101c7400
    s_GAM_weapDef *m_0;
    int _4[0x2f];
    unsigned int m_c0;
    int _c4;
    int m_c8;
};
struct s_GAM_aiS {
    int _0[0x301];
    unsigned int m_c04;
};
class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    __forceinline c_GAM_weapon *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    __forceinline s_GAM_weapDef *GetWeaponDef()
    {
        c_GAM_weapon *w = GetWeapon();
        return w ? w->m_0 : 0;
    }
    __forceinline s_GAM_weapDef *GetWeaponDef2()
    {
        if (!m_448 && m_4 == 3)
            EnsureWeapon();
        return m_448 ? m_448->m_0 : 0;
    }
    int _0;
    int m_4;
    int _8[0x30];
    unsigned int m_c8;
    int _cc[0x8f];
    int m_308;                      // +0x308
    int _30c[0x5];
    float m_320;
    int _324;
    float m_328;
    int _32c[0x47];
    c_GAM_weapon *m_448;
    int _44c[0x1c];
    unsigned int m_4bc;             // +0x4bc
    int _4c0[0x6e];
    s_GAM_aiS *m_678;
    int _67c[0x111];
    int m_ac0;                      // +0xac0
};
extern c_GAM_player *g_1080d458;

class c_GAM_burn { public: void Update(float dt); }; // 0x101ad540
class c_GAM_ad280 { public: void Release(); };      // 0x101ad280

struct s_GAM_fpvBuf {               // a running hand animation
    s_GAM_str79 *m_seq;
    float m_pos, m_prev;
    float m_fadeLen, m_fade;
    float m_weight;                 // +0x14
    int m_mode;                     // 0 once, 1 loop, 2 stays at the end
    unsigned int m_id;              // +0x1c
    unsigned int m_phase;
    int m_timed;                    // +0x24
    float m_len;
};
struct s_GAM_fpvPrev {              // a fading one
    s_GAM_str79 *m_seq;
    float m_pos, m_weight, m_fade, m_fadeLen;
};

class c_GAM_sndQ {                  // s_GAM_FPV of the original
public:
    float Play(int a, int *b);                      // 0x101ac350
    void Update(float dt);                          // 0x101ad960
    __forceinline void Clear()
    {
        m_48 = 0;
        m_4c = 0;
        m_50 = 0;
        m_54 = 0;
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
    }
    __forceinline void Set(s_GAM_str79 *seq, int mode, int id, int phase)
    {
        m_b8[0].m_seq = seq;
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = mode;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = id;
        m_b8[0].m_phase = phase;
    }
    int _00[0x12];
    float m_48, m_4c, m_50;
    int m_54;                       // +0x54 phase
    int m_58;
    float m_5c, m_60, m_64;
    unsigned int m_68;
    int _6c[0x12];
    unsigned int m_b4;
    s_GAM_fpvBuf m_b8[8];
    unsigned int m_218;
    s_GAM_fpvBuf m_21c[8];
    unsigned int m_37c;
    s_GAM_fpvPrev m_380[16];
    s_GAM_str79 *m_4c0[6];
    s_GAM_str79 *m_4d8;
    int _4dc[3];
    float m_4e8;                    // +0x4e8 idle time
    float m_4ec[3];
    unsigned int m_4f8;
};
extern c_GAM_sndQ g_10803618;
extern s_GAM_weapDef *g_10830114;

static __forceinline s_GAM_weapDef *SQ_WeaponDef(c_GAM_player *p)
{
    c_GAM_weapon *w = p->GetWeapon();
    return w == 0 ? 0 : w->m_0;
}

static __forceinline unsigned int SQ_Walk(unsigned int f)
{
    if (f & 2)
        return 15;
    return 14;
}

// random number from 0 to range
static __forceinline float SQ_Rnd(float range)
{
    float r = rand() * 3.05185094e-05f;
    return r * range;
}

// FUNCTION: GAME 0x101ad960
void c_GAM_sndQ::Update(float dt)
{
    ((c_GAM_burn *)this)->Update(dt);
    m_4d8 = 0;
    if (m_54) {
        m_5c += dt;
        if (!(m_5c < m_60)) {
            m_5c = 0;
            switch (m_54) {
            case 1:
                m_54 = 2;
                m_60 = m_4c0[m_58]->Len();
                break;
            case 2:
                m_54 = 3;
                m_60 = 0.2f;
                break;
            case 3:
                m_54 = 0;
                m_b4 = 0;
                m_37c = 0;
                if (m_58 == 5)
                    ((c_GAM_ad280 *)this)->Release();
                break;
            case 4:
                break;
            default:
                COM_message("s_GAM_FPV::DoTick() gen_phase error: %d", m_54);
            }
        }
        switch (m_54) {
        case 1:
            m_64 = m_5c / m_60;
            break;
        case 2:
        case 4:
            m_64 = 0;
            m_37c = 0;
            m_b4 = 1;
            m_b8[0].m_seq = m_4c0[m_58];
            m_b8[0].m_phase = 0;
            m_b8[0].m_pos = m_5c;
            m_b8[0].m_weight = 1.0f;
            return;
        case 3:
            m_64 = 1.0f - m_5c / m_60;
            break;
        }
    }
    if (!g_1080d458)
        return;
    if ((g_1080d458->m_4bc & 0xf) && !(g_1080d458->m_4bc & 0x10))
        m_68 |= 2;
    else
        m_68 &= ~2;
    if (g_1080d458->m_320 > 0.5f && g_1080d458->m_448 && !(g_1080d458->m_448->m_0->m_7c & 4))
        m_68 |= 1;
    else
        m_68 &= ~1;
    s_GAM_weapDef *def = SQ_WeaponDef(g_1080d458);
    if (m_68 & 1)
        m_4d8 = def->m_178[4];
    else if (def) {
        if (g_1080d458->m_328 < 2.0f)
            m_4d8 = def->m_178[0];
        else
            m_4d8 = def->m_178[20];
    } else
        m_4d8 = 0;

    unsigned int i, j;
    if (!(m_68 & 3) && !g_1080d458->m_ac0 && !(m_50 > 0.0f) && !(g_1080d458->m_328 > 1.0f)) {
        if (m_4e8 == 0.0f) {
            unsigned int r = rand() % 10;
            if (r > 4)
                m_4f8 = 2;
            else if (r > 1)
                m_4f8 = 1;
            else
                m_4f8 = 0;
            m_4ec[0] = SQ_Rnd(10.0f) + 11.0f;
            m_4ec[1] = SQ_Rnd(10.0f) + 21.0f;
            m_4ec[2] = SQ_Rnd(20.0f) + 30.0f;
        }
        for (i = 0; i < 3; i++) {
            if (m_4e8 < m_4ec[i] && !(dt + m_4e8 < m_4ec[i])) {
                g_10803618.Play(i + 9, 0);
                if (i == m_4f8)
                    m_4e8 = 0;
            }
        }
        m_4e8 += dt;
    } else {
        m_4e8 = 0;
        if ((m_68 & 1) && m_b8[0].m_phase >= 10 && m_b8[0].m_phase <= 12)
            Clear();
    }

    m_218 = m_b4;
    if (m_b4 > 8)
        COM_message("Kurva1");
    memcpy(m_21c, m_b8, sizeof m_21c);
    for (i = 0; i < m_b4; i++) {
        s_GAM_fpvBuf *e = &m_b8[i];
        e->m_prev = e->m_pos;
        e->m_pos += dt;
        float len = e->m_timed ? e->m_len : e->m_seq->Len();
        if (e->m_weight < 1.0f) {
            e->m_fade += dt;
            if (e->m_fadeLen > e->m_fade)
                e->m_weight = e->m_fade / e->m_fadeLen;
            else
                e->m_weight = 1.0f;
        }
        switch (e->m_mode) {
        case 0:
            if (!(e->m_pos < len)) {
                e->m_seq = 0;
                e->m_pos = len;
            }
            break;
        case 1:
            while (!(e->m_pos < len))
                e->m_pos -= len;
            break;
        case 2:
            if (e->m_pos > len)
                e->m_pos = len;
            break;
        }
    }
    for (i = 0; i < m_b4; i++) {
        if (!m_b8[i].m_seq) {
            m_b4--;
            for (j = i; j < m_b4; j++)
                m_b8[i] = m_b8[i + 1];  // i, not j, in the original as well
            i--;
        }
    }

    unsigned int ids[5];
    float w[5];
    unsigned int n;
    float aim = g_1080d458->m_320;
    w[0] = 1.0f;
    if (m_68 & 2) {
        m_48 += dt + dt;
        if (m_48 > 1.0f)
            m_48 = 1.0f;
    } else {
        m_48 -= dt + dt;
        if (m_48 < 0.0f)
            m_48 = 0.0f;
    }
    unsigned int stand, walk;
    if (def && g_1080d458->m_328 < 2.0f) {
        stand = 0;
        if (g_1080d458->GetWeapon()->m_0->m_74 == 8 && g_1080d458->GetWeapon()->m_c0 >= 2)
            stand = 26;
    } else
        stand = 20;
    if (g_1080d458->m_328 < 2.0f)
        walk = 3;
    else
        walk = SQ_Walk(g_1080d458->m_4bc & 0xff);
    if (aim == 0.0f) {
        if (m_48 == 0.0f) {
            ids[0] = stand;
            n = 1;
        } else if (m_48 == 1.0f) {
            ids[0] = walk;
            n = 1;
        } else {
            ids[0] = stand;
            ids[1] = walk;
            w[1] = m_48;
            n = 2;
        }
    } else if (aim == 1.0f) {
        if (m_48 == 0.0f) {
            ids[0] = 4;
            n = 1;
        } else if (m_48 == 1.0f) {
            ids[0] = 6;
            n = 1;
        } else {
            ids[0] = 4;
            ids[1] = 6;
            w[1] = m_48;
            n = 2;
        }
    } else {
        if (m_48 == 0.0f) {
            ids[0] = stand;
            ids[1] = 4;
            w[1] = aim;
            n = 2;
        } else if (m_48 == 1.0f) {
            ids[0] = walk;
            ids[1] = 6;
            w[1] = aim;
            n = 2;
        } else {
            float a = 1.0f - m_48;
            float b = 1.0f - aim;
            ids[0] = stand;
            ids[1] = walk;
            ids[2] = 4;
            ids[3] = 6;
            float part[4];
            part[0] = b * a;
            part[1] = b * m_48;
            part[2] = a * aim;
            part[3] = aim * m_48;
            w[3] = part[3];
            w[2] = part[2] / (part[2] + part[1] + part[0]);
            w[1] = part[1] / (part[1] + part[0]);
            n = 4;
        }
    }
    if (g_1080d458->m_328 < 2.0f && g_1080d458->m_ac0) {
        m_4c += dt * 4.0f;
        if (m_4c > 1.0f)
            m_4c = 1.0f;
    } else {
        m_4c -= dt * 4.0f;
        if (m_4c < 0.0f)
            m_4c = 0;
    }
    if (m_4c > 0.0f) {
        if (m_4c == 1.0f) {
            ids[0] = 11;
            n = 1;
        } else {
            ids[n] = 11;
            w[n] = m_4c;
            n++;
        }
    }
    if (g_1080d458->m_c8 & 1) {
        m_50 += dt;
        if (m_50 > 1.0f)
            m_50 = 1.0f;
    } else {
        m_50 -= dt;
        if (m_50 < 0.0f)
            m_50 = -0.86f;
    }
    if (m_50 > 0.0f) {
        if (m_50 < 0.5f)
            m_64 = m_50 + m_50;
        else {
            def = g_10830114;
            n = 1;
            ids[0] = 0;
            w[0] = 1.0f;
            m_64 = (1.0f - m_50) * 2.0f;
        }
    } else if (!m_54)
        m_64 = 0;
    if (!def)
        return;

    if (m_b4 && m_b8[0].m_id >= 0xffffff00) {
        for (i = m_b4 - 1; i > 0; i--) {
            if (m_b8[i].m_weight == 1.0f) {
                m_b8[0] = m_b8[i];
                m_b4 = 1;
                break;
            }
        }
    } else {
        i = 0xff;
        if (m_b4 == n && m_b4 == 1) {
            for (i = 0; i < m_b4; i++) {
                if (m_b8[i].m_seq != def->m_178[ids[i]]) {
                    i = 0xff;
                    break;
                }
            }
        }
        if (i == 0xff) {
            for (i = 0; i < n; i++) {
                m_b8[i].m_seq = def->m_178[ids[i]];
                m_b8[i].m_id = ids[i];
                m_b8[i].m_phase = 0;
                m_b8[i].m_mode = 1;
                m_b8[i].m_pos = 0;
                m_b8[i].m_prev = 0;
                m_b8[i].m_weight = w[i];
                m_b8[i].m_timed = 0;
            }
            m_b4 = n;
        }
    }

    for (i = 0; i < m_37c; i++) {
        m_380[i].m_fade -= dt;
        if (!(m_380[i].m_fade > 0.0f)) {
            m_37c--;
            for (j = i; j < m_37c; j++)
                m_380[j] = m_380[j + 1];
            i--;
        }
    }
    if (m_218 > 8)
        COM_message("Kurva2");
    for (i = 0; i < m_218; i++) {
        for (j = 0; j < m_b4; j++) {
            if (m_21c[i].m_seq == m_b8[i].m_seq)    // i, not j, in the original as well
                break;
        }
        if (j == m_b4 && (m_21c[i].m_id >= 0xffffff00 || m_218 == 1)) {
            if (m_37c < 16) {
                m_380[m_37c].m_pos = m_21c[i].m_pos;
                if (m_21c[i].m_timed) {
                    float fps = m_21c[i].m_seq->m_0->m_8;
                    if (!g_1080d458->GetWeapon()->SCR_GetAnimTime(m_21c[i].m_phase, &m_380[m_37c].m_pos, fps)) {
                        COM_message("SCR_GetAnimTime() failed 3");
                        m_380[m_37c].m_pos = 0;
                    }
                }
                m_380[m_37c].m_weight = m_21c[i].m_weight;
                m_380[m_37c].m_fadeLen = 0.2f;
                m_380[m_37c].m_fade = 0.2f;
                m_380[m_37c].m_seq = m_21c[i].m_seq;
                m_37c++;
            } else
                COM_message("this->prevbufs limit");
        }
    }
}
