// Player: camera, vehicle seats, view position, weapon sets, sound areas, free position search.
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
struct s_GAM_plX {
    int _000[0x8];
    int m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    int _034[0x9];
    float m_58;
    float m_5c;
    int m_60;
    int _064[0x4];
    float m_74;
    float m_78;
    int _07c[0x1f];
    float m_f8;
    int _0fc[0x14f];
    int m_638;
    int _63c[0x10];
    float m_67c;
    int m_680;
    float m_684;
    int _688[0x7b];
    int m_874;
    int _878[0xa5];
    int m_b0c;
    int _b10[0x4];
    float m_b20;
    float m_b24;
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

// FUNCTION: GAME 0x1017c3e0
int c_GAM_plP::GetCamera(s_GAM_camP *c)
{
    if (!PX->m_60 && !PX->m_b0c)
        return 0;
    c_Vector3 a, b, s, p;
    SKE_GetBoneEndLoc(m_iske->m_skelet, 0x17, &a);
    SKE_GetBoneEndLoc(m_iske->m_skelet, 0x18, &b);
    V_AddP(&s, &a, &b);
    V_MulP(&p, &s, 0.5f);
    *c = *DRV->GetCam();
    c->m_0 = p;
    c->m_c = 1.3089969f;
    if (PX->m_60)
        COM_I3DCamera_DirUp_From_RXYZ((I3D_CameraProp *)c, PX->m_78, 0.0f, -PX->m_74);
    else
        COM_I3DCamera_DirUp_From_RXYZ((I3D_CameraProp *)c, PX->m_b20, 0.0f, 3.1415927f - PF(s_GAM_b08 *, 0xb08)->m_c0 - PX->m_b24);
    return 1;
}

extern float g_106c90ec;
extern float g_106c90e8;

// FUNCTION: GAME 0x1017b800
void c_GAM_plP::SeeTick(float dt)
{
    float d = 10.0f / (V_Dist(m_d0, DRV->GetCam()->m_0) * DRV->GetCam()->m_1c);
    float a = (float)fabs(COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(m_fc), COM_hlp_SetZero2Pi(PX->m_684))) / dt;
    PX->m_684 = m_fc;
    if (g_curPlayer && SIDE_REL(m_08, g_curPlayer->m_08) < 0.0f)
        a = (a + 2.0f) * g_106c90ec;
    else
        a = (a + 2.0f) * g_106c90e8;
    PX->m_67c -= a * d * dt;
    if (PX->m_67c < 0.0f) {
        PX->m_67c = 1.0f;
        PX->m_680 = 0;
    } else
        PX->m_680 = 1;
}

// FUNCTION: GAME 0x1017cf20
int c_GAM_plP::LeaveSeat()
{
    Stand(GAM_NodPointP((*(s_GAM_nodP **)m_18)->m_4, ((s_GAM_seatP *)m_1c)->m_1c));
    ((s_GAM_seatP *)m_1c)->m_0 = 0;
    return 1;
}

// FUNCTION: GAME 0x1017d070
int c_GAM_plP::LeaveSeatTo(c_Vector3 *pos)
{
    c_Vector3 p;
    if (pos)
        p = *pos;
    else
        p = GAM_NodPointP((*(s_GAM_nodP **)m_18)->m_4, ((s_GAM_seatP *)m_1c)->m_1c);
    Stand(p);
    ((s_GAM_seatP *)m_1c)->m_0 = 0;
    return 1;
}

// FUNCTION: GAME 0x1017d1d0
void c_GAM_plP::EnterHeli(s_GAM_nodP **h, s_GAM_seatP *s, int a)
{
    m_14 = 3;
    PF(s_GAM_nodP **, 0x18) = h;
    PF(s_GAM_seatP *, 0x1c) = s;
    if (s->m_a0)
        s->m_a0->Enter(m_10c->m_00);
    if (!a && m_04 == 3) {
        PX->m_20 = 0;
        PX->m_24 = 0.0f;
        PX->m_28 = ANIM_LEN(s->m_74);
    } else {
        PX->m_20 = 1;
        PX->m_24 = 0.0f;
        PX->m_28 = 0.0f;
    }
    PX->m_2c = (s->m_4c + s->m_48) * 0.5f;
    PX->m_30 = (s->m_54 + s->m_50) * 0.5f;
    EndSneak();
    s->m_0 = 1;
    s->m_8 = m_04 == 3;
}

