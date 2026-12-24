// Swarm 79, part 2: first person hands, start of an animation.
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

// STUB: GAME 0x101ac350 block layout; emutest: no difference, uncovered are mostly repeated weapon tests
float c_GAM_sndQ::Play(int a, int *b)
{
    if (!g_1080d458)
        return 0.0f;
    if (!g_1080d458->GetWeapon() && a != 1)
        return 0.0f;
    COM_EXCP_SetProc(0, 0x85692a);
    COM_EXCP_SetProc(1, (unsigned long)this);
    COM_EXCP_SetProc(2, a);
    if (a != 1)
        m_4e8 = 0;
    COM_EXCP_SetProc(0, 0x85692b);
    switch (a) {
    case 1:
        memset(m_b8, 0, sizeof m_b8);
        m_b4 = 0;
        break;
    case 2:
        if (m_68 & 1)
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[5];
        else if ((g_1080d458->m_4bc & 0xf) && !(g_1080d458->m_4bc & 0x10))
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[13];
        else
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[1];
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = 0;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = 0xffffffff;
        m_b8[0].m_phase = 2;
        m_b4 = 1;
        break;
    case 3: {
        int k;
        if (g_1080d458->m_ac0)
            k = 16;
        else if (g_1080d458->m_328 == 2.0f)
            k = 17;
        else
            k = 2;
        Set(g_1080d458->GetWeaponDef()->m_178[k], 0, 0xfffffffe, 1);
        m_b4 = 1;
        break;
    }
    case 4:
        switch (g_1080d458->GetWeapon()->m_c8) {
        case 1:
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[7];
            m_b8[0].m_phase = 8;
            break;
        case 2:
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[18];
            m_b8[0].m_phase = 9;
            break;
        }
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = 2;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = 0xfffffffe;
        m_b4 = 1;
        break;
    case 5:
        switch (g_1080d458->GetWeapon()->m_c8) {
        case 1:
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[8];
            m_b8[0].m_phase = 6;
            break;
        case 2:
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[19];
            m_b8[0].m_phase = 7;
            break;
        }
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = 0;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = 0xfffffffe;
        m_b4 = 1;
        break;
    case 6: {
        int k = g_1080d458->m_308 ? 22 : 10;
        Set(g_1080d458->GetWeaponDef()->m_178[k], 0, 0xfffffffe, 5);
        m_b4 = 1;
        break;
    }
    case 7: {
        int k = g_1080d458->m_308 ? 21 : 9;
        Set(g_1080d458->GetWeaponDef()->m_178[k], 0, 0xffffffff, 4);
        m_b4 = 1;
        break;
    }
    case 8:
        Set(g_1080d458->GetWeaponDef()->m_178[12], 0, 0xffffffff, 3);
        m_b4 = 1;
        break;
    case 12:
        if (!g_1080d458->GetWeaponDef()->m_178[27])
            return 0.0f;
        Set(g_1080d458->GetWeaponDef()->m_178[27], 0, 0xffffffff, 13);
        m_b4 = 1;
        break;
    case 13:
        if (g_1080d458->m_308)
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[30];
        else
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[29];
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = 0;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = 0xffffffff;
        m_b8[0].m_phase = 14;
        m_b4 = 1;
        break;
    case 14:
        if (g_1080d458->m_308)
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[32];
        else
            m_b8[0].m_seq = g_1080d458->GetWeaponDef()->m_178[31];
        m_b8[0].m_weight = 1.0f;
        m_b8[0].m_mode = 0;
        m_b8[0].m_pos = 0;
        m_b8[0].m_prev = 0;
        m_b8[0].m_id = 0xffffffff;
        m_b8[0].m_phase = 15;
        m_b4 = 1;
        break;
    case 15:
        Set(g_1080d458->GetWeaponDef2()->m_178[28], 0, 0xffffffff, 16);
        m_b4 = 1;
        break;
    default:
        if ((unsigned int)a >= 9 && (unsigned int)a <= 11 && g_1080d458->GetWeapon()) {
            s_GAM_str79 *s = g_1080d458->GetWeaponDef()->m_178[a + 14];
            if (!s)
                return 0.0f;
            Set(s, 0, 0xffffffff, a + 1);
            m_b4 = 1;
        }
        break;
    }
    COM_EXCP_SetProc(0, 0x85692c);
    if (!m_b4)
        return 0.0f;
    COM_EXCP_SetProc(0, 0x85692d);
    for (unsigned int i = 0; i < m_b4; i++) {
        COM_EXCP_SetProc(0, 0x85692e);
        if (g_1080d458 && g_1080d458->GetWeapon()) {
            COM_EXCP_SetProc(0, 0x85692f);
            float fps = m_b8[i].m_seq->m_0->m_8;
            m_b8[i].m_timed = g_1080d458->GetWeapon()->SCR_GetAnimLen(m_b8[i].m_phase, &m_b8[i].m_len, fps);
        } else {
            COM_EXCP_SetProc(0, 0x856930);
            m_b8[i].m_timed = 0;
        }
    }
    COM_EXCP_SetProc(0, 0x856931);
    if (b)
        *b = m_b8[0].m_timed;
    COM_EXCP_SetProc(0, 0x856932);
    COM_EXCP_SetProc(1, m_b8[0].m_timed);
    COM_EXCP_SetProc(2, (unsigned long)m_b8[0].m_seq);
    COM_EXCP_SetProc(0, 0x856933);
    if (m_b8[0].m_timed)
        return m_b8[0].m_len;
    if (m_b8[0].m_seq)
        return m_b8[0].m_seq->Len();
    return 0.0f;
}
