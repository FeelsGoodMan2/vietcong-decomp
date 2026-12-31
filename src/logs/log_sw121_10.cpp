// logs.dll: keeps the occluder of an I3D object in the sector system up to date.
#include <windows.h>
#include <string.h>

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[20];            // +0x0c
    void *m_move;               // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
};

struct c_Vector3 {
    float x, y, z;
};

struct s_SPO_tmpl {
    unsigned short m_nIdx;      // +0x00
    unsigned short m_nVert;     // +0x02
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_vert;          // +0x08
    int m_refs;                 // +0x0c
};

struct s_SPO_item {
    int m_00[4];
    int m_refs;                 // +0x10
};

struct s_SPO_occRef {
    int m_00;
    c_POS *m_pos;               // +0x04
};

struct I3D_obj;

struct s_SPO_occDesign {        // 0x20 bytes
    char m_type;                // +0x00 1: box, 2: collision design
    s_SPO_item *m_item;         // +0x04
    s_SPO_tmpl *m_tmpl;         // +0x08
    s_SPO_occRef *m_ref;        // +0x0c
    c_POS *m_pos;               // +0x10
    unsigned long m_link;       // +0x14
    int m_18;                   // +0x18
    I3D_obj *m_obj;             // +0x1c
};

struct s_SPO_sector;

struct s_SPO_secList {
    s_SPO_sector *m_sector;     // +0x00
    s_SPO_secList *m_next;      // +0x04
};

struct I3D_obj {
    int _00;
    unsigned long m_flags;      // +0x04
    s_SPO_occRef *m_ref;        // +0x08
    int _0c[12];
    s_SPO_secList *m_sec;       // +0x3c
    s_SPO_occDesign *m_design;  // +0x40
};

struct s_BTree;
struct s_SPO_occBox;
struct _collision_design_template;

extern class c_SPO g_10ff76e8;
#define g_10ff7748 (*(s_BTree *)((char *)&g_10ff76e8 + 0x60))
extern s_SPO_item *g_10ff77ac;

int LOG_10001370(s_BTree *t, void *key, void *v); // 0x10001370
void *LOG_100019c0(s_BTree *t, void *key, void *arg); // 0x100019c0
void LOG_10001aa0(s_BTree *t, void *key, void *v); // 0x10001aa0
_collision_design_template *LOG_100fbc60(s_SPO_occBox *b); // 0x100fbc60
s_SPO_tmpl *LOG_10103760(int nIdx, int nVert); // 0x10103760
int LOG_101037f0(s_SPO_tmpl *t); // 0x101037f0
s_SPO_item *LOG_10103840(void *item, s_SPO_tmpl *t, void *ref); // 0x10103840
s_SPO_item *LOG_10103900(s_SPO_item *it); // 0x10103900
s_SPO_item *LOG_10103aa0(s_SPO_sector *sec, s_SPO_item *it); // 0x10103aa0
int LOG_10103ca0(s_SPO_sector *sec, s_SPO_item *it); // 0x10103ca0
void COM_message(char *fmt, ...); // 0x101383a0

static __forceinline void POS_AddLink(c_POS *p, unsigned long *link)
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

static __forceinline void POS_ReleaseIn(c_POS *t, unsigned long *link)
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

static __forceinline void TmplRelease(s_SPO_tmpl *t)
{
    if (t && --t->m_refs == 0)
        LOG_101037f0(t);
}

static __forceinline void SectorsRemove(I3D_obj *o)
{
    for (s_SPO_secList *l = o->m_sec; l; l = l->m_next) {
        s_SPO_sector *sec = l->m_sector;
        I3D_obj *key = o;
        g_10ff77ac = 0;
        if (LOG_100019c0(&g_10ff7748, &key, 0)) {
            LOG_10103ca0(sec, g_10ff77ac);
            if (!g_10ff77ac->m_refs) {
                LOG_10001aa0(&g_10ff7748, &key, g_10ff77ac);
                LOG_10103900(g_10ff77ac);
            }
        }
    }
}

static __forceinline void SectorsAdd(I3D_obj *o)
{
    for (s_SPO_secList *l = o->m_sec; l; l = l->m_next) {
        s_SPO_tmpl *t = o->m_design->m_tmpl;
        s_SPO_sector *sec = l->m_sector;
        void *ref = &o->m_design->m_ref;
        I3D_obj *key = o;
        s_SPO_item *res;
        g_10ff77ac = 0;
        if (!LOG_100019c0(&g_10ff7748, &key, 0)) {
            g_10ff77ac = LOG_10103840(key, t, ref);
            res = g_10ff77ac;
            if (g_10ff77ac) {
                LOG_10001370(&g_10ff7748, &key, g_10ff77ac);
                res = LOG_10103aa0(sec, g_10ff77ac);
            }
        } else
            res = LOG_10103aa0(sec, g_10ff77ac);
        o->m_design->m_item = res;
    }
}

