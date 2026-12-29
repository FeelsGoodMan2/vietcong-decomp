// Effect sectors: ray tests, ticks and drawing of the sector lists, export and import dialogs.
#include <windows.h>
#include <commdlg.h>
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
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
extern float g_10202f58;
inline c_Vector3 V_Norm(c_Vector3 a)
{
    float l = a.x * a.x + a.y * a.y + a.z * a.z;
    if (l > 0.0f) {
        l = g_10202f58 / (float)sqrt(l);
        a.x *= l;
        a.y *= l;
        a.z *= l;
    }
    return a;
}

struct s_GAM_eyeC { c_Vector3 m_0; int _0c[2]; float m_14; };
class c_GAM_drvC {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd(); // +0x60
    virtual HINSTANCE GetInst(); // +0x64
    virtual void V26(); virtual void V27();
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
    virtual void V71(int a); // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(int a); // +0x130
    virtual void V77(); virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82();
    virtual void V83(); virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88();
    virtual void V89(); virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94();
    virtual void V95(); virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual void V100();
    virtual void V101();
    virtual int NewBuf(int a, int b); // +0x198
};
extern c_GAM_drvC *g_1077748c;
int GAM_HitSphere(c_Vector3 *a, c_Vector3 *b, c_Vector3 *p, float r, float *t); // 0x100a7c20

struct s_GAM_fxNode { int _00[2]; struct s_def { int _00[3]; float m_c; } *m_8; c_Vector3 m_c; };
struct s_GAM_fxB { s_GAM_fxNode *m_0; int _04[37]; s_GAM_fxB *m_next; };
struct s_GAM_fxSecB { c_Vector3 m_0; float m_c; s_GAM_fxB *m_10; s_GAM_fxSecB *m_14; };
extern float g_102030f4;
int GAM_FxRayB(s_GAM_fxB *o, c_Vector3 *p, c_Vector3 *d); // 0x100b4440
int GAM_FxTickB(s_GAM_fxB *o, float dt);           // 0x100b4630
int GAM_FxDrawB(s_GAM_fxB *o);                     // 0x100b5f10
struct s_GAM_fxC { s_GAM_fxNode *m_0; int _04[37]; s_GAM_fxC *m_next; };
struct s_GAM_fxSecC { c_Vector3 m_0; float m_c; s_GAM_fxC *m_10; s_GAM_fxSecC *m_14; };
extern float g_10203174;
int GAM_FxRayC(s_GAM_fxC *o, c_Vector3 *p, c_Vector3 *d); // 0x100b7050
int GAM_FxTickC(s_GAM_fxC *o, float dt);           // 0x100b7390
int GAM_FxDrawC(s_GAM_fxC *o);                     // 0x100b8c80
struct s_GAM_fxD { s_GAM_fxNode *m_0; int _04[37]; s_GAM_fxD *m_next; };
struct s_GAM_fxSecD { c_Vector3 m_0; float m_c; s_GAM_fxD *m_10; s_GAM_fxSecD *m_14; };
extern float g_10203210;
int GAM_FxRayD(s_GAM_fxD *o, c_Vector3 *p, c_Vector3 *d); // 0x100b9dc0
int GAM_FxTickD(s_GAM_fxD *o, float dt);           // 0x100ba030
int GAM_FxDrawD(s_GAM_fxD *o);                     // 0x100bb920
struct s_GAM_fxE { s_GAM_fxNode *m_0; int _04[41]; s_GAM_fxE *m_next; };
struct s_GAM_fxSecE { c_Vector3 m_0; float m_c; s_GAM_fxE *m_10; s_GAM_fxSecE *m_14; };
extern float g_1020338c;
int GAM_FxRayE(s_GAM_fxE *o, c_Vector3 *p, c_Vector3 *d); // 0x100bf100
int GAM_FxTickE(s_GAM_fxE *o, float dt, s_GAM_fxE *first);           // 0x100bf380
int GAM_FxDrawE(s_GAM_fxE *o);                     // 0x100c2500

// STUB: GAME 0x100b6790 inverse square root reads and stores its value in memory (probably inline asm)
int GAM_FxSecRayB(s_GAM_fxSecB **l, c_Vector3 *a, c_Vector3 *b)
{
    float t;
    for (s_GAM_fxSecB *s = *l; s; s = s->m_14)
        for (s_GAM_fxB *o = s->m_10; o; o = o->m_next)
            if (GAM_HitSphere(a, b, &o->m_0->m_c, g_102030f4, &t)) {
                c_Vector3 p = V_Add(V_Mul(V_Sub(*b, *a), t), *a);
                c_Vector3 d = V_Norm(V_Sub(*b, *a));
                if (GAM_FxRayB(o, &p, &d))
                    return -1;
            }
    return 0;
}

