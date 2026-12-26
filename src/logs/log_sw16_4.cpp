// logs.dll: rendering helpers of BES nodes, LOD dummies, XBES scene list, wobble/grow.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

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
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0


#undef BES_FREE
#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c[3];
    unsigned long m_flags;      // +0x58
    int _5c[2];
    float m_radius;             // +0x64
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
    void *m_84;                 // +0x84
};

struct c_Matrix {
    float m[4][4];
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27();
    virtual c_Vector3 *GetCamPos(); // +0x70
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49();
    virtual void Print(char *s, int n, int a, int b, int c, int d, int e, int f); // +0xc8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void SetA(int v); // +0x11c
    virtual int GetA(); // +0x120
    virtual void v73(); virtual void v74(); virtual void v75();
    virtual void SetB(int v); // +0x130
    virtual void v77();
    virtual void SetC(int v); // +0x138
    virtual int GetC(); // +0x13c
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137();
    virtual void Project(int n, c_Vector3 *in, c_Vector3 *out, int a, float *m); // +0x228
};

extern c_RenDev *g_1036f8a0;

struct s_SecItem {
    void *m_sector;             // +0x00
    s_SecItem *m_next;          // +0x04
};

struct s_LodDummy {
    s_NOD *m_owner;             // +0x00
    unsigned int m_n;           // +0x04
    float *m_dist;              // +0x08
    s_NOD **m_nod;              // +0x0c
    int m_blend;                // +0x10
    float m_alpha;              // +0x14
};

struct s_RenAlpha {
    int _00[2];
    unsigned char m_8;          // +0x08
};

struct I3D_obj {
    int _00[4];
    s_SecItem *m_10;
    int _14[2];
    s_SecItem *m_1c;            // +0x1c
    int _20[2];
    s_RenAlpha *m_28;           // +0x28
};

struct s_RenObj {
    int _00;
    unsigned long m_flags;      // +0x04
    s_NOD *m_nod;               // +0x08
    int _0c[12];
    s_SecItem *m_sec;           // +0x3c
    s_SecItem *m_40;            // +0x40
    I3D_obj *m_44;              // +0x44
};

class c_RenList {
public:
    void Add(I3D_obj *o, unsigned long flags); // 0x100e4a80
};

extern int g_10ff34b0;
extern class c_RenBuffer *g_10ff34a0;
#define g_10ff34a0 (*(c_RenList **)&g_10ff34a0)

int COM_SPO_ItemIsVisible(void *item); // 0x100fe920
int COM_SPO_SectorInteriorIsVisible(void *sec); // 0x100fe8d0
I3D_obj *LOG_1000d1d0(s_RenObj *o, unsigned long *alpha); // 0x1000d1d0
int LOG_100ff950(void *data, char *buf, int size, unsigned long col); // 0x100ff950
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag); // 0x100e99a0
void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30

extern char g_1018d148[];

// FUNCTION: LOGS 0x1000d550
void LOG_1000d550(s_RenObj *o, unsigned long flags)
{
    if ((o->m_flags & 0x200) && (flags & 0x4000))
        return;
    if (!g_10ff34b0) {
        if ((o->m_flags & 0xc00000) && o->m_40 && o->m_40->m_next)
            if (!COM_SPO_ItemIsVisible(o->m_40->m_next))
                return;
        s_SecItem *l = o->m_sec;
        if (!l && o->m_44)
            l = o->m_44->m_1c;
        if (l) {
            while (l) {
                if (COM_SPO_SectorInteriorIsVisible(l->m_sector) == 1)
                    break;
                l = l->m_next;
            }
            if (!l)
                return;
        }
    }
    unsigned long alpha;
    if (flags & 0x200000) {
        s_NOD *n = o->m_nod;
        while (n->m_type != 0x12)
            n = n->m_parent;
        alpha = (int)(((s_LodDummy *)n->m_data)->m_alpha * 255.0f);
    } else
        alpha = 0xffffffff;
    I3D_obj *r = LOG_1000d1d0(o, &alpha);
    if (!r)
        return;
    if (alpha != 0xffffffff)
        r->m_28->m_8 = (unsigned char)alpha;
    g_10ff34a0->Add(r, flags & 0x100100);
}

inline c_Matrix MatIdentity()
{
    c_Matrix m;
    memset(&m, 0, sizeof(c_Matrix));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    return m;
}

// FUNCTION: LOGS 0x1000ded0
c_Matrix LOG_1000ded0(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_Matrix r = MatIdentity();
    r.m[0][0] = c;
    r.m[1][1] = c;
    r.m[0][1] = -s;
    r.m[1][0] = s;
    return r;
}

struct s_DbgData {
    int _00[6];
    unsigned char m_18, m_19, m_1a; // +0x18
};

