// logs.dll: grass, the vertices of all visible blades around the camera (0x10054b30).
#include <math.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned short ushort;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static __forceinline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
#define V_LEN2(a) (a.x * a.x + a.y * a.y + a.z * a.z)

class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

struct s_NodeTrs {
    c_Vector3 m_pos, m_rot, m_scale;
};

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

class c_LogNode {
public:
    c_LogNode *m_parent;        // +0x00
    unsigned int m_num;         // +0x04
    unsigned int **m_childFlags; // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
    s_NodeTrs *m_trs;           // +0x5c
    int _60;
    unsigned int m_flags;       // +0x64  2 = fixed, 4 = matrix out of date
    c_Matrix *m_local;          // +0x68

    int M_10008790(); // 0x10008790
    c_Matrix M_100087b0(); // 0x100087b0

    __forceinline c_Matrix *GetMat()
    {
        if (!(m_flags & 2) && M_10008790()) {
            for (unsigned int i = 0; i < m_num; i++)
                *m_childFlags[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_trs) {
                    c_Matrix t;
                    LOG_10006b60(&t, m_trs->m_rot.x, m_trs->m_rot.y, m_trs->m_rot.z, m_trs->m_scale.x, m_trs->m_scale.y,
                                 m_trs->m_scale.z, m_trs->m_pos.x, m_trs->m_pos.y, m_trs->m_pos.z);
                    m_mat = LOG_10005920(m_parent->M_100087b0(), t);
                } else
                    m_mat = LOG_10005920(m_parent->M_100087b0(), *m_local);
            } else {
                if (m_trs)
                    LOG_10006b60(&m_mat, m_trs->m_rot.x, m_trs->m_rot.y, m_trs->m_rot.z, m_trs->m_scale.x, m_trs->m_scale.y,
                                 m_trs->m_scale.z, m_trs->m_pos.x, m_trs->m_pos.y, m_trs->m_pos.z);
                else
                    m_mat = *m_local;
            }
        }
        return &m_mat;
    }
};

static __forceinline c_Vector3 M_Transform(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12]) * w;
    r.y = (v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13]) * w;
    r.z = (v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]) * w;
    return r;
}

struct s_BoundSphere {
    c_Vector3 m_c;              // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_LogNode *m_node;          // +0x1c
    unsigned int m_flags;       // +0x20  4 = world centre out of date

    __forceinline c_Vector3 &GetWorld()
    {
        if ((m_flags & 4) || (m_node->m_flags & 4) || (m_node->m_parent && m_node->m_parent->M_10008790())) {
            m_flags &= ~4;
            m_world = M_Transform(m_c, m_node->GetMat());
        }
        return m_world;
    }
};

struct s_Material {
    int _00[5];
    float m_diffuse;            // +0x14
    float m_ambient;            // +0x18
};

struct s_GrassUV {
    float u, v;
};

class c_LogMesh {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual ushort GetNumGroups(int lod); // +0x14
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual ushort GetFaces(ushort g, ushort **idx); // +0x30, number of triangles
    virtual int GetVertices(ushort g, c_Vector3 **v); // +0x34
    virtual int GetUVs(ushort g, s_GrassUV **uv, ushort *stride); // +0x38
    int _04[2];
    s_BoundSphere *m_bound;     // +0x0c
    int _10[6];
    s_Material *m_mat;          // +0x28
};

struct s_NOD {
    int _00[26];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
};

struct s_GrassVtx {
    float x, y, z;              // +0x00
    unsigned int m_col;         // +0x0c
    s_GrassUV m_uv;             // +0x10
};

struct s_GrassOut {
    int m_max;                  // +0x00
    s_GrassVtx *m_buf;          // +0x04
    int m_start2, m_n2;         // +0x08
    int m_start1, m_n1;         // +0x10
    int m_start0, m_n0;         // +0x18
};

struct s_GrassQuery {
    int m_x, m_y;               // +0x00
    float m_r;                  // +0x08
    unsigned int m_id;          // +0x0c
    s_NOD *m_nod;               // +0x10
    float m_ang;                // +0x14
    float m_dx, m_dy;           // +0x18
    float m_scale;              // +0x20
};

struct s_GrassMap;

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    int _30;
    unsigned int m_34;          // +0x34  material in the top byte
};

struct s_Sphere {
    c_Vector3 m_c;              // +0x00
    float m_r;                  // +0x0c
};

struct s_RenInfo {
    c_Vector3 m_a, m_b, m_c;
};

struct I3D_CameraProp;

#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();

class c_RenDev {
public:
    V10(v0) V10(v1) V10(v2)
    virtual void v30();
    virtual void GetFrustum(I3D_CameraProp *cam, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, float *width,
                            float *height, float *zNear, float *zFar); // +0x7c
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39();
    V10(v4) V10(v5) V10(v6) V10(v7) V10(v8) V10(v9) V10(va) V10(vb) V10(vc) V10(vd) V10(ve) V10(vf) V10(vg) V10(vh) V10(vi)
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void GetInfo(c_LogMesh *o, s_RenInfo *out); // +0x310
};

