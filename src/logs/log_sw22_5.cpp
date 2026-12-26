// logs.dll: renderer front end: dummies, spheres, sectors, ocluders, depth buffer.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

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
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    c_Matrix *m_68;             // +0x68

    void Init(c_POS *parent, int flags); // 0x100e0520
    void Release(unsigned long *link); // 0x10008250
    void GetMatrix(c_Matrix *out); // 0x100087b0

    void SetPos(c_Vector3 &v) { m_move->m_pos = v; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }
    void SetRotZ(float z) { m_move->m_rot.z = z; m_flags |= 4; }
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[4];
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
    class c_Skel *m_skel;       // +0x84
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_lig_light;

class c_Skel {
public:
    void M_10017b50(); // 0x10017b50
    void M_10017130(); // 0x10017130
};

struct s_ObjInfo { int _00[2]; unsigned char m_8; };
struct s_FaceGroup { int _00; uint m_4; };
struct s_SecLink { void *m_sec; s_SecLink *m_next; };
struct s_ObjSec { int _00[7]; s_SecLink *m_link; };

class I3D_obj {
public:
    virtual void v00();
    virtual void Render(uint i, int a); // +0x04
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual uint GetCount(int a); // +0x14
    virtual uint GetNumFaces(uint i); // +0x18
    virtual uint GetGroups(s_FaceGroup ***out, int a); // +0x1c
    int _04[9];
    s_ObjInfo *m_28;            // +0x28
    int _2c[4];
    s_SecLink *m_3c;            // +0x3c
    int _40;
    s_ObjSec *m_44;             // +0x44
};

struct s_RenDummy {
    int m_type;                 // +0x00
    c_POS *m_pos;               // +0x04
    s_NOD *m_nod;              // +0x08
    int _0c[5];
    void *m_20;                 // +0x20
};

struct s_RenK {
    s_NOD *m_nod;               // +0x00
    uint m_n;                   // +0x04
    s_sphere m_sph[100];        // +0x08
    ulong m_col[100];           // +0x648
    s_NOD *m_x[100];            // +0x7d8
};

class c_REN_Ocluder {
public:
    c_REN_Ocluder *m_orig;      // +0x00
    int m_4;                    // +0x04
    uint m_n;                   // +0x08
    struct s_RenPoly *m_poly;   // +0x0c
    c_Vector3 m_center;         // +0x10
    float m_r;                  // +0x1c
    int m_refs;                 // +0x20

    void Release();
    void Compute();
    void Render(); // 0x100e8a70
};

struct s_RenPoly {
    c_Vector3 m_v[3];           // +0x00
    int _24[4];
};

struct s_Portal {
    int m_0;                    // +0x00
    uint m_n;                   // +0x04
    int m_8;                    // +0x08
    s_RenPoly *m_poly;          // +0x0c
    c_Vector3 m_center;         // +0x10
    float m_r;                  // +0x1c
    c_Vector3 m_normal;         // +0x20

    void Compute();
};

class c_SEC {
public:
    int m_0;                    // +0x00
    c_SEC *m_orig;              // +0x04
    uint m_n;                   // +0x08
    s_RenPoly *m_poly;          // +0x0c
    int _10[4];
    uint m_nPortal;             // +0x20
    s_Portal *m_portal;         // +0x24
    int _28;
    void *m_2c;                 // +0x2c
    int _30;
    void *m_34;                 // +0x34
    int m_refs;                 // +0x38

    void Release();
    void Render(); // 0x100e75a0
    void M_100e7710(); // 0x100e7710
};

struct s_CalcBSphData {
    c_Vector3 *m_p;             // +0x00
    ulong m_stride;             // +0x04
    ulong m_n;                  // +0x08
};

class c_DepthBuf {
public:
    void *m_0;                  // +0x00
    uint m_w;                   // +0x04
    uint m_h;                   // +0x08
    void Release();
    inline void ReleaseIn();
    inline void Init(uint w, uint h);
};

