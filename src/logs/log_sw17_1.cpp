// logs.dll: PHS_* exports, thin wrappers around the physics engine object (com_phs.cpp).
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_sphere { c_Vector3 m_pos; float m_r; };
class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};
struct c_cface { int _00[19]; };

class c_PHS_obj {
public:
    int _00[218];
    unsigned char m_368;        // +0x368
};

class c_PHS_item;

struct s_NODtrs { float m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20; };

class c_LogNode {
public:
    c_LogNode *m_parent;        // +0x00
    unsigned int m_num;         // +0x04
    unsigned int **m_childFlags; // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
    s_NODtrs *m_trs;            // +0x5c
    int _60;
    unsigned int m_flags;       // +0x64
    c_Matrix *m_local;          // +0x68

    int M_10008790(); // 0x10008790
    c_Matrix M_100087b0(); // 0x100087b0
    void Update();
};

struct s_NOD {
    c_LogNode *m_obj;           // +0x00
    int _04[34];
    class c_PHS_do *m_phs;      // +0x8c
};

struct s_COM_wp_blocker;

class c_PHS_do {
public:
    s_NOD *m_0;                 // +0x00
    int m_4;                    // +0x04
    c_PHS_obj *m_8;             // +0x08
    void *m_c;                  // +0x0c
    int m_flags;                // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
    s_COM_wp_blocker *m_1c;     // +0x1c
    int m_20;                   // +0x20
    int m_24;                   // +0x24
};

struct s_PHS_CreateDO {
    c_PHS_do *m_0;              // +0x00
    c_PHS_do *m_4;              // +0x04
    int m_8;                    // +0x08
    s_NOD *m_c;                 // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    c_Vector3 m_18;             // +0x18
    float m_24;                 // +0x24
    int m_28;                   // +0x28
    float m_2c;                 // +0x2c
    int m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50, m_54;
    void *m_58[16];             // +0x58
    unsigned int m_98;          // +0x98
};

struct s_PHS_colliding_info {
    int m_0, m_4; c_PHS_do *m_8; int m_c, m_10, m_14, m_18, m_1c, m_20, _24, _28, m_2c;
};

struct c_PHS_dynamo {
    c_Vector3 m_0; int m_c; c_Vector3 m_10; int m_1c; int m_20[20]; int m_70[60]; int m_160;
};

struct s_PHS_do_static;

struct s_PHS_wheeldata {
    c_Vector3 m_0, m_c, m_18;
    float m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c;
    unsigned char m_50;
    float m_54, m_58, m_5c, m_60;
};

struct s_SC_PHS_IWantToFloat {
    c_Vector3 m_0, m_c, m_18, m_24;
    int m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c;
};

struct s_COM_COL_sphdo;

class c_REN_dev {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void *LoadTex(char *name, int a, int b); // +0x194
    virtual void v102();
    virtual void ReleaseTex(void *t); // +0x19c
};

class c_PHS_engine {
public:
    void *m_tex0;               // +0x00
    void *m_tex1;               // +0x04

