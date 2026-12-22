// logs.dll: COM_SphTree, an octree over records that contain a bounding sphere.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    float x, y, z;              // +0x00
    float r;                    // +0x0c
};

struct s_OctBound {
    float m_x0, m_y0, m_z0;     // +0x00
    float m_x1, m_y1, m_z1;     // +0x0c
};

struct s_OctNode {
    unsigned char m_n;          // +0x00 children
    s_sphere m_s;               // +0x04
    ulong m_nItems;             // +0x14
    ulong *m_items;             // +0x18
    s_OctNode **m_child;        // +0x1c
};

extern HANDLE g_110cb9f0;

ulong CALC_InterLineSphere(c_Vector3 &a, c_Vector3 &b, s_sphere *s, float *t); // 0x10027aa0

class c_OctTree {
public:
    s_OctNode *m_root;          // +0x00
    ulong *m_items;             // +0x04
    int m_08;                   // +0x08
    ulong m_nItems;             // +0x0c
    int m_10;                   // +0x10
    int *m_used;                // +0x14
    char *m_data;               // +0x18
    ulong m_stride;             // +0x1c
    ulong m_ofs;                // +0x20
    s_sphere *m_sph;            // +0x24
    ulong *m_out;               // +0x28
    ulong m_max;                // +0x2c
    ulong m_n;                  // +0x30
    c_Vector3 *m_a;             // +0x34
    c_Vector3 *m_b;             // +0x38

    c_OctTree()
    {
        m_root = 0;
        m_10 = 0;
        m_used = 0;
        m_sph = 0;
        m_out = 0;
        m_max = 0;
        m_n = 0;
        m_a = 0;
        m_b = 0;
        m_items = 0;
        m_08 = 0;
        m_nItems = 0;
        m_data = 0;
        m_stride = 0;
        m_ofs = 0;
    }
    inline ~c_OctTree() { Release(); }
    inline void Release()
    {
        FreeNode(m_root);
        if (m_items) {
            HeapFree(g_110cb9f0, 0, m_items);
            m_items = 0;
        }
    }

    s_sphere *GetSph(ulong i) { return (s_sphere *)(m_ofs + i); }
    s_sphere *GetSph2(ulong i) { return (s_sphere *)((char *)i + m_ofs); }
    int Filter(ulong *in, ulong n, s_OctBound *b, ulong **out, ulong *nOut); // 0x1011e0b0
    void *Build(char *data, ulong stride, ulong ofs, ulong n); // 0x1011e210
    float CalcBound(char *data, ulong stride, ulong ofs, ulong n, s_OctBound *b); // 0x1011e370
    s_OctNode *BuildNode(ulong *in, ulong n, s_OctBound *b); // 0x1011e4e0
    void Optimize(s_OctNode **p); // 0x1011e8e0
    int Collide(s_sphere *s, ulong *out, ulong *n); // 0x1011e990
    int CollideNode(s_OctNode *p); // 0x1011ea90
    int Collide(c_Vector3 *a, c_Vector3 *b, ulong *out, ulong *n); // 0x1011eb80
    int CollideNodeLine(s_OctNode *p); // 0x1011ed70
    void FreeNode(s_OctNode *p); // 0x1011ef60
    void Clear(); // 0x1011efe0
};

// FUNCTION: LOGS 0x1011e0b0
int c_OctTree::Filter(ulong *in, ulong n, s_OctBound *b, ulong **out, ulong *nOut)
{
    ulong *res = 0;
    ulong cnt = 0;
    ulong *tmp = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
    if (!tmp)
        return 0;
    ulong i;
    for (i = 0; i < n; i++) {
        s_sphere *s = (s_sphere *)(m_data + m_stride * in[i] + m_ofs);
        if (s->x - s->r >= b->m_x0 && s->x + s->r <= b->m_x1 &&
            s->y - s->r >= b->m_y0 && s->y + s->r <= b->m_y1 &&
            s->z - s->r >= b->m_z0 && s->z + s->r <= b->m_z1)
            tmp[cnt++] = in[i];
    }
    if (cnt)
        res = (ulong *)HeapAlloc(g_110cb9f0, 0, cnt * 4);
    for (i = 0; i < cnt; i++)
        res[i] = tmp[i];
    HeapFree(g_110cb9f0, 0, tmp);
    *out = res;
    *nOut = cnt;
    return cnt != 0;
}

// FUNCTION: LOGS 0x1011e210
void *c_OctTree::Build(char *data, ulong stride, ulong ofs, ulong n)
{
    s_OctBound b;
    float s = CalcBound(data, stride, ofs, n, &b);
    m_data = data;
    m_stride = stride;
    m_ofs = ofs;
    b.m_x1 = b.m_x0 + s;
    b.m_y1 = b.m_y0 + s;
    b.m_z1 = b.m_z0 + s;
    b.m_x0 -= 0.01f;
    b.m_y0 -= 0.01f;
    b.m_z0 -= 0.01f;
    b.m_x1 += 0.01f;
    b.m_y1 += 0.01f;
    b.m_z1 += 0.01f;
    ulong *idx = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
    if (!idx)
        return 0;
    for (ulong i = 0; i < n; i++)
        idx[i] = i;
    m_used = (int *)HeapAlloc(g_110cb9f0, 0, n * 4);
    if (!m_used)
        return 0;
    memset(m_used, 0, n * 4);
    m_root = BuildNode(idx, n, &b);
    Optimize(&m_root);
    HeapFree(g_110cb9f0, 0, idx);
    if (m_used) {
        HeapFree(g_110cb9f0, 0, m_used);
        m_used = 0;
    }
    return m_root;
}