extern c_RenDev *g_1036f8a0;
extern c_cface *g_1025fd08[10000];
extern I3D_CameraProp g_10ff0a10;

int __stdcall LOG_100544d0(float dist, s_Sphere *out); // 0x100544d0
void COL_OCT_GetFaces_Hi(c_Vector3 *pos, float r, c_cface **out, ulong *n); // 0x10032f90
int LOG_100528a0(s_GrassMap *m, s_GrassQuery *q); // 0x100528a0
float LOG_100d7c90(c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *tri, c_Vector3 *n, c_Vector3 *hit); // 0x100d7c90
int REN_sphere_visible(c_Vector3 *pos, float r); // 0x100e4570
void COM_SHM_InitPos(c_Vector3 *pos); // 0x10084970
float COM_SHM_IsLightActive(unsigned char id); // 0x10085770

class c_Grass {
public:
    int _00[56];
    float m_x0, m_x1;           // +0xe0
    float m_y0, m_y1;           // +0xe8
    float m_z0, m_z1;           // +0xf0
    float m_step;               // +0xf8

    int M_100549f0(c_Vector3 *v, float *box); // 0x100549f0
    void *M_10054ae0(s_NOD *n); // 0x10054ae0
    int M_10054b30(float a, float b, float c, s_GrassOut *o);

    __forceinline void *GetMesh(s_NOD *n)
    {
        if (n->m_type == 1)
            return n->m_data;
        for (unsigned int i = 0; i < n->m_nChild; i++) {
            void *r = M_10054ae0(n->m_child[i]);
            if (r)
                return r;
        }
        return 0;
    }
};

#define CELL_LO(f) ((f) < 0.0f ? (int)((f) / m_step) : (int)((f) / m_step) + 1)
#define CELL_HI(f) ((f) < 0.0f ? (int)((f) / m_step) : (int)((f) / m_step) - 1)

