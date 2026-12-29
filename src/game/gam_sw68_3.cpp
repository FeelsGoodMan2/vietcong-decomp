// Animated camera, ambient light map sampling, pitch of the player's view.
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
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
inline c_Vector3 V_Div(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x / s;
    r.y = a.y / s;
    r.z = a.z / s;
    return r;
}
inline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_ED_mat { float m[16]; };
struct s_GAM_hvec;
class c_GAM_wnode {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat t;
        GetWorld(&t);
        return &m_c;
    }

    int _00[3];
    s_ED_mat m_c;
};
struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;                       // +0x4
};
struct I3D_CameraProp {
    c_Vector3 m_pos;                        // +0x0
    float m_fov;                            // +0xc
    float m_near;                           // +0x10
    float m_far;                            // +0x14
    float m_18;                             // +0x18
    float m_1c;                             // +0x1c
    float m_20;                             // +0x20
    c_Vector3 m_dir;                        // +0x24
    c_Vector3 m_up;                         // +0x30
    void *m_water;                          // +0x3c
};
struct s_GAM_range;
struct s_GAM_camAnm { int _00; s_GAM_range *m_4; };
struct s_GAM_camKey {
    c_Vector3 m_pos;
    c_Vector3 m_dir;
    c_Vector3 m_up;
    float m_fov;                            // +0x24
};
int GAM_RangeSample(s_GAM_range *r, float t, float *out, int f); // 0x10032460
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

inline c_Vector3 GAM_ToWorld(c_Vector3 v, s_NOD *n)
{
    c_Vector3 r = ED_TransformPoint(&v, n->m_4->World());
    return r;
}

extern float g_10778fa0;                            // field of view in degrees at zoom 1

class c_GAM_ViewAnim {
public:
    void GetCamera(I3D_CameraProp *c);              // 0x100cfe30

    unsigned char _00[0x80];
    s_GAM_camAnm *m_80;                     // +0x80
    unsigned char _84[0xc];
    s_NOD *m_90;                            // +0x90, the camera moves with this object
    float m_94;                             // +0x94, time
};

// STUB: GAME 0x100cfe30 scheduling of the first call and vector copies
void c_GAM_ViewAnim::GetCamera(I3D_CameraProp *c)
{
    s_GAM_camKey k;
    if (GAM_RangeSample(m_80->m_4, m_94, (float *)&k, 0)) {
    if (m_90) {
        c_Vector3 base = GAM_Dehomogenize((s_GAM_hvec *)m_90->m_4->World());
        k.m_pos = GAM_ToWorld(k.m_pos, m_90);
        k.m_dir = V_Sub(GAM_ToWorld(k.m_dir, m_90), base);
        k.m_up = V_Sub(GAM_ToWorld(k.m_up, m_90), base);
        V_Norm(&k.m_dir);
        V_Norm(&k.m_up);
    }
    c->m_dir = k.m_dir;
    c->m_up = k.m_up;
    if (m_90)
        c->m_pos = k.m_pos;
    else {
        c_Vector3 sum = k.m_pos;
        unsigned int n = 1;
        for (float t = m_94 - 1.0f; t < m_94 + 1.0f; t += 0.099f) {
            if (GAM_RangeSample(m_80->m_4, t, (float *)&k, 0)) {
                n++;
                sum.x += k.m_pos.x;
                sum.y += k.m_pos.y;
                sum.z += k.m_pos.z;
            }
        }
        c->m_pos = V_Div(sum, (float)n);
    }
    c->m_fov = k.m_fov;
    c->m_1c = k.m_fov / (g_10778fa0 * 0.0174532924f);
    c->m_20 = c->m_1c * c->m_1c;
    } else
        COM_message("s_GAM_ViewAnim::GetCamera() error");
}

extern float g_106aa31c;

class c_GAM_ambMap {
public:
    void Sample(c_Vector3 p);                       // 0x100d9570
    float ClampX(float x)
    {
        if (x < 0.0f)
            x = 0.0f;
        else if ((float)(m_w - 1) < x)
            x = (float)m_w - 1.0f;
        return x;
    }
    float ClampY(float y)
    {
        if (y < 0.0f)
            y = 0.0f;
        else if ((float)(m_h - 1) < y)
            y = (float)m_h - 1.0f;
        return y;
    }
    float At(float x, float y) { return (float)m_data[(int)y * m_w + (int)x]; }

    int m_flags;                            // +0x0
    int m_w, m_h;                           // +0x4
    int m_x0, m_y0;                         // +0xc
    float m_val;                            // +0x14
    float m_zMin, m_zMax;                   // +0x18
    int _20[4];
    unsigned char *m_data;                  // +0x30, percent
};

