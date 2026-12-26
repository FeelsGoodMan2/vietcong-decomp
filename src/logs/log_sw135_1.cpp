// logs.dll: shadow volumes on objects (COM_SDWO_*): face order, view set-up, projection, outline helpers.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Normalize();           // 0x10012990
    c_Vector3 Cross(c_Vector3 b); // 0x10012930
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
};

struct s_PEntry {
    s_PFace *m_0;               // +0x00
    s_LogPolyVert *m_4;         // +0x04
    s_LogRect2 m_rect;          // +0x08
};

struct s_CLIP_pt {
    c_Vector3 m_pos;            // +0x00
    s_CLIP_pt *m_next;          // +0x0c
    s_CLIP_pt *m_prev;          // +0x10
};

s_LogPolyVert *LOG_1004f5b0(); // 0x1004f5b0
s_LogRect2 *LOG_1004f7c0(s_LogPolyVert *v, s_LogRect2 *r); // 0x1004f7c0
int LOG_1004f890(s_LogPt2 *p0, s_LogPt2 *p1, s_LogPt2 *q0, s_LogPt2 *q1, float *t, float *u, float *v); // 0x1004f890
s_CLIP_pt *LOG_100501f0(); // 0x100501f0
s_CLIP_pt *LOG_10050220(s_CLIP_pt *p); // 0x10050220
s_CLIP_pt *LOG_10050430(s_CLIP_pt *poly, c_Vector3 *o, c_Vector3 *n, s_CLIP_pt **back); // 0x10050430

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { return c_Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline c_Vector3 operator*(const c_Vector3 &a, float f) { return c_Vector3(a.x * f, a.y * f, a.z * f); }

inline c_Vector3 operator*(float f, const c_Vector3 &a) { return c_Vector3(f * a.x, f * a.y, f * a.z); }

inline float DotVal(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float DotRef(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x100f7440
int LOG_100f7440(s_PFace *a, s_PFace *b)
{
    if (DotVal(a->m_v[0] - b->m_v[0], b->m_n) > 0.0f
        && DotVal(a->m_v[1] - b->m_v[0], b->m_n) > 0.0f
        && DotVal(a->m_v[2] - b->m_v[0], b->m_n) > 0.0f)
        return -1;
    if (DotVal(b->m_v[0] - a->m_v[0], a->m_n) > 0.0f
        && DotVal(b->m_v[1] - a->m_v[0], a->m_n) > 0.0f
        && DotVal(b->m_v[2] - a->m_v[0], a->m_n) > 0.0f)
        return 1;
    return 0;
}

// STUB: LOGS 0x100f7930 scheduling, load order of the normalised direction
int LOG_100f7930(c_Vector3 *p, float r, s_sphere *s, s_View *view)
{
    view->m_pos = *p;
    view->m_r = r;
    c_Vector3 d;
    d = s->m_pos - view->m_pos;
    float l = d.x * d.x + d.y * d.y + d.z * d.z;
    if (l <= s->m_r * s->m_r) {
        view->m_o = d * 0.1f + view->m_pos;
        l = (float)sqrt(l);
        if (l > 0.0f) {
            l = 1.0f / l;
            d.x = l * d.x;
            d.y = l * d.y;
            d.z *= l;
        }
    } else {
        l = (float)sqrt(l);
        if (l > 0.0f) {
            l = 1.0f / l;
            d.x = l * d.x;
            d.y = l * d.y;
            d.z *= l;
        }
        view->m_o = s->m_pos - d * s->m_r;
    }
    c_Vector3 w = view->m_o - view->m_pos;
    float wl = w.x * w.x + w.y * w.y + w.z * w.z;
    if (!(r * r > wl))
        return 1;
    float ux, uz;
    if (d.x == 0.0f && d.y == 0.0f) {
        ux = 1.0f;
        uz = 0.0f;
    } else {
        ux = 0.0f;
        uz = 1.0f;
    }
    view->m_u = c_Vector3(uz * d.y, d.z * ux - d.x * uz, -(d.y * ux));
    view->m_u.Normalize();
    view->m_v = view->m_u.Cross(d);
    view->m_n = d;
    return 0;
}

// STUB: LOGS 0x100f7c30 scheduling of the by-value axis copy
int LOG_100f7c30(s_View *view, c_Vector3 *p, s_LogPt2 *out)
{
    c_Vector3 e;
    e.x = p->x - view->m_pos.x;
    e.y = p->y - view->m_pos.y;
    e.z = p->z - view->m_pos.z;
    float den = DotRef(e, view->m_n);
    if (den != 0.0f) {
        float t = DotRef(view->m_o - view->m_pos, view->m_n) / den;
        c_Vector3 w = (t * e + view->m_pos) - view->m_o;
        out->x = DotVal(w, view->m_u);
        out->y = DotVal(w, view->m_v);
        return 0;
    }
    return -1;
}

// STUB: LOGS 0x100f7da0 scheduling
int LOG_100f7da0(s_View *view, s_LogPt2 *p, c_Vector3 *v, c_Vector3 *n, float off, c_Vector3 *out)
{
    c_Vector3 e = (view->m_u * p->x + view->m_o + view->m_v * p->y) - view->m_pos;
    float den = DotRef(e, *n);
    if (den != 0.0f) {
        float t = DotRef(*v - view->m_pos, *n) / den;
        *out = e * t + view->m_pos;
        out->z += off;
        return 0;
    }
    return -1;
}

// STUB: LOGS 0x100f7f20 register of the last polygon point
int LOG_100f7f20(s_PFace *f, s_View *view, s_PEntry *e)
{
    e->m_0 = f;
    s_CLIP_pt *l = LOG_100501f0();
    l->m_pos.x = f->m_v[0].x;
    l->m_pos.y = f->m_v[0].y;
    l->m_pos.z = f->m_v[0].z;
    l->m_next = l;
    l->m_prev = l;
    s_CLIP_pt *p = LOG_100501f0();
    p->m_pos.x = f->m_v[2].x;
    p->m_pos.y = f->m_v[2].y;
    p->m_pos.z = f->m_v[2].z;
    p->m_next = l->m_next;
    p->m_prev = l;
    l->m_next->m_prev = p;
    l->m_next = p;
    l = p;
    p = LOG_100501f0();
    p->m_pos.x = f->m_v[1].x;
    p->m_pos.y = f->m_v[1].y;
    p->m_pos.z = f->m_v[1].z;
    p->m_next = l->m_next;
    p->m_prev = l;
    l->m_next->m_prev = p;
    l->m_next = p;
    l = p;
    s_CLIP_pt *clip = LOG_10050430(l, &view->m_o, &view->m_n, 0);
    LOG_10050220(l);
    if (!clip)
        return 1;
    s_CLIP_pt *c = clip;
    s_LogPolyVert *last = 0;
    do {
        s_LogPolyVert *v = LOG_1004f5b0();
        LOG_100f7c30(view, &c->m_pos, (s_LogPt2 *)v);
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
        c = c->m_next;
    } while (c != clip);
    LOG_10050220(clip);
    e->m_4 = last;
    LOG_1004f7c0(last, &e->m_rect);
    return 0;
}

// STUB: LOGS 0x100f8200 scheduling around the insertion search
s_LogPolyVert *LOG_100f8200(s_LogPolyVert *poly, s_LogPolyVert *rays, s_View *view)
{
    s_LogPt2 o;
    o.x = 0.0f;
    o.y = 0.0f;
    s_LogPolyVert *last = poly;
    s_LogPolyVert *b = poly;
    do {
        s_LogPolyVert *start = b;
        s_LogPolyVert *a = b;
        s_LogPolyVert **next = &b->m_next;
        b = *next;
        for (s_LogPolyVert *r = rays; r; r = r->m_next) {
            float t, u, v;
            if (LOG_1004f890((s_LogPt2 *)a, (s_LogPt2 *)b, &o, (s_LogPt2 *)r, &t, &u, &v)
                && t > 0.0001f && t < 0.9999f && u >= 0.0f) {
                s_LogPolyVert *n = LOG_1004f5b0();
                n->x = (b->x - a->x) * t + a->x;
                n->y = (b->y - a->y) * t + a->y;
                s_LogPt2 d;
                d.x = n->x - a->x;
                d.y = n->y - a->y;
                t = d.x * d.x + d.y * d.y;
                s_LogPolyVert *q = b->m_prev;
                while (q != start) {
                    s_LogPt2 e;
                    e.x = q->x - a->x;
                    e.y = q->y - a->y;
                    u = e.x * e.x + e.y * e.y;
                    if (!(t < u))
                        break;
                    q = q->m_prev;
                }
                n->m_next = q->m_next;
                n->m_prev = q;
                q->m_next->m_prev = n;
                q->m_next = n;
                last = *next;
            }
        }
    } while (b != poly);
    return last;
}

inline float Cross2(const s_LogPt2 &a, const s_LogPt2 &b)
{
    return a.x * b.y - a.y * b.x;
}

// STUB: LOGS 0x100f8360 load order of one product
unsigned long LOG_100f8360(s_LogPt2 *p, s_LogPolyVert *edges, float c, float k, s_View *view)
{
    float best;
    int found = 0;
    while (edges) {
        s_LogPolyVert *n = edges->m_next;
        float nx = -(n->y - edges->y);
        float ny = n->x - edges->x;
        float det = nx * p->x + ny * p->y;
        if (det < -0.0001f || det > 0.0001f) {
            float t = Cross2(*p, *(s_LogPt2 *)edges) / det;
            if (t >= -0.0001f && t <= 1.0001f) {
                float s = (nx * edges->x + ny * edges->y) / det;
                if (s >= 0.999f) {
                    if (!found) {
                        best = s;
                        found = 1;
                    } else if (best < s)
                        best = s;
                }
            }
        }
        edges = n->m_next;
    }
    best = 1.0f / best;
    if (c + 0.0001f >= best)
        return (int)(k * k * 255.0f) << 24;
    if (best >= 0.999f)
        return 0;
    k = (1.0f - (best - c) / (1.0f - c)) * k;
    return (int)(k * k * 255.0f) << 24;
}
