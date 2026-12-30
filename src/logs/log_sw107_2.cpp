// logs.dll: release of a BES node tree.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class c_Matrix {
public:
    float m[4][4];
};

struct s_NOD;
struct I3D_obj;
struct s_sphere;

// shared face data of a node
struct s_NodFaces {
    int m_0;
    void *m_4;
    int m_ref;                  // +0x08
    void *m_c;
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    void *m_68;                 // +0x68

    void Release(ulong *link); // 0x10008250
    c_Matrix GetMatrix(); // 0x100087b0
    void SetPos(const c_Vector3 &v) { m_move->m_pos = v; m_flags |= 4; }
    void SetRotX(float a) { m_move->m_rot.x = a; m_flags |= 4; }
    void SetRotZ(float a) { m_move->m_rot.z = a; m_flags |= 4; }
};

inline void POS_ReleaseIn(c_POS *t, ulong *link)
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

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    struct s_NodFaces *m_faces; // +0x48
    int _4c[3];
    ulong m_flags;              // +0x58
    float m_5c;                 // +0x5c
    int _60[2];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    ulong m_type;               // +0x7c
    void *m_data;               // +0x80
    void *m_84;                 // +0x84
    int *m_88;                  // +0x88
    void *m_8c;                 // +0x8c
    void *m_90;                 // +0x90
    struct s_sphere *m_94;      // +0x94
};

// levels of detail of an object (I3D_obj of type 1)
struct s_LodSet {
    ulong m_flags;              // +0x00
    unsigned int m_n;           // +0x04
    float *m_dist;              // +0x08
    I3D_obj **m_lod;            // +0x0c
    float m_maxDist;            // +0x10
    float m_14;
    float m_fade;               // +0x18
};

// parts of an object that hang on a c_POS
struct s_ObjSph {
    int _00[7];
    c_POS *m_pos;               // +0x1c
    ulong m_link;               // +0x20
};

struct s_ObjBox {
    int _00[48];
    c_POS *m_pos;               // +0xc0
    ulong m_link;               // +0xc4
};

struct I3D_obj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void Set(int what, int val);    // +0x2c

    ulong m_flags;              // +0x04
    s_NOD *m_nod;               // +0x08
    s_ObjSph *m_sph;            // +0x0c
    s_ObjBox *m_box;            // +0x10
    int m_type;                 // +0x14
    s_LodSet *m_lodSet;         // +0x18
    void *m_1c;                 // +0x1c
    int _20;
    void *m_24;                 // +0x24
    void *m_28;                 // +0x28
    void *m_2c;                 // +0x2c
};


// node data of types 11 and 12
struct s_NodRefData {
    int _00;
    int m_ref;                  // +0x04
    int _08;
    void *m_c;
    void *m_10;
    int _14;
    void *m_18;
};

struct s_NodData16 {
    int _00;
    void *m_4;
};

// node data of sectors (13), portals (14) and occluders (15)
struct s_NodSpo {
    void *m_0;
    int _04;
    struct _collision_design_template *m_8;
    struct _collision_design_template *m_c;
    int _10[4];
    struct _collision_design_template *m_20;
};

// object hung on a node (m_84 with flag 0x40000)
struct s_NodExt {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08;
    void *m_c;
    void *m_10;
};

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i) V10(j) V10(k) V10(l) V10(m) V10(n) V10(o)
    virtual void w0();
    virtual void ReleaseLight(void *light);     // +0x2ac
};

extern c_RenDev *g_1036f8a0;
extern s_NOD *g_10240f28;
extern void (*g_1018f094)(s_NOD *, int, void *);

