// logs.dll: COM_SPO_* sector/portal interface and SPO_WALKER_*.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    void *m_move;               // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[8];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
};

// node reference kept by the collision design instance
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
    void *m_1c;                 // +0x1c
};

struct s_SPO_item {
    void *m_item;               // +0x00
    s_SPO_design *m_design;     // +0x04
    void *m_8;                  // +0x08
    int m_frame;                // +0x0c
    int m_refs;                 // +0x10
};

struct s_SPO_occluder {
    s_SPO_design *m_design;     // +0x00
    void *m_4;                  // +0x04
    s_SPO_occluder *m_next;     // +0x08
};

struct s_SPO_portal {
    struct s_SPO_sector *m_to;  // +0x00
    s_SPO_design *m_design;     // +0x04
    int m_flags;                // +0x08
    float m_near;               // +0x0c
    float m_far;                // +0x10
    float m_dist;               // +0x14
    void *m_18;                 // +0x18
    int m_frame;                // +0x1c
    s_SPO_portal *m_next;       // +0x20
};

struct s_SPO_sector {
    void *m_0;                  // +0x00
    int m_4;                    // +0x04
    void *m_8;                  // +0x08
    void *m_items;              // +0x0c
    s_SPO_portal *m_portals;    // +0x10
    s_SPO_occluder *m_occl;     // +0x14
    s_SPO_design *m_design;     // +0x18
    int m_frame;                // +0x1c
    int m_frameIn;              // +0x20
    s_SPO_sector *m_next;       // +0x24
    s_SPO_sector *m_prev;       // +0x28
    void *m_user;               // +0x2c
};

struct s_BES_Portal {
    s_SPO_portal *m_portal;     // +0x00
    int _04[2];
    float m_near;               // +0x0c
    float m_far;                // +0x10
    float m_14;                 // +0x14
    int _18;
    ulong m_flags;              // +0x1c
    _collision_design_template *m_tmpl; // +0x20
};

struct s_BES_Sector {
    s_SPO_sector *m_sector;     // +0x00
    int _04[2];
    _collision_design_template *m_tmpl; // +0x0c
};

struct s_BES_Occluder {
    s_SPO_occluder *m_occl;     // +0x00
    int _04;
    _collision_design_template *m_tmpl; // +0x08
};

struct s_BTree {
    int _00[13];
};

struct s_SPO_Location;

struct s_SPO_mat {
    float m[16];
};

struct s_SPO_cam {
    c_Vector3 m_0;              // +0x00
    int _0c[6];
    c_Vector3 m_pos;            // +0x24
    int _30[4];
};

class c_SPO {
public:
    int _00[3];
    c_Vector3 m_camPos;         // +0x0c
    s_SPO_mat m_mat;            // +0x18
    s_SPO_sector *m_cur;        // +0x58
    s_SPO_sector *m_list;       // +0x5c
    s_BTree m_tree;             // +0x60

    void M_100fccc0(); // 0x100fccc0
    s_SPO_sector *M_100fcd90(_collision_design_template *t, s_NOD *n); // 0x100fcd90
    void M_100fced0(s_SPO_cam *cam); // 0x100fced0
    s_SPO_sector *M_100fda40(c_Vector3 *p); // 0x100fda40
    s_SPO_sector *M_100fdac0(void *sec, c_Vector3 *p); // 0x100fdac0
    void M_100fdd30(void *sec); // 0x100fdd30
    void M_100fdfc0(void *sec, void *portal); // 0x100fdfc0
    void M_100fe0e0(); // 0x100fe0e0

    inline void SetCam(c_Vector3 *p, s_SPO_mat *m)
    {
        if (p)
            m_camPos = *p;
        if (m)
            m_mat = *m;
    }
    inline void SetSector(s_SPO_sector **s)
    {
        if (s)
            m_cur = *s;
    }
};

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual ulong GetWidth(); // +0x3c
    virtual ulong GetHeight(); // +0x40
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual s_SPO_mat *GetMat(); // +0x68
    virtual void v27();
    virtual s_SPO_cam *GetCam(); // +0x70
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49();
    virtual void Print(void *s, int n, int a, int b, int c, int d, int e, int f); // +0xc8
};

