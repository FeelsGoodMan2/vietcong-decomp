// logs.dll: sector library: walking the sectors through the portals and building the screen polygons.
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};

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

struct s_CLIP_vec4 {
    float x, y, z, w;
};

struct s_SPO_design {
    s_SPO_tmpl *m_tmpl;         // +0x00
    void *m_ref;                // +0x04
    s_SPO_vec *m_vert;          // +0x08
    s_SPO_vec m_pos;            // +0x0c
    float m_r;                  // +0x18
    s_CLIP_vec4 *m_1c;          // +0x1c
};

// corner of a screen polygon, circular list
struct s_CLIP_pt {
    s_SPO_vec m_pos;            // +0x00
    s_CLIP_pt *m_next;          // +0x0c
    s_CLIP_pt *m_prev;          // +0x10
};

// corner in clip space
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

struct s_SPO_item {
    void *m_item;               // +0x00
    s_SPO_design *m_design;     // +0x04
    s_CLIP_poly *m_clip;        // +0x08
    int m_frame;                // +0x0c
    int m_refs;                 // +0x10
};

struct s_SPO_itemref {
    s_SPO_item *m_item;         // +0x00
    s_SPO_itemref *m_next;      // +0x04
};

struct s_SPO_occluder {
    s_SPO_design *m_design;     // +0x00
    s_CLIP_poly *m_clip;        // +0x04
    s_SPO_occluder *m_next;     // +0x08
};

struct s_SPO_sector;

struct s_SPO_portal {
    s_SPO_sector *m_to;         // +0x00
    s_SPO_design *m_design;     // +0x04
    int m_flags;                // +0x08
    float m_near;               // +0x0c
    float m_far;                // +0x10
    float m_dist;               // +0x14
    s_CLIP_poly *m_clip;        // +0x18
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
};

// the chain of sectors the walk went through
struct s_SPO_view {
    s_SPO_sector *m_sector;     // +0x00
    s_SPO_view *m_prev;         // +0x04
};

extern float *g_10ff7818;       // matrix
extern struct s_SPO_vec g_10ff7820; // camera position
extern void *g_10ff782c;        // vertex callback
extern int g_10ff7830;          // item callback
extern int g_10ff784c;          // frame
extern void *g_10ff7850;
extern void *g_10ff7854;
extern void *g_10ff7858;

static s_CLIP_vec4 g_10ff7860;  // origin of the clip planes
static s_CLIP_vec4 g_10181238[5] = {
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 1.0f },
    { -1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f, 1.0f },
    { 0.0f, -1.0f, 0.0f, 1.0f },
};

typedef int (*t_CLIP_BoxTest)(s_CLIP_poly *a, s_CLIP_poly *b);
typedef int (*t_CLIP_Test)(s_CLIP_pt *a, s_SPO_vec *na, s_CLIP_pt *b, s_SPO_vec *nb);
typedef void (*t_SPO_Vertex)(s_SPO_design *d);
typedef int (*t_SPO_Item)(void *item);
typedef void (*t_SPO_Clip)(s_CLIP_poly *p);

int LOG_10103fc0(s_CLIP_poly *a, s_CLIP_poly *b); // 0x10103fc0
int LOG_10104010(s_CLIP_poly *a, s_CLIP_poly *b); // 0x10104010
int LOG_10104060(void *a, void *b, void *c, void *d); // 0x10104060
s_CLIP_pt *LOG_100501f0(); // 0x100501f0
s_CLIP_pt4 *LOG_10050260(); // 0x10050260
s_CLIP_pt4 *LOG_10050290(s_CLIP_pt4 *p); // 0x10050290
s_CLIP_poly *LOG_100502d0(); // 0x100502d0
s_CLIP_poly *LOG_10050300(s_CLIP_poly *p); // 0x10050300
s_CLIP_poly *LOG_10050380(s_CLIP_pt *l, s_CLIP_poly *b); // 0x10050380
s_CLIP_pt4 *LOG_100508f0(s_CLIP_pt4 *poly, s_CLIP_vec4 *o, s_CLIP_vec4 *n); // 0x100508f0
int LOG_10051580(s_CLIP_poly *l, s_CLIP_poly *clip, t_CLIP_BoxTest box, t_CLIP_Test test, s_CLIP_poly **out, s_CLIP_poly **in); // 0x10051580
float LOG_1006ebd0(c_Vector3 *a, c_Vector3 *b); // 0x1006ebd0
c_Vector3 *LOG_1006ebf0(const c_Vector3 *a, const c_Vector3 *b, c_Vector3 *o); // 0x1006ebf0
float *LOG_1006ec30(c_Vector3 *v, float *m, float *o); // 0x1006ec30
s_CLIP_poly *LOG_10104470(s_SPO_design *d, int both, s_CLIP_vec4 *org, s_CLIP_vec4 *n, int nPlanes, float *mat); // 0x10104470