// FUNCTION: LOGS 0x1011e370
float c_OctTree::CalcBound(char *data, ulong stride, ulong ofs, ulong n, s_OctBound *out)
{
    s_OctBound b;
    s_sphere *s = (s_sphere *)(data + ofs);
    b.m_x0 = s->x - s->r;
    b.m_x1 = s->x + s->r;
    b.m_y0 = s->y - s->r;
    b.m_y1 = s->y + s->r;
    b.m_z0 = s->z - s->r;
    b.m_z1 = s->z + s->r;
    for (ulong i = 1; i < n; i++) {
        s = (s_sphere *)((char *)s + stride);
        float v;
        v = s->x - s->r;
        if (b.m_x0 > v)
            b.m_x0 = v;
        v = s->y - s->r;
        if (b.m_y0 > v)
            b.m_y0 = v;
        v = s->z - s->r;
        if (b.m_z0 > v)
            b.m_z0 = v;
        v = s->x + s->r;
        if (b.m_x1 < v)
            b.m_x1 = v;
        v = s->y + s->r;
        if (b.m_y1 < v)
            b.m_y1 = v;
        v = s->z + s->r;
        if (b.m_z1 < v)
            b.m_z1 = v;
    }
    *out = b;
    float dx = b.m_x1 - b.m_x0;
    float dy = b.m_y1 - b.m_y0;
    float m = dx > dy ? dx : dy;
    float dz = b.m_z1 - b.m_z0;
    if (m < dz)
        m = dz;
    return m;
}

// FUNCTION: LOGS 0x1011e8e0
void c_OctTree::Optimize(s_OctNode **p)
{
    while (*p && (*p)->m_n) {
        if ((*p)->m_n == 1 && !(*p)->m_items) {
            s_OctNode *next = (*p)->m_child[0];
            if ((*p)->m_child) {
                HeapFree(g_110cb9f0, 0, (*p)->m_child);
                (*p)->m_child = 0;
            }
            if (*p) {
                HeapFree(g_110cb9f0, 0, *p);
                *p = 0;
            }
            *p = next;
        } else {
            for (ulong i = 0; i < (*p)->m_n; i++)
                Optimize(&(*p)->m_child[i]);
            return;
        }
    }
}

static inline int SPH_Hit(s_sphere *a, s_sphere *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float r = a->r + b->r;
    return dx * dx + dy * dy + dz * dz <= r * r;
}

static inline int SPH_Hit2(s_sphere *a, s_sphere *b)
{
    float r = b->r + a->r;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz <= r * r;
}
static inline int SPH_Hit3(s_sphere *a, s_sphere *b)
{
    float r = b->r + a->r;
    r = r * r;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz <= r;
}

static inline int SPH_HitLine(c_Vector3 *a, c_Vector3 *b, s_sphere *s)
{
    float t[2];
    if (!CALC_InterLineSphere(*a, *b, s, t))
        return 0;
    return (t[0] > 0.0f && t[0] < 1.0f) || (t[1] > 0.0f && t[1] < 1.0f) ||
           (t[0] < 0.0f && t[1] > 1.0f) || (t[1] < 0.0f && t[0] > 1.0f);
}

// FUNCTION: LOGS 0x1011e990
int c_OctTree::Collide(s_sphere *s, ulong *out, ulong *n)
{
    int r = 0;
    m_sph = s;
    m_out = out;
    m_max = *n;
    m_n = 0;
    if (m_root) {
        float dx = s->x - m_root->m_s.x;
        float dy = s->y - m_root->m_s.y;
        float dz = s->z - m_root->m_s.z;
        float rr = m_root->m_s.r + s->r;
        if (dx * dx + dy * dy + dz * dz <= rr * rr)
            r = CollideNode(m_root);
    }
    for (ulong i = 0; i < m_nItems; i++) {
        ulong id = m_items[i];
        s_sphere *q = (s_sphere *)(id + m_ofs);
        s_sphere *m = m_sph;
        float dx = m->x - q->x;
        float dy = m->y - q->y;
        float dz = m->z - q->z;
        float rr = m->r + q->r;
        if (dx * dx + dy * dy + dz * dz <= rr * rr) {
            if (m_n >= m_max)
                return 0;
            out[m_n] = id;
            m_n++;
        }
    }
    *n = m_n;
    return m_n ? r : 0;
}