struct s_DbgNode {
    int _00[2];
    s_NOD *m_nod;               // +0x08
    int _0c[3];
    unsigned char m_alpha;      // +0x18
};

inline unsigned long Rgba(unsigned long a, unsigned long r, unsigned long g, unsigned long b)
{
    unsigned long c = b;
    c |= (((((a << 8) | r) << 8) | g) << 8);
    return c;
}

// FUNCTION: LOGS 0x1000e620
void LOG_1000e620(s_DbgNode *p)
{
    s_DbgData *d = (s_DbgData *)p->m_nod->m_data;
    int n = LOG_100ff950(d, g_1018d148, 500, Rgba(p->m_alpha, d->m_18, d->m_19, d->m_1a));
    if (n > 0) {
        g_1036f8a0->SetB(0);
        int a = g_1036f8a0->GetA();
        int c = g_1036f8a0->GetC();
        g_1036f8a0->SetC(3);
        g_1036f8a0->SetA(2);
        g_1036f8a0->Print(g_1018d148, n, 0x42, 4, 0, 6, 1, 0);
        g_1036f8a0->SetA(a);
        g_1036f8a0->SetC(c);
    }
}

class c_NodLight {
public:
    void Render(); // 0x100e75a0
};

class c_NodEvent {
public:
    void Render(); // 0x100e8a70
};

// FUNCTION: LOGS 0x1000e700
void LOG_1000e700(s_NOD *n)
{
    g_1036f8a0->SetB(0);
    int c = g_1036f8a0->GetC();
    g_1036f8a0->SetC(3);
    ((c_NodLight *)n->m_84)->Render();
    g_1036f8a0->SetC(c);
}

// FUNCTION: LOGS 0x1000e760
void LOG_1000e760(s_NOD *n)
{
    g_1036f8a0->SetB(0);
    int c = g_1036f8a0->GetC();
    g_1036f8a0->SetC(3);
    ((c_NodEvent *)n->m_84)->Render();
    g_1036f8a0->SetC(c);
}

