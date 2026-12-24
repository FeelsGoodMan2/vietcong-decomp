// Swarm 79, part 4: moving on a ladder.
#include <windows.h>
#include <string.h>
#include <math.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b) { return c_Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { return c_Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { return c_Vector3(a.x * f, a.y * f, a.z * f); }
inline float V_Len(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }

struct s_GAM_seq79 { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_str79 { s_GAM_seq79 *m_0; };
struct s_GAM_animW { int m_0; s_GAM_str79 *m_4; };
extern s_GAM_animW *g_10804014[];

struct s_GAM_input {                // SIZE 0xe8
    float m_dt;
    float m_right, m_left;          // +0x4
    float m_down, m_up;             // +0xc
    int _14;
    int m_18, m_1c;                 // forwards, backwards
    int _20[2];
    int m_28;                       // jump
    int _2c[0x2f];
};
void GAM_GetInput(s_GAM_input *in, float dt);       // 0x10175ef0

struct s_GAM_ladder {
    int _00[0x19];
    c_Vector3 m_64;                 // +0x64 foot
    c_Vector3 m_70;                 // +0x70 top
    int _7c[6];
    c_Vector3 m_94[2];              // +0x94 where to get on and off
    int _ac[4];
    float m_bc;                     // +0xbc length
    float m_c0;                     // +0xc0 direction
    float m_c4;
};
struct s_GAM_aiS {
    int _0[0x396];
    int m_e58;                      // +0xe58
};
class c_GAM_cursor {
public:
    unsigned int Get04();                           // 0x10102d30
    int m_0;
};
extern c_GAM_cursor g_10778120;

class c_GAM_player {
public:
    int LADDER_DoTick(float dt, int a);             // 0x1017fcc0
    int Func_1017fad0(int a);                       // 0x1017fad0
    void SphDO_Add();                               // 0x10172480
    __forceinline int LADDER_GetAnim()
    {
        switch (m_b0c) {
        case 0:
            return -1;
        case 1:
            return 0;
        case 2:
            return m_b18 == 0.0f ? 0x3a2 : 0x3a4;
        case 3:
            return m_b18 == 0.0f ? 0x3a3 : 0x3a5;
        case 4:
            return 0x3a8;
        case 5:
            return 0x3a6;
        case 6:
            return 0x3a7;
        default:
            COM_message("c_GAM_player::LADDER_GetAnim() failed");
            return -1;
        }
    }