class c_RenBuffer {
public:
    int _00[32];
    void Init(uint max, float a, uint b, uint c, int pairs, int specials, int d, int e); // 0x100e4790
    void Release(); // 0x100e4910
};

class c_REN_lights {
public:
    s_lig_light *m_light[254];  // +0x000
    int m_on;                   // +0x3f8
    c_Vector3 m_ambient;        // +0x3fc
    c_Vector3 m_dir;            // +0x408
    c_Vector3 m_diffuse;        // +0x414
    inline void Init();
};

class c_RenDev {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual HINSTANCE GetInstance(); // +0x64
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual void vcc(); virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec(); virtual void vf0();
    virtual void vf4(); virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c();
    virtual void SetZ(int a); // +0x130
    virtual void v134();
    virtual void SetCull(int a); // +0x138
    virtual int GetCull(); // +0x13c
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c(); virtual void v150();
    virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178();
    virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c();
    virtual void v190(); virtual void v194(); virtual void v198();
    virtual void TexRelease(void *t); // +0x19c
    virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0();
    virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8();
    virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec();
    virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214();
    virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228();
    virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250();
    virtual void v254(); virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264();
    virtual void v268(); virtual void v26c(); virtual void v270(); virtual void v274(); virtual void v278();
    virtual void v27c(); virtual void v280(); virtual void v284(); virtual void v288(); virtual void v28c();
    virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c(); virtual void v2a0();
    virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8();
    virtual void v2cc(); virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc();
    virtual void v2e0(); virtual void v2e4(); virtual void v2e8(); virtual void v2ec(); virtual void v2f0();
    virtual void v2f4(); virtual void v2f8(); virtual void v2fc(); virtual void v300(); virtual void v304();
    virtual int GetLightNr(s_lig_light *l); // +0x308
};

extern c_RenDev *g_1036f8a0;
extern void (__cdecl *g_1018f094)(struct s_NOD *,int,void *);
#define g_1018f094 (*(int (**)(s_NOD *, int, void *))&g_1018f094)

extern s_NOD *g_10ff34ac;
extern int g_10ff34b0;
extern s_RenK *g_10fa6a54;
extern uint g_10fa6a14;
extern I3D_obj *g_10ff348c[5];
extern c_SEC *g_10fe6c60[64];
extern uint g_10fa6a58;
extern c_REN_Ocluder *g_10fa6a5c[128];
extern uint g_10fa692c;
extern HWND g_10fa62dc;
extern c_DepthBuf *g_10fa62d8;
extern uint g_1017ed38;
extern float g_1036f898;
extern float g_1036f89c;
extern uint g_10fe6d60;
extern int g_10fe6d64;
extern float g_10fe6d68;
extern void *g_10fa6934;
extern void *g_10fa6938;
extern float g_10fa6958;
extern c_RenBuffer *g_10ff34a0;
extern class c_LIG g_10fa6300;
#define g_10fa6300 (*(c_REN_lights *)&g_10fa6300)

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int COM_TXT_strings_same(char *a, char *b); // 0x10138610
void BES_DoRenderDummy(c_POS *p, ulong type, ulong col, float size, int a); // 0x1000e930
void BES_RenderLight(c_POS *p, ulong type, s_lig_light *l); // 0x100100f0
void LOG_10010f10(c_POS *p, int type, int nr); // 0x10010f10
void LOG_1000e7c0(s_NOD *n); // 0x1000e7c0
void LOG_1000e700(s_NOD *n); // 0x1000e700
void LOG_1000e760(s_NOD *n); // 0x1000e760
void LOG_1000e200(s_NOD *n); // 0x1000e200
void LOG_1000e220(s_NOD *n); // 0x1000e220
void LOG_1000e620(s_RenDummy *d); // 0x1000e620
void LOG_1000e240(s_RenDummy *d); // 0x1000e240
void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
void XBES_Remove_Scene(s_NOD *n); // 0x10011970
s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *parent, c_POS *p, ulong flags); // 0x10012e60
I3D_obj *BES_GetFirst_I3D_obj(s_NOD *n); // 0x10012130
void BES_RenderNOD(s_NOD *n, ulong mode); // 0x100114c0
void REN_RenderNOD(s_NOD *n, ulong mode); // 0x100e6a30
I3D_obj *BES_OBJ_GetCurLodDstr(I3D_obj *o, ulong *a); // 0x1000d1d0
int COM_SPO_SectorInteriorIsVisible(void *s); // 0x100fe8d0
void Calculate_BSphere_points(s_CalcBSphData **d, ulong n, ulong it, c_Vector3 *c, float *r); // 0x10027450
void COM_LDR_Init(ulong a, ulong b); // 0x100ea020
void INI_release(void *p); // 0x10068950
void *LOG_10121be0(uint w, uint h, int bpp); // 0x10121be0
void LOG_10124700(void *p); // 0x10124700

