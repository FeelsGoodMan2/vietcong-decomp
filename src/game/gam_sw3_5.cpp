// Effect scene, part 2: drawing of the grass, whole-scene tick and release, script loading.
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
inline float V_Sq(float x) { return x * x; }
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
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) int SCR_LoadScript(char *name);

struct s_GAM_vtx { float m[6]; };
struct s_GAM_lk4 { c_Vector3 m_0; float m_c; int _10[8]; s_GAM_lk4 *m_30; };
inline float GAM_LkR(s_GAM_lk4 *l) { return l->m_c; }
struct s_GAM_grs { s_GAM_lk4 *m_0; s_GAM_vtx *m_4; int m_8; int m_c; };
int GAM_GrsTick(s_GAM_lk4 *s, float dt);            // 0x100b0550
int GAM_GrsFill(s_GAM_lk4 *s, s_GAM_vtx *v, int max, int *n); // 0x100b0690
int GAM_FreeLk4(s_GAM_lk4 *p);                      // 0x100b0810

// FUNCTION: GAME 0x100b09a0
int GAM_GrsDraw(s_GAM_grs *l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    s_GAM_lk4 *s = l->m_0;
    if (s) {
        do {
            int n;
            if (V_DistSq(cam, s->m_0) <= V_Sq(GAM_LkR(s) + far1)) {
                if (GAM_GrsFill(s, l->m_4, l->m_8, &n))
                    return -2;
                if (n > 2) {
                    if (n / 3 <= 0)
                        return -3;
                    g_1077748c->DrawTris(l->m_4, n / 3, 0x142, 4, l->m_c, 0, 0, 1);
                }
            }
            s = s->m_30;
        } while (s);
    }
    return 0;
}

struct s_GAM_fxA { s_COL_obj *m_0; int _04[0x52]; s_GAM_fxA *m_next; };
struct s_GAM_fxB { s_COL_obj *m_0; int _04[0x25]; s_GAM_fxB *m_next; };
struct s_GAM_fxSecA { int _00[4]; s_GAM_fxA *m_10; s_GAM_fxSecA *m_14; };
struct s_GAM_fxSecB { int _00[4]; s_GAM_fxB *m_10; s_GAM_fxSecB *m_14; };
struct s_GAM_eff { int _00[0x58]; s_GAM_eff *m_160; };
int GAM_EffRelease(s_GAM_eff *e);                   // 0x100bd430
struct s_GAM_effList {
    int Clear()
    {
        while (m_0) {
            s_GAM_eff *e = m_0;
            if (GAM_EffRelease(e))
                return -1;
            m_0 = e->m_160;
            GAM_101d59e6(e);
        }
        m_4 = 0;
        return 0;
    }
    s_GAM_eff *m_0;
    int m_4;
};
struct s_GAM_effOwner {
    c_Vector3 m_0;
    float m_c;
    int _10[5];
    int m_24;
    int _28[3];
    s_GAM_effList m_34;
    s_GAM_effOwner *m_3c;
};
inline float GAM_OwnR(s_GAM_effOwner *o) { return o->m_c; }
class c_GAM_skeScene {
public:
    void Release();                                 // 0x100b1110
    int _00[22];
};
struct s_GAM_fxView { int _00[24]; };
struct s_GAM_fxScene {
    s_GAM_grs m_0;
    s_GAM_fxSecA *m_10;
    int _14[23];
    s_GAM_effOwner *m_70;
    int _74[46];
    s_GAM_fxView m_12c;
    s_GAM_fxView m_18c;
    s_GAM_fxView m_1ec;
    s_GAM_fxView m_24c;
};
int GAM_FxSecRayA(s_GAM_fxSecA **l, c_Vector3 *a, c_Vector3 *b); // 0x100b3b10
int GAM_FxSecTickA(s_GAM_fxSecA **l, float dt);     // 0x100b3d80
int GAM_EffRemove(s_GAM_effOwner *o, c_Vector3 *a, c_Vector3 *b); // 0x100be820
int GAM_FxSecRayB(s_GAM_fxView *l, c_Vector3 *a, c_Vector3 *b); // 0x100b6790
int GAM_FxSecRayC(s_GAM_fxView *l, c_Vector3 *a, c_Vector3 *b); // 0x100b9500
int GAM_FxSecRayD(s_GAM_fxView *l, c_Vector3 *a, c_Vector3 *b); // 0x100bc220
int GAM_FxSecRayE(s_GAM_fxView *l, c_Vector3 *a, c_Vector3 *b); // 0x100c3020
int GAM_FxSecTickB(s_GAM_fxView *l, float dt);      // 0x100b6990
int GAM_FxSecTickC(s_GAM_fxView *l, float dt);      // 0x100b9700
int GAM_FxSecTickD(s_GAM_fxView *l, float dt);      // 0x100bc420
int GAM_FxSecTickE(s_GAM_fxView *l, float dt);      // 0x100c3210

