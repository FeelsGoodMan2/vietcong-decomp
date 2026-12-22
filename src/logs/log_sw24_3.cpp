// logs.dll: sectors, portals, items and occluders of the sector library (0x10103760-0x10104a00).
#include <stdlib.h>

struct s_SPO_vec {
    float x, y, z;
};

struct s_SPO_tmpl {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    s_SPO_vec *m_vert;          // +0x08
    int m_refs;                 // +0x0c
};

struct s_SPO_design {
    s_SPO_tmpl *m_tmpl;         // +0x00
    void *m_ref;                // +0x04
    s_SPO_vec *m_vert;          // +0x08
    s_SPO_vec m_pos;            // +0x0c
    float m_r;                  // +0x18
    void *m_1c;                 // +0x1c
};

struct s_SPO_item {
    void *m_item;               // +0x00
    s_SPO_design *m_design;     // +0x04
    void *m_clip;               // +0x08
    int m_frame;                // +0x0c
    int m_refs;                 // +0x10
};

struct s_SPO_itemref {
    s_SPO_item *m_item;         // +0x00
    s_SPO_itemref *m_next;      // +0x04
};

struct s_SPO_occluder {
    s_SPO_design *m_design;     // +0x00
    void *m_clip;               // +0x04
    s_SPO_occluder *m_next;     // +0x08
};

struct s_SPO_portal {
    struct s_SPO_sector *m_to;  // +0x00
    s_SPO_design *m_design;     // +0x04
    int m_flags;                // +0x08
    float m_near;               // +0x0c
    float m_far;                // +0x10
    float m_dist;               // +0x14
    void *m_clip;               // +0x18
    int m_frame;                // +0x1c
    s_SPO_portal *m_next;       // +0x20
};

struct s_SPO_sector {
    void *m_0;                  // +0x00
    int m_4;                    // +0x04
    void *m_8;                  // +0x08
    s_SPO_itemref *m_items;     // +0x0c
    s_SPO_portal *m_portals;    // +0x10
    s_SPO_occluder *m_occl;     // +0x14
    s_SPO_design *m_design;     // +0x18
    int m_frame;                // +0x1c
    int m_frameIn;              // +0x20
    s_SPO_sector *m_next;       // +0x24
    s_SPO_sector *m_prev;       // +0x28
    void *m_user;               // +0x2c
};

// corner of a screen polygon, circular list
struct s_CLIP_pt {
    s_SPO_vec m_pos;            // +0x00
    s_CLIP_pt *m_next;          // +0x0c
    s_CLIP_pt *m_prev;          // +0x10
};

struct s_CLIP_poly {
    float m_x0, m_x1;           // +0x00
    float m_y0, m_y1;           // +0x08
    float m_z0, m_z1;           // +0x10
    s_CLIP_pt *m_pts;           // +0x18
    s_CLIP_poly *m_next;        // +0x1c
};

struct s_SPO_view {
    s_SPO_sector *m_sector;     // +0x00
    int m_4;                    // +0x04
};

struct s_SPO_vec4 {
    float x, y, z, w;
};

extern float *g_10ff7818;       // matrix
extern s_SPO_vec *g_10ff781c;   // camera direction
extern s_SPO_vec g_10ff7820;    // camera position
extern void *g_10ff782c;        // vertex callback
extern int g_10ff7830;
extern s_SPO_vec4 g_10ff7838;
extern int g_10ff784c;          // frame
extern void *g_10ff7850;
extern void *g_10ff7854;
extern void *g_10ff7858;

int LOG_10050300(void *clip); // 0x10050300
s_CLIP_pt *LOG_100501f0(); // 0x100501f0
s_CLIP_poly *LOG_100502d0(); // 0x100502d0
int LOG_100514f0(void *a, void *b, void *c); // 0x100514f0
void LOG_1006ec30(s_SPO_vec *v, float *mat, s_SPO_vec4 *out); // 0x1006ec30
void LOG_101040a0(s_SPO_view *v, s_CLIP_poly *p); // 0x101040a0

static inline int TMPL_FreeIn(s_SPO_tmpl *t)
{
    if (t->m_vert)
        free(t->m_vert);
    if (t->m_idx)
        free(t->m_idx);
    free(t);
    return 0;
}

