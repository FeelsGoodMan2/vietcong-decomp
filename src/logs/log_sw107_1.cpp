// logs.dll: release, render and LOD selection of BES objects and nodes.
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
    void *m_faces;              // +0x48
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
    int _84[4];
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

static __forceinline void BES_ReleaseLodSet(s_LodSet *l)
{
    if (l && l->m_n > 0) {
        BES_FREE(l->m_dist);
        BES_FREE(l->m_lod);
    }
}

static __forceinline void BES_ReleaseSph(s_ObjSph *s)
{
    POS_ReleaseIn(s->m_pos, &s->m_link);
    if (s)
        HeapFree(g_110cb9f0, 0, s);
}

static __forceinline void BES_ReleaseBox(s_ObjBox *b)
{
    POS_ReleaseIn(b->m_pos, &b->m_link);
    if (b)
        HeapFree(g_110cb9f0, 0, b);
}

// FUNCTION: LOGS 0x10007ca0
void BES_ReleaseObject(I3D_obj *o)
{
    if (!o)
        return;
    if (o->m_lodSet) {
        switch (o->m_type) {
        case 1:
            BES_ReleaseLodSet(o->m_lodSet);
            break;
        }
        BES_FREE(o->m_lodSet);
    }
    BES_FREE(o->m_24);
    if (o->m_flags & 0x40) {
        if (o->m_2c)
            HeapFree(g_110cb9f0, 0, o->m_2c);
        o->m_2c = 0;
    }
    if (o->m_flags & 0x10) {
        if (o->m_2c)
            HeapFree(g_110cb9f0, 0, o->m_2c);
        o->m_2c = 0;
    }
    if (o->m_sph) {
        BES_ReleaseSph(o->m_sph);
        o->m_sph = 0;
    }
    if (o->m_box) {
        BES_ReleaseBox(o->m_box);
        o->m_box = 0;
    }
    if (o->m_28) {
        POS_ReleaseIn(o->m_nod->m_pos, (ulong *)o->m_28);
        BES_FREE(o->m_28);
    }
    o->Set(1, 0);
}

struct s_sphere;

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual c_Vector3 *GetCamPos(); // +0x70
};

extern c_RenDev *g_1036f8a0;
extern struct I3D_CameraProp g_10ff0a10;
#define g_10ff0a10 (*(c_Vector3 *)&g_10ff0a10) // camera position
#define g_10ff0a30 (*(float *)((char *)&g_10ff0a10 + 0x20))
extern struct s_REN_spwiz g_1018c978;
#define g_1018c97c (*(float *)((char *)&g_1018c978 + 0x4))

c_Vector3 LOG_10010810(c_Matrix *m); // 0x10010810
s_NOD *COM_BES_GetLodDummyLOD(s_NOD *n); // 0x10011340
int REN_sphere_visible(s_sphere *s); // 0x100e4610
struct s_RenObj;
void LOG_1000d550(s_RenObj *o, ulong flags); // 0x1000d550

struct s_REN_VideoOpt {
    int _00[14];
    float m_lodScale;           // +0x38
};

s_REN_VideoOpt *REN_GetVideoOpt(); // 0x100eadc0

