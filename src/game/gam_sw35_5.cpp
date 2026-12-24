// Swarm 35, part 5: missiles: ray test against everything, shots that came over the network, new shots.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gam_weapdef.h"

class c_Vector3 {
public:
    float x, y, z;
    void Scale(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
};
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
inline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_DistSq2(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

struct c_cface;
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COM_ColMat_MissileGroup { int m_pass; int _04[10]; };
class c_COM_ColMat {
public:
    s_COM_ColMat_MissileGroup m_group[1];
};
struct s_PHS_object { int m_0; char *m_4; };
class c_PHS_do {
public:
    int m_0;
    char *m_4;
    int _08[6];
    int m_refs;                     // +0x20
};
struct s_NOD { int m_0; void *m_4; int _08[0x21]; c_PHS_do *m_8c; };
struct s_PHS_colliding_info {
    int m_0;
    int m_4;
    c_PHS_do *m_do;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    float m_14;
    float m_t;
    c_COM_ColMat *m_mat;
    c_Vector3 m_normal;
    int m_item;
};
struct s_ISKE_COL_info {
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    unsigned int m_num;
    struct s_hit { char m_key; float m_t; } m_hit[8];
};
struct s_COM_COL_info_col {         // one hit, 0x20 bytes
    float m_t;
    unsigned char m_type;           // 1 player, 2 scene, 3 physical object, 4 water, 5 sphere
    void *m_obj;
    int m_item;
    c_Vector3 m_normal;
    int m_through;                  // 0 = the missile stops here
};
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COL_GetMissileCollisions(c_Vector3 *a, c_Vector3 *d, s_COM_COL_info_col *l, unsigned long n, float *t, unsigned long grp);
__declspec(dllimport) unsigned long COL_GetMissileSphCollisions(c_Vector3 *a, c_Vector3 *d, s_COM_COL_info_col *l, unsigned long n, float *t, unsigned long grp);
__declspec(dllimport) unsigned long WAT_GetMissileCollisions(c_Vector3 *a, c_Vector3 *d, s_COM_COL_info_col *l, unsigned long n, float *t, unsigned long grp);
__declspec(dllimport) void PHS_GetObjects(c_Vector3 *a, c_Vector3 *d, s_NOD **l, unsigned long *n, unsigned long f);
__declspec(dllimport) void PHS_Object_GetBSphere(c_PHS_do *o, s_sphere *s);
__declspec(dllimport) int PHS_Object_GetCollision(s_PHS_colliding_info *i);
__declspec(dllimport) int PHS_GetObjectWorldSpaceColItem(c_PHS_do *o, unsigned long i, void *p, unsigned long *mat);
__declspec(dllimport) int PHS_GetObjectGhostFlag(c_PHS_do *o);
__declspec(dllimport) int PHS_IsObjectWithZeroWeight(c_PHS_do *o);
__declspec(dllimport) void PHS_Object_AddMomentum(c_PHS_do *o, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *n, float w, float v);
__declspec(dllimport) void PHS_DO_Release(c_PHS_do *o, int a);
__declspec(dllimport) int CALC_InterLineGlobeOpt(c_Vector3 &a, c_Vector3 &d, float l, s_sphere *s, float *t);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
__declspec(dllimport) c_cface *COL_Get_COL_cface(unsigned long i);
__declspec(dllimport) c_cface *WAT_Get_COL_cface(unsigned long i);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);

#pragma pack(push, 1)
struct s_GAM_netHit {               // 14 bytes
    unsigned char m_type;
    unsigned char m_flags;          // 1 = goes on
    int m_item;
    int m_id;
    float m_t;
};
struct s_GAM_netShot {
    char m_msg;
    int m_missile;
    int _05;
    c_Vector3 m_from;               // +0x09
    c_Vector3 m_dir;                // +0x15
    int m_who;                      // +0x21
    unsigned int m_num;
    s_GAM_netHit m_hit[1];          // +0x29
};
struct s_GAM_msg25 {
    char m_msg;
    c_Vector3 m_pos;
    int m_0d;
    int m_who;
    int m_15;
};
#pragma pack(pop)

class c_weap {
public:
    s_WEAP_def *NetShot(s_GAM_netShot *m);          // 0x101c9ef0
    s_WEAP_def *m_def;
    int _04[10];
    int m_curBatch;
};
struct s_GAM_PL_stat { int m_0; float m_4; };
struct s_GAM_PL_stats {
    s_GAM_PL_stat *Find(unsigned char key);         // 0x10192040
    int _00[2];
    float m_health;
    int _0c;
    float m_10;
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int LineCollideThru(s_ISKE_COL_info *info);     // 0x1018d140
    unsigned int Get_2d0Entry(char key);            // 0x1018d240
    c_weap *EnsureWeapon();                         // 0x1018d510
    s_WEAP_def *EnsureWeaponDef();                  // 0x1018d570
    int m_0;
    int m_kind;
    int m_8;
    int _0c[0x2f];
    int m_c8;
    int m_cc;
    int _d0[0xf];
    int *m_10c;
    int _110[0x70];
    s_GAM_PL_stats *m_2d0;
    int _2d4[0xe9];
    int m_678;
    int _67c[0x178];
    int m_c5c;
};
struct s_GAM_ray {
    unsigned int m_scene : 1;
    unsigned int m_players : 1;
    unsigned int m_ghosts : 1;      // objects, ghosts too
    unsigned int m_objects : 1;
    unsigned int m_water : 1;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    c_GAM_player *m_skip;
    unsigned int m_piercing;
    s_WEAP_missile *m_missile;
    int m_mode;
    unsigned int m_max;
    s_COM_COL_info_col *m_hits;
    unsigned int m_num;
};
struct s_GAM_mpPl { int m_0; int _04[0x3c]; c_GAM_player *m_f4; };
struct s_GAM_useObj { int _00[0x29]; int m_a4; c_weap *m_a8; };
struct s_GAM_misNew {
    int m_id;
    int m_4;
    int m_8;
    c_GAM_player *m_who;
    c_Vector3 m_from;
    c_Vector3 m_dir;                // +0x1c
    int m_28;
    int m_weap;
    int m_send;                     // +0x30
};
struct s_GAM_cam { c_Vector3 m_pos; int _0c[2]; float m_range; };
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam();    // +0x70
};
struct s_GAM_camState { unsigned int Get04(); };    // 0x10102d30
class c_GAM_misEnd {
public:
    void Die(c_GAM_player *p);                      // 0x101366e0
    int m_0;
};
struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_GAM_matrix m_c;
};
struct s_GAM_iskeN { int _00[0x2e]; unsigned int m_b8; s_NOD *m_bc; };
inline c_Vector3 GAM_MatPos(s_GAM_matrix *m)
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

