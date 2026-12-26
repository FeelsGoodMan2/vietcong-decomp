// logs.dll: clipping of polygon lists by polygons (x, y), pooled point lists as in log_sw29_1.cpp.
#include <stdlib.h>

struct s_SPO_vec {
    float x, y, z;
};

// corner of a polygon, circular list
struct s_CLIP_pt {
    s_SPO_vec m_pos;            // +0x00
    s_CLIP_pt *m_next;          // +0x0c
    s_CLIP_pt *m_prev;          // +0x10
};

struct s_CLIP_box {
    float m_x0, m_x1;
    float m_y0, m_y1;
    float m_z0, m_z1;
};

struct s_CLIP_poly {
    s_CLIP_box m_box;           // +0x00
    s_CLIP_pt *m_pts;           // +0x18
    s_CLIP_poly *m_next;        // +0x1c
};

extern int g_1036f7d4;
extern int g_1036f7d8;
extern s_CLIP_pt *g_1036f7dc;
extern int g_1036f7ec;
extern int g_1036f7f0;
extern s_CLIP_poly *g_1036f7f4;
extern const float g_1016066c;

static __forceinline s_CLIP_pt *CLIP_NewPt()
{
    if (!g_1036f7dc) {
        g_1036f7d8++;
        return (s_CLIP_pt *)malloc(sizeof(s_CLIP_pt));
    }
    s_CLIP_pt *p = g_1036f7dc;
    g_1036f7dc = p->m_next;
    g_1036f7d4--;
    return p;
}

static __forceinline s_CLIP_pt *CLIP_FreePts(s_CLIP_pt *p)
{
    if (p) {
        p->m_prev->m_next = 0;
        do {
            s_CLIP_pt **pp = &p->m_next;
            s_CLIP_pt *q = p;
            p = *pp;
            *pp = g_1036f7dc;
            g_1036f7dc = q;
            g_1036f7d4++;
        } while (p);
        return p;
    }
    return 0;
}

static __forceinline s_CLIP_pt *CLIP_Add(s_CLIP_pt *l, s_SPO_vec *v)
{
    s_CLIP_pt *q = CLIP_NewPt();
    q->m_pos = *v;
    if (!l) {
        l = q;
        l->m_next = l;
        l->m_prev = l;
        return l;
    }
    q->m_next = l->m_next;
    q->m_prev = l;
    l->m_next->m_prev = q;
    l->m_next = q;
    return q;
}

static __forceinline s_CLIP_poly *CLIP_NewPoly()
{
    if (!g_1036f7f4) {
        g_1036f7f0++;
        return (s_CLIP_poly *)malloc(sizeof(s_CLIP_poly));
    }
    s_CLIP_poly *p = g_1036f7f4;
    g_1036f7f4 = p->m_next;
    g_1036f7ec--;
    return p;
}

static __forceinline s_CLIP_poly *CLIP_FreePolys(s_CLIP_poly *p)
{
    if (p) {
        do {
            s_CLIP_poly *q = p;
            p = p->m_next;
            CLIP_FreePts(q->m_pts);
            q->m_next = g_1036f7f4;
            g_1036f7f4 = q;
            g_1036f7ec++;
        } while (p);
        return 0;
    }
    return 0;
}

static __forceinline float V_Side(s_SPO_vec *p, s_SPO_vec *o, s_SPO_vec *n)
{
    s_SPO_vec v;
    v.x = p->x - o->x;
    v.y = p->y - o->y;
    return v.x * n->x + v.y * n->y;
}

// the point where the edge that ends in p crosses the line, added to both parts
#define CLIP_Cut2() \
    v.x = p->m_pos.x - p->m_prev->m_pos.x; \
    v.y = p->m_pos.y - p->m_prev->m_pos.y; \
    v.z = p->m_pos.z - p->m_prev->m_pos.z; \
    k = v.x * n.x + v.y * n.y; \
    if (k <= g_1016066c && k >= -g_1016066c) \
        k = 0.5f; \
    else { \
        k = -(t / k); \
        if (k < -0.0001f) \
            k = 0.0f; \
        else if (k > 1.0001f) \
            k = 1.0f; \
    } \
    pos.x = k * v.x + p->m_prev->m_pos.x; \
    pos.y = k * v.y + p->m_prev->m_pos.y; \
    pos.z = k * v.z + p->m_prev->m_pos.z; \
    b = CLIP_Add(b, &pos); \
    f = CLIP_Add(f, &pos);

