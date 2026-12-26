// logs.dll: shadow triangles of one light on the faces around an object (COM_SDWO_Compute).
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_PFace {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    int _30[7];
};

// projection plane of one light
struct s_View {
    c_Vector3 m_o;              // +0x00
    c_Vector3 m_u;              // +0x0c
    c_Vector3 m_v;              // +0x18
    c_Vector3 m_n;              // +0x24
    c_Vector3 m_pos;            // +0x30
    float m_r;                  // +0x3c

    __forceinline void Clear()
    {
        m_o.x = 0.0f;
        m_o.y = 0.0f;
        m_o.z = 0.0f;
        m_u.x = 0.0f;
        m_u.y = 0.0f;
        m_u.z = 0.0f;
        m_v.x = 0.0f;
        m_v.y = 0.0f;
        m_v.z = 0.0f;
        m_n.x = 0.0f;
        m_n.y = 0.0f;
        m_n.z = 0.0f;
        m_pos.x = 0.0f;
        m_pos.y = 0.0f;
        m_pos.z = 0.0f;
        m_r = 0.0f;
    }
};

struct s_LogPt2 {
    float x, y;
};

struct s_LogPolyVert {
    float x, y;                 // +0x00
    s_LogPolyVert *m_next;      // +0x08
    s_LogPolyVert *m_prev;      // +0x0c
};

struct s_LogRect2 {
    float x0, x1, y0, y1;

    __forceinline void Clear()
    {
        x0 = 0.0f;
        x1 = 0.0f;
        y0 = 0.0f;
        y1 = 0.0f;
    }
};

struct s_LogPoly {
    s_LogRect2 m_rect;          // +0x00
    s_LogPolyVert *m_verts;     // +0x10
    s_LogPoly *m_next;          // +0x14
};

struct s_Vert_xyzdif {
    c_Vector3 m_pos;            // +0x00
    unsigned long m_c;          // +0x0c
};

s_LogPolyVert *LOG_1004f5b0(); // 0x1004f5b0
int LOG_1004f5e0(s_LogPolyVert *v); // 0x1004f5e0
s_LogPolyVert *LOG_1004f600(s_LogPolyVert *v); // 0x1004f600
s_LogPolyVert *LOG_1004f640(s_LogPolyVert *src); // 0x1004f640
s_LogPoly *LOG_1004f6c0(); // 0x1004f6c0
s_LogPoly *LOG_1004f6f0(s_LogPolyVert *v); // 0x1004f6f0
int LOG_1004f740(s_LogPoly *p); // 0x1004f740
s_LogRect2 *LOG_1004f7c0(s_LogPolyVert *v, s_LogRect2 *r); // 0x1004f7c0
int LOG_1004f840(s_LogRect2 *a, s_LogRect2 *b); // 0x1004f840
int LOG_1004f990(s_LogPolyVert *subj, s_LogPolyVert *clip, s_LogPoly **outside, s_LogPoly **inside); // 0x1004f990

struct s_PEntry {
    s_PFace *m_0;               // +0x00
    s_LogPolyVert *m_4;         // +0x04
    s_LogRect2 m_rect;          // +0x08

    __forceinline void Clear()
    {
        m_0 = 0;
        if (m_4) {
            LOG_1004f600(m_4);
            m_4 = 0;
        }
        m_rect.Clear();
    }
};

struct s_PList {
    int m_n;                    // +0x000
    s_PEntry m_e[100];          // +0x004
    s_LogRect2 m_rect;          // +0x964

    __forceinline void Clear()
    {
        while (m_n > 0) {
            m_n--;
            m_e[m_n].Clear();
        }
        m_rect.Clear();
    }
};

extern s_PFace *g_10ff5b64[1000];
extern s_PList g_10ff6b58;

