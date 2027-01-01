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

// FUNCTION: LOGS 0x1011f110
void c_UWmap::Release()
{
    if (this) {
        for (ulong i = 0; i < m_n; i++)
            m_isl[i].Free();
        delete m_isl;
        delete this;
    }
}

// FUNCTION: LOGS 0x1011f1c0
void c_UWmap::Init(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b)
{
    struct s_UWitem { int m_idx; int _04[3]; };
    int i;
    int used = 0;
    int *tab = new int[n];
    memset(tab, 0, n * sizeof(int));
    for (i = 0; i < ng; i++) {
        s_UWitem *&it = *(s_UWitem **)&g[i].m_items;
        for (int j = 0; j < g[i].m_n; j++) {
            used++;
            tab[it[j].m_idx] = 1;
        }
    }
    m_n = n - used + ng;
    m_isl = new c_UWisland[m_n];
    s_UWpatch *pp = p;
    memset(m_isl, 0, m_n * sizeof(c_UWisland));
    c_UWisland *q = m_isl;
    ulong k1 = 0;
    for (i = 0; i < n; i++) {
        if (!tab[i]) {
            q->InitPatch(pp);
            k1++;
            q++;
        }
        pp++;
    }
    s_UWgroup *gr = g;
    for (i = 0; i < ng; i++) {
        q->InitGroup(p, gr);
        gr++;
        q++;
        k1++;
    }
    delete tab;
    m_w = (float)w - 2.0f;
    m_h = (float)h;
    m_10 = a;
    m_14 = (float)b;
    for (ulong k = 0; k < m_n; k++) {
        m_isl[k].m_owner = this;
        m_isl[k].m_30 = m_w;
        m_isl[k].m_34 = m_h;
        m_isl[k].m_38 = m_10;
        m_isl[k].m_3c = m_14;
    }
    Prepare();
}

// FUNCTION: LOGS 0x1011f390
void c_UWmap::Create(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b)
{
    Init(n, p, w, h, a, g, ng, b);
    Pack();
}

// FUNCTION: LOGS 0x1011f3d0
int c_UWmap::CreateFit(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b)
{
    ulong i;
    Init(n, p, w, h, a, g, ng, b);
    m_result = 0;
    int bad = 0;
    for (i = 0; i < m_n; i++) {
        m_isl[i].BestRotation();
        c_UWisland *q = &m_isl[i];
        if (q->m_nEdges) {
            int k;
            float l = q->ShortestEdge(&k);
            if (l < q->m_3c) {
                float s = q->m_3c / l;
                q->Scale(s, s);
            }
        }
        q = &m_isl[i];
        q->CalcBounds();
        float sx = q->m_max.x - q->m_min.x;
        float sy = q->m_max.y - q->m_min.y;
        int fl = 0;
        if (sx > q->m_30) {
            sx = q->m_30 / sx;
            fl = 1;
        } else
            sx = 1.0f;
        if (sy > q->m_30) {
            sy = q->m_30 / sy;
            fl |= 2;
        } else
            sy = 1.0f;
        if (fl) {
            q->Scale(sx, sy);
            ulong tries = 0;
            do {
                tries++;
                while (m_isl[i].Stretch())
                    ;
                m_isl[i].BestRotation();
                if (!m_isl[i].Fit())
                    break;
            } while (tries <= 20);
        }
        bad |= m_isl[i].m_flags & 2;
    }
    if (bad) {
        m_result = 3;
        Split();
    } else
        m_result = 1;
    if (m_result == 3) {
        for (i = 0; i < m_n; i++) {
            if ((m_isl[i].m_flags & 2) && !(m_isl[i].m_flags & 4)) {
                m_result = 2;
                break;
            }
        }
    }
out:
    return m_result;
}

// FUNCTION: LOGS 0x1011f5a0
void c_UWisland::InitPatch(s_UWpatch *p)
{
    m_nTris = 1;
    m_tris = new s_UWtri;
    m_tris->m_idx[0] = 0;
    m_tris->m_idx[1] = 1;
    m_tris->m_idx[2] = 2;
    m_tris->m_adj[0] = -1;
    m_tris->m_adj[1] = -1;
    m_tris->m_adj[2] = -1;
    m_nVerts = 3;
    m_verts = new s_UWvert[3];
    m_verts[0].m_p = p->m_pos;
    m_verts[1].m_p = p->m_pos + p->m_e1;
    m_verts[2].m_p = p->m_pos + p->m_e2;
    m_tris->m_patch = p;
}

// FUNCTION: LOGS 0x1011f6d0
int LOG_1011f6d0(c_Vector3 *a, c_Vector3 *b)
{
    return (float)(fabs(a->x - b->x) + fabs(a->y - b->y) + fabs(a->z - b->z)) < 0.0001f;
}

static inline ulong Mod3(ulong i)
{
    while (i > 2)
        i -= 3;
    return i;
}

static inline int EdgeFind(s_UWedge *e, ulong n, ulong a, ulong b)
{
    for (ulong k = 0; k < n; e++, k++) {
        if ((e->m_a == a && e->m_b == b) || (e->m_a == b && e->m_b == a))
            return 1;
    }
    return 0;
}
static inline ulong EdgeAdd(s_UWedge *e, ulong n, ulong a, ulong b)
{
    if (EdgeFind(e, n, a, b))
        return n;
    e[n].m_a = a;
    e[n].m_b = b;
    return n + 1;
}
static inline void EdgeAdd2(s_UWedge *e, ulong &n, ulong a, ulong b)
{
    if (EdgeFind(e, n, a, b))
        return;
    e[n].m_a = a;
    e[n].m_b = b;
    n++;
}