s_GAM_mpPl *GAM_MP_FindPlayer(int id);              // 0x1014b590
c_PHS_do *GAM_10160930(unsigned int i);             // 0x10160930
void GAM_SendHit(int *p, int a, char *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2,
                 c_Vector3 *v3, int f, int loc, int fl); // 0x10161300
void GNET_EXPL_AddToLaterBuffer(const s_GAM_msg25 *m); // 0x10161c20
void GAM_100c4460(c_Vector3 *a, c_Vector3 *b);      // 0x100c4460
void GAM_100d3ee0(s_WEAP_missile *m, s_WEAP_def *w, c_Vector3 *a, c_Vector3 *b, c_GAM_player *p, int send); // 0x100d3ee0
void GAM_10155c90(s_GAM_misNew *n, s_GAM_ray *r);   // 0x10155c90
void GAM_PL_ShotFired(c_Vector3 *a, c_Vector3 *b, c_GAM_player *who, int x); // 0x1018f410
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0
void GAM_BodyHitFx(c_Vector3 *pos, unsigned long grp, c_GAM_player *p); // 0x101cb380
void GAM_WEAP_DamageDO(c_PHS_do *o, c_Vector3 *pos, c_Vector3 *dir, float dmg, int who); // 0x101cbea0
void GAM_MissileHitFx(c_Vector3 *pos, s_WEAP_missile *w, c_Vector3 *dir, c_COM_ColMat *mat); // 0x101cd440
void GAM_WEAP_HitFx(c_Vector3 *pos, c_Vector3 *dir, s_WEAP_missile *mis, void *hit); // 0x101cd5e0
void GAM_FlyByEffect(unsigned int kind, c_Vector3 *a, c_Vector3 *b); // 0x101ce1f0

