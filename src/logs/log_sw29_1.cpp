// logs.dll: polygon clipping with pooled point lists (0x10050000-0x10051f00).
#include <stdlib.h>

struct s_SPO_vec {
    float x, y, z;
};

struct s_CLIP_vec4 {
    float x, y, z, w;
};

// corner of a polygon, circular list
struct s_CLIP_pt {
    s_SPO_vec m_pos;            // +0x00
    s_CLIP_pt *m_next;          // +0x0c
    s_CLIP_pt *m_prev;          // +0x10
};

struct s_CLIP_pt4 {
    s_CLIP_vec4 m_pos;          // +0x00
    s_CLIP_pt4 *m_next;         // +0x10
    s_CLIP_pt4 *m_prev;         // +0x14
};

struct s_CLIP_poly {
    float m_x0, m_x1;           // +0x00
    float m_y0, m_y1;           // +0x08
    float m_z0, m_z1;           // +0x10
    s_CLIP_pt *m_pts;           // +0x18
    s_CLIP_poly *m_next;        // +0x1c
};

struct s_CLIP_24 {
    int _00[9];
    s_CLIP_24 *m_next;          // +0x24
};

extern int g_1036f7d4;
extern int g_1036f7d8;
extern s_CLIP_pt *g_1036f7dc;
extern int g_1036f7e0;
extern int g_1036f7e4;
extern s_CLIP_pt4 *g_1036f7e8;
extern int g_1036f7ec;
extern int g_1036f7f0;
extern s_CLIP_poly *g_1036f7f4;
extern int g_1036f7f8;
extern int g_1036f7fc;
extern s_CLIP_24 *g_1036f800;
extern int g_1036f804;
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

static __forceinline s_CLIP_pt4 *CLIP_NewPt4()
{
    if (!g_1036f7e8) {
        g_1036f7e4++;
        return (s_CLIP_pt4 *)malloc(sizeof(s_CLIP_pt4));
    }
    s_CLIP_pt4 *p = g_1036f7e8;
    g_1036f7e8 = p->m_next;
    g_1036f7e0--;
    return p;
}

static inline s_CLIP_pt *CLIP_FreePts(s_CLIP_pt *p)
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

static inline s_CLIP_pt4 *CLIP_FreePts4(s_CLIP_pt4 *p)
{
    if (p) {
        p->m_prev->m_next = 0;
        do {
            s_CLIP_pt4 **pp = &p->m_next;
            s_CLIP_pt4 *q = p;
            p = *pp;
            *pp = g_1036f7e8;
            g_1036f7e8 = q;
            g_1036f7e0++;
        } while (p);
        return p;
    }
    return 0;
}

template <class T> static __forceinline T *CLIP_Link(T *l, T *q)
{
    if (!l) {
        l = q;
        q->m_next = q;
        q->m_prev = q;
    } else {
        q->m_prev = l;
        q->m_next = l->m_next;
        l->m_next->m_prev = q;
        l->m_next = q;
        l = q;
    }
    return l;
}

static __forceinline s_CLIP_pt *CLIP_Add(s_CLIP_pt *l, s_SPO_vec *v)
{
    s_CLIP_pt *q = CLIP_NewPt();
    q->m_pos = *v;
    return CLIP_Link(l, q);
}

static __forceinline s_CLIP_pt4 *CLIP_Add4(s_CLIP_pt4 *l, s_CLIP_vec4 *v)
{
    s_CLIP_pt4 *q = CLIP_NewPt4();
    q->m_pos = *v;
    return CLIP_Link(l, q);
}

// FUNCTION: LOGS 0x100500d0
int LOG_100500d0()
{
    if (--g_1036f804 == 0) {
        while (g_1036f7dc) {
            s_CLIP_pt *p = g_1036f7dc;
            g_1036f7dc = p->m_next;
            free(p);
            g_1036f7d4--;
            g_1036f7d8--;
        }
        while (g_1036f7e8) {
            s_CLIP_pt4 *p = g_1036f7e8;
            g_1036f7e8 = p->m_next;
            free(p);
            g_1036f7e0--;
            g_1036f7e4--;
        }
        while (g_1036f7f4) {
            s_CLIP_poly *p = g_1036f7f4;
            g_1036f7f4 = p->m_next;
            g_1036f7ec--;
            g_1036f7f0--;
            free(p);
        }
        while (g_1036f800) {
            s_CLIP_24 *p = g_1036f800;
            g_1036f800 = p->m_next;
            g_1036f7f8--;
            g_1036f7fc--;
            free(p);
        }
    }
    if (g_1036f804 < 0)
        g_1036f804 = 0;
    return 0;
}