class c_POSm : public c_POS {
public:
    void GetMatrix(c_Matrix *out); // 0x100087b0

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

inline c_Vector3 PosWorld(c_POSm *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return MatPos((c_Matrix *)p->m_mat);
}

// FUNCTION: LOGS 0x1000e7c0
void LOG_1000e7c0(s_NOD *n)
{
    s_sphere s;
    s.m_pos = PosWorld((c_POSm *)n->m_pos);
    s.m_r = ((c_POSm *)n->m_pos)->MaxScale() * n->m_radius;
    COM_RenderSphere(&s, 10, 0, 0xff00ee, 0);
}

// FUNCTION: LOGS 0x1000f250
void LOG_1000f250(c_Vector3 *v)
{
    v[0].x = -0.5f;
    v[0].y = -0.5f;
    v[0].z = 0.0f;
    v[1].x = 0.5f;
    v[1].y = -0.5f;
    v[1].z = 0.0f;
    v[2].x = 0.5f;
    v[2].y = 0.5f;
    v[2].z = 0.0f;
    v[3].x = -0.5f;
    v[3].y = 0.5f;
    v[3].z = 0.0f;
    v[4].x = 0.0f;
    v[4].y = 0.0f;
    v[4].z = 0.705f;
    v[5].x = 0.0f;
    v[5].y = 0.0f;
    v[5].z = -0.705f;
}

// FUNCTION: LOGS 0x10010810
c_Vector3 LOG_10010810(c_Matrix *m)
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

class c_POSr : public c_POS {
public:
    void AddRef(unsigned long *link);
};

// FUNCTION: LOGS 0x10010880
void c_POSr::AddRef(unsigned long *link)
{
    if (link) {
        unsigned int n = m_nLink++;
        unsigned long **p = (unsigned long **)HeapAlloc(g_110cb9f0, 0, m_nLink * 4);
        if (m_link) {
            memcpy(p, m_link, n * 4);
            BES_FREE(m_link);
        }
        m_link = p;
        p[n] = link;
    }
    m_refs++;
}

class c_Vec3 {
public:
    float x, y, z;
    c_Vec3 operator-(c_Vec3 b);
    c_Vec3 Cross(c_Vec3 b);
};

// FUNCTION: LOGS 0x10010ec0
c_Vec3 c_Vec3::operator-(c_Vec3 b)
{
    c_Vec3 r;
    r.x = x - b.x;
    r.y = y - b.y;
    r.z = z - b.z;
    return r;
}

// FUNCTION: LOGS 0x10012930
c_Vec3 c_Vec3::Cross(c_Vec3 b)
{
    c_Vec3 r;
    r.x = y * b.z - z * b.y;
    r.y = z * b.x - x * b.z;
    r.z = x * b.y - y * b.x;
    return r;
}

inline float Sq(float x)
{
    return x * x;
}

inline float LenSq(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

inline c_Vector3 VSub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float VDistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// STUB: LOGS 0x10011340 eax/edx swap in the last return
s_NOD *COM_BES_GetLodDummyLOD(s_NOD *n)
{
    s_LodDummy *d = (s_LodDummy *)n->m_data;
    c_Vector3 *cam = g_1036f8a0->GetCamPos();
    float dist = VDistSq(PosWorld((c_POSm *)n->m_pos), *cam);
    unsigned int i;
    for (i = 0; i < d->m_n; i++) {
        if (d->m_dist[i] < 0.0f || dist <= Sq(d->m_dist[i]))
            goto found;
    }
    return 0;
found:
    float r2 = Sq(d->m_dist[i]);
    float near2 = r2 * 0.8f;
    near2 *= 0.8f;
    if (d->m_blend && !(d->m_dist[i] < 0.0f) && i >= d->m_n - 1 && dist > near2) {
        d->m_alpha = 1.0f - (dist - near2) / (r2 - near2);
        return d->m_nod[i];
    }
    s_NOD **l = d->m_nod;
    d->m_alpha = 1.0f;
    return l[i];
}

class c_GrowLighting {
public:
    virtual void Update(); // +0x0
};

struct s_GrowMat {
    int _00[2];
    unsigned char m_8;          // +0x08
    int _0c[2];
    float m_14;                 // +0x14
};

struct s_GrowObj {
    c_GrowLighting m_vt;        // +0x00
    int _04[8];
    int m_24;                   // +0x24
    s_GrowMat *m_28;            // +0x28
};

// FUNCTION: LOGS 0x100117d0
void BES_RenderGrow(s_NOD *n, unsigned char a, float f)
{
    switch (n->m_type) {
    case 1:
        s_GrowObj *o = (s_GrowObj *)n->m_data;
        if (o->m_24) {
            o->m_28->m_8 = a;
            o->m_28->m_14 = f;
            ((c_GrowLighting *)o)->Update();
        } else
            LG(2, "Grow object '%s' has no 'lighting='", n->m_name);
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_RenderGrow(n->m_child[i], a, f);
}

struct s_XNOD {
    s_NOD *m_nod;               // +0x00
    unsigned char m_4;          // +0x04
};

extern unsigned long g_1018c9b0;
extern s_XNOD *g_1018c9b4;

// FUNCTION: LOGS 0x10011870
unsigned long XBES_Add_Scene(s_NOD *n)
{
    s_XNOD *old;
    if (g_1018c9b0) {
        old = (s_XNOD *)HeapAlloc(g_110cb9f0, 0, g_1018c9b0 * sizeof(s_XNOD));
        memcpy(old, g_1018c9b4, g_1018c9b0 * sizeof(s_XNOD));
        BES_FREE(g_1018c9b4);
    }
    g_1018c9b4 = (s_XNOD *)HeapAlloc(g_110cb9f0, 0, (g_1018c9b0 + 1) * sizeof(s_XNOD));
    if (g_1018c9b0) {
        memcpy(g_1018c9b4, old, g_1018c9b0 * sizeof(s_XNOD));
        if (old)
            HeapFree(g_110cb9f0, 0, old);
    }
    g_1018c9b4[g_1018c9b0].m_nod = n;
    g_1018c9b4[g_1018c9b0].m_4 = 1;
    g_1018c9b0++;
    return g_1018c9b0 - 1;
}

inline unsigned long XBES_get_XNOD_index(s_NOD *n)
{
    for (unsigned int i = 0; i < g_1018c9b0; i++)
        if (g_1018c9b4[i].m_nod == n)
            return i;
    COM_message("XBES_get_XNOD_index failed");
    return 0;
}

// STUB: LOGS 0x10011970 load order of two globals after the call
void XBES_Remove_Scene(s_NOD *n)
{
    unsigned long i = XBES_get_XNOD_index(n);
    if (!--g_1018c9b0) {
        BES_FREE(g_1018c9b4);
    } else
        g_1018c9b4[i] = g_1018c9b4[g_1018c9b0];
}

// FUNCTION: LOGS 0x10011a00
void XBES_Release()
{
    LG(3, "XBES_Release()");
    for (unsigned int i = 0; i < g_1018c9b0; i++)
        if (g_1018c9b4[i].m_nod)
            BES_ReleaseNOD(g_1018c9b4[i].m_nod);
    BES_FREE(g_1018c9b4);
    g_1018c9b0 = 0;
    LG(3, "XBES_Release() end");
}