inline void POS_SetPos(c_POS *p, c_Vector3 v)
{
    p->m_move->m_pos = v;
    p->m_flags |= 4;
}

inline void POS_SetRot(c_POS *p, float x, float y, float z)
{
    p->m_move->m_rot.x = x;
    p->m_move->m_rot.y = y;
    p->m_move->m_rot.z = z;
    p->m_flags |= 4;
}

inline void POS_SetScale(c_POS *p, float x, float y, float z)
{
    p->m_move->m_scale.x = x;
    p->m_move->m_scale.y = y;
    p->m_move->m_scale.z = z;
    p->m_flags |= 0xc;
}

// STUB: LOGS 0x100e59a0 flag updates as load/or/store, jump table layout
void LOG_100e59a0(s_RenDummy *d)
{
    switch (d->m_type) {
    case 10:
        g_1018f094(0, 5, d);
        break;
    case 1:
        if (COM_TXT_strings_same(d->m_nod->m_name, "!northstar!")) {
            c_POS *p = d->m_pos;
            if (g_10ff34ac) {
            POS_SetPos(g_10ff34ac->m_pos, p->m_move->m_pos);
            g_10ff34ac->m_pos->SetRot( p->m_move->m_rot.x, p->m_move->m_rot.y, p->m_move->m_rot.z);
            g_10ff34ac->m_pos->SetScale( p->m_move->m_scale.x, p->m_move->m_scale.y, p->m_move->m_scale.z);
            REN_RenderNOD(g_10ff34ac, 0);
            }
        }
        BES_DoRenderDummy(d->m_pos, d->m_type, 0, 0, 0);
        break;
    case 24:
        BES_DoRenderDummy(d->m_pos, 9, 0xff8888, 0.1f, 0);
        g_1018f094(d->m_nod, 0xe, 0);
        break;
    case 25:
        g_1018f094(d->m_nod, 0x11, 0);
        BES_DoRenderDummy(d->m_pos, 9, 0xff0088, 0.3f, 0);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 16:
        BES_DoRenderDummy(d->m_pos, d->m_type, 0, 0, 0);
        break;
    case 3:
        BES_RenderLight(d->m_pos, d->m_type, (s_lig_light *)d->m_nod->m_data);
        LOG_10010f10(d->m_pos, d->m_type, g_1036f8a0->GetLightNr((s_lig_light *)d->m_nod->m_data));
        break;
    case 23:
        LOG_10010f10(d->m_pos, d->m_type, 0);
        break;
    case 4:
    case 11:
        LOG_10010f10(d->m_pos, d->m_type, 0);
        break;
    case 12:
        LOG_1000e7c0(d->m_nod);
        break;
    case 14:
        LOG_1000e700(d->m_nod);
        break;
    case 15:
        LOG_1000e760(d->m_nod);
        break;
    case 13:
        LOG_1000e200(d->m_nod);
        break;
    case 17:
        LOG_1000e220(d->m_nod);
        break;
    case 18:
        d->m_nod->m_skel->M_10017b50();
        break;
    case 19:
        d->m_nod->m_skel->M_10017130();
        break;
    case 9:
        g_1018f094(d->m_nod, 5, 0);
        break;
    case 20:
        LOG_1000e620(d);
        break;
    case 21:
        LOG_1000e240(d);
        break;
    case 22:
        g_1018f094(d->m_nod, 0xd, d->m_20);
        break;
    }
}