// cuts the polygon l by the convex polygon c; the parts outside go to *out, the part inside to *in
// STUB: LOGS 0x10050cb0 complete; register allocation; real-data differential run OK
int LOG_10050cb0(s_CLIP_pt *l, s_CLIP_pt *c, s_CLIP_poly **out, s_CLIP_poly **in)
{
    s_CLIP_pt *cur = l;
    s_CLIP_pt *e = c;
    s_CLIP_pt *res = 0;
    s_CLIP_poly *parts = 0;
    int side;
    do {
        s_SPO_vec n;
        n.x = -(e->m_next->m_pos.y - e->m_pos.y);
        n.y = e->m_next->m_pos.x - e->m_pos.x;
        if (n.x * n.x + n.y * n.y > 1e-6f) {
            float d = V_Side(&cur->m_pos, &e->m_pos, &n);
            if (d < 0.0f)
                side = -1;
            else
                side = 1;
            s_CLIP_pt *f = 0;
            s_CLIP_pt *b = 0;
            s_CLIP_pt *p = cur;
            do {
                s_SPO_vec v, pos;
                float t, k;
                if (side == 1)
                    f = CLIP_Add(f, &p->m_pos);
                else
                    b = CLIP_Add(b, &p->m_pos);
                t = d;
                p = p->m_next;
                d = V_Side(&p->m_pos, &e->m_pos, &n);
                if (d < 0.0f) {
                    if (side == 1) {
                        CLIP_Cut2()
                    }
                    side = -1;
                } else {
                    if (side == -1) {
                        CLIP_Cut2()
                    }
                    side = 1;
                }
            } while (p != cur);
            if (b) {
                s_CLIP_poly *q = CLIP_NewPoly();
                q->m_pts = b;
                q->m_next = parts;
                parts = q;
            }
            if (cur != l)
                CLIP_FreePts(cur);
            res = f;
            if (!f)
                break;
            cur = f;
        }
        e = e->m_next;
    } while (e != c);
    if (res) {
        if (in) {
            s_CLIP_poly *q = CLIP_NewPoly();
            q->m_pts = res;
            q->m_next = *in;
            *in = q;
        } else
            CLIP_FreePts(res);
        if (out) {
            if (parts) {
                s_CLIP_poly *q = parts;
                while (q->m_next)
                    q = q->m_next;
                q->m_next = *out;
                *out = parts;
            }
            return 1;
        }
        CLIP_FreePolys(parts);
        return 1;
    }
    CLIP_FreePolys(parts);
    if (out) {
        s_CLIP_pt *a = 0;
        s_CLIP_pt *p = l;
        do {
            a = CLIP_Add(a, &p->m_pos);
            p = p->m_next;
        } while (p != l);
        s_CLIP_poly *q = CLIP_NewPoly();
        q->m_pts = a;
        q->m_next = *out;
        *out = q;
    }
    return 0;
}

int LOG_10050cb1(s_CLIP_pt *l, s_CLIP_pt *c, s_CLIP_poly **out, s_CLIP_poly **in); // 0x10050cb0
s_CLIP_poly *LOG_10050380(s_CLIP_pt *l, s_CLIP_poly *b); // 0x10050380
int LOG_10051e20(s_CLIP_pt *l); // 0x10051e20
s_SPO_vec *LOG_1006ebf0(const s_SPO_vec *a, const s_SPO_vec *b, s_SPO_vec *o); // 0x1006ebf0

typedef int (*t_CLIP_BoxTest)(s_CLIP_poly *a, s_CLIP_poly *b);
typedef int (*t_CLIP_Test)(s_CLIP_pt *a, s_SPO_vec *na, s_CLIP_pt *b, s_SPO_vec *nb);

