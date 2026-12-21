// Weapons and effects, part 9: missiles, line checks, sway, breath, area sounds, release.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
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
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline float V_Len(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
inline float V_Dist(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float GAM_F(const float &f) { return f; }
inline float GAM_RndR(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_ske_stream;
class c_PHS_do;
struct s_NOD;
struct s_COL_obj;
struct s_sphere { c_Vector3 m_c; float m_r; };
struct s_PHS_colliding_info {
    int m_0;
    int m_4;
    c_PHS_do *m_8;
    void *m_c;
    c_Vector3 *m_10;
    float m_14;
    float m_18;
    int _1c[4];
    int m_2c;
};
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c);
__declspec(dllimport) void COL_OBJ_Release(s_COL_obj *o);
__declspec(dllimport) int COL_OBJ_CollideLine(s_COL_obj *o, c_Vector3 *a, c_Vector3 *b, float len);
__declspec(dllimport) int COM_SNEAK_CollideLine(void *o, c_Vector3 *a, c_Vector3 *b, float len);
__declspec(dllimport) int PHS_Object_GetCollision(s_PHS_colliding_info *i);
__declspec(dllimport) void PHS_Object_GetBSphere(c_PHS_do *o, s_sphere *s);
__declspec(dllimport) void EQP_Release(void *e);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_cam9 { c_Vector3 m_0; int _0c[6]; c_Vector3 m_24; };
class c_GAM_drv9 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam9 *GetCam(); // +0x70
};
extern c_GAM_drv9 *g_1077748c;

class c_GAM_plyC {
public:
    int Get_328State();                             // 0x1018c890
    int Is_2d0_Inside();                            // 0x1018cca0
    void Dec334();                                  // 0x1016fc10
    int _00[0x32];
    unsigned int m_c8;
    int _cc[10];
    int m_f4;
    int _f8[5];
    void *m_10c;
    int _110[0x7e];
    void *m_308;
    int _30c[5];
    float m_320;
    int _324[0x5d];
    s_COL_obj *m_498;
};
extern c_GAM_plyC *g_1080d458;
extern unsigned int g_1080c770;
extern c_GAM_plyC *g_1080c774[];

struct s_GAM_misDef { int _00[0x16]; s_NOD *m_58; };
extern s_GAM_misDef *g_1082cec4[0x20];
struct s_GAM_misNew {
    unsigned int m_0;
    int m_4;
    int m_8;
    int m_c;
    c_Vector3 m_10;
    c_Vector3 m_1c;
    float m_28;
    int m_2c;
    int m_30;
};
void GAM_NewMissile(s_GAM_misNew *n);               // 0x101cc000

// FUNCTION: GAME 0x101b9ac0
void SC_CreateMissile(unsigned int id, c_GAM_plyC *p, c_Vector3 *pos, c_Vector3 *dst)
{
    if (id < 0x20 && g_1082cec4[id]) {
        s_GAM_misNew n;
        n.m_0 = id;
        n.m_4 = 0;
        n.m_8 = 0;
        n.m_c = p ? p->m_f4 : 0;
        n.m_10 = *pos;
        n.m_1c = V_Sub(*dst, *pos);
        float l = V_Len(n.m_1c);
        if (l > 0.0f) {
            l = 1.0f / l;
            n.m_1c.x *= l;
            n.m_1c.y *= l;
            n.m_1c.z *= l;
        }
        n.m_28 = 0.0f;
        n.m_2c = 0;
        n.m_30 = 1;
        GAM_NewMissile(&n);
        return;
    }
    COM_message("SC_CreateMissile() - wrong missile id : %d", id);
}

// FUNCTION: GAME 0x101bd340
void GAM_LinePlayers(c_Vector3 *from, c_Vector3 *dir, void **out, unsigned int *num)
{
    unsigned int n = 0;
    float len = V_Len(*dir);
    c_Vector3 d = V_Mul(*dir, 1.0f / len);
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_plyC *p = g_1080c774[i];
        if (~p->m_c8 & 0x2000) {
            if (p->m_308) {
                if (!COM_SNEAK_CollideLine(p->m_308, from, &d, len))
                    continue;
            } else {
                if (!p->m_498 || !COL_OBJ_CollideLine(p->m_498, from, &d, len))
                    continue;
            }
            out[n] = p->m_10c;
            n++;
            if (n == *num)
                return;
        }
    }
    *num = n;
}

