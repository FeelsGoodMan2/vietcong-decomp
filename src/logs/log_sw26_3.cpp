// logs.dll: collision objects, sphere objects, line queries, z-map queries.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    void operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

class c_Vector2 {
public:
    float x, y;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct s_bound {
    float m_minX, m_maxX;       // +0x00
    float m_minY, m_maxY;       // +0x08
    float m_minZ, m_maxZ;       // +0x10
};

struct s_MatGroup {             // 0x2c bytes, one per missile group
    int m_on;                   // +0x00
    int _04[10];
};

struct s_COM_ColMat_CharEvent {
    int m_0[3];
};

struct s_COM_ColMat_MissileGroup {
    int m_0[11];
};

class c_COM_ColMat {
public:
    s_MatGroup m_group[12];     // +0x00
    unsigned char m_flags;      // +0x210
    char _211[0x17];
    float m_vis;                // +0x228
    int _22c[2];
    s_COM_ColMat_CharEvent m_event[8][32]; // +0x234
    int _e34[8];
    int m_water;                // +0xe54
    int _e58[26];
    s_COM_ColMat_CharEvent *m_extra; // +0xec0
};

class s_COM_GROW_type {
public:
    ulong m_id;                 // +0x00
    ulong m_flags;              // +0x04
    float m_density;            // +0x08
    float m_visibility;         // +0x0c
    float m_ai0;                // +0x10
    float m_ai1;                // +0x14
    void Load(ulong id, char *dir); // 0x1003fdd0
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_plane;            // +0x24
    ulong m_mat;                // +0x34
    c_COM_ColMat *m_col;        // +0x38
    s_COM_GROW_type *m_grow;    // +0x3c
    short m_bb[6];              // +0x40
};

struct s_OctNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    unsigned int m_nChild;      // +0x10
    s_OctNode **m_child;        // +0x14
    unsigned int m_nFace;       // +0x18
    c_cface **m_face;           // +0x1c
};

struct s_ZCell {
    float m_min;                // +0x00
    float m_max;                // +0x04
    unsigned char *m_data;      // +0x08
};

struct s_Zmap {
    float m_x0, m_x1, m_y0, m_y1; // +0x00
    float m_10, m_14;           // +0x10
    float m_cell;               // +0x18
    float m_step;               // +0x1c
    int m_w;                    // +0x20
    int m_h;                    // +0x24
    int m_n;                    // +0x28
    s_ZCell **m_cells;          // +0x2c
};

class c_COM_FaceOctTree {
public:
    s_OctNode *m_root;          // +0x00
    c_cface *m_face;            // +0x04
    unsigned int m_n;           // +0x08
    unsigned int m_max;         // +0x0c
    s_OctNode *m_10;            // +0x10
    int m_14;                   // +0x14
    s_OctNode **m_18;           // +0x18
    unsigned int m_1c;          // +0x1c
    c_cface **m_20;             // +0x20
    unsigned int m_24;          // +0x24
    c_Vector3 m_cell;           // +0x28
    c_Vector3 m_min;            // +0x34
    c_Vector3 m_maxv;           // +0x40
    void *m_4c;                 // +0x4c
    int m_50;                   // +0x50
    int m_hasZ;                 // +0x54
    s_Zmap m_z;                 // +0x58