// FUNCTION: GAME 0x1017cc80
void c_GAM_plP::EnterCar(s_GAM_nodP **h, s_GAM_seatP *s)
{
    m_14 = 1;
    PF(s_GAM_nodP **, 0x18) = h;
    PF(s_GAM_seatP *, 0x1c) = s;
    if (this == g_curPlayer && s->m_10 == 1)
        SNDS_PlaySound(0, 0x81e, COM_SndCtrl_Create(0, 0xe, 0), 0xe, 0, 0x80007700, 0, 0);
    PX->m_2c = (s->m_4c + s->m_48) * 0.5f;
    PX->m_30 = (s->m_54 + s->m_50) * 0.5f;
    PX->m_58 = PX->m_5c = FLT_MAX;
    m_f4 = 0.0f;
    PX->m_f8 = 0.0f;
    m_104 = m_100 = m_fc;
    EndSneak();
    s->m_0 = 1;
    s->m_8 = m_04 == 3;
    Func_10181510(0, 0, 0, 0);
}

static __forceinline c_Vector3 ViewPos(c_GAM_player *pl, int a)
{
    if (pl->m_14)
        return pl->m_34;
    c_Vector3 p = pl->m_d0;
    if (a)
        p += pl->GetViewOffset(0, 0);
    else {
        float t = pl->m_phaseTime;
        p += pl->GetViewOffset(t, 1);
    }
    return p;
}

// FUNCTION: GAME 0x1018bd00
c_Vector3 c_GAM_plP::GetAimPos(int a)
{
    c_Vector3 r;
    if (a) {
        r = m_d0;
        switch (PhaseI()) {
        case 0:
            r.z += 0.8f;
            break;
        case 1:
            r.z += 0.2f;
            break;
        case 2:
            r.z += 0.1f;
            break;
        }
    } else {
        r = ViewPos(this, 0);
        r.z += 0.2f;
    }
    return r;
}

// FUNCTION: GAME 0x1018ee40
int GAM_PL_IsNearLine(c_Vector3 *a, c_Vector3 *b, float r, c_GAM_player *skip)
{
    r = r * r;
    c_Vector3 d = *b - *a;
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *p = g_plList.m_players[i];
        if (p->m_000 != 1 || p == skip)
            continue;
        c_Vector3 o;
        c_Vector3 *q = &p->m_d0;
        CALC_NearestPointLineSegment(q, a, &d, &o);
        float x = q->x - o.x;
        float y = q->y - o.y;
        if (x * x + y * y < r)
            return 1;
        if (p->m_678 && PP(int, p->m_678, 0xe1c) == 2 && V_DistSq(PP(c_Vector3, p->m_678, 0xe20), *b) < 1.0f)
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1018f850
void GAM_PL_ResetWeapons()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_plP *p = (c_GAM_plP *)g_plList.m_players[i];
        for (int j = 0; j < GAM_PL_WEAPONS; j++)
            if (p->m_weaponIds[j])
                p->SetWeaponI(j, p->m_weaponIds[j], 0);
        p->SelectWeapon(2);
    }
}

// FUNCTION: GAME 0x10176bf0
void c_GAM_plP::SetWeapons(unsigned char *ids)
{
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++)
        if (m_weaponIds[i] != ids[i]) {
            if (m_weapons[i])
                RemoveWeaponI(m_weapons[i]);
            m_weaponIds[i] = ids[i];
            SetWeaponI(i, m_weaponIds[i], 0);
        }
}

