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
    int _5c[41];
    ulong m_group;              // +0x100
    int _104[25];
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
    void SubBounds(float a, ulong *n, ulong *list, s_UWtri *t, s_UWrect *r); // 0x101211a0
    void Grow(ulong vert, ulong group, ulong *list, ulong *n); // 0x10121350
    int TakeTri(ulong vert); // 0x10121520
};

class c_UWmap {
public:
    int m_00[2];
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

static inline c_Vector3 UW_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: LOGS 0x1011fe20
float c_UWisland::ShortestEdge(int *out)
{
    float best;
    int bi = -1;
    s_UWedge *e = m_edges;
    for (ulong i = 0; i < m_nEdges; i++) {
        s_UWvert *v1 = &m_verts[e->m_a];
        s_UWvert *v2 = &m_verts[e->m_b];
        e++;
        c_Vector3 d = UW_Sub(v1->m_p, v2->m_p);
        float l = d.x * d.x + d.y * d.y + d.z * d.z;
        if (bi < 0 || l < best) {
            best = l;
            bi = i;
        }
    }
    *out = bi;
    return (float)sqrt(best);
}

// FUNCTION: LOGS 0x1011fed0
int c_UWisland::Stretch()
{
    int k;
    if (!m_nEdges)
        return 0;
    float l = ShortestEdge(&k);
    if (l >= m_3c)
        return 0;
    Align(&m_edges[k]);
    float s = m_3c / l;
    s_UWvert *v = m_verts;
    for (ulong i = 0; i < m_nVerts; v++, i++) {
        v->m_p.x *= s;
        v->m_p.z = 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x1011ff60
void c_UWisland::Align(s_UWedge *e)
{
    float ang;
    s_UWvert *v = m_verts;
    c_Vector3 a = v[e->m_a].m_p;
    c_Vector3 b = v[e->m_b].m_p;
    if ((float)fabs(a.x - b.x) > 0.0001f) {
        if (a.x > b.x) {
            a = v[e->m_b].m_p;
            b = v[e->m_a].m_p;
        }
        ang = (float)atan((b.y - a.y) / (b.x - a.x));
    } else
        ang = 1.5707964f;
    float s = (float)sin(-ang);
    float c = (float)cos(-ang);
    s_UWvert *q = m_verts;
    for (ulong i = 0; i < m_nVerts; q++, i++) {
        float y = q->m_p.x * s + q->m_p.y * c;
        float x = q->m_p.x * c - q->m_p.y * s;
        q->m_p.x = x;
        q->m_p.y = y;
    }
}

// FUNCTION: LOGS 0x10120070
void c_UWisland::CalcBounds()
{
    m_max = m_verts[0].m_p;
    m_min = m_verts[0].m_p;
    s_UWvert *v = &m_verts[1];
    for (ulong i = 1; i < m_nVerts; v++, i++) {
        if (v->m_p.x < m_min.x)
            m_min.x = v->m_p.x;
        else if (v->m_p.x > m_max.x)
            m_max.x = v->m_p.x;
        if (v->m_p.y < m_min.y)
            m_min.y = v->m_p.y;
        else if (v->m_p.y > m_max.y)
            m_max.y = v->m_p.y;
    }
    if ((m_max.x - m_min.x) / (m_max.y - m_min.y) < 0.1f)
        m_flags |= 2;
    else
        m_flags &= ~2;
}

// FUNCTION: LOGS 0x101202b0
void c_UWisland::Transform(c_Matrix *m)
{
    float m00 = m->m[0][0];
    float m10 = m->m[1][0];
    float m20 = m->m[2][0];
    float m01 = m->m[0][1];
    float m11 = m->m[1][1];
    float m21 = m->m[2][1];
    float m30 = m->m[3][0];
    float m31 = m->m[3][1];
    ulong i;
    m_normal.Set(0, 0, 1.0f);
    s_UWvert *v = m_verts;
    for (i = 0; i < m_nVerts; v++, i++) {
        float w = v->m_p.z * m21 + v->m_p.x * m01 + v->m_p.y * m11 + m31;
        float y = w;
        float x = v->m_p.x * m00 + v->m_p.y * m10 + v->m_p.z * m20 + m30;
        v->m_p.x = x;
        v->m_p.y = y;
        v->m_p.z = 0;
    }
    for (i = 0; i < m_nTris; i++)
        (m_tris + i)->m_normal.Set(0, 0, 1.0f);
}

// FUNCTION: LOGS 0x10120390
void c_UWisland::CalcBoundsRot(float a)
{
    float s = (float)sin(a);
    float c = (float)cos(a);
    s_UWvert *v = m_verts;
    m_min.z = 0;
    m_max.z = 0;
    int first = 1;
    for (ulong i = 0; i < m_nVerts; v++, i++) {
        float x = v->m_p.x * c - v->m_p.y * s;
        float y = v->m_p.y * c + v->m_p.x * s;
        if (first) {
            m_max.x = m_min.x = x;
            m_max.y = m_min.y = y;
            first = 0;
        } else {
            if (x < m_min.x)
                m_min.x = x;
            else if (x > m_max.x)
                m_max.x = x;
            if (y < m_min.y)
                m_min.y = y;
            else if (y > m_max.y)
                m_max.y = y;
        }
    }
}

// FUNCTION: LOGS 0x10120470
void c_UWisland::BestRotation()
{
    float bw, bh, ang;
    float best = -1.0f;
    for (float a = -1.5707964f; a < 1.5707964f; a += 0.031415928f) {
        CalcBoundsRot(a);
        float w = m_max.x - m_min.x;
        if (best < 0.0f || m_max.x - m_min.x < best) {
            bw = w;
            bh = m_max.y - m_min.y;
            best = m_max.x - m_min.x;
            ang = a;
        }
        float h = m_max.y - m_min.y;
        if (h < best) {
            bw = w;
            bh = m_max.y - m_min.y;
            best = h;
            ang = a;
        }
    }
    if (bw > bh) {
        if (ang < 0.0f)
            ang -= 1.5707964f;
        else
            ang += 1.5707964f;
    }
    Rot(ang);
}