extern HANDLE g_110cb9f0;
extern s_NOD *g_10240f28;
extern c_RenDev *g_1036f8a0;
extern c_SPO g_10ff76e8;
extern s_SPO_item *g_10ff77ac;
extern s_SPO_cam g_10ff76a8;
extern s_SPO_mat g_10ff7668;

int LOG_100019c0(s_BTree *t, void *key, void *v); // 0x100019c0
int LOG_10001370(s_BTree *t, void *key, void *v); // 0x10001370
void LOG_10001aa0(s_BTree *t, void *key, void *v); // 0x10001aa0
int LOG_100e9fd0(); // 0x100e9fd0
void LOG_100f9f50(s_SPO_design *d); // 0x100f9f50
void LOG_100fc860(c_Vector3 *p, float *r, unsigned int n, s_NOD *nod); // 0x100fc860
void LOG_100fcaf0(c_Vector3 *p, float *r, unsigned int n, s_NOD *nod); // 0x100fcaf0
void LOG_100fcf50(void *sec, c_Vector3 *from, c_Vector3 *to, s_SPO_sector **secOut, c_Vector3 *out); // 0x100fcf50
void LOG_100fd270(s_SPO_design *d); // 0x100fd270
void LOG_100feb20(struct s_SPO_area *list); // 0x100feb20
void LOG_100ff090(struct s_SPO_area *list); // 0x100ff090
void LOG_100ff3d0(struct s_SPO_area *list); // 0x100ff3d0
_collision_design_template *LOG_10103760(int nIdx, int nVert); // 0x10103760
int LOG_101037f0(_collision_design_template *t); // 0x101037f0
int LOG_10103830(); // 0x10103830
s_SPO_item *LOG_10103840(void *item, _collision_design_template *t, void *ref); // 0x10103840
s_SPO_item *LOG_10103900(s_SPO_item *it); // 0x10103900
void *LOG_10103aa0(void *sec, s_SPO_item *it); // 0x10103aa0
s_SPO_portal *LOG_10103af0(void *a, void *b, _collision_design_template *t, void *ref, int fl, float n, float f); // 0x10103af0
s_SPO_occluder *LOG_10103be0(void *sec, _collision_design_template *t, void *ref); // 0x10103be0
int LOG_10103ca0(void *sec, s_SPO_item *it); // 0x10103ca0
int LOG_10103dd0(void *sec, s_SPO_occluder *o); // 0x10103dd0
void LOG_10103f90(void (*cb)()); // 0x10103f90
void LOG_10103fa0(void (*cb)()); // 0x10103fa0
void LOG_10103fb0(void (*cb)()); // 0x10103fb0
int LOG_10104830(void *sec, c_SPO *spo, c_Vector3 *pos, s_SPO_mat *mat, void (*cb)(s_SPO_design *), int f); // 0x10104830
void COM_EXCP_SetProc(ulong i, ulong v); // 0x1013c280

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

inline void POS_AddLink(c_POS *p, unsigned long *link)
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

inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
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

inline s_SPO_ref *REF_New(s_NOD *n)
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

struct s_I3D_obj_seclink {
    void *m_sector;             // +0x00
    s_I3D_obj_seclink *m_next;  // +0x04
};

class c_SPO_Walker {
public:
    c_SPO *m_spo;               // +0x00
    ulong m_refs;               // +0x04
    c_Vector3 m_pos;            // +0x08
    float m_r;                  // +0x14
    s_SPO_sector *m_sector;     // +0x18
    s_I3D_obj_seclink *m_links; // +0x1c

    inline c_SPO_Walker(c_SPO *s)
    {
        m_spo = s;
        m_sector = 0;
        m_links = 0;
        m_refs = 1;
    }
    inline ~c_SPO_Walker()
    {
        while (m_links) {
            s_I3D_obj_seclink *l = m_links;
            m_links = l->m_next;
            if (l)
                HeapFree(g_110cb9f0, 0, l);
        }
    }
    inline void ReleaseIn()
    {
        if (m_refs > 1)
            m_refs--;
        else if (m_refs == 1)
            delete this;
    }
    void M_100fe190(); // 0x100fe190
    void Release();
};

