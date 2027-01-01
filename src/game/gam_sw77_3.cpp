// Swarm 77, part 3: draws the first person view (hands and weapon) of the current player.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3 Cross(c_Vector3 b) const;             // 0x10024fc0
    float x, y, z;
    c_Vector3() {}
};
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
struct s_NOD;
class c_POS;
class c_ISKE;
class c_SPO_Walker;
struct s_RenderBuffer_nod_iske {
    s_NOD *m_nod;
    c_ISKE *m_iske;
};
class c_Matrix {
public:
    float m[4][4];
};
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_PROF2_Begin(unsigned long id);
__declspec(dllimport) void COM_PROF2_End(unsigned long id);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_SNEAK_GetLookVector(void *s, c_Vector3 *v);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *i, float dt);
__declspec(dllimport) void ISKE_SetTransformAttObjs(c_ISKE *i, int a);
__declspec(dllimport) void ISKE_AddAttObjExt(c_ISKE *i, s_NOD *n, void *p, int a);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *i, s_NOD *n, void *p);
__declspec(dllimport) void ISKE_SetWalkerAttObjs(c_ISKE *i, c_SPO_Walker *w);
__declspec(dllimport) void SPO_UpdateNodSPOWalker(s_NOD *n, c_SPO_Walker *w);
__declspec(dllimport) void REN_Render_Nod_Iske(s_RenderBuffer_nod_iske *b, unsigned long fl);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);

inline void GAM_Euler(c_Matrix &r, float x, float y, float z)
{
    r.m[0][3] = 0;
    r.m[1][3] = 0;
    r.m[2][3] = 0;
    r.m[3][0] = 0;
    r.m[3][1] = 0;
    r.m[3][2] = 0;
    r.m[3][3] = 1.0f;
    float cx = (float)cos(x), cy = (float)cos(y), cz = (float)cos(z);
    float sx = (float)sin(x), sy = (float)sin(y), sz = (float)sin(z);
    r.m[0][0] = cz * cy;
    r.m[0][1] = -(sz * cy);
    r.m[0][2] = sy;
    r.m[1][0] = sy * sx * cz + sz * cx;
    r.m[1][1] = cz * cx - sx * (sz * sy);
    r.m[1][2] = -(sx * cy);
    r.m[2][0] = sz * sx - sy * cz * cx;
    r.m[2][1] = sx * cz + cx * (sz * sy);
    r.m[2][2] = cy * cx;
}
inline c_Matrix GAM_MatMul(const c_Matrix &a, const c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += a.m[i][k] * b.m[k][j];
    return r;
}
inline c_Vector3 GAM_MatPoint(const c_Matrix *m, const c_Vector3 &v)
{
    if (!m)
        return v;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    c_Vector3 r;
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
c_Matrix *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, c_Matrix *m); // 0x10028c80
c_Matrix *GAM_RotVec(c_Vector3 *v, c_Matrix *m);    // 0x101aea40

