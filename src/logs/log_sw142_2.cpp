// logs.dll: view frustum planes of the camera.
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
};

class c_Matrix {
public:
    float m[16];
};

struct I3D_CameraProp {
    c_Vector3 m_pos;            // +0x00
    float m_fov;                // +0x0c
    float m_near;               // +0x10
    float m_far;                // +0x14
    float m_aspect;             // +0x18
    int _1c[2];
    c_Vector3 m_dir;            // +0x24
    c_Vector3 m_up;             // +0x30
};

class c_RenDev {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual ulong GetWidth(); // +0x3c
    virtual ulong GetHeight(); // +0x40
    virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual void v6c(); virtual void v70(); virtual void v74();
    virtual float GetFarScale(); // +0x78
    virtual void v7c();
    virtual int GetAspect(); // +0x80
    virtual void v84(); virtual void v88();
    virtual int GetMode(); // +0x8c
};

extern c_RenDev *g_1036f8a0;
extern c_Vector3 g_10fa69c8[6];
extern float g_10fe6d70[6];

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70
float V_Dot(c_Vector3 a, c_Vector3 b); // 0x1002b390

inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline void V_Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        float k = 1.0f / l;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

inline c_Vector3 V_Transform(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[11] * v.z + m.m[3] * v.x + m.m[7] * v.y + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[8] * v.z + m.m[4] * v.y + v.x * m.m[0] + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[1] * v.x + m.m[5] * v.y + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[2] * v.x + m.m[6] * v.y + m.m[14]) * w;
    return r;
}

inline float V_DotIn(c_Vector3 a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// STUB: LOGS 0x100e3cb0 x87 order of the corner vectors, frame size
void LOG_100e3cb0(I3D_CameraProp *p)
{
    float w = (float)g_1036f8a0->GetWidth();
    float h = (float)g_1036f8a0->GetHeight();
    float t = p->m_fov * 0.79786003f;
    t = (float)tan(t * 0.5f) * p->m_near;
    float s;
    if (g_1036f8a0->GetMode() == 1) {
        h = (float)g_1036f8a0->GetWidth() * h;
        h = h / ((float)g_1036f8a0->GetHeight() * w);
        s = (float)g_1036f8a0->GetAspect() * h * 1.333333f * t;
    } else {
        s = t * p->m_aspect;
    }
    c_Vector3 a, b, c;
    a.x = -s;
    a.y = p->m_near;
    a.z = -t;
    b.x = -s;
    b.y = p->m_near;
    b.z = t;
    c.x = s;
    c.y = p->m_near;
    c.z = t;
    g_10fa69c8[0] = V_Cross(b, a);
    V_Normalize(&g_10fa69c8[0]);
    g_10fa69c8[1].x = -g_10fa69c8[0].x;
    g_10fa69c8[1].y = g_10fa69c8[0].y;
    g_10fa69c8[1].z = g_10fa69c8[0].z;
    g_10fa69c8[2] = V_Cross(c, b);
    V_Normalize(&g_10fa69c8[2]);
    g_10fa69c8[3].x = g_10fa69c8[2].x;
    g_10fa69c8[3].y = g_10fa69c8[2].y;
    g_10fa69c8[3].z = -g_10fa69c8[2].z;
    g_10fa69c8[4].x = 0.0f;
    g_10fa69c8[4].y = -1.0f;
    g_10fa69c8[4].z = 0.0f;
    g_10fa69c8[5].x = 0.0f;
    g_10fa69c8[5].y = 1.0f;
    g_10fa69c8[5].z = 0.0f;
    c_Vector3 up = p->m_up;
    c_Vector3 right = V_Cross(p->m_dir, up);
    V_Normalize(&right);
    c_Matrix m;
    m.m[0] = right.x;
    m.m[1] = right.y;
    m.m[2] = right.z;
    m.m[4] = p->m_dir.x;
    m.m[5] = p->m_dir.y;
    m.m[6] = p->m_dir.z;
    m.m[8] = p->m_up.x;
    m.m[9] = p->m_up.y;
    m.m[10] = p->m_up.z;
    m.m[3] = m.m[7] = m.m[11] = 0.0f;
    m.m[12] = m.m[13] = m.m[14] = 0.0f;
    m.m[15] = 1.0f;
    g_10fa69c8[0] = V_Transform(g_10fa69c8[0], m);
    g_10fa69c8[1] = V_Transform(g_10fa69c8[1], m);
    g_10fa69c8[2] = V_Transform(g_10fa69c8[2], m);
    g_10fa69c8[3] = LOG_10012a70(g_10fa69c8[3], m);
    g_10fa69c8[4] = LOG_10012a70(g_10fa69c8[4], m);
    g_10fa69c8[5] = LOG_10012a70(g_10fa69c8[5], m);
    c_Vector3 n = p->m_pos.Add(LOG_1002e470(p->m_near, p->m_dir));
    c_Vector3 f = p->m_pos.Add(LOG_1002e470(g_1036f8a0->GetFarScale() * p->m_far, p->m_dir));
    g_10fe6d70[0] = -V_DotIn(g_10fa69c8[0], p->m_pos);
    g_10fe6d70[1] = -V_Dot(g_10fa69c8[1], p->m_pos);
    g_10fe6d70[2] = -V_Dot(g_10fa69c8[2], p->m_pos);
    g_10fe6d70[3] = -V_Dot(g_10fa69c8[3], p->m_pos);
    g_10fe6d70[4] = -V_Dot(g_10fa69c8[4], n);
    g_10fe6d70[5] = -V_Dot(g_10fa69c8[5], f);
}
