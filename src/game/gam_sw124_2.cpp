// Swarm 124, part 2: AI events, position test for a computer player, group orders, path start.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

class c_Vector2 {
public:
    float x, y;
    c_Vector2() {}
    c_Vector2(float a, float b) { x = a; y = b; }
};
inline c_Vector2 V2_Sub(const c_Vector2 &a, c_Vector2 b) { return c_Vector2(a.x - b.x, a.y - b.y); }
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 &operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; return *this; }
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return z * z + y * y + x * x;
}
inline float V2_DistSq(const c_Vector3 &a, c_Vector2 b)
{
    float x = a.x - b.x, y = a.y - b.y;
    return y * y + x * x;
}
struct I3D_CameraProp { int _00[15]; int m_3c; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_MAI_Get(float x, float y, float *z);
__declspec(dllimport) int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r);
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) void *COM_SndCtrl_Create(void *cam, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long pl, unsigned long id, void *ctrl, unsigned long a, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e);

class c_GAM_aiS;
class c_GAM_player {
public:
    int _00[2];
    int m_8, m_c;
    int _10[0x30];
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0x167];
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0x3e];
    int m_774;                      // +0x774
    int m_778;                      // +0x778
    int _77c[0x38];
    float m_85c;                    // +0x85c
};
struct s_GAM_life124 { int _00[2]; float m_8; };
struct s_GAM_plHp124 { int _00[0xb4]; s_GAM_life124 *m_2d0; };
extern c_GAM_player *g_1080d458;
extern int g_1080366c, g_10803670;
extern float g_10803674, g_10803678;
extern unsigned int g_1080be20[7][7];

struct s_GAM_ent920 { int _00[0x10]; int m_40; int _44[0x1c2]; int m_74c; };
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    float m_rel[10][10];
};
extern c_GAM_teamTab g_106adef0;

void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0
float GAM_SpeechMaxTimeId(int id);                                  // 0x10118e30
void GAM_GetCurGroupAI(c_GAM_player **out, unsigned int *count);    // 0x100ce4c0

// Random number from -1 to 1.
#define RND() (rand() * 6.10370189e-05f - 1.0f)

struct s_GAM_aiEvent {
    int m_type;
    float m_time;
    float m_arg;
    __forceinline void Add(int type, float time, float arg)
    {
        if (!(m_time > 0.0f && time > m_time && m_type == type)) {
            m_type = type;
            m_time = time;
            m_arg = arg;
        }
    }
};
struct s_GAM_kill { c_GAM_player *p; float t; int _08[6]; };

class c_GAM_aiS {
public:
    void Func_101a50d0(float dt);                   // 0x101a50d0
    int FollowPlayer(int first);                    // 0x10197fb0
    void Func_101a3360(c_Vector3 *target, float dist, int go); // 0x101a3360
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
    int _1e0[0xb];
    int m_20c;                          // +0x20c
    int _210[2];
    c_GAM_player *m_218;                // +0x218
    int _21c[7];
    int m_238;                          // +0x238
    float m_23c;                        // +0x23c
    int m_240;                          // +0x240
    int _244[0xe];
    int m_27c;                          // +0x27c
    int _280[0x1a];
    int m_2e8;                          // +0x2e8
    int _2ec[0xe];
    unsigned int m_324;                 // +0x324
    int m_328;                          // +0x328
    int _32c[4];
    s_GAM_kill m_33c[0x40];             // +0x33c
    float m_b3c;                        // +0xb3c
    int m_b40;                          // +0xb40
    int _b44[0x13];
    int m_b90;                          // +0xb90
    int _b94[0x2b];
    s_GAM_aiEvent m_c40[3];             // +0xc40
    int _c64[0x18];
    int m_cc4;                          // +0xcc4
};

// STUB: GAME 0x101a50d0 instruction order
void c_GAM_aiS::Func_101a50d0(float dt)
{
    for (int k = 0; k < 3; k++) {
        s_GAM_aiEvent &e = m_c40[k];
        if (!(e.m_time > 0.0f))
            continue;
        e.m_time -= dt;
        if (e.m_time > 0.0f)
            continue;
        switch (e.m_type) {
        case 1: {
            float a = e.m_arg;
            if (m_27c == 1) {
                Stop();
                m_23c = a;
                m_b40 = 2;
                m_b3c = RND() * 3.0f + 8.0f;
                m_0->m_774 = 2;
                m_0->m_778 = 0;
            }
            break;
        }
        case 6:
            FollowPlayer(1);
            GAM_AiSay(m_0, 10, 1.0f, 0.0f, 0);
            break;
        case 4:
            if (m_0->m_85c < 0.1f && !m_b90) {
                m_2e8 = m_240 = 2;
                break;
            }
        case 3:
            if (m_0->m_85c < 0.7f && !m_b90) {
                m_2e8 = m_240 = 1;
                break;
            }
        case 2:
            m_2e8 = m_240 = 0;
            break;
        case 5: {
            int c = 0;
            for (unsigned int i = 0; i < m_324; i++) {
                if (m_33c[i].t < 0.0f) {
                    c_GAM_player *p = m_33c[i].p;
                    if (!p || ((s_GAM_plHp124 *)p)->m_2d0->m_8 > 0.0f)
                        c++;
                }
            }
            if (!c)
                GAM_AiSay(m_0, 0, 1.0f, 0.0f, 0);
            break;
        }
        }
    }
}