// FUNCTION: GAME 0x100b6990
int GAM_FxSecTickB(s_GAM_fxSecB **l, float dt)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecB *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxB *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_102030f4 + far1) * (g_102030f4 + far1))
                    if (GAM_FxTickB(o, dt))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100b6af0
int GAM_FxSecDrawB(s_GAM_fxSecB **l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecB *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxB *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_102030f4 + far1) * (g_102030f4 + far1))
                    if (GAM_FxDrawB(o))
                        return -2;
    return 0;
}

// STUB: GAME 0x100b9500 inverse square root reads and stores its value in memory (probably inline asm)
int GAM_FxSecRayC(s_GAM_fxSecC **l, c_Vector3 *a, c_Vector3 *b)
{
    float t;
    for (s_GAM_fxSecC *s = *l; s; s = s->m_14)
        for (s_GAM_fxC *o = s->m_10; o; o = o->m_next)
            if (GAM_HitSphere(a, b, &o->m_0->m_c, g_10203174, &t)) {
                c_Vector3 p = V_Add(V_Mul(V_Sub(*b, *a), t), *a);
                c_Vector3 d = V_Norm(V_Sub(*b, *a));
                if (GAM_FxRayC(o, &p, &d))
                    return -1;
            }
    return 0;
}

// FUNCTION: GAME 0x100b9700
int GAM_FxSecTickC(s_GAM_fxSecC **l, float dt)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecC *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxC *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_10203174 + far1) * (g_10203174 + far1))
                    if (GAM_FxTickC(o, dt))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100b9860
int GAM_FxSecDrawC(s_GAM_fxSecC **l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecC *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxC *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_10203174 + far1) * (g_10203174 + far1))
                    if (GAM_FxDrawC(o))
                        return -2;
    return 0;
}

static __forceinline c_Vector3 V_NormT(c_Vector3 a, float &l)
{
    l = a.x * a.x + a.y * a.y + a.z * a.z;
    if (l > 0.0f) {
        l = g_10202f58 / (float)sqrt(l);
        a.x *= l;
        a.y *= l;
        a.z *= l;
    }
    return a;
}

// FUNCTION: GAME 0x100bc220
int GAM_FxSecRayD(s_GAM_fxSecD **l, c_Vector3 *a, c_Vector3 *b)
{
    float t;
    for (s_GAM_fxSecD *s = *l; s; s = s->m_14)
        for (s_GAM_fxD *o = s->m_10; o; o = o->m_next)
            if (GAM_HitSphere(a, b, &o->m_0->m_c, g_10203210, &t)) {
                c_Vector3 p = V_Add(V_Mul(V_Sub(*b, *a), t), *a);
                c_Vector3 d = V_NormT(V_Sub(*b, *a), t);
                if (GAM_FxRayD(o, &p, &d))
                    return -1;
            }
    return 0;
}

// FUNCTION: GAME 0x100bc420
int GAM_FxSecTickD(s_GAM_fxSecD **l, float dt)
{
    if (!*l)
        return 0;
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecD *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxD *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_10203210 + far1) * (g_10203210 + far1))
                    if (GAM_FxTickD(o, dt))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100bc580
int GAM_FxSecDrawD(s_GAM_fxSecD **l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecD *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxD *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_10203210 + far1) * (g_10203210 + far1))
                    if (GAM_FxDrawD(o))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100c3210
int GAM_FxSecTickE(s_GAM_fxSecE **l, float dt)
{
    if (!*l)
        return 0;
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecE *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxE *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_1020338c + far1) * (g_1020338c + far1))
                    if (GAM_FxTickE(o, dt, s->m_10))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100c3380
int GAM_FxSecDrawE(s_GAM_fxSecE **l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecE *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxE *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= (g_1020338c + far1) * (g_1020338c + far1))
                    if (GAM_FxDrawE(o))
                        return -2;
    return 0;
}
int GAM_FxDistE(s_GAM_fxE *o, c_Vector3 *a, c_Vector3 *b, float *t); // 0x100c21d0

// STUB: GAME 0x100c3020 inverse square root reads and stores its value in memory (probably inline asm)
int GAM_FxSecRayE(s_GAM_fxSecE **l, c_Vector3 *a, c_Vector3 *b)
{
    s_GAM_fxE *best = 0;
    float bt = 3.402823466e+38f;
    float t;
    for (s_GAM_fxSecE *s = *l; s; s = s->m_14)
        for (s_GAM_fxE *o = s->m_10; o; o = o->m_next)
            if (GAM_FxDistE(o, a, b, &t))
                if (t < bt) {
                    bt = t;
                    best = o;
                }
    if (best) {
        c_Vector3 p = V_Add(V_Mul(V_Sub(*b, *a), bt), *a);
        c_Vector3 d = V_Norm(V_Sub(*b, *a));
        if (GAM_FxRayE(best, &p, &d))
            return -1;
    }
    return 0;
}