// FUNCTION: LOGS 0x100501f0
s_CLIP_pt *LOG_100501f0()
{
    return CLIP_NewPt();
}

// FUNCTION: LOGS 0x10050220
s_CLIP_pt *LOG_10050220(s_CLIP_pt *p)
{
    return CLIP_FreePts(p);
}

// FUNCTION: LOGS 0x10050260
s_CLIP_pt4 *LOG_10050260()
{
    return CLIP_NewPt4();
}

// FUNCTION: LOGS 0x10050290
s_CLIP_pt4 *LOG_10050290(s_CLIP_pt4 *p)
{
    return CLIP_FreePts4(p);
}

// FUNCTION: LOGS 0x100502d0
s_CLIP_poly *LOG_100502d0()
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

// FUNCTION: LOGS 0x10050300
s_CLIP_poly *LOG_10050300(s_CLIP_poly *p)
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

// FUNCTION: LOGS 0x10050380
s_CLIP_poly *LOG_10050380(s_CLIP_pt *l, s_CLIP_poly *b)
{
    s_CLIP_pt *p;
    b->m_x0 = l->m_pos.x;
    b->m_x1 = l->m_pos.x;
    b->m_y0 = l->m_pos.y;
    b->m_y1 = l->m_pos.y;
    b->m_z0 = l->m_pos.z;
    b->m_z1 = l->m_pos.z;
    for (p = l->m_next; p != l; p = p->m_next) {
        if (p->m_pos.x < b->m_x0)
            b->m_x0 = p->m_pos.x;
        else if (p->m_pos.x > b->m_x1)
            b->m_x1 = p->m_pos.x;
        if (p->m_pos.y < b->m_y0)
            b->m_y0 = p->m_pos.y;
        else if (p->m_pos.y > b->m_y1)
            b->m_y1 = p->m_pos.y;
        if (p->m_pos.z < b->m_z0)
            b->m_z0 = p->m_pos.z;
        else if (p->m_pos.z > b->m_z1)
            b->m_z1 = p->m_pos.z;
    }
    return b;
}

static inline float V_Dot(s_SPO_vec *a, s_SPO_vec *b)
{
    return a->y * b->y + (a->x * b->x + a->z * b->z);
}

static inline float V4_Dot(s_CLIP_vec4 *a, s_CLIP_vec4 *b)
{
    return a->x * b->x + (a->y * b->y + (a->z * b->z + a->w * b->w));
}

static inline float V_PlaneDist(s_SPO_vec *p, s_SPO_vec *o, s_SPO_vec *n)
{
    return (p->x - o->x) * n->x + (p->y - o->y) * n->y + (p->z - o->z) * n->z;
}

static inline float V_PlaneDist3(s_SPO_vec *p, s_SPO_vec *o, s_SPO_vec *n)
{
    s_SPO_vec v;
    v.x = p->x - o->x;
    v.y = p->y - o->y;
    v.z = p->z - o->z;
    return V_Dot(&v, n);
}


#define CLIP_Cut(l) \
    v.x = p->m_pos.x - p->m_prev->m_pos.x; \
    v.y = p->m_pos.y - p->m_prev->m_pos.y; \
    v.z = p->m_pos.z - p->m_prev->m_pos.z; \
    k = V_Dot(&v, n); \
    if (k <= g_1016066c && k >= neg) t = 0.5f; else t = -(t / k); \
    q = CLIP_NewPt(); \
    q->m_pos.x = t * v.x + p->m_prev->m_pos.x; \
    q->m_pos.y = t * v.y + p->m_prev->m_pos.y; \
    q->m_pos.z = t * v.z + p->m_prev->m_pos.z; \
    l = CLIP_Link(l, q);

// splits a polygon by a plane, returns the part in front of it
// STUB: LOGS 0x10050430 register allocation: the side array stays in memory in the original
s_CLIP_pt *LOG_10050430(s_CLIP_pt *poly, s_SPO_vec *o, s_SPO_vec *n, s_CLIP_pt **back)
{
    s_CLIP_pt *p = poly;
    int side = -1;
    s_SPO_vec v;
    s_CLIP_pt *q;
    float t, k;
    float d = V_PlaneDist3(&p->m_pos, o, n);
    if (d >= 0.0f)
        side = 1;
    s_CLIP_pt *f = 0;
    s_CLIP_pt *b = 0;
    do {
        if (side == 1)
            f = CLIP_Add(f, &p->m_pos);
        else if (back)
            b = CLIP_Add(b, &p->m_pos);
        t = d;
        p = p->m_next;
        d = V_PlaneDist3(&p->m_pos, o, n);
        float neg = -g_1016066c;
        if (d < neg) {
            if (side == 1) {
                CLIP_Cut(f)
                if (back)
                    b = CLIP_Add(b, &f->m_pos);
            }
            side = -1;
        } else if (d > g_1016066c) {
            if (side == -1) {
                CLIP_Cut(f)
                if (back)
                    b = CLIP_Add(b, &f->m_pos);
            }
            side = 1;
        }
    } while (p != poly);
    if (back)
        *back = b;
    return f;
}