    void M_100acf40(); // 0x100acf40
    void M_100add30(c_PHS_obj *o); // 0x100add30
    int M_100addd0(struct s_PHS_Init *p); // 0x100addd0
    c_PHS_obj * M_100ade30(c_PHS_do *d, int a, int b, float mass, int c, c_Vector3 *v, int flags, int e, int f, int g, int h, int i, int j, int k, int l, int m, int n, float dens, int q, float r, float t, int u, bool s); // 0x100ade30
    c_PHS_obj * M_100ae450(c_PHS_do *d, c_PHS_obj *o, int flags, int a); // 0x100ae450
    void M_100ae9b0(c_PHS_obj *o); // 0x100ae9b0
    void M_100aebe0(c_PHS_obj *o, c_PHS_obj *parent); // 0x100aebe0
    void M_100b0840(bool a, bool b); // 0x100b0840
    void M_100b08c0(float t); // 0x100b08c0
    void M_100b3130(c_PHS_obj *o); // 0x100b3130
    void M_100b3870(c_PHS_obj *o, int a); // 0x100b3870
    ulong M_100b9ab0(s_sphere *s, s_NOD **out, ulong n, ulong f); // 0x100b9ab0
    ulong M_100ba460(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f); // 0x100ba460
    int M_100bb000(c_PHS_obj *o, int b, int c, int e, int *f, int *g, int *h, int *i, int j, int k); // 0x100bb000
    void M_100bbed0(c_PHS_obj *o, s_sphere *s); // 0x100bbed0
    float M_100bc0e0(s_sphere *s, c_Vector3 *v, c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b); // 0x100bc0e0
    ulong M_100bc520(c_PHS_obj *o, s_sphere *s, float r, c_cface *f, ulong n); // 0x100bc520
    bool M_100bcb40(c_PHS_obj *o, s_sphere *s, float r); // 0x100bcb40
    bool M_100bcdd0(c_PHS_obj *o, s_sphere *s, float r); // 0x100bcdd0
    bool M_100bd0f0(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, float r); // 0x100bd0f0
    void M_100be010(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e, int f, int g, int h); // 0x100be010
    void M_100c1660(c_PHS_obj *o, int a, int b, int c); // 0x100c1660
    void M_100c2a20(c_PHS_obj *o, c_Vector3 *a, int *b, c_Vector3 *c, int *d, int *e, int *f, int *g); // 0x100c2a20
    void M_100c2dd0(c_PHS_obj *o, c_Vector3 *a, int b, c_Vector3 *c, int d, int *e, int *f); // 0x100c2dd0
    bool M_100c31b0(c_PHS_obj *o, c_PHS_do **out, ulong *n); // 0x100c31b0
    c_PHS_do * M_100c3200(c_PHS_obj *o); // 0x100c3200
    bool M_100c3220(c_PHS_obj *o, c_Vector3 *v, ulong *n, ulong *k); // 0x100c3220
    int M_100c3300(c_PHS_obj *o, void *s, ulong *n); // 0x100c3300
    bool M_100c3420(c_PHS_obj *o, void *b, ulong *n); // 0x100c3420
    bool M_100c3820(c_PHS_obj *o, void *b); // 0x100c3820
    bool M_100c3a20(c_PHS_obj *o, void *a, void *b, float t); // 0x100c3a20
    bool M_100c3c30(c_PHS_obj *o); // 0x100c3c30
    bool M_100c3c50(c_PHS_obj *o, bool b); // 0x100c3c50
    bool M_100c3d40(c_PHS_obj *o, bool b); // 0x100c3d40
    bool M_100c3d50(c_PHS_obj *o); // 0x100c3d50
    ulong M_100c3d60(c_PHS_obj *o); // 0x100c3d60
    void M_100c3d70(c_PHS_obj *o, ulong f); // 0x100c3d70
    void M_100c3d90(c_PHS_obj *o, s_PHS_do_static *a, s_PHS_do_static *b, float t); // 0x100c3d90
    void M_100c44c0(c_PHS_obj *o, s_PHS_do_static *s); // 0x100c44c0
    bool M_100c4780(c_PHS_obj *o); // 0x100c4780
    bool M_100c47b0(c_PHS_obj *o, ulong i, void *b, ulong *n); // 0x100c47b0
    bool M_100c4af0(c_PHS_obj *o, ulong i, void *b, ulong *n); // 0x100c4af0
    bool M_100c4e20(c_PHS_obj *o, ulong i, void *b, ulong *n); // 0x100c4e20
    int M_100c4ea0(c_PHS_obj *o, int b, int c, int e, int *f, int *g, int *h, int *i, int j); // 0x100c4ea0
    int M_100cee90(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float i24, float i28, float i2c, float i30, float i34, float i38, float i3c, float i40, float i54, float i58, float i44, float i48, float i4c, unsigned char i50, float x, float y, float i5c, float i60); // 0x100cee90
    bool M_100cef10(c_PHS_obj *o, int i, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *i24, float *i28, float *i2c, float *i30, float *i34, float *i38, float *i3c, float *i40, float *i54, float *i58, float *i44, float *i48, float *i4c, unsigned char *i50, float *x, float *y, float *i5c, float *i60); // 0x100cef10
    bool M_100cf120(c_PHS_obj *o, int i, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *i24, float *i28, float *i2c, float *i30, float *i34, float *i38, float *i3c, float *i40, float *i54, float *i58, float *i44, float *i48, float *i4c, unsigned char *i50, float *x, float *y, float *i5c, float *i60); // 0x100cf120
    bool M_100cf330(c_PHS_obj *o, int i); // 0x100cf330
    void M_100cf370(c_PHS_obj *o, float a, float b, float c); // 0x100cf370
    void M_100cf3a0(c_PHS_obj *o, float t); // 0x100cf3a0
    float M_100cf3c0(c_PHS_obj *o); // 0x100cf3c0
    void M_100d3c30(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, int i30, int i34, int i38, int i3c, int i40, int i44, int i48, int i4c); // 0x100d3c30
    void M_100d3d00(c_PHS_obj *o); // 0x100d3d00
    ulong M_100d4210(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f); // 0x100d4210
    ulong M_100d4e10(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n); // 0x100d4e10
    void M_100d5370(int a, int b); // 0x100d5370
    int M_100d53a0(s_sphere *s, float r); // 0x100d53a0
    void M_100d5d00(int b); // 0x100d5d00
    int M_100d5d10(s_sphere *s); // 0x100d5d10
    bool M_100d6600(c_PHS_obj *o); // 0x100d6600
    void M_100d6610(c_PHS_obj *o, int b); // 0x100d6610
    bool M_100d6630(c_PHS_obj *o, s_sphere *s, float r); // 0x100d6630
    void M_100d6740(c_PHS_obj *o, ulong i, c_Vector3 *v, float *a, float *b); // 0x100d6740
    void M_100d6a20(c_PHS_obj *o, float b); // 0x100d6a20
};

