// logs.dll: debug drawing of a light (range circles, or the two cones of a spot light).
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class c_Matrix {
public:
    float m[4][4];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    void *m_68;                 // +0x68

    void Release(ulong *link); // 0x10008250
    c_Matrix GetMatrix(); // 0x100087b0

    void SetPos(float x, float y, float z) { m_move->m_pos.x = x; m_move->m_pos.y = y; m_move->m_pos.z = z; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }
};

class c_POSr {
public:
    void AddRef(ulong *link); // 0x10010880
};

inline void POS_Init(c_POS *p, c_POS *parent)
{
    if (parent)
        ((c_POSr *)parent)->AddRef(&p->m_flags);
    memset(p, 0, sizeof(c_POS));
    p->m_parent = parent;
    p->m_refs = 1;
    p->m_nLink = 0;
    p->m_link = 0;
    p->m_move = 0;
    p->m_flags = 0;
    p->m_68 = 0;
    p->m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
    memset(p->m_move, 0, sizeof(s_POS_move));
    p->m_move->m_scale.z = 1.0f;
    p->m_move->m_scale.y = 1.0f;
    p->m_move->m_scale.x = 1.0f;
    memset(p->m_mat, 0, 64);
    p->m_mat[0] = 1.0f;
    p->m_flags |= 0xc;
    p->m_mat[5] = 1.0f;
    p->m_mat[10] = 1.0f;
    p->m_mat[15] = 1.0f;
}

struct s_lig_color;

struct s_lig_light {
    int _00[3];                 // +0x00  colour
    float m_radius;             // +0x0c
    float m_cosTheta;           // +0x10
    float m_cosPhi;             // +0x14
    float m_constF;             // +0x18
    float m_linearF;            // +0x1c
    ulong m_flags;              // +0x20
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
    V10(j) V10(k) V10(l) V10(m) V10(n) V10(o) V10(p) V10(q) V10(r) V10(s) V10(t)
    virtual void u1(); virtual void u2(); virtual void u3(); virtual void u4(); virtual void u5(); virtual void u6();
    virtual void u7();
    virtual int IsSpecialLight(s_lig_light *l);         // +0x308
};

extern c_RenDev *g_1036f8a0;

ulong LIG_GetDwColor(s_lig_color *c); // 0x1006e700
void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x1000f570
// circle of the radius around one axis of the node
void LOG_1000fc30(c_POS *p, float r, int axis, ulong col); // 0x1000fc30
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
c_Vector3 LOG_10010810(c_Matrix *m); // 0x10010810

inline c_Vector3 POS_WorldPos(c_POS *p)
{
    p->GetMatrix();
    return LOG_10010810((c_Matrix *)p->m_mat);
}

inline c_Vector3 POS_ToWorld(c_POS *p, c_Vector3 v)
{
    p->GetMatrix();
    return LOG_10005de0(&v, p->m_mat);
}

inline void DrawLine(const c_Vector3 &a, const c_Vector3 &b, ulong col)
{
    s_LineVtx v[2];
    v[0].m_pos = a;
    v[1].m_pos = b;
    v[0].m_col = v[1].m_col = col;
    g_1036f8a0->SetWorld(0);
    g_1036f8a0->Draw(v, 1, 0x42, 2, 0, 0, 1, 1);
}

// STUB: LOGS 0x100100f0 temporaries of the inlined line helpers, smaller frame
void BES_RenderLight(c_POS *p, ulong type, s_lig_light *l)
{
    if (!l)
        return;
    ulong col;
    if (!g_1036f8a0->IsSpecialLight(l))
        col = LIG_GetDwColor((s_lig_color *)l);
    else
        col = 0x111100;
    col |= 0xff000000;
    if (l->m_flags & 1) {
        c_Matrix m;
        m = p->GetMatrix();
        float rx, ry, rz, sx, sy, sz, px, py, pz;
        c_POS *apex = (c_POS *)BES_Alloc(sizeof(c_POS));
        POS_Init(apex, 0);
        LOG_1000f570(&m, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
        apex->SetPos(px, py, pz);
        apex->SetRot(rx, ry, rz);
        apex->SetScale(1.0f, 1.0f, 1.0f);
        c_POS *base = (c_POS *)BES_Alloc(sizeof(c_POS));
        POS_Init(base, apex);
        base->SetPos(l->m_radius, 0.0f, 0.0f);
        for (unsigned int i = 0; i < 2; i++) {
            float cs, s;
            if (i == 0) {
                cs = l->m_cosTheta;
                s = (float)sin(acos(cs));
            } else {
                cs = l->m_cosPhi;
                s = (float)sin(acos(cs));
                col = 0xff888888;
            }
            LOG_1000fc30(base, l->m_radius * s / cs, 0, col);
            c_Vector3 top = POS_WorldPos(apex);
            DrawLine(POS_ToWorld(apex, c_Vector3(l->m_radius, l->m_radius * s / cs, 0.0f)), top, col);
            DrawLine(POS_ToWorld(apex, c_Vector3(l->m_radius, -(l->m_radius * s / cs), 0.0f)), top, col);
            DrawLine(POS_ToWorld(apex, c_Vector3(l->m_radius, 0.0f, l->m_radius * s / cs)), top, col);
            DrawLine(POS_ToWorld(apex, c_Vector3(l->m_radius, 0.0f, -(l->m_radius * s / cs))), top, col);
        }
        base->Release(0);
        apex->Release(0);
    } else {
        LOG_1000fc30(p, l->m_radius, 0, col);
        LOG_1000fc30(p, l->m_radius, 1, col);
        LOG_1000fc30(p, l->m_radius, 2, col);
    }
}