class c_GAM_dirMask {
public:
    unsigned int GetMask(float x, float y, float z); // 0x101a8e10
};
class c_GAM_visSt {
public:
    int IsHidden(c_Vector3 *from, struct s_GAM_visRes *res); // 0x10195f30
};
struct s_GAM_aiOwner { int _00[0x34]; c_Vector3 m_d0; };
class c_GAM_ai9 {
public:
    int TestPos(float x, float y, float *z, int a, int b); // 0x101a8ea0
    s_GAM_aiOwner *m_0;
};

static __forceinline unsigned int GAM_CoverMask9(float x, float y, float h)
{
    float x0 = x - 2.1f;
    float y0 = y - 2.1f;
    unsigned int mask = 0;
    for (int i = 0; i < 7; i++) {
        float py = y0;
        for (int j = 0; j < 7; j++) {
            float pz;
            if (COM_MAI_Get(x0, py, &pz) && pz - 0.8f > h)
                mask |= g_1080be20[i][j];
            py += 0.7f;
        }
        x0 += 0.7f;
    }
    return mask;
}

// FUNCTION: GAME 0x101a8ea0
int c_GAM_ai9::TestPos(float x, float y, float *z, int a, int b)
{
    float h;
    c_Vector2 from, to;
    c_Vector3 v;
    if (z)
        h = *z;
    else if (!COM_MAI_Get(x, y, &h))
        return 0;
    if (a && (float)fabs(*(float *)a - h) > 0.3f)
        return 0;
    {
        unsigned int mask = GAM_CoverMask9(x, y, h);
        if (((c_GAM_dirMask *)this)->GetMask(x, y, h) & ~mask)
            return 0;
    }
    if ((float)fabs(h - m_0->m_d0.z) > 0.7f) {
        from.x = m_0->m_d0.x;
        from.y = m_0->m_d0.y;
        to.x = x;
        to.y = y;
        if (!COM_MAI_CanWalk(&from, &to, 0.7f))
            return 0;
    }
    v.x = x;
    v.y = y;
    v.z = h;
    if (((c_GAM_visSt *)this)->IsHidden(&v, 0)) {
        if (b) {
            c_Vector3 *out = (c_Vector3 *)b;
            out->x = x;
            out->y = y;
            out->z = h;
        }
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x101a2b90
void GAM_101a2b90()
{
    s_GAM_ent920 *e = g_106adef0.Func_100c5e00();
    if (e->m_74c && !g_1080366c) {
        g_1080366c = 1;
        g_10803674 = 0.0f;
        g_10803678 = 0.2f;
        g_10803670 = 1;
    }
    if (GAM_SpeechMaxTimeId((int)g_1080d458) < 0.1f) {
        I3D_CameraProp *cam = REN_Get_REN_camera();
        if (!cam->m_3c) {
            int id;
            if (!e->m_40)
                id = g_1080d458->m_8 ? 0x28ed : 0x2aa0;
            else if (e->m_74c)
                id = g_1080d458->m_8 ? 0x28ee : 0x28a5;
            else
                id = g_1080d458->m_8 ? 0x28ef : 0x28a6;
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(g_1080d458, 6, 0), 6, (unsigned long)g_1080d458,
                           0x80007000, 0, 0);
        }
    }
    unsigned int num = 6;
    c_GAM_player *arr[6];
    GAM_GetCurGroupAI(arr, &num);
    for (unsigned int i = 0; i < num; i++) {
        c_GAM_aiS *ai = arr[i]->m_678;
        if (ai->m_27c != 1)
            continue;
        ai->m_cc4 = 0;
        c_GAM_player *g = g_1080d458;
        ai->m_cc4 = 0;
        if (ai->m_1dc == 4)
            ai->m_1dc = 0;
        ai->m_218 = g;
        ai->m_20c = 3;
        g = g_1080d458;
        ai->Stop();
        if (ai->m_1dc == 4)
            ai->m_1dc = 0;
        ai->m_cc4 = 0;
        ai->m_238 = 1;
        ai->m_218 = g;
        GAM_AiSay(ai->m_0, 0x15, 4.0f, 1.5f, 0);
    }
}

// STUB: GAME 0x101a2d80 register allocation
void GAM_101a2d80()
{
    s_GAM_ent920 *e = g_106adef0.Func_100c5e00();
    if (e->m_74c && !g_1080366c) {
        g_1080366c = 1;
        g_10803674 = 0.0f;
        g_10803678 = 0.2f;
        g_10803670 = 0;
    }
    if (GAM_SpeechMaxTimeId((int)g_1080d458) < 0.1f) {
        I3D_CameraProp *cam = REN_Get_REN_camera();
        if (!cam->m_3c) {
            int id;
            if (!e->m_40)
                id = g_1080d458->m_8 ? 0x28f3 : 0x2a9e;
            else if (e->m_74c)
                id = g_1080d458->m_8 ? 0x28f4 : 0x28a9;
            else
                id = g_1080d458->m_8 ? 0x28f5 : 0x28aa;
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(g_1080d458, 6, 0), 6, (unsigned long)g_1080d458,
                           0x80007000, 0, 0);
        }
    }
    unsigned int num = 6;
    c_GAM_player *arr[6];
    GAM_GetCurGroupAI(arr, &num);
    for (unsigned int i = 0; i < num; i++) {
        c_GAM_aiS *ai = arr[i]->m_678;
        if (ai->m_27c != 1)
            continue;
        ai->m_cc4 = 0;
        if (ai->m_1dc == 4)
            ai->m_1dc = 0;
        ai->m_20c = 0;
        ai->m_cc4 = 0;
        ai->m_238 = 0;
        if (!ai->m_328)
            ai->m_c40[1].Add(1, RND() + 1.5f, RND() * 3.0f + 7.0f);
        GAM_AiSay(ai->m_0, 0x16, 4.0f, 1.5f, 0);
    }
}

