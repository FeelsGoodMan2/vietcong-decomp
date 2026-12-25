// logs.dll: instance of a 3D object on a new node.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    int _0c[21];
    int m_refs;                 // +0x60
};

inline void POS_Link(c_POS *p, ulong *link)
{
    if (link) {
        unsigned int n = p->m_nLink++;
        ulong **a = (ulong **)HeapAlloc(g_110cb9f0, 0, p->m_nLink * 4);
        if (p->m_link) {
            memcpy(a, p->m_link, n * 4);
            BES_FREE(p->m_link);
        }
        p->m_link = a;
        a[n] = link;
    }
    p->m_refs++;
}

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[16];
    int *m_88;                  // +0x88
};

// particle-like settings of an object with flag 0x10
struct s_ObjWave {
    int m_0;
    int _04[3];
    c_Vector3 m_10;             // +0x10
    c_Vector3 m_1c;             // +0x1c
    int _28[6];
};

struct s_ObjEx74 {
    int m[29];
};

struct s_ObjEx14 {
    int m[5];
};

struct I3D_obj;

struct s_LodSet {
    ulong m_flags;              // +0x00
    unsigned int m_n;           // +0x04
    float *m_dist;              // +0x08
    I3D_obj **m_lod;            // +0x0c
    float m_maxDist;            // +0x10
    float m_14;
    float m_fade;               // +0x18
    int m_1c, m_20;
};

struct s_ObjSph {
    c_Vector3 m_local;          // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_pos;               // +0x1c
    ulong m_flags;              // +0x20

    void SetRadius(float r) { m_r = r; }
    void SetCenter(const c_Vector3 &v) { m_local = v; m_flags |= 4; }
};

struct s_ObjBoxData {
    int m[24];
};

struct s_ObjBox {
    s_ObjBoxData m_data;        // +0x00
    int _60[24];
    c_POS *m_pos;               // +0xc0
    ulong m_flags;              // +0xc4

    void Set(const s_ObjBoxData &d) { m_data = d; m_flags |= 4; }
};

struct s_ObjAlpha {
    int m_0;
    int _04;
    unsigned char m_8;          // +0x08
    float m_c;                  // +0x0c
    int m_10;                   // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
};

struct I3D_obj {
    int _00;                    // vtable
    ulong m_flags;              // +0x04
    s_NOD *m_nod;               // +0x08
    s_ObjSph *m_sph;            // +0x0c
    s_ObjBox *m_box;            // +0x10
    int m_type;                 // +0x14
    s_LodSet *m_lodSet;         // +0x18
    void *m_robj;               // +0x1c
    int m_20;
    s_ObjEx14 *m_24;            // +0x24
    s_ObjAlpha *m_28;           // +0x28
    void *m_2c;                 // +0x2c
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
};

class c_RenDev {
public:
#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i)
    virtual I3D_obj *CreateObject();                            // +0x168
    virtual void j1();
    virtual void DuplicateRobj(void *robj, int *out, I3D_obj *src); // +0x170
};

extern c_RenDev *g_1036f8a0;

struct s_AddNod;
void LOG_10011a90(s_NOD *n, s_AddNod *add); // 0x10011a90
void LG(ulong lvl, char *fmt, ...); // 0x10138220

inline float RandScale()
{
    return (rand() * (2.0f / 32767.0f) - 1.0f) * 0.2f + 1.0f;
}