class c_FaceSoup {
public:
    void Release(); // 0x10034a30
};
class c_COM_event {
public:
    void Delete(); // 0x10049ba0
};
class c_LOG_1006aa20 {
public:
    void M_1006aa20(); // 0x1006aa20
};
struct s_lig_light {
    void Delete(); // 0x1006e5f0
};
class c_COM_sndsw {
public:
    void M_101085d0(); // 0x101085d0
};
class c_REN_Ocluder {
public:
    void Release(); // 0x100e8dc0
};
class c_SEC {
public:
    void Release(); // 0x100e74d0
};
class c_PHS_do;
class c_COM_BURN_obj;

void BES_ReleaseObject(I3D_obj *o); // 0x10007ca0
void COM_BURNOBJ_Release(c_COM_BURN_obj *o); // 0x10025270
void PHS_DO_Release(c_PHS_do *p, int ext); // 0x100a2a90
void LOG_100e0260(s_NOD *n); // 0x100e0260
void LOG_100e9380(c_SEC *s); // 0x100e9380
void LOG_100e93b0(c_REN_Ocluder *o); // 0x100e93b0
_collision_design_template *COM_SPO_FreeCollisionDesignTemplate(_collision_design_template *t); // 0x100fe3b0
void LOG_100fe940(void *sec); // 0x100fe940
void LOG_100fe950(void *sec, void *portal); // 0x100fe950
struct s_SPO_occluder;
void LOG_100fe970(void *sec, s_SPO_occluder *occluder); // 0x100fe970
void *SPO_GetSectorUserData(void *sec); // 0x100ffdd0
int SCR_DeleteScript(int h); // 0x10129860
int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c); // 0x1012b280
void LOG_101313a0(short id); // 0x101313a0
void COM_message(char *fmt, ...); // 0x101383a0