// a: end of the fade in, b: start of the fade out, c: end of the grass; returns the number of vertices.
// The buffer holds three runs (2 = near, 1 = middle, 0 = far), a run that hits the next one moves it.
// The original moves only the first vertex of the run in two of the cases, kept as it is.
// STUB: LOGS 0x10054b30 term order in the inlined matrix transform, prologue scheduling, frame 8 B smaller; same results on real data
int c_Grass::M_10054b30(float a, float b, float c, s_GrassOut *o)
{
    int total = 0;
    s_Sphere sph;
    c_Vector3 cam;
    c_Vector3 pos, dir, hit, d;
    float d2;
    float box[4];
    s_GrassQuery q;
    s_RenInfo info;
    int dst;
    ulong n;

    o->m_max = o->m_max / 3 * 3;
    o->m_start2 = 0;
    o->m_n2 = 0;
    o->m_start1 = o->m_max / 9 * 3;
    o->m_n1 = 0;
    o->m_start0 = o->m_start1 * 2;
    o->m_n0 = 0;

    LOG_100544d0(c, &sph);
    g_1036f8a0->GetFrustum(&g_10ff0a10, &cam, 0, 0, 0, 0, 0, 0);
    n = 10000;
    COL_OCT_GetFaces_Hi(&sph.m_c, sph.m_r, g_1025fd08, &n);
    a *= a;
    b *= b;
    c *= c;
    dir.x = 0;
    dir.y = 0;
    dir.z = -1.0f;
    pos.x = 0;
    pos.y = 0;
    pos.z = m_z1;

    for (ulong i = 0; i < n; i++) {
        unsigned int type = g_1025fd08[i]->m_34 >> 24;
        if (type != 0x30 && type != 0x31)
            continue;
        M_100549f0(g_1025fd08[i]->m_v, box);
        float f;
        f = sph.m_c.x - sph.m_r;
        if (box[0] > f)
            f = box[0];
        int x0 = CELL_LO(f);
        f = sph.m_c.y - sph.m_r;
        if (box[2] > f)
            f = box[2];
        int y0 = CELL_LO(f);
        f = sph.m_c.x + sph.m_r;
        if (box[1] < f)
            f = box[1];
        int x1 = CELL_HI(f);
        f = sph.m_c.y + sph.m_r;
        if (box[3] < f)
            f = box[3];
        int y1 = CELL_HI(f);
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                q.m_x = x;
                q.m_y = y;
                q.m_r = m_step;
                q.m_id = type;
                LOG_100528a0((s_GrassMap *)this, &q);
                if (!q.m_nod)
                    continue;
                pos.x = x * m_step + q.m_dx;
                pos.y = y * m_step + q.m_dy;
                float t = LOG_100d7c90(&pos, &dir, g_1025fd08[i]->m_v, &g_1025fd08[i]->m_n, &hit);
                if (!(t < 3.40282347e+38f) || t < 0.0f)
                    continue;
                d.x = hit.x - cam.x;
                d.y = hit.y - cam.y;
                d.z = hit.z - cam.z;
                if (!(V_LEN2(d) < c))
                    continue;
                c_LogMesh *mesh = (c_LogMesh *)GetMesh(q.m_nod);
                d = V_Add(mesh->m_bound->GetWorld(), hit);
                if (!REN_sphere_visible(&d, mesh->m_bound->m_r * 2))
                    continue;
                d.x = hit.x - cam.x;
                d.y = hit.y - cam.y;
                d.z = hit.z - cam.z;
                d2 = V_LEN2(d);
                if (!(d2 < c))
                    continue;
                int run;
                if (d2 < a) {
                    d2 = d2 / a * 255.0f;
                    run = 0;
                } else if (d2 > b) {
                    run = 2;
                    d2 = 255.0f - (d2 - b) / (c - b) * 255.0f;
                } else {
                    d2 = 255.0f;
                    run = 1;
                }
                COM_SHM_InitPos(&hit);
                float light = COM_SHM_IsLightActive(255);
                g_1036f8a0->GetInfo(mesh, &info);
                float cr, cg, cb;
                if (mesh->m_mat) {
                    cr = (info.m_c.x * mesh->m_mat->m_diffuse * light + info.m_a.x * mesh->m_mat->m_ambient) * 255.0f;
                    cg = (info.m_c.y * mesh->m_mat->m_diffuse * light + info.m_a.y * mesh->m_mat->m_ambient) * 255.0f;
                    cb = (info.m_c.z * mesh->m_mat->m_diffuse * light + info.m_a.z * mesh->m_mat->m_ambient) * 255.0f;
                } else {
                    cr = (info.m_c.x * light + info.m_a.x) * 255.0f;
                    cg = (info.m_c.y * light + info.m_a.y) * 255.0f;
                    cb = (info.m_c.z * light + info.m_a.z) * 255.0f;
                }
                if (cr > 255.0f)
                    cr = 255.0f;
                if (cg > 255.0f)
                    cg = 255.0f;
                if (cb > 255.0f)
                    cb = 255.0f;
                unsigned int col = ((((((int)d2 << 8) | (int)cr) << 8) | (int)cg) << 8) | (int)cb;
                float co = (float)cos(q.m_ang);
                float si = (float)sin(q.m_ang);
                ushort groups = mesh->GetNumGroups(0);
                for (ushort g = 0; g < groups; g++) {
                    ushort *idx;
                    c_Vector3 *vtx;
                    s_GrassUV *uv;
                    ushort stride;
                    ushort faces = mesh->GetFaces(g, &idx);
                    mesh->GetVertices(g, &vtx);
                    mesh->GetUVs(g, &uv, &stride);
                    for (ushort k = 0; k < faces * 3; k += 3) {
                        if (total + 3 > o->m_max)
                            return total;
                        switch (run) {
                        case 0:
                            if (o->m_n2 + o->m_start2 == o->m_start1) {
                                if (o->m_start1 + o->m_n1 == o->m_start0) {
                                    o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                    o->m_start0++;
                                    o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                    o->m_start0++;
                                    o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                    o->m_start0++;
                                }
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0++;
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0++;
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0++;
                            }
                            dst = o->m_n2 + o->m_start2;
                            o->m_n2 += 3;
                            break;
                        case 1:
                            dst = o->m_n1 + o->m_start1;
                            if (dst >= o->m_start0) {
                                if (o->m_n2 + o->m_start2 < o->m_start1) {
                                    dst = o->m_start1 - 3;
                                    o->m_start1 = dst;
                                    o->m_n1 += 3;
                                    break;
                                }
                                o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                o->m_start0++;
                                o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                o->m_start0++;
                                o->m_buf[o->m_start0 + o->m_n0] = o->m_buf[o->m_start0];
                                o->m_start0++;
                                dst = o->m_n1 + o->m_start1;
                            }
                            o->m_n1 += 3;
                            break;
                        case 2:
                            dst = o->m_n0 + o->m_start0;
                            if (dst >= o->m_max) {
                                if (o->m_n1 + o->m_start1 < o->m_start0) {
                                    dst = o->m_start0 - 3;
                                    o->m_start0 = dst;
                                    o->m_n0 += 3;
                                    break;
                                }
                                o->m_start0--;
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0--;
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0--;
                                o->m_buf[o->m_start1 + o->m_n1] = o->m_buf[o->m_start1];
                                o->m_start0 -= 3;
                                dst = o->m_start0;
                            }
                            o->m_n0 += 3;
                            break;
                        }
                        for (int j = 0; j < 3; j++) {
                            o->m_buf[dst + j].x = (vtx[idx[k + j]].x * co + vtx[idx[k + j]].y * si) * q.m_scale + hit.x;
                            o->m_buf[dst + j].y = (vtx[idx[k + j]].y * co - vtx[idx[k + j]].x * si) * q.m_scale + hit.y;
                            o->m_buf[dst + j].z = vtx[idx[k + j]].z * q.m_scale + hit.z;
                            o->m_buf[dst + j].m_col = col;
                            o->m_buf[dst + j].m_uv.u = uv[idx[k + j] * stride].u;
                            o->m_buf[dst + j].m_uv.v = uv[idx[k + j] * stride].v;
                        }
                        total += 3;
                    }
                }
            }
        }
    }
    return total;
}