extern c_GAM_drv7 *g_1077748c;
extern c_GAM_misEnd g_10777d28;
extern int g_10777fc4;
extern s_GAM_camState g_10778120;
extern s_GAM_iskeN *g_1080365c;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern c_GAM_player *g_1080d458;
extern int g_1080d460;
extern int g_1020da7c;
extern float g_106adef0[10][10];
extern int g_106b4558;
extern s_NOD *g_1082f170[500];
extern float g_1082e594[500];
extern s_WEAP_missile *g_1082cec4[0x20];
extern s_WEAP_def *g_10830024[0xa0];
extern s_GAM_useObj *g_1082e494[];
extern unsigned int g_1083034c;

// STUB: GAME 0x101ccbb0 mask register edi/ebx in the first part, order of the object flag test
int GAM_RayTest(s_GAM_ray *r)
{
    float bt;
    float best;
    unsigned int i;
    unsigned int k;
    unsigned int n;
    unsigned int grp;
    unsigned long num;
    c_Vector3 dir;
    c_Vector3 d;
    c_Vector3 d2;
    s_sphere s;
    s_PHS_colliding_info ci;
    s_ISKE_COL_info ic;
    if (r->m_missile)
        grp = r->m_missile->m_group;
    else
        grp = 0;
    if (r->m_scene) {
        float t2;
        r->m_num = COL_GetMissileCollisions(r->m_from, r->m_dir, r->m_hits, r->m_max >> 1, &bt, grp);
        for (i = 0; i < r->m_num; i++)
            r->m_hits[i].m_type = 2;
        n = COL_GetMissileSphCollisions(r->m_from, r->m_dir, &r->m_hits[r->m_num], r->m_max >> 2, &t2, grp);
        if (n && t2 < bt)
            bt = t2;
        for (i = 0; i < n; i++)
            r->m_hits[i + r->m_num].m_type = 5;
        r->m_num += n;
    } else {
        r->m_num = 0;
        bt = 1.0f;
    }
    if (r->m_water) {
        s_COM_COL_info_col *old = r->m_hits;
        r->m_hits = &old[r->m_num];
        n = WAT_GetMissileCollisions(r->m_from, r->m_dir, r->m_hits, (r->m_max - r->m_num) >> 1, &bt, grp);
        for (i = 0; i < n; i++)
            r->m_hits[i].m_type = 4;
        r->m_num += n;
        r->m_hits = old;
    }
    float len = V_Len(r->m_dir->x, r->m_dir->y, r->m_dir->z);
    dir = V_Mul(*r->m_dir, 1.0f / len);
    d = V_Mul(*r->m_dir, bt);
    num = 500;
    int noGhost = !r->m_ghosts;
    if (*(int *)r & 0xc) {
        PHS_GetObjects(r->m_from, &d, g_1082f170, &num, noGhost);
        if (num) {
            for (i = 0; i < num; i++) {
                PHS_Object_GetBSphere(g_1082f170[i]->m_8c, &s);
                CALC_InterLineGlobeOpt(*r->m_from, dir, len * bt, &s, &g_1082e594[i]);
            }
            int ok;
            do {
                ok = 1;
                for (i = 0; i < num - 1; i++)
                    if (g_1082e594[i] > g_1082e594[i + 1]) {
                        float f = g_1082e594[i];
                        s_NOD *o = g_1082f170[i];
                        g_1082e594[i] = g_1082e594[i + 1];
                        g_1082e594[i + 1] = f;
                        g_1082f170[i] = g_1082f170[i + 1];
                        g_1082f170[i + 1] = o;
                        ok = 0;
                    }
            } while (!ok);
        }
    } else
        num = 0;
    best = 1.0f;
    for (i = 0; i < num; i++) {
        if (g_1082e594[i] > best)
            break;
        ci.m_from = r->m_from;
        ci.m_dir = &d;
        ci.m_do = g_1082f170[i]->m_8c;
        ci.m_0 = 1;
        ci.m_4 = 0;
        ci.m_item = -1;
        ci.m_14 = 0;
        if (PHS_Object_GetCollision(&ci)) {
            int pass = ci.m_mat->m_group[grp].m_pass;
            int stop = 0;
            if (pass) {
                switch (pass) {
                case 1:
                    if (best > ci.m_t) {
                        stop = 1;
                        best = ci.m_t;
                    }
                    break;
                case 100:
                    break;
                default:
                    if (best > ci.m_t && rand() % 99 + 1 > pass) {
                        stop = 1;
                        best = ci.m_t;
                    }
                    break;
                }
                if (stop) {
                    for (k = 0; k < r->m_num;) {
                        if (best * bt < r->m_hits[k].m_t)
                            r->m_hits[k] = r->m_hits[--r->m_num];
                        else
                            k++;
                    }
                }
                r->m_hits[r->m_num].m_type = 3;
                r->m_hits[r->m_num].m_obj = ci.m_do;
                r->m_hits[r->m_num].m_item = ci.m_item;
                r->m_hits[r->m_num].m_normal = ci.m_normal;
                r->m_hits[r->m_num].m_t = ci.m_t * bt;
                r->m_hits[r->m_num].m_through = !stop;
                r->m_num++;
            }
        }
    }
    bt *= best;
    if (r->m_players) {
        d = V_Mul(*r->m_dir, bt);
        float rad = V_Len(d.x, d.y, d.z) + 5.0f;
        rad *= rad;
        for (i = 0; i < g_1080c770; i++) {
            c_GAM_player *p = g_1080c774[i];
            if ((~p->m_c8 & 0x2000) && p->m_0 && p != r->m_skip && V_DistSq(*p->GetPos(), *r->m_from) < rad) {
            switch (r->m_mode) {
            case 0:
                break;
            case 1:
                if (-p->m_2d0->m_10 < p->m_2d0->m_health)
                    continue;
                break;
            default:
                continue;
            }
            ic.m_from = r->m_from;
            d2 = V_Mul(*r->m_dir, bt);
            ic.m_dir = &d2;
            if (!p->LineCollideThru(&ic))
                continue;
            for (k = 0; k < ic.m_num; k++) {
                s_ISKE_COL_info::s_hit *e = &ic.m_hit[k];
                if (e->m_t < 1.0f) {
                    float t = bt * e->m_t;
                    if (p->Get_2d0Entry(e->m_key) >= r->m_piercing) {
                        bt = bt * e->m_t;
                        for (unsigned int a = 0; a < r->m_num; a++)
                            if (r->m_hits[a].m_t > bt) {
                                r->m_num--;
                                for (k = a; k < r->m_num; k++) // the original reuses the outer counter here
                                    r->m_hits[k] = r->m_hits[k + 1];
                            }
                        r->m_hits[r->m_num].m_through = 0;
                    } else
                        r->m_hits[r->m_num].m_through = 1;
                    r->m_hits[r->m_num].m_type = 1;
                    r->m_hits[r->m_num].m_obj = p;
                    r->m_hits[r->m_num].m_item = e->m_key;
                    r->m_hits[r->m_num].m_t = t;
                    r->m_num++;
                    if (r->m_max == r->m_num)
                        COM_message("GAM_COL_GetLineCollide() failed 001");
                    if (!r->m_hits[r->m_num - 1].m_through)
                        break;
                }
            }
            }
        }
    }
    return r->m_num > 0;
}