// FUNCTION: LOGS 0x100fe330
void c_SPO_Walker::Release()
{
    ReleaseIn();
}

// FUNCTION: LOGS 0x100fe380
int COM_SPO_Initialize()
{
    g_10ff76e8.M_100fccc0();
    return 0;
}

// FUNCTION: LOGS 0x100fe390
_collision_design_template *COM_SPO_AllocCollisionDesignTemplate(unsigned short nIdx, unsigned short nVert)
{
    return LOG_10103760(nIdx, nVert);
}

// FUNCTION: LOGS 0x100fe3b0
_collision_design_template *COM_SPO_FreeCollisionDesignTemplate(_collision_design_template *t)
{
    if (t && --t->m_refs == 0)
        LOG_101037f0(t);
    return 0;
}

// FUNCTION: LOGS 0x100fe3d0
s_SPO_sector *LOG_100fe3d0(s_BES_Sector *d, s_NOD *n)
{
    return g_10ff76e8.M_100fcd90(d->m_tmpl, n);
}

static inline s_SPO_portal *SPO_AddPortal(void *a, void *b, _collision_design_template *t, int fl, float nr, float fr, s_NOD *n)
{
    s_SPO_ref *r = REF_New(n);
    return LOG_10103af0(a, b, t, r, fl, nr, fr);
}

// FUNCTION: LOGS 0x100fe3f0
s_SPO_portal *LOG_100fe3f0(void *a, void *b, s_BES_Portal *d, s_NOD *n)
{
    return SPO_AddPortal(a, b, d->m_tmpl, d->m_flags & 1, d->m_near, d->m_far, n);
}

static inline s_SPO_occluder *SPO_AddOccluder(void *sec, _collision_design_template *t, s_NOD *n)
{
    s_SPO_ref *r = REF_New(n);
    return LOG_10103be0(sec, t, r);
}

// FUNCTION: LOGS 0x100fe4f0
s_SPO_occluder *LOG_100fe4f0(void *sec, s_BES_Occluder *d, s_NOD *n)
{
    return SPO_AddOccluder(sec, d->m_tmpl, n);
}

// FUNCTION: LOGS 0x100fe5c0
void *COM_SPO_InsertItem(void *sec, void *item, _collision_design_template *t, s_SPO_Location *loc)
{
    void *key = item;
    g_10ff77ac = 0;
    if (!LOG_100019c0(&g_10ff76e8.m_tree, &key, 0)) {
        g_10ff77ac = LOG_10103840(key, t, loc);
        if (!g_10ff77ac)
            return 0;
        LOG_10001370(&g_10ff76e8.m_tree, &key, g_10ff77ac);
    }
    return LOG_10103aa0(sec, g_10ff77ac);
}

// FUNCTION: LOGS 0x100fe640
void *COM_SPO_FindSectorFromPoint(c_Vector3 *p)
{
    void *s = g_10ff76e8.M_100fda40(p);
    if (!s)
        s = *(void **)g_10240f28->m_data;
    return s;
}

// FUNCTION: LOGS 0x100fe670
void *COM_SPO_FindSectorFromPoint(void *sec, c_Vector3 *p)
{
    void *s = g_10ff76e8.M_100fdac0(sec, p);
    if (!s)
        s = *(void **)g_10240f28->m_data;
    return s;
}

// FUNCTION: LOGS 0x100fe6a0
s_BES_Sector *COM_SPO_GetBESSector(void *sec)
{
    s_SPO_sector *s = (s_SPO_sector *)sec;
    if (s && s->m_design && s->m_design->m_ref)
        return (s_BES_Sector *)s->m_design->m_ref->m_nod->m_data;
    return 0;
}

