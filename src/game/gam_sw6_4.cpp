// Player: leaving a helicopter, crawling start; quick fight set-up lists; mine highlight.
#include <windows.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gam_player.h"

#define VD(n) virtual void V##n();
#define VD10(n) VD(n##0) VD(n##1) VD(n##2) VD(n##3) VD(n##4) VD(n##5) VD(n##6) VD(n##7) VD(n##8) VD(n##9)
struct s_GAM_camP { c_Vector3 m_0; float m_c; int _10[3]; float m_1c; int _20[8]; };
class c_GAM_iface;
class c_GAM_drvQ {
public:
    VD10(0) VD10(1)
    VD(20) VD(21) VD(22) VD(23) VD(24) VD(25) VD(26) VD(27)
    virtual s_GAM_camP *GetCam();  // +0x70
    VD(29)
    VD10(3) VD10(4) VD10(5) VD10(6) VD10(7) VD10(8) VD10(9)
    VD(100)
    virtual int LoadTex(char *name, int a, int b);  // +0x194
};
extern c_GAM_iface *g_1077748c;
#define DRV ((c_GAM_drvQ *)g_1077748c)
#define PF(T, o) (*(T *)((char *)this + (o)))
#define PP(T, p, o) (*(T *)((char *)(p) + (o)))
#define SIDE_REL(a, b) (((float (*)[10])&g_106adef0)[a][b])

