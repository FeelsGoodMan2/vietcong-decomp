// logs.dll: lightmap unwrap (c_LogUvMesh: vertices, triangles, bounds) and helpers.
#include <math.h>
#include <string.h>

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
};

struct s_LogTri {
    int v[3];
};

struct s_LogEdge {
    int v[2];
};

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    s_LogV3 *m_verts;           // +0x04
    int m_triN;                 // +0x08
    s_LogTri *m_tris;           // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    s_LogV3 *m_nrms;            // +0x18
    int m_edgeN;                // +0x1c
    s_LogEdge *m_edges;         // +0x20
    s_LogV3 m_min;              // +0x24
    s_LogV3 m_max;              // +0x30
    float m_area;               // +0x3c
    c_LogUvMesh *m_next;        // +0x40
    int m_44;                   // +0x44
    c_LogUvMesh(c_LogUvMesh &src); // 0x1004a350
    ~c_LogUvMesh() { Release(); }
    void Release(); // 0x1004b390
    int RotBounds(float s, float c); // 0x1004ae00
    int Bounds(); // 0x1004aec0
    int Area(); // 0x1004af60
    void FitScale(float max, float unused); // 0x1004b070
    int FitRotate(float max); // 0x1004b1c0
    float ShortestEdge(int *idx); // 0x1004d5e0
};

// FUNCTION: LOGS 0x1004a350
c_LogUvMesh::c_LogUvMesh(c_LogUvMesh &src)
{
    memset(this, 0, sizeof(*this));
    m_vertN = src.m_vertN;
    if (src.m_verts) {
        m_verts = new s_LogV3[m_vertN];
        memcpy(m_verts, src.m_verts, m_vertN * sizeof(s_LogV3));
    }
    m_triN = src.m_triN;
    if (src.m_tris) {
        m_tris = new s_LogTri[m_triN];
        memcpy(m_tris, src.m_tris, m_triN * sizeof(s_LogTri));
    }
    if (src.m_triIds) {
        m_triIds = new int[m_triN];
        memcpy(m_triIds, src.m_triIds, m_triN * sizeof(int));
    }
    m_nrmN = src.m_nrmN;
    if (src.m_nrms) {
        m_nrms = (s_LogV3 *)new s_LogTri[m_nrmN];
        memcpy(m_nrms, src.m_nrms, m_nrmN * sizeof(s_LogV3));
    }
    m_edgeN = src.m_edgeN;
    if (src.m_edges) {
        m_edges = new s_LogEdge[src.m_edgeN];
        memcpy(m_edges, src.m_edges, src.m_edgeN * sizeof(s_LogEdge));
    }
    m_min = src.m_min;
    m_max = src.m_max;
    m_area = src.m_area;
    m_next = 0;
    m_44 = 0;
}

