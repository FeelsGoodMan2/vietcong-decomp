// logs.dll: sector/portal world (c_SPO): ray casts through sector designs, movement through portals, sector removal.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }

inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

static inline c_Vector3 LOG_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
};

struct s_POSmove {
    int _00[6];
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POSmove *m_move;          // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    void *m_68;                 // +0x68

    void Release(ulong *link);  // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8();              // 0x10008770
    int IsFlag4();              // 0x10008790
    c_Matrix GetMatrix();       // 0x100087b0

    inline void ReleaseI(ulong *link)
    {
        if (link) {
            unsigned int i;
            for (i = 0; i < m_nLink; i++)
                if (m_link[i] == link)
                    break;
            m_link[i] = m_link[--m_nLink];
        }
        if (--m_refs == 0) {
            if (m_parent)
                m_parent->Release(&m_flags);
            BES_FREE(m_link);
            BES_FREE(m_68);
            BES_FREE(m_move);
            c_POS *t = this;
            if (t)
                HeapFree(g_110cb9f0, 0, t);
        }
    }

    inline float MaxScale()
    {
        if ((m_flags & 8) || (m_parent && m_parent->IsFlag8())) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 8;
            m_flags &= ~8;
            if (m_parent) {
                m_parent->GetScale(&m_scale);
                if (m_move) {
                    m_scale.x *= m_move->m_scale.x;
                    m_scale.y *= m_move->m_scale.y;
                    m_scale.z *= m_move->m_scale.z;
                }
            } else if (m_move) {
                m_scale.x = m_move->m_scale.x;
                m_scale.y = m_move->m_scale.y;
                m_scale.z = m_move->m_scale.z;
            } else
                m_scale.x = m_scale.y = m_scale.z = 1.0f;
            m_maxScale = max(m_scale.x, max(m_scale.y, m_scale.z));
        }
        return m_maxScale;
    }
};

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

// bounding sphere of an I3D object
struct s_RenSphere {
    c_Vector3 m_local;          // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_radius;             // +0x18
    c_POS *m_pos;               // +0x1c
    ulong m_flags;              // +0x20

    inline c_Vector3 &World()
    {
        if ((m_flags & 4) || (m_pos->m_flags & 4) || (m_pos->m_parent && m_pos->m_parent->IsFlag4())) {
            m_flags &= ~4;
            c_POS *pos = m_pos;
            pos->GetMatrix();
            m_world = LOG_10005de0(&m_local, pos->m_mat.m);
        }
        return m_world;
    }
};

struct s_NOD;

struct s_SPO_occDesign {
    int _00[5];
    ulong m_link;               // +0x14
};

struct s_SPO_nodRef {
    s_NOD *m_nod;               // +0x00
};

class I3D_obj {
public:
    virtual void A0(); virtual void A1(); virtual void A2(); virtual void A3();
    virtual void A4(); virtual void A5(); virtual void A6(); virtual void A7();
    virtual void A8(); virtual void A9(); virtual void A10();
    virtual void Set(int id, int a); // +0x2c

    int m_4;                    // +0x04
    s_SPO_nodRef *m_8;          // +0x08
    s_RenSphere *m_sphere;      // +0x0c
    int _10;
    int m_type;                 // +0x14
    int _18[10];
    s_SPO_occDesign *m_design;  // +0x40
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    int _08[20];
    ulong m_flags;              // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    I3D_obj *m_data;            // +0x80
};

struct s_SPO_ref {
    s_NOD *m_nod;               // +0x00
    c_POS *m_pos;               // +0x04
    ulong m_flags;              // +0x08
    int m_c;                    // +0x0c
    int m_10;                   // +0x10
};

struct _collision_design_template {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_vert;          // +0x08
    int m_refs;                 // +0x0c
};

struct s_SPO_design {
    _collision_design_template *m_tmpl; // +0x00
    s_SPO_ref *m_ref;           // +0x04
    c_Vector3 *m_vert;          // +0x08
    c_Vector3 m_pos;            // +0x0c
    float m_r;                  // +0x18
};

struct s_SPO_sector;

struct s_SPO_portal {
    s_SPO_sector *m_to;         // +0x00
    s_SPO_design *m_design;     // +0x04
    int _08[6];
    s_SPO_portal *m_next;       // +0x20
};

struct s_SPO_item {
    void *m_key;                // +0x00
    int _04[3];
    int m_refs;                 // +0x10
};

struct s_SPO_itemLink {
    s_SPO_item *m_item;         // +0x00
};

struct s_SPO_occluder {
    s_SPO_design *m_design;     // +0x00
};

struct s_SPO_sector {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    s_SPO_itemLink *m_items;    // +0x0c
    s_SPO_portal *m_portals;    // +0x10
    s_SPO_occluder *m_occl;     // +0x14
    s_SPO_design *m_design;     // +0x18
};

