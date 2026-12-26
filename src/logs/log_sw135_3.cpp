// logs.dll: COM_SPO, brings the world corners of a design up to date: portals and sectors follow their node.
#include <math.h>
#include "log_phs.h"

typedef unsigned long ulong;

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    int _04[30];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
};

struct s_SPO_sector;
struct s_BES_Portal;

// sprite kept by the design of a node
struct s_SPO_sprite {
    c_Vector3 m_local;          // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_size;               // +0x18
    c_LogNode *m_pos;           // +0x1c
    ulong m_flags;              // +0x20
};

struct s_SPO_spriteRef {
    int _00[3];
    s_SPO_sprite *m_sprite;     // +0x0c
};

struct s_SPO_ref {
    s_NOD *m_nod;               // +0x00
    c_LogNode *m_pos;           // +0x04
    ulong m_flags;              // +0x08  4 = moved
    int m_c;                    // +0x0c  sprite
    s_SPO_spriteRef *m_10;      // +0x10
};

struct _collision_design_template {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_vert;          // +0x08
};

struct s_SPO_design {
    _collision_design_template *m_tmpl; // +0x00
    s_SPO_ref *m_ref;           // +0x04
    c_Vector3 *m_vert;          // +0x08
    c_Vector3 m_pos;            // +0x0c
    float m_r;                  // +0x18
};

struct s_SPO_cam {
    c_Vector3 m_pos;            // +0x00
    int _0c;
    float m_near;               // +0x10
    int _14[4];
    c_Vector3 m_dir;            // +0x24
    c_Vector3 m_up;             // +0x30
};

struct s_SPO_sector {
    int _00[6];
    s_SPO_design *m_design;     // +0x18
};

struct s_OCT_tree { int _00[6]; };

int LOG_100ffea0(s_OCT_tree *t, s_SPO_sector *o, c_Vector3 *p, float r); // 0x100ffea0
int LOG_101032e0(s_OCT_tree *t, s_SPO_sector *o); // 0x101032e0

class c_SPO {
public:
    int _00[37];
    s_OCT_tree m_oct;           // +0x94
    ulong m_busy;               // +0xac

    inline void UpdateOct(s_SPO_sector *s)
    {
        if (s->m_design && 0 == (m_busy & 1)) {
            LOG_101032e0(&m_oct, s);
            LOG_100ffea0(&m_oct, s, &s->m_design->m_pos, s->m_design->m_r);
        }
    }
};

class c_POS {
public:
    void GetScale(c_Vector3 *out); // 0x10008670
};

extern s_SPO_cam g_10ff76a8;
extern c_SPO g_10ff76e8;
extern s_NOD *g_10240f28;

void LOG_100fa860(s_BES_Portal *a, s_BES_Portal *b); // 0x100fa860
int LOG_100fbac0(s_NOD *n, s_NOD *root, s_NOD **out); // 0x100fbac0

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
void LOG_100fa770(c_Vector3 *v, unsigned short n, c_Vector3 *c, float *r); // 0x100fa770