struct s_GAM_animP { float m_0; s_GAM_anim *m_4; void *m_8; };
extern s_GAM_animP *g_10804014[][1005];
extern s_GAM_animP *g_10804d84;

// FUNCTION: GAME 0x1017f090
void c_GAM_plP::DeadTick(float dt)
{
    if (m_a78 != 0.0f) {
        if (m_a78 == 100.0f) {
            unsigned int ph = PhaseI();
            m_phase = 0;
            m_phaseTime = (float)ph;
            if (m_phaseTime == 2.0f)
                Func_1017d680(0, 0, 0);
            else
                SphDO_Add();
            m_a78 = ANIM_LEN(g_10804d84->m_4);
        } else if (m_a78 < 0.0f) {
            m_a78 += dt;
            if (m_a78 >= 0.0f)
                m_a78 = 100.0f;
        } else {
            m_a78 -= dt;
            if (m_a78 <= 0.0f) {
                m_a78 = 0.0f;
                m_000 = 1;
                PX->m_638 = 0;
            }
        }
    }
}

extern int g_107cfc58;
void GAM_AiSpeak(c_GAM_player *b, int id, float t, float a, int c); // 0x101c1fa0
int GAM_10164b10(int to, char v);                   // 0x10164b10

// FUNCTION: GAME 0x1017f6b0
void c_GAM_plP::SetAction(int type, int net)
{
    PF(s_GAM_1017f7e0, 0xacc).Set(type);
    switch (type) {
    case 1:
        if (g_107cfc58 || g_10777d28.m_00 != 1) {
            for (unsigned int i = 0; i < g_plList.m_count; i++) {
                c_GAM_player *p = g_plList.m_players[i];
                if (p != this && p->m_000 == 1 && !(SIDE_REL(m_08, p->m_08) < 0.0f) && V_DistSq(m_d0, p->m_d0) < 625.0f) {
                    GAM_AiSpeak(this, 0xf, 0.1f, 0.1f, 0x20);
                    break;
                }
            }
        }
        break;
    }
    if (net && g_10777d28.m_00 == 1)
        GAM_10164b10(m_10c->m_00, type);
}

// FUNCTION: GAME 0x10177b60
void c_GAM_plP::UpdateSoundArea(c_Vector3 *prev)
{
    int e2;
    s_COM_sareas_info *si = &PF(s_COM_sareas_info, 0x66c);
    if (m_sareaBlend == 0.0f) {
        m_sarea = COM_WAY_FindSndSw(&m_d0);
        m_sarea2 = 0;
        m_sareaBlend = 1.0f;
    } else {
        c_Vector3 off, a, b;
        off = GetViewOffset(0.0f, 0);
        a = *prev + off;
        b = m_d0 + off;
        if (!COM_SndSw_List_GetChangeEnvId(&a, &b, si))
            return;
    }
    if (m_04 == 1) {
        int e = PP(int, COM_SAREA_Get(m_sarea), 0x24);
        if (m_sareaBlend != 1.0f)
            e2 = PP(int, COM_SAREA_Get(m_sarea2), 0x24);
        SNDS_SetEnvironment(e, e2, m_sareaBlend);
    }
}

extern c_Vector3 g_1080bdc0[8];

// FUNCTION: GAME 0x1017c600
int c_GAM_plP::GetFreePosAround(c_Vector3 *pos, c_Vector3 *out)
{
    int had = m_sphdo != 0;
    c_Vector3 *q = &m_d0;
    c_Vector3 save = *q;
    SphDO_Add();
    c_Vector3 p = *pos;
    unsigned int n = 0;
    *q = p;
    Func_101725c0();
    while (COM_COL_SphDO_CollideStatic((s_COM_COL_sphdo *)m_sphdo, 7)) {
        p = g_1080bdc0[n & 7] * (2.0f * ((float)(n >> 3) + 1.0f));
        p += *pos;
        n++;
        if (0x20 == n) {
            COM_message("c_GAM_player::GetFreePosAround() failed");
            *out = *pos;
            return 1;
        }
        *q = p;
        Func_101725c0();
    }
    *pos = p;
    *q = save;
    if (!had)
        EndSph();
    *out = p;
    return 1;
}

