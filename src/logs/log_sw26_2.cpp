// logs.dll: collision octree front end (COL_*, COM_MAI_*, WAT_*) over c_COM_FaceOctTree.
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

struct s_PHS_colliding_info {
    int m_0;                    // +0x00
    int m_mode;                 // +0x04
    c_PHS_do *m_do;             // +0x08
    c_Vector3 *m_pos;           // +0x0c
    c_Vector3 *m_dir;           // +0x10
    float m_14;                 // +0x14
    float m_t;                  // +0x18
    int _1c[4];
    int m_2c;                   // +0x2c
};

class c_FaceBuf {
public:
    int m_0;                    // +0x00
    int m_4, m_8, m_c;          // +0x04
    int m_10, m_14;             // +0x10
    int m_18, m_1c, m_20;       // +0x18
    int m_24, m_28, m_2c, m_30, m_34, m_38; // +0x24
    c_FaceBuf() throw()
    {
        m_0 = 0;
        m_10 = 0;
        m_14 = 0;
        m_24 = 0;
        m_28 = 0;
        m_2c = 0;
        m_30 = 0;
        m_34 = 0;
        m_38 = 0;
        Zero();
    }
    ~c_FaceBuf(); // 0x1011efe0
    void Zero() { m_4 = 0; m_8 = 0; m_c = 0; m_18 = 0; m_1c = 0; m_20 = 0; }
    void Build(void *buf, int stride, int a, int n); // 0x1011e210
};

extern class c_OctTree *g_10338c90;
#define g_10338c90 (*(c_FaceBuf **)&g_10338c90)
extern int g_1024d420;
extern int g_103300b0;
extern void *g_102767e8;

void LOG_1003b970(s_NOD *n); // 0x1003b970
int LOG_10033780(s_Zmap *z, float x, float y, float *out); // 0x10033780
int LOG_10033a30(s_Zmap *z, c_Vector2 *a, c_Vector2 *b, float r); // 0x10033a30
float LOG_100342c0(s_Zmap *z, c_Vector3 *a, c_Vector3 *b); // 0x100342c0
void LOG_10034610(s_Zmap *z, float x, float y); // 0x10034610
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong flags); // 0x100a3770
void PHS_GetObjects(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong *n, ulong flags); // 0x100a37a0
int PHS_Object_GetCollision(s_PHS_colliding_info *i); // 0x100a37d0
int PHS_ObjectSphereCollision(c_PHS_do *o, s_sphere *s); // 0x100a3ff0
int PHS_TestObjectNormals(c_PHS_do *o, s_sphere *s, float z); // 0x100a47e0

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

