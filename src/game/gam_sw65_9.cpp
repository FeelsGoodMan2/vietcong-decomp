// Explosion: notify the script, light, sound, fragments, damage, ear ringing and view shake.
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_lig_light {
    float m_r, m_g, m_b;
    float m_radius;
    float m_10, m_14;
    float m_const;
    float m_linear;
    int m_type;                     // +0x20
    int m_24;
    c_Vector3 m_pos;
    float m_34[3];
    int m_40;
};
__declspec(dllimport) void COM_ExLight_Add(s_lig_light *l, float time, unsigned long flags);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) void COM_SndExt_MakeEarWheeze(float a, float b, int c);

struct s_SC_sph {
    c_Vector3 m_pos;
    float m_r;
};
struct s_GAM_spk;
class c_GAM_6ad4b8 {
public:
    void LoudShot(s_GAM_spk *s, const c_Vector3 *pos); // 0x100c4f60
    int m_00;
};
extern c_GAM_6ad4b8 g_106ad4b8;
extern int g_1082f940;
extern s_SC_sph g_1082f944;
extern int g_106b4560;

class s_GAM_1017f1d0 { public: void Set2(c_Vector3 *v, float a, int b); }; // 0x1017f200
class c_GAM_player {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int m_0;
    int _04[0x2a1];
    s_GAM_1017f1d0 m_a88;           // +0xa88
};
extern c_GAM_player *g_1080d458;

unsigned int GAM_WEAP_BlastFx(c_Vector3 *pos, float r);             // 0x101ce560
void GAM_101d4ad0(c_Vector3 *pos, int a, int b, int c, float r);    // 0x101d4ad0
void GAM_101b0820(s_SC_sph *s, float pw, int own, int type, c_Vector3 *dir, int b, int c); // 0x101b0820
int GAM_100c4490(int a);                                            // 0x100c4490

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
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
// direction of the Y axis of a rotation matrix, with perspective divide
inline c_Vector3 M_AxisY(const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (m[7] + m[15]);
    r.x = (m[4] + m[12]) * w;
    r.y = (m[5] + m[13]) * w;
    r.z = (m[6] + m[14]) * w;
    return r;
}

// STUB: GAME 0x101d4ca0 smaller frame, matrix and sphere share other slots
void GAM_Fragments(c_Vector3 *pos, int a, float b, float c, float r, float pw, int own, int type)
{
    if (pos->x > 50000.0f || pos->x < -50000.0f || pos->y > 50000.0f || pos->y < -50000.0f
        || pos->z > 50000.0f || pos->z < -50000.0f)
        return;
    c_Vector3 dir;
    {
        float m[16];
        float ang = *(float *)&a;
        float co = (float)cos(ang);
        memset(m, 0, sizeof(m));
        float si = (float)sin(ang);
        m[0] = co;
        m[1] = -si;
        m[4] = si;
        m[5] = co;
        m[10] = 1.0f;
        m[15] = 1.0f;
        dir = M_AxisY(m);
    }
    if (g_1082f940 && V_DistSq(*pos, g_1082f944.m_pos) < g_1082f944.m_r) {
        g_1082f940 = 0;
        g_106ad4b8.LoudShot(0, pos);
    }
    s_lig_light li;
    li.m_r = 1.0f;
    li.m_g = 1.0f;
    li.m_b = 1.0f;
    li.m_radius = ((rand() * (2.0f / 32767.0f) - 1.0f) * 0.5f + 2.0f) * r;
    li.m_const = 0;
    li.m_linear = 1.0f;
    li.m_type = 0;
    li.m_pos = *pos;
    li.m_40 = 0;
    COM_ExLight_Add(&li, 0.6f, 1);
    unsigned int k = GAM_WEAP_BlastFx(pos, r);
    if (!k)
        SNDS_PlaySound(0, 0x275b, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80007500, 0, 0);
    GAM_101d4ad0(pos, a, *(int *)&c, *(int *)&c, r);
    s_SC_sph sph;
    sph.m_pos = *pos;
    sph.m_r = r;
    if (pw > 0.0f)
        GAM_101b0820(&sph, pw, own, type, &dir, *(int *)&b, *(int *)&c);
    if (g_1080d458 && g_1080d458->m_0 == 1 && !g_1080d458->Is_2d0_08_NotPositive()) {
        c_Vector3 p = *pos;
        float d = V_Dist(*g_1080d458->GetPos(), p);
        float f;
        if (d < r)
            f = 1.0f;
        else
            f = 1.0f - (d - r) / (r * 4.0f);
        if (f > 0.5f) {
            switch (k) {
            case 2:
                COM_SndExt_MakeEarWheeze(f * 3.0f, f - 0.5f, g_106b4560);
                break;
            case 1:
                COM_SndExt_MakeEarWheeze(f * 6.0f, (f - 0.5f) * 1.5f, g_106b4560);
                break;
            case 0:
                COM_SndExt_MakeEarWheeze(f * 8.0f, (f - 0.5f) * 2.0f, g_106b4560);
                break;
            }
        }
        if (f > 0.0f) {
            c_Vector3 v;
            v.x = f * 0.15f;
            v.y = f * 0.15f;
            v.z = f * 0.15f;
            g_1080d458->m_a88.Set2(&v, (f + 1.0f) * 0.2f, 0x3ca3d70a);
        }
    }
    GAM_100c4490((int)pos);
}