extern class fs_world g_10f1f658;
#define g_10f1f658 (*(c_PHS_engine *)&g_10f1f658)
extern HANDLE g_110cb9f0;
extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_REN_dev **)&g_1036f8a0)

int M_100ac9d0(c_PHS_obj *o); // 0x100ac9d0
void M_100a2510(s_PHS_CreateDO *p); // 0x100a2510
s_COM_wp_blocker *COM_WP_Blocker_Create(ulong t, void *p); // 0x10133f30
void COM_WP_Blocker_Release(s_COM_wp_blocker *p); // 0x10134140
void COM_COL_SphDO_Get(s_sphere *s, s_COM_COL_sphdo *d, s_sphere **out, ulong *n); // 0x100351b0
void LOG_10138220(int lvl, char *fmt, char *file, int line); // 0x10138220
void LOG_10006b60(c_Matrix *m, float a, float b, float c, float d, float e, float f, float g, float h, float i); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

inline void c_LogNode::Update()
{
    if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->M_10008790()))) {
        for (unsigned int i = 0; i < m_num; i++)
            *m_childFlags[i] |= 4;
        m_flags &= ~4;
        if (m_parent) {
            if (m_trs) {
                c_Matrix t;
                LOG_10006b60(&t, m_trs->m_c, m_trs->m_10, m_trs->m_14, m_trs->m_18, m_trs->m_1c, m_trs->m_20, m_trs->m_0, m_trs->m_4, m_trs->m_8);
                m_mat = LOG_10005920(m_parent->M_100087b0(), t);
            } else {
                m_mat = LOG_10005920(m_parent->M_100087b0(), *m_local);
            }
        } else {
            if (m_trs)
                LOG_10006b60(&m_mat, m_trs->m_c, m_trs->m_10, m_trs->m_14, m_trs->m_18, m_trs->m_1c, m_trs->m_20, m_trs->m_0, m_trs->m_4, m_trs->m_8);
            else
                m_mat = *m_local;
        }
    }
}

// FUNCTION: LOGS 0x100a24e0
int PHS_Init(s_PHS_Init *p)
{
    g_10f1f658.M_100acf40();
    return g_10f1f658.M_100addd0(p) == 0;
}

// FUNCTION: LOGS 0x100a2500
int PHS_Release()
{
    g_10f1f658.M_100acf40();
    return 1;
}

inline float PHS_Radius(float mass, float dens)
{
    return (float)pow(mass * 3.0f / (dens * 12.566371f), 1.0 / 3.0);
}

