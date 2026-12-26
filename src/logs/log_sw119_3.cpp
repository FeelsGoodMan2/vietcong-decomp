// logs.dll: tetrahedron marker drawn for dummy nodes.
#include <windows.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    c_Matrix *m_68;             // +0x68

    c_Matrix GetMatrix(); // 0x100087b0
    int IsFlag4(); // 0x10008790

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
                    LOG_10006b60(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z, m_move->m_scale.x,
                        m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                LOG_10006b60(&m_mat, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z, m_move->m_scale.x,
                    m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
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
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5)
    virtual void a0(); virtual void a1();
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    V8(6) V8(7)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void SetA(int a);               // +0x11c
    virtual int GetA();                     // +0x120
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual void SetWorld(c_Matrix *m);     // +0x130
    virtual void c3();
    virtual void SetCull(int a);            // +0x138
    virtual int GetCull();                  // +0x13c
};

extern c_RenDev *g_1036f8a0;

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, ulong col, int flag); // 0x100e99a0

struct s_DumVert {
    float x, y, z;
    ulong col;
};

static const int s_dumFace[4][3] = { { 0, 2, 1 }, { 0, 1, 3 }, { 1, 2, 3 }, { 2, 0, 3 } };

#define SCALE(k) \
    for (i = 0; i < 4; i++) { \
        p[i].x = (k) * p[i].x; \
        p[i].y = (k) * p[i].y; \
        p[i].z = (k) * p[i].z; \
    }

#define FILL(c) \
    for (i = 0; i < 12; i++) \
        v[i].col = (c)

// STUB: LOGS 0x1000e930 frame layout, inlined matrix update
void BES_DoRenderDummy(c_POS *pos, ulong type, ulong col, float size, int a)
{
    s_DumVert p[4];
    s_DumVert v[12];
    int i;
    p[0].x = -1.0f;
    p[0].y = -0.577350259f;
    p[0].z = -0.54429996f;
    p[1].x = 1.0f;
    p[1].y = -0.577350259f;
    p[1].z = -0.54429996f;
    p[2].x = 0;
    p[2].y = 1.15470052f;
    p[2].z = -0.54429996f;
    p[3].x = 0;
    p[3].y = 0;
    p[3].z = 1.08859992f;
    switch (type) {
    case 1:
        col = 0x8888ff;
        break;
    case 2:
        col = 0xaaaaaa;
        break;
    case 5:
        col = 0xff00ff;
        break;
    case 16:
        col = 0xff0000;
        SCALE(0.5f);
        break;
    case 6:
        col = 0x8c00;
        goto quarter;
    case 7:
        col = 0xff00;
        goto quarter;
    case 8:
        col = 0x80ff80;
    quarter:
        SCALE(0.25f);
        break;
    case 9:
        SCALE(size);
        break;
    }
    col |= 0x60000000;
    for (i = 0; i < 4; i++)
        p[i].col = col;
    for (i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++)
            v[i * 3 + j] = p[s_dumFace[i][j]];
    pos->GetMatrix();
    g_1036f8a0->SetWorld(&pos->m_mat);
    int z = g_1036f8a0->GetA();
    int cull = g_1036f8a0->GetCull();
    g_1036f8a0->SetA(1);
    g_1036f8a0->Draw(v, 4, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(2);
    switch (type) {
    case 2:
        FILL(0xffaaaaaa);
        break;
    case 5:
        FILL(0xffff00ff);
        break;
    case 16:
        FILL(0xffff0000);
        break;
    case 6:
        col = 0xff008c00;
        goto fill;
    case 7:
        col = 0xff00ff00;
        goto fill;
    case 8:
        col = 0xff80ff80;
    fill:
        FILL(col);
        break;
    }
    col |= 0xff000000;
    FILL(col);
    g_1036f8a0->Draw(v, 4, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(cull);
    g_1036f8a0->SetA(z);
    if (a) {
        s_sphere s;
        s.m_pos.x = p[2].x;
        s.m_pos.y = p[2].y;
        s.m_pos.z = p[2].z;
        s.m_r = size * 0.2f;
        COM_RenderSphere(&s, 4, pos->Update(), col & 0xffffff, 0);
    }
}