struct s_SC_tbl12 { int m_0; char *m_4; char *m_8; };
extern unsigned int g_108125e0;
extern unsigned int g_108125e4;
extern s_SC_tbl12 *g_108125e8;

// FUNCTION: GAME 0x101bd900
void SC_AddNames(int id, char *a, char *b)
{
    if (g_108125e4 == g_108125e0) {
        g_108125e0 += 0x40;
        s_SC_tbl12 *t = (s_SC_tbl12 *)HeapAlloc(g_1077774c, 0, g_108125e0 * sizeof(s_SC_tbl12));
        if (g_108125e8)
            memcpy(t, g_108125e8, g_108125e4 * sizeof(s_SC_tbl12));
        g_108125e8 = t;
    }
    g_108125e8[g_108125e4].m_0 = id;
    g_108125e8[g_108125e4].m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(a) + 1);
    strcpy(g_108125e8[g_108125e4].m_4, a);
    if (b) {
        g_108125e8[g_108125e4].m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(b) + 1);
        strcpy(g_108125e8[g_108125e4].m_8, b);
    } else
        g_108125e8[g_108125e4].m_8 = 0;
    g_108125e4++;
}

struct s_GAM_mat4 { float m[4][4]; };
struct s_GAM_ndPos { int _00[5]; float m_14; };
class c_GAM_wnodeC {
public:
    void GetWorld(s_GAM_mat4 *m);                   // 0x10032ee0
    int _00[3];
    s_GAM_mat4 m_c;
    int _4c[4];
    s_GAM_ndPos *m_5c;
};
struct s_GAM_objC {
    int m_0;
    c_GAM_wnodeC *m_4;
    int _08[0x14];
    unsigned char m_58;
    char _59[0xf];
    unsigned int m_68;
    s_GAM_objC **m_6c;
    int _70[3];
    int m_7c;
    int m_80;
    int _84[2];
    c_PHS_do *m_8c;
};

// STUB: GAME 0x101bef90 load order in the length
void GAM_LookHit(s_GAM_objC *o, float r, float *best)
{
    if (o->m_8c) {
        s_PHS_colliding_info inf;
        s_GAM_cam9 *cam = g_1077748c->GetCam();
        c_Vector3 dir;
        s_sphere sp;
        inf.m_8 = o->m_8c;
        inf.m_c = cam;
        dir = cam->m_24;
        float l = (float)sqrt(dir.x * dir.x + (dir.y * dir.y + dir.z * dir.z));
        if (l > 0.0f) {
            l = 1.0f / l;
            dir.x *= l;
            dir.y *= l;
            dir.z *= l;
        }
        dir.x *= r;
        dir.y *= r;
        dir.z *= r;
        inf.m_10 = &dir;
        inf.m_0 = 1;
        inf.m_4 = 0;
        inf.m_14 = 0.0f;
        PHS_Object_GetBSphere(o->m_8c, &sp);
        c_Vector3 *c = (c_Vector3 *)inf.m_c;
        float x = c->x - sp.m_c.x;
        float y = c->y - sp.m_c.y;
        float z = c->z - sp.m_c.z;
        if (x * x + y * y + z * z < r * r) {
            inf.m_2c = -1;
            if (PHS_Object_GetCollision(&inf) && *best > inf.m_18)
                *best = inf.m_18;
        }
    }
    for (unsigned int i = 0; i < o->m_68; i++)
        if (!(o->m_6c[i]->m_58 & 8))
            GAM_LookHit(o->m_6c[i], r, best);
}

