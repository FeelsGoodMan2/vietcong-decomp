// logs.dll: lightmap unwrap, neighbour walk, page scaling and the mesh fit into a box.
#include <math.h>
#include <string.h>

#include "../c_vector3.h"

class c_Matrix {
public:
    float m[16];
};

c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70

struct s_Item;
struct s_FaceGroup;
struct s_UWgroup;

struct s_UWpatch {
    int _00[71];
    float m_uv[6];              // +0x11c
    int _134[13];
};

struct s_LM_face {
    int _00[14];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[67];
};

struct s_FaceRef {
    int m_0;                    // +0x00  face
    int m_4;                    // +0x04  neighbours
    int m_8;
    int m_c;
};

struct s_Group {
    int m_n;
    s_FaceRef *m_p;
};

struct s_UnwrapTri {
    int m_0;
    int m_4;
    int m_8;
    int m_c;                    // done
};

class c_STgen {
public:
    void M_1004e220(int t, int *a, int *b, int *c); // 0x1004e220
};

struct s_VertPool {
    void M_1004e6c0(c_Vector3 *tri, int *ia, int *ib, int *ic); // 0x1004e6c0
};

class c_LogUnwrap {
public:
    int m_0;                    // +0x00
    c_Vector3 *m_verts;         // +0x04
    s_UnwrapTri *m_tris;        // +0x08
    int *m_ids;                 // +0x0c
    int m_vertN;                // +0x10
    int m_triN;                 // +0x14
    s_Group *m_group;           // +0x18
    int m_itemN;                // +0x1c
    s_LM_face *m_items;         // +0x20
    c_Vector3 m_tri[3];         // +0x24

    int M_1004eeb0(int n, s_Item *items, s_FaceGroup *groups, int nGroups, int a5, int a6, int a7, int a8, int a9); // 0x1004eeb0
    void M_1004e7f0(int i); // 0x1004e7f0
};

class c_LM_packer {
public:
    void *m_0;
    int m_04[17];
    int M_1004f420(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b, int c); // 0x1004f420
};

// FUNCTION: LOGS 0x1004f420
int c_LM_packer::M_1004f420(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b, int c)
{
    typedef int (c_LogUnwrap::*t_UnwrapFn)(int, s_Item *, s_FaceGroup *, int, float, float, float, float, int);
    float fw = (float)w / a;
    if ((((c_LogUnwrap *)this)->*(t_UnwrapFn)&c_LogUnwrap::M_1004eeb0)(
            n, (s_Item *)p, (s_FaceGroup *)g, ng, (float)h / a, fw, fw, (float)b / a, c))
        return -1;
    for (int i = 0; i < n; i++) {
        p[i].m_uv[0] = a * p[i].m_uv[0];
        p[i].m_uv[1] = a * p[i].m_uv[1];
        p[i].m_uv[2] = a * p[i].m_uv[2];
        p[i].m_uv[3] = a * p[i].m_uv[3];
        p[i].m_uv[4] = a * p[i].m_uv[4];
        p[i].m_uv[5] = a * p[i].m_uv[5];
    }
    return 0;
}

static inline c_Vector3 operator+(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: LOGS 0x1004e7f0
void c_LogUnwrap::M_1004e7f0(int i)
{
    m_tris[m_group->m_p[i].m_0].m_c = 1;
    m_triN++;
    ((c_STgen *)this)->M_1004e220(
        m_group->m_p[i].m_0,
        &m_tris[m_group->m_p[i].m_0].m_0,
        &m_tris[m_group->m_p[i].m_0].m_4,
        &m_tris[m_group->m_p[i].m_0].m_8);
    m_tri[0] = m_items[m_ids[m_group->m_p[i].m_0]].m_pos;
    m_tri[1] = m_items[m_ids[m_group->m_p[i].m_0]].m_e1 + m_items[m_ids[m_group->m_p[i].m_0]].m_pos;
    m_tri[2] = m_items[m_ids[m_group->m_p[i].m_0]].m_e2 + m_items[m_ids[m_group->m_p[i].m_0]].m_pos;
    ((s_VertPool *)this)->M_1004e6c0(
        m_tri,
        &m_tris[m_group->m_p[i].m_0].m_0,
        &m_tris[m_group->m_p[i].m_0].m_4,
        &m_tris[m_group->m_p[i].m_0].m_8);
    if (m_group->m_p[i].m_4 >= 0 && !m_tris[m_group->m_p[i].m_4].m_c)
        M_1004e7f0(m_group->m_p[i].m_4);
    if (m_group->m_p[i].m_8 >= 0 && !m_tris[m_group->m_p[i].m_8].m_c)
        M_1004e7f0(m_group->m_p[i].m_8);
    if (m_group->m_p[i].m_c >= 0 && !m_tris[m_group->m_p[i].m_c].m_c)
        M_1004e7f0(m_group->m_p[i].m_c);
}

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
    s_LogV3(const s_LogV3 &a) { memcpy(this, &a, sizeof(*this)); }
};

