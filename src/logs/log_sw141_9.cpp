// logs.dll: is a bounding box completely inside a screen rectangle.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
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
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(a) V8(b) V8(c) V8(d) V8(e) V8(f) V8(g)
    virtual void b0(); virtual void b1();
    virtual void Project(int n, c_Vector3 *in, c_Vector3 *out, int a, c_Matrix *m);  // +0x228
};

extern c_RenDev *g_1036f8a0;

class c_REN_Bbox {
public:
    float m_x0, m_x1;           // +0x00
    float m_y0, m_y1;           // +0x08
    float m_z0, m_z1;           // +0x10
    int IsIn2DRect(c_POS *pos, int x0, int y0, int x1, int y1);
};

// FUNCTION: LOGS 0x10014790
int c_REN_Bbox::IsIn2DRect(c_POS *pos, int x0, int y0, int x1, int y1)
{
    c_Vector3 in[8];
    unsigned int i;
    for (i = 0; i < 8; i++) {
        c_Vector3 v;
        v.x = i & 1 ? m_x0 : m_x1;
        v.y = i & 2 ? m_y0 : m_y1;
        v.z = i < 4 ? m_z0 : m_z1;
        in[i] = v;
    }
    c_Vector3 out[8];
    g_1036f8a0->Project(8, in, out, 0, pos->Update());
    for (i = 0; i < 8; i++) {
        if (!(out[i].z < 1.0f))
            return 0;
        int x = (int)out[i].x;
        int y = (int)out[i].y;
        if (x < x0 || x > x1 || y < y0 || y > y1)
            return 0;
    }
    return 1;
}