// STUB: GAME 0x101a3120 register allocation
void GAM_101a3120()
{
    s_GAM_ent920 *e = g_106adef0.Func_100c5e00();
    if (GAM_SpeechMaxTimeId((int)g_1080d458) < 0.1f) {
        I3D_CameraProp *cam = REN_Get_REN_camera();
        if (!cam->m_3c) {
            int id;
            if (!g_1080d458->m_8)
                id = !e->m_40 ? 0x28ae : (e->m_74c ? 0x28af : 0x28b0);
            else
                id = !e->m_40 ? 0x28f7 : (e->m_74c ? 0x28f8 : 0x28f9);
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(g_1080d458, 6, 0), 6, (unsigned long)g_1080d458,
                           0x80007000, 0, 0);
        }
    }
    unsigned int num = 6;
    c_GAM_player *arr[6];
    GAM_GetCurGroupAI(arr, &num);
    c_GAM_player *lead = g_1080d458;
    c_Vector3 c = lead->m_d0;
    c.x *= 2.0f;
    c.y *= 2.0f;
    c.z *= 2.0f;
    unsigned int i;
    for (i = 0; i < num; i++)
        c += arr[i]->m_d0;
    float n = (float)(num + 2);
    c.x /= n;
    c.y /= n;
    c.z /= n;
    for (i = 0; i < num; i++) {
        c_GAM_player *p = arr[i];
        c_GAM_aiS *ai = p->m_678;
        if (ai->m_27c != 1)
            continue;
        ai->Func_101a3360(&c, 5.0f, V_DistSq(lead->m_d0, p->m_d0) < 225.0f);
        lead = g_1080d458;
    }
}

class c_GAM_dpath {
public:
    void Start(c_Vector3 *pos);                     // 0x101a4310
    unsigned int m_num;
    unsigned int m_cur;
    c_Vector2 *m_pts;
};

// STUB: GAME 0x101a4310 frame and registers
void c_GAM_dpath::Start(c_Vector3 *pos)
{
    c_Vector3 p = *pos;
    unsigned int n = m_num;
    unsigned int cur = n;
    unsigned int idx[3];
    float dist[3];
    unsigned int k;
    if (n <= 3) {
        if (!n) {
            COM_message("s_GAM_player_AI_L9_way::SetCurDot() fatal error");
            return;
        }
        for (k = 0; k < n; k++)
            idx[k] = k;
    } else {
        k = 0;
        for (unsigned int i = 0; i < n; i++) {
            float d = V2_DistSq(p, m_pts[i]);
            unsigned int j;
            for (j = 0; j < k; j++) {
                if (d < dist[j]) {
                    if (j < 2) {
                        for (unsigned int m = 2; m > j; m--) {
                            dist[m] = dist[m - 1];
                            idx[m] = idx[m - 1];
                        }
                    }
                    dist[j] = d;
                    idx[j] = i;
                    break;
                }
            }
            if (j == k && j < 3) {
                dist[j] = d;
                idx[j] = i;
                k++;
            }
        }
    }
    float best = FLT_MAX;
    c_Vector2 dir;
    for (unsigned int i = 0; i < k; i++) {
        unsigned int s = idx[i];
        c_Vector2 a(m_pts[s].x - p.x, m_pts[s].y - p.y);
        if (s + 1 < m_num)
            dir = V2_Sub(m_pts[s + 1], m_pts[s]);
        else if (s)
            dir = V2_Sub(m_pts[s], m_pts[s - 1]);
        else
            COM_message("s_GAM_player_AI_L9_way::SetCurDot(): kurva error");
        float t = dir.y * a.y + dir.x * a.x;
        if (t < best) {
            best = t;
            cur = s;
        }
    }
    m_cur = cur;
}
