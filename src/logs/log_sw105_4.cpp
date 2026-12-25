// logs.dll: 2D polygon clipping, cut of a polygon by a convex one (lists as in log_sw28_12.cpp).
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

// appends a corner after last in the ring
static __forceinline void VertAdd(s_LogPolyVert *&last, const s_LogPt2 &pt)
{
    s_LogPolyVert *v = VertNew();
    *(s_LogPt2 *)v = pt;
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
}

static __forceinline s_LogPolyVert *VertsCopy(s_LogPolyVert *src)
{
    s_LogPolyVert *last = 0;
    s_LogPolyVert *s = src;
    do {
        VertAdd(last, *(s_LogPt2 *)s);
        s = s->m_next;
    } while (s != src);
    return last;
}

static __forceinline void PolyAdd(s_LogPoly **list, s_LogPolyVert *verts)
{
    s_LogPoly *p = PolyNew();
    p->m_verts = verts;
    p->m_next = *list;
    *list = p;
}

static __forceinline void PolysFree(s_LogPoly *p)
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
}

// cuts the polygon subj along the edges of the convex polygon clip. The pieces outside are prepended to *outside, the rest
// inside clip to *inside (either may be 0, the pieces are then freed). Returns 0 if nothing is inside; subj itself (copied)
// goes to *outside then. subj and clip are not changed.
// STUB: LOGS 0x1004f990 complete; registers and stack slots
int LOG_1004f990(s_LogPolyVert *subj, s_LogPolyVert *clip, s_LogPoly **outside, s_LogPoly **inside)
{
    s_LogPolyVert *c = clip;
    s_LogPolyVert *cur = subj;
    s_LogPoly *pieces = 0;
    s_LogPolyVert *in;
    do {
        float ny = -(c->m_next->y - c->y);
        float nx = c->m_next->x - c->x;
        in = 0;
        s_LogPolyVert *out = 0;
        float d = (cur->x - c->x) * ny + (cur->y - c->y) * nx;
        int side = d < 0.0f ? -1 : 1;
        s_LogPolyVert *s = cur;
        do {
            if (side == 1)
                VertAdd(in, *(s_LogPt2 *)s);
            else
                VertAdd(out, *(s_LogPt2 *)s);
            s = s->m_next;
            float prevD = d;
            d = (s->x - c->x) * ny + (s->y - c->y) * nx;
            if (d < 0.0f) {
                if (side == 1) {
                    s_LogPolyVert *a = s->m_prev;
                    float dx = s->x - a->x;
                    float dy = s->y - a->y;
                    float den = dx * ny + dy * nx;
                    float t = (den > 0.0001f || den < -0.0001f) ? -(prevD / den) : 0.5f;
                    s_LogPt2 pt;
                    pt.x = t * dx + a->x;
                    pt.y = t * dy + a->y;
                    VertAdd(out, pt);
                    VertAdd(in, pt);
                }
                side = -1;
            } else {
                if (side == -1) {
                    s_LogPolyVert *a = s->m_prev;
                    float dx = s->x - a->x;
                    float dy = s->y - a->y;
                    float den = dx * ny + dy * nx;
                    float t = (den > 0.0001f || den < -0.0001f) ? -(prevD / den) : 0.5f;
                    s_LogPt2 pt;
                    pt.x = t * dx + a->x;
                    pt.y = t * dy + a->y;
                    VertAdd(out, pt);
                    VertAdd(in, pt);
                }
                side = 1;
            }
        } while (s != cur);
        if (out)
            PolyAdd(&pieces, out);
        if (cur != subj)
            VertsFree(cur);
        if (!in)
            break;
        cur = in;
        c = c->m_next;
    } while (c != clip);

    if (in) {
        if (inside)
            PolyAdd(inside, in);
        else
            VertsFree(in);
        if (outside) {
            if (pieces) {
                s_LogPoly *p = pieces;
                while (p->m_next)
                    p = p->m_next;
                p->m_next = *outside;
                *outside = pieces;
            }
        } else
            PolysFree(pieces);
        return 1;
    }
    PolysFree(pieces);
    if (outside)
        PolyAdd(outside, VertsCopy(subj));
    return 0;
}
