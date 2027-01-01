// logs.dll: drawing the sphere of a burning effect that has no mesh of its own.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return x * x + y * y + z * z; }
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    c_Matrix *m_68;             // +0x68

    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0

    // inlined copy of GetMatrix (0x100087b0)
    __forceinline c_Matrix *Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    LOG_10006b60(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                LOG_10006b60(&m_mat, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
        return &m_mat;
    }
};

class c_RenDev {
public:
#define V5(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4();
#define V10(a) V5(a##0) V5(a##1)
    V10(a) V10(b)
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
    virtual void d6(); virtual void d7();
    virtual c_Vector3 *GetCamPos(); // +0x70
    V10(e) V10(f) virtual void g0();
    virtual void DrawPrim(void *v, void *n, unsigned long fvf, int type, int a, int b, int c, int d); // +0xc8
    V10(h) V10(i)
    virtual void SetState(int mode); // +0x11c
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3();
    virtual void SetTexture(c_Matrix *m); // +0x130
};

extern c_RenDev *g_1036f8a0;

void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag); // 0x100e99a0

struct s_BurnObjRef {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08[23];
    float m_64;                 // +0x64
};

static inline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float w = 1.0f / m->m[15];
    r.x = m->m[12] * w;
    r.y = m->m[13] * w;
    r.z = m->m[14] * w;
    return r;
}

class c_LOG_10016990 {
public:
    int _00[2];
    void *m_08;                 // +0x08
    int _0c[2];
    float m_radius;             // +0x14
    void *m_18;                 // +0x18

    void M_10016990(s_BurnObjRef *o);
};

// FUNCTION: LOGS 0x10016990
void c_LOG_10016990::M_10016990(s_BurnObjRef *o)
{
    if (m_08) {
        c_POS *node = o->m_pos;
        node->GetMatrix();
        g_1036f8a0->SetTexture(&node->m_mat);
        g_1036f8a0->SetState(2);
        g_1036f8a0->DrawPrim(m_18, m_08, 0x42, 4, 0, 6, 1, 1);
    } else {
        s_sphere s;
        memset(&s, 0, sizeof(s));
        s.m_r = m_radius;
        c_POS *node = o->m_pos;
        node->GetMatrix();
        c_Vector3 p = MatPos(&node->m_mat);
        float dist = (p - *g_1036f8a0->GetCamPos()).LengthSq();
        dist = (float)sqrt(dist) / o->m_64;
        int n;
        if (dist > 25.0f)
            n = 6;
        else if (dist < 5.0f)
            n = 20;
        else
            n = (int)(20.0f - (dist - 5.0f) * 0.7f);
        COM_RenderSphere(&s, n, o->m_pos->Update(), 0xff44, 0);
    }
}