static inline int TMPL_Release(s_SPO_tmpl *t)
{
    if (t->m_refs == 0)
        TMPL_FreeIn(t);
    return 0;
}

static inline s_SPO_design *DES_New(s_SPO_tmpl *t, void *ref)
{
    s_SPO_design *d = (s_SPO_design *)malloc(sizeof(s_SPO_design));
    if (!d)
        return 0;
    d->m_tmpl = t;
    d->m_ref = ref;
    d->m_vert = (s_SPO_vec *)malloc(t->m_nVert * sizeof(s_SPO_vec));
    if (!d->m_vert) {
        free(d);
        return 0;
    }
    d->m_1c = malloc(t->m_nVert * 16);
    if (!d->m_1c) {
        free(d->m_vert);
        free(d);
        return 0;
    }
    t->m_refs++;
    return d;
}

static inline void DES_Free(s_SPO_design *d)
{
    if (d->m_vert)
        free(d->m_vert);
    if (d->m_1c)
        free(d->m_1c);
    d->m_tmpl->m_refs--;
    TMPL_Release(d->m_tmpl);
    free(d);
}

// FUNCTION: LOGS 0x10103760
s_SPO_tmpl *LOG_10103760(int nIdx, int nVert)
{
    s_SPO_tmpl *t = (s_SPO_tmpl *)malloc(sizeof(s_SPO_tmpl));
    if (!t)
        return 0;
    t->m_nVert = nVert;
    t->m_vert = (s_SPO_vec *)malloc(t->m_nVert * sizeof(s_SPO_vec));
    if (!t->m_vert) {
        free(t);
        return 0;
    }
    t->m_nIdx = nIdx;
    t->m_idx = (unsigned short *)malloc(t->m_nIdx * sizeof(unsigned short));
    if (!t->m_idx) {
        free(t->m_vert);
        free(t);
        return 0;
    }
    t->m_refs = 0;
    return t;
}

// FUNCTION: LOGS 0x101037f0
int LOG_101037f0(s_SPO_tmpl *t)
{
    return TMPL_FreeIn(t);
}

// FUNCTION: LOGS 0x10103840
s_SPO_item *LOG_10103840(void *item, s_SPO_tmpl *t, void *ref)
{
    s_SPO_item *it = (s_SPO_item *)malloc(sizeof(s_SPO_item));
    if (!it)
        return 0;
    it->m_item = item;
    it->m_design = DES_New(t, ref);
    it->m_clip = 0;
    it->m_frame = 0;
    it->m_refs = 0;
    return it;
}

// FUNCTION: LOGS 0x10103900
s_SPO_item *LOG_10103900(s_SPO_item *it)
{
    if (it->m_refs == 0) {
        if (it->m_design)
            DES_Free(it->m_design);
        if (it->m_clip)
            LOG_10050300(it->m_clip);
        free(it);
        return 0;
    }
    return it;
}

// STUB: LOGS 0x101039a0 logic complete; esi/edi swapped between sector and design
s_SPO_sector *LOG_101039a0(s_SPO_sector *list, s_SPO_tmpl *t, void *ref)
{
    s_SPO_sector *s = (s_SPO_sector *)malloc(sizeof(s_SPO_sector));
    if (!s)
        return 0;
    s->m_items = 0;
    s->m_portals = 0;
    s->m_occl = 0;
    if (t) {
        s->m_design = DES_New(t, ref);
        if (!s->m_design) {
            free(s);
            return 0;
        }
    } else {
        s->m_design = 0;
    }
    s->m_frame = 0;
    s->m_frameIn = 0;
    if (!list) {
        s->m_user = 0;
        s->m_next = s;
        s->m_prev = s;
        return s;
    }
    s->m_prev = list;
    s->m_next = list->m_next;
    s->m_next->m_prev = s;
    s->m_prev->m_next = s;
    s->m_user = 0;
    return s;
}

// FUNCTION: LOGS 0x10103aa0
s_SPO_item *LOG_10103aa0(s_SPO_sector *s, s_SPO_item *it)
{
    s_SPO_itemref *r = s->m_items;
    if (r) {
        if (r->m_item == it)
            return it;
        for (r = r->m_next; r; r = r->m_next)
            if (r->m_item == it)
                return it;
    }
    r = (s_SPO_itemref *)malloc(sizeof(s_SPO_itemref));
    if (!r)
        return 0;
    r->m_item = it;
    r->m_next = s->m_items;
    s->m_items = r;
    it->m_refs++;
    return r->m_item;
}