struct s_SC_stat9 { float m_0; int m_4[20]; };
extern s_SC_stat9 g_106b45b0;

// FUNCTION: GAME 0x101bf970
void GAM_AddStats(s_SC_stat9 *s)
{
    g_106b45b0.m_0 += s->m_0;
    g_106b45b0.m_4[0] += s->m_4[0];
    g_106b45b0.m_4[1] += s->m_4[1];
    g_106b45b0.m_4[2] += s->m_4[2];
    g_106b45b0.m_4[3] += s->m_4[3];
    g_106b45b0.m_4[4] += s->m_4[4];
    g_106b45b0.m_4[5] += s->m_4[5];
    g_106b45b0.m_4[6] += s->m_4[6];
    g_106b45b0.m_4[7] += s->m_4[7];
    g_106b45b0.m_4[8] += s->m_4[8];
    g_106b45b0.m_4[9] += s->m_4[9];
    g_106b45b0.m_4[10] += s->m_4[10];
    g_106b45b0.m_4[11] += s->m_4[11];
    g_106b45b0.m_4[12] += s->m_4[12];
    g_106b45b0.m_4[13] += s->m_4[13];
    g_106b45b0.m_4[14] += s->m_4[14];
    g_106b45b0.m_4[15] += s->m_4[15];
    g_106b45b0.m_4[16] += s->m_4[16];
    g_106b45b0.m_4[17] += s->m_4[17];
    g_106b45b0.m_4[18] += s->m_4[18];
    g_106b45b0.m_4[19] += s->m_4[19];
}