static __forceinline c_Vector3 SPO_Xform(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

static __forceinline c_Vector3 SPO_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline c_Vector3 SPO_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 SPO_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 SPO_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// STUB: LOGS 0x100f9f50 complete; x87 order and stack slots of the camera quad
void LOG_100f9f50(s_SPO_design *d)
{
    s_SPO_ref *ref = d->m_ref;
    if (!ref)
        return;
    if (!ref->m_c) {
        if (0 == (ref->m_flags & 4))
            return;
        ref->m_flags &= ~4;
        _collision_design_template *t = d->m_tmpl;
        for (unsigned int i = 0; i < t->m_nVert; i++) {
            c_Matrix m = ref->m_pos->GetMat();
            c_Vector3 v = SPO_Xform(t->m_vert[i], m);
            d->m_vert[i].x = v.x;
            d->m_vert[i].y = v.y;
            d->m_vert[i].z = v.z;
        }
        LOG_100fa770(d->m_vert, t->m_nVert, &d->m_pos, &d->m_r);
        s_NOD *nod = ref->m_nod;
        if (nod->m_type == 0xe) {
            if (nod->m_parent != g_10240f28) {
                s_NOD *other = 0;
                LOG_100fbac0(0, nod, &other);
                if (!other)
                    LOG_100fa860((s_BES_Portal *)nod->m_data, 0);
                else
                    LOG_100fa860((s_BES_Portal *)nod->m_data, (s_BES_Portal *)other->m_data);
            }
        } else if (nod->m_type == 0xd) {
            s_SPO_sector *sec = *(s_SPO_sector **)nod->m_data;
            if (sec)
                g_10ff76e8.UpdateOct(sec);
        }
        return;
    }

    s_SPO_spriteRef *sr = ref->m_10;
    if (!sr)
        return;
    s_SPO_sprite *sp = sr->m_sprite;
    if ((sp->m_flags & 4) || (sp->m_pos->m_flags & 4) || (sp->m_pos->m_parent && sp->m_pos->m_parent->M_10008790())) {
        sp->m_flags &= ~4;
        c_LogNode *n = sp->m_pos;
        n->M_100087b0();
        sp->m_world = LOG_10005de0(&sp->m_local, (float *)&n->m_mat);
    }
    c_Vector3 w = sp->m_world;
    sp = ref->m_10->m_sprite;
    c_LogNode *n = sp->m_pos;
    ((c_POS *)n)->GetScale(0);
    float r = *(float *)&n->_4c[3] * sp->m_size;

    c_Vector3 dv = SPO_Sub(g_10ff76a8.m_pos, w);
    float len2 = dv.z * dv.z + dv.y * dv.y + dv.x * dv.x;
    float h = len2 - r * r;
    c_Vector3 a, b;
    float s1;
    if (h > 0.0f) {
        c_Vector3 side = SPO_Cross(g_10ff76a8.m_up, g_10ff76a8.m_dir);
        c_Vector3 c = SPO_Cross(side, dv);
        a = SPO_Cross(dv, c);
        b = SPO_Cross(a, dv);
        s1 = (float)sqrt(len2 / ((a.z * a.z + a.y * a.y + a.x * a.x) * h)) * r;
        r = (float)sqrt(len2 / ((b.z * b.z + b.y * b.y + b.x * b.x) * h)) * r;
    } else {
        r = 1.0f;
        float k = g_10ff76a8.m_near + 0.001f;
        w = SPO_Add(SPO_Mul(g_10ff76a8.m_dir, k), g_10ff76a8.m_pos);
        a = SPO_Cross(g_10ff76a8.m_up, g_10ff76a8.m_dir);
        b = g_10ff76a8.m_up;
        s1 = 1.0f;
    }

    c_Vector3 as, bs, lo;
    as.x = a.x * s1;
    lo.x = w.x - as.x;
    bs.x = b.x * r;
    d->m_vert[0].x = lo.x - bs.x;
    as.y = a.y * s1;
    lo.y = w.y - as.y;
    bs.y = b.y * r;
    d->m_vert[0].y = lo.y - bs.y;
    as.z = a.z * s1;
    lo.z = w.z - as.z;
    bs.z = b.z * r;
    d->m_vert[0].z = lo.z - bs.z;
    d->m_vert[1].x = as.x + w.x - bs.x;
    d->m_vert[1].y = as.y + w.y - bs.y;
    d->m_vert[1].z = as.z + w.z - bs.z;
    d->m_vert[2].x = bs.x + as.x + w.x;
    d->m_vert[2].y = bs.y + as.y + w.y;
    d->m_vert[2].z = bs.z + as.z + w.z;
    d->m_vert[3].x = bs.x + lo.x;
    d->m_vert[3].y = bs.y + lo.y;
    d->m_vert[3].z = bs.z + lo.z;
}
