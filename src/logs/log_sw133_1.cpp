// logs.dll: lightmap unwrapping, triangle groups flattened and packed into 2D rectangles.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}

    inline void Set(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 Cross(c_Vector3 b); // 0x10012930
    void Normalize(); // 0x10012990
};

class c_Matrix {
public:
    float m[4][4];
};

struct s_UWquat {
    float w, x, y, z;
};

static inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

static inline float V_DistSq2(c_Vector3 b, const c_Vector3 &a)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

static inline void SetV(c_Vector3 &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

struct s_UWpatch {
    int _00[14];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[40];
    int m_fc;                   // +0xfc
    ulong m_group;              // +0x100
    int _104[6];
    float m_uv[2];              // +0x11c
    float m_du1, m_dv1;         // +0x124
    float m_du2, m_dv2;         // +0x12c
    int _134[13];
};

struct s_UWtri {
    ulong m_flags;              // +0x00
    ulong m_idx[3];             // +0x04
    int m_adj[3];               // +0x10
    s_UWpatch *m_patch;         // +0x1c
    c_Vector3 m_normal;         // +0x20
};

struct s_UWvert {
    c_Vector3 m_p;              // +0x00
    int m_n;                    // +0x0c
};

struct s_UWedge {
    ulong m_a;
    ulong m_b;
};

struct s_UWgroup {
    int m_n;                    // +0x00
    struct { int m_idx; int _04[3]; } *m_items; // +0x04
};

struct s_UWrect {
    float m_x0, m_y0, m_x1, m_y1;
};

void LOG_1008cfd0(s_UWquat *q, c_Matrix *m); // 0x1008cfd0

static inline float Avg(float a, float b, float n, float d)
{
    return a / d * n + b / d;
}
static inline float Avg2(float a, float b, float n)
{
    float d = n + 1.0f;
    return a / d * n + b / d;
}

class c_UWisland {
public:
    ulong m_flags;              // +0x00
    ulong m_nTris;              // +0x04
    s_UWtri *m_tris;            // +0x08
    ulong m_nBorder;            // +0x0c
    s_UWedge *m_border;         // +0x10
    ulong m_nVerts;             // +0x14
    s_UWvert *m_verts;          // +0x18
    s_UWedge *m_edges;          // +0x1c
    ulong m_nEdges;             // +0x20
    c_Vector3 m_normal;         // +0x24
    float m_30;                 // +0x30
    float m_34;                 // +0x34
    float m_38;                 // +0x38
    float m_3c;                 // +0x3c
    c_Vector3 m_min;            // +0x40
    c_Vector3 m_max;            // +0x4c
    void *m_owner;              // +0x58

    c_UWisland() {}
    inline void Free()
    {
        if (m_tris) {
            delete m_tris;
            m_tris = 0;
            m_nTris = 0;
        }
        if (m_verts) {
            delete m_verts;
            m_verts = 0;
            m_nVerts = 0;
        }
        if (m_border) {
            delete m_border;
            m_border = 0;
            m_nBorder = 0;
        }
        if (m_edges) {
            delete m_edges;
            m_edges = 0;
            m_nEdges = 0;
        }
    }
    inline void Rot(float a)
    {
        float s = (float)sin(a);
        float c = (float)cos(a);
        s_UWvert *v = m_verts;
        for (ulong i = 0; i < m_nVerts; v++, i++) {
            float y = v->m_p.x * s + v->m_p.y * c;
            float x = v->m_p.x * c - v->m_p.y * s;
            v->m_p.x = x;
            v->m_p.y = y;
        }
    }
    inline void Scl(float sx, float sy)
    {
        s_UWvert *v = m_verts;
        for (ulong i = 0; i < m_nVerts; v++, i++) {
            v->m_p.x *= sx;
            v->m_p.y *= sy;
            v->m_p.z = 0;
        }
    }
    inline void Move(float x, float y)
    {
        s_UWvert *v = m_verts;
        for (ulong i = 0; i < m_nVerts; v++, i++) {
            v->m_p.x += x;
            v->m_p.y += y;
        }
    }

    inline void Scl1(float k) { Scl(k, k); }
    inline void Center()
    {
        float y = -m_min.y - (m_max.y - m_min.y) * 0.5f;
        float x = -m_min.x - (m_max.x - m_min.x) * 0.5f;
        Move(x, y);
    }

    inline void MoveX(float x)
    {
        s_UWvert *v = m_verts;
        for (ulong i = 0; i < m_nVerts; v++, i++)
            v->m_p.x += x;
    }
    // vertex that is still used and lies left of and below the others
    inline int FirstVert()
    {
        s_UWvert b;
        s_UWvert *v = m_verts;
        int r = -1;
        b.m_p.x = 0;
        b.m_p.y = 0;
        for (ulong i = 0; i < m_nVerts; v++, i++) {
            if (v->m_n && ((v->m_p.x < b.m_p.x && v->m_p.y < b.m_p.y) || r == -1)) {
                b = *v;
                r = i;
            }
        }
        return r;
    }

    inline float W() { return m_max.x - m_min.x; }
    inline float H() { return m_max.y - m_min.y; }
    int FitX()
    {
        CalcBounds();
        float sx = m_max.x - m_min.x;
        float sy = m_max.y - m_min.y;
        int fl = 0;
        if (sx > m_30) {
            sx = m_30 / sx;
            fl = 1;
        } else
            sx = 1.0f;
        if (sy > m_30) {
            sy = m_30 / sy;
            fl |= 2;
        } else
            sy = 1.0f;
        if (fl) {
            Scale(sx, sy);
            return 1;
        }
        return 0;
    }

    void InitPatch(s_UWpatch *p); // 0x1011f5a0
    void InitGroup(s_UWpatch *p, s_UWgroup *g); // 0x1011f710
    void FindBorder(); // 0x1011fb00
    void FindEdges(); // 0x1011fc60
    float ShortestEdge(int *out); // 0x1011fe20
    int Stretch(); // 0x1011fed0
    void Align(s_UWedge *e); // 0x1011ff60
    void CalcBounds(); // 0x10120070
    void CalcNormals(); // 0x10120130
    void Transform(c_Matrix *m); // 0x101202b0
    void CalcBoundsRot(float a); // 0x10120390
    void BestRotation(); // 0x10120470
    void Flatten(); // 0x101205c0
    void Scale(float sx, float sy); // 0x101207f0
    int Fit(); // 0x10120830
    void Widen(); // 0x10120bb0
    void SubBounds(float a, ulong *list, ulong *n, s_UWtri *t, s_UWrect *r); // 0x101211a0
    void Grow(ulong vert, ulong group, ulong *list, ulong *n); // 0x10121350
    int TakeTri(ulong vert); // 0x10121520
};

class c_UWmap {
public:
    void (*m_free)(int);        // +0x00
    int m_04;
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    ulong m_n;                  // +0x18
    c_UWisland *m_isl;          // +0x1c
    int m_result;               // +0x20

    c_UWmap() { memset(this, 0, sizeof(*this)); }
    void Release(); // 0x1011f110
    void Init(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b); // 0x1011f1c0
    void Create(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b); // 0x1011f390
    int CreateFit(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b); // 0x1011f3d0
    void Prepare(); // 0x101208d0
    int FindBest(float w, float h, ulong mask); // 0x101209e0
    void Split(); // 0x10120e30
    void Pack(); // 0x101215c0
};


// places the islands on the map: a column for the widest one, then everything that fits below it
// FUNCTION: LOGS 0x10120e30
void c_UWmap::Split()
{
    ulong i;
    c_UWisland *p = m_isl;
    for (i = 0; i < m_n; p++, i++) {
        if ((p->m_flags & 2) && p->m_nTris == 1)
            p->Widen();
        p->CalcBounds();
        p->Move(-p->m_min.x, -p->m_min.y);
        p->CalcBounds();
    }
    p = m_isl;
    float x = 0;
    for (i = 0; i < m_n; p++, i++)
        p->m_flags &= ~8;
    while (1) {
        float best = 0.0f;
        int k = -1;
        p = m_isl;
        for (i = 0; i < m_n; p++, i++) {
            if ((p->m_flags & 2) && !(p->m_flags & 0xc) && (k == -1 || p->H() > best)) {
                k = i;
                best = p->H();
            }
        }
        if (k == -1)
            break;
        c_UWisland *q = &m_isl[k];
        float w = q->W();
        q->m_flags |= 8;
        if ((float)(x + m_h) + w < m_w) {
            q->MoveX((float)(x + m_h));
            q->m_flags |= 4;
            float y = 0;
            while (1) {
                y = q->H() + m_h + y;
                float h = m_w - y;
                p = m_isl;
                for (i = 0; i < m_n; p++, i++)
                    p->m_flags &= ~0x10;
                k = FindBest(w + 0.5f, h, 0x14);
                if (k == -1)
                    break;
                q = &m_isl[k];
                q->m_flags |= 0x10;
                q->Move(x + m_h, y);
                q->m_flags |= 4;
            }
            x = w + m_h + x;
        }
    }
    p = m_isl;
    for (i = 0; i < m_n; p++, i++) {
        if (p->m_flags & 4) {
            s_UWtri *t = p->m_tris;
            for (ulong j = 0; j < p->m_nTris; t++, j++) {
                s_UWpatch *a = t->m_patch;
                m_free(a->m_fc);
                a->m_group = 0;
                a->m_uv[0] = p->m_verts[t->m_idx[0]].m_p.x;
                a->m_uv[1] = p->m_verts[t->m_idx[0]].m_p.y;
                a->m_du1 = p->m_verts[t->m_idx[1]].m_p.x - p->m_verts[t->m_idx[0]].m_p.x;
                a->m_dv1 = p->m_verts[t->m_idx[1]].m_p.y - p->m_verts[t->m_idx[0]].m_p.y;
                a->m_du2 = p->m_verts[t->m_idx[2]].m_p.x - p->m_verts[t->m_idx[0]].m_p.x;
                a->m_dv2 = p->m_verts[t->m_idx[2]].m_p.y - p->m_verts[t->m_idx[0]].m_p.y;
                a->m_uv[0] += 1.0f;
                a->m_uv[1] += 1.0f;
            }
        }
    }
}

// splits every island into groups of triangles that fit the map size
// FUNCTION: LOGS 0x101215c0
void c_UWmap::Pack()
{
    c_UWisland *p = m_isl;
    for (ulong i = 0; i < m_n; p++, i++) {
        ulong j, n;
        ulong *list = new ulong[p->m_nTris];
        if (p->m_nEdges) {
            int e;
            float s = p->ShortestEdge(&e);
            if (s < p->m_3c)
                p->Scl1(p->m_3c / s);
        }
        s_UWvert *v = p->m_verts;
        for (j = 0; j < p->m_nVerts; v++, j++) {
            v->m_n = 0;
            s_UWtri *t = p->m_tris;
            for (ulong k = 0; k < p->m_nTris; t++, k++) {
                if (t->m_idx[0] == j || t->m_idx[1] == j || t->m_idx[2] == j)
                    v->m_n++;
            }
        }
        s_UWtri *t = p->m_tris;
        for (j = 0; j < p->m_nTris; t++, j++)
            t->m_flags &= ~1;
        int k = p->FirstVert();
        ulong group = 0;
        while (k != -1) {
            n = 0;
            p->Grow(k, group, list, &n);
            if (n == 0) {
                list[0] = p->TakeTri(k);
                if (list[0] == 0xffffffff)
                    MessageBoxA(0, "virtual_group[0] == 0xffffffff", "Possible error", 0);
                else {
                    p->m_tris[list[0]].m_flags |= 1;
                    p->m_tris[list[0]].m_patch->m_group = group;
                }
                n++;
            }
            group++;
            k = p->FirstVert();
        }
        p->Fit();
        p->CalcBounds();
        p->Move(-p->m_min.x, -p->m_min.y);
        p->CalcBounds();
        delete list;
    }
}