struct s_LogEdge {
    int v[2];
};

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    s_LogV3 *m_verts;           // +0x04
    int m_triN;                 // +0x08
    int *m_tris;                // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    int *m_nrms;                // +0x18
    int m_edgeN;                // +0x1c
    s_LogEdge *m_edges;         // +0x20
    s_LogV3 m_min;              // +0x24
    s_LogV3 m_max;              // +0x30

    int Bounds(); // 0x1004aec0
    int M_1004d690(float margin, float maxW, float maxH); // 0x1004d690
};

struct s_Mat {
    float m[4][4];
    void Unit()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
};

class c_LogMat4 {
public:
    float m[4][4];
    c_LogMat4() { Identity(); }
    void Identity(); // 0x1002e4c0
    c_LogMat4 &Mul(float *b); // 0x1004c980
    void Translate(float x, float y, float z); // 0x1004da30
};

static inline s_Mat LOG_MatMul(const s_Mat &a, const s_Mat &b)
{
    s_Mat r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float v = b.m[k][j];
                r.m[i][j] += v * a.m[i][k];
            }
    return r;
}

static inline void UV_SetScale(s_Mat *m, float x, float y, float z)
{
    memset(m, 0, sizeof(*m));
    m->m[0][0] = x;
    m->m[1][1] = y;
    m->m[2][2] = z;
    m->m[3][3] = 1.0f;
}

static inline void UV_SetMove(c_LogMat4 *m, float x, float y, float z)
{
    m->Identity();
    m->m[3][0] = x;
    m->m[3][1] = y;
    m->m[3][2] = z;
}

// FUNCTION: LOGS 0x1004d690
int c_LogUvMesh::M_1004d690(float margin, float maxW, float maxH)
{
    Bounds();
    s_LogV3 min = m_min;
    min.x -= margin;
    min.y -= margin;
    s_LogV3 max = m_max;
    max.x += margin;
    max.y += margin;
    float w = max.x - min.x;
    if (fabs(w - maxW) < 0.00009 && fabs(max.y - min.y - maxH) < 0.00009)
        return 0;
    if (w <= maxW && max.y - min.y <= maxH)
        return 0;
    float sx = maxW / w;
    if (!(sx < 1.0f))
        sx = 1.0f;
    float sy = maxH / (max.y - min.y);
    if (!(sy < 1.0f))
        sy = 1.0f;
    s_Mat mat;
    mat.Unit();
    {
        c_LogMat4 t;
        float x = -min.x, y = -min.y, z = -min.z;
        t.Translate(x, y, z);
        ((c_LogMat4 *)&mat)->Mul((float *)&t);
    }
    s_Mat scale;
    memset(&scale, 0, sizeof(scale));
    UV_SetScale(&scale, sx, sy, 1.0f);
    s_Mat back;
    back.Unit();
    {
        c_LogMat4 t;
        UV_SetMove(&t, sx * min.x, sy * min.y, min.z);
        ((c_LogMat4 *)&back)->Mul((float *)&t);
    }
    s_Mat r = LOG_MatMul(LOG_MatMul(mat, scale), back);
    for (int i = 0; i < m_vertN; i++)
        *(c_Vector3 *)&m_verts[i] = LOG_10012a70(*(c_Vector3 *)&m_verts[i], *(c_Matrix *)&r);
    return 1;
}
