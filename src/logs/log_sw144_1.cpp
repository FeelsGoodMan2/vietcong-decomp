// logs.dll: debug rendering of node objects (skeleton helpers) and shadow geometry.
#include <windows.h>
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }

    // rotation (Euler angles, radians), scale and translation
    __forceinline void Euler(float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
    {
        float cx = (float)cos(rx);
        float cy = (float)cos(ry);
        float cz = (float)cos(rz);
        float nx = (float)sin(rx);
        float ny = (float)sin(ry);
        float nz = (float)sin(rz);
        m[0] = cz * cy * sx;
        m[1] = -nz * cy * sx;
        m[2] = ny * sx;
        m[3] = 0;
        m[4] = (ny * nx * cz + nz * cx) * sy;
        float t = nz * ny;
        m[5] = cz * cx * sy - nx * sy * t;
        m[6] = -nx * cy * sy;
        m[7] = 0;
        m[8] = nz * nx * sz - ny * cz * cx * sz;
        m[9] = (cx * t + nx * cz) * sz;
        m[10] = cy * cx * sz;
        m[11] = 0;
        m[12] = px;
        m[13] = py;
        m[14] = pz;
        m[15] = 1.0f;
    }
};

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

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
    __forceinline void Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    t.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                LOG_10006b60(&m_mat, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z, m_move->m_scale.x,
                    m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
    }
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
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
    virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7();
    virtual void b8();
    virtual void SetWorld(c_Matrix *m);     // +0x130
};

extern c_RenDev *g_1036f8a0;

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, ulong col, int flag); // 0x100e99a0

struct s_LineVert {
    c_Vector3 m_pos;            // +0x00
    ulong m_col;                // +0x0c
};

inline void V_SetVert(s_LineVert &v, const c_Vector3 &p, ulong col)
{
    v.m_pos = p;
    v.m_col = col;
}

// data of dummy type 19: four points and two directions
struct s_SkelA {
    s_NOD *m_nod;               // +0x00
    c_Vector3 m_v[4];           // +0x04
    int _34[24];
    c_Vector3 m_dir[2];         // +0x94
};

// data of dummy type 18: four points
struct s_SkelB {
    s_NOD *m_nod;               // +0x00
    int _04[2];
    c_Vector3 m_v[4];           // +0x0c
};

class c_Skel {
public:
    void M_10017b50(); // 0x10017b50
    void M_10017130(); // 0x10017130
};

inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// STUB: LOGS 0x10017130 vertex copy scheduling and the dot product load order
void c_Skel::M_10017130()
{
    s_SkelA *s = (s_SkelA *)this;
    s_LineVert v[6];
    v[0].m_pos = s->m_v[1];
    v[1].m_pos = s->m_v[0];
    v[2].m_pos = s->m_v[2];
    v[3].m_pos = s->m_v[1];
    v[4].m_pos = s->m_v[2];
    v[5].m_pos = s->m_v[3];
    v[0].m_col = 0x5500ffff;
    v[1].m_col = 0x5500ffff;
    v[2].m_col = 0x55ffffff;
    v[3].m_col = 0x5500ffff;
    v[4].m_col = 0x55ffffff;
    v[5].m_col = 0x55ffffff;
    c_POS *p = s->m_nod->m_pos;
    p->GetMatrix();
    g_1036f8a0->SetWorld(&p->m_mat);
    g_1036f8a0->Draw(v, 2, 0x42, 4, 0, 0, 1, 1);
    s_sphere sph;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        sph.m_pos = s->m_v[i];
        sph.m_r = 0.1f;
        c_POS *q = s->m_nod->m_pos;
        q->GetMatrix();
        COM_RenderSphere(&sph, 8, &q->m_mat, 0xff00ffff, 0);
    }
    for (i = 0; i < 2; i++) {
        if (V_Dot(s->m_dir[i], s->m_dir[i]) > 0.1f) {
            sph.m_pos = s->m_dir[i];
            sph.m_r = 0.15f;
            COM_RenderSphere(&sph, 0xc, 0, 0xffff00ff, 1);
        }
    }
}

// STUB: LOGS 0x10017b50 register allocation (this spilled in the original)
void c_Skel::M_10017b50()
{
    s_SkelB *s = (s_SkelB *)this;
    s_LineVert v[4];
    unsigned int i;
    for (i = 0; i < 4; i++) {
        v[i].m_pos.x = s->m_v[i].x;
        v[i].m_pos.y = s->m_v[i].y;
        v[i].m_pos.z = s->m_v[i].z;
        if (i < 2)
            v[i].m_col = 0xffff8800;
        else
            v[i].m_col = 0xffff0088;
    }
    c_POS *p = s->m_nod->m_pos;
    p->GetMatrix();
    g_1036f8a0->SetWorld(&p->m_mat);
    g_1036f8a0->Draw(v, 2, 0x42, 2, 0, 0, 1, 1);
    for (i = 0; i < 4; i++) {
        s_sphere sph;
        sph.m_pos = s->m_v[i];
        sph.m_r = 0.1f;
        c_POS *q = s->m_nod->m_pos;
        q->Update();
        COM_RenderSphere(&sph, 5, &q->m_mat, 0xffffff00, 0);
    }
}

struct s_ShadowFace {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[6];
};

class c_ShadowObj {
public:
    ulong m_flags;              // +0x00
    c_POS *m_pos;               // +0x04
    unsigned int m_n;           // +0x08
    s_ShadowFace *m_face;       // +0x0c
    s_ShadowFace *m_10;         // +0x10

    void M_10017ff0(); // 0x10017ff0
};

inline c_Vector3 MatVec(c_Matrix *m, const c_Vector3 &v)
{
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: LOGS 0x10017ff0 frame 8 B too big, x87 load order in matrix * vector
void c_ShadowObj::M_10017ff0()
{
    c_POS *p = m_pos;
    m_flags &= ~4;
    p->GetMatrix();
    for (unsigned int i = 0; i < m_n; i++) {
        for (int k = 0; k < 3; k++)
            m_10[i].m_v[k] = MatVec(&p->m_mat, m_face[i].m_v[k]);
        s_ShadowFace *f = &m_10[i];
        float ax = f->m_v[1].x - f->m_v[0].x;
        float ay = f->m_v[1].y - f->m_v[0].y;
        float az = f->m_v[1].z - f->m_v[0].z;
        float bx = f->m_v[0].x - f->m_v[2].x;
        float by = f->m_v[0].y - f->m_v[2].y;
        float bz = f->m_v[0].z - f->m_v[2].z;
        f->m_n.x = ay * bz - az * by;
        f->m_n.y = az * bx - ax * bz;
        f->m_n.z = ax * by - ay * bx;
        float len = (float)sqrt(f->m_n.x * f->m_n.x + f->m_n.y * f->m_n.y + f->m_n.z * f->m_n.z);
        if (len > 0.0f) {
            float inv = 1.0f / len;
            f->m_n.x = inv * f->m_n.x;
            f->m_n.y = inv * f->m_n.y;
            f->m_n.z = inv * f->m_n.z;
        }
        f->m_d = f->m_n.y * f->m_v[0].y + f->m_n.x * f->m_v[0].x + f->m_v[0].z * f->m_n.z;
    }
}