// FUNCTION: LOGS 0x100e5c80
void LOG_100e5c80()
{
    if (!g_10fa6a54)
        return;
    for (uint i = 0; i < 100; i++)
        if (g_10fa6a54->m_x[i])
            BES_ReleaseNOD(g_10fa6a54->m_x[i]);
    if (g_10fa6a54->m_nod) {
        BES_ReleaseNOD(g_10fa6a54->m_nod);
        XBES_Remove_Scene(g_10fa6a54->m_nod);
        g_10fa6a54->m_nod = 0;
    }
    BES_FREE(g_10fa6a54);
}

// FUNCTION: LOGS 0x100e61f0
void BES_DEV_RenK_Begin()
{
    g_10fa6a54->m_n = 0;
}

// FUNCTION: LOGS 0x100e6200
void BES_DEV_RenK_Add(s_sphere *s, ulong col)
{
    g_10fa6a54->m_sph[g_10fa6a54->m_n] = *s;
    g_10fa6a54->m_col[g_10fa6a54->m_n] = col;
    g_10fa6a54->m_n++;
}

struct s_ObjNod { int _00[2]; s_NOD *m_nod; };

// FUNCTION: LOGS 0x100e6250
void BES_DEV_RenK_End()
{
    for (uint i = 0; i < g_10fa6a54->m_n; i++) {
        if (!g_10fa6a54->m_x[i])
            g_10fa6a54->m_x[i] = BES_NOD_Duplicate(g_10fa6a54->m_nod, 0, 0, 0);
        s_ObjNod *o = (s_ObjNod *)BES_GetFirst_I3D_obj(g_10fa6a54->m_x[i]);
        if (o) {
            POS_SetPos(o->m_nod->m_pos, g_10fa6a54->m_sph[i].m_pos);
            float r = g_10fa6a54->m_sph[i].m_r;
            POS_SetScale(o->m_nod->m_pos, r, r, r);
            BES_RenderNOD(g_10fa6a54->m_x[i], 0);
        } else {
            COM_message("Kurva drat!!!");
        }
    }
}

inline s_SecLink *OBJ_VisibleSector(I3D_obj *o)
{
    s_SecLink *l = o->m_3c;
    if (!l && o->m_44)
        l = o->m_44->m_link;
    if (l) {
        while (l) {
            if (COM_SPO_SectorInteriorIsVisible(l->m_sec) == 1)
                break;
            l = l->m_next;
        }
        return l;
    }
    return (s_SecLink *)0xaabbccdd;
}

inline void REN_IskeLast_Add(I3D_obj *o)
{
    if (g_10fa6a14 < 5)
        g_10ff348c[g_10fa6a14++] = o;
    else
        LG(2, "REN_IskeLast_Add");
}

// FUNCTION: LOGS 0x100e6a30
void REN_RenderNOD(s_NOD *n, ulong mode)
{
    ulong i;
    if (n->m_flags & 0x8000)
        return;
    switch (n->m_type) {
    case 1:
        if (n->m_flags & 1)
            break;
        I3D_obj *o = BES_OBJ_GetCurLodDstr((I3D_obj *)n->m_data, &i);
        if (o) {
            s_SecLink *l = OBJ_VisibleSector(o);
            if (g_10ff34b0 == 1 || l) {
                if (n->m_flags & 0x1000) {
                    REN_IskeLast_Add(o);
                    return;
                }
                s_FaceGroup **g;
                uint num = o->GetGroups(&g, 1);
                for (i = 0; i < num; g++, i++) {
                    switch (mode) {
                    case 0:
                        break;
                    default:
                        COM_message("REN_RenderNOD() , undefined block_types: %d", mode);
                        break;
                    case 2:
                        if (o->m_28 && o->m_28->m_8 < 0xff)
                            break;
                        if (!*g)
                            continue;
                        if ((*g)->m_4 <= 2)
                            continue;
                        break;
                    case 1:
                        if (o->m_28 && o->m_28->m_8 < 0xff)
                            continue;
                        if (*g && (*g)->m_4 > 2)
                            continue;
                        break;
                    }
                    o->Render(i, 0);
                }
            }
        }
        break;
    }
    for (i = 0; i < n->m_nChild; i++)
        REN_RenderNOD(n->m_child[i], mode);
}

