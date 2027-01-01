// logs.dll: helper node meshes (level camera, north star, sprite) and the line test against node faces.
#include <windows.h>
#include <math.h>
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

    c_Matrix *UpdateCall()
    {
        GetMatrix();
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

// one face of a node mesh
struct s_CfacePlane {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[3];
    unsigned short m_uv[6];     // +0x40
    void CalcPlane(); // 0x1000c550
};

struct c_cface;

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

class c_NodFaces {
public:
    int m_n;                    // +0x00
    s_CfacePlane *m_f;          // +0x04
    int m_8;                    // +0x08
    float *m_box;               // +0x0c min/max pairs x, y, z

    float LineIntersect(c_POS *pos, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int flag);
};

struct s_NOD {
    int _00[18];
    c_NodFaces *m_faces;        // +0x48
};

struct s_SPO_tmpl {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_vert;          // +0x08
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern c_Vector3 g_1018f098[];
extern c_Vector3 g_1018fb30[];
extern s_DrawVert g_1018f4f8[];
extern s_DrawVert g_1018cac0[];

int CALC_InterLineGlobe(c_Vector3 &o, c_Vector3 &d, s_sphere *s);
int CALC_InterLineCfaceFront(c_Vector3 *o, c_Vector3 *d, c_cface *f, float *t, float *max);
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

static __forceinline c_Vector3 V_Scale(const c_Vector3 &v, float s)
{
    c_Vector3 r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}

static __forceinline void V_Cross(c_Vector3 *o, float ax, float ay, float az, float bx, float by, float bz)
{
    o->x = bz * ay - by * az;
    o->y = bx * az - bz * ax;
    o->z = by * ax - bx * ay;
}

static __forceinline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

static __forceinline float V_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline void F_Uv(s_CfacePlane *f)
{
    f->m_uv[1] = f->m_uv[3] = f->m_uv[5] = 0xffff;
    f->m_uv[0] = f->m_uv[2] = f->m_uv[4] = 0;
}

static __forceinline void Range(float *b, float v)
{
    if (v < b[0])
        b[0] = v;
    else if (v > b[1])
        b[1] = v;
}

static __forceinline void F_Plane(s_CfacePlane *f)
{
    float ax = f->m_v[1].x - f->m_v[0].x;
    float ay = f->m_v[1].y - f->m_v[0].y;
    float az = f->m_v[1].z - f->m_v[0].z;
    float bx = f->m_v[0].x - f->m_v[2].x;
    float by = f->m_v[0].y - f->m_v[2].y;
    float bz = f->m_v[0].z - f->m_v[2].z;
    V_Cross(&f->m_n, ax, ay, az, bx, by, bz);
    V_Norm(&f->m_n);
    float d = f->m_n.x * f->m_v[0].x + f->m_n.y * f->m_v[0].y;
    float z = f->m_v[0].z;
    d += z * f->m_n.z;
    f->m_d = d;
}

static __forceinline void F_Range(c_NodFaces *f, int k, float v)
{
    float *b = f->m_box;
    if (v < b[k])
        b[k] = v;
    else if (v > b[k + 1])
        b[k + 1] = v;
}

static __forceinline int FillMesh(s_NOD *n, float size, const c_Vector3 *t, int nFace)
{
    n->m_faces = (c_NodFaces *)HeapAlloc(g_110cb9f0, 0, sizeof(c_NodFaces));
    if (!n->m_faces)
        return 0;
    n->m_faces->m_box = (float *)HeapAlloc(g_110cb9f0, 0, 24);
    if (!n->m_faces->m_box) {
        BES_FREE(n->m_faces);
        return 0;
    }
    n->m_faces->m_n = nFace;
    n->m_faces->m_f = (s_CfacePlane *)HeapAlloc(g_110cb9f0, 0, n->m_faces->m_n * sizeof(s_CfacePlane));
    if (!n->m_faces->m_f) {
        BES_FREE(n->m_faces->m_box);
        BES_FREE(n->m_faces);
        return 0;
    }
    n->m_faces->m_8 = 1;
    int i;
    for (i = 0; i < nFace; i++) {
        n->m_faces->m_f[i].m_v[0] = V_Scale(t[i * 3], size);
        n->m_faces->m_f[i].m_v[1] = V_Scale(t[i * 3 + 1], size);
        n->m_faces->m_f[i].m_v[2] = V_Scale(t[i * 3 + 2], size);
        F_Plane(&n->m_faces->m_f[i]);
        F_Uv(&n->m_faces->m_f[i]);
    }
    n->m_faces->m_box[0] = t[0].x * size;
    n->m_faces->m_box[1] = t[0].x * size;
    n->m_faces->m_box[2] = t[0].y * size;
    n->m_faces->m_box[3] = t[0].y * size;
    n->m_faces->m_box[4] = t[0].z * size;
    n->m_faces->m_box[5] = t[0].z * size;
    for (i = 1; i < nFace * 3; i++) {
        F_Range(n->m_faces, 0, t[i].x * size);
        F_Range(n->m_faces, 2, t[i].y * size);
        F_Range(n->m_faces, 4, t[i].z * size);
    }
    return 1;
}

// FUNCTION: LOGS 0x100032a0
int BES_NOD_LvlCamera_Fill_nod_cface(s_NOD *n, float size)
{
    return FillMesh(n, size, g_1018f098, 31);
}

static __forceinline void DrawMesh(c_POS *pos, s_DrawVert *v, int nFace)
{
    g_1036f8a0->SetWorld(pos->Update());
    int a = g_1036f8a0->GetA();
    int cull = g_1036f8a0->GetCull();
    g_1036f8a0->SetA(1);
    g_1036f8a0->Draw(v, nFace, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(2);
    g_1036f8a0->Draw(v, nFace, 0x42, 4, 0, 6, 1, 1);
    g_1036f8a0->SetCull(cull);
    g_1036f8a0->SetA(a);
}

// STUB: LOGS 0x10003660 argument load order of the inlined Euler matrix
void BES_DoRenderLvlCamera(c_POS *pos, unsigned long color, float size)
{
    for (int i = 0; i < 93; i++) {
        g_1018f4f8[i].x = g_1018f098[i].x * size;
        g_1018f4f8[i].y = g_1018f098[i].y * size;
        g_1018f4f8[i].z = g_1018f098[i].z * size;
        g_1018f4f8[i].col = color;
    }
    DrawMesh(pos, g_1018f4f8, 31);
}

// FUNCTION: LOGS 0x100040e0
int BES_NOD_Northstar_Fill_nod_cface(s_NOD *n, float size)
{
    return FillMesh(n, size, g_1018fb30, 22);
}

// STUB: LOGS 0x100044a0 argument load order of the inlined Euler matrix
void BES_DoRenderNorthstar(c_POS *pos, unsigned long color, float size)
{
    for (int i = 0; i < 66; i++) {
        g_1018cac0[i].x = g_1018fb30[i].x * size;
        g_1018cac0[i].y = g_1018fb30[i].y * size;
        g_1018cac0[i].z = g_1018fb30[i].z * size;
        g_1018cac0[i].col = color;
    }
    DrawMesh(pos, g_1018cac0, 22);
}

static __forceinline void Range2(float *b, const float &v)
{
    if (b[0] > v)
        b[0] = v;
    else if (b[1] < v)
        b[1] = v;
}

static __forceinline void F_PlaneVal(s_CfacePlane *f)
{
    float ax = f->m_v[1].x - f->m_v[0].x;
    float ay = f->m_v[1].y - f->m_v[0].y;
    float az = f->m_v[1].z - f->m_v[0].z;
    float bx = f->m_v[0].x - f->m_v[2].x;
    float by = f->m_v[0].y - f->m_v[2].y;
    float bz = f->m_v[0].z - f->m_v[2].z;
    V_Cross(&f->m_n, ax, ay, az, bx, by, bz);
    V_Norm(&f->m_n);
    float z = f->m_v[0].z;
    float d = z * f->m_n.z + f->m_v[0].x * f->m_n.x;
    d += f->m_n.y * f->m_v[0].y;
    f->m_d = d;
}

// FUNCTION: LOGS 0x10004b50
void LOG_10004b50(s_NOD *n, s_SPO_tmpl *t)
{
    n->m_faces = (c_NodFaces *)HeapAlloc(g_110cb9f0, 0, sizeof(c_NodFaces));
    n->m_faces->m_8 = 1;
    n->m_faces->m_box = (float *)HeapAlloc(g_110cb9f0, 0, 24);
    n->m_faces->m_box[0] = t->m_vert[0].x;
    n->m_faces->m_box[1] = t->m_vert[0].x;
    n->m_faces->m_box[2] = t->m_vert[0].y;
    n->m_faces->m_box[3] = t->m_vert[0].y;
    n->m_faces->m_box[4] = t->m_vert[0].z;
    n->m_faces->m_box[5] = t->m_vert[0].z;
    for (unsigned short i = 1; i < t->m_nVert; i++) {
        float *b = n->m_faces->m_box;
        if (b[0] > t->m_vert[i].x)
            b[0] = t->m_vert[i].x;
        else if (b[1] < t->m_vert[i].x)
            b[1] = t->m_vert[i].x;
        b = n->m_faces->m_box;
        if (b[2] > t->m_vert[i].y)
            b[2] = t->m_vert[i].y;
        else if (b[3] < t->m_vert[i].y)
            b[3] = t->m_vert[i].y;
        b = n->m_faces->m_box;
        if (b[4] > t->m_vert[i].z)
            b[4] = t->m_vert[i].z;
        else if (b[5] < t->m_vert[i].z)
            b[5] = t->m_vert[i].z;
    }
    n->m_faces->m_n = t->m_nIdx / 3;
    n->m_faces->m_f = (s_CfacePlane *)HeapAlloc(g_110cb9f0, 0, n->m_faces->m_n * sizeof(s_CfacePlane));
    for (unsigned short j = 0; j < (unsigned short)n->m_faces->m_n; j++) {
        n->m_faces->m_f[j].m_v[0].x = t->m_vert[t->m_idx[j * 3]].x;
        n->m_faces->m_f[j].m_v[0].y = t->m_vert[t->m_idx[j * 3]].y;
        n->m_faces->m_f[j].m_v[0].z = t->m_vert[t->m_idx[j * 3]].z;
        n->m_faces->m_f[j].m_v[1].x = t->m_vert[t->m_idx[j * 3 + 1]].x;
        n->m_faces->m_f[j].m_v[1].y = t->m_vert[t->m_idx[j * 3 + 1]].y;
        n->m_faces->m_f[j].m_v[1].z = t->m_vert[t->m_idx[j * 3 + 1]].z;
        n->m_faces->m_f[j].m_v[2].x = t->m_vert[t->m_idx[j * 3 + 2]].x;
        n->m_faces->m_f[j].m_v[2].y = t->m_vert[t->m_idx[j * 3 + 2]].y;
        n->m_faces->m_f[j].m_v[2].z = t->m_vert[t->m_idx[j * 3 + 2]].z;
        F_PlaneVal(&n->m_faces->m_f[j]);
        F_Uv(&n->m_faces->m_f[j]);
    }
}

static __forceinline c_Vector3 V_Transform(const c_Vector3 &v, const c_Matrix *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.y * m->m[7] + m->m[3] * v.x + v.z * m->m[11] + m->m[15]);
    r.x = (v.x * m->m[0] + v.z * m->m[8] + v.y * m->m[4] + m->m[12]) * w;
    r.y = (v.z * m->m[9] + v.y * m->m[5] + v.x * m->m[1] + m->m[13]) * w;
    r.z = (v.z * m->m[10] + v.y * m->m[6] + v.x * m->m[2] + m->m[14]) * w;
    return r;
}

// STUB: LOGS 0x10005480 frame layout of the inlined matrix and point transform
float c_NodFaces::LineIntersect(c_POS *pos, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int flag)
{
    c_Matrix m;
    c_Matrix *mp;
    if (flag) {
        if (pos)
            m = pos->GetMatrix();
        else {
            memset(&m, 0, sizeof(m));
            for (int k = 0; k < 4; k++)
                m.m[k * 5] = 1.0f;
        }
        m.m[8] = -m.m[8];
        m.m[9] = -m.m[9];
        m.m[10] = -m.m[10];
        mp = &m;
    } else if (pos)
        mp = pos->UpdateCall();
    else
        mp = 0;

    s_sphere s;
    s.m_pos.x = (m_box[1] + m_box[0]) * 0.5f;
    s.m_pos.y = (m_box[2] + m_box[3]) * 0.5f;
    s.m_pos.z = (m_box[5] + m_box[4]) * 0.5f;
    float dx = m_box[1] - m_box[0];
    float dy = m_box[3] - m_box[2];
    float dz = m_box[5] - m_box[4];
    s.m_r = (float)sqrt(dy * dy + dz * dz + dx * dx) * 0.5f;
    if (pos) {
        c_Vector3 v = s.m_pos;
        s.m_pos = LOG_10005de0(&v, pos->UpdateCall()->m);
        pos->GetScale(0);
        s.m_r *= pos->m_maxScale;
    }

    float best = 3.402823466e+38F;
    c_Vector3 o = *a;
    c_Vector3 d = *b;
    if (CALC_InterLineGlobe(o, d, &s)) {
        for (unsigned int i = 0; i < (unsigned int)m_n; i++) {
            s_CfacePlane f;
            if (mp) {
                f.m_v[0] = V_Transform(m_f[i].m_v[0], mp);
                f.m_v[1] = V_Transform(m_f[i].m_v[1], mp);
                f.m_v[2] = V_Transform(m_f[i].m_v[2], mp);
                f.CalcPlane();
            } else
                f = m_f[i];
            float t;
            if (CALC_InterLineCfaceFront(a, b, (c_cface *)&f, &t, &best)) {
                *c = f.m_n;
                best = t;
            }
        }
    }
    return best;
}

