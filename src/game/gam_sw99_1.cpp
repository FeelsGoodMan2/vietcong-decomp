// Swarm worker 99: weapon spread, lean position and view direction of a player.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_SNEAK_GetLookVector(void *s, c_Vector3 *v);

extern float g_10803ff0[3][3];
extern float g_10210c40[3];

struct s_GAM_spr { float m_0, m_4; int _8[2]; };
struct s_GAM_batch {
    int _00[7];
    s_GAM_spr m_1c[9];
    int _ac;
    float m_b0;
    int _b4[4];
};
struct s_GAM_wpnDef {
    int _00[0x1d];
    int m_74;
    int _78[0x26];
    unsigned int m_110;
    s_GAM_batch *m_114;
    int _118[6];
    float m_130;
};
class c_weap {
public:
    s_GAM_wpnDef *m_0;
    int _4[0xa];
    unsigned int m_2c;
    int _30[0x1c];
    float m_a0;
    float m_a4;
    int _a8[0x15];
    float m_fc;
    float Ratio() { return m_0->m_130 > 0.01f ? m_fc / m_0->m_130 : 1.0f; }
};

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
// view heights per stance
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
__forceinline float GAM_LenSq(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct c_Matrix44 { float m[16]; };
inline void GAM_Euler(float *r, float x, float y, float z)
{
    r[3] = 0;
    r[7] = 0;
    r[11] = 0;
    r[12] = 0;
    r[13] = 0;
    r[14] = 0;
    r[15] = 1.0f;
    float cx = (float)cos(x), cy = (float)cos(y), cz = (float)cos(z);
    float sx = (float)sin(x), sy = (float)sin(y), sz = (float)sin(z);
    r[0] = cz * cy;
    r[1] = -(sz * cy);
    r[2] = sy;
    r[4] = sy * sx * cz + sz * cx;
    r[5] = cz * cx - sx * (sz * sy);
    r[6] = -(sx * cy);
    r[8] = sz * sx - sy * cz * cx;
    r[9] = sx * cz + cx * (sz * sy);
    r[10] = cy * cx;
}
static inline void GAM_AxisY(const float *m, c_Vector3 &r)
{
    if (m) {
        r.x = m[4];
        r.y = m[5];
        r.z = m[6];
    }
}

static __forceinline float GAM_WalkSpeed(int i)
{
    switch (i) {
    case 0:
        return 1.8f;
    case 1:
        return 1.1f;
    case 2:
        return 0.5f;
    }
    return 0.5f;
}
static __forceinline float GAM_RunSpeed(int i)
{
    switch (i) {
    case 0:
        return 5.0f;
    default:
        return 0.5f;
    case 1:
        return 2.5f;
    case 2:
        return 0.75f;
    }
}

class c_GAM_player {
public:
    void Func_10187d70(float dt);                   // 0x10187d70
    c_Vector3 GetOff(int a, float b, float c, float d, int e); // 0x1018c4a0
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930

    int _00[5];
    int m_14;                                       // +0x14
    int _18[7];
    c_Vector3 m_34;                                 // +0x34
    c_Vector3 m_40;                                 // +0x40
    int _4c[0x1f];
    unsigned int m_c8;                              // +0xc8
    int _cc[4];
    c_Vector3 m_dc;                                 // +0xdc
    int _e8[3];
    float m_f4;                                     // +0xf4
    int _f8;
    float m_fc;                                     // +0xfc
    int _100[0x82];
    void *m_308;                                    // +0x308
    int _30c[5];
    float m_320;                                    // +0x320
    int _324;
    float m_328;                                    // +0x328
    int _32c[0xe];
    float m_364;                                    // +0x364
    int _368[0x38];
    c_weap *m_448;                                  // +0x448
    int _44c[0x1c];
    unsigned int m_4bc;                             // +0x4bc

    __forceinline int BodyMode()
    {
        if (m_328 == 2.0f)
            return 2;
        if (m_328 >= 1.0f)
            return 1;
        return 0;
    }
};

extern c_GAM_player *g_1080d458;

// STUB: GAME 0x10187d70 two switch arms swapped in the jump layout
void c_GAM_player::Func_10187d70(float dt)
{
    if (m_448 && m_448->m_0->m_74 == 0) {
        s_GAM_wpnDef *def = m_448->m_0;
        if (m_448->m_2c >= def->m_110) {
            LG(2, "sel_batch = %d (tweap->batches: %d)", m_448->m_2c, def->m_110);
            m_448->m_2c = 0;
        }
        s_GAM_batch *b = &m_448->m_0->m_114[m_448->m_2c];
        int mode = BodyMode();
        float lensq = GAM_LenSq(m_dc, m_dc);
        float thr = GAM_WalkSpeed(mode) * 0.8f;
        s_GAM_spr *p;
        if (lensq < thr * thr) {
            if (m_4bc & 0x20) {
                switch (mode) {
                case 0:
                    p = &b->m_1c[6];
                    break;
                case 1:
                    p = &b->m_1c[7];
                    break;
                case 2:
                    p = &b->m_1c[8];
                    break;
                }
            } else {
                switch (mode) {
                case 0:
                    p = &b->m_1c[2];
                    break;
                case 1:
                    p = &b->m_1c[3];
                    break;
                case 2:
                    p = &b->m_1c[4];
                    break;
                }
            }
        } else {
            float run = GAM_RunSpeed(mode) * 0.8f;
            if (m_4bc & 0x20)
                p = &b->m_1c[5];
            else if (lensq < run * run)
                p = &b->m_1c[1];
            else
                p = &b->m_1c[0];
        }
        if (m_364 > p->m_4) {
            m_364 = p->m_4;
        } else if (m_364 > p->m_0) {
            m_364 -= dt * b->m_b0;
            if (m_364 < p->m_0)
                m_364 = p->m_0;
        } else {
            m_364 += dt * b->m_b0;
            if (m_364 > p->m_0)
                m_364 = p->m_0;
        }
    } else {
        m_364 = 0;
    }
}

// STUB: GAME 0x1018c4a0 register allocation and switch layout of the height table
c_Vector3 c_GAM_player::GetOff(int a, float b, float c, float d, int e)
{
    if (m_14)
        return m_34;
    c_Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    float h = GAM_ViewTbl(a)[0] * (1.0f - b) + GAM_ViewTbl(a)[1] * b;
    if (c != 0.0f) {
        if (e)
            c *= 0.85f;
        v.x = GAM_LeanX(a) * c;
        v.z = GAM_LeanZ(a) * (float)fabs(c);
    }
    v.z += h;
    v.y += g_10210c40[a];
    c_GAM_mat m = GAM_RotZ(d);
    v = GAM_Xform(&m, v);
    if (e)
        v.z -= 0.04f;
    return v;
}

static __forceinline float GAM_RecoilX(c_GAM_player *p)
{
    if (p->m_320 == 0.0f || (p->m_c8 & 0x20000) || !p->m_448)
        return 0.0f;
    return p->m_448->Ratio() * p->m_448->m_a0;
}
static __forceinline float GAM_RecoilY(c_GAM_player *p)
{
    if (p->m_320 == 0.0f || (p->m_c8 & 0x20000) || !p->m_448)
        return 0.0f;
    return p->m_448->Ratio() * p->m_448->m_a4;
}

// STUB: GAME 0x1018c930 frame one slot larger, recoil inline differs
void c_GAM_player::GetDir(c_Vector3 *d, float a, int b)
{
    float rx, ry;
    if (a > 0.0f) {
        rx = (rand() * 6.10370189e-05f - 1.0f) * a;
        ry = (rand() * 6.10370189e-05f - 1.0f) * a;
    } else {
        rx = 0;
        ry = 0;
    }
    c_Vector3 r;
    r.z = 0;
    r.x = 0;
    r.y = 1.0f;
    if (m_14) {
        *d = m_40;
        return;
    }
    float kx, ky;
    if (b && !(m_c8 & 0x20000)) {
        kx = GAM_RecoilX(g_1080d458);
        ky = GAM_RecoilY(g_1080d458);
    } else {
        kx = 0;
        ky = 0;
    }
    float pitch;
    if (m_308) {
        c_Vector3 v;
        COM_SNEAK_GetLookVector(m_308, &v);
        pitch = -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
    } else {
        pitch = 0;
    }
    float yaw = ky + m_fc + rx;
    pitch += m_f4 + kx + ry;
    float m[16];
    GAM_Euler(m, pitch, 0.0f, yaw);
    GAM_AxisY(m, r);
    *d = r;
}
