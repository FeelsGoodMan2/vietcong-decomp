// Effect scene: lights, skeletal models, sector groups and their ticks.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline int V_InRange(const c_Vector3 &a, c_Vector3 b, float r)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z <= r * r;
}
inline int V_InRangeR(const c_Vector3 &a, const c_Vector3 &b, float r)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z <= r * r;
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
struct s_GAM_eyeC { c_Vector3 m_0; int _0c[2]; float m_14; };
class c_Matrix { public: float m[4][4]; };
class c_ske_skelet;
class c_ske_stream;
class c_ISKE_COL;
struct s_NOD;
struct s_COL_obj;
struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_GAM_skeBone { int m_0; int m_4; int m_8; };
struct s_SKE_skelet_Set { int m_0; unsigned int m_4; s_GAM_skeBone *m_8; void *m_c; void *m_10; int _14[8]; };
__declspec(dllimport) void COL_OBJ_Release(s_COL_obj *o);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void COM_SKE_Skelet_Set(c_ske_skelet *s, s_SKE_skelet_Set *p);
__declspec(dllimport) void BES_NOD_Set_WorldBsph(s_NOD *n, s_sphere *s);
__declspec(dllimport) void COM_MSHDEF_DeformMeshes(c_ske_skelet *s, unsigned long a);
__declspec(dllimport) void COM_MSHDEF_SetMatricesPointers(c_ske_skelet *s, c_Matrix **m, unsigned long *n);
__declspec(dllimport) void REN_RenderNOD(s_NOD *n, unsigned long a);
__declspec(dllimport) int ISKE_COL_LineCollide(c_ISKE_COL *c, c_Vector3 *a, c_Vector3 *b, float *t, char *o);

class c_GAM_drvC {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_eyeC *GetCam(); // +0x70
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48(); virtual void V49();
    virtual void DrawTris(void *vb, int n, int fvf, int prim, int tex, int a, int b, int c); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V70();
    virtual void V71_(int a); // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76_(int a); // +0x130
    virtual void SetMats(c_Matrix **m, unsigned long n); // +0x134
    virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual void V100(); virtual void V101();
    virtual int LoadTex(char *name, int a); // +0x198
    virtual void FreeTex(int t); // +0x19c
};
extern c_GAM_drvC *g_1077748c;
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6

struct s_GAM_skePose {
    c_Vector3 m_0;
    float m_c[3];
    float m_18;
    unsigned int m_1c;
    struct { int m_idx; int m_a, m_b; } m_20[5];
};
struct s_GAM_skeH { c_ske_skelet *m_0; int _04[15]; c_ISKE_COL *m_40; };
class c_GAM_skeScene {
public:
    int Hit(s_GAM_skePose *p, c_Vector3 *a, c_Vector3 *b, float *t); // 0x100b0ff0
    void Draw(s_GAM_skePose *p);                    // 0x100b1170
    s_NOD *m_0;
    s_GAM_skeH *m_4;
    int m_8[20];
};

// FUNCTION: GAME 0x100b0ff0
int c_GAM_skeScene::Hit(s_GAM_skePose *p, c_Vector3 *a, c_Vector3 *b, float *t)
{
    s_SKE_skelet_Set set;
    s_GAM_skeBone bn[5];
    s_sphere sph;
    char o;
    memset(&set, 0, sizeof(set));
    for (unsigned int i = 0; i < p->m_1c; i++) {
        bn[i].m_0 = m_8[p->m_20[i].m_idx];
        bn[i].m_4 = p->m_20[i].m_a;
        bn[i].m_8 = p->m_20[i].m_b;
    }
    set.m_4 = p->m_1c;
    set.m_8 = bn;
    set.m_c = &p->m_0;
    set.m_10 = p->m_c;
    COM_SKE_Skelet_Set(m_4->m_0, &set);
    sph.m_0 = p->m_0;
    sph.m_c = p->m_18;
    BES_NOD_Set_WorldBsph(m_0, &sph);
    COM_MSHDEF_DeformMeshes(m_4->m_0, 1);
    if (m_4 && m_4->m_40)
        if (ISKE_COL_LineCollide(m_4->m_40, a, b, t, &o)) {
            BES_NOD_Set_WorldBsph(m_0, 0);
            return 1;
        }
    BES_NOD_Set_WorldBsph(m_0, 0);
    return 0;
}