struct s_GAM_rayHit { float m_0; unsigned char m_4; int m_8; int _0c[5]; };
struct s_GAM_ray {
    int m_0;
    c_Vector3 *m_4;
    c_Vector3 *m_8;
    c_GAM_player *m_c;
    int _10;
    int m_14;
    int m_18;
    int m_1c;
    s_GAM_rayHit *m_20;
    unsigned int m_24;
};
int GAM_RayTest(s_GAM_ray *r);                      // 0x101ccbb0

// FUNCTION: GAME 0x101790c0
void c_GAM_plP::FindAimed()
{
    if (m_curWeapon) {
        if (m_6c8 || PP(float, m_curWeapon, 0x40) > 0.0f ||
            (!m_curWeapon->m_def->m_type && (PP(float, m_curWeapon, 0x4c) > 0.0f || PP(float, m_curWeapon, 0x24) < 1.0f))) {
            PX->m_874 = 0;
            return;
        }
    }
    int sel;
    c_Vector3 d;
    s_GAM_ray r;
    s_GAM_rayHit hit[32];
    GetDir(&d, 0, 0);
    d.x *= 3.0f;
    d.y *= 3.0f;
    d.z *= 3.0f;
    sel = 0;
    r.m_4 = &DRV->GetCam()->m_0;
    r.m_8 = &d;
    r.m_1c = 32;
    r.m_20 = hit;
    r.m_c = this;
    r.m_14 = 0;
    r.m_18 = 1;
    r.m_0 = 0x1f;
    if (GAM_RayTest(&r)) {
        float best = FLT_MAX;
        for (unsigned int i = 0; i < r.m_24; i++) {
            switch (hit[i].m_4) {
            case 1:
                if (hit[i].m_0 < best) {
                    best = hit[i].m_0;
                    if (PP(int, hit[i].m_8, 0x878))
                        sel = hit[i].m_8;
                }
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                if (hit[i].m_0 < best) {
                    sel = 0;
                    best = hit[i].m_0;
                }
                break;
            }
        }
    }
    PX->m_874 = sel;
}

class c_GAM_poseP {
public:
    int GetPose(float *a, float *b);                // 0x1017df30
    int _00[2];
    void *m_8;
    int _0c[14];
    float m_44;
};

// FUNCTION: GAME 0x1017df30
int c_GAM_poseP::GetPose(float *a, float *b)
{
    if (m_44 == FLT_MAX) {
        ((int *)a)[0] = 0;
        b[0] = 1.0f;
        return 1;
    }
    unsigned int i, j;
    float x = COM_hlp_SetZero2Pi(m_44 - 0.3926991f);
    if (x <= 5.8904862f && x >= 0.3926991f) {
        i = 2 - (int)((x - 0.39269907865673304) * -1.2732395545981432);
        if (i > 8)
            i = 8;
    } else
        i = 1;
    j = i < 8 ? i + 1 : 1;
    x = m_44;
    x = COM_hlp_SetZero2Pi(x) - COM_hlp_SetZero2Pi((float)(i - 1) * 0.7853982f);
    if (x <= -3.1415927f)
        x += 6.2831853f;
    if (x > 3.1415927f)
        x -= 6.2831853f;
    x = (float)fabs(x) * 1.2732395f;
    ((int *)a)[0] = i;
    ((int *)a)[1] = j;
    if (i == PP(unsigned int, m_8, 0x60))
        ((int *)a)[0] = 10;
    b[1] = x;
    b[0] = 1.0f;
    return 2;
}

