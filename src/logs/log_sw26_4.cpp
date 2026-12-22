// logs.dll: c_COM_FaceOctTree - octree of collision faces with its walk-height map (z-map).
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
    c_Vector3 operator/(float d) const { float f = 1.0f / d; c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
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

extern c_Vector3 g_10338c98;    // query origin
extern c_Vector3 g_10367af0;    // query vector
extern c_Vector3 g_10367b00;    // query direction
extern ulong g_10367b0c;        // missile group
extern float g_10367b10;        // query sphere radius
extern s_NOD *g_10367b14[500];
extern float g_1035dea0;        // query length
extern int g_1035dea4;          // group test on
extern float g_1035dea8;        // query radius
extern c_cface **g_1035de78;    // output list
extern ulong g_1034b588;        // output count
extern ulong g_1034b590;        // output limit

int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00
int CALC_InterLineGlobeOptAroundDist(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float r); // 0x10027d00
ulong LOG_100a48b0(c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n); // 0x100a48b0
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, c_cface *f, s_plane *pl, int a, int b); // 0x100d8260
void LOG_100a49b0(c_Vector3 *a, c_Vector3 *b); // 0x100a49b0
ulong LOG_100a4950(c_Vector3 *a, c_Vector3 *b, s_NOD **nod, ulong n, ulong flags); // 0x100a4950
ulong LOG_100a4980(c_PHS_do *o, c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n); // 0x100a4980
s_COM_GROW_type *LOG_1003fff0(ulong mat); // 0x1003fff0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f); // 0x10138300
void COM_fpu_set(); // 0x101397d0
void COM_AddToLogFile(char *file, char *text); // 0x1013d8b0

static inline float I_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

static inline int I_SphHit(const c_Vector3 &a, float ar, c_Vector3 b, float br)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    float r = ar + br;
    return x * x + y * y + z * z <= r * r;
}

static inline int I_Floor(float f)
{
    if (f < 0.0f)
        f -= 1.0f;
    return (int)f;
}

// FUNCTION: LOGS 0x1003be90
void c_COM_FaceOctTree::AddFace(c_cface *f)
{
    if (m_n == m_max) {
        m_max += 2000;
        c_cface *p = (c_cface *)NEW(m_max * sizeof(c_cface));
        if (m_n) {
            memcpy(p, m_face, m_n * sizeof(c_cface));
            FREE(m_face);
        }
        m_face = p;
    }
    m_face[m_n] = *f;
    m_n++;
}

// FUNCTION: LOGS 0x1003bf30
void c_COM_FaceOctTree::Clear()
{
    memset(this, 0, sizeof(*this));
}