// FUNCTION: LOGS 0x101040a0
int LOG_101040a0(s_SPO_view *v, s_CLIP_poly *p)
{
    s_SPO_sector *s = v->m_sector;
    s_SPO_itemref *r;
    s_SPO_portal *pt;
    s_SPO_occluder *o;
    s_CLIP_poly *out;
    if (s->m_frame != g_10ff784c) {
        s->m_frame = g_10ff784c;
        for (o = s->m_occl; o; o = o->m_next) {
            if (o->m_clip)
                o->m_clip = LOG_10050300(o->m_clip);
            ((t_SPO_Vertex)g_10ff782c)(o->m_design);
            o->m_clip = LOG_10104470(o->m_design, 1, &g_10ff7860, g_10181238, 1, g_10ff7818);
            if (g_10ff7854)
                ((t_SPO_Clip)g_10ff7854)(o->m_clip);
        }
        for (pt = s->m_portals; pt; pt = pt->m_next) {
            if (pt->m_clip)
                pt->m_clip = LOG_10050300(pt->m_clip);
            if (pt->m_flags) {
                ((t_SPO_Vertex)g_10ff782c)(pt->m_design);
                s_SPO_design *d = pt->m_design;
                float x = d->m_pos.x - g_10ff7820.x;
                float y = d->m_pos.y - g_10ff7820.y;
                float z = d->m_pos.z - g_10ff7820.z;
                pt->m_dist = x * x + y * y + z * z;
                if (pt->m_dist < pt->m_near) {
                    pt->m_clip = LOG_10104470(pt->m_design, 0, &g_10ff7860, g_10181238 + 1, 4, g_10ff7818);
                    if (pt->m_clip) {
                        for (o = s->m_occl; o; o = o->m_next) {
                            if (o->m_clip) {
                                out = 0;
                                LOG_10051580(pt->m_clip, o->m_clip, LOG_10104010, (t_CLIP_Test)LOG_10104060, &out, 0);
                                LOG_10050300(pt->m_clip);
                                pt->m_clip = out;
                                if (!out)
                                    break;
                            }
                        }
                    }
                } else
                    pt->m_frame = g_10ff784c;
            }
        }
        for (r = s->m_items; r; r = r->m_next) {
            if (r->m_item->m_frame != g_10ff784c) {
                if (r->m_item->m_design) {
                    if (r->m_item->m_clip)
                        r->m_item->m_clip = LOG_10050300(r->m_item->m_clip);
                    ((t_SPO_Vertex)g_10ff782c)(r->m_item->m_design);
                    r->m_item->m_clip = LOG_10104470(r->m_item->m_design, 0, &g_10ff7860, g_10181238, 1, g_10ff7818);
                    if (r->m_item->m_clip) {
                        for (o = s->m_occl; o; o = o->m_next) {
                            if (o->m_clip) {
                                out = 0;
                                LOG_10051580(r->m_item->m_clip, o->m_clip, LOG_10104010, (t_CLIP_Test)LOG_10104060, &out, 0);
                                LOG_10050300(r->m_item->m_clip);
                                r->m_item->m_clip = out;
                                if (!out)
                                    break;
                            }
                        }
                    }
                } else {
                    r->m_item->m_frame = g_10ff784c;
                    if (g_10ff7830 && ((t_SPO_Item)g_10ff7830)(r->m_item->m_item))
                        return 0;
                }
            }
        }
    } else {
        for (s_SPO_view *w = v->m_prev; w; w = w->m_prev)
            if (w->m_sector == s)
                return 0;
    }
    for (r = s->m_items; r; r = r->m_next) {
        if (r->m_item->m_frame != g_10ff784c && r->m_item->m_design) {
            out = 0;
            LOG_10051580(r->m_item->m_clip, p, LOG_10103fc0, 0, 0, &out);
            if (out) {
                if (g_10ff7858)
                    ((t_SPO_Clip)g_10ff7858)(out);
                LOG_10050300(out);
                r->m_item->m_frame = g_10ff784c;
                if (g_10ff7830 && ((t_SPO_Item)g_10ff7830)(r->m_item->m_item))
                    return 0;
            }
        }
    }
    for (pt = s->m_portals; pt; pt = pt->m_next) {
        if (pt->m_clip) {
            out = 0;
            LOG_10051580(pt->m_clip, p, LOG_10103fc0, 0, 0, &out);
            if (out) {
                if (g_10ff7850)
                    ((t_SPO_Clip)g_10ff7850)(out);
                pt->m_frame = g_10ff784c;
                if (pt->m_dist < pt->m_far)
                    pt->m_to->m_frameIn = g_10ff784c;
                s_SPO_view nv;
                nv.m_sector = pt->m_to;
                nv.m_prev = v;
                LOG_101040a0(&nv, out);
                LOG_10050300(out);
            }
        }
    }
    return 0;
}