inline s_GAM_useObj *GAM_FindUse(s_GAM_mpPl *p)
{
    int id = p->m_0;
    for (unsigned int i = 0; i < g_1083034c; i++)
        if (g_1082e494[i]->m_a4 == id)
            return g_1082e494[i];
    return 0;
}

// STUB: GAME 0x101cb4c0 operand order of one multiply in the first Normalize
void GAM_MISS_NetCame(s_GAM_netShot *m)
{
    s_COM_COL_info_col hits[32];
    s_GAM_ray ray;
    c_Vector3 d2;
    c_Vector3 pos;
    c_Vector3 back;
    c_Vector3 push;
    s_WEAP_def *def = 0;
    unsigned int i;
    s_GAM_mpPl *pl = GAM_MP_FindPlayer(m->m_who);
    if (pl && pl->m_f4 && pl->m_f4->EnsureWeapon()) {
        def = pl->m_f4->EnsureWeapon()->NetShot(m);
        if (!def) {
            s_GAM_useObj *o = GAM_FindUse(pl);
            if (o && o->m_a8)
                o->m_a8->NetShot(m);
        }
    }
    float bt = 1.0f;
    s_WEAP_missile *mis = g_1082cec4[m->m_missile];
    for (i = 0; i < m->m_num; i++)
        if (bt > m->m_hit[i].m_t && !(m->m_hit[i].m_flags & 1))
            bt = m->m_hit[i].m_t;
    c_Vector3 *from = &m->m_from;
    c_Vector3 *dir = &m->m_dir;
    ray.m_from = from;
    ray.m_max = 16;
    d2 = V_Mul(*dir, bt);
    ray.m_dir = &d2;
    ray.m_missile = mis;
    ray.m_hits = hits;
    ray.m_skip = 0;
    ray.m_piercing = mis->m_piercing;
    ray.m_mode = 0;
    *(int *)&ray = 0x19;
    if (!GAM_RayTest(&ray))
        ray.m_num = 0;
    float ft = 1.0f;
    for (i = 0; i < ray.m_num; i++)
        if (hits[i].m_t < ft && !hits[i].m_through)
            ft = hits[i].m_t;
    bt = ft * bt;
    for (i = 0; i < ray.m_num; i++) {
        if (hits[i].m_t > ft)
            continue;
        pos = V_Add(V_Mul(*ray.m_dir, hits[i].m_t), *ray.m_from);
        switch (hits[i].m_type) {
        case 2:
            GAM_WEAP_HitFx(&pos, dir, mis, hits[i].m_obj);
            break;
        case 4:
            GAM_WEAP_HitFx(&pos, dir, mis, hits[i].m_obj);
            break;
        case 5: {
            back = V_Neg(*ray.m_dir);
            back.Normalize();
            GAM_MissileHitFx(&pos, mis, &back, ((c_COM_ColMat **)hits[i].m_obj)[4]);
            break;
        }
        case 3: {
            unsigned long mat;
            c_PHS_do *o = (c_PHS_do *)hits[i].m_obj;
            PHS_GetObjectWorldSpaceColItem(o, hits[i].m_item, 0, &mat);
            GAM_MissileHitFx(&pos, mis, &hits[i].m_normal, (c_COM_ColMat *)mat);
            if (!PHS_GetObjectGhostFlag(o) && !PHS_IsObjectWithZeroWeight(o)) {
                float sp;
                if (mis->m_speed == 0.0f)
                    sp = 400.0f;
                else
                    sp = mis->m_speed;
                push = *ray.m_dir;
                push.Normalize();
                PHS_Object_AddMomentum(o, &pos, &push, &hits[i].m_normal, mis->m_weight, sp);
            }
            break;
        }
        }
    }
    s_GAM_netHit *e = m->m_hit;
    for (i = 0; i < m->m_num; e++, i++) {
        if (e->m_t > bt)
            continue;
        pos = V_Add(V_Mul(*dir, e->m_t), *from);
        switch (e->m_type) {
        case 2:
            COM_message("what is that?");
            GAM_WEAP_HitFx(&pos, dir, mis, COL_Get_COL_cface(e->m_id));
            break;
        case 4:
            COM_message("what is that?");
            GAM_WEAP_HitFx(&pos, dir, mis, WAT_Get_COL_cface(e->m_id));
            break;
        case 1:
            if (g_106b4558)
                GAM_BodyHitFx(&pos, mis->m_group, (c_GAM_player *)-1);
            break;
        case 3: {
            c_PHS_do *o = GAM_10160930(e->m_id);
            if (o) {
                s_PHS_colliding_info ci;
                ci.m_from = from;
                ci.m_dir = dir;
                ci.m_do = o;
                ci.m_0 = 1;
                ci.m_4 = 0;
                ci.m_item = e->m_item;
                ci.m_14 = 0;
                if (PHS_Object_GetCollision(&ci)) {
                    pos = V_Add(V_Mul(*dir, ci.m_t), *from);
                    GAM_MissileHitFx(&pos, mis, &ci.m_normal, ci.m_mat);
                } else
                    COM_message("GAM_MISS_net_came() error, dobj : %s colindex: %d", o->m_4 + 8, ci.m_item);
            }
            break;
        }
        }
    }
    pos = V_Add(V_Mul(*dir, bt), *from);
    if (rand() % 10 < 3)
        GAM_FlyByEffect(mis->m_group, from, &pos);
    if (def) {
        GAM_PL_ShotFired(from, dir, pl->m_f4, *(int *)&pl->m_f4->EnsureWeapon()->m_def->m_batches[pl->m_f4->EnsureWeapon()->m_curBatch].m_hearDist);
        c_GAM_player *p = pl->m_f4;
        if (p == g_1080d458 && p)
            return;
        if (V_Len(dir->x, dir->y, dir->z) < 30.0f)
            return;
        if (V_Dist(*from, g_1077748c->GetCam()->m_pos) < 20.0f)
            return;
        c_Vector3 np;
        CALC_NearestPointLineSegment(&g_1077748c->GetCam()->m_pos, from, dir, &np);
        c_Vector3 q = np;
        if (V_DistSq2(g_1077748c->GetCam()->m_pos, q) < 9.0f)
            SNDS_PlaySound(0, 0x2742, COM_SndCtrl_Create(&np, 1, 0), 1, (unsigned long)p, 0x80000c00, 0, 0);
    }
}

