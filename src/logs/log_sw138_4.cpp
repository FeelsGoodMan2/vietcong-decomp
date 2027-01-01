// logs.dll: c_COM_BURN_data::Init, burning points on the faces of a mesh.
#define EULER LOG_10006b60
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return x * x + y * y + z * z; }
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

extern HANDLE g_110cb9f0;

#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0
void LOG_10025e60(unsigned int obj, unsigned int part, unsigned int point); // 0x10025e60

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
                    EULER(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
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

class c_PHS_do {                // physical object of a node
public:
    int _00[3];
    unsigned int *m_net;        // +0x0c  network object, first field is its id
    int m_flags;                // +0x10
};

class c_COM_BURN_obj;

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08[33];
    c_PHS_do *m_ent;            // +0x8c
    c_COM_BURN_obj *m_burn;     // +0x90
};

class c_BurnSph {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_node;              // +0x1c
    unsigned long m_flags;      // +0x20

    c_Vector3 GetWorld(); // 0x10027060
};

struct s_BurnMat {
    int _00[909];
    int m_burns;                // +0xe34
    int m_type;                 // +0xe38
    float m_r;                  // +0xe3c  size of one flame
    float m_heat;               // +0xe40  heat that ignites a neighbour
    float m_time;               // +0xe44  burning time
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    s_BurnMat *m_mat;           // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    c_Vector3 m_org;            // +0x00  centre of the first cell
    float m_r;                  // +0x0c
    unsigned int m_nx, m_ny, m_nz; // +0x10
    unsigned char *m_grid;      // +0x1c  point of each cell, 0xff = none
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

struct s_BurnTri {
    c_Vector3 m_v[3];
};

class c_BurnFx {                // c_COM_BURN_data
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08

    int Init(s_BurnTri *tri, s_BurnMat **mat, unsigned int n, float x); // 0x10024180
    void Render(c_POS *pos, c_COM_BURN_obj *o); // 0x10024d30
};

struct s_BurnState {
    float m_time;               // +0x00  > 0 burning, < 0 burnt out
    float m_rnd;                // +0x04  time to the next flame, or heat taken up
    float m_08;                 // +0x08
};

struct s_BurnPos {              // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_life;               // +0x0c
    int _10;
    int m_type;                 // +0x14
};

struct s_COM_wp_blocker;

struct s_BurnBlock {            // 0x18 bytes
    s_sphere m_s;               // +0x00
    int m_n;                    // +0x10  burning points inside
    s_COM_wp_blocker *m_wp;     // +0x14
};

class c_COM_BURN_obj {
public:
    unsigned long m_flags;      // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    float m_timer;              // +0x10
    unsigned int m_nQ;          // +0x14
    void *m_q;                  // +0x18
    c_BurnSph *m_sph;           // +0x1c
    unsigned int m_nBlock;      // +0x20
    s_BurnBlock *m_block;       // +0x24

    void GetBurnPos(s_sphere *s, s_BurnPos *out, ulong *n, ulong max); // 0x10022230
    void Ignite(s_BurnPoint *p); // 0x10022740
    void PutOut(s_BurnPoint *p); // 0x100228e0
    void SetFromOther(c_COM_BURN_obj *o); // 0x10022a80
    void TryToIgnite(s_sphere *s, float *t, int flag); // 0x10022e50
    void M_100238b0(c_COM_BURN_obj *o, float t); // 0x100238b0
};

inline float Rnd1()
{
    return rand() * (2.0f / 32767.0f) - 1.0f;
}

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[6];
};

struct s_BurnBox {
    float m[3][2];              // +0x00  lower and upper end of each axis
};

void CALC_NearestPointCface(c_cface *f, c_Vector3 *p, c_Vector3 *out, float *dist); // 0x1002b010
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

inline void SetV(c_cface *f, const c_Vector3 &a, const c_Vector3 &b, const c_Vector3 &c)
{
    f->m_v[0] = a;
    f->m_v[1] = b;
    f->m_v[2] = c;
}

inline float Len3(float x, float y, float z)
{ return (float)sqrt(x * x + y * y + z * z); }

inline void Normalize(c_Vector3 &v)
{
    float l = Len3(v.x, v.y, v.z);
    if (l > 0.0f) {
        float k = 1.0f / l;
        v.x = k * v.x;
        v.y = k * v.y;
        v.z = k * v.z;
    }
}