// STUB: GAME 0x100c3cc0 flag tests go through a masked register copy
int GAM_FxRay(s_GAM_fxScene *s, c_Vector3 *a, c_Vector3 *b, unsigned int fl)
{
    if (fl & 0x10)
        if (GAM_FxSecRayA(&s->m_10, a, b))
            return -1;
    if (fl & 0x60)
        for (s_GAM_effOwner *o = s->m_70; o; o = o->m_3c)
            if (GAM_EffRemove(o, a, b))
                return -2;
    if (fl & 0x80)
        if (GAM_FxSecRayB(&s->m_12c, a, b))
            return -3;
    if (fl & 0x100)
        if (GAM_FxSecRayC(&s->m_18c, a, b))
            return -4;
    if (fl & 0x200)
        if (GAM_FxSecRayD(&s->m_1ec, a, b))
            return -5;
    if (fl & 0x400)
        if (GAM_FxSecRayE(&s->m_24c, a, b))
            return -6;
    return 0;
}

extern c_Vector3 g_106abc00[];
extern unsigned int g_106ad28c;
extern float g_10203340;
void GAM_PL_GetPositions(c_Vector3 *out, unsigned int *count); // 0x1018edd0
int GAM_EffOwnerTick(s_GAM_effOwner *o, float dt);  // 0x100be190
int GAM_EffOwnerJoin(s_GAM_effOwner *a, s_GAM_effOwner *b); // 0x100bd760

// STUB: GAME 0x100c4180 order of the radius sum
int GAM_FxTick(s_GAM_fxScene *s, float dt)
{
    {
        unsigned int n = 200;
        GAM_PL_GetPositions(g_106abc00, &n);
        g_106ad28c = n;
    }
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_lk4 *l = s->m_0.m_0; l; l = l->m_30)
        if (V_DistSq(cam, l->m_0) <= V_Sq(GAM_LkR(l) + far1))
            if (GAM_GrsTick(l, dt))
                return -1;
    if (GAM_FxSecTickA(&s->m_10, dt))
        return -3;
    for (s_GAM_effOwner *o = s->m_70; o; o = o->m_3c) {
        int r = GAM_EffOwnerTick(o, dt);
        if (r < 0)
            return -4;
        if (r == 2)
            for (s_GAM_effOwner *q = s->m_70; q; q = q->m_3c)
                if (!q->m_24)
                    if (V_DistSq(q->m_0, o->m_0) <= V_Sq(g_10203340 + GAM_OwnR(o) + GAM_OwnR(q)))
                        if (GAM_EffOwnerJoin(q, o))
                            break;
    }
    if (GAM_FxSecTickB(&s->m_12c, dt))
        return -5;
    if (GAM_FxSecTickC(&s->m_18c, dt))
        return -6;
    if (GAM_FxSecTickD(&s->m_1ec, dt))
        return -7;
    return GAM_FxSecTickE(&s->m_24c, dt) ? -8 : 0;
}

extern int g_106ad2a0;
extern s_GAM_grs g_106acec0;
extern s_GAM_fxSecA *g_106aced0;
extern c_GAM_skeScene g_106aced4;
extern int g_106acf2c;
extern s_GAM_effOwner *g_106acf30;
extern c_GAM_skeScene g_106acf34;
extern c_GAM_skeScene g_106acf8c;
extern int g_106acfe4;
extern int g_106acfe8;
extern s_GAM_fxSecB *g_106acfec;
extern c_GAM_skeScene g_106acff0;
extern int g_106ad048;
extern s_GAM_fxSecB *g_106ad04c;
extern c_GAM_skeScene g_106ad050;
extern int g_106ad0a8;
extern s_GAM_fxView g_106ad0ac;
extern s_GAM_fxView g_106ad10c;
int GAM_ColHoldRelease(s_GAM_fxA *p);               // 0x100b34b0
int GAM_EffRelease(s_GAM_eff *e);                   // 0x100bd430
int GAM_ViewRelease(s_GAM_fxView *v);               // 0x100bc6d0
int GAM_FxGrpFreeE(s_GAM_fxView *v);                // 0x100c34d0

inline void GAM_FxSecFreeB(s_GAM_fxSecB **l)
{
    s_GAM_fxSecB *s;
    s_GAM_fxB *o;
    while ((s = *l) != 0) {
        *l = s->m_14;
        while ((o = s->m_10) != 0) {
            s->m_10 = o->m_next;
            COL_OBJ_Release(o->m_0);
            GAM_101d59e6(o);
        }
        GAM_101d59e6(s);
    }
}

