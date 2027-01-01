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
    void SubBounds(float a, ulong *list, ulong *n, s_UWtri *t, s_UWrect *r); // 0x101211a0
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


static inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static inline c_Vector3 CrossUp(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = a.y * 1.0f - a.z * 0.0f;
    r.y = a.z * 0.0f - a.x * 1.0f;
    r.z = a.x * 0.0f - a.y * 0.0f;
    return r;
}

static inline float DotUp(c_Vector3 a)
{
    return a.z;
}
static inline c_Vector3 Vec(float x, float y, float z)
{
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}
static inline c_Vector3 CrossV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void QuatAxis(s_UWquat *q, const c_Vector3 &v, float a)
{
    float k = 1.0f / (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z) * (float)sin(a);
    q->x = v.x * k;
    q->y = v.y * k;
    q->z = v.z * k;
    q->w = (float)cos(a);
}

static inline void NormV(c_Vector3 &v, float l2)
{
    float l = (float)sqrt(l2);
    if (l > 0.0f) {
        l = 1.0f / l;
        v.x *= l;
        v.y *= l;
        v.z *= l;
    }
}

static __forceinline c_Vector3 CrossVal(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}
static __forceinline float DotVal(c_Vector3 a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x101205c0
void c_UWisland::Flatten()
{
    c_Matrix m;
    s_UWquat q;
    c_Vector3 up;
    float l2;
    ulong i;
    up.x = 0.0f;
    CalcNormals();
    up.y = 0.0f;
    up.z = 1.0f;
    float z = DotVal(m_normal, up);
    if (z != 1.0f && z != -1.0f) {
        float a = (z < 0.0f) ? (float)acos(-z) + 3.141592f : (float)acos(-z);
        c_Vector3 v = CrossVal(m_normal, up);
        l2 = v.x * v.x + v.y * v.y + v.z * v.z;
        if (l2 < 0.001f) {
            memset(&m, 0, sizeof(m));
            m.m[3][3] = 1.0f;
            m.m[2][2] = 1.0f;
            m.m[1][1] = 1.0f;
            m.m[0][0] = 1.0f;
        } else {
            NormV(v, l2);
            QuatAxis(&q, v, a * 0.5f);
            LOG_1008cfd0(&q, &m);
        }
        Transform(&m);
        return;
    }
    s_UWvert *v = m_verts;
    for (i = 0; i < m_nVerts; v++, i++) {
        v->m_p.z = 0;
        v->m_p.x *= z;
    }
    for (i = 0; i < m_nTris; i++)
        m_tris[i].m_normal.Set(0, 0, 1.0f);
}

int LOG_10120a80(c_Vector3 *v, c_Vector3 *a, c_Vector3 *b, float l, float l1, float l2, float lim); // 0x10120a80

// FUNCTION: LOGS 0x10120bb0
void c_UWisland::Widen()
{
    if (m_nTris != 1)
        return;
    c_Vector3 a = m_verts[m_tris->m_idx[0]].m_p;
    c_Vector3 b = m_verts[m_tris->m_idx[1]].m_p;
    c_Vector3 c = m_verts[m_tris->m_idx[2]].m_p;
    c_Vector3 e0 = c - b;
    c_Vector3 e1 = c - a;
    c_Vector3 e2 = b - a;
    float l0 = (float)sqrt(e0.x * e0.x + e0.y * e0.y + e0.z * e0.z);
    float l1 = (float)sqrt(e1.x * e1.x + e1.y * e1.y + e1.z * e1.z);
    float l2 = (float)sqrt(e2.x * e2.x + e2.y * e2.y + e2.z * e2.z);
    int r = 0;
    float lim = m_3c * 0.004f;
    if (l0 < l1 && l0 < l2)
        r = LOG_10120a80(&a, &b, &c, l0, l1, l2, lim);
    else if (l1 < l0 && l1 < l2)
        r = LOG_10120a80(&b, &c, &a, l1, l2, l0, lim);
    if (l2 < l0 && l2 < l1)
        r |= LOG_10120a80(&c, &a, &b, l2, l0, l1, lim);
    if (r) {
        m_verts[m_tris->m_idx[0]].m_p = a;
        m_verts[m_tris->m_idx[1]].m_p = b;
        m_verts[m_tris->m_idx[2]].m_p = c;
        CalcBounds();
    }
}

// FUNCTION: LOGS 0x101211a0
void c_UWisland::SubBounds(float a, ulong *list, ulong *n, s_UWtri *t, s_UWrect *r)
{
    float s = (float)sin(a);
    float c = (float)cos(a);
    m_min.z = 0;
    m_max.z = 0;
    int first = 1;
    ulong j;
    for (ulong i = 0; i < *n; i++) {
        for (j = 0; j < 3; j++) {
            s_UWvert *v = &m_verts[m_tris[list[i]].m_idx[j]];
            float x = v->m_p.x * c - v->m_p.y * s;
            float y = v->m_p.y * c + v->m_p.x * s;
            if (first) {
                r->m_x1 = r->m_x0 = x;
                r->m_y1 = r->m_y0 = y;
                first = 0;
            } else {
                if (x < r->m_x0)
                    r->m_x0 = x;
                else if (x > r->m_x1)
                    r->m_x1 = x;
                if (y < r->m_y0)
                    r->m_y0 = y;
                else if (y > r->m_y1)
                    r->m_y1 = y;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        s_UWvert *v = &m_verts[t->m_idx[j]];
        float x = v->m_p.x * c - v->m_p.y * s;
        float y = v->m_p.y * c;
        y += v->m_p.x * s;
        if (first) {
            r->m_x1 = r->m_x0 = x;
            r->m_y1 = r->m_y0 = y;
            first = 0;
        } else {
            if (x < r->m_x0)
                r->m_x0 = x;
            else if (x > r->m_x1)
                r->m_x1 = x;
            if (y < r->m_y0)
                r->m_y0 = y;
            else if (y > r->m_y1)
                r->m_y1 = y;
        }
    }
}

// FUNCTION: LOGS 0x10121350
void c_UWisland::Grow(ulong vert, ulong group, ulong *list, ulong *n)
{
    s_UWtri *t = m_tris;
    for (ulong i = 0; i < m_nTris; t++, i++) {
        if ((t->m_idx[0] == vert || t->m_idx[1] == vert || t->m_idx[2] == vert) && !(t->m_flags & 1)) {
            s_UWrect r, br;
            float best = -1.0f;
            for (float a = -1.5707964f; a < 1.5707964f; a += 0.031415928f) {
                SubBounds(a, list, n, t, &r);
                float w = r.m_x1 - r.m_x0;
                if (best < 0.0f || w > best) {
                    best = w;
                    br = r;
                }
                float h = r.m_y1 - r.m_y0;
                if (h > best) {
                    best = h;
                    br = r;
                }
            }
            float w = br.m_x1 - br.m_x0;
            float h = br.m_y1 - br.m_y0;
            if (w < h)
                w = h;
            if (w < m_30) {
                list[*n] = i;
                (*n)++;
                t->m_flags |= 1;
                t->m_patch->m_group = group;
                for (ulong j = 0; j < 3; j++) {
                    m_verts[t->m_idx[j]].m_n--;
                    if (t->m_idx[j] != vert && m_verts[t->m_idx[j]].m_n)
                        Grow(t->m_idx[j], group, list, n);
                }
            }
        }
    }
}

// FUNCTION: LOGS 0x10121520
int c_UWisland::TakeTri(ulong vert)
{
    s_UWtri *t = m_tris;
    for (ulong i = 0; i < m_nTris; t++, i++) {
        if ((t->m_idx[0] == vert || t->m_idx[1] == vert || t->m_idx[2] == vert) && !(t->m_flags & 1)) {
            for (ulong j = 0; j < 3; j++) {
                if (m_verts[t->m_idx[j]].m_n == 0)
                    MessageBoxA(0, "GetTriangleOfVertex - triangle_nr == 0", "Posible error", 0);
                m_verts[t->m_idx[j]].m_n--;
            }
            return i;
        }
    }
    return -1;
}