struct s_BTree { int _00[13]; };
struct s_OCT_tree { int _00[6]; };

class c_SPO {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
    c_Matrix m_mat;             // +0x18
    s_SPO_sector *m_cur;        // +0x58
    s_SPO_sector *m_list;       // +0x5c
    s_BTree m_tree;             // +0x60
    s_OCT_tree m_oct;           // +0x94
    ulong m_busy;               // +0xac

    s_SPO_sector *M_100fdac0(s_SPO_sector *sec, c_Vector3 *p);
    int M_100fdd30(s_SPO_sector *s);
    void M_100fdfc0(s_SPO_sector *s, s_SPO_portal *p); // 0x100fdfc0
};

extern s_SPO_item *g_10ff77ac;
extern s_SPO_sector *g_10ff77b0;
extern c_Vector3 g_10ff77a0;
extern float g_10ff7798;

void *LOG_100019c0(s_BTree *t, void *key, void *arg); // 0x100019c0
void LOG_10001aa0(s_BTree *t, void *key, void *v); // 0x10001aa0
float LOG_100d7c90(c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *tri, c_Vector3 *n, c_Vector3 *hit); // 0x100d7c90
void LOG_100f9f50(s_SPO_design *d); // 0x100f9f50
int LOG_101025b0(s_OCT_tree *t, c_Vector3 *p, float r, void *cb); // 0x101025b0
int LOG_101032e0(s_OCT_tree *t, s_SPO_sector *o); // 0x101032e0
s_SPO_item *LOG_10103900(s_SPO_item *it); // 0x10103900
int LOG_10103ca0(s_SPO_sector *s, s_SPO_item *it); // 0x10103ca0
int LOG_10103dd0(s_SPO_sector *s, s_SPO_occluder *o); // 0x10103dd0
s_SPO_sector *LOG_10103ea0(s_SPO_sector *s); // 0x10103ea0

// STUB: LOGS 0x100fc670 cross product temporaries, registers
int LOG_100fc670(s_SPO_sector *sec, float r)
{
    c_Vector3 dir(0.0f, 0.0f, -1.0f);
    if (sec->m_design) {
        LOG_100f9f50(sec->m_design);
        int cnt = 0;
        s_SPO_sector *found = 0;
        float best = 1e30f;
        int i = 0;
        while (i < sec->m_design->m_tmpl->m_nIdx) {
            c_Vector3 tri[3];
            tri[0] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            tri[1] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            tri[2] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            c_Vector3 n;
            n = LOG_Cross(tri[2] - tri[0], tri[1] - tri[0]);
            float t = LOG_100d7c90(&g_10ff77a0, &dir, tri, &n, 0);
            if (t > 0.0f) {
                if (t < 3.40282347e+38f)
                    cnt++;
                if (t < best) {
                    best = t;
                    found = sec;
                }
            }
        }
        if ((unsigned char)(cnt & 1)) {
            if (best < g_10ff7798) {
                g_10ff7798 = best;
                g_10ff77b0 = found;
            }
        }
    }
    return 0;
}

static __forceinline int Dirty100fc860(c_POS *p)
{
    if (p->m_flags & 4)
        return 1;
    c_POS *par = p->m_parent;
    if (par)
        return par->IsFlag4();
    return 0;
}
static __forceinline c_Vector3 &World100fc860(s_RenSphere *s)
{
    if ((s->m_flags & 4) || Dirty100fc860(s->m_pos)) {
        s->m_flags &= ~4;
        c_POS *pos = s->m_pos;
        pos->GetMatrix();
        s->m_world = LOG_10005de0(&s->m_local, pos->m_mat.m);
    }
    return s->m_world;
}

// FUNCTION: LOGS 0x100fc860
void LOG_100fc860(c_Vector3 *p, float *r, unsigned int n, s_NOD *nod)
{
    unsigned int i;
    if (nod->m_flags & 0x80000)
        return;
    I3D_obj *o;
    if (nod->m_type == 1 && nod->m_data) {
        o = nod->m_data;
        while (o->m_type == 2)
            o = o->m_8->m_nod->m_data;
        if (o->m_type != 2) {
            c_Vector3 c = World100fc860(o->m_sphere);
            float rad = o->m_sphere->m_radius;
            rad = nod->m_pos->MaxScale() * rad;
            for (i = 0; i < n; i++) {
                float x = c.x - p[i].x;
                float y = c.y - p[i].y;
                float z = c.z - p[i].z;
                float q = rad + r[i];
                if (x * x + y * y + z * z <= q * q) {
                    if (o->m_design)
                        o->m_design->m_link |= 4;
                    o->Set(0x20, 0);
                    break;
                }
            }
            if (i == n)
                o->Set(0x34, 0);
        }
    }
    for (i = 0; i < nod->m_nChild; i++)
        LOG_100fc860(p, r, n, nod->m_child[i]);
}

