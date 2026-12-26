// logs.dll: sector/portal world (c_SPO) and its walkers.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Matrix {
public:
    float m[4][4];
};

class c_Vector3 {
public:
    float x, y, z;
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    c_Vector3 *m_move;          // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    void *m_68;                 // +0x68

    void Release(ulong *link); // 0x10008250
    void GetMatrix(c_Matrix *out); // 0x100087b0

    inline void AddRefI(ulong *link)
    {
        if (link) {
            unsigned int n = m_nLink++;
            ulong **p = (ulong **)HeapAlloc(g_110cb9f0, 0, m_nLink * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
        m_refs++;
    }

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
};

struct s_SPO_portal;
struct s_SPO_sector;

struct s_BES_Portal {
    s_SPO_portal *m_portal;     // +0x00
    s_BES_Portal *m_other;      // +0x04
};

struct s_NODdata {
    s_SPO_sector *m_sector;     // +0x00
    s_BES_Portal *m_4;          // +0x04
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
    s_NODdata *m_data;          // +0x80

    void RemoveChildFar(s_NOD *c); // 0x10005a60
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

struct s_SPO_portal {
    s_SPO_sector *m_to;         // +0x00
    s_SPO_design *m_design;     // +0x04
    int _08[6];
    s_SPO_portal *m_next;       // +0x20
};

struct s_SPO_sector {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    void *m_items;              // +0x0c
    s_SPO_portal *m_portals;    // +0x10
    void *m_occl;               // +0x14
    s_SPO_design *m_design;     // +0x18
};

struct s_BTree { int _00[13]; };
struct s_OCT_tree { int _00[6]; };

struct s_I3D_obj_seclink {
    s_SPO_sector *m_sector;     // +0x00
    s_I3D_obj_seclink *m_next;  // +0x04
};

struct s_I3D_obj_seclink_init {
    int _00[4];
    s_I3D_obj_seclink_init *m_next; // +0x10
};

struct s_SPO_occBox {
    int _00[4];
    c_Vector3 *m_vert;          // +0x10
};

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

    int M_100fccc0();
    s_SPO_sector *M_100fcd90(_collision_design_template *t, s_NOD *n);
    int M_100fced0(c_Vector3 *p);
    void M_100fd9f0(s_SPO_sector *s);
    s_SPO_sector *M_100fda40(c_Vector3 *p);
    void M_100fdd30(s_SPO_sector *s); // 0x100fdd30
    void M_100fdfc0(s_SPO_sector *s, s_SPO_portal *p);
    int M_100fe0e0();

    inline void Reset()
    {
        m_cur = 0;
        m_pos.x = 0;
        m_pos.y = 0;
        m_pos.z = 0;
        m_dir.x = 0;
        m_dir.y = 0;
        m_dir.z = 1.0f;
        for (int i = 0; i < 1; i++) {
            m_mat.m[0][0] = 1.0f; m_mat.m[0][1] = 0; m_mat.m[0][2] = 0; m_mat.m[0][3] = 0;
            m_mat.m[1][0] = 0; m_mat.m[1][1] = 1.0f; m_mat.m[1][2] = 0; m_mat.m[1][3] = 0;
            m_mat.m[2][0] = 0; m_mat.m[2][1] = 0; m_mat.m[2][2] = 1.0f; m_mat.m[2][3] = 0;
            m_mat.m[3][0] = 0; m_mat.m[3][1] = 0; m_mat.m[3][2] = 0; m_mat.m[3][3] = 1.0f;
        }
    }

    inline void UpdateOct(s_SPO_sector *s);
};

class c_SPO_Walker {
public:
    c_SPO *m_spo;               // +0x00
    ulong m_refs;               // +0x04
    c_Vector3 m_pos;            // +0x08
    float m_r;                  // +0x14
    s_SPO_sector *m_sector;     // +0x18
    s_I3D_obj_seclink *m_links; // +0x1c

    c_SPO_Walker(c_SPO *s);
    void M_100fe190();
    void M_100fe270(c_Vector3 *p, float r);
    void M_100fe2d0(c_Vector3 *d);
};

struct s_SPOlight {
    int _00[3];
    float m_r;                  // +0x0c
    int _10[4];
    ulong m_flags;              // +0x20
    c_POS *m_24;                // +0x24
    c_Vector3 m_28;             // +0x28
};

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

class c_RenDev {
public:
    V16(A) V16(B) V16(C) V16(D) V16(E) V16(F) V16(G) V16(H) V16(I) V16(J) V16(K)
    V4(L) V4(M) V4(N)
    virtual void V2f0(s_SPOlight *l, int a); // +0x2f0
    virtual void V2f4(s_SPOlight *l, int a); // +0x2f4
    virtual void V2f8();
    virtual int *V2fc(s_SPOlight *l);   // +0x2fc
};

extern c_RenDev *g_1036f8a0;
extern s_NOD *g_10240f28;
extern void (__cdecl *g_1018f094)(struct s_NOD *,int,void *);
#define g_1018f094 (*(s_NOD *(**)(int, int, void *))&g_1018f094)
extern struct s_SPO_item *g_10ff77ac;
#define g_10ff77ac (*(int *)&g_10ff77ac)
extern s_SPO_sector *g_10ff77b0;
extern c_Vector3 g_10ff77a0;
extern float g_10ff7798;
extern unsigned short g_1018111c[12][3];

void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
int LOG_100012a0(s_BTree *t, int order, int keySize, void *cmp, void *add, void *find, void *remove, void *fr); // 0x100012a0
int LOG_10002310(s_BTree *t); // 0x10002310
int LOG_1008d6f0(void *a, void *b); // 0x1008d6f0
void *LOG_1008d710(void *list, void *v); // 0x1008d710
void *LOG_1008d730(void *list, void *v); // 0x1008d730
int LOG_100f9d90(c_Vector3 *p, float r, s_SPO_design *d); // 0x100f9d90
void LOG_100f9f50(s_SPO_design *d); // 0x100f9f50
int LOG_100fc670(void *a, float b); // 0x100fc670
void LOG_100fcf50(s_SPO_sector *sec, c_Vector3 *from, c_Vector3 *d, s_SPO_sector **secOut, c_Vector3 *out); // 0x100fcf50
int LOG_100ffe60(s_OCT_tree *t, c_Vector3 *pos, float size, int depth); // 0x100ffe60
int LOG_100ffea0(s_OCT_tree *t, s_SPO_sector *o, c_Vector3 *p, float r); // 0x100ffea0
int LOG_101025b0(s_OCT_tree *t, c_Vector3 *p, float r, void *cb); // 0x101025b0
int LOG_101032e0(s_OCT_tree *t, s_SPO_sector *o); // 0x101032e0
int LOG_10103550(s_OCT_tree *t); // 0x10103550
int LOG_10103720(); // 0x10103720
int LOG_10103740(); // 0x10103740
_collision_design_template *LOG_10103760(int nIdx, int nVert); // 0x10103760
s_SPO_sector *LOG_101039a0(s_SPO_sector *list, _collision_design_template *t, s_SPO_ref *ref); // 0x101039a0
int LOG_10103d00(s_SPO_sector *s, s_SPO_portal *p); // 0x10103d00

inline void c_SPO::UpdateOct(s_SPO_sector *s)
{
    if (s->m_design && 0 == (m_busy & 1)) {
        LOG_101032e0(&m_oct, s);
        LOG_100ffea0(&m_oct, s, &s->m_design->m_pos, s->m_design->m_r);
    }
}

inline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

inline float VDistSqR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

static inline s_NOD *PORTAL_Nod(s_BES_Portal *p)
{
    return p->m_portal->m_design->m_ref->m_nod;
}

static inline void PORTAL_Remove(s_BES_Portal *p)
{
    s_NOD *n = PORTAL_Nod(p);
    n->m_parent->RemoveChildFar(n);
    BES_ReleaseNOD(n);
}

// FUNCTION: LOGS 0x100fba20
int LOG_100fba20(s_BES_Portal *p)
{
    return PORTAL_Nod(p)->m_parent == g_10240f28;
}

// FUNCTION: LOGS 0x100fba40
void LOG_100fba40(s_BES_Portal *p)
{
    PORTAL_Remove(p);
}

// FUNCTION: LOGS 0x100fba70
void LOG_100fba70(s_BES_Portal *a, s_BES_Portal *b)
{
    a->m_other = b;
    b->m_other = a;
    a->m_portal->m_to = b->m_portal->m_design->m_ref->m_nod->m_parent->m_data->m_sector;
    b->m_portal->m_to = a->m_portal->m_design->m_ref->m_nod->m_parent->m_data->m_sector;
}

// FUNCTION: LOGS 0x100fbac0
int LOG_100fbac0(s_NOD *n, s_NOD *root, s_NOD **out)
{
    if (!n) {
        n = root;
        while (n->m_parent)
            n = n->m_parent;
    }
    if (n->m_type == 14 && n != root && n->m_data->m_sector) {
        c_Matrix ma, mb;
        c_POS *pa = n->m_pos;
        c_POS *pb = root->m_pos;
        pa->GetMatrix(&ma);
        c_Vector3 a = MatPos(&pa->m_mat);
        pb->GetMatrix(&mb);
        c_Vector3 b = MatPos(&pb->m_mat);
        if (VDistSqR(a, b) <= 0.05f) {
            if (((s_BES_Portal *)n->m_data)->m_portal->m_to == g_10240f28->m_data->m_sector) {
                *out = n;
                return 1;
            }
            if (!*out)
                *out = n;
        }
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (n->m_child[i] && LOG_100fbac0(n->m_child[i], root, out))
            return 1;
    return 0;
}

// FUNCTION: LOGS 0x100fbc60
_collision_design_template *LOG_100fbc60(s_SPO_occBox *b)
{
    _collision_design_template *t = LOG_10103760(36, 8);
    t->m_refs++;
    int k = 0;
    unsigned int i;
    for (i = 0; i < 12; i++)
        for (int j = 0; j < 3; j++)
            t->m_idx[k++] = g_1018111c[i][j];
    for (i = 0; i < t->m_nVert; i++) {
        t->m_vert[i].x = b->m_vert[i].x;
        t->m_vert[i].y = b->m_vert[i].y;
        t->m_vert[i].z = b->m_vert[i].z;
    }
    return t;
}

// FUNCTION: LOGS 0x100fcaf0
void LOG_100fcaf0(c_Vector3 *p, float *r, unsigned int n, s_NOD *nod)
{
    unsigned int i;
    if (nod->m_flags & 0x80000)
        return;
    s_SPOlight *l;
    if (nod->m_type == 7 && (l = (s_SPOlight *)nod->m_data) != 0) {
        c_Vector3 c;
        if (0 != (l->m_flags & 0x80))
            c = l->m_28;
        else
            c = *l->m_24->m_move;
        float lr = l->m_r;
        for (i = 0; i < n; i++) {
            float d = VDistSqR(c, p[i]);
            float q = lr + r[i];
            if (d <= q * q) {
                int *x;
                while ((x = g_1036f8a0->V2fc(l)) != 0)
                    g_1036f8a0->V2f0(l, *x);
                g_1036f8a0->V2f4(l, 0);
                break;
            }
        }
    }
    for (i = 0; i < nod->m_nChild; i++)
        LOG_100fcaf0(p, r, n, nod->m_child[i]);
}

// FUNCTION: LOGS 0x100fcc50
s_I3D_obj_seclink *COM_SPO_CompileSecListInitialization(s_I3D_obj_seclink_init *p)
{
    s_I3D_obj_seclink *list = 0;
    while (p) {
        s_NOD *n = g_1018f094(0, 8, p);
        if (n) {
            s_I3D_obj_seclink *l = (s_I3D_obj_seclink *)HeapAlloc(g_110cb9f0, 0, sizeof(s_I3D_obj_seclink));
            l->m_sector = n->m_data->m_sector;
            l->m_next = list;
            list = l;
        }
        s_I3D_obj_seclink_init *t = p;
        p = p->m_next;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
    return list;
}

int LOG_100fcd80(int a);

// FUNCTION: LOGS 0x100fccc0
int c_SPO::M_100fccc0()
{
    LOG_10103720();
    LOG_100012a0(&m_tree, 3, 4, LOG_1008d6f0, LOG_1008d710, LOG_100fcd80, LOG_1008d730, LOG_1008d730);
    c_Vector3 z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    LOG_100ffe60(&m_oct, &z, 1000.0f, 10);
    Reset();
    m_list = 0;
    m_busy = 0;
    return 0;
}

// FUNCTION: LOGS 0x100fcd80
int LOG_100fcd80(int a)
{
    g_10ff77ac = a;
    return 1;
}

// FUNCTION: LOGS 0x100fcd90
s_SPO_sector *c_SPO::M_100fcd90(_collision_design_template *t, s_NOD *n)
{
    s_SPO_ref *r;
    if (t) {
        r = (s_SPO_ref *)malloc(sizeof(s_SPO_ref));
        r->m_nod = n;
        r->m_pos = n->m_pos;
        r->m_pos->AddRefI(&r->m_flags);
        r->m_flags = 4;
        r->m_c = 0;
        r->m_10 = 0;
    } else
        r = 0;
    m_list = LOG_101039a0(m_list, t, r);
    m_list->m_0 = 0;
    m_list->m_8 = 0;
    m_list->m_4 = 0;
    if (m_list->m_design) {
        LOG_100f9f50(m_list->m_design);
        UpdateOct(m_list);
    }
    return m_list;
}

// FUNCTION: LOGS 0x100fced0
int c_SPO::M_100fced0(c_Vector3 *p)
{
    if (!m_cur)
        return -1;
    s_SPO_sector *s;
    c_Vector3 d, o;
    d.x = p->x - m_pos.x;
    d.y = p->y - m_pos.y;
    d.z = p->z - m_pos.z;
    LOG_100fcf50(m_cur, &m_pos, &d, &s, &o);
    m_cur = s;
    m_pos.x = o.x;
    m_pos.y = o.y;
    m_pos.z = o.z;
    return 0;
}

// FUNCTION: LOGS 0x100fd9f0
void c_SPO::M_100fd9f0(s_SPO_sector *s)
{
    UpdateOct(s);
}

// FUNCTION: LOGS 0x100fda40
s_SPO_sector *c_SPO::M_100fda40(c_Vector3 *p)
{
    g_10ff77b0 = 0;
    g_10ff77a0 = *p;
    g_10ff7798 = 1e30f;
    m_busy |= 1;
    LOG_101025b0(&m_oct, p, 0.001f, LOG_100fc670);
    m_busy &= ~1;
    return g_10ff77b0;
}

// FUNCTION: LOGS 0x100fdfc0
void c_SPO::M_100fdfc0(s_SPO_sector *s, s_SPO_portal *p)
{
    s_SPO_ref *r;
    if (p->m_design && (r = p->m_design->m_ref) != 0) {
        s_NODdata *d;
        if (r->m_nod && (d = r->m_nod->m_data) != 0 && d->m_4) {
            d->m_4->m_other = 0;
            if (PORTAL_Nod(d->m_4)->m_parent == g_10240f28)
                PORTAL_Remove(d->m_4);
        }
        r->m_pos->ReleaseI(&r->m_flags);
        free(r);
    }
    LOG_10103d00(s, p);
}

// FUNCTION: LOGS 0x100fe0e0
int c_SPO::M_100fe0e0()
{
    Reset();
    while (m_list)
        M_100fdd30(m_list);
    LOG_10103550(&m_oct);
    LOG_10002310(&m_tree);
    LOG_10103740();
    m_busy = 0;
    return 0;
}

// FUNCTION: LOGS 0x100fe170
c_SPO_Walker::c_SPO_Walker(c_SPO *s)
{
    m_spo = s;
    m_sector = 0;
    m_links = 0;
    m_refs = 1;
}

// FUNCTION: LOGS 0x100fe190
void c_SPO_Walker::M_100fe190()
{
    if (!m_sector)
        return;
    s_I3D_obj_seclink *spare = m_links;
    if (spare)
        spare = spare->m_next;
    else
        m_links = (s_I3D_obj_seclink *)HeapAlloc(g_110cb9f0, 0, sizeof(s_I3D_obj_seclink));
    m_links->m_sector = m_sector;
    m_links->m_next = 0;
    s_I3D_obj_seclink *c = m_links;
    do {
        for (s_SPO_portal *p = c->m_sector->m_portals; p; p = p->m_next) {
            s_I3D_obj_seclink *q;
            for (q = m_links; q; q = q->m_next)
                if (q->m_sector == p->m_to)
                    break;
            if (q)
                continue;
            if (LOG_100f9d90(&m_pos, m_r, p->m_design) == 1) {
                s_I3D_obj_seclink *n;
                if (spare) {
                    n = spare;
                    spare = spare->m_next;
                } else
                    n = (s_I3D_obj_seclink *)HeapAlloc(g_110cb9f0, 0, sizeof(s_I3D_obj_seclink));
                n->m_sector = p->m_to;
                n->m_next = c->m_next;
                c->m_next = n;
            }
        }
        c = c->m_next;
    } while (c);
    while (spare) {
        s_I3D_obj_seclink *t = spare;
        spare = spare->m_next;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

// FUNCTION: LOGS 0x100fe270
void c_SPO_Walker::M_100fe270(c_Vector3 *p, float r)
{
    m_pos = *p;
    m_r = r;
    if (m_spo) {
        m_sector = m_spo->M_100fda40(&m_pos);
        if (!m_sector)
            m_sector = g_10240f28->m_data->m_sector;
    }
    M_100fe190();
}

// FUNCTION: LOGS 0x100fe2d0
void c_SPO_Walker::M_100fe2d0(c_Vector3 *d)
{
    if (m_sector) {
        s_SPO_sector *s;
        c_Vector3 o;
        LOG_100fcf50(m_sector, &m_pos, d, &s, &o);
        m_sector = s;
        m_pos = o;
    }
    M_100fe190();
}