// FUNCTION: LOGS 0x1003bf40
int c_COM_FaceOctTree::Load(char *name, int a, int build, c_COM_FaceOctTree *other, char *zname, int flag)
{
    char buf[256];
    if (build || !Read(name, 0, flag)) {
        if (m_n) {
            sprintf(buf, "oct rebuild: %s ( faces: %d)", name, m_n);
            COM_AddToLogFile("dev\\errors\\oct.txt", buf);
            Build();
            if (other != (c_COM_FaceOctTree *)-1)
                BuildZ(zname, other);
            Write(name, flag);
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x1003c760
s_Zmap *c_COM_FaceOctTree::GetZ()
{
    if (m_hasZ)
        return &m_z;
    return 0;
}

// FUNCTION: LOGS 0x1003cab0
void c_COM_FaceOctTree::Release()
{
    if (m_root) {
        FreeNode(m_root);
        m_root = 0;
    }
    FREE(m_10);
    FREE(m_18);
    FREE(m_20);
    FREE(m_4c);
    m_50 = 0;
    FREE(m_face);
    m_n = 0;
    if (m_hasZ) {
        m_hasZ = 0;
        FreeZ(&m_z);
    }
}

static inline void I_GetBound(c_COM_FaceOctTree *t, s_bound *b)
{
    b->m_minX = t->m_min.x;
    b->m_minY = t->m_min.y;
    b->m_minZ = t->m_min.z;
    b->m_maxX = t->m_maxv.x;
    b->m_maxY = t->m_maxv.y;
    b->m_maxZ = t->m_maxv.z;
}

// FUNCTION: LOGS 0x1003cfa0
void c_COM_FaceOctTree::BuildZ(char *name, c_COM_FaceOctTree *other)
{
    s_bound b, o;
    if (other) {
        I_GetBound(this, &b);
        I_GetBound(other, &o);
        b.m_minX = b.m_minX < o.m_minX ? b.m_minX : o.m_minX;
        b.m_maxX = b.m_maxX > o.m_maxX ? b.m_maxX : o.m_maxX;
        b.m_minY = b.m_minY < o.m_minY ? b.m_minY : o.m_minY;
        b.m_maxY = b.m_maxY > o.m_maxY ? b.m_maxY : o.m_maxY;
        b.m_minZ = b.m_minZ < o.m_minZ ? b.m_minZ : o.m_minZ;
        b.m_maxZ = b.m_maxZ > o.m_maxZ ? b.m_maxZ : o.m_maxZ;
    } else {
        I_GetBound(this, &b);
    }
    MakeZ(&m_z, &b, 5.0f, 10, name, other);
    m_hasZ = 1;
    COM_INFW_SetText("Generating Collisions, done");
}

// FUNCTION: LOGS 0x1003d0e0
void c_COM_FaceOctTree::QuantizeBounds()
{
    c_cface *f = m_face;
    for (unsigned int i = 0; i < m_n; f++, i++) {
        float minX, minY, minZ, maxX, maxY, maxZ;
        minX = minY = minZ = 3.4028235e38f;
        maxX = maxY = maxZ = -3.4028235e38f;
        for (int j = 0; j < 3; j++) {
            if (f->m_v[j].x < minX)
                minX = f->m_v[j].x;
            if (f->m_v[j].x > maxX)
                maxX = f->m_v[j].x;
            if (f->m_v[j].y < minY)
                minY = f->m_v[j].y;
            if (f->m_v[j].y > maxY)
                maxY = f->m_v[j].y;
            if (f->m_v[j].z < minZ)
                minZ = f->m_v[j].z;
            if (f->m_v[j].z > maxZ)
                maxZ = f->m_v[j].z;
        }
        f->m_bb[0] = (short)((minX - m_min.x) / m_cell.x);
        f->m_bb[1] = (short)((maxX - m_min.x) / m_cell.x);
        f->m_bb[2] = (short)((minY - m_min.y) / m_cell.y);
        f->m_bb[3] = (short)((maxY - m_min.y) / m_cell.y);
        f->m_bb[4] = (short)((minZ - m_min.z) / m_cell.z);
        f->m_bb[5] = (short)((maxZ - m_min.z) / m_cell.z);
        f->m_bb[1]++;
        f->m_bb[3]++;
        f->m_bb[5]++;
    }
}

// FUNCTION: LOGS 0x1003d6e0
void c_COM_FaceOctTree::PackFaces(s_OctNode *n)
{
    n->m_face = m_20 + m_24;
    m_24 += n->m_nFace;
    n->m_nFace = 0;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        PackFaces(n->m_child[i]);
}

// FUNCTION: LOGS 0x1003d730
void c_COM_FaceOctTree::FreeNode(s_OctNode *n)
{
    for (unsigned int i = 0; i < n->m_nChild; i++)
        FreeNode(n->m_child[i]);
    if (!m_18)
        FREE(n->m_child);
    if (!m_20)
        FREE(n->m_face);
    if (!m_10)
        if (n)
            HeapFree(g_110cb9f0, 0, n);
}

// FUNCTION: LOGS 0x1003d7c0
void c_COM_FaceOctTree::CheckSum(float *x, float *y, float *z, ulong *n)
{
    COM_fpu_set();
    *x = *y = *z = 0.0f;
    *n = 0;
    for (unsigned int i = 0; i < m_n; i++)
        for (int j = 0; j < 3; j++) {
            *x += (int)(m_face[i].m_v[j].x * 100.0f) * 0.01f;
            *y += (int)(m_face[i].m_v[j].y * 100.0f) * 0.01f;
            *z += (int)(m_face[i].m_v[j].z * 100.0f) * 0.01f;
            *n += m_face[i].m_mat;
        }
    *n += 10;
}

// FUNCTION: LOGS 0x1003d8e0
void c_COM_FaceOctTree::CheckSumPhys(float *x, float *y, float *z, ulong *n)
{
    static c_cface face[1000];
    c_Vector3 mn, mx;
    COM_fpu_set();
    *x = 0.0f;
    *y = 0.0f;
    *z = 0.0f;
    *n = 0;
    LOG_100a49b0(&mn, &mx);
    ulong cnt = LOG_100a4950(&mn, &mx, g_10367b14, 500, 4);
    for (ulong i = 0; i < cnt; i++) {
        ulong k = LOG_100a4980(g_10367b14[i]->m_ent, &mn, &mx, face, 1000);
        for (ulong j = 0; j < k; j++) {
            *x += face[j].m_v[0].x + face[j].m_v[1].x + face[j].m_v[2].x;
            *y += face[j].m_v[0].y + face[j].m_v[1].y + face[j].m_v[2].y;
            *z += face[j].m_v[0].z + face[j].m_v[1].z + face[j].m_v[2].z;
        }
        *n += k;
    }
}

// FUNCTION: LOGS 0x1003da30
void c_COM_FaceOctTree::CountNodes(s_OctNode *n, ulong *cnt)
{
    (*cnt)++;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        CountNodes(n->m_child[i], cnt);
}

// FUNCTION: LOGS 0x1003da70
void c_COM_FaceOctTree::WriteNode(s_OctNode *n, FILE *f)
{
    unsigned int i;
    fwrite_safe(&n->m_pos, 1, sizeof(n->m_pos), f);
    fwrite_safe(&n->m_r, 1, 4, f);
    fwrite_safe(&n->m_nChild, 1, 4, f);
    fwrite_safe(&n->m_nFace, 1, 4, f);
    for (i = 0; i < n->m_nFace; i++) {
        ulong k = ((ulong)n->m_face[i] - (ulong)m_face) / sizeof(c_cface);
        fwrite_safe(&k, 1, 4, f);
    }
    for (i = 0; i < n->m_nChild; i++)
        WriteNode(n->m_child[i], f);
}

// FUNCTION: LOGS 0x1003db30
void c_COM_FaceOctTree::SphereNode(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        g_1035de78[g_1034b588] = n->m_face[i];
        g_1034b588++;
    }
    for (i = 0; i < n->m_nChild; i++)
        if (I_SphHit(g_10338c98, g_10367b10, n->m_child[i]->m_pos, n->m_child[i]->m_r))
            SphereNode(n->m_child[i]);
}


// STUB: LOGS 0x1003dc10 ebx/ebp swap (z and f)
int c_COM_FaceOctTree::ReadZ(s_Zmap *z, void *f)
{
    if (BF_FileRead(f, z, 0x18) != 0x18)
        return 0;
    BF_FileRead(f, &z->m_cell, 4);
    BF_FileRead(f, &z->m_n, 4);
    if (z->m_cell == 0.0f)
        return 0;
    int w = I_Floor((z->m_x1 - z->m_x0) / z->m_cell) + 1;
    z->m_w = w;
    z->m_h = I_Floor((z->m_y1 - z->m_y0) / z->m_cell) + 1;
    z->m_step = z->m_cell / z->m_n;
    z->m_cells = (s_ZCell **)NEW(z->m_h * w * sizeof(s_ZCell *));
    memset(z->m_cells, 0, z->m_w * z->m_h * sizeof(s_ZCell *));
    int cnt;
    BF_FileRead(f, &cnt, 4);
    for (int i = 0; i < cnt; i++) {
        s_ZCell *c = (s_ZCell *)NEW(sizeof(s_ZCell));
        c->m_data = (unsigned char *)NEW(z->m_n * z->m_n);
        int k;
        BF_FileRead(f, &k, 4);
        BF_FileRead(f, &c->m_min, 4);
        BF_FileRead(f, &c->m_max, 4);
        BF_FileRead(f, c->m_data, z->m_n * z->m_n);
        z->m_cells[k] = c;
    }
    return 1;
}

// FUNCTION: LOGS 0x1003dd90
void c_COM_FaceOctTree::WriteZ(s_Zmap *z, FILE *f)
{
    fwrite(z, 1, 0x18, f);
    fwrite(&z->m_cell, 1, 4, f);
    fwrite(&z->m_n, 1, 4, f);
    int cnt = 0;
    int i;
    int n = z->m_h * z->m_w;
    for (i = 0; i < n; i++)
        if (z->m_cells[i])
            cnt++;
    fwrite(&cnt, 1, 4, f);
    for (i = 0; i < n; i++)
        if (z->m_cells[i]) {
            fwrite(&i, 1, 4, f);
            fwrite(&z->m_cells[i]->m_min, 1, 4, f);
            fwrite(&z->m_cells[i]->m_max, 1, 4, f);
            fwrite(z->m_cells[i]->m_data, 1, z->m_n * z->m_n, f);
        }
}

// FUNCTION: LOGS 0x1003e2d0
void c_COM_FaceOctTree::FreeZ(s_Zmap *z)
{
    if (z->m_cells) {
        for (int y = 0; y < z->m_h; y++)
            for (int x = 0; x < z->m_w; x++) {
                s_ZCell *c = z->m_cells[z->m_w * y + x];
                if (c) {
                    FREE(c->m_data);
                    HeapFree(g_110cb9f0, 0, c);
                }
            }
        FREE(z->m_cells);
    }
    memset(z, 0, sizeof(*z));
}

static inline int I_MoveSphere(c_COM_FaceOctTree *o, s_sphere *s, c_Vector3 *dir, float *out)
{
    ulong n = 10000;
    float t;
    int k;
    c_Vector3 v;
    o->GetLine(&s->m_pos, dir, g_1025fd08, &n, 0, 0, s->m_r);
    *out = 1.0f;
    for (ulong i = 0; i < n; i++)
        if (CALC_InterSphereMovCface(&s->m_pos, dir, s->m_r, g_1025fd08[i], &t, &v, &k) && t < *out)
            *out = t;
    if (*out < 1.0f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x1003e370
int c_COM_FaceOctTree::MoveSphere(s_sphere *s, c_Vector3 *dir, float *out)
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
    if (I_MoveSphere(this, s, dir, &best)) {
        hit = 1;
        if (best < *out)
            *out = best;
    }
    return hit;
}

static inline void I_LineNodeR(c_COM_FaceOctTree *t, s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        g_1035de78[g_1034b588] = n->m_face[i];
        g_1034b588++;
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOptAroundDist(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, g_1035dea8))
            t->LineNodeR(c);
    }
}


static inline float I_Len(c_Vector3 &v) { float z = v.z, y = v.y; return (float)sqrt(v.x * v.x + (y * y + z * z)); }

// FUNCTION: LOGS 0x1003e560
void c_COM_FaceOctTree::GetLine(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r)
{
    if (!m_root) {
        *n = 0;
        return;
    }
    g_10338c98 = *pos;
    g_10367af0 = *dir;
    g_1035dea0 = I_Len(g_10367af0);
    g_1035dea8 = r;
    g_10367b00 = g_10367af0 * (1.0f / g_1035dea0);
    g_1035de78 = out;
    g_1034b588 = 0;
    g_1034b590 = *n;
    if (flags & 2) {
        if (r == 0.0f)
            LineNodeVis(m_root);
        else
            LineNodeVisR(m_root);
    } else {
        if (flags & 1) {
            g_1035dea4 = 1;
            g_10367b0c = group;
        } else {
            g_1035dea4 = 0;
        }
        if (r == 0.0f)
            LineNodeGroup(m_root);
        else if (g_1035dea4)
            LineNodeGroupR(m_root);
        else
            I_LineNodeR(this, m_root);
    }
    *n = g_1034b588;
}

// FUNCTION: LOGS 0x1003e780
void c_COM_FaceOctTree::LineNodeVis(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        c_cface *f = n->m_face[i];
        if (!(f->m_col->m_flags & 4)) {
            g_1035de78[g_1034b588] = f;
            g_1034b588++;
        }
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOpt(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, 0))
            LineNodeVis(c);
    }
}