// STUB: LOGS 0x100fcf50 cross product temporaries, scheduling
void LOG_100fcf50(s_SPO_sector *sec, c_Vector3 *from, c_Vector3 *to, s_SPO_sector **secOut, c_Vector3 *out)
{
    if (!sec)
        return;
    c_Vector3 pos = *from;
    c_Vector3 d = *to;
    float best;
    do {
        best = 1.0f;
        s_SPO_sector *next = sec;
        for (s_SPO_portal *p = sec->m_portals; p; p = p->m_next) {
            if (p->m_design) {
                LOG_100f9f50(p->m_design);
                unsigned short i = 0;
                while (i < p->m_design->m_tmpl->m_nIdx) {
                    c_Vector3 tri[3];
                    tri[0] = p->m_design->m_vert[p->m_design->m_tmpl->m_idx[i++]];
                    tri[1] = p->m_design->m_vert[p->m_design->m_tmpl->m_idx[i++]];
                    tri[2] = p->m_design->m_vert[p->m_design->m_tmpl->m_idx[i++]];
                    c_Vector3 n;
                    n = LOG_Cross(tri[2] - tri[0], tri[1] - tri[0]);
                    if (d.x * n.x + d.y * n.y + d.z * n.z > 0.0f) {
                        float t = LOG_100d7c90(&pos, &d, tri, &n, 0);
                        if (t > 0.0f && t < best) {
                            next = p->m_to;
                            best = t;
                        }
                    }
                }
            }
        }
        sec = next;
        pos = pos + d * best;
        d = d * (1.0f - best);
    } while (best < 1.0f);
    *secOut = sec;
    *out = pos;
}

// STUB: LOGS 0x100fdac0 cross product temporaries, registers
s_SPO_sector *c_SPO::M_100fdac0(s_SPO_sector *sec, c_Vector3 *p)
{
    c_Vector3 dir(0.0f, 0.0f, -1.0f);
    if (sec && sec->m_design) {
        LOG_100f9f50(sec->m_design);
        int cnt = 0;
        s_SPO_sector *found = 0;
        float best = 1e30f;
        int i = 0;
        while (i < sec->m_design->m_tmpl->m_nIdx) {
            c_Vector3 tri[3];
            tri[0] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            tri[1] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            tri[2] = sec->m_design->m_vert[sec->m_design->m_tmpl->m_idx[i++]];
            c_Vector3 n;
            n = LOG_Cross(tri[2] - tri[0], tri[1] - tri[0]);
            float t = LOG_100d7c90(p, &dir, tri, &n, 0);
            if (t > 0.0f) {
                if (t < 3.40282347e+38f)
                    cnt++;
                if (t < best) {
                    best = t;
                    found = sec;
                }
            }
        }
        if ((unsigned char)(cnt & 1) && best < 1e30f && found)
            return found;
    }
    g_10ff77b0 = 0;
    g_10ff77a0 = *p;
    g_10ff7798 = 1e30f;
    m_busy |= 1;
    LOG_101025b0(&m_oct, p, 0.001f, LOG_100fc670);
    m_busy &= ~1;
    return g_10ff77b0;
}

// FUNCTION: LOGS 0x100fdd30
int c_SPO::M_100fdd30(s_SPO_sector *s)
{
    if (s->m_design) {
        LOG_101032e0(&m_oct, s);
        s_SPO_ref *r = s->m_design->m_ref;
        if (r) {
            r->m_pos->ReleaseI(&r->m_flags);
            free(r);
        }
    }
    while (s->m_portals)
        M_100fdfc0(s, s->m_portals);
    for (s_SPO_occluder *o = s->m_occl; o; o = s->m_occl) {
        s_SPO_ref *r;
        if (o->m_design && (r = o->m_design->m_ref) != 0) {
            r->m_pos->ReleaseI(&r->m_flags);
            free(r);
        }
        LOG_10103dd0(s, o);
    }
    while (s->m_items) {
        void *key = s->m_items->m_item->m_key;
        g_10ff77ac = 0;
        if (LOG_100019c0(&m_tree, &key, 0)) {
            LOG_10103ca0(s, g_10ff77ac);
            if (!g_10ff77ac->m_refs) {
                LOG_10001aa0(&m_tree, &key, g_10ff77ac);
                LOG_10103900(g_10ff77ac);
            }
        }
    }
    m_list = LOG_10103ea0(s);
    if (s == m_cur)
        m_cur = 0;
    return 0;
}
