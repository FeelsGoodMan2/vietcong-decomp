// logs.dll: c_REN_Bbox::Render, draws a bounding box as 12 lines, optionally in the frame of a position node.
#include <string.h>

typedef unsigned long ulong;

struct c_Vector3 {
    float x, y, z;
};

struct c_Matrix {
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
        if (!(m_flags & 2) && IsFlag4()) {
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

struct s_BboxVert {
    float x, y, z;
    ulong col;
};

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75();
    virtual void SetMatrix(c_Matrix *m);    // +0x130
};

extern c_RenDev *g_1036f8a0;

struct s_POS_ls52;                  // same object as c_POS (the caller's name)

class c_REN_Bbox_ls52 {
public:
    float m_x0, m_x1;           // +0x00
    float m_y0, m_y1;           // +0x08
    float m_z0, m_z1;           // +0x10
    void Render(s_POS_ls52 *pos, unsigned long col, int flag);
};


#define LINE(i, ax, ay, az, bx, by, bz) \
    v[i].x = ax; v[i].y = ay; v[i].z = az; v[i + 1].x = bx; v[i + 1].y = by; v[i + 1].z = bz

static __forceinline void LOG_DrawBox(c_REN_Bbox_ls52 *b, c_POS *pos, ulong col, int flag)
{
    if (!flag) {
        if (pos)
            g_1036f8a0->SetMatrix(pos->Update());
        else
            g_1036f8a0->SetMatrix(0);
    } else {
        c_Matrix m;
        if (pos)
            m = *pos->Update();
        else {
            memset(&m, 0, sizeof(m));
            for (int i = 0; i < 4; i++)
                m.m[i * 5] = 1.0f;
        }
        m.m[8] = -m.m[8];
        m.m[9] = -m.m[9];
        m.m[10] = -m.m[10];
        g_1036f8a0->SetMatrix(&m);
    }

    s_BboxVert v[24];
    for (int i = 0; i < 24; i++)
        v[i].col = col;
    float hx = (b->m_x1 - b->m_x0) * 0.01f;
    float hy = (b->m_y1 - b->m_y0) * 0.01f;
    float hz = (b->m_z1 - b->m_z0) * 0.01f;
    float x0 = b->m_x0 - hx;
    float y0 = b->m_y0 - hy;
    float z0 = b->m_z0 - hz;
    float x1 = hx + b->m_x1;
    float y1 = hy + b->m_y1;
    float z1 = hz + b->m_z1;
    LINE(0, x0, y0, z0, x1, y0, z0);
    LINE(2, x0, y0, z0, x0, y1, z0);
    LINE(4, x0, y1, z0, x1, y1, z0);
    LINE(6, x1, y1, z0, x1, y0, z0);
    LINE(8, x1, y0, z0, x1, y0, z1);
    LINE(10, x0, y0, z0, x0, y0, z1);
    LINE(12, x0, y1, z0, x0, y1, z1);
    LINE(14, x1, y1, z0, x1, y1, z1);
    LINE(16, x0, y0, z1, x1, y0, z1);
    LINE(18, x1, y0, z1, x1, y1, z1);
    LINE(20, x1, y1, z1, x0, y1, z1);
    LINE(22, x0, y1, z1, x0, y0, z1);
    g_1036f8a0->Draw(v, 12, 0x42, 2, 0, 0, 1, 1);
}

// STUB: LOGS 0x100149e0 larger frame and different vertex store order
void c_REN_Bbox_ls52::Render(s_POS_ls52 *pos, unsigned long col, int flag)
{
    LOG_DrawBox(this, (c_POS *)pos, col, flag);
}