    void Clear(); // 0x1003bf30
    int Load(char *name, int build, int low, c_COM_FaceOctTree *other, char *zname, int flag); // 0x1003bf40
    void AddFace(c_cface *f); // 0x1003be90
    int Read(char *name, int a, int flag); // 0x1003bfe0
    void Write(char *name, int flag); // 0x1003c470
    s_Zmap *GetZ(); // 0x1003c760
    void GetSphere(c_Vector3 *pos, float r, c_cface **out, ulong *n); // 0x1003c770
    void Release(); // 0x1003cab0
    void Build(); // 0x1003cb50
    void BuildZ(char *name, c_COM_FaceOctTree *other); // 0x1003cfa0
    void QuantizeBounds(); // 0x1003d0e0
    void PackFaces(s_OctNode *n); // 0x1003d6e0
    void FreeNode(s_OctNode *n); // 0x1003d730
    void CheckSum(float *x, float *y, float *z, ulong *n); // 0x1003d7c0
    void CheckSumPhys(float *x, float *y, float *z, ulong *n); // 0x1003d8e0
    void CountNodes(s_OctNode *n, ulong *cnt); // 0x1003da30
    void WriteNode(s_OctNode *n, FILE *f); // 0x1003da70
    void SphereNode(s_OctNode *n); // 0x1003db30
    int ReadZ(s_Zmap *z, void *f); // 0x1003dc10
    void WriteZ(s_Zmap *z, FILE *f); // 0x1003dd90
    void MakeZ(s_Zmap *z, s_bound *b, float cell, int n, char *name, c_COM_FaceOctTree *other); // 0x1003de90
    void FreeZ(s_Zmap *z); // 0x1003e2d0
    int MoveSphere(s_sphere *s, c_Vector3 *dir, float *out); // 0x1003e370
    void GetLine(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r); // 0x1003e560
    void LineNodeVis(s_OctNode *n); // 0x1003e780
    void LineNodeVisR(s_OctNode *n); // 0x1003e820
    void LineNodeGroup(s_OctNode *n); // 0x1003e8c0
    void LineNodeGroupR(s_OctNode *n); // 0x1003e990
    void LineNodeR(s_OctNode *n); // 0x1003ea50
    void FillGrow(s_OctNode *n); // 0x1003eae0
    void GetTypes(bool *types, ulong n); // 0x1003eb40
    int GetTypeFaces(ulong type, c_cface **out, ulong *n); // 0x1003eb80
    void FillColMats(s_OctNode *n); // 0x1003ec30
    void GetBound(s_bound *b); // 0x1003ec90
    int CalcBound(s_bound *b); // 0x1003ecc0
    c_cface *GetFace(ulong i); // 0x1003eda0
    int GetIndex(c_cface *f, ulong *out); // 0x1003edd0
};

extern HANDLE g_110cb9f0;
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10269948;
extern c_COM_FaceOctTree g_10275350;
extern c_COM_FaceOctTree g_102699d0;
extern c_COM_FaceOctTree *g_10338c8c;
extern c_cface *g_1025fd08[10000];
extern c_COM_ColMat *g_10368de4[26][27];

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_message(char *fmt, ...); // 0x101383a0
void COM_INFW_SetText(char *fmt, ...); // 0x10138850
int CALC_InterLineCface(c_Vector3 *a, c_Vector3 *b, c_cface *f, float *t, float *u); // 0x10029e10
int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k); // 0x10028d30
c_COM_ColMat *COM_COLMAT_GetFromName(ulong name, int any); // 0x10034810

class c_Matrix;
class c_PHS_do;

struct s_NOD {
    int _00[35];
    c_PHS_do *m_ent;            // +0x8c
};

class c_PHS_do {
public:
    int _00[4];
    unsigned char m_flags;      // +0x10
};

struct s_COL_obj_init_info {
    ulong m_flags;              // +0x00
    unsigned int m_n;           // +0x04
    s_sphere *m_sph;            // +0x08
};

struct s_COL_obj {
    ulong m_flags;              // +0x00
    unsigned int m_n;           // +0x04
    s_sphere *m_sph;            // +0x08
    c_Vector3 m_pos;            // +0x0c
    c_Vector3 m_dir;            // +0x18
};

struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_bound;           // +0x24
    unsigned int m_n;           // +0x34
    s_sphere *m_sph;            // +0x38
};

struct s_MatKey {
    ulong m_key;
};

struct I3D_Material {
    int _00[26];
    ulong m_name;               // +0x68
    int _6c;
    char m_70;                  // +0x70
    char m_71;                  // +0x71
};

struct s_MeshPart {
    I3D_Material *m_mtl;        // +0x00
    int _04[2];
    int m_stride;               // +0x0c
    unsigned int m_nTri;        // +0x10
    char *m_vert;               // +0x14
    int *m_idx;                 // +0x18
};

struct s_Tri { int a, b, c; };
struct s_Mesh {
    unsigned int m_n;           // +0x00
    int _04[2];
    s_MeshPart *m_part;         // +0x0c
};

class c_FaceSoup {
public:
    int m_ref;                  // +0x00
    unsigned int m_n;           // +0x04
    ulong *m_mat;               // +0x08
    c_Vector3 *m_v;             // +0x0c