// FUNCTION: LOGS 0x100a28d0
c_PHS_do *PHS_DO_Create(s_PHS_CreateDO *p)
{
    c_PHS_do *d;
    d = (c_PHS_do *)HeapAlloc(g_110cb9f0, 0, sizeof(c_PHS_do));
    memset(d, 0, sizeof(c_PHS_do));
    d->m_20 = 1;
    if (!p->m_0)
        M_100a2510(p);
    if (p->m_2c == 0.0f)
        p->m_2c = 3000.0f;
    d->m_0 = p->m_c;
    d->m_4 = p->m_8;
    int flags = p->m_10;
    if (!(flags & 1))
        flags |= 0x400;
    if (p->m_0)
        d->m_8 = g_10f1f658.M_100ae450(d, p->m_0->m_8, flags, p->m_54);
    else {
        int a;
        if (p->m_44 != p->m_34)
            a = p->m_48;
        else
            a = 0;
        d->m_8 = g_10f1f658.M_100ade30(d, 0, 0, p->m_24, p->m_28, &p->m_18, flags, p->m_14, p->m_30, p->m_34, p->m_38, p->m_40, p->m_44 != p->m_34 ? p->m_44 : 0, a, p->m_4c, p->m_50, p->m_3c, p->m_2c, 0, (float)pow(p->m_24 * 3.0f / (p->m_2c * 12.566371f), 1.0 / 3.0), p->m_24 * 0.001f, 0, (p->m_10 & 0x200) != 0);
    }
    if (p->m_4)
        g_10f1f658.M_100aebe0(d->m_8, p->m_4->m_8);
    else
        g_10f1f658.M_100aebe0(d->m_8, 0);
    d->m_c = 0;
    d->m_flags = p->m_10;
    memset(&d->m_14, 0, 8);
    if (!(p->m_10 & 2) && (p->m_10 & 0x10))
        d->m_1c = COM_WP_Blocker_Create(1, d);
    else
        d->m_1c = 0;
    return d;
}

// FUNCTION: LOGS 0x100a2a90
void PHS_DO_Release(c_PHS_do *p, int ext)
{
    if (ext)
        p->m_24--;
    else if (--p->m_20 == 0) {
        if (!M_100ac9d0(p->m_8))
            g_10f1f658.M_100ae9b0(p->m_8);
        p->m_8 = 0;
    }
    if (p->m_24 || p->m_20)
        return;
    if (p->m_8) {
        if (!M_100ac9d0(p->m_8))
            g_10f1f658.M_100ae9b0(p->m_8);
        p->m_8 = 0;
    }
    if (p->m_1c)
        COM_WP_Blocker_Release(p->m_1c);
    if (p->m_c) {
        HeapFree(g_110cb9f0, 0, p->m_c);
        p->m_c = 0;
    }
    if (p)
        HeapFree(g_110cb9f0, 0, p);
}

// FUNCTION: LOGS 0x100a2b50
void PHS_DoTick(float t)
{
    g_10f1f658.M_100b08c0(t);
}

// FUNCTION: LOGS 0x100a2b60
void PHS_RenderInit()
{
    if (!g_10f1f658.m_tex0)
        g_10f1f658.m_tex0 = g_1036f8a0->LoadTex("dev\\tex\\slon1.tga", 0, 0);
    if (!g_10f1f658.m_tex1)
        g_10f1f658.m_tex1 = g_1036f8a0->LoadTex("dev\\tex\\slon2.tga", 0, 0);
}

// FUNCTION: LOGS 0x100a2bb0
void PHS_Render()
{
    g_10f1f658.M_100b0840(true, false);
}

// FUNCTION: LOGS 0x100a2bc0
void PHS_Render(bool a, bool b)
{
    g_10f1f658.M_100b0840(a, b);
}

// FUNCTION: LOGS 0x100a2be0
void PHS_RenderRelease()
{
    if (g_10f1f658.m_tex0) {
        g_1036f8a0->ReleaseTex(g_10f1f658.m_tex0);
        g_10f1f658.m_tex0 = 0;
    }
    if (g_10f1f658.m_tex1) {
        g_1036f8a0->ReleaseTex(g_10f1f658.m_tex1);
        g_10f1f658.m_tex1 = 0;
    }
}

// FUNCTION: LOGS 0x100a2c30
void PHS_ObjectIsTeleported(c_PHS_do *p)
{
    g_10f1f658.M_100b3130(p->m_8);
    g_10f1f658.M_100b3870(p->m_8, 1);
}

// FUNCTION: LOGS 0x100a2c60
int PHS_ObjectUsesEulerAngles(c_PHS_do *p)
{
    return g_10f1f658.M_100d6600(p->m_8) == true;
}

// FUNCTION: LOGS 0x100a2c80
void PHS_SetObjectUsesEulerAngles(c_PHS_do *p, int b)
{
    g_10f1f658.M_100d6610(p->m_8, b);
}