// FUNCTION: LOGS 0x1003e820
void c_COM_FaceOctTree::LineNodeVisR(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        c_cface *f = n->m_face[i];
        if (!(f->m_col->m_flags & 4)) {
            g_1035de78[g_1034b588] = f;
            g_1034b588++;
        }
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOptAroundDist(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, g_1035dea8))
            LineNodeVisR(c);
    }
}

// FUNCTION: LOGS 0x1003e8c0
void c_COM_FaceOctTree::LineNodeGroup(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        if (!g_1035dea4) {
            g_1035de78[g_1034b588] = n->m_face[i];
            g_1034b588++;
        } else {
            c_cface *f = n->m_face[i];
            if (f->m_col->m_group[g_10367b0c].m_on) {
                g_1035de78[g_1034b588] = f;
                g_1034b588++;
            }
        }
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOpt(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, 0))
            LineNodeGroup(c);
    }
}

// FUNCTION: LOGS 0x1003e990
void c_COM_FaceOctTree::LineNodeGroupR(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        c_cface *f = n->m_face[i];
        if (f->m_col->m_group[g_10367b0c].m_on) {
            g_1035de78[g_1034b588] = f;
            g_1034b588++;
        }
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOptAroundDist(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, g_1035dea8))
            LineNodeGroupR(c);
    }
}