// FUNCTION: GAME 0x100b1170
void c_GAM_skeScene::Draw(s_GAM_skePose *p)
{
    s_SKE_skelet_Set set;
    s_GAM_skeBone bn[5];
    c_Matrix *mt[0x100];
    s_sphere sph;
    unsigned long n;
    memset(&set, 0, sizeof(set));
    for (unsigned int i = 0; i < p->m_1c; i++) {
        bn[i].m_0 = m_8[p->m_20[i].m_idx];
        bn[i].m_4 = p->m_20[i].m_a;
        bn[i].m_8 = p->m_20[i].m_b;
    }
    set.m_4 = p->m_1c;
    set.m_8 = bn;
    set.m_c = &p->m_0;
    set.m_10 = p->m_c;
    COM_SKE_Skelet_Set(m_4->m_0, &set);
    sph.m_0 = p->m_0;
    sph.m_c = p->m_18;
    BES_NOD_Set_WorldBsph(m_0, &sph);
    COM_MSHDEF_DeformMeshes(m_4->m_0, 1);
    n = 0x100;
    COM_MSHDEF_SetMatricesPointers(m_4->m_0, mt, &n);
    if (n)
        g_1077748c->SetMats(mt, n);
    REN_RenderNOD(m_0, 0);
    BES_NOD_Set_WorldBsph(m_0, 0);
}

struct s_GAM_vtx { float m[6]; };
struct s_GAM_grsA { int _00[0x1a]; s_GAM_grsA *m_68; };
struct s_GAM_grsB { int _00[0x1a]; s_GAM_grsB *m_68; };
struct s_GAM_grsC { int _00[0x19]; s_GAM_grsC *m_64; };
struct s_GAM_grsD { int _00[0x19]; s_GAM_grsD *m_64; };
struct s_GAM_lk4 {
    c_Vector3 m_0;
    float m_c;
    s_GAM_grsA *m_10;
    int _14;
    s_GAM_grsB *m_18;
    int _1c;
    s_GAM_grsC *m_20;
    int _24;
    s_GAM_grsD *m_28;
    int _2c;
    s_GAM_lk4 *m_30;
};
struct s_GAM_grs { s_GAM_lk4 *m_0; s_GAM_vtx *m_4; unsigned int m_8; int m_c; };
int GAM_GrsTickA(s_GAM_grsA *g, float dt);          // 0x100a8930
int GAM_GrsTickB(s_GAM_grsB *g, float dt);          // 0x100aa600
int GAM_GrsTickC(s_GAM_grsC *g, float dt);          // 0x100ac6e0
int GAM_GrsTickD(s_GAM_grsD *g, float dt);          // 0x100ae890
int GAM_GrsFillA(s_GAM_grsA *g, s_GAM_vtx *v);      // 0x100a92d0
int GAM_GrsFillB(s_GAM_grsB *g, s_GAM_vtx *v);      // 0x100ab4b0
int GAM_GrsFillC(s_GAM_grsC *g, s_GAM_vtx *v);      // 0x100ad690
int GAM_GrsFillD(s_GAM_grsD *g, s_GAM_vtx *v);      // 0x100af840

// FUNCTION: GAME 0x100b0550
int GAM_GrsTick(s_GAM_lk4 *s, float dt)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float r = g_1077748c->GetCam()->m_14;
    if (V_InRangeR(s->m_0, cam, r < s->m_c ? r : s->m_c)) {
        for (s_GAM_grsA *a = s->m_10; a; a = a->m_68)
            if (GAM_GrsTickA(a, dt))
                return -1;
        for (s_GAM_grsB *b = s->m_18; b; b = b->m_68)
            if (GAM_GrsTickB(b, dt))
                return -2;
        for (s_GAM_grsC *c = s->m_20; c; c = c->m_64)
            if (GAM_GrsTickC(c, dt))
                return -3;
        for (s_GAM_grsD *d = s->m_28; d; d = d->m_64)
            if (GAM_GrsTickD(d, dt))
                return -4;
    }
    return 0;
}