// Camera of the renderer (SIZE 0x40).
struct s_REN_view {
    c_Vector3 m_0;
    float m_c;                      // field of view
    int _10[2];
    float m_18;                     // aspect
    float m_1c;                     // zoom
    float m_20;                     // zoom squared
    c_Vector3 m_24;                 // direction
    c_Vector3 m_30;                 // up
    int _3c;
};
class c_REN_drv {
public:
    virtual void _v0() = 0; virtual void _v4() = 0; virtual void _v8() = 0; virtual void _vc() = 0; virtual void _v10() = 0;
    virtual void _v14() = 0; virtual void _v18() = 0; virtual void _v1c() = 0; virtual void _v20() = 0; virtual void _v24() = 0;
    virtual void _v28() = 0; virtual void _v2c() = 0; virtual void _v30() = 0; virtual void _v34() = 0; virtual void _v38() = 0;
    virtual unsigned int V3c() = 0;
    virtual void _v40() = 0; virtual void _v44() = 0; virtual void _v48() = 0; virtual void _v4c() = 0; virtual void _v50() = 0;
    virtual void _v54() = 0; virtual void _v58() = 0; virtual void _v5c() = 0; virtual void _v60() = 0; virtual void _v64() = 0;
    virtual void _v68() = 0;
    virtual void SetView(s_REN_view *v) = 0;
    virtual s_REN_view *GetView() = 0;
    virtual void _v74() = 0; virtual void _v78() = 0; virtual void _v7c() = 0;
    virtual int V80() = 0;
    virtual void V84(float *a, float *b, float *c, float *d) = 0;
    virtual void _v88() = 0; virtual void _v8c() = 0; virtual void _v90() = 0; virtual void _v94() = 0; virtual void _v98() = 0;
    virtual void _v9c() = 0; virtual void _va0() = 0; virtual void _va4() = 0; virtual void _va8() = 0; virtual void _vac() = 0;
    virtual void _vb0() = 0; virtual void _vb4() = 0; virtual void _vb8() = 0; virtual void _vbc() = 0; virtual void _vc0() = 0;
    virtual void _vc4() = 0; virtual void _vc8() = 0; virtual void _vcc() = 0; virtual void _vd0() = 0; virtual void _vd4() = 0;
    virtual void _vd8() = 0; virtual void _vdc() = 0; virtual void _ve0() = 0; virtual void _ve4() = 0; virtual void _ve8() = 0;
    virtual void _vec() = 0; virtual void _vf0() = 0; virtual void _vf4() = 0; virtual void _vf8() = 0; virtual void _vfc() = 0;
    virtual void _v100() = 0; virtual void _v104() = 0; virtual void _v108() = 0; virtual void _v10c() = 0; virtual void _v110() = 0;
    virtual void _v114() = 0; virtual void _v118() = 0; virtual void _v11c() = 0; virtual void _v120() = 0; virtual void _v124() = 0;
    virtual void _v128() = 0; virtual void _v12c() = 0; virtual void _v130() = 0; virtual void _v134() = 0; virtual void _v138() = 0;
    virtual void _v13c() = 0;
    virtual void V140(int v) = 0;
    virtual void _v144() = 0; virtual void _v148() = 0;
    virtual int V14c() = 0;
};
extern c_REN_drv *g_1077748c;

struct s_GAM_frame { //@
    int _0[0x2];
    int m_8;
};
struct s_GAM_animA {
    s_GAM_frame *m_0;
};
struct s_GAM_iskeAnim {             // SIZE 0xc
    s_GAM_animA *m_0;
    float m_4;                      // time
    float m_8;                      // weight
};
struct s_GAM_iskeV { //@
    int _0[0x2];
    int m_8;                        // number of animations
    s_GAM_iskeAnim *m_c;
    c_Vector3 m_10;                 // position
    float m_1c;                     // rotation
    float m_20;
    float m_24;
    int _28;
    int m_2c;
    int _30[0x1b];
    int m_9c;
    int _a0;
    int m_a4;
    int _a8[0x3];
    int m_b4;
    int _b8;
    s_NOD *m_bc;
    int _c0[0x27];
    int m_15c;
    int _160[0x2d];
    int m_214;
    int _218[0x2];
    int m_220;
};
extern s_GAM_iskeV *g_1080365c;
#define ISKE ((c_ISKE *)g_1080365c)

struct s_GAM_playA {                // SIZE 0x2c
    s_GAM_animA *m_0;
    float m_4;
    float m_8;
    int _c[2];
    float m_14;
    int _18[2];
    int m_20;
    int m_24;
    int _28;
};
struct s_GAM_playB {                // SIZE 0x14
    s_GAM_animA *m_0;
    float m_4;
    float m_8;
    float m_c;
    float m_10;
};
extern s_NOD *g_10803658;
extern float g_10803668;
extern int g_1080366c;
extern float g_10803674;
extern float g_1080367c;
extern int g_10803680;
extern s_NOD *g_10803684;
extern unsigned int g_108036cc;
extern s_GAM_playA g_108036d0[];
extern unsigned int g_10803994;
extern s_GAM_playB g_10803998[];
extern s_GAM_animA *g_10803af0;