// STUB: GAME 0x100c45f0 register choice in the owner list release
int GAM_FxRelease()
{
    if (g_106ad2a0) {
        while (g_106acec0.m_0) {
            s_GAM_lk4 *l = g_106acec0.m_0;
            g_106acec0.m_0 = g_106acec0.m_0->m_30;
            GAM_FreeLk4(l);
            GAM_101d59e6(l);
        }
        if (g_106acec0.m_4) {
            GAM_101d59e6(g_106acec0.m_4);
            g_106acec0.m_4 = 0;
            g_106acec0.m_8 = 0;
        }
        if (g_106acec0.m_c) {
            g_1077748c->FreeTex(g_106acec0.m_c);
            g_106acec0.m_c = 0;
        }
        s_GAM_fxSecA *s;
        s_GAM_fxA *a;
        while ((s = g_106aced0) != 0) {
            g_106aced0 = s->m_14;
            while ((a = s->m_10) != 0) {
                s->m_10 = a->m_next;
                if (GAM_ColHoldRelease(a))
                    goto fail;
                GAM_101d59e6(a);
            }
            GAM_101d59e6(s);
        }
        if (g_106acf2c) {
            g_106aced4.Release();
            g_106acf2c = 0;
        }
        while (g_106acf30) {
            s_GAM_effOwner *o = g_106acf30;
            if (o->m_34.Clear())
                goto fail;
            g_106acf30 = o->m_3c;
            GAM_101d59e6(o);
        }
        if (g_106acfe4) {
            g_106acf34.Release();
            g_106acfe4 = 0;
        }
        if (g_106acfe8) {
            g_106acf8c.Release();
            g_106acfe8 = 0;
        }
        GAM_FxSecFreeB(&g_106acfec);
        if (g_106ad048) {
            g_106acff0.Release();
            g_106ad048 = 0;
        }
        GAM_FxSecFreeB(&g_106ad04c);
        if (g_106ad0a8) {
            g_106ad050.Release();
            g_106ad0a8 = 0;
        }
        if (GAM_ViewRelease(&g_106ad0ac))
            goto fail;
        if (GAM_FxGrpFreeE(&g_106ad10c))
            goto fail;
        g_106ad2a0 = 0;
        return 1;
    }
fail:
    return 0;
}

extern int g_10777d28;
extern int g_106a2c2c;
void GAM_LevelDir(char *out);                       // 0x10139370
void GAM_101c0500(int h);                           // 0x101c0500
class c_GAM_scripts {
public:
    int LoadRender();                               // 0x100c4ab0
    int LoadLevel(int force);                       // 0x100c4cf0
    void Free()
    {
        if (m_0) {
            SCR_DeleteScript(m_0);
            SCR_MakeException(0, 0x10001, m_0, 0);
            m_0 = 0;
        }
    }
    int m_0;
    int _04[0x83];
};

// FUNCTION: GAME 0x100c4ab0
int c_GAM_scripts::LoadRender()
{
    char src[0x100];
    char dir[0x100];
    Free();
    m_0 = 0;
    COM_INFW_SetText("Init render script");
    GAM_LevelDir(dir);
    strcat(dir, "\\scripts\\render");
    strcpy(src, dir);
    strcat(src, ".c");
    strcat(dir, ".scr");
    COM_INFW_SetText("Init render script 2");
    m_0 = SCR_LoadScript(dir);
    if (!m_0) {
        COM_INFW_SetText("load render failed");
        return 0;
    }
    SCR_MakeException(0, 0xffff, m_0, (unsigned int)"render.c");
    COM_INFW_SetText("load render ok");
    GAM_101c0500(m_0);
    COM_INFW_SetText("load render enabled");
    return 1;
}

// FUNCTION: GAME 0x100c4cf0
int c_GAM_scripts::LoadLevel(int force)
{
    char src[0x100];
    char dir[0x100];
    Free();
    memset(this, 0, sizeof(*this));
    if (g_10777d28 != 1 && !g_106a2c2c && !force)
        return 1;
    COM_INFW_SetText("Init gameplay level script");
    GAM_LevelDir(dir);
    strcat(dir, "\\scripts\\level");
    strcpy(src, dir);
    strcat(src, ".c");
    strcat(dir, ".scr");
    COM_INFW_SetText("Init gameplay level script 2");
    m_0 = SCR_LoadScript(dir);
    if (!m_0) {
        COM_INFW_SetText("load level script failed");
        COM_message("Level.c load failed");
        return 0;
    }
    SCR_MakeException(0, 0xffff, m_0, (unsigned int)"level.c");
    COM_INFW_SetText("load level script ok");
    GAM_101c0500(m_0);
    COM_INFW_SetText("load level script enabled");
    return 1;
}