static inline int I_NewBuf()
{
    c_FaceBuf *p = new c_FaceBuf;
    g_10338c90 = p;
    if (!p)
        return 0;
    p->Zero();
    g_1024d420 = 500;
    g_103300b0 = 0;
    g_102767e8 = NEW(500 * 20);
    if (!g_102767e8) {
        g_1024d420 = 0;
        COM_message("Out of memory!@?^&?@$%@!");
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10032d50
void COL_BuildOCT_from_NOD_1(s_NOD *nod)
{
    g_10269e58.Clear();
    g_10269948.Clear();
    g_10275350.Clear();
    g_102699d0.Clear();
    if (I_NewBuf()) {
        LOG_1003b970(nod);
        g_10338c90->Build(g_102767e8, 20, 0, g_103300b0);
    }
}

// FUNCTION: LOGS 0x10032e40
void COL_BuildOCT_from_NOD_2(char *dir, int a, int b, int c)
{
    char name[256];
    sprintf(name, "%s\\col.oct", dir);
    g_10269e58.Load(name, b, a, (c_COM_FaceOctTree *)-1, (char *)c, 0);
    sprintf(name, "%s\\wat.oct", dir);
    g_10269948.Load(name, b, a, (c_COM_FaceOctTree *)-1, (char *)c, 1);
    sprintf(name, "%s\\lcol.oct", dir);
    g_10275350.Load(name, b, a, &g_10269e58, (char *)c, 1);
    sprintf(name, "%s\\hcol.oct", dir);
    g_102699d0.Load(name, b, a, (c_COM_FaceOctTree *)-1, (char *)c, 1);
    if (!g_10275350.m_n)
        g_10338c8c = &g_10269e58;
    else
        g_10338c8c = &g_10275350;
}

// FUNCTION: LOGS 0x10032f40
void COL_OCT_GetFaces_Low(c_Vector3 *pos, float r, c_cface **out, ulong *n)
{
    ulong max = *n;
    g_10269e58.GetSphere(pos, r, out, n);
    ulong k = *n;
    *n = max - k;
    g_10275350.GetSphere(pos, r, out + k, n);
    *n += k;
}

// FUNCTION: LOGS 0x10032f90
void COL_OCT_GetFaces_Hi(c_Vector3 *pos, float r, c_cface **out, ulong *n)
{
    ulong max = *n;
    g_10269e58.GetSphere(pos, r, out, n);
    ulong k = *n;
    *n = max - k;
    g_102699d0.GetSphere(pos, r, out + k, n);
    *n += k;
}

// FUNCTION: LOGS 0x10032fe0
void COL_OCT_GetFacesLine_Low(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r)
{
    ulong max = *n;
    g_10269e58.GetLine(pos, dir, out, n, flags, group, r);
    ulong k = *n;
    *n = max - k;
    g_10275350.GetLine(pos, dir, out + k, n, flags, group, r);
    *n += k;
}

// FUNCTION: LOGS 0x10033050
void COL_OCT_GetFacesLine_Hi(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r)
{
    ulong max = *n;
    g_10269e58.GetLine(pos, dir, out, n, flags, group, r);
    ulong k = *n;
    *n = max - k;
    g_102699d0.GetLine(pos, dir, out + k, n, flags, group, r);
    *n += k;
}

// FUNCTION: LOGS 0x100330c0
int COL_CFaces_GetSceneBoundFromCfaceList(s_bound *b)
{
    g_10269e58.GetBound(b);
    return 1;
}

// FUNCTION: LOGS 0x100330e0
int COL_CFaces_GetSceneBound(s_bound *b)
{
    return g_10269e58.CalcBound(b);
}

// FUNCTION: LOGS 0x100330f0
int COM_MAI_Get(float x, float y, float *out)
{
    if (g_10338c8c && g_10338c8c->GetZ())
        return LOG_10033780(g_10338c8c->GetZ(), x, y, out);
    return 0;
}

// FUNCTION: LOGS 0x10033130
int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r)
{
    if (g_10338c8c && g_10338c8c->GetZ())
        return LOG_10033a30(g_10338c8c->GetZ(), a, b, r);
    return 0;
}

// FUNCTION: LOGS 0x10033170
float COM_MAI_line_collision(c_Vector3 *a, c_Vector3 *b)
{
    if (g_10338c8c && g_10338c8c->GetZ())
        return LOG_100342c0(g_10338c8c->GetZ(), a, b);
    return 0.0f;
}

// FUNCTION: LOGS 0x100331b0
void COM_MAI_DoRender(float x, float y)
{
    if (g_10338c8c && g_10338c8c->GetZ())
        LOG_10034610(g_10338c8c->GetZ(), x, y);
}

// FUNCTION: LOGS 0x100331f0
void LOG_100331f0()
{
    if (g_10269e58.m_root)
        g_10269e58.FillGrow(g_10269e58.m_root);
    if (g_102699d0.m_root)
        g_102699d0.FillGrow(g_102699d0.m_root);
}

// FUNCTION: LOGS 0x10033220
void COM_COL_GR_GetTypes(bool *types, ulong n)
{
    g_10269e58.GetTypes(types, n);
    g_102699d0.GetTypes(types, n);
}

// FUNCTION: LOGS 0x10033250
int COM_COL_GR_GetTypeFaces(ulong type, c_cface **out, ulong *n)
{
    ulong max = *n;
    if (!g_10269e58.GetTypeFaces(type, out, n))
        return 0;
    ulong k = *n;
    *n = max - k;
    if (!g_102699d0.GetTypeFaces(type, out + k, n))
        return 0;
    *n += k;
    return 1;
}

// FUNCTION: LOGS 0x100332b0
void COL_OCT_Fill_ColMats()
{
    if (g_10269e58.m_root)
        g_10269e58.FillColMats(g_10269e58.m_root);
    if (g_10269948.m_root)
        g_10269948.FillColMats(g_10269948.m_root);
    if (g_10275350.m_root)
        g_10275350.FillColMats(g_10275350.m_root);
    if (g_102699d0.m_root)
        g_102699d0.FillColMats(g_102699d0.m_root);
}

// FUNCTION: LOGS 0x10033310
void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **out, ulong *n)
{
    g_10269948.GetSphere(pos, r, out, n);
}

// FUNCTION: LOGS 0x10033330
c_cface *COL_GetLineFirstCollision(c_Vector3 *pos, c_Vector3 *dir, float *dist, int low)
{
    ulong n = 10000;
    if (low)
        I_LineLow(pos, dir, g_1025fd08, &n, 0, 0, 0.0f);
    else
        I_LineHi(pos, dir, g_1025fd08, &n, 0, 0, 0.0f);
    if (!n)
        return 0;
    float t;
    *dist = 3.4028235e38f;
    c_cface *r = 0;
    ulong i = 0;
    for (; i < n; i++)
        if (CALC_InterLineCface(pos, dir, g_1025fd08[i], &t, dist)) {
            *dist = t;
            r = g_1025fd08[i];
        }
    return r;
}

// FUNCTION: LOGS 0x10033460
int COL_MoveSphere(s_sphere *s, c_Vector3 *dir, float *out)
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

