// logs.dll: rendering the faces of a helper node.
#include <windows.h>
#include <math.h>
#include <string.h>

#include "../c_vector3.h"

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }

    __forceinline void Euler(float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
    {
        m[3] = 0;
        m[7] = 0;
        m[11] = 0;
        float cx = (float)cos(rx);
        float cy = (float)cos(ry);
        float cz = (float)cos(rz);
        float nx = (float)sin(rx);
        float ny = (float)sin(ry);
        float nz = (float)sin(rz);
        m[0] = cz * cy * sx;
        m[1] = -(nz * cy * sx);
        m[2] = ny * sx;
        m[4] = (ny * nx * cz + nz * cx) * sy;
        float t = nz * ny;
        m[5] = cz * cx * sy - nx * sy * t;
        m[6] = -(nx * cy * sy);
        m[8] = nz * nx * sz - ny * cz * cx * sz;
        m[9] = (cx * t + nx * cz) * sz;
        m[10] = cy * cx * sz;
        m[12] = px;
        m[13] = py;
        m[14] = pz;
        m[15] = 1.0f;
    }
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
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    c_Matrix *m_68;             // +0x68

    void GetScale(c_Vector3 *out); // 0x10008670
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
                    t.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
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

struct s_DrawVert {
    float x, y, z;
    unsigned long col;
};

struct s_CfaceRec {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];
};

struct s_NodFaces {
    int m_n;                    // +0x00
    s_CfaceRec *m_f;            // +0x04
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    int _08[16];
    s_NodFaces *m_faces;        // +0x48
};

struct s_RenDummy {
    int m_type;                 // +0x00
    c_POS *m_pos;               // +0x04
    s_NOD *m_nod;               // +0x08
    int _0c[2];
    int m_14;                   // +0x14
    int _18;
    unsigned long m_col;        // +0x1c
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;

static __forceinline void PosEuler(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0] = cz * cy * sx;
    m->m[1] = -nz * cy * sx;
    m->m[2] = ny * sx;
    m->m[3] = 0;
    m->m[4] = ny * nx * cz * sy + nz * cx * sy;
    m->m[5] = cz * cx * sy - nz * ny * nx * sy;
    m->m[6] = -nx * cy * sy;
    m->m[7] = 0;
    m->m[8] = nz * nx * sz - ny * cz * cx * sz;
    m->m[9] = nz * ny * cx * sz + nx * cz * sz;
    m->m[10] = cy * cx * sz;
    m->m[11] = 0;
    m->m[12] = px;
    m->m[13] = py;
    m->m[14] = pz;
    m->m[15] = 1.0f;
}

// inlined copy of c_POS::GetMatrix (0x100087b0)
static __forceinline c_Matrix *PosUpdate(c_POS *p)
{
    if (!(p->m_flags & 2) && ((p->m_flags & 4) || (p->m_parent && p->m_parent->IsFlag4()))) {
        for (unsigned int i = 0; i < p->m_nLink; i++)
            *p->m_link[i] |= 4;
        p->m_flags &= ~4;
        s_POS_move *mv;
        if (p->m_parent) {
            mv = p->m_move;
            if (mv) {
                c_Matrix t;
                PosEuler(&t, mv->m_rot.x, mv->m_rot.y, mv->m_rot.z, mv->m_scale.x, mv->m_scale.y, mv->m_scale.z,
                    mv->m_pos.x, mv->m_pos.y, mv->m_pos.z);
                p->m_mat = LOG_10005920(p->m_parent->GetMatrix(), t);
            } else
                p->m_mat = LOG_10005920(p->m_parent->GetMatrix(), *p->m_68);
        } else {
            mv = p->m_move;
            if (mv)
                LOG_10006b60(&p->m_mat, mv->m_rot.x, mv->m_rot.y, mv->m_rot.z, mv->m_scale.x, mv->m_scale.y, mv->m_scale.z,
                    mv->m_pos.x, mv->m_pos.y, mv->m_pos.z);
            else
                p->m_mat = *p->m_68;
        }
    }
    return &p->m_mat;
}

// FUNCTION: LOGS 0x1000e240
void LOG_1000e240(s_RenDummy *d)
{
    s_NodFaces *f = d->m_nod->m_faces;
    if (f && (unsigned int)f->m_n > 0) {
        s_DrawVert *v = (s_DrawVert *)HeapAlloc(g_110cb9f0, 0, f->m_n * 3 * sizeof(s_DrawVert));
        if (v) {
            int a = d->m_14;
            unsigned long col = d->m_col;
            int k = 0;
            for (int i = 0; i < f->m_n; i++) {
                v[k].x = f->m_f[i].m_v[0].x;
                v[k].y = f->m_f[i].m_v[0].y;
                v[k].z = f->m_f[i].m_v[0].z;
                v[k].col = col;
                k++;
                v[k].x = f->m_f[i].m_v[1].x;
                v[k].y = f->m_f[i].m_v[1].y;
                v[k].z = f->m_f[i].m_v[1].z;
                v[k].col = col;
                k++;
                v[k].x = f->m_f[i].m_v[2].x;
                v[k].y = f->m_f[i].m_v[2].y;
                v[k].z = f->m_f[i].m_v[2].z;
                v[k].col = col;
                k++;
            }
            c_POS *pos = d->m_nod->m_pos;
            g_1036f8a0->SetWorld(PosUpdate(pos));
            int oldA = g_1036f8a0->GetA();
            int cull = g_1036f8a0->GetCull();
            g_1036f8a0->SetA(a);
            g_1036f8a0->SetCull(3);
            g_1036f8a0->Draw(v, f->m_n, 0x42, 4, 0, 0, 0, 1);
            g_1036f8a0->SetA(oldA);
            g_1036f8a0->SetCull(cull);
            HeapFree(g_110cb9f0, 0, v);
        }
    }
}
