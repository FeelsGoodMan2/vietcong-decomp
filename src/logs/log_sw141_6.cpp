// logs.dll: rendering the octahedron marker of a helper node.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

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

class c_LogNode;

extern c_RenDev *g_1036f8a0;
extern int g_10173404[8][3];

void LOG_1000f250(c_Vector3 *v); // 0x1000f250
void LOG_10010940(c_LogNode *nod); // 0x10010940

// STUB: LOGS 0x10010f10 color kept in a register, vertex loop layout
void LOG_10010f10(c_POS *p, int type, int nr)
{
    unsigned long col;
    switch (type) {
    case 3:
        col = nr != 1 ? 0xffff00 : 0x111100;
        break;
    case 4:
        col = 0xff0000;
        break;
    case 11:
        LOG_10010940((c_LogNode *)p);
        col = 0xffff;
        break;
    case 23:
        col = 0xffffff;
        break;
    case 24:
        col = 0xff88ff;
        break;
    }
    c_Vector3 v[6];
    LOG_1000f250(v);
    s_DrawVert d[24];
    int i;
    for (i = 0; i < 8; i++) {
        for (int k = 0; k < 3; k++) {
            d[i * 3 + k].x = v[g_10173404[i][k]].x;
            d[i * 3 + k].y = v[g_10173404[i][k]].y;
            d[i * 3 + k].z = v[g_10173404[i][k]].z;
            d[i * 3 + k].col = col + 0x60000000;
        }
    }
    g_1036f8a0->SetWorld(p->Update());
    int a = g_1036f8a0->GetA();
    int cull = g_1036f8a0->GetCull();
    g_1036f8a0->SetA(1);
    g_1036f8a0->Draw(d, 8, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(2);
    for (i = 0; i < 24; i++)
        d[i].col = col - 0x1000000;
    g_1036f8a0->Draw(d, 8, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(cull);
    g_1036f8a0->SetA(a);
}