// FUNCTION: LOGS 0x100fe6d0
s_NOD *COM_SPO_GetSPOSectorNOD(void *sec)
{
    s_SPO_sector *s = (s_SPO_sector *)sec;
    if (s) {
        if (s->m_design) {
            if (s->m_design->m_ref)
                return s->m_design->m_ref->m_nod;
        } else {
            return g_10240f28;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x100fe700
s_NOD *COM_SPO_GetSPOPortalNOD(void *portal)
{
    s_SPO_portal *p = (s_SPO_portal *)portal;
    if (p && p->m_design && p->m_design->m_ref)
        return p->m_design->m_ref->m_nod;
    return 0;
}

static inline void SPO_ReadCam()
{
    if (!LOG_100e9fd0()) {
        g_10ff76a8 = *g_1036f8a0->GetCam();
        g_10ff7668 = *g_1036f8a0->GetMat();
    }
}

static inline s_SPO_sector *SPO_Find(c_Vector3 *p)
{
    s_SPO_sector *s = g_10ff76e8.M_100fda40(p);
    if (s)
        return s;
    return *(s_SPO_sector **)g_10240f28->m_data;
}

// FUNCTION: LOGS 0x100fe720
void COM_SPO_CameraTeleported()
{
    if (g_10ff76e8.m_list) {
        SPO_ReadCam();
        s_SPO_sector *s = SPO_Find(&g_10ff76a8.m_0);
        if (!s)
            g_10ff76e8.SetSector(*(s_SPO_sector ***)g_10240f28->m_data);
        else
            g_10ff76e8.SetSector(&s);
    }
}

// FUNCTION: LOGS 0x100fe7c0
void COM_SPO_Update()
{
    SPO_ReadCam();
    g_10ff76e8.SetCam(&g_10ff76a8.m_pos, &g_10ff7668);
    g_10ff76e8.M_100fced0(&g_10ff76a8);
    if (g_10ff76e8.m_cur)
        LOG_10104830(g_10ff76e8.m_cur, &g_10ff76e8, &g_10ff76e8.m_camPos, &g_10ff76e8.m_mat, LOG_100fd270, 0);
}

static inline float Sqr(float x)
{
    return x * x;
}

static inline void SPO_PortalProps(s_BES_Portal *p)
{
    s_SPO_portal *s = p->m_portal;
    s->m_flags = p->m_flags & 1;
    s->m_near = Sqr(p->m_near);
    s->m_far = Sqr(p->m_far);
}

// FUNCTION: LOGS 0x100fe880
void COM_SPO_UpdatePortalProperties(s_BES_Portal *p)
{
    SPO_PortalProps(p);
}

// FUNCTION: LOGS 0x100fe8b0
int COM_SPO_SectorIsVisible(void *sec)
{
    return LOG_10103830() == ((s_SPO_sector *)sec)->m_frame;
}

// FUNCTION: LOGS 0x100fe8d0
int COM_SPO_SectorInteriorIsVisible(void *sec)
{
    if (g_10ff76e8.m_cur == sec || LOG_10103830() == ((s_SPO_sector *)sec)->m_frameIn)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x100fe900
int COM_SPO_PortalIsVisible(void *portal)
{
    if (portal && LOG_10103830() == ((s_SPO_portal *)portal)->m_frame)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x100fe920
int COM_SPO_ItemIsVisible(void *item)
{
    return LOG_10103830() == ((s_SPO_item *)item)->m_frame;
}

// FUNCTION: LOGS 0x100fe940
void LOG_100fe940(void *sec)
{
    g_10ff76e8.M_100fdd30(sec);
}

// FUNCTION: LOGS 0x100fe950
void LOG_100fe950(void *sec, void *portal)
{
    g_10ff76e8.M_100fdfc0(sec, portal);
}

// FUNCTION: LOGS 0x100fe970
void LOG_100fe970(void *sec, s_SPO_occluder *o)
{
    if (o->m_design) {
        s_SPO_ref *r = o->m_design->m_ref;
        if (r) {
            POS_ReleaseIn(r->m_pos, &r->m_flags);
            free(r);
        }
    }
    LOG_10103dd0(sec, o);
}

// FUNCTION: LOGS 0x100fea50
void COM_SPO_RemoveItem(void *sec, void *item)
{
    void *key = item;
    g_10ff77ac = 0;
    if (LOG_100019c0(&g_10ff76e8.m_tree, &key, 0)) {
        LOG_10103ca0(sec, g_10ff77ac);
        if (!g_10ff77ac->m_refs) {
            LOG_10001aa0(&g_10ff76e8.m_tree, &key, g_10ff77ac);
            LOG_10103900(g_10ff77ac);
        }
    }
}

// FUNCTION: LOGS 0x100feac0
void COM_SPO_UpdateHelpDrawStates(int a, int b, int c)
{
    if (a == 1)
        LOG_10103f90((void (*)())LOG_100feb20);
    else
        LOG_10103f90(0);
    if (b == 1)
        LOG_10103fa0((void (*)())LOG_100ff090);
    else
        LOG_10103fa0(0);
    if (c == 1)
        LOG_10103fb0((void (*)())LOG_100ff3d0);
    else
        LOG_10103fb0(0);
}

struct s_SPO_vtx {
    float x, y, z, rhw;
    ulong c;
};

// FUNCTION: LOGS 0x100fee60
void LOG_100fee60(float *r, ulong c)
{
    s_SPO_vtx v[5];
    v[0].x = (r[0] + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v[0].y = (1.0f - r[2]) * (g_1036f8a0->GetHeight() >> 1);
    v[0].z = 0;
    v[0].rhw = 1.0f;
    v[0].c = c;
    v[1].x = (r[1] + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v[1].y = (1.0f - r[2]) * (g_1036f8a0->GetHeight() >> 1);
    v[1].z = 0;
    v[1].rhw = 1.0f;
    v[1].c = c;
    v[2].x = (r[1] + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v[2].y = (1.0f - r[3]) * (g_1036f8a0->GetHeight() >> 1);
    v[2].z = 0;
    v[2].rhw = 1.0f;
    v[2].c = c;
    v[3].x = (r[0] + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v[3].y = (1.0f - r[3]) * (g_1036f8a0->GetHeight() >> 1);
    v[3].z = 0;
    v[3].rhw = 1.0f;
    v[3].c = c;
    v[4].x = (r[0] + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v[4].y = (1.0f - r[2]) * (g_1036f8a0->GetHeight() >> 1);
    v[4].z = 0;
    v[4].rhw = 1.0f;
    v[4].c = c;
    g_1036f8a0->Print(v, 4, 0x44, 3, 0, 6, 0, 1);
}

static inline void SPO_PortalDep(s_BES_Portal *p)
{
    SPO_PortalProps(p);
    p->m_portal->m_design->m_ref->m_flags |= 4;
    LOG_100f9f50(p->m_portal->m_design);
}

// FUNCTION: LOGS 0x100ff710
void COM_SPO_UpdateSectorDependances(s_BES_Sector *b)
{
    s_SPO_sector *s = b->m_sector;
    s->m_design->m_ref->m_flags |= 4;
    LOG_100f9f50(s->m_design);
    for (s_SPO_portal *p = s->m_portals; p; p = p->m_next)
        SPO_PortalDep((s_BES_Portal *)p->m_design->m_ref->m_nod->m_data);
    for (s_SPO_occluder *o = s->m_occl; o; o = o->m_next) {
        o->m_design->m_ref->m_flags |= 4;
        LOG_100f9f50(o->m_design);
    }
}

// FUNCTION: LOGS 0x100ff7c0
void COM_SPO_UpdateSectorItemsDependences(s_NOD *n, c_Vector3 *p, float *r, unsigned int cnt)
{
    LOG_100fc860(p, r, cnt, n);
}

// FUNCTION: LOGS 0x100ff7e0
void COM_SPO_ClearLightsSectors(s_NOD *n, c_Vector3 *p, float *r, unsigned int cnt)
{
    LOG_100fcaf0(p, r, cnt, n);
}

// FUNCTION: LOGS 0x100ff800
void COM_SPO_UpdatePortalDependances(s_BES_Portal *p)
{
    SPO_PortalDep(p);
}

// FUNCTION: LOGS 0x100ff840
void COM_SPO_UpdateOccluderDependances(s_BES_Occluder *o)
{
    LOG_100f9f50(o->m_occl->m_design);
}

// FUNCTION: LOGS 0x100ff850
unsigned int COM_SPO_GetSectorBoundingSphere(s_NOD *n, c_Vector3 *p, float *r)
{
    unsigned int cnt = 0;
    if (n->m_type == 0xd && n != g_10240f28) {
        s_SPO_sector *s = *(s_SPO_sector **)n->m_data;
        p->x = s->m_design->m_pos.x;
        p->y = s->m_design->m_pos.y;
        p->z = s->m_design->m_pos.z;
        *r = s->m_design->m_r;
        cnt = 1;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        cnt += COM_SPO_GetSectorBoundingSphere(n->m_child[i], p + cnt, r + cnt);
    return cnt;
}

// FUNCTION: LOGS 0x100ff8f0
float COM_SPO_CountPortalAlpha(s_BES_Portal *p)
{
    s_SPO_portal *s = p->m_portal;
    float a = Sqr(p->m_14);
    if (s->m_dist <= a)
        return 0.0f;
    float b = Sqr(p->m_near);
    if (b <= s->m_dist)
        return 1.0f;
    return (s->m_dist - a) / (b - a);
}

struct s_SPO_pvtx {
    c_Vector3 p;
    ulong c;
};

// FUNCTION: LOGS 0x100ff950
int LOG_100ff950(s_BES_Portal *p, s_SPO_pvtx *out, int max, ulong c)
{
    s_SPO_design *d = p->m_portal->m_design;
    LOG_100fd270(d);
    unsigned short i = 0;
    int n;
    for (n = 0; n < max; n++) {
        if (i >= d->m_tmpl->m_nIdx)
            break;
        out[n].p.x = d->m_vert[d->m_tmpl->m_idx[i]].x;
        out[n].p.y = d->m_vert[d->m_tmpl->m_idx[i]].y;
        out[n].p.z = d->m_vert[d->m_tmpl->m_idx[i]].z;
        out[n].c = c;
        i++;
    }
    return n / 3;
}

// FUNCTION: LOGS 0x100ffa00
int COM_SPO_Release()
{
    g_10ff76e8.M_100fe0e0();
    return 0;
}

// FUNCTION: LOGS 0x100ffa10
c_SPO_Walker *SPO_WALKER_Create()
{
    return new c_SPO_Walker(&g_10ff76e8);
}

// FUNCTION: LOGS 0x100ffa40
void SPO_WALKER_Release(c_SPO_Walker *w)
{
    w->ReleaseIn();
}

// FUNCTION: LOGS 0x100ffa90
void SPO_WALKER_Move(c_SPO_Walker *w, c_Vector3 *p)
{
    if (w->m_sector) {
        s_SPO_sector *s;
        c_Vector3 v;
        LOG_100fcf50(w->m_sector, &w->m_pos, p, &s, &v);
        w->m_sector = s;
        w->m_pos = v;
    }
    w->M_100fe190();
}

// FUNCTION: LOGS 0x100ffaf0
void SPO_WALKER_Teleport(c_SPO_Walker *w, c_Vector3 *p, float r)
{
    w->m_pos = *p;
    w->m_r = r;
    if (w->m_spo) {
        w->m_sector = w->m_spo->M_100fda40(&w->m_pos);
        if (!w->m_sector)
            w->m_sector = *(s_SPO_sector **)g_10240f28->m_data;
    }
    w->M_100fe190();
}

struct s_I3D_objx {
    int _00[15];
    s_I3D_obj_seclink *m_3c;    // +0x3c
    int _40;
    c_SPO_Walker *m_44;         // +0x44
};

// FUNCTION: LOGS 0x100ffb50
void SPO_UpdateNodSeclist(s_NOD *n, s_I3D_obj_seclink *src)
{
    if (n->m_type == 1) {
        s_I3D_objx *o = (s_I3D_objx *)n->m_data;
        s_I3D_obj_seclink *old = o->m_3c;
        s_I3D_obj_seclink *l = src;
        s_I3D_obj_seclink *nw = 0;
        while (l) {
            s_I3D_obj_seclink *e;
            if (old) {
                e = old;
                old = old->m_next;
            } else {
                e = (s_I3D_obj_seclink *)HeapAlloc(g_110cb9f0, 0, sizeof(s_I3D_obj_seclink));
            }
            e->m_sector = l->m_sector;
            e->m_next = nw;
            nw = e;
            l = l->m_next;
        }
        while (old) {
            s_I3D_obj_seclink *e = old;
            old = old->m_next;
            if (e)
                HeapFree(g_110cb9f0, 0, e);
        }
        o->m_3c = nw;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        SPO_UpdateNodSeclist(n->m_child[i], src);
}

// FUNCTION: LOGS 0x100ffc00
void SPO_UpdateNodSPOWalker(s_NOD *n, c_SPO_Walker *w)
{
    COM_EXCP_SetProc(0, 0x2248518);
    if (n->m_type == 1) {
        s_I3D_objx *o = (s_I3D_objx *)n->m_data;
        if (o->m_44 != w) {
            COM_EXCP_SetProc(0, 0x2248519);
            if (o->m_44) {
                COM_EXCP_SetProc(0, 0x224851a);
                o->m_44->ReleaseIn();
            }
            COM_EXCP_SetProc(0, 0x224851b);
            if (w) {
                COM_EXCP_SetProc(0, 0x224851c);
                while (o->m_3c) {
                    COM_EXCP_SetProc(0, 0x224851d);
                    s_I3D_obj_seclink *e = o->m_3c;
                    COM_EXCP_SetProc(0, 0x224851e);
                    o->m_3c = e->m_next;
                    COM_EXCP_SetProc(0, 0x224851f);
                    if (e)
                        HeapFree(g_110cb9f0, 0, e);
                    COM_EXCP_SetProc(0, 0x2248520);
                }
                COM_EXCP_SetProc(0, 0x2248521);
                w->m_refs++;
                COM_EXCP_SetProc(0, 0x2248522);
            }
            COM_EXCP_SetProc(0, 0x2248523);
            o->m_44 = w;
            COM_EXCP_SetProc(0, 0x2248524);
        }
    }
    COM_EXCP_SetProc(0, 0x2248525);
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        COM_EXCP_SetProc(0, 0x2248526);
        SPO_UpdateNodSPOWalker(n->m_child[i], w);
        COM_EXCP_SetProc(0, 0x2248527);
    }
    COM_EXCP_SetProc(0, 0x2248528);
}

// FUNCTION: LOGS 0x100ffdd0
void *SPO_GetSectorUserData(void *sec)
{
    if (!sec)
        return 0;
    return ((s_SPO_sector *)sec)->m_user;
}

// FUNCTION: LOGS 0x100ffde0
void *SPO_SetSectorUserData(void *sec, void *d)
{
    if (!sec)
        return 0;
    return ((s_SPO_sector *)sec)->m_user = d;
}

// FUNCTION: LOGS 0x100ffe00
ulong COM_SPO_GetNumberOfSectors()
{
    if (!g_10ff76e8.m_list)
        return 0;
    ulong n = 0;
    s_SPO_sector *s = g_10ff76e8.m_list;
    do {
        s = s->m_next;
        n++;
    } while (s != g_10ff76e8.m_list);
    return n;
}

// STUB: LOGS 0x100ffe20 logic complete; ecx/edx swapped between index and output pointer
void COM_SPO_GetAllSectorPointers(void **out, ulong max)
{
    s_SPO_sector *s = g_10ff76e8.m_list;
    if (s) {
        ulong i = 0;
        while (i < max) {
            out[i++] = s;
            s = s->m_next;
            if (s == g_10ff76e8.m_list)
                break;
        }
    }
}