struct s_NOD { //@
    int _0;
    c_POS *m_4;
    char m_8[4];
    int _c[0x17];
    unsigned int m_68;
    s_NOD **m_6c;
};
class c_GAM_manm {
public:
    int Find(const char *name);                     // 0x100338e0
    int Eval(int idx, float t, c_Matrix *m, int n); // 0x10033970
    int m_0;
};
void GAM_SetBesFromAnm(s_NOD *n, c_GAM_manm *m, float t); // 0x101b6790
inline void GAM_SetBesFromAnmI(s_NOD *n, c_GAM_manm *m, float t)
{
    int idx = m->Find(n->m_8);
    if (idx != -1) {
        c_Matrix mat;
        if (m->Eval(idx, t, &mat, 7))
            BES_POS_FillMoveFromMatrix(n->m_4, &mat);
        else
            COM_message("GAM_SetBesFromAnm() failed, : %s [%d]", n->m_8, idx);
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_SetBesFromAnm(n->m_6c[i], m, t);
}
extern s_NOD *g_10803af4;
extern void *g_10803af8;
extern c_GAM_manm *g_10803afc;

class c_GAM_flash {
public:
    void Draw(int k);                               // 0x101ce440
    int m_0;
};
struct s_GAM_weapDef { //@
    int _0[0x1d];
    int m_74;
    int _78[0x2e];
    float m_130;
};
class c_GAM_weapon { //@
public:
    void SCR_Set(int a, float b, float c, float dt); // 0x101c7040
    int SCR_GetAnimTime(int a, float *t, int len);  // 0x101c7400
    void Func_101ca7f0();                           // 0x101ca7f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101c6bf0();                           // 0x101c6bf0
    float GetK() { return m_0->m_130 > 0.01f ? m_fc / m_0->m_130 : 1.0f; }
    s_GAM_weapDef *m_0;
    int _4[0x2];
    s_NOD *m_c;
    int _10[0x15];
    c_GAM_flash m_64;
    int _68[0xe];
    float m_a0;
    float m_a4;
    int _a8[0x15];
    float m_fc;
};
struct s_GAM_aiS { //@
    int _0[0x301];
    unsigned int m_c04;
};
class c_GAM_wnode {
public:
    c_Matrix *GetWorld(c_Matrix *m);                // 0x10032ee0
    int m_0;
};
struct s_GAM_vehEnt { int _00; c_GAM_wnode *m_4; };
struct s_GAM_veh { s_GAM_vehEnt *m_0; };
struct s_GAM_seat { //@
    int _0[0x1a];
    int m_68;
};
struct s_GAM_2d0 { int _00[2]; float m_8; };
class c_GAM_player { //@
public:
    float GetViewRy();                              // 0x10172a60
    float GetZoom();                                // 0x1018dec0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    __forceinline c_GAM_weapon *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    __forceinline s_GAM_weapDef *GetWeaponDef()
    {
        if (!m_448 && m_4 == 3)
            EnsureWeapon();
        return m_448 ? m_448->m_0 : 0;
    }
    float KickX()
    {
        if (m_320 == 0.0f)
            return 0.0f;
        if (m_c8 & 0x20000)
            return 0.0f;
        if (!m_448)
            return 0.0f;
        return m_448->GetK() * m_448->m_a0;
    }
    float KickZ()
    {
        if (m_320 == 0.0f)
            return 0.0f;
        if (m_c8 & 0x20000)
            return 0.0f;
        if (!m_448)
            return 0.0f;
        return m_448->GetK() * m_448->m_a4;
    }
    int _0;
    int m_4;
    int _8[0x3];
    int m_14;
    s_GAM_veh *m_18;
    s_GAM_seat *m_1c;
    int _20[0x3];
    float m_2c;
    float m_30;
    int _34[0xb];
    int m_60;
    int _64[0x4];
    float m_74;
    float m_78;
    int _7c[0x13];
    unsigned int m_c8;
    int _cc[0xa];
    float m_f4;
    int _f8;
    float m_fc;
    int _100[0x74];
    s_GAM_2d0 *m_2d0;
    int _2d4[0xd];
    void *m_308;
    int _30c[0x5];
    float m_320;
    int _324;
    float m_328;
    int _32c[0x47];
    c_GAM_weapon *m_448;
    int _44c[0x8b];
    s_GAM_aiS *m_678;
    int _67c[0x124];
    int m_b0c;
    int _b10[0x54];
    c_SPO_Walker *m_c60;
};
extern c_GAM_player *g_1080d458;

class c_GAM_cursor {
public:
    unsigned int Get04();                           // 0x10102d30
    int m_0;
};
extern c_GAM_cursor g_10778120;
class c_GAM_fpv_compas {
public:
    void Set(s_NOD *root);                          // 0x1011bac0
    int m_0;
};
extern c_GAM_fpv_compas g_10770ec8;
class c_GAM_fpv_map {
public:
    void Init(s_NOD *nod);                          // 0x1011b490
    int m_0;
};
extern c_GAM_fpv_map g_1071d7e8;
class c_GAM_mapDraw {
public:
    void DrawIcons(void *p, void *f);               // 0x101276c0
    int m_0;
};
extern c_GAM_mapDraw g_10776d20;
struct s_GAM_wpnMgr { //@
    int _0[0x55];
    void *m_154;
};
extern s_GAM_wpnMgr *g_10830114;
extern int g_107776d0;
extern int g_1077812c;
extern int g_10779294;
extern float g_10777488, g_10777484;
extern float g_10777714;                            // time step

inline void GAM_FpvRotate(const c_Matrix &m)
{
    s_GAM_iskeV *v = g_1080365c;
    v->m_24 = (float)asin(-m.m[0][1]);
    v->m_20 = (float)atan2(m.m[0][2], m.m[0][0]);
    v->m_1c = (float)atan2(m.m[2][1], m.m[1][1]);
}

// STUB: GAME 0x101aeba0 matrix and vector temporaries, frame layout; emutest OK 242/364 branches, the rest are repeated weapon tests
void GAM_101aeba0(int menu, int shadow)
{
    if (!g_1080d458 || g_107776d0)
        return;
    if (g_10778120.Get04() != 3 || !g_1077812c)
        return;
    c_GAM_player *p = g_1080d458;
    if ((p->m_c8 & 0x20000) || !(p->m_2d0->m_8 > 0.0f) || g_10779294 || p->m_b0c)
        return;
    if (!menu) {
        switch (p->m_14) {
        case 0:
            if (!p->GetWeapon() && !(g_10803668 > 0.5f) && g_1080366c != 2)
                return;
            break;
        case 1:
        case 2:
            if (!p->m_1c->m_68)
                return;
            if (!p->GetWeapon() && !(g_10803668 > 0.5f) && g_1080366c != 2)
                return;
            break;
        default:
            return;
        }
    }

    COM_PROF2_Begin(11);
    s_REN_view cam = *g_1077748c->GetView();
    s_REN_view old = cam;
    if (!menu) {
        cam.m_18 = g_10777488 / g_10777484;
        cam.m_1c = g_1080d458->GetZoom();
        cam.m_c = cam.m_1c * 1.13446403f;
        cam.m_20 = cam.m_1c * cam.m_1c;
        float w = (float)g_1077748c->V80();
        float ratio = (float)GetSystemMetrics(SM_CXSCREEN) / w;
        if ((float)g_1077748c->V3c() > ratio) {
            float a, b, c, d;
            g_1077748c->V84(&a, &b, &c, &d);
            float h = (float)GetSystemMetrics(SM_CYSCREEN) * c;
            cam.m_18 = h / ((float)GetSystemMetrics(SM_CXSCREEN) * d) * w * 1.33333302f;
        }
        g_1077748c->SetView(&cam);
    }

    // place the hands in front of the camera
    c_Vector3 off;
    off.x = -0.01f;
    off.y = 0.0f;
    off.z = -0.11f;
    if (!menu && g_1080367c > 0.0f) {
        float s = g_1080367c * g_1080367c;
        off.z = -0.11f - s;
        off.y = -s;
    }
    {
        c_Vector3 *up = &g_1077748c->GetView()->m_30;
        c_Vector3 *dir = &g_1077748c->GetView()->m_24;
        c_Vector3 right = dir->Cross(*up);
        c_Matrix m;
        GAM_MatFromAxes(&right, dir, up, &m);
        g_1080365c->m_10 = V_Add(cam.m_0, GAM_MatPoint(&m, off));
    }

    p = g_1080d458;
    switch (p->m_14) {
    case 1: {
        c_Matrix t, r;
        t = *p->m_18->m_0->m_4->GetWorld(&t);
        GAM_Euler(r, g_1080d458->m_2c, 0.0f, g_1080d458->m_30);
        GAM_FpvRotate(GAM_MatMul(r, t));
        break;
    }
    case 2: {
        c_Matrix t, r;
        t = *p->m_18->m_0->m_4->GetWorld(&t);
        GAM_Euler(r, g_1080d458->m_2c, 0.0f, g_1080d458->m_30);
        GAM_FpvRotate(GAM_MatMul(r, t));
        break;
    }
    default:
        if (p->m_60) {
            g_1080365c->m_1c = p->KickX() + p->m_78;
            g_1080365c->m_20 = 0.0f;
            g_1080365c->m_24 = g_1080d458->KickZ() + g_1080d458->m_74;
        } else {
            float x = p->m_f4;
            if (p->m_308 && p->m_328 > 1.0f) {
                c_Vector3 v;
                COM_SNEAK_GetLookVector(p->m_308, &v);
                float b = -(float)atan2(v.z, sqrt(v.y * v.y + v.x * v.x));
                p = g_1080d458;
                if (g_10803680 & 1)
                    b += p->m_f4;
                float k = p->m_328 - 1.0f;
                x = (1.0f - k) * x + b * k;
            }
            float z = p->m_fc;
            z = p->KickZ() + z;
            x = x + p->KickX();
            c_Matrix m;
            GAM_Euler(m, x, 0.0f, z);
            if ((float)fabs(p->GetViewRy()) > 0.001f) {
                c_Vector3 *dir = &g_1077748c->GetView()->m_24;
                c_Vector3 v = V_Mul(*dir, g_1080d458->GetViewRy());
                c_Matrix r;
                GAM_RotVec(&v, &r);
                m = GAM_MatMul(m, r);
            }
            GAM_FpvRotate(m);
        }
        break;
    }

    // animations
    unsigned int i;
    if (!menu) {
        g_1080365c->m_8 = g_108036cc;
        for (i = 0; i < g_108036cc; i++) {
            g_1080365c->m_c[i].m_0 = g_108036d0[i].m_0;
            g_1080365c->m_c[i].m_4 = g_108036d0[i].m_4;
            if (g_1080d458->GetWeapon() && g_108036d0[i].m_24) {
                int len = g_108036d0[i].m_0->m_0->m_8;
                if (!g_1080d458->GetWeapon()->SCR_GetAnimTime(g_108036d0[i].m_20, &g_1080365c->m_c[i].m_4, len)) {
                    COM_message("SCR_GetAnimTime() failed");
                    g_1080365c->m_c[i].m_4 = 0.0f;
                }
            }
            g_1080365c->m_c[i].m_8 = g_108036d0[i].m_14;
        }
        for (i = 0; i < g_10803994; i++) {
            g_1080365c->m_c[g_1080365c->m_8].m_0 = g_10803998[i].m_0;
            g_1080365c->m_c[g_1080365c->m_8].m_4 = g_10803998[i].m_4;
            g_1080365c->m_c[g_1080365c->m_8].m_8 = g_10803998[i].m_c / g_10803998[i].m_10 * g_10803998[i].m_8;
            g_1080365c->m_8++;
        }
    } else {
        g_1080365c->m_8 = 1;
        g_1080365c->m_c[0].m_0 = g_10803af0;
        g_1080365c->m_c[0].m_4 = 0.0f;
        g_1080365c->m_c[0].m_8 = 1.0f;
    }
    g_1080365c->m_9c = 0;
    g_1080365c->m_2c = 0;
    g_1080365c->m_b4 = 0;
    g_1080365c->m_a4 = 0;
    g_1080365c->m_15c = 0;
    g_1080365c->m_214 = 0;
    g_1080365c->m_220 = 0;

    if (menu) {
        ISKE_Skelet_Set(ISKE, 0.0f);
        ISKE_SetTransformAttObjs(ISKE, 0);
    } else {
        ISKE_Skelet_Set(ISKE, g_10777714);
        s_RenderBuffer_nod_iske rb;
        rb.m_nod = g_10803658;
        rb.m_iske = ISKE;
        if (g_1080d458->GetWeapon()) {
            if (!shadow && g_108036cc > 0) {
                s_GAM_playA *a = &g_108036d0[g_108036cc - 1];
                g_1080d458->GetWeapon()->SCR_Set(a->m_20, a->m_4, a->m_8, g_10777714);
            }
            if (g_1080d458->GetWeaponDef()->m_74 == 6)
                g_10770ec8.Set(g_1080d458->GetWeapon()->m_c);
        }

        // things in the hands
        if (g_10803668 > 0.5f || g_1080366c == 2) {
            if (g_1080d458->GetWeapon()) {
                g_1080d458->GetWeapon()->Func_101ca7f0();
                g_1080d458->GetWeapon()->Func_101c6c60();
            }
            if (g_1080366c == 2) {
                if (g_10803af4 && g_10803af8) {
                    ISKE_AddAttObjExt(ISKE, g_10803af4, g_10803af8, 0);
                    if (g_10803afc)
                        GAM_SetBesFromAnmI(g_10803af4, g_10803afc, g_10803674);
                }
            } else {
                ISKE_AddAttObjExt(ISKE, g_10803684, g_10830114->m_154, 0);
            }
        } else {
            if (g_1080d458->GetWeapon())
                g_1080d458->GetWeapon()->m_64.Draw(0);
        }

        if (shadow) {
            int prev = g_1077748c->V14c();
            g_1077748c->V140(0);
            REN_Render_Nod_Iske(&rb, 2);
            g_1077748c->V140(prev);
        } else {
            SPO_UpdateNodSPOWalker(rb.m_nod, g_1080d458->m_c60);
            COM_EXCP_SetProc(0, 0x156d2b1a);
            ISKE_SetWalkerAttObjs(rb.m_iske, g_1080d458->m_c60);
            REN_Render_Nod_Iske(&rb, 1);
            if (g_1080d458->GetWeapon()) {
                if (g_1080d458->GetWeaponDef()->m_74 == 6)
                    g_10776d20.DrawIcons(&g_10770ec8, &g_1071d7e8);
            }
        }

        if (g_10803668 > 0.5f || g_1080366c == 2) {
            if (g_1080366c == 2) {
                if (g_10803af4 && g_10803af8)
                    ISKE_RemAttObjExt(ISKE, g_10803af4, g_10803af8);
            } else {
                ISKE_RemAttObjExt(ISKE, g_10803684, g_10830114->m_154);
            }
            if (g_1080d458->GetWeapon())
                g_1080d458->GetWeapon()->Func_101c6bf0();
        } else {
            if (g_1080d458->GetWeaponDef()) {
                c_GAM_weapon *w = g_1080d458->GetWeapon();
                s_GAM_weapDef *d = w ? w->m_0 : 0;
                if (d->m_74 == 6)
                    g_1071d7e8.Init(g_1080365c->m_bc);
            }
        }
        g_1077748c->SetView(&old);
    }
    COM_PROF2_End(11);
}
