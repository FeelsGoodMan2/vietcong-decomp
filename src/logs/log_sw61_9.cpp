// logs.dll: tick of the list of burning objects.
#include <windows.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    void *m_link;               // +0x08
    float m_mat[16];            // +0x0c
    int _4c[6];
    ulong m_flags;              // +0x64

    c_Matrix GetMatrix(); // 0x100087b0
    int IsFlag4(); // 0x10008790
};

class c_COM_BURN_obj;
class c_PHS_do;

struct s_NOD {
    int _00[35];
    c_PHS_do *m_ent;            // +0x8c
    c_COM_BURN_obj *m_burn;     // +0x90
};

class c_BurnSph {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_node;              // +0x1c
    ulong m_flags;              // +0x20

    void Release(); // 0x10026cf0
};

class c_BurnFx {
public:
    void Release(); // 0x10024c90
};

extern HANDLE g_110cb9f0;

class c_COM_BURN_obj {
public:
    ulong m_flags;              // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    int _0c[4];
    c_BurnSph *m_sph;           // +0x1c

    void StopAll(); // 0x10020b90
    void FreeBlockers(); // 0x10020c90
    void DoTick(float t); // 0x10020cc0
    void FreeQueue(); // 0x10021680
    void M_100238b0(c_COM_BURN_obj *o, float t); // 0x100238b0
};

struct s_BurnLights {
    int _00[26];
    void Tick(float t); // 0x100260f0
};

extern struct s_BurnLights g_10245f68;
#define g_10245fd8 ((c_COM_BURN_obj **)((char *)&g_10245f68 + 0x70))
extern struct s_BurnLights g_10249fe0;
#define g_1024a018 (*(unsigned int *)((char *)&g_10249fe0 + 0x38))
extern int g_10244f50;
extern int g_10244f54;
extern float g_10244f5c;
extern float g_10241900;
extern float g_1024490c;
extern s_NOD *g_10244f60[];
extern s_BurnLights g_10245f68;

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong f); // 0x100a3770
int PHS_GetObjectGhostFlag(c_PHS_do *p); // 0x100a3d20
void COM_message(char *fmt, ...); // 0x101383a0

static inline void BurnRemove(c_COM_BURN_obj *o)
{
    for (unsigned int i = 0; i < g_1024a018; i++) {
        if (g_10245fd8[i] == o) {
            g_10245fd8[i] = g_10245fd8[--g_1024a018];
            return;
        }
    }
    COM_message("COM_BURN_List_Remove() failed");
}

static inline void BurnDestroy(c_COM_BURN_obj *o)
{
    if (!(o->m_flags & 4))
        BurnRemove(o);
    o->m_nod->m_burn = 0;
    o->FreeQueue();
    o->StopAll();
    o->FreeBlockers();
    if (o->m_sph) {
        o->m_sph->Release();
        o->m_sph = 0;
    }
    if (o->m_fx) {
        o->m_fx->Release();
        o->m_fx = 0;
    }
    if (o)
        HeapFree(g_110cb9f0, 0, o);
}

static __forceinline int POS_IsFlag4(c_POS *p)
{
    if (p->m_flags & 4)
        return 1;
    if (p->m_parent)
        return p->m_parent->IsFlag4();
    return 0;
}

static __forceinline c_Vector3 *CallTransform(c_Vector3 *out, c_Vector3 *v, float *m)
{
    typedef c_Vector3 *(*fn_t)(c_Vector3 *, c_Vector3 *, float *);
    return ((fn_t)LOG_10005de0)(out, v, m);
}

static __forceinline float BurnSph_GetR(c_BurnSph *s)
{
    return s->m_r;
}

// STUB: LOGS 0x10025a80 register choice
void COM_BURN_List_DoTick(float t)
{
    unsigned int i;
    memset(&g_10244f50, 0, 8);
    for (i = 0; i < g_1024a018; i++)
        g_10245fd8[i]->DoTick(t);
    g_10244f5c = 1.0f;
    g_10241900 += t;
    if (g_10241900 > 5.1f) {
        unsigned int k;
        for (k = 0; k != g_1024a018; k++) {
            if (!(g_10245fd8[k]->m_flags & 3)) {
                BurnDestroy(g_10245fd8[k]);
                break;
            }
        }
        if (k == g_1024a018)
            g_10241900 = 0;
        else
            g_10241900 = 3.57f;
    }
    g_1024490c += t;
    if (g_1024490c > 0.5f) {
        for (i = 0; i < g_1024a018; i++) {
            c_PHS_do *ent = g_10245fd8[i]->m_nod->m_ent;
            if (!ent || PHS_GetObjectGhostFlag(ent))
                continue;
            c_BurnSph *sph = g_10245fd8[i]->m_sph;
            if ((sph->m_flags & 4) || POS_IsFlag4(sph->m_node)) {
                c_POS *node = sph->m_node;
                sph->m_flags &= ~4;
                node->GetMatrix();
                c_Vector3 tmp;
                sph->m_world = *CallTransform(&tmp, &sph->m_pos, node->m_mat);
            }
            s_sphere s;
            s.m_pos = sph->m_world;
            s.m_r = BurnSph_GetR(g_10245fd8[i]->m_sph);
            ulong n = 0x400;
            PHS_GetObjects(&s, g_10244f60, &n, 0);
            for (unsigned int j = 0; j < n; j++) {
                c_COM_BURN_obj *b = g_10244f60[j]->m_burn;
                if (b)
                    g_10245fd8[i]->M_100238b0(b, g_1024490c);
            }
        }
        g_1024490c = 0;
    }
    g_10245f68.Tick(t);
}
