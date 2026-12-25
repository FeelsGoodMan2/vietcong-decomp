// logs.dll: making the world side of a sector portal.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)
#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    c_Matrix GetMatrix(); // 0x100087b0
};

struct s_SPO_sector;
struct s_SPO_portal;
struct s_NOD;

struct s_NODdata {
    s_SPO_sector *m_sector;     // +0x00
};

struct s_NOD {
    void *m_scene;              // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[2];
    unsigned int m_50;          // +0x50
    int m_54;                   // +0x54
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74[2];
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
    int _84[7];
};

struct s_SPO_tmpl {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_vert;          // +0x08
    int m_refs;                 // +0x0c
};

// node reference kept by the collision design instance
struct s_SPO_ref {
    s_NOD *m_nod;               // +0x00
    c_POS *m_pos;               // +0x04
    unsigned long m_flags;      // +0x08
    int m_c;                    // +0x0c
    int m_10;                   // +0x10
};

struct s_SPO_design {
    s_SPO_tmpl *m_tmpl;         // +0x00
    s_SPO_ref *m_ref;           // +0x04
};

struct s_BES_Portal {
    s_SPO_portal *m_portal;     // +0x00
    s_BES_Portal *m_other;      // +0x04
    int m_8;                    // +0x08
    float m_c;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    unsigned char m_18, m_19, m_1a; // +0x18
    int m_flags;                // +0x1c
    s_SPO_tmpl *m_tmpl;         // +0x20
};

extern s_NOD *g_10240f28;       // the world
extern unsigned int g_10ff77b4; // last node id

void BES_NOD_SetParent(s_NOD *n, s_NOD *parent); // 0x10005990
void LOG_10004b50(s_NOD *n, s_SPO_tmpl *t); // 0x10004b50
void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m); // 0x10012b80
s_SPO_tmpl *LOG_10103760(int nIdx, int nVert); // 0x10103760
s_SPO_portal *LOG_10103af0(s_SPO_sector *a, s_SPO_sector *b, s_SPO_tmpl *t, void *ref, int fl, float n, float f); // 0x10103af0

static inline void POS_AddLink(c_POS *p, unsigned long *link)
{
    if (link) {
        unsigned int n = p->m_nLink++;
        unsigned long **a = (unsigned long **)HeapAlloc(g_110cb9f0, 0, p->m_nLink * 4);
        if (p->m_link) {
            memcpy(a, p->m_link, n * 4);
            BES_FREE(p->m_link);
        }
        p->m_link = a;
        a[n] = link;
    }
    p->m_refs++;
}

static inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < t->m_nLink; i++)
            if (t->m_link[i] == link)
                break;
        t->m_link[i] = t->m_link[--t->m_nLink];
    }
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

static inline void POS_SetParent(c_POS *p, c_POS *parent)
{
    if (p->m_parent)
        POS_ReleaseIn(p->m_parent, &p->m_flags);
    p->m_parent = parent;
}

static inline void POS_Init(c_POS *p)
{
    memset(p, 0, sizeof(c_POS));
    p->m_parent = 0;
    p->m_refs = 1;
    p->m_nLink = 0;
    p->m_link = 0;
    p->m_move = 0;
    p->m_flags = 0;
    p->m_68 = 0;
    p->m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
    memset(p->m_move, 0, sizeof(s_POS_move));
    p->m_move->m_scale.x = p->m_move->m_scale.y = p->m_move->m_scale.z = 1.0f;
    memset(p->m_mat, 0, sizeof(p->m_mat));
    p->m_mat[0] = 1.0f;
    p->m_mat[5] = 1.0f;
    p->m_mat[10] = 1.0f;
    p->m_mat[15] = 1.0f;
    p->m_flags |= 0xc;
}

static inline void NOD_SetId(s_NOD *n)
{
    if (++g_10ff77b4 == 0) {
        for (unsigned short i = 0; i < g_10240f28->m_nChild; i++) {
            g_10240f28->m_child[i]->m_50 = ++g_10ff77b4;
            g_10240f28->m_child[i]->m_54 = 0;
        }
        ++g_10ff77b4;
    }
    n->m_50 = g_10ff77b4;
    n->m_54 = 0;
}

static inline s_SPO_ref *REF_New(s_NOD *n)
{
    s_SPO_ref *r = (s_SPO_ref *)malloc(sizeof(s_SPO_ref));
    r->m_nod = n;
    r->m_pos = n->m_pos;
    POS_AddLink(r->m_pos, &r->m_flags);
    r->m_flags = 4;
    r->m_c = 0;
    r->m_10 = 0;
    return r;
}

static inline s_SPO_portal *SPO_AddPortal(s_SPO_sector *a, s_SPO_sector *b, s_SPO_tmpl *t, int fl, float nr, float fr, s_NOD *n)
{
    s_SPO_ref *r = REF_New(n);
    return LOG_10103af0(a, b, t, r, fl, nr, fr);
}

// STUB: LOGS 0x100f9890 registers and stack slots; complete logic
s_BES_Portal *LOG_100f9890(s_SPO_design *d, int *flags, float *c, float *f10, float *f14, unsigned char *b18, unsigned char *b19, unsigned char *b1a)
{
    s_SPO_tmpl *t = LOG_10103760(d->m_tmpl->m_nIdx, d->m_tmpl->m_nVert);
    unsigned short i;
    for (i = 0; i < t->m_nIdx; i += 3) {
        t->m_idx[i] = d->m_tmpl->m_idx[i];
        t->m_idx[i + 1] = d->m_tmpl->m_idx[i + 2];
        t->m_idx[i + 2] = d->m_tmpl->m_idx[i + 1];
    }
    for (i = 0; i < t->m_nVert; i++)
        t->m_vert[i] = d->m_tmpl->m_vert[i];
    s_SPO_ref *ref = d->m_ref;
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    strcpy(n->m_name, "World portal!");
    n->m_entity = n;
    n->m_flags = 0x80000;
    n->m_type = 0xe;
    NOD_SetId(n);
    n->m_pos = (c_POS *)BES_Alloc(sizeof(c_POS));
    memset(n->m_pos, 0, sizeof(c_POS));
    POS_Init(n->m_pos);
    POS_SetParent(n->m_pos, 0);
    c_Matrix m;
    m = ref->m_pos->GetMatrix();
    BES_POS_FillMoveFromMatrix(n->m_pos, &m);
    n->m_data = BES_Alloc(sizeof(s_BES_Portal));
    memset(n->m_data, 0, sizeof(s_BES_Portal));
    s_BES_Portal *p = (s_BES_Portal *)n->m_data;
    p->m_flags = flags ? *flags : 1;
    float v = c ? *c : 500.0f;
    p->m_c = v;
    p->m_10 = (f10 && v > *f10) ? *f10 : v;
    p->m_14 = (f14 && v > *f14) ? *f14 : v;
    p->m_18 = b18 ? *b18 : 0;
    p->m_19 = b19 ? *b19 : 0;
    p->m_1a = b1a ? *b1a : 0;
    p->m_tmpl = t;
    t->m_refs++;
    p->m_portal = SPO_AddPortal(((s_NODdata *)g_10240f28->m_data)->m_sector, 0, p->m_tmpl, p->m_flags & 1, p->m_c, p->m_10, n);
    BES_NOD_SetParent(n, g_10240f28);
    LOG_10004b50(n, t);
    return p;
}
