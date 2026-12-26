// logs.dll: building a render object from a loaded mesh.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Bbox;
struct I3D_CreateObjectProp;

struct s_MatPart {
    char _00[0x28];
    char *m_tex2;               // +0x28
    char _2c[0x2c];
    float m_58;                 // +0x58
};

struct s_MeshPart {
    s_MatPart *m_mat;           // +0x00
    unsigned int m_nVtx;        // +0x04
    unsigned int m_fvf;         // +0x08
    unsigned int m_stride;      // +0x0c
    unsigned int m_nTri;        // +0x10
    float *m_vtx;               // +0x14
    unsigned int *m_tri;        // +0x18
};

struct s_Mesh {
    unsigned int m_n;           // +0x00
    unsigned int m_36;          // +0x04
    char *m_prop;               // +0x08
    s_MeshPart *m_part;         // +0x0c
    int _10[27];
    int m_7c;                   // +0x7c
};

struct c_POS {
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    int _0c[21];
    int m_refs;                 // +0x60
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c[3];
    unsigned long m_flags;      // +0x58
};

struct s_RobjSphere {
    c_Vector3 m_0;              // +0x00
    c_Vector3 m_c;              // +0x0c
    float m_18;                 // +0x18
    c_POS *m_pos;               // +0x1c
    unsigned long m_flags;      // +0x20
};

struct s_RobjMatrix {
    int m_0[48];                // +0x00
    c_POS *m_pos;               // +0xc0
    unsigned long m_flags;      // +0xc4
};

struct s_InstObj;

class c_Robj {
public:
    void *m_vt;                 // +0x00
    unsigned long m_flags;      // +0x04
    s_NOD *m_nod;               // +0x08
    s_RobjSphere *m_sphere;     // +0x0c
    s_RobjMatrix *m_10;         // +0x10
    int m_14;                   // +0x14
    int m_18, m_1c, m_20, m_24, m_28;
    int *m_2c;                  // +0x2c
    int m_30, m_34, m_38, m_3c, m_40, m_44;
};

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(a)
    virtual void b0(); virtual void b1();
    virtual c_Robj *CreateRobj();                           // +0x168
    virtual void FillRobj(s_Mesh *m, c_Robj *o, s_NOD *n);  // +0x16c
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern int g_1018c974;
extern int *g_1018fe4c;
extern int g_1022d5e0[16];
extern unsigned long g_1022d620;

void LG(unsigned long level, char *fmt, ...);
void BES_CalculateBSphere(I3D_CreateObjectProp *p, unsigned long idx, c_Vector3 *centre, float *radius, c_Bbox *box);
void LOG_10005f70(c_Robj *o, s_Mesh *m, unsigned int *flags); // 0x10005f70
void LOG_100071b0(s_InstObj *o, int id); // 0x100071b0

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

static __forceinline void POS_AddRef(c_POS *p, unsigned long *link)
{
    if (link) {
        unsigned int n = p->m_nLink;
        p->m_nLink = n + 1;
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

// STUB: LOGS 0x10007740 register allocation of the vertex loop
void LOG_10007740(s_Mesh *m)
{
    for (unsigned int i = 0; i < m->m_n; i++) {
        s_MeshPart *p = &m->m_part[i];
        if (p->m_mat && p->m_mat->m_tex2) {
            unsigned int nTex = (p->m_fvf >> 8) & 0xf;
            unsigned int n = p->m_stride >> 2;
            unsigned int base = n - nTex * 2;
            float *buf = (float *)HeapAlloc(g_110cb9f0, 0, p->m_nVtx * (n + 2) * 4);
            float scale = p->m_mat->m_58;
            float *old = p->m_vtx;
            for (unsigned int v = 0; v < p->m_nVtx; v++) {
                memcpy(buf + v * (n + 2), old + v * n, base * 4);
                if (nTex == 1) {
                    ((int *)buf)[v * (n + 2) + base] = ((int *)old)[v * n + base];
                    ((int *)buf)[v * (n + 2) + base + 1] = ((int *)old)[v * n + base + 1];
                    buf[v * (n + 2) + base + 2] = scale * old[v * n + base];
                    buf[v * (n + 2) + base + 3] = scale * old[v * n + base + 1];
                } else
                    LG(0xa, "Unsupported FVF for StructTex");
            }
            p->m_stride += 8;
            p->m_fvf = (p->m_fvf & 0xfffff0ff) | ((p->m_fvf & 0xf00) + 0x100);
            BES_FREE(p->m_vtx);
            p->m_vtx = buf;
        }
    }
}

// STUB: LOGS 0x10007950 register allocation, frame 0xc bytes smaller
c_Robj *LOG_10007950(s_Mesh *m, unsigned int *flags, s_NOD *n)
{
    if (g_1018c974 == 0x34303030)
        LOG_10007740(m);
    for (unsigned int i = 0; i < m->m_n; i++) {
        if (!m->m_part[i].m_nTri || !m->m_part[i].m_nVtx) {
            LG(2, "Block with no faces found! : %s", n->m_name);
            m->m_n = 0;
        }
    }
    c_Robj *o = g_1036f8a0->CreateRobj();
    o->m_flags = 0x86;
    o->m_sphere = 0;
    o->m_10 = 0;
    o->m_14 = 0;
    o->m_18 = 0;
    o->m_1c = 0;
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
    LOG_10005f70(o, m, flags);
    if (*flags & 0x2000) {
        o->m_flags |= 0x40;
        o->m_2c = g_1018fe4c;
        g_1018fe4c = 0;
    }
    if (*flags & 0x1000) {
        if (o->m_2c)
            LG(1, "ext_data Wobble conflict: %s", o->m_nod->m_name);
        else {
            o->m_flags |= 0x10;
            int *w = (int *)HeapAlloc(g_110cb9f0, 0, 0x40);
            memcpy(w, g_1022d5e0, 0x40);
            w[0] = 1;
            o->m_2c = w;
        }
    }
    if (o->m_14 == 2)
        n->m_flags |= 0x20;
    s_RobjSphere *s = (s_RobjSphere *)HeapAlloc(g_110cb9f0, 0, sizeof(s_RobjSphere));
    o->m_sphere = s;
    c_POS *pos = n->m_pos;
    POS_AddRef(pos, &s->m_flags);
    s->m_pos = pos;
    s->m_0.x = s->m_0.y = s->m_0.z = 0;
    s->m_c.x = 0;
    s->m_c.y = 0;
    s->m_c.z = 0;
    s->m_flags |= 4;
    s_RobjMatrix *d = (s_RobjMatrix *)HeapAlloc(g_110cb9f0, 0, sizeof(s_RobjMatrix));
    o->m_10 = d;
    pos = n->m_pos;
    POS_AddRef(pos, &d->m_flags);
    d->m_pos = pos;
    d->m_flags = 0;
    if (m->m_n > 0) {
        c_Vector3 centre;
        float radius;
        BES_CalculateBSphere((I3D_CreateObjectProp *)m, 0xffffffff, &centre, &radius, (c_Bbox *)o->m_10);
        s_RobjSphere *sp = o->m_sphere;
        sp->m_18 = radius;
        sp->m_0 = centre;
        sp->m_flags |= 4;
    }
    unsigned int id = m->m_36;
    m->m_36 = 0;
    m->m_7c = 0;
    g_1036f8a0->FillRobj(m, o, n);
    m->m_36 = id;
    if (g_1022d620 & 8)
        o->m_flags |= 1;
    if (m->m_36 > 0)
        LOG_100071b0((s_InstObj *)o, m->m_36);
    return o;
}