// STUB: LOGS 0x10024180 loop pointers of the face groups, fld order of the normal length
int c_BurnFx::Init(s_BurnTri *tri, s_BurnMat **mat, unsigned int n, float x)
{
    s_BurnMat *list[16];
    unsigned int cnt[16];
    s_BurnBox gbox[16];
    s_BurnBox box[16];
    s_BurnMat *group[16][16];
    unsigned int nMat = 0;
    unsigned int nGroup;
    unsigned int i, j, g;

    memset(this, 0, sizeof(c_BurnFx));
    m_refs = 1;
    for (i = 0; i < n; i++) {
        s_BurnMat *m = mat[i];
        if (m->m_burns) {
            for (j = 0; j < nMat; j++)
                if (list[j] == m)
                    break;
            if (j == nMat) {
                list[nMat] = m;
                nMat++;
                if (nMat == 16) {
                    i = n;
                    COM_message("c_COM_BURN_data::Init error 001");
                }
            }
        }
    }
    if (!nMat)
        return 0;

    // bounding box of the faces of each material
    for (j = 0; j < nMat; j++) {
        s_BurnMat *m = list[j];
        box[j].m[0][0] = box[j].m[1][0] = box[j].m[2][0] = 3.402823466e+38F;
        box[j].m[0][1] = box[j].m[1][1] = box[j].m[2][1] = -3.402823466e+38F;
        for (i = 0; i < n; i++) {
            if (mat[i] == m) {
                for (int k = 0; k < 3; k++) {
                    if (tri[i].m_v[k].x < box[j].m[0][0])
                        box[j].m[0][0] = tri[i].m_v[k].x;
                    if (tri[i].m_v[k].y < box[j].m[1][0])
                        box[j].m[1][0] = tri[i].m_v[k].y;
                    if (tri[i].m_v[k].z < box[j].m[2][0])
                        box[j].m[2][0] = tri[i].m_v[k].z;
                    if (tri[i].m_v[k].x > box[j].m[0][1])
                        box[j].m[0][1] = tri[i].m_v[k].x;
                    if (tri[i].m_v[k].y > box[j].m[1][1])
                        box[j].m[1][1] = tri[i].m_v[k].y;
                    if (tri[i].m_v[k].z > box[j].m[2][1])
                        box[j].m[2][1] = tri[i].m_v[k].z;
                }
            }
        }
    }

    // materials with about the same flame size share a grid
    nGroup = 0;
    for (j = 0; j < nMat; j++) {
        s_BurnMat *m = list[j];
        for (g = 0; g < nGroup; g++)
            if ((float)fabs(group[g][0]->m_r - m->m_r) / m->m_r < 0.3f)
                break;
        if (g == nGroup) {
            group[nGroup][0] = m;
            cnt[nGroup] = 1;
            gbox[nGroup] = box[j];
            nGroup++;
        } else {
            group[g][cnt[g]++] = m;
            if (gbox[g].m[0][0] > box[j].m[0][0])
                gbox[g].m[0][0] = box[j].m[0][0];
            if (gbox[g].m[1][0] > box[j].m[1][0])
                gbox[g].m[1][0] = box[j].m[1][0];
            if (gbox[g].m[2][0] > box[j].m[2][0])
                gbox[g].m[2][0] = box[j].m[2][0];
            if (gbox[g].m[0][1] < box[j].m[0][1])
                gbox[g].m[0][1] = box[j].m[0][1];
            if (gbox[g].m[1][1] < box[j].m[1][1])
                gbox[g].m[1][1] = box[j].m[1][1];
            if (gbox[g].m[2][1] < box[j].m[2][1])
                gbox[g].m[2][1] = box[j].m[2][1];
        }
    }

    // group of each face
    int *idx = (int *)NEW(n * sizeof(int));
    for (unsigned int e = 0; e < n; e++) {
        s_BurnMat *m = mat[e];
        if (m->m_burns) {
            for (g = 0; g < nGroup; g++)
                for (unsigned int k = 0; k < cnt[g]; k++)
                    if (group[g][k] == m) {
                        idx[e] = g;
                        goto next;
                    }
            COM_message("c_COM_BURN_data::Init error 3");
        } else
            idx[e] = -1;
next:;
    }

    c_cface *face = (c_cface *)NEW(n * sizeof(c_cface));
    memset(face, 0, n * sizeof(c_cface));
    for (i = 0; i < n; i++) {
        SetV(&face[i], tri[i].m_v[0], tri[i].m_v[1], tri[i].m_v[2]);
        float ax = face[i].m_v[1].x - face[i].m_v[0].x, ay = face[i].m_v[1].y - face[i].m_v[0].y, az = face[i].m_v[1].z - face[i].m_v[0].z;
        float bx = face[i].m_v[0].x - face[i].m_v[2].x, by = face[i].m_v[0].y - face[i].m_v[2].y, bz = face[i].m_v[0].z - face[i].m_v[2].z;
        face[i].m_n.x = ay * bz - az * by;
        face[i].m_n.y = az * bx - ax * bz;
        face[i].m_n.z = ax * by - ay * bx;
        Normalize(face[i].m_n);
        face[i].m_d = face[i].m_n.y * face[i].m_v[0].y + face[i].m_n.z * face[i].m_v[0].z + face[i].m_n.x * face[i].m_v[0].x;
    }

    m_n = 0;
    m_part = (s_BurnPart *)NEW(nGroup * sizeof(s_BurnPart));
    for (g = 0; g < nGroup; g++) {
        s_BurnBox *b = &gbox[g];
        float r = group[g][0]->m_r;
        unsigned int nx = (unsigned int)((b->m[0][1] - b->m[0][0]) / r) + 1;
        unsigned int ny = (unsigned int)((b->m[1][1] - b->m[1][0]) / r) + 1;
        unsigned int nz = (unsigned int)((b->m[2][1] - b->m[2][0]) / r) + 1;
        unsigned int total = nz * ny * nx;
        unsigned char *grid = (unsigned char *)NEW(total);
        c_Vector3 org;
        org.x = b->m[0][0];
        org.y = b->m[1][0];
        org.z = b->m[2][0];
        float h = r * 0.5f;
        org.x += h;
        org.y += h;
        org.z += h;
        unsigned int k = 0;
        s_BurnPoint *pts = (s_BurnPoint *)NEW((total < 0xff ? total : 0xff) * sizeof(s_BurnPoint));
        for (unsigned int ix = 0; ix < nx; ix++) {
            for (unsigned int iy = 0; iy < ny; iy++) {
                for (unsigned int iz = 0; iz < nz; iz++) {
                    c_Vector3 p = org;
                    p.x += ix * r;
                    p.y += iy * r;
                    p.z += iz * r;
                    float best = 3.402823466e+38F;
                    c_Vector3 bp;
                    unsigned int bi;
                    for (i = 0; i < n; i++) {
                        if (idx[i] == (int)g) {
                            c_Vector3 q;
                            float d;
                            CALC_NearestPointCface(&face[i], &p, &q, &d);
                            if (d < best) {
                                best = d;
                                bp = q;
                                bi = i;
                            }
                        }
                    }
                    if (best <= h) {
                        pts[k].m_pos = bp;
                        pts[k].m_mat = mat[bi];
                        grid[ix + iy * nx + iz * nx * ny] = (unsigned char)k;
                        k++;
                        if (k == 0xff) {
                            LG(2, "c_COM_BURN_data::Init() limit of 255 reached");
                            goto full;
                        }
                    } else
                        grid[ix + iy * nx + iz * nx * ny] = 0xff;
                }
            }
        }
        if (k) {
full:
            m_part[m_n].m_n = k;
            m_part[m_n].m_p = (s_BurnPoint *)NEW(k * sizeof(s_BurnPoint));
            memcpy(m_part[m_n].m_p, pts, k * sizeof(s_BurnPoint));
            m_part[m_n].m_grid = grid;
            m_part[m_n].m_r = r;
            m_part[m_n].m_org = org;
            m_part[m_n].m_nx = nx;
            m_part[m_n].m_ny = ny;
            m_part[m_n].m_nz = nz;
            m_n++;
        } else if (grid)
            HeapFree(g_110cb9f0, 0, grid);
        if (pts)
            HeapFree(g_110cb9f0, 0, pts);
    }
    if (idx)
        HeapFree(g_110cb9f0, 0, idx);
    if (face)
        HeapFree(g_110cb9f0, 0, face);
    if (m_n)
        return 1;
    if (m_part) {
        HeapFree(g_110cb9f0, 0, m_part);
        m_part = 0;
    }
    return 0;
}