// FUNCTION: LOGS 0x100e6be0
I3D_obj *LOG_100e6be0(s_NOD *n, uint *out)
{
    if (COM_TXT_strings_same(n->m_name, "0A_head")) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        uint best = 0xffffffff;
        uint num = o->GetCount(0);
        for (uint i = 0; i < num; i++) {
            uint f = o->GetNumFaces(i);
            if (f < best) {
                best = f;
                *out = i;
            }
        }
        return o;
    }
    for (uint c = 0; c < n->m_nChild; c++) {
        I3D_obj *r = LOG_100e6be0(n->m_child[c], out);
        if (r)
            return r;
    }
    return 0;
}

// FUNCTION: LOGS 0x100e6c70
void LOG_100e6c70(s_NOD *n, int show)
{
    if (COM_TXT_strings_same(n->m_name, "0A_head") || COM_TXT_strings_same(n->m_name, "0B_head") ||
        COM_TXT_strings_same(n->m_name, "0C_head")) {
        if (show)
            n->m_flags &= ~0x8000;
        else
            n->m_flags |= 0x8000;
    }
    for (uint c = 0; c < n->m_nChild; c++)
        LOG_100e6c70(n->m_child[c], show);
}

// FUNCTION: LOGS 0x100e71e0
void c_DepthBuf::Release()
{
    INI_release(m_0);
    c_DepthBuf *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

struct c_Vec3 {
    float x, y, z;
};

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float V_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

inline void V_Normalize(c_Vector3 *v)
{
    float l = V_Len(v->x, v->y, v->z);
    if (l > 0) {
        float k = 1.0f / l;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

inline void REN_CalcSphere(s_RenPoly *&poly, uint &num, c_Vector3 *c, float *r)
{
    s_CalcBSphData d;
    s_CalcBSphData *pd;
    c_Vector3 *p = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, num * sizeof(c_Vector3) * 3);
    d.m_p = p;
    d.m_stride = sizeof(c_Vector3);
    d.m_n = num * 3;
    for (uint i = 0; i < num; i++) {
        *p++ = poly[i].m_v[0];
        *p++ = poly[i].m_v[1];
        *p++ = poly[i].m_v[2];
    }
    pd = &d;
    Calculate_BSphere_points(&pd, 1, 11, c, r);
    BES_FREE(d.m_p);
}

// FUNCTION: LOGS 0x100e72e0
void s_Portal::Compute()
{
    s_CalcBSphData d;
    s_CalcBSphData *pd;
    c_Vector3 *p = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, m_n * sizeof(c_Vector3) * 3);
    d.m_p = p;
    d.m_stride = sizeof(c_Vector3);
    d.m_n = m_n * 3;
    for (uint i = 0; i < m_n; i++) {
        *p++ = m_poly[i].m_v[0];
        *p++ = m_poly[i].m_v[1];
        *p++ = m_poly[i].m_v[2];
    }
    pd = &d;
    Calculate_BSphere_points(&pd, 1, 11, &m_center, &m_r);
    BES_FREE(d.m_p);
    c_Vector3 a = V_Sub(m_poly->m_v[1], m_poly->m_v[0]);
    c_Vector3 b = V_Sub(m_poly->m_v[2], m_poly->m_v[0]);
    m_normal = V_Cross(a, b);
    V_Normalize(&m_normal);
}

inline void PORTAL_Release(s_Portal *p)
{
    p->m_n = 0;
    BES_FREE(p->m_poly);
}

// FUNCTION: LOGS 0x100e74d0
void c_SEC::Release()
{
    if (--m_refs == 0) {
        BES_FREE(m_poly);
        BES_FREE(m_34);
        BES_FREE(m_2c);
        for (uint i = 0; i < m_nPortal; i++)
            PORTAL_Release(&m_portal[i]);
        BES_FREE(m_portal);
        c_SEC *t = this;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

// FUNCTION: LOGS 0x100e8610
void LOG_100e8610()
{
    for (uint i = 0; i < 64; i++) {
        if (g_10fe6c60[i]) {
            g_10fe6c60[i]->Release();
            g_10fe6c60[i] = 0;
        }
    }
}

inline void OCL_Release(c_REN_Ocluder *o)
{
    if (--o->m_refs == 0) {
        if (o->m_orig)
            o->m_orig->Release();
        BES_FREE(o->m_poly);
        if (o)
            HeapFree(g_110cb9f0, 0, o);
    }
}

// FUNCTION: LOGS 0x100e8640
void LOG_100e8640()
{
    for (uint i = 0; i < 128; i++) {
        if (g_10fa6a5c[i]) {
            OCL_Release(g_10fa6a5c[i]);
            g_10fa6a5c[i] = 0;
        }
    }
}

// FUNCTION: LOGS 0x100e8dc0
void c_REN_Ocluder::Release()
{
    OCL_Release(this);
}

// FUNCTION: LOGS 0x100e8e10
void c_REN_Ocluder::Compute()
{
    REN_CalcSphere(m_poly, m_n, &m_center, &m_r);
}

inline void c_DepthBuf::Init(uint w, uint h)
{
    m_w = w;
    m_h = h;
    m_0 = LOG_10121be0(w, h, 4);
    LOG_10124700(m_0);
}

inline void c_DepthBuf::ReleaseIn()
{
    INI_release(m_0);
    c_DepthBuf *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

inline void DB_Release()
{
    if (g_10fa62dc) {
        DestroyWindow(g_10fa62dc);
        UnregisterClass("depth buffer", g_1036f8a0->GetInstance());
        g_10fa62dc = 0;
    }
    if (g_10fa62d8) {
        g_10fa62d8->ReleaseIn();
        g_10fa62d8 = 0;
    }
}

inline void DB_CreateIn(uint w)
{
    g_10fe6d60 = (uint)(w * g_1036f898 / g_1036f89c);
    uint h = g_10fe6d60;
    g_10fa62d8 = (c_DepthBuf *)BES_Alloc(sizeof(c_DepthBuf));
    g_10fa62d8->Init(w, h);
    g_10fe6d64 = 0;
    g_10fe6d68 = 0.6f / ((g_10fe6d60 >> 1) * 0.9f + (g_1017ed38 >> 1) * 1.1f);
}

// FUNCTION: LOGS 0x100e8ef0
void REN_DB_SetSize(ulong w)
{
    if (g_1017ed38 == w)
        return;
    DB_Release();
    g_1017ed38 = w;
    DB_CreateIn(w);
}

// FUNCTION: LOGS 0x100e9010
void REN_DEV_RenderSectors()
{
    g_1036f8a0->SetZ(0);
    int old = g_1036f8a0->GetCull();
    g_1036f8a0->SetCull(3);
    for (uint i = 1; i < g_10fa6a58; i++)
        if (g_10fe6c60[i])
            g_10fe6c60[i]->Render();
    g_1036f8a0->SetCull(old);
}

// FUNCTION: LOGS 0x100e9090
void REN_DEV_RenderOcluders()
{
    g_1036f8a0->SetZ(0);
    int old = g_1036f8a0->GetCull();
    g_1036f8a0->SetCull(3);
    for (uint i = 0; i < g_10fa692c; i++)
        if (g_10fa6a5c[i])
            g_10fa6a5c[i]->Render();
    g_1036f8a0->SetCull(old);
}

// FUNCTION: LOGS 0x100e9100
c_REN_Ocluder *REN_OCL_Duplicate(c_REN_Ocluder *src)
{
    c_REN_Ocluder *o = (c_REN_Ocluder *)BES_Alloc(sizeof(c_REN_Ocluder));
    if (g_10fa692c == 128) {
        LG(1, "REN_CreateOcluder: too many ocluders");
        return 0;
    }
    g_10fa6a5c[g_10fa692c++] = o;
    memset(o, 0, sizeof(c_REN_Ocluder));
    o->m_refs = 2;
    o->m_orig = src;
    src->m_refs++;
    o->m_4 = src->m_4;
    o->m_n = src->m_n;
    o->m_poly = (s_RenPoly *)HeapAlloc(g_110cb9f0, 0, o->m_n * sizeof(s_RenPoly));
    memcpy(o->m_poly, src->m_poly, o->m_n * sizeof(s_RenPoly));
    o->Compute();
    return o;
}

inline uint REN_FreeSector()
{
    for (uint i = 1; i < 64; i++)
        if (!g_10fe6c60[i])
            break;
    return i;
}

// FUNCTION: LOGS 0x100e91c0
c_SEC *REN_SEC_Duplicate(c_SEC *src, ulong *id)
{
    c_SEC *s = (c_SEC *)BES_Alloc(sizeof(c_SEC));
    memset(s, 0, sizeof(c_SEC));
    s->m_refs++;
    uint n = REN_FreeSector();
    if (n == 64) {
        LG(1, "REN_SEC_Duplicate: too many sectors");
        if (s)
            HeapFree(g_110cb9f0, 0, s);
        return 0;
    }
    if (n >= g_10fa6a58)
        g_10fa6a58 = n + 1;
    *id = n;
    g_10fe6c60[n] = s;
    s->m_refs++;
    s->m_0 = src->m_0;
    s->m_orig = src;
    s->m_n = src->m_n;
    s->m_poly = (s_RenPoly *)HeapAlloc(g_110cb9f0, 0, s->m_n * sizeof(s_RenPoly));
    memcpy(s->m_poly, src->m_poly, s->m_n * sizeof(s_RenPoly));
    s->m_nPortal = src->m_nPortal;
    s->m_portal = (s_Portal *)HeapAlloc(g_110cb9f0, 0, s->m_nPortal * sizeof(s_Portal));
    for (uint i = 0; i < s->m_nPortal; i++) {
        s->m_portal[i].m_0 = src->m_portal[i].m_0;
        s->m_portal[i].m_n = src->m_portal[i].m_n;
        s->m_portal[i].m_8 = src->m_portal[i].m_8;
        s->m_portal[i].m_poly = (s_RenPoly *)HeapAlloc(g_110cb9f0, 0, s->m_portal[i].m_n * sizeof(s_RenPoly));
        memcpy(s->m_portal[i].m_poly, src->m_portal[i].m_poly, s->m_portal[i].m_n * sizeof(s_RenPoly));
        s->m_portal[i].Compute();
    }
    s->M_100e7710();
    return s;
}

// FUNCTION: LOGS 0x100e9380
void LOG_100e9380(c_SEC *s)
{
    for (uint i = 1; i < 64; i++) {
        if (g_10fe6c60[i] == s && g_10fe6c60[i]) {
            g_10fe6c60[i]->Release();
            g_10fe6c60[i] = 0;
        }
    }
}

// FUNCTION: LOGS 0x100e93b0
void LOG_100e93b0(c_REN_Ocluder *o)
{
    for (uint i = 0; i < 128; i++) {
        if (g_10fa6a5c[i] == o && g_10fa6a5c[i]) {
            OCL_Release(g_10fa6a5c[i]);
            g_10fa6a5c[i] = 0;
        }
    }
}

inline void LDR_Release()
{
    if (!g_1036f8a0)
        return;
    g_10fa6958 = 0;
    if (g_10fa6934) {
        g_1036f8a0->TexRelease(g_10fa6934);
        g_10fa6934 = 0;
    }
    if (g_10fa6938) {
        g_1036f8a0->TexRelease(g_10fa6938);
        g_10fa6938 = 0;
    }
}

inline void REN_ReleaseNorthstar()
{
    if (g_10ff34ac) {
        BES_ReleaseNOD(g_10ff34ac);
        g_10ff34ac = 0;
    }
}

inline void c_REN_lights::Init()
{
    memset(m_light, 0, sizeof(m_light));
    m_ambient.x = m_ambient.y = m_ambient.z = 0.3f;
    m_diffuse.x = m_diffuse.y = m_diffuse.z = 0.8f;
    m_dir.x = m_dir.y = m_dir.z = -1.0f;
    V_Normalize(&m_dir);
    m_on = 1;
}

inline void DB_CreateDef()
{
    uint w = g_1017ed38;
    g_10fe6d60 = (uint)(w * g_1036f898 / g_1036f89c);
    uint h = g_10fe6d60;
    g_10fa62d8 = (c_DepthBuf *)BES_Alloc(sizeof(c_DepthBuf));
    g_10fa62d8->Init(w, h);
    g_10fe6d64 = 0;
    g_10fe6d68 = 0.6f / ((g_10fe6d60 >> 1) * 0.9f + (g_1017ed38 >> 1) * 1.1f);
}

// STUB: LOGS 0x100e5d00 esi/edi swapped around HeapAlloc
void BES_REN_Init()
{
    REN_ReleaseNorthstar();
    LDR_Release();
    memset(g_10fa6300.m_light, 0, sizeof(g_10fa6300.m_light));
    LOG_100e8640();
    LOG_100e8610();
    LOG_100e5c80();
    if (g_10fa62dc) {
        DestroyWindow(g_10fa62dc);
        UnregisterClass("depth buffer", g_1036f8a0->GetInstance());
        g_10fa62dc = 0;
    }
    if (g_10fa62d8) {
        g_10fa62d8->Release();
        g_10fa62d8 = 0;
    }
    if (g_10ff34a0) {
        g_10ff34a0->Release();
        g_10ff34a0 = 0;
    }
    g_10ff34a0 = (c_RenBuffer *)BES_Alloc(sizeof(c_RenBuffer));
    g_10ff34a0->Init(4000, 5.0f, 80, 500, 100, 2500, 200, 20);
    DB_CreateDef();
    for (uint i = 0; i < 64; i++) {
        if (g_10fe6c60[i]) {
            g_10fe6c60[i]->Release();
            g_10fe6c60[i] = 0;
        }
    }
    for (uint j = 0; j < 128; j++) {
        if (g_10fa6a5c[j]) {
            g_10fa6a5c[j]->Release();
            g_10fa6a5c[j] = 0;
        }
    }
    g_10fa6300.Init();
    COM_LDR_Init(0, 0);
}

// FUNCTION: LOGS 0x100e5fc0
void BES_REN_Release()
{
    REN_ReleaseNorthstar();
    LDR_Release();
    memset(g_10fa6300.m_light, 0, sizeof(g_10fa6300.m_light));
    for (uint i = 0; i < 128; i++) {
        if (g_10fa6a5c[i]) {
            OCL_Release(g_10fa6a5c[i]);
            g_10fa6a5c[i] = 0;
        }
    }
    for (uint j = 0; j < 64; j++) {
        if (g_10fe6c60[j]) {
            g_10fe6c60[j]->Release();
            g_10fe6c60[j] = 0;
        }
    }
    if (g_10fa6a54) {
        for (uint k = 0; k < 100; k++)
            if (g_10fa6a54->m_x[k])
                BES_ReleaseNOD(g_10fa6a54->m_x[k]);
        if (g_10fa6a54->m_nod) {
            BES_ReleaseNOD(g_10fa6a54->m_nod);
            XBES_Remove_Scene(g_10fa6a54->m_nod);
            g_10fa6a54->m_nod = 0;
        }
        BES_FREE(g_10fa6a54);
    }
    DB_Release();
    if (g_10ff34a0) {
        g_10ff34a0->Release();
        g_10ff34a0 = 0;
    }
}