inline float GAM_NodR(s_GAM_fxNode *n) { return n->m_8->m_c; }
struct s_GAM_fxA { s_GAM_fxNode *m_0; int _04[0x37]; s_GAM_fxNode *m_e0; int _e4[0x1a]; s_GAM_fxA *m_next; };
struct s_GAM_fxSecA { c_Vector3 m_0; float m_c; s_GAM_fxA *m_10; s_GAM_fxSecA *m_14; };
extern float g_10203074;
int GAM_FxRayA(s_GAM_fxA *o, c_Vector3 *p, c_Vector3 *d); // 0x100b14b0
int GAM_FxTickA(s_GAM_fxA *o, float dt);           // 0x100b1740
int GAM_FxDrawA(s_GAM_fxA *o);                     // 0x100b3220

// FUNCTION: GAME 0x100b3d80
int GAM_FxSecTickA(s_GAM_fxSecA **l, float dt)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecA *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxA *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= V_Sq(GAM_NodR(o->m_0) + far1))
                    if (GAM_FxTickA(o, dt))
                        return -2;
    return 0;
}

// FUNCTION: GAME 0x100b3ee0
int GAM_FxSecDrawA(s_GAM_fxSecA **l)
{
    c_Vector3 cam = g_1077748c->GetCam()->m_0;
    float far1 = g_1077748c->GetCam()->m_14;
    for (s_GAM_fxSecA *s = *l; s; s = s->m_14)
        if (V_InRange(cam, s->m_0, far1 < s->m_c ? far1 : s->m_c))
            for (s_GAM_fxA *o = s->m_10; o; o = o->m_next)
                if (V_DistSq(cam, o->m_0->m_c) <= V_Sq(GAM_NodR(o->m_0) + far1))
                    if (GAM_FxDrawA(o))
                        return -2;
    return 0;
}

static __forceinline c_Vector3 V_NormA(const c_Vector3 &a, float &l)
{
    c_Vector3 r = a;
    l = a.x * a.x + a.y * a.y + a.z * a.z;
    if (l > 0.0f) {
        l = g_10202f58 / (float)sqrt(l);
        r.x *= l;
        r.y *= l;
        r.z *= l;
    }
    return r;
}

// FUNCTION: GAME 0x100b3b10
int GAM_FxSecRayA(s_GAM_fxSecA **l, c_Vector3 *a, c_Vector3 *b)
{
    float t;
    c_Vector3 c;
    if (!*l)
        return 0;
    for (s_GAM_fxSecA *s = *l; s; s = s->m_14)
        for (s_GAM_fxA *o = s->m_10; o; o = o->m_next) {
            if (o->m_e0)
                c = o->m_e0->m_c;
            else
                c = o->m_0->m_c;
            if (GAM_HitSphere(a, b, &c, g_10203074, &t)) {
                c_Vector3 p = V_Add(V_Mul(V_Sub(*b, *a), t), *a);
                c_Vector3 d = V_Mul(V_NormA(V_Sub(*b, *a), t), 0.5f);
                if (GAM_FxRayA(o, &p, &d))
                    return -1;
            }
        }
    return 0;
}

__declspec(dllimport) void INP_Clear(int a);
extern "C" int __stdcall GUI_OpenName(OPENFILENAMEA *o); // 0x101d5260
extern "C" int __stdcall GUI_SaveName(OPENFILENAMEA *o); // 0x101d5266
extern OPENFILENAMEA g_10226e70;
extern char g_1021e8fc[];

// FUNCTION: GAME 0x1008cad0
int ED_AskWpeSave(char *name)
{
    memset(&g_10226e70, 0, sizeof(g_10226e70));
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II Waypoints (*.wpe)\0*.wpe\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = name;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = g_1021e8fc;
    g_10226e70.lpstrTitle = 0;
    g_10226e70.Flags = 0x28100c;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "wpe";
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = 0;
    g_10226e70.lpTemplateName = 0;
    int r = GUI_SaveName(&g_10226e70);
    INP_Clear(1);
    return r;
}

// FUNCTION: GAME 0x1008cbb0
int ED_AskWpeOpen(char *name)
{
    memset(&g_10226e70, 0, sizeof(g_10226e70));
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II Waypoints (*.wpe)\0*.wpe\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = name;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = g_1021e8fc;
    g_10226e70.lpstrTitle = 0;
    g_10226e70.Flags = 0x28000c;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "wpe";
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = 0;
    g_10226e70.lpTemplateName = 0;
    int r = GUI_OpenName(&g_10226e70);
    INP_Clear(1);
    return r;
}
