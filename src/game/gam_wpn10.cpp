// Weapons and effects, part 10: hit effects, tracks, traps, teleport, recoil view.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_PHS_do;
class c_COM_ColMat;
struct s_EFF;
struct s_NOD;
struct s_COL_obj;
struct s_sphere;
struct s_COM_ColMat_MissileGroup { int m_0; unsigned long m_4; unsigned long m_8; unsigned long m_c; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) c_COM_ColMat *COM_COLMAT_GetFromName(unsigned long name, int a);
__declspec(dllimport) s_COM_ColMat_MissileGroup *COM_ColMat_Get_MissileGroup(unsigned long g, c_COM_ColMat *m);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *pos, float a, float b);
__declspec(dllimport) s_EFF *PTC_Create_RotatedZ(unsigned long id, c_Vector3 *pos, float ang, float a, float b);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_FindParentScript(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *a, c_Vector3 *d, int f, c_PHS_do *o, int g);
__declspec(dllimport) void CALC_NearestPointLine(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_camA { c_Vector3 m_0; int _0c[4]; float m_1c; };
struct s_GAM_pieceM {
    int _00[3];
    int m_c;
    int _10[6];
    int m_28[3];
    int m_34[4];
};
class c_GAM_drvA {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual s_GAM_camA *GetCam(); // +0x70
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual int NewPiece(s_GAM_pieceM *m); // +0x2bc
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void SetPiece(int h, void *a, int b, void *c); // +0x2d0
    virtual void V181();
    virtual void V182();
    virtual void DelPiece(int h); // +0x2dc
};
extern c_GAM_drvA *g_1077748c;

class c_GAM_plyA {
public:
    c_Vector3 GetHeadPos(int a);                    // 0x1018bba0
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930
    s_sphere *GetSphere(int a);                     // 0x10187a30
    int Teleport(c_Vector3 *pos);                   // 0x101b5540
    void ShowRecoil(int on);                        // 0x101b63c0
    void RecoilTick(float dt);                      // 0x101b6500
    void GetPiece(s_GAM_pieceM *m, int i);          // 0x101b5e90
    int _00[2];
    int m_8, m_c, m_10;
    int _14[0x2d];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[6];
    float m_f4;
    int _f8;
    float m_fc;
    int _100[3];
    int *m_10c;
    int _110[0x7f];
    int m_30c, m_310, m_314, m_318;
    unsigned char m_31c;
    char _31d[3];
    int m_320, m_324;
    float m_328;
    int _32c[0x5b];
    s_COL_obj *m_498;
    int _49c[0x142];
    int m_9a4[3];
    float m_9b0;
    float m_9b4;
};
extern c_GAM_plyA *g_1080d458;
extern int g_10777fc0;
extern unsigned long g_1021af04;

inline float GAM_CamDist(c_Vector3 p)
{
    return V_DistR(g_1077748c->GetCam()->m_0, p) * g_1077748c->GetCam()->m_1c;
}

// FUNCTION: GAME 0x101cb380
void GAM_BodyHitFx(c_Vector3 *pos, unsigned long grp, c_GAM_plyA *p)
{
    if (g_10777fc0)
        return;
    c_COM_ColMat *m = COM_COLMAT_GetFromName(g_1021af04, 1);
    if (!m)
        return;
    s_COM_ColMat_MissileGroup *g = COM_ColMat_Get_MissileGroup(grp, m);
    if (!g)
        return;
    if (p != g_1080d458 && g->m_4) {
        if (GAM_CamDist(*pos) < 10.0f)
            PTC_Create_Static(g->m_4, pos, 1.0f, 1.0f);
        else
            PTC_Create_Static(15, pos, 1.0f, 1.0f);
    }
    if (g->m_8)
        SNDS_PlaySound(0, g->m_8, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80000b00, 0, 0);
}

struct s_GAM_dmgObj {
    s_GAM_dmgObj *m_0;
    int m_4;
    char m_8[0x50];
    unsigned int m_58;
    int _5c[7];
    int m_78;
};
struct s_GAM_dmg {
    int m_0;
    s_GAM_dmgObj *m_4;
    int m_8;
    int *m_c;
    float m_10;
    float m_14;
    float m_18;
};
struct s_GAM_dmgInfo {
    int m_0;
    s_GAM_dmgObj *m_4;
    s_GAM_dmgObj *m_8;
    float m_c;
    int m_10;
    int *m_14;
    int m_18;
    int m_1c;
};
void GAM_DmgReport(int src, float dmg, int a);       // 0x101611c0

// FUNCTION: GAME 0x101cbea0
void GAM_WEAP_DamageDO(s_GAM_dmg *d, int *who, int c, float t, int e)
{
    int src = -1;
    float f;
    if (who) {
        float x = t - d->m_18;
        if (x <= 0.0f)
            return;
        x += d->m_14;
        d->m_14 = x;
        if (d->m_c) {
            src = *d->m_c;
            f = x;
        }
    } else
        d->m_14 = t;
    s_GAM_dmgObj *o = d->m_4;
    s_GAM_dmgObj *n = o;
    if (n->m_58 & 0x2000)
        n = n->m_0;
    s_GAM_dmgObj *sc = (s_GAM_dmgObj *)BES_NOD_FindParentScript((s_NOD *)d->m_4);
    if (!sc)
        return;
    s_GAM_dmgInfo inf;
    inf.m_4 = sc;
    inf.m_8 = n;
    inf.m_0 = 1;
    inf.m_c = d->m_14;
    inf.m_10 = e;
    inf.m_14 = who;
    inf.m_18 = c;
    COM_EXCP_SetProc(0, 0x63d700);
    COM_EXCP_SetProc(7, 0x63d700);
    void *r = SCR_ExecScript(sc->m_78, &inf);
    COM_EXCP_SetProc(0, 0x63d701);
    COM_EXCP_SetProc(7, 0x63d701);
    if (!r) {
        COM_message("GAM_WEAP_DamageDO [ %s ]\n%s", d->m_4->m_8, SCR_GetExecError(sc->m_78));
        return;
    }
    if (who && *(int *)r && src != -1)
        GAM_DmgReport(src, f, e);
}

struct s_GAM_misT { int _00[0x13]; unsigned long m_4c; };

// STUB: GAME 0x101cd440 normalize keeps values on the x87 stack
void GAM_MissileHitFx(c_Vector3 *pos, s_GAM_misT *w, c_Vector3 *dir, c_COM_ColMat *mat)
{
    s_COM_ColMat_MissileGroup *g = COM_ColMat_Get_MissileGroup(w->m_4c, mat);
    if (!g)
        return;
    c_Vector3 p;
    c_Vector3 d;
    if (g->m_4) {
        d = *dir;
        d.z = 0.001f;
        float l = (float)sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
        if (l > 0.0f) {
            l = 1.0f / l;
            d.x *= l;
            d.y *= l;
            d.z *= l;
        }
        PTC_Create_RotatedZ(g->m_4, pos, (float)atan2(d.x, d.y), 1.0f, 1.0f);
    }
    if (g->m_8)
        SNDS_PlaySound(0, g->m_8, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80000800, 0, 0);
    if (g->m_c) {
        p = *pos;
        p.x += GAM_Rnd1() * 5.0f;
        p.y += GAM_Rnd1() * 5.0f;
        p.z += GAM_Rnd1() * 5.0f;
        SNDS_PlaySound(0, g->m_c, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80000700, 0, 0);
    }
}

class c_GAM_trackA {
public:
    int Init(int a, int b);                         // 0x101cdf10
    void Delete()
    {
        GFREE(m_4);
        c_GAM_trackA *t = this;
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
    int m_0;
    void *m_4;
    float m_8;
    int m_c;
};
extern unsigned int g_1082baa4;
extern c_GAM_trackA *g_1082f9dc[];
extern int g_1083001c;
extern int g_1082f954;

// FUNCTION: GAME 0x101cda30
void GAM_AddTrack(int a, int b, int temp)
{
    if (g_1082baa4 >= 400)
        return;
    c_GAM_trackA *t = (c_GAM_trackA *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_trackA));
    g_1082f9dc[g_1082baa4] = t;
    if (!t->Init(a, b)) {
        if (g_1082f9dc[g_1082baa4]) {
            g_1082f9dc[g_1082baa4]->Delete();
            g_1082f9dc[g_1082baa4] = 0;
        }
        return;
    }
    g_1082baa4++;
    if (temp) {
        g_1082f9dc[g_1082baa4 - 1]->m_8 = -1.0f;
        g_1083001c++;
        g_1082f9dc[g_1082baa4 - 1]->m_c = g_1083001c;
        g_1082f954++;
        if (g_1082f954 > 300) {
            for (unsigned int i = 0; i < g_1082baa4;) {
                c_GAM_trackA *q = g_1082f9dc[i];
                if (q->m_8 < 0.0f && q->m_c < g_1083001c - 240) {
                    if (g_1082f9dc[i]) {
                        g_1082f9dc[i]->Delete();
                        g_1082f9dc[i] = 0;
                    }
                    g_1082f9dc[i] = g_1082f9dc[--g_1082baa4];
                    g_1082f954--;
                } else
                    i++;
            }
        }
    }
}

struct s_GAM_matA { float m[4][4]; };
class c_GAM_wnodeA {
public:
    void GetWorld(s_GAM_matA *m);                   // 0x10032ee0
    int _00[3];
    s_GAM_matA m_c;
};
inline c_Vector3 GAM_MatPosA(s_GAM_matA *m)
{
    c_Vector3 v;
    if (!m) {
        v.y = v.x = v.z = 0.0f;
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_useNd { int m_0; c_GAM_wnodeA *m_4; };
struct s_GAM_useObj {
    int _00[0x17];
    s_GAM_useNd *m_5c;
    int _60[2];
    float m_68;
    float m_6c;
    int _70[13];
    int m_a4;
};
extern unsigned int g_1083034c;
extern s_GAM_useObj *g_1082e494[];

// FUNCTION: GAME 0x101d0ba0
s_GAM_useObj *GAM_FindUse(c_GAM_plyA *p)
{
    c_Vector3 pos;
    pos = p->GetHeadPos(0);

    c_Vector3 dir;
    p->GetDir(&dir, 0, 0);

    unsigned int i = 0;
    if (i < g_1083034c) {
        do {
            s_GAM_useObj *o = g_1082e494[i];
            if (!o->m_a4 && o->m_5c) {
                c_GAM_wnodeA *nd = o->m_5c->m_4;
                s_GAM_matA m;
                nd->GetWorld(&m);

                c_Vector3 v;
                int zhold;
                s_GAM_matA *mp = &nd->m_c;
                if (!mp) {
                    v.y = v.x = v.z = 0.0f;
                    zhold = 0;
                } else {
                    float w = 1.0f / mp->m[3][3];
                    v.x = mp->m[3][0] * w;
                    v.y = mp->m[3][1] * w;
                    v.z = mp->m[3][2] * w;
                    zhold = *(int *)&v.z;
                }
                c_Vector3 q;
                *(int *)&q.x = *(int *)&v.x;
                *(int *)&q.y = *(int *)&v.y;
                *(int *)&q.z = zhold;
                if (V_DistR(pos, v) <= o->m_6c) {
                    c_Vector3 near1;
                    CALC_NearestPointLine(&q, &pos, &dir, &near1);
                    if (V_DistR(q, near1) <= o->m_68)
                        return g_1082e494[i];
                }
            }
            ++i;
        } while (i < g_1083034c);
    }

    return 0;
}

class c_GAM_trap {
public:
    void Set(int a, int b, int c, int d, c_Vector3 *pos); // 0x101d1850
    void Delete();
    int m_0;
    int m_4;
    int _08[3];
    int m_14;
    c_Vector3 m_18;
    int _24[6];
    c_Vector3 m_3c;
    int m_48;
    s_NOD *m_4c[2];
};
extern unsigned int g_1082ed64;
extern c_GAM_trap *g_1082cab8[];
void SC_DelSound(int a, int b, int c);              // 0x100cc760

inline void c_GAM_trap::Delete()
{
    if (m_48) {
        SC_DelSound(0, 0, m_48);
        m_48 = 0;
    }
    for (int i = 0; i < 2; i++)
        if (m_4c[i]) {
            BES_ReleaseNOD(m_4c[i]);
            m_4c[i] = 0;
        }
    c_GAM_trap *t = this;
    if (t)
        HeapFree(g_1077774c, 0, t);
}
inline c_Vector3 V_Up(const c_Vector3 &a)
{
    c_Vector3 v = a;
    v.z += 0.2f;
    return v;
}

// STUB: GAME 0x101d0e80 stack slots of the raised points
c_GAM_trap *GAM_Btrap_ValidPins(int own, int id, c_Vector3 *pos)
{
    unsigned int i;
    for (i = 0; i < g_1082ed64; i++)
        if (g_1082cab8[i]->m_14 == own && g_1082cab8[i]->m_4 == id)
            break;
    if (i == g_1082ed64) {
        COM_message("GAM_Btrap_ValidPins() failed");
        return 0;
    }
    c_Vector3 t, dir, a, b;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.2f;
    t = g_1082cab8[i]->m_18;
    a.x = t.x;
    a.y = t.y;
    a.z = t.z + 0.2f;
    t = *pos;
    b.x = t.x;
    b.y = t.y;
    b.z = t.z + 0.2f;
    float d = V_DistR(a, b);
    if (d < 0.1f || d > 4.0f)
        return 0;
    dir = V_Sub(b, a);
    if (COL_GetLineCollision(&a, &dir, 0, 0, 0))
        return 0;
    return g_1082cab8[i];
}

#pragma pack(push, 1)
struct s_NET_trap {
    unsigned char m_0;
    int m_1;
    int m_5;
    int m_9;
    int m_d;
    c_Vector3 m_11;
    c_Vector3 m_1d;
};
struct s_NET_mineA { unsigned char m_0; char m_1; int m_2; int m_6; };
struct s_NET_mineB { unsigned char m_0; char m_1; int m_2; };
#pragma pack(pop)
void NET_Send(int to, void *d, int len, int a, int b);  // 0x1014b640
void NET_SendAll(int a, void *d, int len, int b, int c); // 0x1014b800
extern int g_1020da78;

// FUNCTION: GAME 0x101d1010
void GAM_BTRAP_Update(int a, int id, int c, int own, c_Vector3 *pos, int send)
{
    unsigned int i;
    for (i = 0; i < g_1082ed64; i++)
        if (g_1082cab8[i]->m_14 == own && g_1082cab8[i]->m_4 == id)
            break;
    c_GAM_trap *t;
    if (i == g_1082ed64) {
        if (g_1082ed64 == 0x100) {
            COM_message("GAM_BTRAP_Update() - limit reached");
            return;
        }
        g_1082cab8[g_1082ed64] = (c_GAM_trap *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_trap));
        t = g_1082cab8[g_1082ed64];
        g_1082ed64++;
        memset(t, 0, sizeof(*t));
    } else
        t = g_1082cab8[i];
    t->Set(a, id, c, own, pos);
    if (send) {
        s_NET_trap pk;
        pk.m_0 = 0x2d;
        pk.m_1 = a;
        pk.m_5 = id;
        pk.m_9 = own;
        pk.m_d = c;
        pk.m_11 = pos[0];
        pk.m_1d = pos[1];
        NET_Send(own, &pk, sizeof(pk), 1, 0);
    } else if (g_1020da78) {
        s_NET_trap pk;
        pk.m_0 = 0x2e;
        pk.m_1 = a;
        pk.m_5 = id;
        pk.m_9 = own;
        pk.m_d = c;
        pk.m_11 = pos[0];
        pk.m_1d = pos[1];
        NET_SendAll(2, &pk, sizeof(pk), 1, 0);
    }
}

void GAM_Explode(c_Vector3 *pos, int fx, float r, float pw, int own, int type); // 0x101ce9c0
void NET_TrapGone(int id, int boom);                // 0x101655b0
void GAM_BTRAP_Remove2(int id, int send, int boom); // 0x101d11f0

// STUB: GAME 0x101d11f0 register of the flag
void GAM_BTRAP_Remove(int id, int send, int boom)
{
    unsigned int i;
    c_Vector3 p;
    for (i = 0; i < g_1082ed64; i++) {
        c_GAM_trap *t = g_1082cab8[i];
        if (t->m_0 == id) {
            if (boom) {
                int own = t->m_14;
                p = t->m_3c;
                GAM_BTRAP_Remove(t->m_0, 0, 0);
                GAM_Explode(&p, 199, 7.0f, 150.0f, own, 0x34);
            } else {
                if (t)
                    t->Delete();
                g_1082cab8[i] = g_1082cab8[--g_1082ed64];
            }
        }
    }
    if (send && g_1020da78)
        NET_TrapGone(id, boom);
}

struct s_GAM_mine {
    int m_0;
    int _04[2];
    c_Vector3 m_c;
    int m_18;
    int m_1c;
};
extern unsigned int g_1082ed68;
extern s_GAM_mine *g_1082ed6c[];
void GAM_Fragments(c_Vector3 *pos, int a, float b, float c, float r, float pw, int own, int type); // 0x101d4ca0

// FUNCTION: GAME 0x101d42c0
void GAM_MineRemove(int id, char boom, int own, int req, int send)
{
    s_NET_mineB pb;
    s_NET_mineA pa;
    s_GAM_mine *t = 0;
    unsigned int i;
    for (i = 0; i < g_1082ed68; i++)
        if (g_1082ed6c[i]->m_0 == id) {
            t = g_1082ed6c[i];
            break;
        }
    if (req) {
        if (g_1080d458) {
            pa.m_0 = 0x7e;
            pa.m_2 = id;
            pa.m_6 = own;
            pa.m_1 = boom;
            NET_Send(*g_1080d458->m_10c, &pa, sizeof(pa), 1, 0);
        }
        return;
    }
    if (g_1020da78 && send) {
        pb.m_0 = 0x7f;
        pb.m_2 = id;
        pb.m_1 = boom;
        NET_SendAll(2, &pb, sizeof(pb), 1, 0);
    }
    if (!t)
        return;
    if (boom) {
        int srv = g_1020da78 != 0;
        PTC_Create_Static(199, &t->m_c, 0.05f, 1.5f);
        float pw = srv ? 500.0f : 0.0f;
        GAM_Fragments(&t->m_c, t->m_1c, 0.22689280f, 0.52359879f, 10.0f, pw, own, 0x31);
        GAM_Explode(&t->m_c, 0, 2.0f, pw * 0.2f, own, 0x31);
    }
    if (t->m_18) {
        SC_DelSound(0, 0, t->m_18);
        t->m_18 = 0;
    }
    HeapFree(g_1077774c, 0, t);
    g_1082ed6c[i] = g_1082ed6c[--g_1082ed68];
}

extern c_Vector3 g_10211120[10];

// FUNCTION: GAME 0x101b5540
int c_GAM_plyA::Teleport(c_Vector3 *pos)
{
    LG(3, "Want teleport around: %d/%d/%d   %2.2f %2.2f %2.2f", m_8, m_c, m_10, pos->x, pos->y, pos->z);
    for (unsigned int i = 0; i < 10; i++) {
        c_Vector3 p = *pos;
        p.x += g_10211120[i].x * 0.2f;
        p.y += g_10211120[i].y * 0.2f;
        p.z += g_10211120[i].z * 0.2f + 0.05f;
        COL_OBJ_SetPos(m_498, &p);
        COL_OBJ_SetSphPtr(m_498, GetSphere(1));
        int ok = COL_OBJ_NoCollideStatic(m_498, 1);
        COL_OBJ_SetPos(m_498, &m_d0);
        if (ok) {
            m_30c = 0;
            m_310 = 0;
            m_314 = 0;
            m_318 = 0;
            m_31c = 0;
            m_320 = 0;
            m_324 = 0;
            m_328 = 1.0f;
            m_d0 = p;
            return 1;
        }
    }
    LG(3, "Teleport failed");
    return 0;
}

// FUNCTION: GAME 0x101b63c0
void c_GAM_plyA::ShowRecoil(int on)
{
    unsigned int i;
    s_GAM_pieceM m;
    if (on) {
        if (!(m_c8 & 0x10000))
            return;
        SNDS_PlaySound(0, 0xb8b, COM_SndCtrl_Create(0, 14, 0), 14, 0, 0x80002000, 0, 0);
        m_c8 |= 0x200;
        m_9b4 = m_fc;
        m_9b0 = m_f4;
        for (i = 0; i < 3; i++)
            if (!m_9a4[i]) {
                GetPiece(&m, i);
                m_9a4[i] = g_1077748c->NewPiece(&m);
            }
    } else {
        if (m_c8 & 0x200) {
            SNDS_PlaySound(0, 0xb8c, COM_SndCtrl_Create(0, 14, 0), 14, 0, 0x80002000, 0, 0);
            m_c8 &= ~0x200;
        }
        for (i = 0; i < 3; i++)
            if (m_9a4[i]) {
                g_1077748c->DelPiece(m_9a4[i]);
                m_9a4[i] = 0;
            }
    }
}

// FUNCTION: GAME 0x101b6500
void c_GAM_plyA::RecoilTick(float dt)
{
    if (!(m_c8 & 0x200))
        return;
    float d = COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(m_9b4), COM_hlp_SetZero2Pi(m_fc));
    float k = dt * 8.0f;
    m_9b4 += (k < 1.0f ? k : 1.0f) * d;
    d = COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(m_9b0), COM_hlp_SetZero2Pi(m_f4));
    m_9b0 += (k < 1.0f ? k : 1.0f) * d;
    for (unsigned int i = 0; i < 3; i++)
        if (m_9a4[i]) {
            s_GAM_pieceM m;
            GetPiece(&m, i);
            g_1077748c->SetPiece(m_9a4[i], m.m_28, m.m_c, m.m_34);
        }
}