// FUNCTION: LOGS 0x100a3770
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong f)
{
    *n = g_10f1f658.M_100b9ab0(s, out, *n, f);
}

// FUNCTION: LOGS 0x100a37a0
void PHS_GetObjects(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong *n, ulong f)
{
    *n = g_10f1f658.M_100ba460(a, b, out, *n, f);
}

// FUNCTION: LOGS 0x100a37d0
int PHS_Object_GetCollision(s_PHS_colliding_info *c)
{
    if (c->m_2c & 1)
        return g_10f1f658.M_100bb000(c->m_8->m_8, c->m_0, c->m_c, c->m_10, &c->m_18, &c->m_1c, &c->m_20, &c->m_2c, c->m_14, c->m_4);
    return g_10f1f658.M_100c4ea0(c->m_8->m_8, c->m_0, c->m_c, c->m_10, &c->m_18, &c->m_1c, &c->m_20, &c->m_2c, c->m_14);
}

// FUNCTION: LOGS 0x100a3840
void PHS_Object_AddMomentum(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e)
{
    g_10f1f658.M_100be010(p->m_8, a, b, c, d, e, 0, 0, 0);
}

// STUB: LOGS 0x100a3880 stack slots of two c_Matrix temporaries swapped
void LOG_100a3880(c_PHS_do *p, int a, int b, int c)
{
    p->m_0->m_obj->Update();
    g_10f1f658.M_100c1660(p->m_8, a, b, c);
    c_Matrix m = p->m_0->m_obj->M_100087b0();
}

// FUNCTION: LOGS 0x100a3a00
void PHS_Object_GetBSphere(c_PHS_do *p, s_sphere *s)
{
    g_10f1f658.M_100bbed0(p->m_8, s);
}

// FUNCTION: LOGS 0x100a3a20
float PHS_GetSphereToObjectMoveParam(s_sphere *s, c_Vector3 *v, c_PHS_do *p, c_Vector3 *a, c_Vector3 *b)
{
    return g_10f1f658.M_100bc0e0(s, v, p->m_8, a, b);
}

// FUNCTION: LOGS 0x100a3a50
ulong PHS_GetObjectFacesCollidingSphere(c_PHS_do *p, s_sphere *s, c_cface *f, ulong n)
{
    return g_10f1f658.M_100bc520(p->m_8, s, s->m_r, f, n);
}

// FUNCTION: LOGS 0x100a3a80
ulong LOG_100a3a80(s_sphere *s, ulong n, s_sphere **out, s_COM_COL_sphdo *d)
{
    ulong k = n;
    COM_COL_SphDO_Get(s, d, out, &k);
    return k;
}

// FUNCTION: LOGS 0x100a3ab0
void PHS_SetObjectParent(c_PHS_do *p, c_PHS_do *q)
{
    if (q)
        g_10f1f658.M_100aebe0(p->m_8, q->m_8);
    else
        g_10f1f658.M_100aebe0(p->m_8, 0);
}

// FUNCTION: LOGS 0x100a3af0
void PHS_GetObjectKinetics(c_PHS_do *p, c_PHS_dynamo *d)
{
    g_10f1f658.M_100c2a20(p->m_8, &d->m_0, &d->m_c, &d->m_10, &d->m_1c, d->m_20, d->m_70, &d->m_160);
}

// FUNCTION: LOGS 0x100a3b30
void PHS_SetObjectKinetics(c_PHS_do *p, c_PHS_dynamo *d)
{
    g_10f1f658.M_100c2dd0(p->m_8, &d->m_0, d->m_c, &d->m_10, d->m_1c, d->m_20, d->m_70);
}

