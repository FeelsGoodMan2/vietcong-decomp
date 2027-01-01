// AI: react to a seen enemy - pick an attack position around the direction to him, then fire or move.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 &operator+=(c_Vector3 b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add2(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z;
    return r;
}
inline float V_Dot(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

class c_GAM_ai7;
struct s_GAM_eDirPl;
struct s_GAM_aimPar;
struct s_GAM_aim80 {
    int m_0;
    int m_4;
    int m_8;
    float m_c;
};
struct s_GAM_wdef80 {
    int _00[0x1d];
    int m_74;
};
struct s_GAM_wpn80 {
    s_GAM_wdef80 *m_0;
};
class c_GAM_player {
public:
    c_Vector3 GetOff(int a, float b, float c, int d, int e); // 0x1018c4a0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int _00;
    int m_4;
    int m_8;
    int m_c;
    int _10[0x2e];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    c_Vector3 m_dc;                 // +0xdc
    int _e8[0xd8];
    s_GAM_wpn80 *m_448;             // +0x448
    int _44c[0x8b];
    c_GAM_ai7 *m_678;               // +0x678
    int _67c[0x78];
    float m_85c;                    // +0x85c
};
extern c_GAM_player *g_1080d458;

struct s_GAM_ent920 {
    int _00[0x1d3];
    int m_74c;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
};
class c_GAM_PLAY_infoD {
public:
    int GetEnemyDir(s_GAM_eDirPl *pl, c_Vector3 *dir); // 0x100c5920
};
class c_GAM_aiS {
public:
    int IsLineClear(s_GAM_aimPar *a, c_Vector3 *to, c_Vector3 *from, int e); // 0x101a54e0
};
extern float g_106adef0[10][10];
extern int g_10210fc4[4][8];

class c_GAM_ai7 {
public:
    void Func_10196120(c_GAM_player *p, int a);     // 0x10196120
    int Func_101a5840(c_Vector3 *pos);              // 0x101a5840
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void SetSpread(float amp, float dist, int none); // 0x10196800
    int Clear(s_GAM_aim80 *a, c_Vector3 *to, c_Vector3 *from, int e)
    {
        return ((c_GAM_aiS *)this)->IsLineClear((s_GAM_aimPar *)a, to, from, e);
    }
    s_GAM_wpn80 *GetWpn()
    {
        c_GAM_player *p = m_0;
        if (!p->m_448 && p->m_4 == 3 && p->m_678->m_c04 < 2) {
            p->SelectWeapon(2);
            if (!p->m_448) {
                p->SelectWeapon(1);
                if (!p->m_448)
                    p->SelectWeapon(0);
            }
        }
        return p->m_448;
    }

    c_GAM_player *m_0;
    int _004[0x62];
    int m_18c;                      // +0x18c
    int _190[5];
    s_GAM_aim80 m_1a4;              // +0x1a4
    int _1b4[0x32];
    int m_27c;                      // +0x27c
    c_GAM_player *m_280;            // +0x280
    float m_284;                    // +0x284
    int _288[0xc];
    c_GAM_player *m_2b8;            // +0x2b8
    c_Vector3 m_2bc;                // +0x2bc
    float m_2c8;                    // +0x2c8
    int _2cc[0xa];
    int m_2f4;                      // +0x2f4
    c_Vector3 m_2f8;                // +0x2f8
    int _304[0x215];
    float m_b58;                    // +0xb58
    int _b5c;
    float m_b60;                    // +0xb60
    int _b64[0x28];
    unsigned int m_c04;             // +0xc04
    int _c08[0x1a];
    int m_c70;                      // +0xc70
};

// STUB: GAME 0x10196120 x87 operand order and vector temporaries
void c_GAM_ai7::Func_10196120(c_GAM_player *p, int a)
{
    if (!p)
        return;
    if (!m_27c)
        return;
    if (m_c70)
        return;
    if (!GetWpn())
        return;
    if (GetWpn()->m_0->m_74)
        return;
    if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c) {
        if (((c_GAM_teamTab *)g_106adef0)->Func_100c5e00()->m_74c)
            return;
    }
    if (m_280 && m_280 != p)
        return;
    if (!a && m_284 > 0.0f)
        return;
    m_284 = (1.0f - m_b60) * 4.0f + 1.0f;

    s_GAM_aim80 aim;
    aim.m_0 = 1;
    c_Vector3 to = p->GetOff(1, 0.0f, 0.0f, 0, 0);
    to += p->m_d0;
    c_Vector3 dir;
    ((c_GAM_PLAY_infoD *)g_106adef0)->GetEnemyDir((s_GAM_eDirPl *)m_0, &dir);
    unsigned int n = (unsigned int)(m_b60 * 8.0f);
    if (n > 8)
        n = 8;
    int r = rand() % 4;
    c_Vector3 from = m_0->m_d0;
    c_Vector3 base = m_0->m_d0;
    unsigned int i = 0;
    for (;;) {
        c_Vector3 d = V_Sub(to, from);
        aim.m_c = (float)atan2(d.x, d.y);
        if (m_0->m_85c < 0.7f) {
            aim.m_4 = 1;
            aim.m_8 = 1;
            if (Clear(&aim, &to, &from, 0))
                break;
            if (!i) {
                aim.m_8 = 2;
                if (Clear(&aim, &to, &from, 0))
                    break;
                aim.m_8 = 3;
                if (Clear(&aim, &to, &from, 0))
                    break;
            }
        }
        aim.m_4 = 0;
        aim.m_8 = 1;
        if (Clear(&aim, &to, &from, 0))
            break;
        if (!i) {
            aim.m_8 = 2;
            if (Clear(&aim, &to, &from, 0))
                break;
            aim.m_8 = 3;
            if (Clear(&aim, &to, &from, 0))
                break;
        }
        if (i == n) {
            from = to;
            i = 100;
            break;
        }
        c_Vector3 off = d;
        unsigned int v = g_10210fc4[r][i];
        switch (v >> 1) {
        case 0:
            off.x = dir.x * 0.4f - dir.y;
            off.y = dir.y * 0.4f + dir.x;
            break;
        case 1:
            off.x = dir.x * 0.4f + dir.y;
            off.y = dir.y * 0.4f - dir.x;
            break;
        case 2:
            off.x = -dir.y - dir.x * 0.4f;
            off.y = dir.x - dir.y * 0.4f;
            break;
        case 3:
            off.x = dir.y - dir.x * 0.4f;
            off.y = -dir.x - dir.y * 0.4f;
            break;
        }
        if (v & 1) {
            off.x *= 4.0f;
            off.y *= 4.0f;
        } else {
            off.x *= 2.0f;
            off.y *= 2.0f;
        }
        from = V_Add2(base, off);
        i++;
    }

    m_280 = p;
    if (i) {
        MoveTo(&from, -1, 0.0f);
        m_2f4 = 1;
        m_2f8 = p->m_d0;
        m_18c = 5;
        return;
    }
    if (Func_101a5840(0)) {
        m_1a4 = aim;
        m_2bc = to;
        m_2c8 = (float)(unsigned int)aim.m_4;
        m_18c = 0xc;
        m_2b8 = p;
        float spread = m_b58;
        if (V_Dot(p->m_dc, p->m_dc) > 1.0f)
            spread = spread * 1.5f + 0.1f;
        SetSpread(spread, V_Dist(to, m_0->m_d0), p->m_c8 & 0x1000);
        return;
    }
    COM_message("No weapon attack mode specified");
    m_280 = 0;
}