// FUNCTION: GAME 0x100b0690
int GAM_GrsFill(s_GAM_lk4 *s, s_GAM_vtx *v, int max, int *n)
{
    *n = 0;
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float r = g_1077748c->GetCam()->m_14;
    if (V_InRangeR(s->m_0, cam, r < s->m_c ? r : s->m_c)) {
        max -= 12;
        for (s_GAM_grsA *a = s->m_10; a && max >= *n; a = a->m_68) {
            if (GAM_GrsFillA(a, &v[*n]))
                return -1;
            *n += 12;
        }
        for (s_GAM_grsB *b = s->m_18; b && max >= *n; b = b->m_68) {
            if (GAM_GrsFillB(b, &v[*n]))
                return -2;
            *n += 12;
        }
        for (s_GAM_grsC *c = s->m_20; c && max >= *n; c = c->m_64) {
            if (GAM_GrsFillC(c, &v[*n]))
                return -2;
            *n += 12;
        }
        for (s_GAM_grsD *d = s->m_28; d && max >= *n; d = d->m_64) {
            if (GAM_GrsFillD(d, &v[*n]))
                return -2;
            *n += 12;
        }
    }
    return 0;
}

extern char *g_10203064;
extern unsigned int g_10203068;
int GAM_FreeLk4(s_GAM_lk4 *p);                      // 0x100b0810
int GAM_GrsInit(s_GAM_lk4 *s, c_Vector3 *p, float r, int a, int b, int c, int d, int e, int f, int g); // 0x100afd40

// FUNCTION: GAME 0x100b0890
int GAM_GrsAdd(s_GAM_grs *l, c_Vector3 *p, float r, int a, int b, int c, int d, int e, int f, int g)
{
    if (!l->m_c)
        l->m_c = g_1077748c->LoadTex(g_10203064, 8);
    s_GAM_lk4 *s = (s_GAM_lk4 *)GAM_101d5acf(sizeof(s_GAM_lk4));
    if (!s)
        return -1;
    if (GAM_GrsInit(s, p, r, a, b, c, d, e, f, g)) {
        GAM_101d59e6(s);
        return -2;
    }
    unsigned int n = (a + b + c + d) * g_10203068;
    if (l->m_8 < n) {
        s_GAM_vtx *v = (s_GAM_vtx *)GAM_101d5acf(n * sizeof(s_GAM_vtx));
        if (!v) {
            GAM_FreeLk4(s);
            GAM_101d59e6(s);
            return -3;
        }
        if (l->m_4)
            GAM_101d59e6(l->m_4);
        l->m_4 = v;
        l->m_8 = n;
    }
    s->m_30 = l->m_0;
    l->m_0 = s;
    return 0;
}

struct s_GAM_fxE { s_COL_obj *m_0; int _04[41]; s_GAM_fxE *m_a8; };
struct s_GAM_fxSecE { c_Vector3 m_0; float m_c; s_GAM_fxE *m_10; s_GAM_fxSecE *m_14; };
struct s_GAM_fxGrpE { s_GAM_fxSecE *m_0; s_NOD *m_4; int m_8; c_ske_stream *m_c[20]; int m_5c; };

// FUNCTION: GAME 0x100c34d0
int GAM_FxGrpFreeE(s_GAM_fxGrpE *g)
{
    s_GAM_fxSecE *s;
    s_GAM_fxE *o;
    while ((s = g->m_0) != 0) {
        g->m_0 = s->m_14;
        while ((o = s->m_10) != 0) {
            s->m_10 = o->m_a8;
            COL_OBJ_Release(o->m_0);
            GAM_101d59e6(o);
        }
        GAM_101d59e6(s);
    }
    if (g->m_5c) {
        for (int i = 0; i < 20; i++)
            if (g->m_c[i]) {
                ISKE_Release_c_AnimData(g->m_c[i]);
                g->m_c[i] = 0;
            }
        if (g->m_4) {
            XBES_Remove_Scene(g->m_4);
            BES_ReleaseNOD(g->m_4);
            g->m_4 = 0;
            g->m_8 = 0;
        }
        g->m_5c = 0;
    }
    return 0;
}