    int m_0;
    int m_4;
    int _8[0x30];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    c_Vector3 m_dc;                 // +0xdc
    int _e8[3];
    float m_f4, m_f8, m_fc;         // +0xf4
    float m_100, m_104;
    int _108[0x86];
    float m_320;
    int _324;
    float m_328;
    int _32c[0x75];
    int m_500;                      // +0x500
    int _504[0x41];
    int m_608;                      // +0x608
    int _60c[0x1b];
    s_GAM_aiS *m_678;
    int _67c[0x123];
    s_GAM_ladder *m_b08;            // +0xb08
    int m_b0c;                      // 0 none, 1 going to it, 2 getting on, 3 getting off, 4 waiting, 5 up, 6 down
    float m_b10;                    // time in the animation
    float m_b14;                    // its length
    float m_b18;                    // rung
    float m_b1c;                    // next rung
    float m_b20, m_b24;             // view angles
    float m_b28;
};
extern c_GAM_player *g_1080d458;

// STUB: GAME 0x1017fcc0 vector temporaries, frame layout; emutest: no difference, the input keys are not reached by it
int c_GAM_player::LADDER_DoTick(float dt, int a)
{
    if (!m_b0c)
        return 0;
    int fpv = this == g_1080d458 && g_10778120.Get04() == 3;
    s_GAM_input in;
    int dir;                        // not set for other kinds of players, as in the original
    memset(&in, 0, sizeof in);
    if (m_4 == 1) {
        if (a)
            GAM_GetInput(&in, dt);
        m_b20 += in.m_up * in.m_dt * 0.01f + in.m_down * in.m_dt * -0.01f;
        m_b24 += in.m_left * in.m_dt * 0.01f + in.m_right * in.m_dt * -0.01f;
        if (m_b20 < -1.4f)
            m_b20 = -1.4f;
        if (m_b20 > 1.4f)
            m_b20 = 1.4f;
        if (m_b24 < -2.5f)
            m_b24 = -2.5f;
        if (m_b24 > 2.5f)
            m_b24 = 2.5f;
        float v = m_b20 * 0.5f;
        float lo, hi;
        if (m_328 > 1.0f) {
            float k = 2.0f - m_328;
            float l = 1.0f - k;
            float aim = m_320;
            float noaim = 1.0f - m_320;
            k *= 1.55f;
            lo = (aim * -0.45f + noaim * -0.25f) * l - k;
            hi = (aim * 0.6f + noaim * 0.15f) * l + k;
        } else {
            lo = -1.55f;
            hi = 1.55f;
        }
        if (v > hi)
            v = hi;
        else if (v < lo)
            v = lo;
        m_f4 = v;
        dir = 0;
        if (in.m_18) {
            if (!in.m_1c)
                dir = m_b20 > 0.0f ? -1 : 1;
        } else if (in.m_1c)
            dir = m_b20 > 0.0f ? 1 : -1;
    } else if (m_4 == 3) {
        switch (m_678->m_e58) {
        case 1:
            dir = 1;
            break;
        case 2:
            dir = -1;
            break;
        default:
            COM_message("AI ladder undefined phase");
        }
    }

    switch (m_b0c) {
    case 1: {
        int there = 1;
        int k;
        c_Vector3 d;
        if (m_b18 == 0.0f) {
            d = V_Sub(m_b08->m_64, m_b08->m_94[0]);
            k = 0;
        } else {
            k = 1;
            d = V_Sub(m_b08->m_94[1], m_b08->m_70);
        }
        float cur = m_fc;
        float want = COM_hlp_SetZero2Pi((float)atan2(d.x, d.y));
        cur = COM_hlp_SetZero2Pi(cur);
        float diff = COM_hlp_GetAnglesDiff(cur, want);
        if (fabs(diff) > 0.01f) {
            float f = dt * 10.0f / (float)fabs(diff);
            if (f < 1.0f)
                diff *= f;
            there = 0;
            m_104 = m_100 = m_fc = diff + cur;
        } else {
            m_fc = want;
            m_100 = want;
            m_104 = want;
        }
        const c_Vector3 &to = m_b08->m_94[k];
        c_Vector3 e = V_Sub(to, m_d0);
        float len = V_Len(e);
        if (len > 0.01) {
            dt = dt / len;
            if (dt < 1.0f)
                e = V_Mul(e, dt);
            m_d0.x += e.x;
            m_d0.y += e.y;
            m_d0.z += e.z;
            return 1;
        }
        m_d0 = to;
        if (there) {
            m_b10 = 0;
            m_608 = 0;
            m_b28 = 0;
            m_b0c = 2;
        }
        return 1;
    }
    case 2: {
        float cur = m_f8;
        float want = COM_hlp_SetZero2Pi(0.0f);
        cur = COM_hlp_SetZero2Pi(cur);
        float diff = COM_hlp_GetAnglesDiff(cur, want);
        float f = dt * 10.0f / (float)fabs(diff);
        if (f < 1.0f)
            diff *= f;
        m_f8 = diff + cur;
        m_b10 += dt;
        s_GAM_seq79 *s = g_10804014[LADDER_GetAnim()]->m_4->m_0;
        float len = (float)(s->m_frames - 1) / s->m_fps;
        if (len < m_b10) {
            m_b0c = 4;
            m_b10 = 0;
            m_500 = 0;
            break;
        }
        m_b28 = m_b10 / len * m_b08->m_c4;
        return 1;
    }
    case 5: {
        s_GAM_seq79 *s = g_10804014[LADDER_GetAnim()]->m_4->m_0;
        m_b14 = (float)s->m_frames / s->m_fps;
        m_b10 += dt;
        m_b18 += (dt + dt) / m_b14;
        if (m_b10 < m_b14)
            break;
        m_b18 = m_b1c;
        if (dir > 0) {
            m_b10 -= m_b14;
            m_b1c += 2.0f;
            break;
        }
        if (!fpv)
            m_500 = 0;
        m_b0c = 4;
        goto wait;
    }
    case 6: {
        s_GAM_seq79 *s = g_10804014[LADDER_GetAnim()]->m_4->m_0;
        m_b14 = (float)s->m_frames / s->m_fps;
        m_b10 += dt;
        m_b18 -= (dt + dt) / m_b14;
        if (m_b10 < m_b14)
            break;
        m_b18 = m_b1c;
        if (dir < 0) {
            m_b10 -= m_b14;
            m_b1c -= 2.0f;
            break;
        }
        if (!fpv)
            m_500 = 0;
        m_b0c = 4;
    }
    case 4:
    wait:
        if (dir) {
            if (dir > 0) {
                m_b0c = 5;
                m_b1c += 2.0f;
            } else {
                m_b0c = 6;
                m_b1c -= 2.0f;
            }
            m_b10 = 0;
        }
        break;
    case 3:
        goto off;
    default:
        return 1;
    }

    if (m_b18 < 0.0f)
        m_b18 = 0;
    else {
        float top = m_b08->m_bc - 5.0f;
        if (!(top < m_b18)) {
            c_Vector3 d = V_Sub(m_b08->m_70, m_b08->m_64);
            float len = V_Len(d);
            if (len > 0.0f)
                d = V_Mul(d, 1.0f / len);
            m_d0 = V_Add(m_b08->m_64, V_Mul(d, m_b18 * 0.35f));
            if (in.m_28 && Func_1017fad0(0))
                return 0;
            return 1;
        }
        m_b18 = top + 0.001f;
    }
    m_b10 = 0;
    m_b0c = 3;
off:
    if (m_b10 == 0.0f) {
        m_500 = 0;
        if (m_b18 == 0.0f)
            m_d0 = m_b08->m_94[0];
        else
            m_d0 = m_b08->m_94[1];
    }
    m_b10 += dt;
    s_GAM_seq79 *s = g_10804014[LADDER_GetAnim()]->m_4->m_0;
    float len = (float)(s->m_frames - 1) / s->m_fps;
    m_b14 = len;
    if (len > m_b10) {
        m_b28 = (1.0f - m_b10 / len) * m_b08->m_c4;
        return 1;
    }
    m_dc = c_Vector3(0, 0, 0);
    if (m_678)
        m_678->m_e58 = 0;
    m_c8 &= ~0x400;
    float ang = m_b08->m_c0 + m_b24 + 3.14159274f;
    m_b08 = 0;
    m_b0c = 0;
    m_fc = ang;
    m_100 = ang;
    m_104 = ang;
    SphDO_Add();
    return 1;
}