// FUNCTION: LOGS 0x1003ea50
void c_COM_FaceOctTree::LineNodeR(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++) {
        if (g_1034b588 == g_1034b590)
            return;
        g_1035de78[g_1034b588] = n->m_face[i];
        g_1034b588++;
    }
    for (i = 0; i < n->m_nChild; i++) {
        s_OctNode *c = n->m_child[i];
        if (CALC_InterLineGlobeOptAroundDist(g_10338c98, g_10367b00, g_1035dea0, (s_sphere *)c, g_1035dea8))
            LineNodeR(c);
    }
}

// FUNCTION: LOGS 0x1003eae0
void c_COM_FaceOctTree::FillGrow(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++)
        n->m_face[i]->m_grow = LOG_1003fff0(n->m_face[i]->m_mat);
    for (i = 0; i < n->m_nChild; i++)
        FillGrow(n->m_child[i]);
}

// FUNCTION: LOGS 0x1003eb40
void c_COM_FaceOctTree::GetTypes(bool *types, ulong n)
{
    for (unsigned int i = 0; i < m_n; i++) {
        ulong k = ((unsigned char *)&m_face[i].m_mat)[2];
        if (k && k < n)
            types[k] = true;
    }
}

// FUNCTION: LOGS 0x1003eb80
int c_COM_FaceOctTree::GetTypeFaces(ulong type, c_cface **out, ulong *n)
{
    ulong cnt = 0;
    unsigned int i;
    if (!out) {
        for (i = 0; i < m_n; i++)
            if (((m_face[i].m_mat >> 16) & 0xff) == type)
                cnt++;
    } else {
        for (i = 0; i < m_n; i++)
            if (((m_face[i].m_mat >> 16) & 0xff) == type) {
                if (cnt == *n)
                    return 0;
                out[cnt] = &m_face[i];
                cnt++;
            }
    }
    *n = cnt;
    return 1;
}