// STUB: GAME 0x100d9570 clamped values reloaded from memory, smaller frame
void c_GAM_ambMap::Sample(c_Vector3 p)
{
    if (!(m_flags & 2)) {
        m_val = 1.0f;
        return;
    }
    if (m_zMin < m_zMax) {
        if (p.z < m_zMin || p.z > m_zMax) {
            m_val = 1.0f;
            return;
        }
    }
    float x = p.x * g_106aa31c + m_x0;
    float y = -(p.y * g_106aa31c) + m_y0;
    float u = x - 0.5f;
    float x0 = (float)(int)u;
    float cx = ClampX(x0);
    float v = y - 0.5f;
    float y0 = (float)(int)v;
    float cy = ClampY(y0);
    c_Vector3 a, b, c, d;
    a.z = At(cx, cy);
    float x1 = (float)(int)(x + 0.5f);
    cx = ClampX(x1);
    cy = ClampY(y0);
    b.z = At(cx, cy);
    cx = ClampX(x1);
    float y1 = (float)(int)(y + 0.5f);
    cy = ClampY(y1);
    c.z = At(cx, cy);
    cx = ClampX(x0);
    cy = ClampY(y1);
    d.z = At(cx, cy);
    float fx = u - x0;
    float fy = v - y0;
    float fxy = fx * fy;
    m_val = ((fy - fxy) * d.z + fxy * c.z + (fx - fxy) * b.z + (1.0f - fx - fy + fxy) * a.z) * 0.01f;
}

struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW { float m_0; s_GAM_animInfo **m_4; };
extern s_GAM_animW *g_10804014[][1005];
inline float GAM_AnimLen(s_GAM_animW *a)
{
    if (!a)
        return 0.1f;
    return ((*a->m_4)->m_frames - 1) / (*a->m_4)->m_fps / a->m_0;
}

// View pitch that belongs to a lean: 0 left, 1 right, 2 none
inline float GAM_LeanRy(int s)
{
    switch (s) {
    case 0:
        return -0.314159274f;
    case 1:
        return -0.139626339f;
    case 2:
        return 0.0f;
    }
    return 0.0f;
}

class c_GAM_player {
public:
    float GetViewRy();                              // 0x10172a60
    int GetAnimId(int id);                          // 0x1018de00
    int Stance()
    {
        if (m_328 == 2.0f)
            return 2;
        if (m_328 >= 1.0f)
            return 1;
        return 0;
    }

    unsigned char _0[0x14];
    int m_14;                               // +0x14
    unsigned char _18[0xf0];
    float m_108;                            // +0x108
    unsigned char _10c[0x204];
    unsigned int m_310;                     // +0x310, turn in progress (1-6)
    float m_314;                            // +0x314, its time
    float m_318;                            // +0x318
    unsigned char _31c[0xc];
    float m_328;                            // +0x328, 0 stand, 1 crouch, 2 lie
    unsigned char _32c[0x2fc];
    int m_628;                              // +0x628
    unsigned char _62c[0x10];
    float m_63c;                            // +0x63c
};

// FUNCTION: GAME 0x10172a60
float c_GAM_player::GetViewRy()
{
    if (m_14) {
        COM_message("c_GAM_player::GetViewRy: undefined status");
        return 0.0f;
    }
    float t = (float)fabs(m_318);
    float s = (float)pow(t, 0.7);
    s *= m_318;
    float f;
    int to, from;
    if (m_310 > 0) {
        int w = m_628;
        int id = GetAnimId(m_310 - 1);
        t = (float)pow(m_314 / GAM_AnimLen(g_10804014[w][id]), 0.4f);
        f = 1.0f - t;
    }
    if (m_310 == 0) {
        to = from = (int)m_328;
        f = 1.0f;
        t = 0.0f;
    } else switch (m_310) {
    case 1:
        from = 0;
        to = 1;
        break;
    case 2:
        from = 1;
        to = 0;
        break;
    case 3:
        from = 0;
        to = 2;
        break;
    case 4:
        from = 2;
        to = 0;
        break;
    case 5:
        from = 1;
        to = 2;
        break;
    case 6:
        from = 2;
        to = 1;
        break;
    }
    s = (GAM_LeanRy(from) * f + GAM_LeanRy(to) * t) * s + m_108;
    switch (Stance()) {
    case 0:
        f = 0.005f;
        break;
    case 1:
        f = 0.015f;
        break;
    case 2:
        f = 0.003f;
        break;
    }
    return f * m_63c + s;
}