struct s_GAM_fxA; struct s_GAM_fxB; struct s_GAM_fxC; struct s_GAM_fxD;
struct s_GAM_eff { int _00[0x55]; int m_154; int _158[2]; s_GAM_eff *m_160; };
struct s_GAM_effOwner { int _00[13]; s_GAM_eff *m_34; s_GAM_eff *m_38; s_GAM_effOwner *m_3c; };
extern int g_106ad2a0;
extern s_GAM_grs g_106acec0;
extern int g_106aced0;
extern s_GAM_effOwner *g_106acf30;
extern int g_106acfec;
extern int g_106ad04c;
extern int g_106ad0ac;
extern s_GAM_fxGrpE g_106ad10c;
int GAM_GrsDraw(s_GAM_grs *l);                      // 0x100b09a0
int GAM_FxSecDrawA(int *l);                         // 0x100b3ee0
int GAM_FxSecDrawB(int *l);                         // 0x100b6af0
int GAM_FxSecDrawC(int *l);                         // 0x100b9860
int GAM_FxSecDrawD(int *l);                         // 0x100bc580
int GAM_FxSecDrawE(s_GAM_fxGrpE *l);                // 0x100c3380
int GAM_EffDraw(s_GAM_eff *e);                      // 0x100bd240

// FUNCTION: GAME 0x100c44f0
int GAM_FxDraw(int grass, int fx)
{
    if (g_106ad2a0) {
    g_1077748c->V76_(0);
    g_1077748c->V71_(1);
    if (grass == 1)
        if (GAM_GrsDraw(&g_106acec0))
            goto fail;
    if (fx == 1) {
        if (GAM_FxSecDrawA(&g_106aced0))
            goto fail;
        for (s_GAM_effOwner *o = g_106acf30; o; o = o->m_3c)
            for (s_GAM_eff *e = o->m_34; e; e = e->m_160)
                if (e->m_154 == 1)
                    if (GAM_EffDraw(e) < 0)
                        goto fail;
        if (GAM_FxSecDrawB(&g_106acfec))
            goto fail;
        if (GAM_FxSecDrawC(&g_106ad04c))
            goto fail;
        if (GAM_FxSecDrawD(&g_106ad0ac))
            goto fail;
        if (GAM_FxSecDrawE(&g_106ad10c))
            goto fail;
    }
    return 1;
    }
fail:
    return 0;
}

class c_GAM_posL {
public:
    c_Matrix *GetWorld(c_Matrix *m);                // 0x10032ee0
    int _00[3];
    c_Matrix m_c;
};
inline c_Vector3 GAM_MatPosS(c_Matrix *m)
{
    c_Vector3 v;
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_lightD {
    int m_0;
    float m_4;
    int m_8;
    unsigned char m_c, m_d;
    float m_10, m_14, m_18, m_1c, m_20;
    unsigned char m_24;
};
struct s_GAM_nodL {
    int m_0;
    c_GAM_posL *m_4;
    int _08[21];
    float m_5c;
    int _60[2];
    unsigned int m_68;
    s_GAM_nodL **m_6c;
    int _70[3];
    int m_7c;
    s_GAM_lightD *m_80;
};
int GAM_FxAddFlies(s_GAM_grs *l, c_Vector3 *p, float a, int b, int c, int fl, float d, float e, float f, float g, float h, int i, float j); // 0x100c3580
inline int GAM_FxAddFliesT(c_Vector3 *p, float a, int b, int c, int fl, float d, float e, float f, float g, float h, int i, float j)
{
    if (!g_106ad2a0)
        return -1;
    return GAM_FxAddFlies(&g_106acec0, p, a, b, c, fl, d, e, f, g, h, i, j);
}

// STUB: GAME 0x100c4870 two registers swapped in the position copy
int GAM_FxScanNodes(s_GAM_nodL *n)
{
    if (n->m_7c == 0x102) {
        c_GAM_posL *p = n->m_4;
        s_GAM_lightD *l = n->m_80;
        c_Matrix m;
        p->GetWorld(&m);
        c_Vector3 v = GAM_MatPosS(&p->m_c);
        int fl = 0;
        if (l->m_d == 1)
            fl = 1;
        if (l->m_c == 1)
            fl |= 2;
        float a = l->m_10 < l->m_4 ? l->m_10 : l->m_4;
        float b = l->m_1c - l->m_4 < 0.0f ? 0.0f : l->m_1c - l->m_4;
        float c = n->m_5c < 0.001f ? 0.0f : (float)sqrt(n->m_5c);
        if (GAM_FxAddFliesT(&v, l->m_4, l->m_0, l->m_8, fl, c, l->m_14, l->m_18, b, l->m_20, l->m_24, a))
            return -6;
    }
    for (unsigned int i = 0; i < n->m_68; i++) {
        int r = GAM_FxScanNodes(n->m_6c[i]);
        if (r)
            return r;
    }
    return 0;
}