inline c_Vector3 GAM_MatPosC(s_GAM_mat4 *m)
{
    if (!m) {
        c_Vector3 z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        return z;
    }
    float w = 1.0f / m->m[3][3];
    c_Vector3 v;
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_SC_sph { c_Vector3 m_0; float m_c; };

// STUB: GAME 0x101c0070 two registers swapped in the position copy
void GAM_CollectObjs(s_GAM_objC *o, int id, s_SC_sph *out, unsigned int *n, unsigned int max, s_GAM_objC **list)
{
    if (o->m_7c == 0x104 && (o->m_80 == id || !id) && *n < max) {
        c_GAM_wnodeC *nd = o->m_4;
        s_GAM_mat4 m;
        nd->GetWorld(&m);
        out[*n].m_0 = GAM_MatPosC(&nd->m_c);
        out[*n].m_c = GAM_F(o->m_4->m_5c->m_14);
        if (list)
            list[*n] = o;
        (*n)++;
    }
    for (unsigned int i = 0; i < o->m_68; i++)
        if (o->m_6c[i]->m_58 & 8)
            GAM_CollectObjs(o->m_6c[i], id, out, n, max, list);
}

struct s_GAM_netcfg9 { int _00[3]; int m_c; int _10[10]; };
void GAM_GetCfg(s_GAM_netcfg9 *c);                  // 0x1010b640
struct s_GAM_diffRnd { int m_0; float m_4; float m_8; };

// FUNCTION: GAME 0x101c1e00
void GAM_DiffRange(s_GAM_diffRnd *r)
{
    s_GAM_netcfg9 c;
    GAM_GetCfg(&c);
    switch (c.m_c) {
    case 0:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() * 2.0f + 20.0f;
        r->m_8 = 9.0f;
        break;
    case 1:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() * 2.0f + 15.0f;
        r->m_8 = 7.0f;
        break;
    case 2:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() + 12.0f;
        r->m_8 = 5.0f;
        break;
    case 3:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() + 11.0f;
        r->m_8 = 4.0f;
        break;
    case 4:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() + 10.0f;
        r->m_8 = 3.0f;
        break;
    case 5:
        r->m_0 = 2;
        r->m_4 = GAM_Rnd1() + 8.0f;
        r->m_8 = 2.0f;
        break;
    }
}

class c_GAM_curve9 {
public:
    int Trace(c_Vector3 *a, c_Vector3 *b, int c);   // 0x10025980
};
struct s_GAM_curveSnd9 {
    int m_0;
    c_GAM_curve9 *m_4;
    int m_8;
    float m_c;
    int m_10;
    int m_14;
    float m_18;
    c_Vector3 m_1c;
};
extern unsigned int g_10826d78;
extern s_GAM_curveSnd9 *g_108125f8[];

// FUNCTION: GAME 0x101c2520
void GAM_CurveSounds(float dt)
{
    for (unsigned int i = 0; i < g_10826d78; i++) {
        s_GAM_curveSnd9 *e = g_108125f8[i];
        e->m_18 -= dt;
        if (e->m_18 <= 0.0f && !e->m_14) {
            e->m_18 = GAM_Rnd1() * 0.1f + 1.0f;
            c_Vector3 cam = g_1077748c->GetCam()->m_0;
            c_Vector3 p;
            if (e->m_4->Trace(&cam, &p, 1)) {
                e->m_1c = p;
                if (V_Dist(cam, p) < e->m_c) {
                    e->m_14 = 1;
                    SNDS_PlaySound(COM_SndExt_GetPlayer(5), e->m_8, COM_SndCtrl_Create(e, 13, 0), 13, 0, 0x82007500, 0, 0);
                }
            }
        }
    }
}

class c_GAM_breath {
public:
    void Tick(float dt);                            // 0x101c2790
    float m_0;
    float m_4;
};

// STUB: GAME 0x101c2790 stack slot of the volume
void c_GAM_breath::Tick(float dt)
{
    if (g_1080d458 && !g_1080d458->Is_2d0_Inside())
        m_0 *= pow(0.949999988079071, dt);
    else
        m_0 *= pow(0.6000000238418579, dt);
    if (m_0 > 5.0f) {
        float f = m_0 < 40.0f ? m_0 : 40.0f;
        float vol;
        float old = m_4;
        float cur = (f * 2.0f + 70.0f) * 0.01666666753590107f * dt + m_4;
        m_4 = cur;
        if (old < 0.4f && cur >= 0.4f) {
            vol = f * 0.025f * 0.7f + 0.2f;
            SNDS_PlaySound(COM_SndExt_GetPlayer(4), 3001, COM_SndCtrl_Create(&vol, 18, 0), 18, 0, 0x2002000, 0, 0);
        }
        if (m_4 > 1.0f) {
            m_4 -= 1.0f;
            vol = f * 0.025f * 0.7f + 0.2f;
            SNDS_PlaySound(COM_SndExt_GetPlayer(4), 3000, COM_SndCtrl_Create(&vol, 18, 0), 18, 0, 0x2002000, 0, 0);
        }
    }
}

struct s_GAM_swDef { int _00[0x46]; float m_118[3]; float m_124[3]; };
struct s_GAM_swWpn { s_GAM_swDef *m_0; c_GAM_plyC *m_4; };
class c_GAM_sway {
public:
    void Tick(float dt, s_GAM_swWpn *w);            // 0x101c77c0
    float m_0, m_4, m_8, m_c, m_10, m_14, m_18;
};

// STUB: GAME 0x101c77c0 float order in the spring step
void c_GAM_sway::Tick(float dt, s_GAM_swWpn *w)
{
    int st = w->m_4->Get_328State();
    if (w->m_4->m_320 != 0.0f && w->m_0->m_124[st] != 0.0f) {
        m_18 -= dt;
        if (m_18 <= 0.0f) {
            m_18 = w->m_0->m_124[st];
            m_10 = GAM_RndR(w->m_0->m_118[st]);
            m_14 = GAM_RndR(w->m_0->m_118[st]);
        }
        float x = m_10 - m_0;
        float y = m_14 - m_4;
        float k = 1.0f / (float)sqrt(x * x + y * y);
        k *= w->m_0->m_118[st] * 3.0f / w->m_0->m_124[st];
        float ax = k * x;
        float ay = k * y;
        float p = (float)pow(0.800000011920929, dt);
        float q = 1.0f - p;
        m_8 = m_8 * p + ax * q;
        m_c = m_c * p + ay * q;
        m_0 += m_8 * dt;
        m_4 += m_c * dt;
        return;
    }
    m_0 = m_4 = 0.0f;
    m_8 = m_c = 0.0f;
    m_18 = 0.0f;
}

struct s_GAM_wpnMag { int _00[0x2e]; void *m_b8; int _bc; void *m_c0; };
struct s_GAM_wpnExt { int _00[0x31]; unsigned int m_c4; void *m_c8; };
class c_GAM_weapDef9 {
public:
    void FreeScene();                               // 0x101c5460
    void Release();                                 // 0x101c55c0
    int _00[8];
    void *m_20;
    int _24[0x3b];
    unsigned int m_110;
    s_GAM_wpnMag *m_114;
    int _118[14];
    s_NOD *m_150; void *m_154;
    s_NOD *m_158; void *m_15c;
    s_NOD *m_160; void *m_164;
    s_NOD *m_168; int _16c;
    int m_170;
    int _174;
    c_ske_stream *m_178[33];
    c_ske_stream *m_1fc[16];
    void *m_23c;
    int _240[7];
    s_GAM_wpnExt *m_25c;
};
class c_GAM_drv9b : public c_GAM_drv9 {
public:
    virtual void W29(); virtual void W30(); virtual void W31(); virtual void W32();
    virtual void W33(); virtual void W34(); virtual void W35(); virtual void W36();
    virtual void W37(); virtual void W38(); virtual void W39(); virtual void W40();
    virtual void W41(); virtual void W42(); virtual void W43(); virtual void W44();
    virtual void W45(); virtual void W46(); virtual void W47(); virtual void W48();
    virtual void W49(); virtual void W50(); virtual void W51(); virtual void W52();
    virtual void W53(); virtual void W54(); virtual void W55(); virtual void W56();
    virtual void W57(); virtual void W58(); virtual void W59(); virtual void W60();
    virtual void W61(); virtual void W62(); virtual void W63(); virtual void W64();
    virtual void W65(); virtual void W66(); virtual void W67(); virtual void W68();
    virtual void W69(); virtual void W70(); virtual void W71(); virtual void W72();
    virtual void W73(); virtual void W74(); virtual void W75(); virtual void W76();
    virtual void W77(); virtual void W78(); virtual void W79(); virtual void W80();
    virtual void W81(); virtual void W82(); virtual void W83(); virtual void W84();
    virtual void W85(); virtual void W86(); virtual void W87(); virtual void W88();
    virtual void W89(); virtual void W90(); virtual void W91(); virtual void W92();
    virtual void W93(); virtual void W94(); virtual void W95(); virtual void W96();
    virtual void W97(); virtual void W98(); virtual void W99(); virtual void W100();
    virtual void W101(); virtual void W102();
    virtual void RelTex(void *t); // +0x19c
};
#define FREENOD(p) if (p) { BES_ReleaseNOD(p); XBES_Remove_Scene(p); p = 0; }

// FUNCTION: GAME 0x101c5460
void c_GAM_weapDef9::FreeScene()
{
    int i;
    for (i = 0; i < 33; i++)
        if (m_178[i]) {
            ISKE_Release_c_AnimData(m_178[i]);
            m_178[i] = 0;
        }
    for (i = 0; i < 16; i++)
        if (m_1fc[i]) {
            ISKE_Release_c_AnimData(m_1fc[i]);
            m_1fc[i] = 0;
        }
    FREENOD(m_150);
    FREENOD(m_158);
    FREENOD(m_160);
    FREENOD(m_168);
    if (m_154) { EQP_Release(m_154); m_154 = 0; }
    if (m_15c) { EQP_Release(m_15c); m_15c = 0; }
    if (m_164) { EQP_Release(m_164); m_164 = 0; }
    if (m_23c) {
        ((c_GAM_drv9b *)g_1077748c)->RelTex(m_23c);
        m_23c = 0;
    }
}

// FUNCTION: GAME 0x101c55c0
void c_GAM_weapDef9::Release()
{
    for (unsigned int i = 0; i < m_110; i++) {
        s_GAM_wpnMag *g = &m_114[i];
        GFREE(g->m_b8);
        GFREE(g->m_c0);
    }
    GFREE(m_114);
    if (m_25c) {
        if (m_25c->m_c4 > 0)
            GFREE(m_25c->m_c8);
        GFREE(m_25c);
    }
    if (m_170) {
        SCR_DeleteScript(m_170);
        SCR_MakeException(0, 0x10001, m_170, 0);
        m_170 = 0;
    }
    FreeScene();
    GFREE(m_20);
    c_GAM_weapDef9 *p = this;
    if (p)
        HeapFree(g_1077774c, 0, p);
}

struct s_GAM_track9 {
    void Delete()
    {
        GFREE(m_4);
        s_GAM_track9 *t = this;
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
    int m_0;
    void *m_4;
};
class c_GAM_wpnInst {
public:
    void Free()
    {
        if (m_4)
            m_4->Dec334();
        if (m_34) {
            BES_ReleaseNOD(m_34);
            m_34 = 0;
        }
        m_4 = 0;
        m_0 = 0;
        c_GAM_wpnInst *w = this;
        if (w)
            HeapFree(g_1077774c, 0, w);
    }
    int m_0;
    c_GAM_plyC *m_4;
    int _08[11];
    s_NOD *m_34;
};
extern s_NOD *g_10830344[2];
extern unsigned int g_1082baa4;
extern s_GAM_track9 *g_1082f9dc[];
extern int g_1083001c;
extern int g_1082f954;
extern s_COL_obj *g_10830020;
extern c_GAM_wpnInst *g_1082e294[0x80];
extern c_GAM_weapDef9 *g_10830024[0xa0];

// STUB: GAME 0x101c5060 register pushes and pointer reloads
void GAM_WeaponsDone()
{
    unsigned int i;
    for (i = 0; i < 2; i++)
        if (g_10830344[i]) {
            BES_ReleaseNOD(g_10830344[i]);
            g_10830344[i] = 0;
        }
    for (unsigned int j = 0; j < g_1082baa4; j++) {
        s_GAM_track9 *t = g_1082f9dc[j];
        if (t) {
            t->Delete();
            g_1082f9dc[j] = 0;
        }
    }
    g_1082baa4 = 0;
    g_1083001c = 0;
    g_1082f954 = 0;
    if (g_10830020) {
        COL_OBJ_Release(g_10830020);
        g_10830020 = 0;
    }
    for (unsigned int k = 0; k < 0x80; k++) {
        c_GAM_wpnInst *w = g_1082e294[k];
        if (w) {
            w->Free();
            g_1082e294[k] = 0;
        }
    }
    for (unsigned int l = 0; l < 0xa0; l++)
        if (g_10830024[l]) {
            g_10830024[l]->Release();
            g_10830024[l] = 0;
        }
    for (unsigned int m = 0; m < 0x20; m++) {
        if (g_1082cec4[m]) {
            if (g_1082cec4[m]->m_58) {
                BES_ReleaseNOD(g_1082cec4[m]->m_58);
                XBES_Remove_Scene(g_1082cec4[m]->m_58);
            }
            GFREE(g_1082cec4[m]);
        }
    }
}