int LOG_100f7440(s_PFace *a, s_PFace *b); // 0x100f7440
int LOG_100f76f0(s_sphere *s, c_Vector3 *p, float r, s_PFace **out, int max); // 0x100f76f0
int LOG_100f7930(c_Vector3 *p, float r, s_sphere *s, s_View *view); // 0x100f7930
int LOG_100f7da0(s_View *view, s_LogPt2 *p, c_Vector3 *v, c_Vector3 *n, float off, c_Vector3 *out); // 0x100f7da0
int LOG_100f7f20(s_PFace *f, s_View *view, s_PEntry *e); // 0x100f7f20
int LOG_100f8040(s_PFace *f, int n, s_View *view, s_PList *out); // 0x100f8040
s_LogPolyVert *LOG_100f8200(s_LogPolyVert *poly, s_LogPolyVert *rays, s_View *view); // 0x100f8200
unsigned long LOG_100f8360(s_LogPt2 *p, s_LogPolyVert *edges, float c, float k, s_View *view); // 0x100f8360
int LOG_100f84d0(s_LogPt2 *o, s_LogPt2 *d, s_LogPolyVert *list); // 0x100f84d0

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static inline void RaysFree(s_LogPolyVert *v)
{
    while (v) {
        s_LogPolyVert *t = v;
        v = v->m_next;
        LOG_1004f5e0(t);
    }
}

// appends the unscaled outlines behind a copy scaled by c
static inline int ListDouble(s_PList *l, float c)
{
    int i;
    int k = l->m_n;
    for (i = 0; i < l->m_n; i++) {
        if (k >= 100)
            break;
        l->m_e[k].m_0 = l->m_e[i].m_0;
        l->m_e[k].m_4 = LOG_1004f640(l->m_e[i].m_4);
        l->m_e[k].m_rect = l->m_e[i].m_rect;
        k++;
    }
    for (i = 0; i < l->m_n; i++) {
        s_LogPolyVert *v = l->m_e[i].m_4;
        do {
            v->x = c * v->x;
            v->y = c * v->y;
            v = v->m_next;
        } while (v != l->m_e[i].m_4);
        l->m_e[i].m_rect.x0 = c * l->m_e[i].m_rect.x0;
        l->m_e[i].m_rect.x1 = c * l->m_e[i].m_rect.x1;
        l->m_e[i].m_rect.y0 = c * l->m_e[i].m_rect.y0;
        l->m_e[i].m_rect.y1 = c * l->m_e[i].m_rect.y1;
    }
    i = l->m_n;
    l->m_n = k;
    return i;
}