    void Init(s_Mesh *m); // 0x100348a0
    void Release(); // 0x10034a30
};

struct s_VtxCol {
    float x, y, z;              // +0x00
    ulong m_col;                // +0x0c
};

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g) V4(h) V4(i) V4(j) V4(k) V4(l)
    V4(m)                           // +0xc0
};

class c_RenDevDraw {
public:
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g) V4(h) V4(i) V4(j) V4(k) V4(l)
    virtual void m0(); virtual void m1();
    virtual void DrawPrimitive(void *v, int n, int fmt, int type, int a, int b, int c, int d); // +0xc8
    virtual void m3();
    V4(n) V4(o) V4(p) V4(q) V4(r) V4(s)
    virtual void SetWorldMatrix(void *m); // +0x130
};

extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_RenDevDraw **)&g_1036f8a0)
extern ulong g_10338c88;
extern s_COM_COL_sphdo *g_103320b4[256];

int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00
int LOG_10034e20(c_Vector3 *pos, c_Vector3 *dir, float *t, c_PHS_do *skip); // 0x10034e20
int LOG_10034f00(c_Vector3 *pos, c_Vector3 *dir, float *t, c_PHS_do *skip); // 0x10034f00
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, c_PHS_do *skip, int low); // 0x10034fd0
float COL_ColMat_GetEnvVisibility(c_Vector3 *a, c_Vector3 *b, float v); // 0x10040080
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong flags); // 0x100a3770
int PHS_ObjectSphereCollision(c_PHS_do *o, s_sphere *s); // 0x100a3ff0
int PHS_IsAnyFaceInSphere(s_sphere *s); // 0x100a49d0
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, ulong col, int flag); // 0x100e99a0
ulong LOG_100a48b0(c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n); // 0x100a48b0
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, c_cface *f, s_plane *pl, int a, int b); // 0x100d8260
int LOG_10033780(s_Zmap *z, float x, float y, float *out); // 0x10033780

static inline void I_GetFaces(c_Vector3 *pos, float r, c_cface **out, ulong *n)
{
    ulong max = *n;
    g_10269e58.GetSphere(pos, r, out, n);
    ulong k = *n;
    *n = max - k;
    g_10275350.GetSphere(pos, r, out + k, n);
    *n += k;
}

static inline void I_LineLow(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r)
{
    ulong max = *n;
    g_10269e58.GetLine(pos, dir, out, n, flags, group, r);
    ulong k = *n;
    *n = max - k;
    g_10275350.GetLine(pos, dir, out + k, n, flags, group, r);
    *n += k;
}

static inline void I_LineHi(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r)
{
    ulong max = *n;
    g_10269e58.GetLine(pos, dir, out, n, flags, group, r);
    ulong k = *n;
    *n = max - k;
    g_102699d0.GetLine(pos, dir, out + k, n, flags, group, r);
    *n += k;
}

static inline int I_SphHit(const s_sphere &a, const c_Vector3 b, float br)
{
    float x = a.m_pos.x - b.x;
    float y = a.m_pos.y - b.y;
    float z = a.m_pos.z - b.z;
    float r = a.m_r + br;
    return x * x + y * y + z * z < r * r;
}

static inline float I_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

