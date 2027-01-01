// Computer players: choosing and shooting a target while moving along a link.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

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
class c_PHS_do;
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);

inline float V_DistSq(c_Vector3 a, const c_Vector3 &b)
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
inline float V_Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_GAM_matrix {
    float m[16];
};
inline c_Vector3 GAM_Project(const c_Vector3 &v, const s_GAM_matrix &t)
{
    float w = 1.0f / (t.m[11] * v.z + t.m[7] * v.y + t.m[3] * v.x + t.m[15]);
    c_Vector3 r;
    r.x = (t.m[8] * v.z + t.m[4] * v.y + t.m[0] * v.x + t.m[12]) * w;
    r.y = (t.m[9] * v.z + t.m[5] * v.y + t.m[1] * v.x + t.m[13]) * w;
    r.z = (t.m[10] * v.z + t.m[6] * v.y + t.m[2] * v.x + t.m[14]) * w;
    return r;
}
c_Vector3 GAM_Dehomogenize(const s_GAM_matrix *m);      // 0x100499d0
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_GAM_matrix *m); // 0x1004e0f0

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_GAM_matrix m_0c;
};
struct s_GAM_link88 {
    int m_0;
    c_GAM_wnode *m_4;
};
struct s_GAM_walk88 {
    int _00[0x16];
    float m_58;
    float m_5c;
    int _60[2];
    int m_68;
};
struct s_GAM_hp7 {
    int _00[2];
    float m_8;
};

class c_GAM_ply8 {
public:
    c_Vector3 BonePos(float ph, int a);             // 0x1018be50
    c_Vector3 EyePos()
    {
        if (m_14)
            return m_34;
        c_Vector3 v = m_d0;
        float ph = m_328;
        v += BonePos(ph, 1);
        return v;
    }
    int Stance()
    {
        if (*(int *)&m_328 == 0x40000000)
            return 2;
        if (m_328 < 1.0f)
            return 0;
        return 1;
    }
    int m_0;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;
    s_GAM_link88 **m_18;
    s_GAM_walk88 *m_1c;
    int _20[5];
    c_Vector3 m_34;
    int _40[7];
    float m_5c;
    int _60[0x1a];
    unsigned int m_c8;
    unsigned char m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[0x7a];
    s_GAM_hp7 *m_2d0;
    int _2d4[0x15];
    float m_328;
};

class s_GAM_PL_678 {
public:
    int IsCurPlayer();                              // 0x101a52d0
};
struct s_GAM_ent920 {
    int _00[0x1d3];
    int m_74c;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
};
struct s_GAM_view88 {
    int _00[5];
    float m_14;
};
class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_view88 *GetView();                // +0x70
};
extern c_GAM_drv7 *g_1077748c;
extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern float g_106adef0[10][10];

class c_GAM_seen {
public:
    int Add(c_Vector3 *pos, c_GAM_ply8 *who, float a, float b, int c, int d, int e); // 0x10192980
    int _00[1];
};

class c_GAM_ai7 {
public:
    int CheckWhileLink();                           // 0x1019f910
    void SetSpread(float amp, float dist, int none); // 0x10196800
    c_GAM_ply8 *m_0;
    int _04[0x2b0 / 4];
    int m_2b4;
    c_GAM_ply8 *m_2b8;
    c_Vector3 m_2bc;
    float m_2c8;
    c_Vector3 m_2cc;
    int _2d8[0x10];
    c_GAM_seen m_318;
    int _31c[3];
    int m_328;
    int _32c[0x206];
    float m_b44;
    float m_b48;
    float m_b4c;
    int _b50[2];
    float m_b58;
    int _b5c[0x1d];
    float m_bd0;
};

