// Swarm 78: player view (eye) offset from stance, animation and lean.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
struct s_sphere { c_Vector3 m_pos; float m_r; };
__declspec(dllimport) void COM_SNEAK_GetSphere(void *sneak, unsigned long id, s_sphere *out);

struct s_GAM_animInfo { int m_0; int m_4; float m_fps; unsigned int m_frames; };
struct s_GAM_animW { float m_0; s_GAM_animInfo **m_4; };
extern s_GAM_animW *g_10804014[][1005];
extern float g_10803ff0[3][3];
extern float g_10210c40[3];

class c_GAM_mat {
public:
    float m[16];
    void Identity()
    {
        memset(m, 0, sizeof m);
        for (int i = 0; i < 4; i++)
            m[i * 5] = 1.0f;
    }
};
static inline c_GAM_mat GAM_RotZ(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_GAM_mat r;
    r.Identity();
    r.m[0] = c;
    r.m[1] = -s;
    r.m[4] = s;
    r.m[5] = c;
    return r;
}
static inline c_Vector3 GAM_Xform(const c_GAM_mat *m, c_Vector3 v)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[7] * v.y + m->m[11] * v.z + m->m[3] * v.x + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[4] * v.y + m->m[8] * v.z + m->m[0] * v.x + m->m[12]) * w;
    r.y = (m->m[5] * v.y + m->m[9] * v.z + m->m[1] * v.x + m->m[13]) * w;
    r.z = (m->m[6] * v.y + m->m[10] * v.z + m->m[2] * v.x + m->m[14]) * w;
    return r;
}

// view positions per stance (row) and pose (column)
static inline float *GAM_ViewTbl(int i)
{
    switch (i) {
    case 0:
        g_10803ff0[0][0] = g_10803ff0[0][2] = 1.62f;
        g_10803ff0[0][1] = 1.59f;
        break;
    case 1:
        g_10803ff0[1][0] = 0.7f;
        g_10803ff0[1][1] = 1.15f;
        g_10803ff0[1][2] = 1.0f;
        break;
    case 2:
        g_10803ff0[2][0] = g_10803ff0[2][2] = 0.16f;
        g_10803ff0[2][1] = 0.36f;
        break;
    }
    return g_10803ff0[i];
}
static inline float GAM_LeanX(int i)
{
    switch (i) {
    case 0:
        return 0.5f;
    case 1:
        return 0.34f;
    case 2:
        return 0.0f;
    }
    return 0.0f;
}
static inline float GAM_LeanZ(int i)
{
    switch (i) {
    case 0:
        return -0.35f;
    case 1:
        return -0.14f;
    case 2:
        return 0.0f;
    }
    return 0.0f;
}

class c_GAM_player {
public:
    int m_00[5];
    int m_14;                   // +0x14
    int m_18[7];
    c_Vector3 m_34;             // +0x34
    int m_40[36];
    c_Vector3 m_d0;             // +0xd0
    int m_dc[9];
    float m_100;                // +0x100
    int m_104[129];
    void *m_308;                // +0x308
    int m_30c;
    unsigned int m_310;         // +0x310
    float m_314;                // +0x314
    float m_318;                // +0x318
    int m_31c[2];
    float m_324;                // +0x324
    float m_328;                // +0x328
    int m_32c;
    float m_330;                // +0x330
    int m_334[5];
    float m_348;                // +0x348
    int m_34c[183];
    int m_628;                  // +0x628
    int m_62c[4];
    float m_63c;                // +0x63c

    int GetAnimId(int id);                          // 0x1018de00
    c_Vector3 GetViewOffset(float ph, int flags);   // 0x1018be50
};

// STUB: GAME 0x1018be50 frame and register differences, logic verified with emutest
c_Vector3 c_GAM_player::GetViewOffset(float ph, int flags)
{
    if (m_14)
        return V_Sub(m_34, m_d0);

    c_Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    float k;
    float s;
    if (flags & 4) {
        k = 1.0f;
        s = 0.0f;
    } else {
        k = m_324;
        s = 1.0f - k;
    }

    float q[3];
    for (int n = 0; n < 3; n++) {
        float a = GAM_ViewTbl(n)[0] * (1.0f - m_330);
        a += GAM_ViewTbl(n)[2] * m_330;
        q[n] = GAM_ViewTbl(n)[1] * k + a * s;
    }

    if (m_308) {
        s_sphere s0;
        s_sphere s1;
        COM_SNEAK_GetSphere(m_308, 0, &s0);
        COM_SNEAK_GetSphere(m_308, 1, &s1);
        float dx = s1.m_pos.x - s0.m_pos.x;
        float dy = s1.m_pos.y - s0.m_pos.y;
        g_10210c40[2] = (float)sqrt(dx * dx + dy * dy);
        q[2] += s1.m_pos.z - s0.m_pos.z;
    }

    int i;
    int j;
    if (flags & 8) {
        i = j = (int)ph;
        k = 0.0f;
        s = 1.0f;
    } else {
        if (m_310 > 0) {
            s_GAM_animW *an = g_10804014[m_628][GetAnimId(m_310 - 1)];
            if (!an)
                k = 0.1f;
            else
                k = (float)((*an->m_4)->m_frames - 1) / (*an->m_4)->m_fps / an->m_0;
            k = (float)pow(m_314 / k, 0.4f);
            s = 1.0f - k;
        }
        if (m_310 == 0) {
            i = j = (int)m_328;
            k = 0.0f;
            s = 1.0f;
        } else {
            switch (m_310 - 1) {
            case 0:
                i = 0;
                j = 1;
                break;
            case 1:
                i = 1;
                j = 0;
                break;
            case 2:
                i = 0;
                j = 2;
                break;
            case 3:
                i = 2;
                j = 0;
                break;
            case 4:
                i = 1;
                j = 2;
                break;
            case 5:
                i = 2;
                j = 1;
                break;
            }
        }
    }

    if (m_318 != 0.0f) {
        v.x = (GAM_LeanX(i) * s + GAM_LeanX(j) * k) * m_318;
        v.z = (GAM_LeanZ(i) * s + GAM_LeanZ(j) * k) * (float)fabs(m_318);
    }
    v.z = q[j] * k + q[i] * s + v.z;
    v.y += g_10210c40[j] * k + g_10210c40[i] * s;

    c_GAM_mat m;
    m = GAM_RotZ(m_100);
    v = GAM_Xform(&m, v);

    if (flags & 1)
        v.z -= m_348;
    if (flags & 2)
        v.z -= m_348 * 0.8f;
    v.z += (float)fabs(m_63c) * 0.06f;
    return v;
}