class c_GAM_specAnim {
public:
    void Release()
    {
        if (m_0) {
            HeapFree(g_heap, 0, m_0);
            m_0 = 0;
        }
        if (m_4) {
            ISKE_Release_c_AnimData(m_4);
            m_4 = 0;
        }
        if (m_c) {
            m_c->Destroy(1);
            m_c = 0;
        }
        m_8 = 0;
    }
    char *m_0;
    c_ske_stream *m_4;
    int m_8;
    c_GAM_1017f040_obj *m_c;
};
class c_GAM_specAnims {
public:
    void InitSa(int slot, char *name);              // 0x1017ec30
    c_GAM_specAnim m_0[1];
};

// FUNCTION: GAME 0x1017ec30
void c_GAM_specAnims::InitSa(int slot, char *name)
{
    char buf[256];
    sprintf(buf, "%s%s", "G\\CHARACTERS\\Anims\\specmove\\", name);
    if (BF_FileExist(buf)) {
        m_0[slot].Release();
        c_GAM_specAnim *s = &m_0[slot];
        s->m_4 = SKE_LoadAnimData(buf);
        s->m_0 = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
        strcpy(s->m_0, name);
        COM_TXT_CutFilenameExtension(buf);
        strcat(buf, ".sto");
        if (BF_FileExist(buf)) {
            s->m_c = (c_GAM_1017f040_obj *)HeapAlloc(g_heap, 0, 8);
            memset(s->m_c, 0, 8);
            s->m_c->Load(buf);
            s->m_c->Func_10085fc0();
        }
    } else
        COM_message("s_GAM_PL_SpecAnims::InitSa(): %s not found", buf);
}

class c_GAM_plRel { public: void Release(); /* 0x1016fc10 */ };
class c_GAM_nodLst {
public:
    void Release();                                 // 0x1016ead0
    void *AddNod(char *name, int noInit);           // 0x1016ebb0
    void *AddSeq(char *name, int noInit);           // 0x1016ed10
    s_NOD *FindNod(char *n)
    {
        for (unsigned int i = 0; i < m_0; i++)
            if (COM_TXT_strings_same(n, m_4[i]))
                return BES_NOD_Duplicate(m_8[i], 0, 0, 0);
        return 0;
    }
    void *FindSeq(char *n)
    {
        for (unsigned int i = 0; i < m_c; i++)
            if (COM_TXT_strings_same(n, m_10[i])) {
                EQP_AddRef(m_14[i]);
                return m_14[i];
            }
        return 0;
    }
    unsigned int m_0;
    char **m_4;
    s_NOD **m_8;
    unsigned int m_c;
    char **m_10;
    void **m_14;
};
extern c_GAM_nodLst g_1080c758;
extern s_GAM_eqpModels g_10803b68;
extern void *g_108029e0;
extern int g_1080bdb8;
extern int g_1080bdbc;
extern int g_1080d46c;

// FUNCTION: GAME 0x1018e710
int GAM_PL_LIST_ReleasePlayers()
{
    c_GAM_player *tmp[64];
    unsigned int i;
    LG(3, "c_GAM_PL_LIST::ReleasePlayers()");
    unsigned int n = g_plList.m_count;
    for (i = 0; i < n; i++)
        tmp[i] = g_plList.m_players[i];
    for (i = 0; i < n; i++)
        ((c_GAM_plRel *)tmp[i])->Release();
    g_108029e0 = HeapAlloc(g_heap, 0, 0x13880);
    g_1080bdb8 = DRV->LoadTex("dev\\tex\\stin64.tga", 5, 0);
    g_1080bdbc = DRV->LoadTex("dev\\tex\\stin_circle.tga", 5, 0);
    for (i = 0; i < g_10803b68.m_count; i++) {
        XBES_Remove_Scene(g_10803b68.m_items[i]->m_nod);
        BES_ReleaseNOD(g_10803b68.m_items[i]->m_nod);
        if (g_10803b68.m_items[i]->m_xdata)
            COM_MSHDEF_XDataRelease(g_10803b68.m_items[i]->m_xdata);
        if (g_10803b68.m_items[i]) {
            HeapFree(g_heap, 0, g_10803b68.m_items[i]);
            g_10803b68.m_items[i] = 0;
        }
    }
    g_10803b68.m_count = 0;
    g_1080c758.Release();
    COM_SDW_Init();
    FILE *f = fopen("neterik", "rb");
    if (f) {
        g_1080d46c = 1;
        fclose(f);
    }
    return 1;
}