// FUNCTION: LOGS 0x1003ec30
void c_COM_FaceOctTree::FillColMats(s_OctNode *n)
{
    unsigned int i;
    for (i = 0; i < n->m_nFace; i++)
        n->m_face[i]->m_col = COM_COLMAT_GetFromName(n->m_face[i]->m_mat, 0);
    for (i = 0; i < n->m_nChild; i++)
        FillColMats(n->m_child[i]);
}

// FUNCTION: LOGS 0x1003ec90
void c_COM_FaceOctTree::GetBound(s_bound *b)
{
    b->m_minX = m_min.x;
    b->m_minY = m_min.y;
    b->m_minZ = m_min.z;
    b->m_maxX = m_maxv.x;
    b->m_maxY = m_maxv.y;
    b->m_maxZ = m_maxv.z;
}

// FUNCTION: LOGS 0x1003ecc0
int c_COM_FaceOctTree::CalcBound(s_bound *b)
{
    b->m_minX = b->m_minY = b->m_minZ = 3.4028235e38f;
    b->m_maxX = b->m_maxY = b->m_maxZ = -3.4028235e38f;
    if (!m_n)
        return 0;
    c_cface *f = m_face;
    for (unsigned int i = 0; i < m_n; f++, i++)
        for (int j = 0; j < 3; j++) {
            if (f->m_v[j].x < b->m_minX)
                b->m_minX = f->m_v[j].x;
            if (f->m_v[j].x > b->m_maxX)
                b->m_maxX = f->m_v[j].x;
            if (f->m_v[j].y < b->m_minY)
                b->m_minY = f->m_v[j].y;
            if (f->m_v[j].y > b->m_maxY)
                b->m_maxY = f->m_v[j].y;
            if (f->m_v[j].z < b->m_minZ)
                b->m_minZ = f->m_v[j].z;
            if (f->m_v[j].z > b->m_maxZ)
                b->m_maxZ = f->m_v[j].z;
        }
    return 1;
}

// FUNCTION: LOGS 0x1003eda0
c_cface *c_COM_FaceOctTree::GetFace(ulong i)
{
    if (i >= m_n) {
        COM_message("c_COM_FaceOctTree::GetFace failed");
        return m_face;
    }
    return &m_face[i];
}

// FUNCTION: LOGS 0x1003edd0
int c_COM_FaceOctTree::GetIndex(c_cface *f, ulong *out)
{
    ulong i = f - m_face;
    if (i >= m_n)
        return 0;
    *out = i;
    return 1;
}
