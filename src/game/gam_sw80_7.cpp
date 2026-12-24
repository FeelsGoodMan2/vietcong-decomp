// AI in hiding: choose a spot to look out from and shoot.
#include <math.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_Dot(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_DistSq(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_GAM_aimPar;
struct s_GAM_visRes;
struct s_GAM_aim80 {
    int m_0;
    int m_4;
    int m_8;
    float m_c;
};
class c_GAM_player {
public:
    int _00[0x32];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    c_Vector3 m_dc;                 // +0xdc
    int _e8[0x1dd];
    float m_85c;                    // +0x85c
};
struct s_GAM_spot80 {
    c_Vector3 m_pos;
    c_GAM_player *m_who;            // +0x0c
    float m_w;                      // +0x10
    int _14;
    float m_18;
    float m_1c;
};
struct s_GAM_pick80 {
    float m_d;
    int m_idx;
};
class c_GAM_aiS {
public:
    int IsLineClear(s_GAM_aimPar *a, c_Vector3 *to, c_Vector3 *from, int e); // 0x101a54e0
    int IsLineClearT(s_GAM_aimPar *a, c_Vector3 *to, float *t, c_Vector3 *from); // 0x101a5690
};
class c_GAM_visSt {
public:
    int IsHidden(c_Vector3 *from, s_GAM_visRes *res); // 0x10195f30
};

class c_GAM_ai7 {
public:
    int Func_10196b60(int force);                   // 0x10196b60
    int Func_101a5840(c_Vector3 *pos);              // 0x101a5840
    void SetSpread(float amp, float dist, int none); // 0x10196800
    int Clear(s_GAM_aim80 *a, c_Vector3 *to)
    {
        return ((c_GAM_aiS *)this)->IsLineClear((s_GAM_aimPar *)a, to, 0, 0);
    }
    int ClearT(s_GAM_aim80 *a, c_Vector3 *to, float *t)
    {
        return ((c_GAM_aiS *)this)->IsLineClearT((s_GAM_aimPar *)a, to, t, 0);
    }
    int Hidden(c_Vector3 *from) { return ((c_GAM_visSt *)this)->IsHidden(from, 0); }

    c_GAM_player *m_0;
    int _004[0x62];
    int m_18c;                      // +0x18c
    float m_190;                    // +0x190
    int _194;
    int m_198;                      // +0x198
    int _19c[2];
    s_GAM_aim80 m_1a4;              // +0x1a4
    int _1b4[0x3d];
    float m_2a8;                    // +0x2a8
    float m_2ac;                    // +0x2ac
    int _2b0[2];
    c_GAM_player *m_2b8;            // +0x2b8
    c_Vector3 m_2bc;                // +0x2bc
    float m_2c8;                    // +0x2c8
    int _2cc[0x16];
    unsigned int m_324;             // +0x324
    int _328[2];
    s_GAM_spot80 m_330[1];          // +0x330
    int _350[0x1fa];
    float m_b38;                    // +0xb38
    int _b3c[5];
    float m_b50;                    // +0xb50
    int _b54;
    float m_b58;                    // +0xb58
};

