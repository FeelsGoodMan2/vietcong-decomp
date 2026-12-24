// logs.dll: 2D polygon clipping, vertex and polygon free lists.
#include <stdlib.h>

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
};

struct s_LogPoly {
    s_LogRect2 m_rect;          // +0x00
    s_LogPolyVert *m_verts;     // +0x10
    s_LogPoly *m_next;          // +0x14
};

extern int g_1036f7b8;             // free vertices
extern int g_1036f7bc;             // allocated vertices
extern s_LogPolyVert *g_1036f7c0;  // vertex free list
extern int g_1036f7c4;             // free polygons
extern int g_1036f7c8;             // allocated polygons
extern s_LogPoly *g_1036f7cc;      // polygon free list
extern int g_1036f7d0;             // users

static inline s_LogPolyVert *VertNew()
{
    s_LogPolyVert *v = g_1036f7c0;
    if (!v) {
        g_1036f7bc++;
        return (s_LogPolyVert *)malloc(sizeof(s_LogPolyVert));
    }
    g_1036f7c0 = v->m_next;
    g_1036f7b8--;
    return v;
}

static inline int VertFree(s_LogPolyVert *v)
{
    v->m_next = g_1036f7c0;
    g_1036f7c0 = v;
    g_1036f7b8++;
    return 0;
}

static inline s_LogPolyVert *VertsFree(s_LogPolyVert *v)
{
    s_LogPolyVert **next;
    s_LogPolyVert *t;
    if (!v)
        return 0;
    v->m_prev->m_next = 0;
    do {
        next = &v->m_next;
        t = v;
        v = *next;
        *next = g_1036f7c0;
        g_1036f7c0 = t;
        g_1036f7b8++;
    } while (v);
    return v;
}

static inline s_LogPoly *PolyNew()
{
    s_LogPoly *p = g_1036f7cc;
    if (!p) {
        g_1036f7c8++;
        return (s_LogPoly *)malloc(sizeof(s_LogPoly));
    }
    g_1036f7cc = p->m_next;
    g_1036f7c4--;
    return p;
}

// FUNCTION: LOGS 0x1004f510
int LOG_1004f510()
{
    s_LogPolyVert *v;
    s_LogPoly *p;
    g_1036f7d0--;
    if (g_1036f7d0 == 0) {
        while ((v = g_1036f7c0) != 0) {
            g_1036f7c0 = v->m_next;
            g_1036f7b8--;
            g_1036f7bc--;
            free(v);
        }
        while ((p = g_1036f7cc) != 0) {
            g_1036f7cc = p->m_next;
            g_1036f7c4--;
            g_1036f7c8--;
            free(p);
        }
    }
    if (g_1036f7d0 < 0)
        g_1036f7d0 = 0;
    return 0;
}

// FUNCTION: LOGS 0x1004f5b0
s_LogPolyVert *LOG_1004f5b0()
{
    return VertNew();
}

// FUNCTION: LOGS 0x1004f5e0
int LOG_1004f5e0(s_LogPolyVert *v)
{
    return VertFree(v);
}

// FUNCTION: LOGS 0x1004f600
s_LogPolyVert *LOG_1004f600(s_LogPolyVert *v)
{
    return VertsFree(v);
}

// FUNCTION: LOGS 0x1004f640
s_LogPolyVert *LOG_1004f640(s_LogPolyVert *src)
{
    s_LogPolyVert *last = 0;
    s_LogPolyVert *s = src;
    do {
        s_LogPolyVert *v = VertNew();
        *(s_LogPt2 *)v = *(s_LogPt2 *)s;
        if (!last) {
            last = v;
            v->m_next = v;
            v->m_prev = v;
        } else {
            v->m_next = last->m_next;
            v->m_prev = last;
            last->m_next->m_prev = v;
            last->m_next = v;
            last = v;
        }
        s = s->m_next;
    } while (s != src);
    return last;
}

// FUNCTION: LOGS 0x1004f6c0
s_LogPoly *LOG_1004f6c0()
{
    return PolyNew();
}

// FUNCTION: LOGS 0x1004f6f0
s_LogPoly *LOG_1004f6f0(s_LogPolyVert *v)
{
    s_LogPoly *p = g_1036f7cc;
    if (!p) {
        g_1036f7c8++;
        p = (s_LogPoly *)malloc(sizeof(s_LogPoly));
        if (!p)
            return p;
    } else {
        g_1036f7cc = p->m_next;
        g_1036f7c4--;
    }
    p->m_verts = v;
    p->m_next = 0;
    return p;
}

// STUB: LOGS 0x1004f740 ebx/ebp swapped
int LOG_1004f740(s_LogPoly *p)
{
    s_LogPoly *t;
    s_LogPoly **next;
    while (p) {
        next = &p->m_next;
        t = p;
        p = *next;
        VertsFree(t->m_verts);
        *next = g_1036f7cc;
        g_1036f7cc = t;
        g_1036f7c4++;
    }
    return 0;
}

// FUNCTION: LOGS 0x1004f7c0
s_LogRect2 *LOG_1004f7c0(s_LogPolyVert *v, s_LogRect2 *r)
{
    s_LogPolyVert *p;
    r->x0 = v->x;
    r->x1 = v->x;
    r->y0 = v->y;
    r->y1 = v->y;
    for (p = v->m_next; p != v; p = p->m_next) {
        if (p->x < r->x0)
            r->x0 = p->x;
        else if (p->x > r->x1)
            r->x1 = p->x;
        if (p->y < r->y0)
            r->y0 = p->y;
        else if (p->y > r->y1)
            r->y1 = p->y;
    }
    return r;
}

// FUNCTION: LOGS 0x1004f840
int LOG_1004f840(s_LogRect2 *a, s_LogRect2 *b)
{
    if (!(a->x1 < b->x0) && a->x0 <= b->x1 && !(a->y1 < b->y0) && a->y0 <= b->y1)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x1004f890
int LOG_1004f890(s_LogPt2 *p0, s_LogPt2 *p1, s_LogPt2 *q0, s_LogPt2 *q1, float *t, float *u, float *v)
{
    float w;
    s_LogPt2 d, e, f;
    float det, inv, a, b;
    d.x = p1->x - p0->x;
    d.y = p1->y - p0->y;
    e.x = q0->x - q1->x;
    e.y = q0->y - q1->y;
    f.x = q0->x - p0->x;
    f.y = q0->y - p0->y;
    w = d.y;
    det = d.x * e.y - w * e.x;
    if (det == 0.0f)
        return 0;
    inv = 1.0f / det;
    a = (f.x * e.y - f.y * e.x) * inv;
    if (a < 0.0f)
        return 0;
    b = (f.y * d.x - f.x * d.y) * inv;
    if (b < 0.0f)
        return 0;
    *t = a;
    *u = b;
    *v = det;
    return 1;
}