// STUB: GAME 0x101cc000 stack slot of the noninstant start point, registers of the damage loop
int GAM_NewMissile(s_GAM_misNew *n)
{
    s_COM_COL_info_col hits[16];
    s_GAM_ray ray;
    c_Vector3 pos;
    c_Vector3 d;
    c_Vector3 back;
    c_Vector3 end;
    c_Vector3 d3;
    unsigned int i;
    s_WEAP_missile *mis = g_1082cec4[n->m_id];
    if (mis->m_speed == 0.0f) {
        float range = g_1077748c->GetCam()->m_range;
        if (range > mis->m_range)
            range = mis->m_range;
        ray.m_from = &n->m_from;
        ray.m_max = 16;
        d = V_Mul(n->m_dir, range);
        ray.m_dir = &d;
        ray.m_missile = mis;
        ray.m_hits = hits;
        ray.m_skip = n->m_who;
        float ft = 1.0f;
        ray.m_piercing = mis->m_piercing;
        ray.m_mode = 0;
        *(int *)&ray = 0x1f;
        if (GAM_RayTest(&ray)) {
            for (i = 0; i < ray.m_num; i++) {
                s_COM_COL_info_col *h = &hits[i];
                pos = V_Add(V_Mul(d, h->m_t), n->m_from);
                float dist = range * h->m_t;
                if (!h->m_through && h->m_t < ft)
                    ft = h->m_t;
                switch (h->m_type) {
                case 2:
                case 4:
                    GAM_WEAP_HitFx(&pos, &d, mis, h->m_obj);
                    break;
                case 5: {
                    back = V_Neg(n->m_dir);
                    GAM_MissileHitFx(&pos, mis, &back, ((c_COM_ColMat **)h->m_obj)[4]);
                    break;
                }
                case 3: {
                    unsigned long mat;
                    c_PHS_do *o = (c_PHS_do *)h->m_obj;
                    PHS_GetObjectWorldSpaceColItem(o, h->m_item, 0, &mat);
                    GAM_MissileHitFx(&pos, mis, &h->m_normal, (c_COM_ColMat *)mat);
                    if (!PHS_GetObjectGhostFlag(o) && !PHS_IsObjectWithZeroWeight(o)) {
                        float sp;
                        if (mis->m_speed == 0.0f)
                            sp = 400.0f;
                        else
                            sp = mis->m_speed;
                        PHS_Object_AddMomentum((c_PHS_do *)h->m_obj, &pos, &n->m_dir, &h->m_normal, mis->m_weight, sp);
                    }
                    break;
                }
                case 1:
#define HITP ((c_GAM_player *)h->m_obj)
                    if (g_10777fc4 && n->m_who && n->m_who->m_678 && g_106adef0[n->m_who->m_8][HITP->m_8] >= 0.0f) {
                        h->m_type = 0;
                        break;
                    }
                    if (g_1080d460 && HITP->m_kind == 1 && g_1020da7c == 2) {
                        h->m_type = 0;
                        break;
                    }
                    if (n->m_who && n->m_who == g_1080d458 && g_106adef0[g_1080d458->m_8][HITP->m_8] > 0.0f &&
                        !g_1080d458->Is_2d0_08_NotPositive() && g_1020da7c == 2) {
                        GAM_AiSay(HITP, 0x12, 0.3f, 1.0f, 0);
                        dist = (float)pow(mis->m_distMult, dist * 0.1f) * mis->m_damage;
                        s_GAM_PL_stat *st = HITP->m_2d0->Find(h->m_item);
                        if (HITP->m_2d0->m_health - (st ? st->m_4 : 1.0f) * dist <= 0.0f) {
                            HITP->m_c5c = *g_1080d458->m_10c;
                            g_10777d28.Die(HITP);
                        }
                    }
                    if (HITP == g_1080d458 && (g_1080d458->m_cc & 0x80)) {
                        s_GAM_msg25 msg;
                        msg.m_0d = 2;
                        msg.m_pos = g_1080d458->Get_d0();
                        msg.m_pos.z += 1.0f;
                        msg.m_who = *g_1080d458->m_10c;
                        msg.m_15 = 0x1b;
                        GNET_EXPL_AddToLaterBuffer(&msg);
                    }
                    if (g_106b4558)
                        GAM_BodyHitFx(&pos, mis->m_group, HITP);
                    break;
                }
            }
        } else
            pos = V_Add(d, n->m_from);
        if (n->m_who)
            GAM_10155c90(n, &ray);
        if (n->m_who == g_1080d458) {
            pos = V_Add(V_Mul(d, ft), n->m_from);
            GAM_100c4460(&n->m_from, &pos);
        }
        s_COM_COL_info_col *h = hits;
        for (i = 0; i < ray.m_num; i++) {
            if (h->m_t > ft)
                continue;                           // h stays here for good, also in the original
            pos = V_Add(V_Mul(d, h->m_t), n->m_from);
            if (h->m_type == 3 && !PHS_GetObjectGhostFlag((c_PHS_do *)h->m_obj)) {
                int who = n->m_who && n->m_who->m_kind == 1 ? 3 : 1;
                ((c_PHS_do *)hits[i].m_obj)->m_refs++;
                GAM_WEAP_DamageDO((c_PHS_do *)h->m_obj, &pos, &n->m_dir, mis->m_damage, who);
                if (((c_PHS_do *)hits[i].m_obj)->m_refs == 1) {
                    void *o = h->m_obj;
                    for (unsigned int j = i; j < ray.m_num; j++)
                        if (ray.m_hits[j].m_type == 3 && ray.m_hits[j].m_obj == o)
                            ray.m_hits[j].m_type = 0;
                    PHS_DO_Release((c_PHS_do *)hits[i].m_obj, 0);
                } else
                    ((c_PHS_do *)hits[i].m_obj)->m_refs--;
            }
            h++;
        }
        d3 = V_Mul(d, ft);
        end = V_Add(d3, n->m_from);
        if (n->m_send) {
            if (n->m_weap)
                GAM_100d3ee0(mis, g_10830024[n->m_weap], ray.m_from, &end, 0, 1);
            else
                GAM_100d3ee0(mis, n->m_who->EnsureWeaponDef(), ray.m_from, &end, n->m_who, 1);
        }
        if (rand() % 10 < 3)
            GAM_FlyByEffect(mis->m_group, ray.m_from, &end);
        if (n->m_who)
            GAM_PL_ShotFired(ray.m_from, &d3, n->m_who, n->m_8);
        c_GAM_player *p = n->m_who;
        c_Vector3 *from = ray.m_from;
        if (p == g_1080d458 && p)
            return 0;
        if (V_Len(d3.x, d3.y, d3.z) < 30.0f)
            return 0;
        if (V_Dist(*from, g_1077748c->GetCam()->m_pos) < 20.0f)
            return 0;
        c_Vector3 np;
        CALC_NearestPointLineSegment(&g_1077748c->GetCam()->m_pos, from, &d3, &np);
        c_Vector3 q = np;
        if (V_DistSq2(g_1077748c->GetCam()->m_pos, q) < 9.0f)
            SNDS_PlaySound(0, 0x2742, COM_SndCtrl_Create(&np, 1, 0), 1, (unsigned long)p, 0x80000c00, 0, 0);
        return 0;
    }
    switch (mis->m_specType) {
    default:
        COM_message("undefined noinstant missile spectype: %d", mis->m_specType);
        return 0;
    case 1:
        break;
    }
    if (g_10777d28.m_0 == 1)
        return 0;
    {
    c_Vector3 from;
    from = n->m_from;
    if (n->m_who == g_1080d458 && g_10778120.Get04() == 3 && g_1080365c->m_b8 > 0) {
        s_NOD *nod = BES_GetNod(g_1080365c->m_bc, "^PTC_01");
        if (nod) {
            s_GAM_matrix wm;
            c_GAM_wnode *w = (c_GAM_wnode *)nod->m_4;
            w->GetWorld(&wm);
            from = GAM_MatPos(&w->m_c);
        }
    }
    d = n->m_dir;
    d.Normalize();
    d.Scale(mis->m_speed);
    int id = *n->m_who->m_10c;
    GAM_SendHit(n->m_who->m_10c, 0x94, (char *)&id, 4, &from, 0, &d, 0, 0, 0, 1, 0);
    }
    return 0;
}