// FUNCTION: LOGS 0x10103af0
s_SPO_portal *LOG_10103af0(s_SPO_sector *a, s_SPO_sector *b, s_SPO_tmpl *t, void *ref, int fl, float n, float f)
{
    s_SPO_portal *p = (s_SPO_portal *)malloc(sizeof(s_SPO_portal));
    if (!p)
        return 0;
    p->m_to = b;
    p->m_design = DES_New(t, ref);
    if (!p->m_design) {
        free(p);
        return 0;
    }
    p->m_clip = 0;
    p->m_flags = fl;
    p->m_near = n * n;
    p->m_frame = 0;
    p->m_far = f * f;
    p->m_next = a->m_portals;
    a->m_portals = p;
    return p;
}

// FUNCTION: LOGS 0x10103be0
s_SPO_occluder *LOG_10103be0(s_SPO_sector *s, s_SPO_tmpl *t, void *ref)
{
    s_SPO_occluder *o = (s_SPO_occluder *)malloc(sizeof(s_SPO_occluder));
    if (!o)
        return 0;
    o->m_design = DES_New(t, ref);
    if (!o->m_design) {
        free(o);
        return 0;
    }
    o->m_clip = 0;
    o->m_next = s->m_occl;
    s->m_occl = o;
    return o;
}

// FUNCTION: LOGS 0x10103ca0
int LOG_10103ca0(s_SPO_sector *s, s_SPO_item *it)
{
    s_SPO_itemref *d = s->m_items;
    if (d) {
        if (it == d->m_item) {
            s->m_items = d->m_next;
        } else {
            s_SPO_itemref *r = s->m_items;
            while (r->m_next && r->m_next->m_item != it)
                r = r->m_next;
            d = r->m_next;
            if (!d)
                return 0;
            r->m_next = d->m_next;
        }
        d->m_item->m_refs--;
        free(d);
    }
    return 0;
}

// FUNCTION: LOGS 0x10103d00
int LOG_10103d00(s_SPO_sector *s, s_SPO_portal *p)
{
    s_SPO_portal *d;
    if (s->m_portals == p) {
        d = s->m_portals;
        s->m_portals = d->m_next;
    } else {
        s_SPO_portal *r = s->m_portals;
        while (r->m_next && r->m_next != p)
            r = r->m_next;
        d = r->m_next;
        if (!d)
            return 0;
        r->m_next = d->m_next;
    }
    DES_Free(d->m_design);
    if (d->m_clip)
        LOG_10050300(d->m_clip);
    free(d);
    return 0;
}

// FUNCTION: LOGS 0x10103dd0
int LOG_10103dd0(s_SPO_sector *s, s_SPO_occluder *o)
{
    s_SPO_occluder *d;
    if (s->m_occl == o) {
        d = s->m_occl;
        s->m_occl = d->m_next;
    } else {
        s_SPO_occluder *r = s->m_occl;
        while (r->m_next && r->m_next != o)
            r = r->m_next;
        d = r->m_next;
        if (!d)
            return 0;
        r->m_next = d->m_next;
    }
    DES_Free(d->m_design);
    if (d->m_clip)
        LOG_10050300(d->m_clip);
    free(d);
    return 0;
}

// FUNCTION: LOGS 0x10103ea0
s_SPO_sector *LOG_10103ea0(s_SPO_sector *s)
{
    s_SPO_sector *r;
    if (s->m_next == s) {
        r = 0;
    } else {
        r = s->m_next;
        s->m_next->m_prev = s->m_prev;
        s->m_prev->m_next = s->m_next;
    }
    while (s->m_items)
        LOG_10103ca0(s, s->m_items->m_item);
    while (s->m_portals)
        LOG_10103d00(s, s->m_portals);
    while (s->m_occl)
        LOG_10103dd0(s, s->m_occl);
    if (s->m_design)
        DES_Free(s->m_design);
    free(s);
    return r;
}

// FUNCTION: LOGS 0x10103f90
int LOG_10103f90(void *cb)
{
    g_10ff7850 = cb;
    return 0;
}