static inline int I_MoveSphere(s_sphere *s, c_Vector3 *dir, float *out)
{
    ulong n = 10000;
    float t;
    int k;
    c_Vector3 v;
    I_LineLow(&s->m_pos, dir, g_1025fd08, &n, 0, 0, s->m_r);
    *out = 1.0f;
    for (ulong i = 0; i < n; i++)
        if (CALC_InterSphereMovCface(&s->m_pos, dir, s->m_r, g_1025fd08[i], &t, &v, &k) && t < *out)
            *out = t;
    if (*out < 1.0f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10033560
int COM_MAI_Zscene_MoveSphere(s_sphere *s, c_Vector3 *dir, float *out)
{
    static c_cface face[1000];
    int hit = 0;
    c_Vector3 mn, mx;
    float best;
    *out = 1.0f;
    mn.x = s->m_pos.x - s->m_r;
    mn.y = s->m_pos.y - s->m_r;
    mn.z = s->m_pos.z - s->m_r + dir->z;
    mx.x = s->m_pos.x + s->m_r;
    mx.y = s->m_pos.y + s->m_r;
    mx.z = s->m_pos.z + s->m_r;
    ulong cnt = LOG_100a48b0(&mn, &mx, face, 1000);
    for (ulong i = 0; i < cnt; i++) {
        float d = LOG_100d8260(&s->m_pos, s->m_r, dir, &face[i], &face[i].m_plane, 0, 0);
        if (d < *out) {
            *out = d;
            hit = 1;
        }
    }
    if (I_MoveSphere(s, dir, &best)) {
        hit = 1;
        if (best < *out)
            *out = best;
    }
    return hit;
}

// FUNCTION: LOGS 0x10033990
int LOG_10033990(s_Zmap *z, int cx, int cy, int x, int y, float *out)
{
    while (x >= z->m_n) {
        x -= z->m_n;
        cx++;
    }
    while (y >= z->m_n) {
        y -= z->m_n;
        cy++;
    }
    if (cx < 0 || cx >= z->m_w || cy < 0 || cy >= z->m_h || x < 0 || x >= z->m_n || y < 0 || y >= z->m_n)
        return 0;
    s_ZCell *c = z->m_cells[z->m_w * cy + cx];
    if (!c)
        return 0;
    float v = c->m_data[z->m_n * y + x] * (1.0f / 255.0f);
    *out = v * (c->m_max - c->m_min) + c->m_min;
    return 1;
}

// FUNCTION: LOGS 0x10034610
void LOG_10034610(s_Zmap *z, float x, float y)
{
    if (!z)
        return;
    g_1036f8a0->SetWorldMatrix(0);
    s_VtxCol *buf = (s_VtxCol *)malloc(z->m_n * z->m_n * sizeof(s_VtxCol));
    for (int cy = 0; cy < z->m_h; cy++)
        for (int cx = 0; cx < z->m_w; cx++) {
            s_ZCell *c = z->m_cells[z->m_w * cy + cx];
            if (!c)
                continue;
            for (int iy = 0; iy < z->m_n; iy++)
                for (int ix = 0; ix < z->m_n; ix++) {
                    buf[z->m_n * iy + ix].x = cx * z->m_cell + ix * z->m_step + z->m_x0;
                    buf[z->m_n * iy + ix].y = cy * z->m_cell + iy * z->m_step + z->m_y0;
                    float v = c->m_data[z->m_n * iy + ix] * (1.0f / 255.0f);
                    buf[z->m_n * iy + ix].z = v * (c->m_max - c->m_min) + c->m_min + 0.01f;
                    buf[z->m_n * iy + ix].m_col = 0xffff0000;
                }
            g_1036f8a0->DrawPrimitive(buf, z->m_n * z->m_n, 0x42, 1, 0, 0, 0, 1);
        }
    s_sphere s;
    s.m_pos.x = x;
    s.m_pos.y = y;
    s.m_r = 0.01f;
    if (LOG_10033780(z, x, y, &s.m_pos.z) == 1) {
        s.m_pos.z += 0.01f;
        COM_RenderSphere(&s, 0xc, 0, 0xffffffff, 0);
    }
    free(buf);
}

// FUNCTION: LOGS 0x10034810
c_COM_ColMat *COM_COLMAT_GetFromName(ulong name, int any)
{
    ulong a = name & 0xff;
    if (a >= 'a' && a <= 'z')
        a -= 0x20;
    a -= 'A';
    if (a >= 26)
        a = 0;
    ulong b = (name >> 8) & 0xff;
    if (b >= 'a' && b <= 'z')
        a -= 0x20;
    b -= 'A';
    if (b >= 26)
        b = 0;
    else
        b++;
    if (!any && !g_10368de4[a][b]) {
        b = 0;
        if (!g_10368de4[a][b])
            a = 0;
    }
    return g_10368de4[a][b];
}

static inline c_Vector3 *I_Vert(s_MeshPart *p, char *base, int stride, unsigned int i)
{
    return (c_Vector3 *)(base + stride * p->m_idx[i]);
}

// FUNCTION: LOGS 0x100348a0
void c_FaceSoup::Init(s_Mesh *m)
{
    m_ref = 1;
    m_n = 0;
    unsigned int i;
    for (i = 0; i < m->m_n; i++)
        m_n += m->m_part[i].m_nTri;
    m_v = (c_Vector3 *)NEW(m_n * 36);
    c_Vector3 *v = m_v;
    m_mat = (ulong *)NEW(m_n * 4);
    s_MeshPart *p = m->m_part;
    unsigned int k = 0;
    for (i = 0; i < m->m_n; p++, i++) {
        char *base = p->m_vert;
        int stride = p->m_stride;
        ulong key;
        if (p->m_mtl) {
            key = p->m_mtl->m_name;
            ((char *)&key)[2] = p->m_mtl->m_70;
            ((char *)&key)[3] = p->m_mtl->m_71;
        } else {
            key = 0;
        }
        unsigned int q = 1;
        for (unsigned int j = 0; j < p->m_nTri; q += 3, j++) {
            *v++ = *(c_Vector3 *)(base + stride * p->m_idx[q - 1]);
            *v++ = *(c_Vector3 *)(base + stride * p->m_idx[q + 1]);
            *v++ = *(c_Vector3 *)(base + stride * p->m_idx[q]);
            m_mat[k++] = key;
        }
    }
}

static inline void I_Del(c_FaceSoup *p)
{
    if (p)
        operator delete(p);
}

// FUNCTION: LOGS 0x10034a30
void c_FaceSoup::Release()
{
    if (--m_ref == 0) {
        FREE(m_v);
        FREE(m_mat);
        I_Del(this);
    }
}

// FUNCTION: LOGS 0x10034d10
c_FaceSoup *LOG_10034d10(s_Mesh *m)
{
    c_FaceSoup *p = new c_FaceSoup;
    p->Init(m);
    return p;
}

// STUB: LOGS 0x100351b0 inner loop exit jump inverted
void COM_COL_SphDO_Get(s_sphere *s, s_COM_COL_sphdo *skip, s_COM_COL_sphdo **out, ulong *n)
{
    ulong cnt = 0;
    s_COM_COL_sphdo **p = g_103320b4;
    for (ulong i = 0; i < g_10338c88; p++, i++) {
        s_COM_COL_sphdo *d = *p;
        if (d == skip)
            continue;
        if (!I_SphHit(d->m_bound, s->m_pos, s->m_r))
            continue;
        for (ulong j = 0; j < d->m_n; j++)
            if (I_SphHit(d->m_sph[j], s->m_pos, s->m_r)) {
                out[cnt] = d;
                cnt++;
                if (cnt == *n) {
                    COM_message("COM_COL_SphDO_Get(): limit reached");
                    return;
                }
                break;
            }
    }
    *n = cnt;
}

// FUNCTION: LOGS 0x10035310
void COL_OBJ_Init(s_COL_obj *o, s_COL_obj_init_info *i)
{
    o->m_n = i->m_n;
    o->m_sph = i->m_sph;
    o->m_flags = i->m_flags;
}

// FUNCTION: LOGS 0x10035330
s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i)
{
    s_COL_obj *o = (s_COL_obj *)NEW(sizeof(s_COL_obj));
    o->m_n = i->m_n;
    o->m_sph = i->m_sph;
    o->m_flags = i->m_flags;
    return o;
}

// FUNCTION: LOGS 0x10035360
void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s)
{
    o->m_sph = s;
}