// STUB: LOGS 0x10011b20 zero register and load order in the inlined POS link
I3D_obj *BES_CreateI3DObject_Instance(I3D_obj *src, s_NOD *n)
{
    I3D_obj *o = g_1036f8a0->CreateObject();
    o->m_flags = 0x86;
    o->m_type = 0;
    o->m_sph = 0;
    o->m_box = 0;
    o->m_lodSet = 0;
    o->m_robj = 0;
    o->m_20 = 0;
    o->m_30 = 0;
    o->m_24 = 0;
    o->m_28 = 0;
    o->m_2c = 0;
    o->m_3c = 0;
    o->m_40 = 0;
    o->m_38 = 0;
    o->m_44 = 0;
    o->m_34 = 0;
    o->m_nod = n;
    o->m_type = src->m_type;
    o->m_flags = src->m_flags;
    if (n->m_88)
        o->m_flags |= 8;
    void *ex = src->m_2c;
    if (ex) {
        if (o->m_flags & 0x10) {
            s_ObjWave *w = (s_ObjWave *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjWave));
            memset(w, 0, sizeof(*w));
            w->m_0 = 1;
            w->m_1c = ((s_ObjWave *)ex)->m_1c;
            w->m_1c.x *= RandScale();
            w->m_1c.y *= RandScale();
            w->m_1c.z *= RandScale();
            w->m_10 = ((s_ObjWave *)ex)->m_10;
            w->m_10.x *= RandScale();
            w->m_10.y *= RandScale();
            w->m_10.z *= RandScale();
            o->m_2c = w;
        } else if (o->m_flags & 0x40) {
            s_ObjEx74 *p = (s_ObjEx74 *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjEx74));
            *p = *(s_ObjEx74 *)ex;
            o->m_2c = p;
        }
    }
    if (src->m_24) {
        o->m_24 = (s_ObjEx14 *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjEx14));
        *o->m_24 = *src->m_24;
        o->m_flags &= ~2;
    }
    switch (src->m_type) {
    case 2:
        LOG_10011a90(o->m_nod, (s_AddNod *)o);
        break;
    case 1: {
        s_LodSet *l = src->m_lodSet;
        if (l) {
            s_LodSet *s = (s_LodSet *)HeapAlloc(g_110cb9f0, 0, sizeof(s_LodSet));
            memset(s, 0, sizeof(*s));
            s->m_1c = -1;
            s->m_20 = -1;
            s->m_flags = l->m_flags;
            s->m_n = l->m_n;
            s->m_maxDist = l->m_maxDist;
            s->m_14 = l->m_14;
            s->m_fade = l->m_fade;
            o->m_lodSet = s;
            if (s->m_n > 0) {
                // the original allocates n whole objects for n pointers
                s->m_lod = (I3D_obj **)HeapAlloc(g_110cb9f0, 0, s->m_n * sizeof(I3D_obj));
                s->m_dist = (float *)HeapAlloc(g_110cb9f0, 0, s->m_n * 4);
                unsigned int i;
                for (i = 0; i < s->m_n; i++)
                    s->m_dist[i] = l->m_dist[i];
                s->m_lod[0] = o;
                for (i = 1; i < s->m_n; i++)
                    s->m_lod[i] = 0;
            }
        }
        break;
    }
    }
    o->m_robj = src->m_robj;
    o->m_20 = 0;
    if (src->m_robj)
        g_1036f8a0->DuplicateRobj(src->m_robj, &o->m_30, src);
    else
        LG(1, "Cannot duplicate Robj: %s", n->m_name);

    s_ObjSph *sph = (s_ObjSph *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjSph));
    o->m_sph = sph;
    c_POS *p = n->m_pos;
    POS_Link(p, &sph->m_flags);
    sph->m_pos = p;
    sph->m_local.z = 0.0f;
    sph->m_local.y = 0.0f;
    sph->m_local.x = 0.0f;
    sph->m_world.x = 0.0f;
    sph->m_world.y = 0.0f;
    sph->m_world.z = 0.0f;
    sph->m_flags |= 4;
    s_ObjSph *ss = src->m_sph;
    o->m_sph->SetRadius(ss->m_r);
    o->m_sph->SetCenter(ss->m_local);

    s_ObjBox *box = (s_ObjBox *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjBox));
    o->m_box = box;
    p = n->m_pos;
    POS_Link(p, &box->m_flags);
    box->m_pos = p;
    box->m_flags = 0;
    o->m_box->Set(src->m_box->m_data);

    o->m_28 = (s_ObjAlpha *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ObjAlpha));
    memset(o->m_28, 0, sizeof(s_ObjAlpha));
    o->m_28->m_0 = 5;
    o->m_28->m_8 = 0xff;
    o->m_28->m_c = 8.0f;
    o->m_28->m_14 = 1.0f;
    o->m_28->m_18 = 1.0f;
    o->m_28->m_10 = 0x64;
    POS_Link(n->m_pos, (ulong *)o->m_28);
    return o;
}