// FUNCTION: LOGS 0x100a3b60
int PHS_GetObjectChildren(c_PHS_do *p, c_PHS_do **out, ulong *n)
{
    return g_10f1f658.M_100c31b0(p->m_8, out, n) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3b90
c_PHS_do *PHS_GetObjectParent(c_PHS_do *p)
{
    return g_10f1f658.M_100c3200(p->m_8);
}

// FUNCTION: LOGS 0x100a3bb0
int PHS_GetObjectFaces(c_PHS_do *p, c_Vector3 *v, ulong *n, ulong *k)
{
    return g_10f1f658.M_100c3220(p->m_8, v, n, k) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3be0
int PHS_GetObjectColSphere(c_PHS_do *p, s_sphere *s)
{
    return g_10f1f658.M_100c3300(p->m_8, s, 0);
}

// FUNCTION: LOGS 0x100a3c00
int PHS_GetObjectNetInfo(c_PHS_do *p, void *b, ulong *n)
{
    return g_10f1f658.M_100c3420(p->m_8, b, n) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3c30
int PHS_SetObjectNetInfo(c_PHS_do *p, void *b)
{
    return g_10f1f658.M_100c3820(p->m_8, b) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3c50
int PHS_SetObjectNetInfo(c_PHS_do *p, void *a, void *b, float t)
{
    return g_10f1f658.M_100c3a20(p->m_8, a, b, t) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3c80
int PHS_IsObjectFrozen(c_PHS_do *p)
{
    if (!g_10f1f658.M_100c3c30(p->m_8))
        return g_10f1f658.M_100c4780(p->m_8) == true;
    return 1;
}

// FUNCTION: LOGS 0x100a3cc0
int PHS_SetObjectFrozenFlag(c_PHS_do *p, int b)
{
    return g_10f1f658.M_100c3c50(p->m_8, b == 1) == true;
}

// FUNCTION: LOGS 0x100a3cf0
int PHS_SetObjectGhostFlag(c_PHS_do *p, int b)
{
    return g_10f1f658.M_100c3d40(p->m_8, b == 1) == true;
}

// FUNCTION: LOGS 0x100a3d20
int PHS_GetObjectGhostFlag(c_PHS_do *p)
{
    return g_10f1f658.M_100c3d50(p->m_8) == true;
}

// FUNCTION: LOGS 0x100a3d40
void PHS_GetObjectStatic(c_PHS_do *p, s_PHS_do_static *s)
{
    g_10f1f658.M_100c44c0(p->m_8, s);
}

// FUNCTION: LOGS 0x100a3d60
void PHS_SetObjectStatic(c_PHS_do *p, s_PHS_do_static *a, s_PHS_do_static *b, float t)
{
    g_10f1f658.M_100c3d90(p->m_8, a, b, t);
}

// FUNCTION: LOGS 0x100a3d90
int PHS_IsObjectWithZeroWeight(c_PHS_do *p)
{
    return g_10f1f658.M_100c4780(p->m_8) == true;
}

// FUNCTION: LOGS 0x100a3db0
int PHS_GetObjectWorldSpaceColItem(c_PHS_do *p, ulong id, void *b, ulong *n)
{
    ulong t = id & 0xff000000;
    if (t == 0)
        return g_10f1f658.M_100c47b0(p->m_8, id & 0xffffff, b, n) == true;
    if (t == 0x1000000)
        return g_10f1f658.M_100c4af0(p->m_8, id & 0xffffff, b, n) == true;
    if (t == 0x2000000)
        return g_10f1f658.M_100c4e20(p->m_8, id & 0xffffff, b, n) == true;
    if (t == 0x4000000)
        return g_10f1f658.M_100c3300(p->m_8, b, n);
    return 0;
}

// FUNCTION: LOGS 0x100a3e80
int PHS_AddWheelToObject(c_PHS_do *p, s_PHS_wheeldata *w)
{
    return g_10f1f658.M_100cee90(p->m_8, &w->m_0, &w->m_c, &w->m_18, w->m_24, w->m_28, w->m_2c, w->m_30, w->m_34, w->m_38, w->m_3c, w->m_40, w->m_54, w->m_58, w->m_44, w->m_48, w->m_4c, w->m_50, 0.05f, 0.05f, w->m_5c, w->m_60);
}

// FUNCTION: LOGS 0x100a3ef0
int PHS_GetObjectWheelData(c_PHS_do *p, int i, s_PHS_wheeldata *w)
{
    return g_10f1f658.M_100cf120(p->m_8, i, &w->m_0, &w->m_c, &w->m_18, &w->m_24, &w->m_28, &w->m_2c, &w->m_30, &w->m_34, &w->m_38, &w->m_3c, &w->m_40, &w->m_54, &w->m_58, &w->m_44, &w->m_48, &w->m_4c, &w->m_50, 0, 0, &w->m_5c, &w->m_60) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3f60
int PHS_SetObjectWheelData(c_PHS_do *p, int i, s_PHS_wheeldata *w)
{
    return g_10f1f658.M_100cef10(p->m_8, i, &w->m_0, &w->m_c, &w->m_18, &w->m_24, &w->m_28, &w->m_2c, &w->m_30, &w->m_34, &w->m_38, &w->m_3c, &w->m_40, &w->m_54, &w->m_58, &w->m_44, &w->m_48, &w->m_4c, &w->m_50, 0, 0, &w->m_5c, &w->m_60) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3fd0
int PHS_RemoveWheelFromObject(c_PHS_do *p, int i)
{
    return g_10f1f658.M_100cf330(p->m_8, i) ? 1 : 0;
}

// FUNCTION: LOGS 0x100a3ff0
int PHS_ObjectSphereCollision(c_PHS_do *p, s_sphere *s)
{
    return g_10f1f658.M_100bcb40(p->m_8, s, s->m_r) == true;
}

// FUNCTION: LOGS 0x100a4020
void PHS_SetObjectAirResistance(c_PHS_do *p, float a, float b, float c)
{
    g_10f1f658.M_100cf370(p->m_8, a, b, c);
}

// FUNCTION: LOGS 0x100a4050
int PHS_ObjectBboxSphereCollision(c_PHS_do *p, s_sphere *s)
{
    return g_10f1f658.M_100bcdd0(p->m_8, s, s->m_r) == true;
}

// FUNCTION: LOGS 0x100a4080
int PHS_ObjectBboxLineCollision(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, float r)
{
    return g_10f1f658.M_100bd0f0(p->m_8, a, b, r) == true;
}

// FUNCTION: LOGS 0x100a40c0
void PHS_DO_ReIndexMaterials(c_PHS_do *p)
{
    g_10f1f658.M_100add30(p->m_8);
}

// FUNCTION: LOGS 0x100a40e0
ulong PHS_GetObjectFlags(c_PHS_do *p)
{
    return g_10f1f658.M_100c3d60(p->m_8);
}

// FUNCTION: LOGS 0x100a4100
void PHS_SetObjectFlags(c_PHS_do *p, ulong f)
{
    g_10f1f658.M_100c3d70(p->m_8, f);
}

// FUNCTION: LOGS 0x100a4120
void PHS_SetObjectRestTime(c_PHS_do *p, float t)
{
    g_10f1f658.M_100cf3a0(p->m_8, t);
}

// FUNCTION: LOGS 0x100a4140
float PHS_GetObjectRestTime(c_PHS_do *p)
{
    return g_10f1f658.M_100cf3c0(p->m_8);
}

// FUNCTION: LOGS 0x100a4770
void PHS_IWantToFloat(c_PHS_do *p, s_SC_PHS_IWantToFloat *f)
{
    g_10f1f658.M_100d3c30(p->m_8, &f->m_0, &f->m_c, &f->m_18, &f->m_24, f->m_30, f->m_34, f->m_38, f->m_3c, f->m_40, f->m_44, f->m_48, f->m_4c);
}

// FUNCTION: LOGS 0x100a47c0
void PHS_StabilizeObject(c_PHS_do *p)
{
    g_10f1f658.M_100d3d00(p->m_8);
}

// FUNCTION: LOGS 0x100a47e0
int PHS_TestObjectNormals(c_PHS_do *p, s_sphere *s, float r)
{
    return g_10f1f658.M_100d6630(p->m_8, s, r) == true;
}

// FUNCTION: LOGS 0x100a4810
void PHS_GetObjectSoundInfo(c_PHS_do *p, ulong i, c_Vector3 *v, float *a, float *b)
{
    if (!p) {
        LOG_10138220(1, "c_PHS_do *dobj==NULL - file: %s, line: %d", "D:\\PTEN\\src\\com_phs.cpp", 0x5f5);
        if (v) {
            v->x = 1e20f;
            v->y = 1e20f;
            v->z = 1e20f;
        }
        if (a)
            *a = 0.0f;
        if (b)
            *b = 0.0f;
        return;
    }
    if (!p->m_8) {
        if (v) {
            v->x = 1e20f;
            v->y = 1e20f;
            v->z = 1e20f;
        }
        if (a)
            *a = 0.0f;
        if (b)
            *b = 0.0f;
        return;
    }
    g_10f1f658.M_100d6740(p->m_8, i, v, a, b);
}

// FUNCTION: LOGS 0x100a48b0
ulong LOG_100a48b0(c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n)
{
    s_NOD *buf[500];
    ulong k = 0;
    ulong num = g_10f1f658.M_100d4210(a, b, buf, 500, 4);
    for (ulong i = 0; i < num; i++)
        k += g_10f1f658.M_100d4e10(buf[i]->m_phs->m_8, a, b, &f[k], n - k);
    return k;
}

// FUNCTION: LOGS 0x100a4950
ulong LOG_100a4950(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f)
{
    return g_10f1f658.M_100d4210(a, b, out, n, f);
}

// FUNCTION: LOGS 0x100a4980
ulong LOG_100a4980(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n)
{
    return g_10f1f658.M_100d4e10(p->m_8, a, b, f, n);
}

// FUNCTION: LOGS 0x100a49b0
int LOG_100a49b0(int a, int b)
{
    g_10f1f658.M_100d5370(a, b);
    return 1;
}

// FUNCTION: LOGS 0x100a49d0
int PHS_IsAnyFaceInSphere(s_sphere *s)
{
    return g_10f1f658.M_100d53a0(s, s->m_r) != 0;
}

// FUNCTION: LOGS 0x100a49f0
void PHS_SetWetArea(int b)
{
    g_10f1f658.M_100d5d00(b);
}

// FUNCTION: LOGS 0x100a4a00
int PHS_IsObjectCollidingWithPlayer(s_sphere *s)
{
    return g_10f1f658.M_100d5d10(s);
}

// FUNCTION: LOGS 0x100a4a10
void PHS_MoveObjectToFreeSpace(c_PHS_do *p, int a, float b)
{
    g_10f1f658.M_100d6a20(p->m_8, b);
}

extern ulong g_10f4c490, g_10f4c494, g_10f4c498, g_10f4c49c, g_10f4c4a0;
extern unsigned char g_10f4c4a4;
extern c_Vector3 g_10f30dd0;
extern float g_1017cacc, g_1017cad0, g_1017cad4, g_1017cad8;
extern char *g_1017cadc, *g_1017cae0;

// FUNCTION: LOGS 0x100a70f0
void PHS_ReleasePHSInfo(s_PHS_CreateDO *p)
{
    for (unsigned int i = 0; i < p->m_98; i++) {
        if (p->m_58[i]) {
            HeapFree(g_110cb9f0, 0, p->m_58[i]);
            p->m_58[i] = 0;
        }
    }
}

// FUNCTION: LOGS 0x100a7140
void LOG_100a7140()
{
    g_10f30dd0.x = 0;
    g_10f30dd0.y = 0;
    g_10f30dd0.z = 0;
}

inline float F_Get(float f) { return f; }

// FUNCTION: LOGS 0x100a7160
void PHS_GetSndPhsInfo(ulong *a, ulong *b, ulong *c, ulong *d, ulong *e, c_Vector3 *v, float *f, float *g, float *h, float *i, char **s)
{
    *a = g_10f4c490;
    *b = g_10f4c494;
    *c = g_10f4c498;
    *d = g_10f4c49c;
    *e = g_10f4c4a0;
    *v = g_10f30dd0;
    *f = F_Get(g_1017cad4);
    *g = F_Get(g_1017cad8);
    *h = F_Get(g_1017cacc);
    *i = F_Get(g_1017cad0);
    if (!g_10f4c4a4)
        *s = g_1017cadc;
    else
        *s = g_1017cae0;
}

struct s_LogBox { float x0, x1, y0, y1, z0, z1; };

inline void Min3(float &r, const float &a, const float &b, const float &c) { if (a < b) { if (a < c) r = a; else r = c; } else { if (b < c) r = b; else r = c; } }
inline void Max3(float &r, const float &a, const float &b, const float &c) { if (a > b) { if (a > c) r = a; else r = c; } else { if (b > c) r = b; else r = c; } }

// FUNCTION: LOGS 0x100a7210
void LOG_100a7210(float *a, float *b, float *c, s_LogBox *r)
{
    Min3(r->x0, a[0], b[0], c[0]);
    Max3(r->x1, a[0], b[0], c[0]);
    Min3(r->y0, a[1], b[1], c[1]);
    Max3(r->y1, a[1], b[1], c[1]);
    Min3(r->z0, a[2], b[2], c[2]);
    Max3(r->z1, a[2], b[2], c[2]);
}