// FUNCTION: LOGS 0x10035370
void COL_OBJ_Release(s_COL_obj *o)
{
    if (o) {
        if (o->m_flags & 1)
            FREE(o->m_sph);
        HeapFree(g_110cb9f0, 0, o);
    }
}

// FUNCTION: LOGS 0x100353b0
void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p)
{
    o->m_pos = *p;
}

// FUNCTION: LOGS 0x100353d0
c_Vector3 COL_OBJ_GetPos(s_COL_obj *o)
{
    return o->m_pos;
}

// FUNCTION: LOGS 0x10035400
void COL_OBJ_SetDir(s_COL_obj *o, c_Vector3 *p)
{
    o->m_dir = *p;
}

// FUNCTION: LOGS 0x10035420
c_Vector3 COL_OBJ_GetDir(s_COL_obj *o)
{
    return o->m_dir;
}

// FUNCTION: LOGS 0x10038550
void COM_COL_SphDO_GetSpheres(s_sphere *s, s_COM_COL_sphdo *skip, s_sphere **out, ulong *n)
{
    ulong cnt = 0;
    s_COM_COL_sphdo **p = g_103320b4;
    for (ulong i = 0; i < g_10338c88; p++, i++) {
        s_COM_COL_sphdo *d = *p;
        if (d == skip)
            continue;
        if (!I_SphHit(d->m_bound, s->m_pos, s->m_r))
            continue;
        for (ulong j = 0; j < d->m_n; j++)
            if (I_SphHit(d->m_sph[j], s->m_pos, s->m_r)) {
                out[cnt] = &d->m_sph[j];
                cnt++;
                if (cnt == *n) {
                    COM_message("COM_COL_SphDO_GetSpheres() failed");
                    return;
                }
            }
    }
    *n = cnt;
}