// FUNCTION: LOGS 0x10034d30
int COM_COL_SphereCollide(s_sphere *s)
{
    ulong n = 10000;
    I_GetFaces(&s->m_pos, s->m_r, g_1025fd08, &n);
    if (n)
        return 1;
    s_NOD *nod[128];
    ulong cnt = 128;
    PHS_GetObjects(s, nod, &cnt, 0);
    for (ulong i = 0; i < cnt; i++) {
        c_PHS_do *o = nod[i]->m_ent;
        if (!(o->m_flags & 1) && PHS_ObjectSphereCollision(o, s))
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10034e20
int LOG_10034e20(c_Vector3 *pos, c_Vector3 *dir, float *t, c_PHS_do *skip)
{
    s_NOD *nod[128];
    s_PHS_colliding_info ci;
    ulong n = 128;
    PHS_GetObjects(pos, dir, nod, &n, 0);
    for (ulong i = 0; i < n; i++) {
        if (!(nod[i]->m_ent->m_flags & 1) && nod[i]->m_ent != skip) {
            ci.m_0 = 0;
            ci.m_mode = 1;
            ci.m_do = nod[i]->m_ent;
            ci.m_pos = pos;
            ci.m_dir = dir;
            ci.m_2c = -1;
            ci.m_14 = 0;
            if (PHS_Object_GetCollision(&ci)) {
                if (t)
                    *t = ci.m_t;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10034f00
int LOG_10034f00(c_Vector3 *pos, c_Vector3 *dir, float *t, c_PHS_do *skip)
{
    s_NOD *nod[128];
    s_PHS_colliding_info ci;
    ulong n = 128;
    PHS_GetObjects(pos, dir, nod, &n, 0);
    for (ulong i = 0; i < n; i++) {
        if (!(nod[i]->m_ent->m_flags & 1) && nod[i]->m_ent != skip) {
            ci.m_0 = 0;
            ci.m_mode = 0;
            ci.m_do = nod[i]->m_ent;
            ci.m_pos = pos;
            ci.m_dir = dir;
            ci.m_2c = -1;
            ci.m_14 = 0;
            if (PHS_Object_GetCollision(&ci)) {
                if (t)
                    *t = ci.m_t;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10034fd0
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, c_PHS_do *skip, int low)
{
    ulong n = 10000;
    float t;
    if (low) {
        if (vis)
            I_LineLow(pos, dir, g_1025fd08, &n, 2, 0, 0.0f);
        else
            I_LineLow(pos, dir, g_1025fd08, &n, 0, 0, 0.0f);
    } else {
        if (vis)
            I_LineHi(pos, dir, g_1025fd08, &n, 2, 0, 0.0f);
        else
            I_LineHi(pos, dir, g_1025fd08, &n, 0, 0, 0.0f);
    }
    for (ulong i = 0; i < n; i++)
        if (CALC_InterLineCface(pos, dir, g_1025fd08[i], &t, 0))
            return 1;
    if (vis)
        return LOG_10034e20(pos, dir, 0, skip);
    return LOG_10034f00(pos, dir, 0, skip);
}

// FUNCTION: LOGS 0x100391f0
ulong COM_COL_GetSphereCollisionsMinZNormal(s_sphere *s, float z, c_cface **out)
{
    if (out)
        *out = 0;
    int hit = 0;
    ulong n = 10000;
    I_GetFaces(&s->m_pos, s->m_r, g_1025fd08, &n);
    if (n)
        hit = 1;
    ulong i;
    for (i = 0; i < n; i++)
        if (g_1025fd08[i]->m_plane.m_n.z > z && !(g_1025fd08[i]->m_col->m_flags & 2)) {
            if (out)
                *out = g_1025fd08[i];
            return 1;
        }
    s_NOD *nod[128];
    ulong cnt = 128;
    PHS_GetObjects(s, nod, &cnt, 0);
    for (i = 0; i < cnt; i++) {
        c_PHS_do *o = nod[i]->m_ent;
        if (!(o->m_flags & 1) && PHS_TestObjectNormals(o, s, z))
            return 1;
    }
    return hit ? 2 : 0;
}

// FUNCTION: LOGS 0x100396b0
c_cface *WAT_GetLineFirstCollision(c_Vector3 *pos, c_Vector3 *dir, float *dist)
{
    float t;
    *dist = 3.4028235e38f;
    ulong n = 10000;
    g_10269948.GetLine(pos, dir, g_1025fd08, &n, 0, 0, 0.0f);
    if (!n)
        return 0;
    c_cface *r = 0;
    for (ulong i = 0; i < n; i++)
        if (CALC_InterLineCface(pos, dir, g_1025fd08[i], &t, dist)) {
            *dist = t;
            r = g_1025fd08[i];
        }
    return r;
}

static inline void I_FreeBuf()
{
    if (g_10338c90) {
        delete g_10338c90;
        g_10338c90 = 0;
        FREE(g_102767e8);
        g_1024d420 = 0;
        g_103300b0 = 0;
    }
}

// FUNCTION: LOGS 0x10039750
void COL_Release()
{
    g_10269e58.Release();
    g_10275350.Release();
    g_102699d0.Release();
    I_FreeBuf();
}

// FUNCTION: LOGS 0x100397c0
void COL_Init()
{
    g_10269e58.Release();
    g_10275350.Release();
    g_102699d0.Release();
    I_FreeBuf();
}