// STUB: GAME 0x10196b60 frame 4 bytes smaller, vector temporaries
int c_GAM_ai7::Func_10196b60(int force)
{
    if (m_18c == 0xc)
        COM_message("HID_TryLookOut: GAM_AI_HID_FORCEATTACKING");
    if (!force && m_b38 > m_b50) {
        m_190 = 3.0f;
        return Hidden(&m_0->m_d0);
    }
    s_GAM_pick80 list[3];
    unsigned int n = 0;
    unsigned int i;
    for (i = 0; i < m_324; i++) {
        if (m_330[i].m_w < 0.0f) {
            float d = V_DistSq(m_330[i].m_pos, m_0->m_d0);
            unsigned int k;
            for (k = 0; k < n; k++)
                if (d < list[k].m_d)
                    break;
            if (k < 3) {
                if (k < n) {
                    for (unsigned int j = n - 1; j > k; j--)
                        list[j] = list[j - 1];
                }
                list[k].m_d = d;
                list[k].m_idx = i;
                if (k == n)
                    n++;
            }
        }
    }
    if (!n) {
        m_190 = 2.0f;
        return 0;
    }
    float sum = 0.0f;
    for (i = 0; i < n; i++) {
        float r = m_330[i].m_18 / m_330[i].m_1c;
        float w = 1.0f / ((float)sqrt(list[i].m_d) * (2.0f - r * r));
        list[i].m_d = w;
        sum += w;
    }
    float rnd = rand() * 3.05185094e-05f;
    float acc = 0.0f;
    for (i = 0; i < n; i++) {
        acc += list[i].m_d / sum;
        if (rnd <= acc)
            break;
    }
    if (i >= n)
        return 1;
    int idx = list[i].m_idx;
    if (idx == -1)
        return 1;

    s_GAM_aim80 aim;
    c_Vector3 to = m_330[idx].m_pos;
    c_Vector3 first = m_330[idx].m_pos;
    unsigned int k = 0;
    for (;;) {
        aim.m_0 = 1;
        aim.m_c = (float)atan2(to.x - m_0->m_d0.x, to.y - m_0->m_d0.y);
        if (force && m_198 == 2) {
            aim.m_4 = 2;
            aim.m_8 = 1;
            if (Clear(&aim, &to))
                break;
        }
        if (m_0->m_85c < 0.7f) {
            aim.m_4 = 1;
            aim.m_8 = 1;
            if (Clear(&aim, &to))
                break;
            aim.m_8 = 2;
            if (Clear(&aim, &to))
                break;
            aim.m_8 = 3;
            if (Clear(&aim, &to))
                break;
        }
        aim.m_4 = 0;
        aim.m_8 = 1;
        if (Clear(&aim, &to))
            break;
        aim.m_8 = 2;
        if (Clear(&aim, &to))
            break;
        aim.m_8 = 3;
        if (Clear(&aim, &to))
            break;
        k++;
        if (k < m_324) {
            for (; k < m_324; k++)
                if (m_330[k].m_w < 0.0f)
                    break;
            if (k < m_324) {
                to = m_330[k].m_pos;
                idx = k;
                continue;
            }
        }
        to = first;
        float t = 1.0f;
        aim.m_4 = 1;
        aim.m_8 = 1;
        aim.m_0 = 1;
        aim.m_c = (float)atan2(first.x - m_0->m_d0.x, first.y - m_0->m_d0.y);
        if (ClearT(&aim, &to, &t))
            COM_message("crazy result 01");
        else if (!(t > 0.8)) {
            aim.m_4 = 0;
            if (ClearT(&aim, &to, &t))
                COM_message("crazy result 00");
            else if (!(t > 0.8)) {
                m_190 = 2.5f;
                return 0;
            }
        }
        break;
    }

    if (!Func_101a5840(&to)) {
        m_190 = 2.0f;
        return 0;
    }
    m_190 = GAM_Rnd1() * 0.5f + 2.5f;
    if (force)
        m_18c = 2;
    else if (Hidden(&m_0->m_d0))
        m_18c = 0xb;
    else {
        force = 1;
        m_18c = 2;
    }
    m_1a4 = aim;
    m_2bc = to;
    m_2c8 = (float)(unsigned int)aim.m_4;
    m_2b8 = m_330[idx].m_who;
    float spread = m_b58;
    int none;
    c_GAM_player *who = m_330[idx].m_who;
    if (who) {
        if (V_Dot(who->m_dc, who->m_dc) > 1.0f)
            spread = spread * 1.5f + 0.1f;
        none = who->m_c8 & 0x1000;
    } else
        none = 0;
    SetSpread(spread, V_Dist(to, m_0->m_d0), none);
    m_2a8 = aim.m_c;
    m_2ac = GAM_Rnd1() * 0.6f + 2.0f;
    return !force;
}