static inline float V4_PlaneDist(s_CLIP_vec4 *p, s_CLIP_vec4 *o, s_CLIP_vec4 *n)
{
    s_CLIP_vec4 v;
    v.x = p->x - o->x;
    v.y = p->y - o->y;
    v.z = p->z - o->z;
    v.w = p->w - o->w;
    return V4_Dot(&v, n);
}


#define CLIP_Cut4(l) \
    v.x = p->m_pos.x - p->m_prev->m_pos.x; \
    v.y = p->m_pos.y - p->m_prev->m_pos.y; \
    v.z = p->m_pos.z - p->m_prev->m_pos.z; \
    v.w = p->m_pos.w - p->m_prev->m_pos.w; \
    k = V4_Dot(&v, n); \
    if (k <= g_1016066c && k >= neg) t = 0.5f; else t = -(t / k); \
    q = CLIP_NewPt4(); \
    q->m_pos.x = t * v.x + p->m_prev->m_pos.x; \
    q->m_pos.y = t * v.y + p->m_prev->m_pos.y; \
    q->m_pos.z = t * v.z + p->m_prev->m_pos.z; \
    q->m_pos.w = t * v.w + p->m_prev->m_pos.w; \
    l = CLIP_Link(l, q);

// STUB: LOGS 0x100508f0 order of the dot product terms (z, w, y, x)
s_CLIP_pt4 *LOG_100508f0(s_CLIP_pt4 *poly, s_CLIP_vec4 *o, s_CLIP_vec4 *n)
{
    s_CLIP_pt4 *p = poly;
    s_CLIP_vec4 v;
    s_CLIP_pt4 *q;
    float t, k;
    float d = V4_PlaneDist(&p->m_pos, o, n);
    int side;
    if (d < 0.0f)
        side = -1;
    else
        side = 1;
    s_CLIP_pt4 *f = 0;
    do {
        if (side == 1)
            f = CLIP_Add4(f, &p->m_pos);
        t = d;
        p = p->m_next;
        d = V4_PlaneDist(&p->m_pos, o, n);
        float neg = -g_1016066c;
        if (d < neg) {
            if (side == 1)
                { CLIP_Cut4(f) }
            side = -1;
        } else if (d > g_1016066c) {
            if (side == -1)
                { CLIP_Cut4(f) }
            side = 1;
        }
    } while (p != poly);
    return f;
}

// side of a plane the whole polygon lies on, 0 = both
// FUNCTION: LOGS 0x100514f0
int LOG_100514f0(s_CLIP_pt *l, s_SPO_vec *o, s_SPO_vec *n)
{
    int side;
    s_CLIP_pt *p;
    if (V_PlaneDist(&l->m_pos, o, n) < 0.0f)
        side = 1;
    else
        side = -1;
    p = l->m_next;
    do {
        if (V_PlaneDist(&p->m_pos, o, n) < 0.0f && (side < 0 || side > 0))
            return 0;
        p = p->m_next;
    } while (p != l);
    return side;
}

static inline float V_Side(s_SPO_vec *p, s_SPO_vec *o, s_SPO_vec *n)
{
    s_SPO_vec v;
    v.x = p->x - o->x;
    v.y = p->y - o->y;
    return v.x * n->x + v.y * n->y;
}

// is the polygon a line or turned away (x, y only)
// FUNCTION: LOGS 0x10051e20
int LOG_10051e20(s_CLIP_pt *l)
{
    s_CLIP_pt *p = l->m_next;
    s_SPO_vec v;
    v.x = -(p->m_pos.y - l->m_pos.y);
    v.y = p->m_pos.x - l->m_pos.x;
    float d;
    while (v.x * v.x + v.y * v.y <= 1e-6f) {
        p = p->m_next;
        v.x = -(p->m_pos.y - p->m_prev->m_pos.y);
        v.y = p->m_pos.x - p->m_prev->m_pos.x;
        if (p == l)
            return 1;
    }
    p = p->m_next;
    d = V_Side(&p->m_pos, &l->m_pos, &v);
    while (d <= 1e-6f) {
        if (d < -1e-6f)
            return 0;
        p = p->m_next;
        if (p == l)
            return 1;
        d = V_Side(&p->m_pos, &l->m_pos, &v);
    }
    return 0;
}