// STUB: LOGS 0x100f85c0 complete; registers and stack slots
int LOG_100f85c0(s_PFace *f, int n, s_sphere *s, c_Vector3 *p, float r, float k, float a, float b, float c, s_Vert_xyzdif *out, int max)
{
    s_View view;
    if (LOG_100f7930(p, r, s, &view))
        return 0;

    c_Vector3 pa, pb, pc;
    c_Vector3 d = s->m_pos - *p;
    float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    float inv = 1.0f / len;
    pa = d * inv;
    s_sphere bs;
    bs.m_r = ((len + a > r ? r - len : a) + s->m_r) * 0.5f;
    bs.m_pos = pa * (bs.m_r - s->m_r) + s->m_pos;
    int cnt = LOG_100f76f0(&bs, p, r, g_10ff5b64, 1000);
    if (cnt < 1)
        return 0;

    if (LOG_100f8040(f, n, &view, &g_10ff6b58)) {
        view.Clear();
        g_10ff6b58.Clear();
        return -1;
    }

    int i, j;
    int nInner;
    s_LogPolyVert *rays;
    if (c != 1.0f) {
        nInner = ListDouble(&g_10ff6b58, c);
        rays = 0;
        for (i = nInner; i < g_10ff6b58.m_n; i++) {
            s_LogPolyVert *first = g_10ff6b58.m_e[i].m_4;
            s_LogPolyVert *v = first;
            do {
                for (j = 0; j < nInner; j++)
                    if (LOG_100f84d0((s_LogPt2 *)v, (s_LogPt2 *)v->m_next, g_10ff6b58.m_e[j].m_4))
                        break;
                if (j == nInner) {
                    s_LogPolyVert *t;
                    t = LOG_1004f5b0();
                    s_LogPolyVert *w = v->m_next;
                    t->x = w->x;
                    t->y = w->y;
                    t->m_next = rays;
                    t->m_prev = 0;
                    if (rays)
                        rays->m_prev = t;
                    rays = t;
                    t = LOG_1004f5b0();
                    t->x = v->x;
                    t->y = v->y;
                    t->m_next = rays;
                    t->m_prev = 0;
                    if (rays)
                        rays->m_prev = t;
                    rays = t;
                }
                v = v->m_next;
            } while (v != first);
        }
    } else {
        rays = 0;
        nInner = g_10ff6b58.m_n;
    }

    if (g_10ff6b58.m_n < 1) {
        view.Clear();
        g_10ff6b58.Clear();
        RaysFree(rays);
        return 0;
    }

    int total = 0;
    for (i = 0; i < cnt; i++) {
        for (j = 0; j < g_10ff6b58.m_n; j++)
            if (LOG_100f7440(g_10ff5b64[i], g_10ff6b58.m_e[j].m_0) >= 0)
                break;
        if (j >= g_10ff6b58.m_n)
            continue;
        s_PEntry e;
        if (LOG_100f7f20(g_10ff5b64[i], &view, &e))
            continue;
        if (!LOG_1004f840(&e.m_rect, &g_10ff6b58.m_rect)) {
            e.Clear();
            continue;
        }
        s_LogPoly *polys = LOG_1004f6f0(e.m_4);
        polys->m_rect = e.m_rect;
        polys->m_next = 0;
        for (; j < g_10ff6b58.m_n; j++) {
            s_LogPoly *outside = 0;
            s_LogPoly *inside = 0;
            s_LogPoly *q;
            for (q = polys; q; q = q->m_next) {
                if (LOG_1004f840(&q->m_rect, &g_10ff6b58.m_e[j].m_rect))
                    LOG_1004f990(q->m_verts, g_10ff6b58.m_e[j].m_4, &outside, &inside);
                else {
                    s_LogPoly *t = LOG_1004f6c0();
                    t->m_verts = LOG_1004f640(q->m_verts);
                    t->m_rect = q->m_rect;
                    t->m_next = outside;
                    outside = t;
                }
            }
            LOG_1004f740(polys);
            polys = outside;
            for (q = polys; q; q = q->m_next)
                LOG_1004f7c0(q->m_verts, &q->m_rect);
            if (inside) {
                unsigned long full = (int)(k * k * 255.0f) << 24;
                for (q = inside; q; q = q->m_next) {
                    unsigned long ca, cb;
                    if (j >= nInner)
                        q->m_verts = LOG_100f8200(q->m_verts, rays, &view);
                    s_LogPolyVert *v = q->m_verts;
                    LOG_100f7da0(&view, (s_LogPt2 *)v, &e.m_0->m_v[0], &e.m_0->m_n, b, &pa);
                    ca = j < nInner ? full : LOG_100f8360((s_LogPt2 *)v, rays, c, k, &view);
                    v = v->m_prev;
                    LOG_100f7da0(&view, (s_LogPt2 *)v, &e.m_0->m_v[0], &e.m_0->m_n, b, &pb);
                    cb = j < nInner ? full : LOG_100f8360((s_LogPt2 *)v, rays, c, k, &view);
                    s_Vert_xyzdif *o = &out[total];
                    do {
                        o->m_pos = pa;
                        if (j < nInner)
                            o->m_c = full;
                        else
                            o->m_c = ca;
                        o++;
                        if (++total >= max) {
                            if (polys)
                                LOG_1004f740(polys);
                            if (inside)
                                LOG_1004f740(inside);
                            view.Clear();
                            g_10ff6b58.Clear();
                            RaysFree(rays);
                            return total;
                        }
                        o->m_pos = pb;
                        if (j < nInner)
                            o->m_c = full;
                        else
                            o->m_c = cb;
                        o++;
                        if (++total >= max) {
                            if (polys)
                                LOG_1004f740(polys);
                            if (inside)
                                LOG_1004f740(inside);
                            view.Clear();
                            g_10ff6b58.Clear();
                            RaysFree(rays);
                            return total;
                        }
                        v = v->m_prev;
                        LOG_100f7da0(&view, (s_LogPt2 *)v, &e.m_0->m_v[0], &e.m_0->m_n, b, &pc);
                        o->m_pos = pc;
                        if (j < nInner)
                            o->m_c = full;
                        else {
                            cb = LOG_100f8360((s_LogPt2 *)v, rays, c, k, &view);
                            o->m_c = cb;
                        }
                        o++;
                        if (++total >= max) {
                            if (polys)
                                LOG_1004f740(polys);
                            if (inside)
                                LOG_1004f740(inside);
                            view.Clear();
                            g_10ff6b58.Clear();
                            RaysFree(rays);
                            return total;
                        }
                        pb = pc;
                    } while (v->m_prev != q->m_verts);
                }
                LOG_1004f740(inside);
            }
            if (!polys)
                break;
        }
        if (polys)
            LOG_1004f740(polys);
    }
    view.Clear();
    g_10ff6b58.Clear();
    RaysFree(rays);
    return total;
}