// FUNCTION: LOGS 0x1004ae00
int c_LogUvMesh::RotBounds(float s, float c)
{
    int i;
    int first = 1;
    s_LogV3 *v = m_verts;
    for (i = 0; i < m_vertN; i++, v++) {
        float x = v->x * s - v->y * c;
        float y = v->x * c + v->y * s;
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
    return 0;
}

// FUNCTION: LOGS 0x1004aec0
int c_LogUvMesh::Bounds()
{
    int i;
    m_min = m_verts[0];
    m_max = m_verts[0];
    for (i = 1; i < m_vertN; i++) {
        s_LogV3 *v = &m_verts[i];
        if (v->x < m_min.x)
            m_min.x = v->x;
        else if (v->x > m_max.x)
            m_max.x = v->x;
        if (v->y < m_min.y)
            m_min.y = v->y;
        else if (v->y > m_max.y)
            m_max.y = v->y;
    }
    return 0;
}

static inline s_LogV3 Sub(s_LogV3 &a, s_LogV3 b)
{
    s_LogV3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float TriArea(s_LogV3 *v, s_LogTri *t)
{
    s_LogV3 a = Sub(v[t->v[1]], v[t->v[0]]);
    s_LogV3 b = Sub(v[t->v[2]], v[t->v[0]]);
    s_LogV3 n;
    n.x = a.y * b.z - a.z * b.y;
    n.y = a.z * b.x - a.x * b.z;
    n.z = a.x * b.y - a.y * b.x;
    return (float)sqrt(n.x * n.x + n.y * n.y + n.z * n.z) * 0.5f;
}

// FUNCTION: LOGS 0x1004af60
int c_LogUvMesh::Area()
{
    int i;
    m_area = 0;
    for (i = 0; i < m_triN; i++)
        m_area += TriArea(m_verts, &m_tris[i]);
    return 0;
}

// STUB: LOGS 0x1004b070 one byte: base and index of a lea swapped
void c_LogUvMesh::FitScale(float max, float unused)
{
    float best = -1.0f;
    float a;
    int i;
    for (a = -1.57079637f; a < 1.57079637f; a += 0.157079637f) {
        RotBounds(cosf(-a), sinf(-a));
        float d = m_max.x - m_min.x;
        if (best < 0.0f || d < best)
            best = d;
        d = m_max.y - m_min.y;
        if (d < best)
            best = d;
    }
    if (best < max && fabs(best - max) > 0.0001) {
        max = max / best;
        for (i = 0; i < m_vertN; i++) {
            m_verts[i].x *= max;
            m_verts[i].y *= max;
        }
    }
}

// STUB: LOGS 0x1004b1c0 mov ecx,esi before fcos; operand order
int c_LogUvMesh::FitRotate(float max)
{
    float best = -1.0f;
    float a, bestA, s, c;
    int i;
    int axis;
    s_LogV3 *v;
    for (a = -1.57079637f, axis = 0; a < 1.57079637f; a += 0.157079637f) {
        float r = -a;
        RotBounds((float)cos(r), (float)sin(r));
        float d = m_max.x - m_min.x;
        if (best < 0.0f || d < best) {
            best = d;
            bestA = a;
            axis = 1;
        }
        d = m_max.y - m_min.y;
        if (d < best) {
            best = d;
            bestA = a;
            axis = 2;
        }
    }
    if (best < max && fabs(best - max) > 0.0001) {
        v = m_verts;
        best = max / best;
        c = (float)cos(-bestA);
        s = (float)sin(-bestA);
        switch (axis) {
        case 1:
            for (i = 0; i < m_vertN; i++, v++) {
                float y = v->y * c + v->x * s;
                float x = (v->x * c - v->y * s) * best;
                v->x *= x;
                v->y *= y;
            }
            break;
        case 2:
            for (i = 0; i < m_vertN; i++, v++) {
                float y = (v->y * c + v->x * s) * best;
                float x = v->x * c - v->y * s;
                v->x *= x;
                v->y *= y;
            }
            break;
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1004b390
void c_LogUvMesh::Release()
{
    m_vertN = 0;
    if (m_verts) {
        delete[] m_verts;
        m_verts = 0;
    }
    m_triN = 0;
    if (m_tris) {
        delete[] m_tris;
        m_tris = 0;
    }
    if (m_triIds) {
        delete[] m_triIds;
        m_triIds = 0;
    }
    m_nrmN = 0;
    if (m_nrms) {
        delete[] m_nrms;
        m_nrms = 0;
    }
    m_edgeN = 0;
    if (m_edges) {
        delete[] m_edges;
        m_edges = 0;
    }
    m_next = 0;
    m_44 = 0;
}

class c_LogUvMeshList {
public:
    c_LogUvMesh *m_first;       // +0x00
    void Clear(); // 0x1004b410
};

// FUNCTION: LOGS 0x1004b410
void c_LogUvMeshList::Clear()
{
    c_LogUvMesh *p;
    while ((p = m_first) != 0) {
        m_first = p->m_next;
        delete p;
    }
}

class c_LogUvPacker {
public:
    int M_1004ba60(c_LogUvMeshList *l, c_LogUvMesh *m, int a, int b, void *out, int flags); // 0x1004ba60
    int M_1004b8d0(c_LogUvMeshList *l, void *out); // 0x1004b8d0
};

// FUNCTION: LOGS 0x1004b8d0
int c_LogUvPacker::M_1004b8d0(c_LogUvMeshList *l, void *out)
{
    c_LogUvMesh *best = 0;
    float bestA = 0;
    c_LogUvMesh *p;
    int i;
    for (p = l->m_first; p; p = p->m_next) {
        float a = 0;
        for (i = 0; i < p->m_triN; i++)
            a += TriArea(p->m_verts, &p->m_tris[i]);
        if (a > bestA) {
            bestA = a;
            best = p;
        }
    }
    if (best)
        M_1004ba60(l, best, -1, 0, out, 0x41);
    else
        M_1004ba60(l, l->m_first, -1, 0, out, 0x41);
    return 0;
}

class c_LogMat4 {
public:
    float m[4][4];
    c_LogMat4 &Mul(float *b); // 0x1004c980
    void RotZ(float a); // 0x1004ca10
    void Translate(float x, float y, float z); // 0x1004da30
};

// FUNCTION: LOGS 0x1004c980
c_LogMat4 &c_LogMat4::Mul(float *b)
{
    c_LogMat4 r;
    int i, j, k;
    memset(&r, 0, sizeof(r));
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            for (k = 0; k < 4; k++)
                r.m[i][j] += m[i][k] * b[k * 4 + j];
    return *this = r;
}

// FUNCTION: LOGS 0x1004ca10
void c_LogMat4::RotZ(float a)
{
    memset(this, 0, sizeof(*this));
    m[2][2] = m[3][3] = 1.0f;
    float c = (float)cos(a);
    float s = (float)sin(a);
    m[0][0] = c;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;
}

// FUNCTION: LOGS 0x1004da30
void c_LogMat4::Translate(float x, float y, float z)
{
    memset(this, 0, sizeof(*this));
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
}

struct s_LogUvTri {
    int m_0;                    // +0x00
    s_LogV3 m_v[3];             // +0x04
    s_LogUvTri *m_next;         // +0x28
};

struct s_LogUvEdge {
    int _00[9];
    s_LogUvEdge *m_next;        // +0x24
};

class c_LogUvPage {
public:
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    s_LogUvTri *m_tris;         // +0x0c
    s_LogUvEdge *m_edges;       // +0x10
    int _14[6];
    float m_2c;                 // +0x2c
    c_LogUvPage *m_next;        // +0x30
    int m_34;                   // +0x34
    ~c_LogUvPage() { Release(); }
    void Release()
    {
        m_0 = 0;
        m_4 = 0;
        m_8 = 0;
        while (m_tris) {
            s_LogUvTri *t = m_tris;
            m_tris = t->m_next;
            delete t;
        }
        while (m_edges) {
            s_LogUvEdge *e = m_edges;
            m_edges = e->m_next;
            delete e;
        }
        m_2c = -999.0f;
        m_next = 0;
        m_34 = 0;
    }
    int MinMax(s_LogV3 *a, s_LogV3 *b, s_LogV3 *c, float *min, float *max); // 0x1004ca50
    int Overlap(s_LogV3 *a, s_LogV3 *b, s_LogV3 *c, s_LogV3 *d, s_LogV3 *e, s_LogV3 *f, float eps); // 0x1004cce0
    int Collides(c_LogUvMesh *m, float eps); // 0x1004cb60
};

// FUNCTION: LOGS 0x1004ca50
int c_LogUvPage::MinMax(s_LogV3 *a, s_LogV3 *b, s_LogV3 *c, float *min, float *max)
{
    if (a->x < b->x) {
        if (a->x < c->x)
            min[0] = a->x;
        else
            min[0] = c->x;
    } else {
        if (b->x < c->x)
            min[0] = b->x;
        else
            min[0] = c->x;
    }
    if (a->x > b->x) {
        if (a->x > c->x)
            max[0] = a->x;
        else
            max[0] = c->x;
    } else {
        if (b->x > c->x)
            max[0] = b->x;
        else
            max[0] = c->x;
    }
    if (a->y < b->y) {
        if (a->y < c->y)
            min[1] = a->y;
        else
            min[1] = c->y;
    } else {
        if (b->y < c->y)
            min[1] = b->y;
        else
            min[1] = c->y;
    }
    if (a->y > b->y) {
        if (a->y > c->y)
            max[1] = a->y;
        else
            max[1] = c->y;
    } else {
        if (b->y > c->y)
            max[1] = b->y;
        else
            max[1] = c->y;
    }
    return 0;
}

// FUNCTION: LOGS 0x1004cb60
int c_LogUvPage::Collides(c_LogUvMesh *m, float eps)
{
    s_LogUvTri *t;
    int i;
    float min1[3], max1[3], min2[3], max2[3];
    for (t = m_tris; t; t = t->m_next) {
        for (i = 0; i < m->m_triN; i++) {
            MinMax(&t->m_v[0], &t->m_v[1], &t->m_v[2], min1, max1);
            min1[0] -= eps;
            min1[1] -= eps;
            max1[0] += eps;
            max1[1] += eps;
            MinMax(&m->m_verts[m->m_tris[i].v[0]], &m->m_verts[m->m_tris[i].v[1]], &m->m_verts[m->m_tris[i].v[2]], min2, max2);
            if (!(max1[0] < min2[0]) && !(min1[0] > max1[0]) && !(max1[1] < min2[1]) && !(min1[1] > max1[1])) {
                if (Overlap(&t->m_v[0], &t->m_v[1], &t->m_v[2], &m->m_verts[m->m_tris[i].v[0]],
                            &m->m_verts[m->m_tris[i].v[1]], &m->m_verts[m->m_tris[i].v[2]], eps))
                    return 1;
            }
        }
    }
    return 0;
}

class c_LogUvPageList {
public:
    int m_n;                    // +0x00
    c_LogUvPage *m_first;       // +0x04
    void Clear(); // 0x1004d560
};

// FUNCTION: LOGS 0x1004d560
void c_LogUvPageList::Clear()
{
    c_LogUvPage *p;
    while ((p = m_first) != 0) {
        m_first = p->m_next;
        delete p;
    }
    m_n = 0;
}

// STUB: LOGS 0x1004d5e0 mov ebp,[esi+ecx*4] before the lea
float c_LogUvMesh::ShortestEdge(int *idx)
{
    float best;
    int i;
    int bi = -1;
    int *e = (int *)m_edges;
    for (i = 0; i < m_edgeN; i++) {
        int a = *e++;
        int b = *e++;
        s_LogV3 d = Sub(m_verts[a], m_verts[b]);
        float l = d.x * d.x + d.y * d.y + d.z * d.z;
        if (bi < 0 || l < best) {
            best = l;
            bi = i;
        }
    }
    *idx = bi;
    return (float)sqrt(best);
}

class c_LogVec3 {
public:
    float x, y, z;
    c_LogVec3() {}
    c_LogVec3(float a, float b, float c) { x = a; y = b; z = c; }
    c_LogVec3 operator/(float k); // 0x1004b170
};

// FUNCTION: LOGS 0x1004b170
c_LogVec3 c_LogVec3::operator/(float k)
{
    c_LogVec3 r;
    r.x = x / k;
    r.y = y / k;
    r.z = z / k;
    return r;
}
