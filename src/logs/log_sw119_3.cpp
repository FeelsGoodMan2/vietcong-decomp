// logs.dll: tetrahedron marker drawn for dummy nodes.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

#include "../c_vector3.h"

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(*this)); }
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

static __forceinline void DUM_Euler(c_Matrix *r, float rx, float ry, float rz, float sx, float sy, float sz, float x, float y, float z)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    r->m[0] = cz * cy * sx;
    r->m[1] = -nz * cy * sx;
    r->m[2] = ny * sx;
    r->m[3] = 0;
    r->m[4] = ny * nx * cz * sy + nz * cx * sy;
    r->m[5] = cz * cx * sy - nz * ny * nx * sy;
    r->m[6] = -nx * cy * sy;
    r->m[7] = 0;
    r->m[8] = nz * nx * sz - ny * cz * cx * sz;
    r->m[9] = nz * ny * cx * sz + nx * cz * sz;
    r->m[10] = cy * cx * sz;
    r->m[11] = 0;
    r->m[12] = x;
    r->m[13] = y;
    r->m[14] = z;
    r->m[15] = 1.0f;
}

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

    __forceinline int Dirty()
    {
        return (m_flags & 4) ? 1 : m_parent ? m_parent->IsFlag4() : 0;
    }
    // inlined copy of GetMatrix (0x100087b0)
    __forceinline c_Matrix *Update()
    {
        if (!(m_flags & 2) && Dirty()) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            s_POS_move *mv;
            if (m_parent) {
                mv = m_move;
                if (mv) {
                    c_Matrix t;
                    DUM_Euler(&t, mv->m_rot.x, mv->m_rot.y, mv->m_rot.z, mv->m_scale.x, mv->m_scale.y, mv->m_scale.z,
                        mv->m_pos.x, mv->m_pos.y, mv->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else {
                mv = m_move;
                if (mv)
                    DUM_Euler(&m_mat, mv->m_rot.x, mv->m_rot.y, mv->m_rot.z, mv->m_scale.x, mv->m_scale.y, mv->m_scale.z,
                        mv->m_pos.x, mv->m_pos.y, mv->m_pos.z);
                else
                    m_mat = *m_68;
            }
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


#define SCALE(k) \
    for (i = 0; i < 4; i++) { \
        p[i].x = (k) * p[i].x; \
        p[i].y = (k) * p[i].y; \
        p[i].z = (k) * p[i].z; \
    }

static __forceinline void DUM_Fill(s_DumVert *v, ulong c)
{
    for (int i = 0; i < 12; i++)
        v[i].col = c;
}

// FUNCTION: LOGS 0x1000e930
void BES_DoRenderDummy(c_POS *pos, ulong type, ulong col, float size, int a)
{
    s_DumVert p[4];
    s_DumVert v[100];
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
    v[0] = p[0];
    v[1] = p[2];
    v[2] = p[1];
    v[3] = p[0];
    v[4] = p[1];
    v[5] = p[3];
    v[6] = p[1];
    v[7] = p[2];
    v[8] = p[3];
    v[9] = p[2];
    v[10] = p[0];
    v[11] = p[3];
    pos->GetMatrix();
    g_1036f8a0->SetWorld(&pos->m_mat);
    int z = g_1036f8a0->GetA();
    int cull = g_1036f8a0->GetCull();
    g_1036f8a0->SetA(1);
    g_1036f8a0->Draw(v, 4, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(2);
    switch (type) {
    case 2:
        DUM_Fill(v, 0xffaaaaaa);
        break;
    case 5:
        DUM_Fill(v, 0xffff00ff);
        break;
    case 16:
        DUM_Fill(v, 0xffff0000);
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
        DUM_Fill(v, col);
        break;
    }
    col |= 0xff000000;
    DUM_Fill(v, col);
    g_1036f8a0->Draw(v, 4, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(cull);
    g_1036f8a0->SetA(z);
    if (a) {
        s_sphere s;
        s.m_pos.x = p[2].x;
        s.m_pos.y = p[2].y;
        s.m_pos.z = p[2].z;
        s.m_r = size * 0.2f;
        col &= 0xffffff;
        c_Matrix *m = pos->Update();
        COM_RenderSphere(&s, 4, m, col, 0);
    }
}