// FUNCTION: LOGS 0x1011ea90
int c_OctTree::CollideNode(s_OctNode *p)
{
    ulong i;
    for (i = 0; i < p->m_nItems; i++) {
        if (m_n >= m_max)
            return 0;
        ulong id = p->m_items[i];
        float rr = ((s_sphere *)(id + m_ofs))->r;
        s_sphere *q = (s_sphere *)(id + m_ofs);
        s_sphere *m = m_sph;
        rr += m->r;
        float dx = m->x - q->x;
        float dy = m->y - q->y;
        float dz = m->z - q->z;
        if (dx * dx + dy * dy + dz * dz <= rr * rr) {
            m_out[m_n] = id;
            m_n++;
        }
    }
    for (i = 0; i < p->m_n; i++) {
        s_OctNode *c = p->m_child[i];
        float dx = m_sph->x - c->m_s.x;
        float dy = m_sph->y - c->m_s.y;
        float dz = m_sph->z - c->m_s.z;
        float rr = m_sph->r + c->m_s.r;
        if (dx * dx + dy * dy + dz * dz <= rr * rr)
            CollideNode(c);
    }
    return 1;
}

// FUNCTION: LOGS 0x1011eb80
int c_OctTree::Collide(c_Vector3 *a, c_Vector3 *b, ulong *out, ulong *n)
{
    float t[2];
    int r = 0;
    m_a = a;
    m_b = b;
    m_out = out;
    m_max = *n;
    m_n = 0;
    if (m_root) {
        if (CALC_InterLineSphere(*a, *b, &m_root->m_s, t)) {
            if ((t[0] > 0.0f && t[0] < 1.0f) || (t[1] > 0.0f && t[1] < 1.0f) ||
                (t[0] < 0.0f && t[1] > 1.0f) || (t[1] < 0.0f && t[0] > 1.0f))
                r = CollideNodeLine(m_root);
        }
    }
    for (ulong i = 0; i < m_nItems; i++) {
        ulong id = m_items[i] + m_ofs;
        if (CALC_InterLineSphere(*m_a, *m_b, (s_sphere *)id, t)) {
            if ((t[0] > 0.0f && t[0] < 1.0f) || (t[1] > 0.0f && t[1] < 1.0f) ||
                (t[0] < 0.0f && t[1] > 1.0f) || (t[1] < 0.0f && t[0] > 1.0f)) {
                if (m_n >= m_max)
                    return 0;
                out[m_n] = m_items[i];
                m_n++;
            }
        }
    }
    *n = m_n;
    return r;
}

// FUNCTION: LOGS 0x1011ed70
int c_OctTree::CollideNodeLine(s_OctNode *p)
{
    float t[2];
    ulong i;
    for (i = 0; i < p->m_nItems; i++) {
        if (CALC_InterLineSphere(*m_a, *m_b, (s_sphere *)p->m_items[i], t)) {
            if ((t[0] > 0.0f && t[0] < 1.0f) || (t[1] > 0.0f && t[1] < 1.0f) ||
                (t[0] < 0.0f && t[1] > 1.0f) || (t[1] < 0.0f && t[0] > 1.0f)) {
                if (m_n >= m_max)
                    return 0;
                m_out[m_n] = p->m_items[i];
                m_n++;
            }
        }
    }
    if (p->m_n) {
        for (i = 0; i < p->m_n; i++) {
            if (CALC_InterLineSphere(*m_a, *m_b, &p->m_child[i]->m_s, t)) {
                if ((t[0] > 0.0f && t[0] < 1.0f) || (t[1] > 0.0f && t[1] < 1.0f) ||
                    (t[0] < 0.0f && t[1] > 1.0f) || (t[1] < 0.0f && t[0] > 1.0f))
                    CollideNodeLine(p->m_child[i]);
            }
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x1011ef60
void c_OctTree::FreeNode(s_OctNode *p)
{
    if (!p)
        return;
    for (ulong i = 0; i < p->m_n; i++)
        FreeNode(p->m_child[i]);
    if (p->m_items) {
        HeapFree(g_110cb9f0, 0, p->m_items);
        p->m_items = 0;
    }
    if (p->m_child) {
        HeapFree(g_110cb9f0, 0, p->m_child);
        p->m_child = 0;
    }
    HeapFree(g_110cb9f0, 0, p);
}

// FUNCTION: LOGS 0x1011efe0
void c_OctTree::Clear()
{
    Release();
}

// FUNCTION: LOGS 0x1011f010
c_OctTree *COM_SphTree_New()
{
    return new c_OctTree;
}

// FUNCTION: LOGS 0x1011f050
void *COM_SphTree_Build(c_OctTree *t, void *data, ulong stride, ulong ofs, ulong n)
{
    return t->Build((char *)data, stride, ofs, n);
}

// FUNCTION: LOGS 0x1011f070
void COM_SphTree_Release(c_OctTree *t)
{
    delete t;
}

// FUNCTION: LOGS 0x1011f0b0
int COM_SphTree_Collide(c_OctTree *t, s_sphere *s, void **out, ulong *n)
{
    return t->Collide(s, (ulong *)out, n);
}

// FUNCTION: LOGS 0x1011f0d0
int COM_SphTree_Collide(c_OctTree *t, c_Vector3 *a, c_Vector3 *b, void **out, ulong *n)
{
    return t->Collide(a, b, (ulong *)out, n);
}
