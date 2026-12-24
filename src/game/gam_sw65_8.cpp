// Scripted bombing: start delay and notify the level script, drop the pending bombs, queue new ones.
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Mul(c_Vector3 v, float s)
{
    c_Vector3 r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}
inline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
struct s_bound { float m[6]; };
class c_cface;

__declspec(dllimport) int COL_CFaces_GetSceneBoundFromCfaceList(s_bound *b);
__declspec(dllimport) c_cface *COL_GetLineFirstCollision(c_Vector3 *p, c_Vector3 *d, float *t, int f);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int s, ...);
__declspec(dllimport) char *SCR_GetExecError(int s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);
void GAM_101ce9c0(float *pos, int id, float a, float b, int c, int d); // 0x101ce9c0
int GAM_1014b800(int a, void *buf, int len, int b, int c);              // 0x1014b800

struct c_GAM_6ad4b8 { int m_00; };
extern c_GAM_6ad4b8 g_106ad4b8;

struct s_GAM_bomb {
    c_Vector3 m_pos;
    float m_t;
    int m_who;
};
struct s_GAM_lsMsg9 {
    int m_0;
    int _04[5];
    c_Vector3 m_pos;                // +0x18
};
#pragma pack(push, 1)
struct s_GAM_msg54 {
    char id;
    c_Vector3 pos;
    float t;
};
#pragma pack(pop)

inline float GAM_Rnd1()
{
    return rand() * (1.0f / 32767.0f) * 2.0f - 1.0f;
}

class c_GAM_bombing {
public:
    void Tick(float dt);                            // 0x100d05b0
    void Add(int who, c_Vector3 *pos, float t)
    {
        m_e[m_num].m_pos = *pos;
        SNDS_PlaySound(0, 0x256, COM_SndCtrl_Create(&pos, 1, 0), 1, 0, 0x80004000, 0, 0);
        m_e[m_num].m_t = t;
        m_e[m_num].m_who = who;
        m_num++;
    }

    float m_delay;                  // +0x00
    c_Vector3 m_center;             // +0x04
    float m_radius;                 // +0x10
    int m_left;                     // +0x14
    float m_timer;                  // +0x18
    float m_min, m_max;             // +0x1c
    unsigned int m_num;             // +0x24
    s_GAM_bomb m_e[32];             // +0x28
    int m_who;                      // +0x2a8
};
extern c_GAM_bombing g_106c1930;

// STUB: GAME 0x100d05b0 frame layout of the hit point temporaries
void c_GAM_bombing::Tick(float dt)
{
    s_bound b;
    c_Vector3 from, dir, hit;
    float t;
    if (m_delay > 0.0f) {
        m_delay -= dt;
        if (m_delay > 0.0f)
            return;
        COL_CFaces_GetSceneBoundFromCfaceList(&b);
        from = m_center;
        from.z = b.m[5] + 1.0f;
        dir.x = 0.1f;
        dir.y = 0.1f;
        dir.z = b.m[4] - 1.0f - from.z;
        if (COL_GetLineFirstCollision(&from, &dir, &t, 1)) {
            c_Vector3 d = V_Mul(dir, t);
    hit.x = d.x + from.x;
    hit.y = d.y + from.y;
    hit.z = d.z + from.z;
            if (g_106ad4b8.m_00) {
                s_GAM_lsMsg9 m;
                memset(&m, 0, sizeof(m));
                m.m_0 = 9;
                m.m_pos = hit;
                COM_EXCP_SetProc(0, 0x63d6a2);
                COM_EXCP_SetProc(7, 0x63d6a2);
                void *r = SCR_ExecScript(g_106ad4b8.m_00, &m);
                COM_EXCP_SetProc(0, 0x63d6a3);
                COM_EXCP_SetProc(7, 0x63d6a3);
                if (!r)
                    COM_message("c_GAM_LevelScript::BombingStarted : %s", SCR_GetExecError(g_106ad4b8.m_00));
            }
        }
    }
    for (unsigned int i = 0; i < m_num;) {
        s_GAM_bomb *e = &m_e[i];
        e->m_t -= dt;
        if (e->m_t > 0.0f) {
            i++;
        } else {
            GAM_101ce9c0(&e->m_pos.x, 0xc6, 12.0f, 1500.0f, e->m_who, 0);
            m_num--;
            *e = m_e[m_num];
        }
    }
    if (!m_left)
        return;
    m_timer -= dt;
    if (m_timer > 0.0f)
        return;
    float span = m_max - m_min;
    m_timer = (rand() * (2.0f / 32767.0f) - 1.0f) * span + m_min;
    if (m_num >= 0x20)
        return;
    from = m_center;
    from.x += GAM_Rnd1() * m_radius;
    from.y += GAM_Rnd1() * m_radius;
    COL_CFaces_GetSceneBoundFromCfaceList(&b);
    from.z = b.m[5] + 1.0f;
    dir.x = 0.1f;
    dir.y = 0.1f;
    dir.z = b.m[4] - 1.0f - from.z;
    if (!COL_GetLineFirstCollision(&from, &dir, &t, 1))
        return;
    c_Vector3 d = V_Mul(dir, t);
    hit.x = d.x + from.x;
    hit.y = d.y + from.y;
    hit.z = d.z + from.z;
    g_106c1930.Add(m_who, &hit, 4.0f);
    s_GAM_msg54 msg;
    msg.id = 0x54;
    msg.pos = hit;
    msg.t = 4.0f;
    GAM_1014b800(2, &msg, 0x11, 1, 0);
    m_left--;
}