// FUNCTION: LOGS 0x1000cb30
void BES_ReleaseNOD(s_NOD *n)
{
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        s_NOD *c = n->m_child[i];
        n->m_child[i] = 0;
        BES_ReleaseNOD(c);
    }
    if (n->m_flags & 0x10000)
        LOG_100e0260(n);
    switch (n->m_type) {
    case 1:
        BES_ReleaseObject((I3D_obj *)n->m_data);
        break;
    case 16: {
        s_NodData16 *d = (s_NodData16 *)n->m_data;
        BES_FREE(d->m_4);
        if (d)
            HeapFree(g_110cb9f0, 0, d);
        break;
    }
    case 19:
        BES_FREE(n->m_data);
        break;
    case 3:
        if (n->m_data)
            ((c_FaceSoup *)n->m_data)->Release();
        break;
    case 2:
        COM_message("Kurva!!!! material release");
        break;
    case 4:
        if (n->m_84)
            ((c_LOG_1006aa20 *)n->m_84)->M_1006aa20();
        break;
    case 7:
        g_1036f8a0->ReleaseLight(n->m_data);
        if (n->m_data)
            ((s_lig_light *)n->m_data)->Delete();
        break;
    case 8:
        if (n->m_data)
            ((c_COM_event *)n->m_data)->Delete();
        break;
    case 9:
        LOG_101313a0((unsigned short)(unsigned int)n->m_data);
        break;
    case 10:
        if (n->m_data)
            ((c_COM_sndsw *)n->m_data)->M_101085d0();
        break;
    case 11:
    case 12:
        if (n->m_data) {
            s_NodRefData *d = (s_NodRefData *)n->m_data;
            if (--d->m_ref == 0) {
                BES_FREE(d->m_c);
                BES_FREE(d->m_10);
                BES_FREE(d->m_18);
                if (d)
                    HeapFree(g_110cb9f0, 0, d);
            }
        }
        break;
    case 13:
        if (n->m_data) {
            void *u = SPO_GetSectorUserData(((s_NodSpo *)n->m_data)->m_0);
            if (u)
                HeapFree(g_110cb9f0, 0, u);
            s_NodSpo *d = (s_NodSpo *)n->m_data;
            if (d->m_0) {
                LOG_100fe940(d->m_0);
                d->m_0 = 0;
            }
            COM_SPO_FreeCollisionDesignTemplate(d->m_c);
            if (d)
                HeapFree(g_110cb9f0, 0, d);
            n->m_data = 0;
        }
        if (n == g_10240f28)
            g_10240f28 = 0;
        break;
    case 14: {
        s_NodSpo *d = (s_NodSpo *)n->m_data;
        if (d->m_0) {
            LOG_100fe950(((s_NodSpo *)n->m_parent->m_data)->m_0, d->m_0);
            d->m_0 = 0;
        }
        COM_SPO_FreeCollisionDesignTemplate(d->m_20);
        if (d)
            HeapFree(g_110cb9f0, 0, d);
        n->m_data = 0;
        break;
    }
    case 15: {
        void *occ = ((s_NodSpo *)n->m_data)->m_0;
        if (occ) {
            if (n->m_parent->m_type == 13) {
                void *sec = ((s_NodSpo *)n->m_parent->m_data)->m_0;
                if (sec)
                    LOG_100fe970(sec, (s_SPO_occluder *)occ);
            } else if (g_10240f28)
                LOG_100fe970(((s_NodSpo *)g_10240f28->m_data)->m_0, (s_SPO_occluder *)occ);
        }
        s_NodSpo *d = (s_NodSpo *)n->m_data;
        COM_SPO_FreeCollisionDesignTemplate(d->m_8);
        if (d)
            HeapFree(g_110cb9f0, 0, d);
        n->m_data = 0;
        break;
    }
    case 6:
    case 17:
        break;
    default:
        if (n->m_type & 0xff00)
            g_1018f094(n, 4, 0);
        break;
    }
    if (n->m_flags & 2) {
        LOG_100e93b0((c_REN_Ocluder *)n->m_84);
        if (n->m_84)
            ((c_REN_Ocluder *)n->m_84)->Release();
    }
    if (n->m_flags & 4) {
        LOG_100e9380((c_SEC *)n->m_84);
        if (n->m_84)
            ((c_SEC *)n->m_84)->Release();
    }
    if (n->m_flags & 0x4000) {
        if (n->m_84)
            HeapFree(g_110cb9f0, 0, n->m_84);
    }
    if (n->m_flags & 0x20000) {
        if (n->m_84)
            HeapFree(g_110cb9f0, 0, n->m_84);
    }
    if (n->m_flags & 0x40000) {
        if (n->m_84) {
            s_NodExt *x = (s_NodExt *)n->m_84;
            POS_ReleaseIn(x->m_pos, (ulong *)x);
            x->m_pos = 0;
            BES_FREE(x->m_c);
            BES_FREE(x->m_10);
            if (x)
                HeapFree(g_110cb9f0, 0, x);
        }
    }
    if (n->m_script) {
        SCR_DeleteScript(n->m_script);
        SCR_MakeException(0, 0x10001, n->m_script, 0);
        n->m_script = 0;
    }
    if (n->m_faces) {
        s_NodFaces *f = n->m_faces;
        if (--f->m_ref == 0) {
            BES_FREE(f->m_c);
            BES_FREE(f->m_4);
            f->m_0 = 0;
            if (f)
                HeapFree(g_110cb9f0, 0, f);
        }
        n->m_faces = 0;
    }
    if (n->m_88) {
        int *ref = n->m_88;
        if (--*ref == 0 && ref)
            HeapFree(g_110cb9f0, 0, ref);
        n->m_88 = 0;
    }
    if (n->m_8c) {
        PHS_DO_Release((c_PHS_do *)n->m_8c, 0);
        n->m_8c = 0;
    }
    if (n->m_90)
        COM_BURNOBJ_Release((c_COM_BURN_obj *)n->m_90);
    if (n->m_pos)
        POS_ReleaseIn(n->m_pos, 0);
    BES_FREE(n->m_94);
    BES_FREE(n->m_child);
    if (n)
        HeapFree(g_110cb9f0, 0, n);
}