#define CLIP_Normal(p, o) \
    a.x = p->m_next->m_pos.x - p->m_pos.x; \
    a.y = p->m_next->m_pos.y - p->m_pos.y; \
    a.z = p->m_next->m_pos.z - p->m_pos.z; \
    b.x = p->m_prev->m_pos.x - p->m_pos.x; \
    b.y = p->m_prev->m_pos.y - p->m_pos.y; \
    b.z = p->m_prev->m_pos.z - p->m_pos.z; \
    LOG_1006ebf0(&a, &b, o)

static __forceinline s_CLIP_pt *CLIP_CopyPts(s_CLIP_pt *l)
{
    s_CLIP_pt *a = 0;
    s_CLIP_pt *p = l;
    do {
        a = CLIP_Add(a, &p->m_pos);
        p = p->m_next;
    } while (p != l);
    return a;
}

static __forceinline void CLIP_CopyPoly(s_CLIP_poly *p, s_CLIP_poly **list)
{
    s_CLIP_poly *q = CLIP_NewPoly();
    q->m_pts = CLIP_CopyPts(p->m_pts);
    q->m_box = p->m_box;
    q->m_next = *list;
    *list = q;
}

static __forceinline void CLIP_FreePoly(s_CLIP_poly *q)
{
    CLIP_FreePts(q->m_pts);
    q->m_next = g_1036f7f4;
    g_1036f7f4 = q;
    g_1036f7ec++;
}

// removes the degenerated polygons in front of end, sets the bounds of the others
static __forceinline void CLIP_Clean(s_CLIP_poly **list, s_CLIP_poly *end)
{
    s_CLIP_poly *prev = 0;
    s_CLIP_poly *q = *list;
    while (q != end) {
        if (LOG_10051e20(q->m_pts)) {
            if (!prev) {
                *list = (*list)->m_next;
                CLIP_FreePoly(q);
                q = *list;
            } else {
                prev->m_next = q->m_next;
                CLIP_FreePoly(q);
                q = prev->m_next;
            }
        } else {
            LOG_10050380(q->m_pts, q);
            prev = q;
            q = q->m_next;
        }
    }
}

// cuts all polygons of clip out of the polygons of l; *out gets what is left, *in the parts inside
// STUB: LOGS 0x10051580 complete; register allocation; real-data differential run OK
int LOG_10051580(s_CLIP_poly *l, s_CLIP_poly *clip, t_CLIP_BoxTest box, t_CLIP_Test test, s_CLIP_poly **out, s_CLIP_poly **in)
{
    s_CLIP_poly *c;
    s_CLIP_poly *end, *endIn;
    s_CLIP_poly *list = l;
    s_SPO_vec nc, np, a, b;
    for (c = clip; c; c = c->m_next) {
        if (test) {
            s_CLIP_pt *t = c->m_pts;
            CLIP_Normal(t, &nc);
        }
        s_CLIP_poly *old = list;
        s_CLIP_poly *p;
        list = 0;
        for (p = old; p; p = p->m_next) {
            if (box && !box(p, c)) {
                CLIP_CopyPoly(p, &list);
            } else if (test) {
                s_CLIP_pt *t = p->m_pts;
                CLIP_Normal(t, &np);
                if (test(p->m_pts, &np, c->m_pts, &nc)) {
                    if (in)
                        endIn = *in;
                    end = list;
                    LOG_10050cb1(p->m_pts, c->m_pts, &list, in);
                    CLIP_Clean(&list, end);
                    if (in)
                        CLIP_Clean(in, endIn);
                } else {
                    CLIP_CopyPoly(p, &list);
                }
            } else {
                end = list;
                if (in)
                    endIn = *in;
                LOG_10050cb1(p->m_pts, c->m_pts, &list, in);
                CLIP_Clean(&list, end);
                if (in)
                    CLIP_Clean(in, endIn);
            }
        }
        if (old != l)
            CLIP_FreePolys(old);
    }
    if (out) {
        *out = list;
        return 0;
    }
    CLIP_FreePolys(list);
    return 0;
}