// STUB: GAME 0x1019f910 full logic, frame layout differs (0x43c vs 0x404) and code is shifted
int c_GAM_ai7::CheckWhileLink()
{
    if (!m_328 && m_0->m_8)
        return 0;
    if (((s_GAM_PL_678 *)this)->IsCurPlayer()
        && ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00()->m_74c)
        return 0;

    float rangeOwn = m_b44;
    float range = rangeOwn > g_1077748c->GetView()->m_14 ? g_1077748c->GetView()->m_14 : m_b44;
    c_GAM_ply8 *me = m_0;
    c_Vector3 pos = me->m_d0;
    float range2 = range * range;
    float midAngle;
    float halfArc;
    float dirAngle;
    s_GAM_link88 *link;

    switch (me->m_14) {
    case 1:
        link = *me->m_18;
        break;
    case 2:
        link = *me->m_18;
        break;
    default:
        COM_message("c_GAM_player_AI::SHOOT_CheckWhileLink(void): undefined link: %d", me->m_14);
        goto search;
    }
    {
        if (!me->m_1c->m_68)
            return 0;
        float a = me->m_1c->m_58;
        float mid = (me->m_1c->m_5c + a) * 0.5f;
        midAngle = COM_hlp_SetZero2Pi(mid);
        halfArc = (float)fabs(COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(mid), COM_hlp_SetZero2Pi(a)));

        c_Vector3 dir;
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;
        c_Vector3 ahead;
        c_Vector3 origin;
        {
            float c = (float)cos(mid);
            float s = (float)sin(mid);
            s_GAM_matrix rot;
            memset(&rot, 0, sizeof(rot));
            rot.m[0] = c;
            rot.m[1] = -s;
            rot.m[4] = s;
            rot.m[5] = c;
            rot.m[10] = 1.0f;
            rot.m[15] = 1.0f;
            s_GAM_matrix world;
            link->m_4->GetWorld(&world);
            origin = GAM_Dehomogenize(&link->m_4->m_0c);
            ahead = GAM_Project(dir, rot);
        }
        s_GAM_matrix world2;
        link->m_4->GetWorld(&world2);
        c_Vector3 target = ED_TransformPoint(&ahead, &link->m_4->m_0c);
        dirAngle = COM_hlp_SetZero2Pi((float)atan2(target.x - origin.x, target.y - origin.y));
    }

search:
    c_GAM_ply8 *list[64];
    float dists[64];
    float angles[64];
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *p = g_1080c774[i];
        if (p->m_0 == 1 && p->m_2d0->m_8 > 0.0f && (~p->m_c8 & 0x2000) && !(p->m_cc & 1)) {
            float d = V_DistSq(p->m_d0, pos);
            if (d < range2 && g_106adef0[p->m_8][me->m_8] < 0.0f) {
                float dist = (float)sqrt(d);
                float chance;
                if (p->m_c8 & 0x200)
                    chance = 1.0f;
                else {
                    chance = (dist / m_b44 * (m_b4c - m_b48) + m_b48) * m_bd0;
                    switch (p->Stance()) {
                    case 1:
                        chance *= 0.7f;
                        break;
                    case 2:
                        chance *= 0.4f;
                        break;
                    }
                    float speed = (float)sqrt(V_Dot(p->m_dc, p->m_dc)) * 0.5f;
                    if (speed > 1.0f)
                        chance *= speed;
                }
                if ((GAM_Rnd1() + 1.0f) * 0.5f < chance) {
                    c_Vector3 e = V_Sub(p->m_d0, pos);
                    float ang = COM_hlp_SetZero2Pi((float)atan2(e.x, e.y));
                    float diff = COM_hlp_GetAnglesDiff(dirAngle, ang);
                    if ((float)fabs(diff) < halfArc) {
                        list[n] = p;
                        dists[n] = dist;
                        angles[n] = diff + midAngle;
                        n++;
                    }
                }
            }
        }
    }
    if (!n)
        return 0;

    {
        for (unsigned int k = 0; k < n; k++) {
            for (unsigned int j = 0; j < n - 1; j++) {
                if (dists[j] > dists[j + 1]) {
                    c_GAM_ply8 *tp = list[j + 1];
                    float td = dists[j + 1];
                    list[j + 1] = list[j];
                    list[j] = tp;
                    dists[j + 1] = dists[j];
                    dists[j] = td;
                    float ta = angles[j + 1];
                    angles[j + 1] = angles[j];
                    angles[j] = ta;
                }
            }
        }
    }

    c_Vector3 from = m_0->EyePos();
    for (unsigned int k = 0; k < n; k++) {
        c_GAM_ply8 *p = list[k];
        c_Vector3 to = p->EyePos();
        c_Vector3 d = V_Sub(to, from);
        if (!COL_GetLineCollision(&from, &d, 1, 0, 0)) {
            m_2bc = to;
            m_2b4 = 1;
            m_2b8 = p;
            m_2bc.z -= 0.1f;
            m_2c8 = m_0->m_328;
            memset(&m_2cc, 0, sizeof(m_2cc));
            SetSpread(m_b58, V_Dist(to, m_0->m_d0), p->m_c8 & 0x1000);
            m_318.Add(&to, p, -1.0f, 2.0f, 0, 0, 1);
            c_GAM_ply8 *o = m_0;
            o->m_5c = COM_hlp_SetZero2Pi(angles[k]);
            return 1;
        }
    }
    return 0;
}