// FUNCTION: LOGS 0x1011fb00
void c_UWisland::FindBorder()
{
    ulong n = 0;
    if (!m_nTris)
        return;
    s_UWedge *e = new s_UWedge[m_nTris * 3];
    s_UWtri *t = m_tris;
    for (ulong i = 0; i < m_nTris; t++, i++) {
        for (ulong j = 0; j < 3; j++) {
            if (t->m_adj[j] == -1) {
                ulong b = j + 1, a = j;
                while (b > 2)
                    b -= 3;
                while (a > 2)
                    a -= 3;
                b = t->m_idx[b];
                a = t->m_idx[a];
                s_UWedge *x = e;
                for (ulong k = 0; k < n; x++, k++) {
                    if ((x->m_a == a && x->m_b == b) || (x->m_a == b && x->m_b == a))
                        goto found;
                }
                e[n].m_a = a;
                e[n].m_b = b;
                n++;
            found:;
            }
        }
    }
    if (n) {
        m_border = new s_UWedge[n];
        memcpy(m_border, e, n * sizeof(s_UWedge));
        m_nBorder = n;
    }
    delete e;
}

// FUNCTION: LOGS 0x1011fc60
void c_UWisland::FindEdges()
{
    ulong n = 0;
    if (!m_nTris)
        return;
    s_UWedge *e = new s_UWedge[m_nTris * 3];
    s_UWtri *t = m_tris;
    for (ulong i = 0; i < m_nTris; t++, i++) {
        ulong adj = 0;
        int last = 0;
        if (m_nTris > 2) {
            if (t->m_adj[0] != -1) {
                adj++;
                last = 1;
            }
            if (t->m_adj[1] != -1) {
                adj++;
                last = 2;
            }
            if (t->m_adj[2] != -1) {
                adj++;
                last = 3;
            }
            if (adj >= 2)
                continue;
        }
        if (last != 1)
            n = EdgeAdd(e, n, t->m_idx[0], t->m_idx[1]);
        if (last != 2)
            n = EdgeAdd(e, n, t->m_idx[1], t->m_idx[2]);
        if (last != 3)
            n = EdgeAdd(e, n, t->m_idx[2], t->m_idx[0]);
    }
    if (n) {
        m_edges = new s_UWedge[n];
        memcpy(m_edges, e, n * sizeof(s_UWedge));
        m_nEdges = n;
    }
    delete e;
}

// FUNCTION: LOGS 0x10120130
void c_UWisland::CalcNormals()
{
    s_UWtri *t = m_tris;
    m_normal.Set(0, 0, 0);
    for (ulong i = 0; i < m_nTris; t++, i++) {
        c_Vector3 *a = &m_verts[t->m_idx[0]].m_p;
        c_Vector3 *b = &m_verts[t->m_idx[1]].m_p;
        c_Vector3 *c = &m_verts[t->m_idx[2]].m_p;
        c_Vector3 e1 = *b - *a;
        t->m_normal = e1.Cross(*c - *a);
        t->m_normal.Normalize();
        float n = (float)i;
        m_normal.x = Avg(m_normal.x, t->m_normal.x, n, n + 1.0f);
        m_normal.y = Avg(m_normal.y, t->m_normal.y, n, n + 1.0f);
        m_normal.z = Avg(m_normal.z, t->m_normal.z, n, n + 1.0f);
    }
}

// FUNCTION: LOGS 0x101207f0
void c_UWisland::Scale(float sx, float sy)
{
    Scl(sx, sy);
}

// FUNCTION: LOGS 0x10120830
int c_UWisland::Fit()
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
        Scl(sx, sy);
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x101208d0
void c_UWmap::Prepare()
{
    for (ulong i = 0; i < m_n; i++) {
        m_isl[i].FindEdges();
        m_isl[i].FindBorder();
        m_isl[i].Flatten();
        m_isl[i].CalcBounds();
        float y = -m_isl[i].m_min.y - (m_isl[i].m_max.y - m_isl[i].m_min.y) * 0.5f;
        float x = -m_isl[i].m_min.x - (m_isl[i].m_max.x - m_isl[i].m_min.x) * 0.5f;
        m_isl[i].Move(x, y);
        m_isl[i].CalcBounds();
        m_isl[i].Scl(m_10, m_10);
    }
}

// FUNCTION: LOGS 0x101209e0
int c_UWmap::FindBest(float w, float h, ulong mask)
{
    int best = -1;
    float bd = 0;
    c_UWisland *q = m_isl;
    ulong n = m_n;
    for (ulong i = 0; i < n; q++, i++) {
        if (q->m_flags & mask)
            continue;
        float iw = q->m_max.x - q->m_min.x;
        if (iw > w)
            continue;
        float ih = q->m_max.y - q->m_min.y;
        if (ih > h)
            continue;
        float d = (float)fabs(iw - w) + (float)fabs(ih - h);
        if (best == -1 || d < bd) {
            bd = d;
            best = i;
        }
    }
    return best;
}