static inline void CLIP4_Append(s_CLIP_pt4 *last, s_CLIP_pt4 *p)
{
    p->m_next = last->m_next;
    p->m_prev = last;
    last->m_next->m_prev = p;
    last->m_next = p;
}

// FUNCTION: LOGS 0x10104470
s_CLIP_poly *LOG_10104470(s_SPO_design *d, int both, s_CLIP_vec4 *org, s_CLIP_vec4 *n, int nPlanes, float *mat)
{
    s_CLIP_poly *res = 0;
    unsigned short nVert = d->m_tmpl->m_nVert;
    unsigned short nIdx = d->m_tmpl->m_nIdx;
    unsigned short *idx = d->m_tmpl->m_idx;
    unsigned short i;
    for (i = 0; i < nVert; i++)
        LOG_1006ec30((c_Vector3 *)&d->m_vert[i], mat, &d->m_1c[i].x);
    for (i = 0; i < nIdx; i += 3) {
        s_SPO_vec *v0 = &d->m_vert[idx[i]];
        s_SPO_vec *v1 = &d->m_vert[idx[i + 1]];
        s_SPO_vec *v2 = &d->m_vert[idx[i + 2]];
        c_Vector3 a, b, nrm, t;
        a.x = v1->x - v0->x;
        a.y = v1->y - v0->y;
        a.z = v1->z - v0->z;
        b.x = v2->x - v0->x;
        b.y = v2->y - v0->y;
        b.z = v2->z - v0->z;
        LOG_1006ebf0(&a, &b, &nrm);
        t.x = g_10ff7820.x - v0->x;
        t.y = g_10ff7820.y - v0->y;
        t.z = g_10ff7820.z - v0->z;
        s_CLIP_pt4 *p, *last;
        if (LOG_1006ebd0(&nrm, &t) > 0.0f) {
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i]];
            p->m_next = p;
            p->m_prev = p;
            last = p;
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i + 1]];
            CLIP4_Append(last, p);
            last = p;
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i + 2]];
            CLIP4_Append(last, p);
            last = p;
        } else {
            if (!both)
                continue;
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i]];
            p->m_next = p;
            p->m_prev = p;
            last = p;
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i + 2]];
            CLIP4_Append(last, p);
            last = p;
            p = LOG_10050260();
            p->m_pos = d->m_1c[idx[i + 1]];
            CLIP4_Append(last, p);
            last = p;
        }
        if (!p)
            continue;
        for (int k = 0; k < nPlanes; k++) {
            p = LOG_100508f0(p, org, &n[k]);
            LOG_10050290(last);
            if (!p)
                break;
            last = p;
        }
        if (!p)
            continue;
        s_CLIP_pt *l = 0;
        s_CLIP_pt4 *q = p;
        do {
            s_CLIP_pt *np = LOG_100501f0();
            float w = q->m_pos.w != 0.0f ? 1.0f / q->m_pos.w : 1e-7f;
            np->m_pos.x = w * q->m_pos.x;
            np->m_pos.y = w * q->m_pos.y;
            np->m_pos.z = w * q->m_pos.z;
            if (!l) {
                np->m_next = np;
                np->m_prev = np;
            } else {
                np->m_next = l->m_next;
                np->m_prev = l;
                l->m_next->m_prev = np;
                l->m_next = np;
            }
            l = np;
            q = q->m_next;
        } while (q != p);
        LOG_10050290(p);
        s_CLIP_poly *h = LOG_100502d0();
        h->m_pts = l;
        LOG_10050380(l, h);
        h->m_next = 0;
        if (res)
            h->m_next = res;
        res = h;
    }
    return res;
}