// FUNCTION: LOGS 0x10039840
int COL_OBJ_NoCollideStatic(s_COL_obj *o, ulong start)
{
    for (ulong i = start; i < o->m_n; i++) {
        s_sphere s;
        ulong n = 10000;
        s.m_pos = o->m_sph[i].m_pos + o->m_pos;
        s.m_r = o->m_sph[i].m_r;
        I_GetFaces(&s.m_pos, s.m_r, g_1025fd08, &n);
        if (n)
            return 0;
        if (PHS_IsAnyFaceInSphere(&s))
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x1003a0d0
void COM_COL_SphDO_Add(s_COM_COL_sphdo *d)
{
    if (g_10338c88 == 256) {
        COM_message("COM_COL_SphDO_Add() failed");
        return;
    }
    g_103320b4[g_10338c88++] = d;
}

// FUNCTION: LOGS 0x1003a100
void COM_COL_SphDO_Remove(s_COM_COL_sphdo *d)
{
    for (ulong i = 0; i < g_10338c88; i++)
        if (g_103320b4[i] == d) {
            g_103320b4[i] = g_103320b4[--g_10338c88];
            return;
        }
    COM_message("COM_COL_SphDO_Remove() failed");
}

// FUNCTION: LOGS 0x1003a150
int COM_COL_SphDO_CollideStatic(s_COM_COL_sphdo *d, ulong flags)
{
    ulong i, j, n;
    s_sphere *sp[64];
    s_NOD *nod[128];
    if (flags & 1) {
        for (i = 0; i < d->m_n; i++) {
            n = 10000;
            I_GetFaces(&d->m_sph[i].m_pos, d->m_sph[i].m_r, g_1025fd08, &n);
            if (n)
                return 1;
        }
    }
    if (flags & 2) {
        n = 54;
        COM_COL_SphDO_GetSpheres(&d->m_bound, d, sp, &n);
        for (i = 0; i < d->m_n; i++)
            for (j = 0; j < n; j++) {
                float r = sp[j]->m_r + d->m_sph[i].m_r;
                if (I_DistSq(d->m_sph[i].m_pos, sp[j]->m_pos) <= r * r)
                    return 1;
            }
    }
    if (flags & 4) {
        n = 128;
        PHS_GetObjects(&d->m_bound, nod, &n, 0);
        for (ulong i = 0; i < n; i++)
            if (!(nod[i]->m_ent->m_flags & 1))
                for (j = 0; j < d->m_n; j++)
                    if (PHS_ObjectSphereCollision(nod[i]->m_ent, &d->m_sph[j]))
                        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1003a3a0
int COL_GetLinesCollision(c_Vector3 *pos, c_Vector3 *dir, ulong cnt, float r, ulong *idx, int vis, int low)
{
    ulong n = 10000;
    if (low) {
        if (vis)
            I_LineLow(pos, dir, g_1025fd08, &n, 2, 0, r);
        else
            I_LineLow(pos, dir, g_1025fd08, &n, 0, 0, r);
    }
    else if (vis)
        I_LineHi(pos, dir, g_1025fd08, &n, 2, 0, r);
    else
        I_LineHi(pos, dir, g_1025fd08, &n, 0, 0, r);
    ulong k;
    ulong last = 0;
    float t;
    for (ulong i = 0; i < cnt; i++) {
        if (n) {
            k = last;
            if (CALC_InterLineCface(&pos[i], &dir[i], g_1025fd08[last], &t, 0)) {
                goto hit;
                k = last;
            }
            for (;;) {
                if (++k == n)
                    k = 0;
                if (k != last) {
                    if (CALC_InterLineCface(&pos[i], &dir[i], g_1025fd08[k], &t, 0)) {
                        goto hit;
                    }
                }
                else
                    break;
            }
        }
        if (!LOG_10034e20(&pos[i], &dir[i], 0, 0)) {
            if (idx)
                *idx = i;
            return 0;
        }
    hit:
        last = k;
    }
    return 1;
}

// FUNCTION: LOGS 0x1003a7b0
int COL_GetFirstLineCollision(c_Vector3 *pos, c_Vector3 *dir, float *t, c_cface **f, ulong flags, int low)
{
    ulong n = 10000;
    if (t)
        *t = 1.0f;
    if (low) {
        if (flags & 1)
            I_LineLow(pos, dir, g_1025fd08, &n, 1, 1, 0.0f);
        else
            I_LineLow(pos, dir, g_1025fd08, &n, flags, 0, 0.0f);
    } else {
        if (flags & 1)
            I_LineHi(pos, dir, g_1025fd08, &n, 1, 1, 0.0f);
        else
            I_LineHi(pos, dir, g_1025fd08, &n, flags, 0, 0.0f);
    }
    if (!n)
        return 0;
    float best = 3.4028235e38f;
    float d;
    for (ulong i = 0; i < n; i++)
        if (CALC_InterLineCface(pos, dir, g_1025fd08[i], &d, &best)) {
            best = d;
            if (f)
                *f = g_1025fd08[i];
        }
    c_Vector3 v;
    if (best < 1.0f)
        v = *dir * best;
    else
        v = *dir;
    float r;
    if (LOG_10034f00(pos, &v, &d, 0)) {
        if (best < 1.0f)
            r = d * best;
        else
            r = d;
    } else {
        r = best;
    }
    if (r < 3.4028235e38f) {
        if (t)
            *t = r;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1003aa50
int COM_COL_IsVisible2Single(c_Vector3 *a, c_Vector3 *b)
{
    c_Vector3 d;
    d = *b - *a;
    if (!COL_GetLineCollision(a, &d, 1, 0, 0) && COL_ColMat_GetEnvVisibility(a, &d, 1.0f) != 0.0f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x1003ab00
int COL_OBJ_CollideLine(s_COL_obj *o, c_Vector3 *a, c_Vector3 *b, float len)
{
    for (ulong i = 0; i < o->m_n; i++) {
        s_sphere s = o->m_sph[i];
        s.m_pos += o->m_pos;
        if (CALC_InterLineGlobeOpt(*a, *b, len, &s, 0))
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1003abd0
c_cface *COL_Get_COL_cface(ulong i)
{
    switch (i >> 24) {
    case 0:
        return g_10269e58.GetFace(i & 0xffffff);
    case 1:
        return g_102699d0.GetFace(i & 0xffffff);
    }
    COM_message("COL_Get_COL_cface failed");
    return g_10269e58.GetFace(0);
}

// FUNCTION: LOGS 0x1003ac20
c_cface *WAT_Get_COL_cface(ulong i)
{
    return g_10269948.GetFace(i);
}

// FUNCTION: LOGS 0x1003ac30
ulong COL_Get_COL_cface_index(c_cface *f)
{
    ulong i;
    if (g_10269e58.GetIndex(f, &i))
        return i;
    if (g_102699d0.GetIndex(f, &i))
        return i + 1;
    return 0;
}

// FUNCTION: LOGS 0x1003ac70
ulong WAT_Get_COL_cface_index(c_cface *f)
{
    ulong i;
    return g_10269948.GetIndex(f, &i) ? i : 0;
}

// FUNCTION: LOGS 0x1003be50
ulong COM_I3DMaterialGetColMatSflags(I3D_Material *m)
{
    ulong key;
    if (m) {
        key = m->m_name;
        ((char *)&key)[2] = m->m_70;
        ((char *)&key)[3] = m->m_71;
        return key;
    }
    return 0;
}