inline void V_AddP(c_Vector3 *r, c_Vector3 *a, c_Vector3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}
inline void V_IncP(c_Vector3 *r, c_Vector3 v)
{
    r->x += v.x;
    r->y = v.y + r->y;
    r->z = v.z + r->z;
}
inline void V_MulP(c_Vector3 *r, c_Vector3 *a, float f)
{
    r->x = a->x * f;
    r->y = a->y * f;
    r->z = a->z * f;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
struct s_GAM_matP { float m[4][4]; };
class c_GAM_nodeP {
public:
    void GetWorld(s_GAM_matP *m);                   // 0x10032ee0
    int _00[3];
    s_GAM_matP m_c;
};
struct s_GAM_nodP { int m_0; c_GAM_nodeP *m_4; };
inline c_Vector3 GAM_MatMulP(c_Vector3 v, s_GAM_matP *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
inline c_Vector3 GAM_NodPointP(c_GAM_nodeP *n, c_Vector3 v)
{
    s_GAM_matP m;
    n->GetWorld(&m);
    return GAM_MatMulP(v, &n->m_c);
}
void GAM_MatMulC(c_Vector3 *out, c_Vector3 *v, s_GAM_matP *m); // 0x1004e0f0

struct s_GAM_b08 { int _00[48]; float m_c0; };
struct s_GAM_seatP {
    int m_0;
    int _04;
    int m_8;
    int _0c;
    int m_10;
    int _14[2];
    c_Vector3 m_1c;
    int _28[8];
    float m_48, m_4c, m_50, m_54;
    int _58[7];
    s_GAM_anim *m_74;
    int _78[10];
    class c_GAM_vehP *m_a0;
};
struct s_GAM_animL {
    float Len() { return (float)(m_data->m_frames - 1) / m_data->m_fps; }
    s_GAM_animData *m_data;
};
#define ANIM_LEN(a) ((s_GAM_animL *)(a))->Len()
class c_GAM_vehP {
public:
    void Enter(int id);                             // 0x101cf700
    void Clear();                                   // 0x101cf730
};
// Player fields not in gam_player.h.
struct s_GAM_shake { int m_0; unsigned int m_4; float m_8, m_c, m_10, m_14, m_18; };
struct s_GAM_plX {
    int _000[0x8];
    int m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    int _034[0x133];
    int m_500;
    int m_504[4];
    float m_514[4];
    int _524[0x45];
    int m_638;
    int _63c[0x13];
    int m_688;
    float m_68c;
    int m_690;
    c_GAM_player * m_694;
    int _698[0x42];
    unsigned int m_7a0;
    s_GAM_shake m_7a4[5];
    int _830[0xd];
    float m_864;
    int _868[0x94];
    float m_ab8;
    int _abc[0x11];
    int m_b00;
    int m_b04;
};
#define PX ((s_GAM_plX *)this)
class c_GAM_plP : public c_GAM_player {
public:
    int GetCamera(s_GAM_camP *c);                   // 0x1017c3e0
    void SeeTick(float dt);                         // 0x1017b800
    int LeaveSeat();                                // 0x1017cf20
    int LeaveSeatTo(c_Vector3 *pos);                // 0x1017d070
    void EnterHeli(s_GAM_nodP **h, s_GAM_seatP *s, int a); // 0x1017d1d0
    void EnterCar(s_GAM_nodP **h, s_GAM_seatP *s);  // 0x1017cc80
    void LeaveAny();                                // 0x1017cb00
    void Func_1017d320(int a, int b);               // 0x1017d320
    int Func_1017d680(int a, int b, int c);         // 0x1017d680
    void Func_10181510(int a, int b, int c, int d); // 0x10181510
    c_Vector3 GetAimPos(int a);                     // 0x1018bd00
    void SetWeapons(unsigned char *ids);            // 0x10176bf0
    void DeadTick(float dt);                        // 0x1017f090
    void SetAction(int type, int net);              // 0x1017f6b0
    void UpdateSoundArea(c_Vector3 *prev);          // 0x10177b60
    int GetFreePosAround(c_Vector3 *pos, c_Vector3 *out); // 0x1017c600
    void FindAimed();                               // 0x101790c0
    int LeaveHeli(int now, c_Vector3 *pos);         // 0x1017d320
    void Shout(int id, unsigned int num, float a, float b, float c); // 0x1017ba70
    void LookAtSpeaker(int id);                     // 0x1017bd20
    void FindNear(c_GAM_player **list, unsigned int *count, float dist, float ang); // 0x1017af90
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void RecoilTick(float dt);                      // 0x101728b0
    void ChangeNetWeap(unsigned int id);            // 0x1018e570
    int Knock(s_sphere *s);                         // 0x10188880
    void StartSneak(c_Vector3 *pos, float ang, int keep); // 0x1017d680
    c_Vector3 NeckPosI()
    {
        c_Vector3 r;
        if (!SKE_GetBoneEndLoc(m_iske->m_skelet, 0xb, &r))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        return r;
    }
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930

    c_Vector3 ViewPosI()
    {
        if (m_14)
            return m_34;
        c_Vector3 p = m_d0;
        float t = m_phaseTime;
        V_IncP(&p, GetViewOffset(t, 1));
        return p;
    }
    int PhaseI()
    {
        if (m_phaseTime == 2.0f)
            return 2;
        if (m_phaseTime >= 1.0f)
            return 1;
        return 0;
    }
    void EndSneak()
    {
        if (m_sneak) {
            c_Vector3 v;
            COM_SNEAK_GetLookVector(m_sneak, &v);
            float a = -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
            m_f4 += a;
            COM_SNEAK_Release(m_sneak);
            m_sneak = 0;
        }
        EndSph();
    }
    void EndSph()
    {
        if (m_sphdo) {
            COM_COL_SphDO_Remove((s_COM_COL_sphdo *)m_sphdo);
            if (m_sphdo->m_38)
                HeapFree(g_heap, 0, m_sphdo->m_38);
            if (m_sphdo) {
                HeapFree(g_heap, 0, m_sphdo);
                m_sphdo = 0;
            }
        }
    }
    void Stand(c_Vector3 p)
    {
        m_d0 = p;
        m_14 = 0;
        memset(&m_dc, 0, sizeof(m_dc));
        m_dc.z = -1.0f;
        PP(c_Vector3, m_colObj, 0xc) = p;
        m_phase = 0;
        m_phaseTime = 0;
        SphDO_Add();
    }
    void RemoveWeaponI(c_GAM_weapon *w)
    {
        for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
            if (m_weapons[i] == w) {
                if (m_curWeapon == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_curWeapon = NULL;
                    m_curWeaponId = 0;
                }
                if (m_weapons[i]) {
                    m_weapons[i]->Release();
                    m_weapons[i] = NULL;
                }
                m_weaponIds[i] = 0;
                return;
            }
        }
    }
    void SetWeaponI(int slot, int id, int arg)
    {
        if (m_weapons[slot])
            RemoveWeaponI(m_weapons[slot]);
        m_weaponIds[slot] = id;
        m_weapons[slot] = GAM_WEAP_Create(this, id, arg);
        if (m_weapons[slot] && m_weapons[slot]->m_def->m_84 < 1.0f)
            m_weapons[slot]->m_def->m_84 = 2.0f;
    }
};


float SC_NOD_GetWorldRotZ(s_GAM_nodP *n);                  // 0x101be9c0

static __forceinline c_Vector3 GAM_MatrixPoint(c_GAM_nodeP *n, c_Vector3 v)
{
    s_GAM_matP world;
    n->GetWorld(&world);

    s_GAM_matP *m = &n->m_c;
    c_Vector3 r;
    float x = v.x;
    float y = v.y;
    float z = v.z;

    if (!m)
        return v;

    float w = 1.0f / (y * m->m[1][3] + x * m->m[0][3]
                    + z * m->m[2][3] + m->m[3][3]);
    r.x = (y * m->m[1][0] + x * m->m[0][0]
         + z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (y * m->m[1][1] + x * m->m[0][1]
         + z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (y * m->m[1][2] + x * m->m[0][2]
         + z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}

// STUB: GAME 0x1017d320 operand order in the matrix transform
int c_GAM_plP::LeaveHeli(int now, c_Vector3 *pos)
{
    s_GAM_seatP *s = (s_GAM_seatP *)m_1c;
    if (!now && m_04 == 3) {
        PX->m_20 = 2;
        PX->m_24 = 0.0f;
        PX->m_28 = ANIM_LEN(PP(s_GAM_anim *, s, 0x78));
        return 1;
    }

    s_GAM_nodP **h = (s_GAM_nodP **)m_18;
    c_Vector3 p;
    if (pos)
        p = *pos;
    else {
        p = GAM_MatrixPoint((*h)->m_4, s->m_1c);
        m_100 = m_104 = m_fc = SC_NOD_GetWorldRotZ(*h) + PP(float, s, 0x70);
    }

    Stand(p);
    s->m_0 = 0;
    if (s->m_a0)
        s->m_a0->Clear();

    int zero = 0;
    PX->m_504[0] = zero;
    PX->m_504[1] = zero;
    PX->m_504[2] = zero;
    PX->m_504[3] = zero;
    float one = 1.0f;
    PX->m_514[0] = one;
    PX->m_514[1] = one;
    PX->m_514[2] = one;
    PX->m_514[3] = one;
    PX->m_500 = 1;
    return 1;
}

// STUB: GAME 0x1017d680 scratch register rotation after the radius load
void c_GAM_plP::StartSneak(c_Vector3 *pos, float ang, int keep)
{
    c_Vector3 p, v;
    float lim[6];
    s_sphere sph[3];
    float a;
    if (m_sneak)
        return;
    lim[0] = 1.5707964f;
    lim[1] = 2.3561945f;
    lim[2] = 0.15707964f;
    lim[3] = 0.15707964f;
    lim[4] = 0.15707964f;
    lim[5] = 0.15707964f;
    sph[0] = *GetSphere(0, 0);
    sph[0].pos.z = 0.0f;
    sph[1] = sph[0];
    sph[1].pos.z = sph[0].radius * 2.0f;
    sph[2] = sph[1];
    if (pos) {
        p = *pos;
        a = ang;
    } else {
        p = m_d0;
        a = m_fc;
    }
    p.z += GetSphere(0, 0)->radius;
    p.z += 0.01f;
    m_sneak = COM_SNEAK_Create(sph, lim, &p, -COM_hlp_SetZero2Pi(a), m_sphdo, 80.0f, 0);
    if (m_sneak && !keep) {
        COM_SNEAK_GetLookVector(m_sneak, &v);
        m_f4 -= -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
    }
}

class c_GAM_drpPair {
public:
    void Free();                                    // 0x101d2970
    void FreeI()
    {
        if (m_0) {
            HeapFree(g_heap, 0, m_0);
            m_0 = 0;
        }
        if (m_4) {
            HeapFree(g_heap, 0, m_4);
            m_4 = 0;
        }
    }
    void *m_0;
    void *m_4;
};
struct s_QF_ally { void *m_0; void *m_4; int _08[11]; unsigned int m_34; c_GAM_drpPair m_38[8]; };
struct s_QF_sol { int m_0; void *m_4; unsigned int m_8; c_GAM_drpPair m_c[6]; };
struct s_QF_rec { int _00[2]; s_QF_sol m_8[6]; int _170[0x1d]; };
struct s_QF_side { int _00[0x73]; s_QF_ally m_1cc[6]; int _49c[2]; s_QF_rec m_4a4[8]; };
struct s_QF_way { int _00[3]; void *m_c; void *m_10; int _14[0x40]; };
struct s_QF_set { c_GAM_plP **m_0; int m_4; float m_8; };
class c_GAM_QF {
public:
    void Clear();                                   // 0x101d1fc0
    void Tick(float dt);                            // 0x101d2380
    int m_0;
    int m_4;
    s_QF_side m_8[2];
    int m_2790;
    s_QF_way m_2794[32];
    unsigned int m_4a14;
    s_QF_set m_4a18[64];
    float m_4d18;
    int _4d1c[2];
};
#define FREE(p) if (p) { HeapFree(g_heap, 0, p); p = 0; }

// FUNCTION: GAME 0x101d1fc0
void c_GAM_QF::Clear()
{
    unsigned int k;
    for (int s = 0; s < 2; s++) {
        int i;
        s_QF_side *q = &m_8[s];
        for (i = 0; i < 6; i++) {
            s_QF_ally *a = &q->m_1cc[i];
            FREE(a->m_0)
            for (k = 0; k < a->m_34; k++)
                a->m_38[k].FreeI();
            FREE(a->m_4)
            a->m_34 = 0;
        }
        for (i = 0; i < 8; i++)
            for (int j = 0; j < 6; j++) {
                s_QF_sol *a = &q->m_4a4[i].m_8[j];
                FREE(a->m_4)
                for (k = 0; k < a->m_8; k++)
                    a->m_c[k].Free();
                a->m_8 = 0;
            }
    }
    for (int w = 0; w < 32; w++) {
        FREE(m_2794[w].m_c)
        FREE(m_2794[w].m_10)
    }
    m_2790 = 0;
    memset(this, 0, sizeof(*this));
}

extern float g_1082dfec;
extern int g_1082df90;
extern int g_1082df94;
extern int g_1082dff0;
class c_GAM_deadP { public: int IsDead(); /* 0x1018cc80 */ };

// STUB: GAME 0x101d2380 counter and pointer registers swapped
void c_GAM_QF::Tick(float dt)
{
    unsigned int i;
    if (g_10777d2c != 7)
        return;
    if (g_1082dfec > 0.0f) {
        g_1082dfec -= dt;
        if (g_1082dfec <= 0.0f) {
            g_1082df90++;
            if (g_1082dff0) {
                g_1082df94++;
                g_1082dff0 = 0;
            }
        }
    }
    for (i = 0; i < m_4a14; i++) {
        c_GAM_plP *p = PP(c_GAM_plP *, m_4a18[i].m_0, 0xf4);
        if (p && p->m_000 == 1) {
            p->SetC8Flag(m_4 == p->m_08, 0x8000);
            p->m_678->m_20c = 0;
            switch (m_4a18[i].m_4) {
            case 1:
                p->m_678->m_c70 = 1;
                break;
            case 2:
                p->m_678->m_20c = 1;
                break;
            }
            PP(float, p->m_678, 0xb58) = m_4a18[i].m_8;
            m_4a14--;
            m_4a18[i] = m_4a18[m_4a14];
            i--;
        }
    }
    m_4d18 += dt;
    if (m_4d18 > 5.0f) {
        m_4d18 = 0.0f;
        if (g_curPlayer && !((c_GAM_deadP *)g_curPlayer)->IsDead()) {
            for (i = 0; i < g_plList.m_count; i++)
                if (g_plList.m_players[i]->m_08 != g_curPlayer->m_08 && !((c_GAM_deadP *)g_plList.m_players[i])->IsDead())
                    break;
            if (i == g_plList.m_count)
                g_10777d28.Func_10136670(0);
        }
    }
}

struct s_GAM_blk14 { float m_0, m_4, m_8, m_c, m_10; };
class c_GAM_scrT { public: int _00[9]; s_GAM_blk14 *m_24; };
struct s_GAM_treeT { int _00[26]; unsigned int m_68; s_GAM_treeT **m_6c; int _70[3]; int m_7c; c_GAM_scrT *m_80; };
void GAM_Tree101d1d90(s_GAM_treeT *t, s_GAM_blk14 *b); // 0x101d1d90
extern unsigned char g_107c0f44;
class c_GAM_trapD {
public:
    void Draw(int id, c_Vector3 *cam);              // 0x101d1e00
    int _00[4];
    int m_10;
    int _14;
    c_Vector3 m_18;
    int _24[10];
    s_NOD *m_4c[2];
};

// FUNCTION: GAME 0x101d1e00
void c_GAM_trapD::Draw(int id, c_Vector3 *cam)
{
    s_GAM_treeT *t = (s_GAM_treeT *)m_4c[1];
    if (t) {
        s_GAM_blk14 b;
        b.m_4 = b.m_0 = 0.15f;
        b.m_8 = b.m_c = b.m_10 = 0.0f;
        if (id == m_10 && !(g_107c0f44 & 0x40)) {
            float d = V_Dist(*cam, m_18);
            if (d < 3.0f)
                d = 0.0f;
            else
                d -= 3.0f;
            d *= 0.125f;
            if (d > 1.0f)
                d = 1.0f;
            float u = 1.0f - d;
            s_GAM_blk14 c;
            c.m_0 = 0.0f;
            c.m_4 = 0.0f;
            c.m_8 = 0.0f;
            c.m_c = 0.2f;
            c.m_10 = 0.6f;
            b.m_0 = d * b.m_0 + u * c.m_0;
            b.m_4 = d * b.m_4 + u * c.m_4;
            b.m_8 = d * b.m_8 + u * c.m_8;
            b.m_c = d * b.m_c + u * c.m_c;
            b.m_10 = d * b.m_10 + u * c.m_10;
        }
        if (t->m_7c == 1) {
            c_GAM_scrT *s = t->m_80;
            if (s) {
                if (!s->m_24)
                    s->m_24 = (s_GAM_blk14 *)HeapAlloc(g_heap, 0, sizeof(s_GAM_blk14));
                *s->m_24 = b;
            }
        }
        for (unsigned int i = 0; i < t->m_68; i++)
            GAM_Tree101d1d90(t->m_6c[i], &b);
    }
    for (int j = 0; j < 2; j++)
        if (m_4c[j])
            BES_RenderNOD(m_4c[j], 0xcffadc);
}