// FUNCTION: LOGS 0x10103fa0
int LOG_10103fa0(void *cb)
{
    g_10ff7854 = cb;
    return 0;
}

// FUNCTION: LOGS 0x10103fb0
int LOG_10103fb0(void *cb)
{
    g_10ff7858 = cb;
    return 0;
}

// FUNCTION: LOGS 0x10103fc0
int LOG_10103fc0(s_CLIP_poly *a, s_CLIP_poly *b)
{
    if (a->m_x0 > b->m_x1 || a->m_x1 < b->m_x0 || a->m_y0 > b->m_y1 || a->m_y1 < b->m_y0)
        return 0;
    return 1;
}

// FUNCTION: LOGS 0x10104010
int LOG_10104010(s_CLIP_poly *a, s_CLIP_poly *b)
{
    if (a->m_x0 > b->m_x1 || a->m_x1 < b->m_x0 || a->m_y0 > b->m_y1 || a->m_y1 < b->m_y0 || a->m_z1 < b->m_z0)
        return 0;
    return 1;
}

// FUNCTION: LOGS 0x10104060
int LOG_10104060(void *a, void *b, void *c, void *d)
{
    if (LOG_100514f0(c, a, b) > 0)
        return 1;
    return LOG_100514f0(a, c, d) < 0;
}

// FUNCTION: LOGS 0x10104830
int LOG_10104830(s_SPO_sector *sec, s_SPO_vec *pos, s_SPO_vec *dir, float *mat, void *cb, int f)
{
    if (++g_10ff784c == 0) {
        s_SPO_sector *s = sec;
        do {
            s->m_frame = 0;
            s->m_frameIn = 0;
            for (s_SPO_itemref *r = s->m_items; r; r = r->m_next)
                r->m_item->m_frame = 0;
            for (s_SPO_portal *p = s->m_portals; p; p = p->m_next)
                p->m_frame = 0;
            s = s->m_next;
        } while (s != sec);
        g_10ff784c++;
    }
    g_10ff7820.x = dir->x * 1e-5f + pos->x;
    g_10ff7820.y = dir->y * 1e-5f + pos->y;
    g_10ff7820.z = dir->z * 1e-5f + pos->z;
    LOG_1006ec30(&g_10ff7820, mat, &g_10ff7838);
    if (g_10ff7838.w < 1e-5f)
        g_10ff7838.w = 1e-5f;
    g_10ff7820 = *pos;
    g_10ff781c = dir;
    g_10ff7818 = mat;
    g_10ff782c = cb;
    g_10ff7830 = f;
    s_CLIP_pt *l;
    s_CLIP_pt *p = LOG_100501f0();
    p->m_pos.x = -1.0f;
    p->m_pos.y = -1.0f;
    p->m_pos.z = 0.0f;
    p->m_next = p;
    p->m_prev = p;
    l = p;
    p = LOG_100501f0();
    p->m_pos.x = 1.0f;
    p->m_pos.y = -1.0f;
    p->m_pos.z = 0.0f;
    p->m_next = l->m_next;
    p->m_prev = l;
    l->m_next->m_prev = p;
    l->m_next = p;
    l = p;
    p = LOG_100501f0();
    p->m_pos.x = 1.0f;
    p->m_pos.y = 1.0f;
    p->m_pos.z = 0.0f;
    p->m_next = l->m_next;
    p->m_prev = l;
    l->m_next->m_prev = p;
    l->m_next = p;
    l = p;
    p = LOG_100501f0();
    p->m_pos.x = -1.0f;
    p->m_pos.y = 1.0f;
    p->m_pos.z = 0.0f;
    p->m_next = l->m_next;
    p->m_prev = l;
    l->m_next->m_prev = p;
    l->m_next = p;
    s_CLIP_poly *q = LOG_100502d0();
    q->m_pts = p;
    q->m_x0 = -1.0f;
    q->m_x1 = 1.0f;
    q->m_y0 = -1.0f;
    q->m_y1 = 1.0f;
    q->m_z0 = 0.0f;
    q->m_z1 = 0.0f;
    q->m_next = 0;
    s_SPO_view v;
    v.m_sector = sec;
    v.m_4 = 0;
    LOG_101040a0(&v, q);
    LOG_10050300(q);
    return 0;
}
