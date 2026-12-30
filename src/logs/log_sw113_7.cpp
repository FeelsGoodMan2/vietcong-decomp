// logs.dll: debug drawing of a circle of the radius around one axis of a node.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[4][4];
};

class c_POS {
public:
    c_Matrix GetMatrix(); // 0x100087b0
};

struct s_LineVtx {
    c_Vector3 m_pos;
    ulong m_col;
};

class c_RenDev {
public:
#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
    V10(a) V10(b) V10(c) V10(d) V10(e)
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    V10(g) V10(h)
    virtual void z1(); virtual void z2(); virtual void z3(); virtual void z4(); virtual void z5();
    virtual void SetWorld(c_Matrix *m);                 // +0x130
};

extern c_RenDev *g_1036f8a0;

void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x1000f570
void LOG_10010030(c_Matrix *m, float rx, float ry, float rz, float px, float py, float pz); // 0x10010030

static __forceinline void MatOne(c_Matrix &a)
{
    memset(&a, 0, sizeof(a));
    for (int i = 0; i < 4; i++)
        a.m[i][i] = 1.0f;
}

static __forceinline c_Vector3 Transform(const c_Vector3 &p, const c_Matrix *m)
{
    c_Vector3 r;
    if (!m)
        return p;
    float w = (float)(1.0f / (m->m[0][3] * p.x + m->m[2][3] * p.z + m->m[1][3] * p.y + m->m[3][3]));
    r.x = (m->m[2][0] * p.z + m->m[1][0] * p.y + m->m[0][0] * p.x + m->m[3][0]) * w;
    r.y = (m->m[0][1] * p.x + m->m[2][1] * p.z + m->m[1][1] * p.y + m->m[3][1]) * w;
    r.z = (m->m[0][2] * p.x + m->m[2][2] * p.z + m->m[1][2] * p.y + m->m[3][2]) * w;
    return r;
}

static __forceinline c_Matrix MatRotX(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_Matrix one;
    MatOne(one);
    c_Matrix t = one;
    t.m[1][1] = c;
    t.m[2][2] = c;
    t.m[1][2] = -s;
    t.m[2][1] = s;
    return t;
}

static __forceinline c_Matrix MatRotY(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_Matrix one;
    MatOne(one);
    c_Matrix t = one;
    t.m[0][0] = c;
    t.m[2][2] = c;
    t.m[2][0] = -s;
    t.m[0][2] = s;
    return t;
}

static __forceinline c_Matrix MatRotZ(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_Matrix one;
    MatOne(one);
    c_Matrix t = one;
    t.m[0][0] = c;
    t.m[1][1] = c;
    t.m[0][1] = -s;
    t.m[1][0] = s;
    return t;
}

// FUNCTION: LOGS 0x1000fc30
void LOG_1000fc30(c_POS *p, float r, int axis, ulong col)
{
    c_Vector3 v;
    memset(&v, 0, sizeof(v));
    switch (axis) {
    case 0:
        v.y = r;
        break;
    case 1:
        v.z = r;
        break;
    case 2:
        v.x = r;
        break;
    }
    s_LineVtx vtx[33];
    c_Matrix mat;
    float a = 0.0f;
    for (int i = 0; i < 32; i++) {
        switch (axis) {
        case 2:
            mat = MatRotZ(a);
            break;
        case 1:
            mat = MatRotY(a);
            break;
        case 0:
            mat = MatRotX(a);
            break;
        }
        vtx[i].m_pos = Transform(v, &mat);
        vtx[i].m_col = col;
        a += 0.19634954631328583f;
    }
    vtx[32] = vtx[0];
    mat = p->GetMatrix();
    float rx, ry, rz, sx, sy, sz, px, py, pz;
    LOG_1000f570(&mat, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
    LOG_10010030(&mat, rx, ry, rz, px, py, pz);
    g_1036f8a0->SetWorld(&mat);
    g_1036f8a0->Draw(vtx, 32, 0x42, 3, 0, 0, 1, 1);
}