// FUNCTION: GAME 0x1016ee70
int GAM_AddAttObj(c_ISKE *iske, char *bes, char *eqp, int load, s_NOD **outNod, void **outEqp, int x)
{
    s_NOD *nod;
    char nb[256];
    char ne[256];
    strcpy(nb, bes);
    COM_TXT_ConvertToSmallCaseString(nb);
    strcpy(ne, eqp);
    COM_TXT_ConvertToSmallCaseString(ne);
    nod = g_1080c758.FindNod(nb);
    void *seq = g_1080c758.FindSeq(ne);
    if (!nod) {
        if (!load && !BF_FileExist(bes)) {
            goto noNod;
        }
        nod = (s_NOD *)g_1080c758.AddNod(nb, 0);
    }
    if (!seq) {
        if (!load && !BF_FileExist(eqp)) {
            if (nod)
                BES_ReleaseNOD(nod);
        noNod:
            if (seq)
                EQP_Release(seq);
            return 0;
            return 0;
        }
        seq = g_1080c758.AddSeq(ne, 0);
    }
    if (outNod)
        *outNod = nod;
    if (outEqp)
        *outEqp = seq;
    ISKE_AddAttObjExt(iske, nod, seq, x);
    return 1;
    char *v = bes;
}

struct s_GAM_plInput {
    int m_0;
    float m_4, m_8, m_c, m_10;
    int m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50, m_54, m_58;
    int m_5c, m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c, m_80, m_84, m_88, m_8c, m_90, m_94, m_98, m_9c, m_a0, m_a4;
    int m_a8[11];
    int m_d4;
};

// FUNCTION: GAME 0x10175d40
int GAM_PL_InputIsIdle(s_GAM_plInput *p)
{
#define Z(q) if (p->q) return 0;
#define ZF(q) if ((float)fabs(p->q) > 0.01f) return 0;
    ZF(m_4)
    ZF(m_8) ZF(m_c) ZF(m_10)
    Z(m_14) Z(m_18) Z(m_1c) Z(m_20) Z(m_24) Z(m_28) Z(m_34) Z(m_38) Z(m_3c) Z(m_40) Z(m_44) Z(m_48)
    Z(m_4c) Z(m_50) Z(m_54) Z(m_58) Z(m_64) Z(m_68) Z(m_74) Z(m_78) Z(m_7c) Z(m_80) Z(m_84) Z(m_88)
    Z(m_8c) Z(m_90) Z(m_a0) Z(m_a4)
    for (unsigned int i = 0; i < 11; i++)
        if (p->m_a8[i])
            return 0;
    if (p->m_d4)
        return 0;
    return 1;
}

class c_GAM_demoList {
public:
    void MoveUnfinished();                          // 0x1016cfb0
    int m_0;
    int _04[12];
    char **m_34;
    int _38[2];
    unsigned int m_40;
};

// FUNCTION: GAME 0x1016cfb0
void c_GAM_demoList::MoveUnfinished()
{
    if (m_0)
        return;
    for (unsigned int i = 0; i < m_40; i++) {
        char dst[260];
        char name[260];
        strcpy(name, m_34[i]);
        strcpy(dst, m_34[i]);
        COM_TXT_leave_filename(name);
        COM_TXT_CutFilename(dst);
        strcat(dst, "\\unfinished\\");
        strcat(dst, name);
        COM_CopyFile(m_34[i], dst, 1000000);
        SetFileAttributesA(m_34[i], 0x80);
        DeleteFileA(m_34[i]);
    }
}