inline c_Vector3 MatPos(const c_Matrix *m)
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

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// STUB: LOGS 0x100114c0 mode and node kept in other registers
void BES_RenderNOD(s_NOD *n, ulong mode)
{
    s_NOD *e = n->m_entity;
    if (e) {
        if (e->m_flags & 0x112ce10) {
            if (e->m_flags & 0x8000)
                return;
            if (e->m_flags & 0x200) {
                mode |= 0x100;
                e->m_pos->SetPos(g_10ff0a10);
            }
            if (e->m_flags & 0x100000)
                mode |= 0x100000;
            if (mode & 0x4000) {
                if (e->m_flags & 0x800) {
                    c_POS *p = e->m_pos;
                    c_Matrix m = p->GetMatrix();
                    c_Vector3 v = LOG_10010810(&p->m_mat);
                    c_Vector3 cam = *g_1036f8a0->GetCamPos();
                    float dx = v.x - cam.x;
                    float dy = v.y - cam.y;
                    e->m_pos->SetRotZ((float)atan2(dx, dy));
                } else if (e->m_flags & 0x400) {
                    c_POS *p = e->m_pos;
                    c_Matrix m = p->GetMatrix();
                    c_Vector3 v = LOG_10010810(&p->m_mat);
                    c_Vector3 cam = *g_1036f8a0->GetCamPos();
                    float dx = v.x - cam.x;
                    float dy = v.y - cam.y;
                    float dz = v.z - cam.z;
                    e->m_pos->SetRotZ((float)atan2(dx, dy));
                    e->m_pos->SetRotX(-(float)atan2(dz, sqrt(dy * dy + dx * dx)));
                }
            }
            if (e->m_type == 0x12) {
                n = e = COM_BES_GetLodDummyLOD(e);
                if (!e)
                    return;
                mode |= 0x200000;
            }
        }
        if (e->m_5c > 0.0f) {
            c_Matrix m = e->m_pos->GetMatrix();
            if (V_DistSq(MatPos(&e->m_pos->m_mat), g_10ff0a10) * g_10ff0a30 * g_1018c97c > e->m_5c)
                return;
        }
        if (e->m_94 && !REN_sphere_visible(e->m_94))
            return;
        if (!(mode & 1) && e->m_type == 1)
            mode |= 1;
        if (!((mode & 1) && (e->m_flags & 0x21)) && e->m_type == 1 && !(e->m_flags & 0x4000) && e->m_data)
            LOG_1000d550((s_RenObj *)e->m_data, mode);
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (!(n->m_child[i]->m_flags & 0x802000))
            BES_RenderNOD(n->m_child[i], mode);
}

// STUB: LOGS 0x1000d1d0 frame 4 bytes short, x87 and slot order
I3D_obj *BES_OBJ_GetCurLodDstr(I3D_obj *o, ulong *alpha)
{
    if (!o->m_1c)
        return 0;
    switch (o->m_type) {
    case 1: {
        s_LodSet *l = o->m_lodSet;
        if (l->m_n > 0) {
            c_POS *p = o->m_nod->m_pos;
            c_Matrix m = p->GetMatrix();
            float d = V_DistSq(MatPos(&p->m_mat), g_10ff0a10) * g_10ff0a30;
            d = d / REN_GetVideoOpt()->m_lodScale * g_1018c97c;
            float dist = d;
            unsigned int i;
            for (i = 0; i < l->m_n; i++)
                if (d < l->m_dist[i])
                    break;
            if (i == l->m_n)
                return 0;
            if (!(o->m_flags & 0x20)) {
                float r;
                if ((l->m_flags & 1) && i == l->m_n - 1 && l->m_dist[i] > 0.0f && (r = d / l->m_dist[i]) >= l->m_fade)
                    *alpha = 255 - (unsigned char)((r - l->m_fade) * (255.0f / (1.0f - l->m_fade)));
                else
                    *alpha = 0xff;
                if (*alpha == 0xff) {
                    if (l->m_maxDist < dist)
                        *alpha = 0xff;
                    else {
                        if (l->m_flags & 2)
                            return 0;
                        if (dist < l->m_maxDist * l->m_fade)
                            return 0;
                        *alpha = (unsigned char)((dist - l->m_maxDist * l->m_fade)
                                                 / ((1.0f - l->m_fade) * l->m_maxDist) * 255.0f);
                    }
                }
            }
            return l->m_lod[i];
        }
        if (l && l->m_maxDist > 0.0f) {
            c_POS *p = o->m_nod->m_pos;
            c_Matrix m = p->GetMatrix();
            float d = V_DistSq(MatPos(&p->m_mat), g_10ff0a10);
            if (l->m_maxDist < d) {
                *alpha = 0xff;
                return o;
            }
            if (l->m_flags & 2)
                return 0;
            if (d < l->m_maxDist * l->m_fade)
                return 0;
            *alpha = (unsigned char)((d - l->m_maxDist * l->m_fade)
                                     / ((1.0f - l->m_fade) * l->m_maxDist) * 255.0f);
        }
        break;
    }
    case 2:
        return 0;
    }
    return o;
}