static __forceinline void DesignLink(I3D_obj *o)
{
    o->m_design->m_ref = o->m_ref;
    o->m_design->m_pos = o->m_ref->m_pos;
    POS_AddLink(o->m_ref->m_pos, &o->m_design->m_link);
    o->m_design->m_link = 4;
    o->m_design->m_obj = o;
}

static __forceinline void BoxTmpl(I3D_obj *o)
{
    s_SPO_tmpl *t = LOG_10103760(6, 4);
    t->m_refs++;
    t->m_idx[0] = 0;
    t->m_idx[1] = 2;
    t->m_idx[2] = 1;
    t->m_idx[3] = 0;
    t->m_idx[4] = 3;
    t->m_idx[5] = 2;
    o->m_design->m_tmpl = t;
}

static __forceinline void DesignFree(I3D_obj *o)
{
    s_SPO_occDesign *d;
    TmplRelease(o->m_design->m_tmpl);
    d = o->m_design;
    c_POS *p = d->m_pos;
    if (p)
        POS_ReleaseIn(p, &d->m_link);
    BES_FREE(o->m_design);
    o->m_design = 0;
}

static __forceinline s_SPO_occDesign *DesignNew()
{
    return (s_SPO_occDesign *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SPO_occDesign));
}

static __forceinline s_SPO_item *SectorAddItem(I3D_obj *key, s_SPO_sector *sec, s_SPO_tmpl *t, void *ref)
{
    g_10ff77ac = 0;
    if (!LOG_100019c0(&g_10ff7748, &key, 0)) {
        g_10ff77ac = LOG_10103840(key, t, ref);
        if (!g_10ff77ac)
            return g_10ff77ac;
        LOG_10001370(&g_10ff7748, &key, g_10ff77ac);
    }
    return LOG_10103aa0(sec, g_10ff77ac);
}

static __forceinline void SectorsAddAll(I3D_obj *o)
{
    for (s_SPO_secList *l = o->m_sec; l; l = l->m_next)
        o->m_design->m_item = SectorAddItem(o, l->m_sector,o->m_design->m_tmpl, &o->m_design->m_ref);
}

static __forceinline void DesignDelete(I3D_obj *o)
{
    TmplRelease(o->m_design->m_tmpl);
    if (o->m_design->m_pos)
        POS_ReleaseIn(o->m_design->m_pos, &o->m_design->m_link);
    BES_FREE(o->m_design);
    o->m_design = 0;
}

// FUNCTION: LOGS 0x100fbcf0
void COM_SPO_UpdateOccludingDesign(I3D_obj *o)
{
    if (!o->m_sec) {
        if (!o->m_design)
            return;
        DesignDelete(o);
        return;
    }
    switch ((o->m_flags >> 22) & 3) {
    case 1:
        if (!o->m_design) {
            o->m_design = DesignNew();
            if (!o->m_design) {
                COM_message("Error[%s][%d]:Out of memory", "D:\\PTEN\\src\\com_secscene.cpp", 0x449);
                return;
            }
            o->m_design->m_type = 1;
            BoxTmpl(o);
            DesignLink(o);
            o->m_design->m_18 = 1;
            SectorsAddAll(o);
        } else {
            if (o->m_design->m_type == 1)
                return;
            SectorsRemove(o);
            TmplRelease(o->m_design->m_tmpl);
            o->m_design->m_type = 1;
            BoxTmpl(o);
            DesignLink(o);
            o->m_design->m_18 = 1;
            SectorsAddAll(o);
        }
        break;
    case 2:
        if (!o->m_design) {
            o->m_design = DesignNew();
            if (!o->m_design) {
                COM_message("Error[%s][%d]:Out of memory", "D:\\PTEN\\src\\com_secscene.cpp", 0x474);
                return;
            }
            o->m_design->m_type = 2;
            o->m_design->m_tmpl = (s_SPO_tmpl *)LOG_100fbc60((s_SPO_occBox *)o);
            DesignLink(o);
            o->m_design->m_18 = 0;
            SectorsAddAll(o);
        } else {
            if (o->m_design->m_type == 2)
                return;
            SectorsRemove(o);
            TmplRelease(o->m_design->m_tmpl);
            o->m_design->m_type = 2;
            o->m_design->m_tmpl = (s_SPO_tmpl *)LOG_100fbc60((s_SPO_occBox *)o);
            DesignLink(o);
            o->m_design->m_18 = 0;
            SectorsAddAll(o);
        }
        break;
    default:
        if (!o->m_design)
            return;
        SectorsRemove(o);
        DesignDelete(o);
        break;
    }
}
