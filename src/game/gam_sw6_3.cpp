// Player: leaving seats, camera shake, talk look, healing, recoil, net weapon change, shots and noises.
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

inline c_Vector3 GAM_NodPointC(c_GAM_nodeP *n, c_Vector3 v)
{
    s_GAM_matP m;
    c_Vector3 p;
    n->GetWorld(&m);
    GAM_MatMulC(&p, &v, &n->m_c);
    return p;
}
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
    void SetAb8(float v) { PX->m_ab8 = v; }
    void Say(int id, int n);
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

#pragma pack(push, 1)
struct s_GAM_msg7a { unsigned char m_0; unsigned short m_1; };
#pragma pack(pop)
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640
class c_GAM_modeP { public: void SetMode(int m); /* 0x10128c80 */ };

static __forceinline void StandAt(c_GAM_plP *pl, c_Vector3 p)
{
    pl->m_14 = 0;
    pl->m_d0 = p;
    memset(&pl->m_dc, 0, sizeof(pl->m_dc));
    pl->m_dc.z = -1.0f;
    PP(c_Vector3, pl->m_colObj, 0xc) = p;
    pl->m_phase = 0;
    pl->m_phaseTime = 0;
    pl->SphDO_Add();
}

// FUNCTION: GAME 0x1017cb00
void c_GAM_plP::LeaveAny()
{
    m_c8 &= ~0x400;
    switch (m_14) {
    case 1: {
        if (m_04 == 1)
            ((c_GAM_modeP *)&g_10778120)->SetMode(3);
        StandAt(this, GAM_NodPointC((*(s_GAM_nodP **)m_18)->m_4, ((s_GAM_seatP *)m_1c)->m_1c));
        ((s_GAM_seatP *)m_1c)->m_0 = 0;
        break;
    }
    case 2:
        LeaveSeatTo(0);
        break;
    case 3:
        Func_1017d320(0, 0);
        break;
    case 4: {
        s_GAM_msg7a msg;
        msg.m_0 = 0x7a;
        msg.m_1 = PP(unsigned short, m_18, 0xc8);
        GAM_1014b640(m_10c->m_00, &msg, 3, 1, 0);
        m_14 = 0;
        m_phaseTime = 0;
        SphDO_Add();
        ((c_GAM_vehP *)m_18)->Clear();
        break;
    }
    }
}


// FUNCTION: GAME 0x1017ba70
void c_GAM_plP::Shout(int id, unsigned int num, float a, float b, float c)
{
    s_GAM_plX *x = PX;
    unsigned int n = x->m_7a0;
    if (n > 0) {
        s_GAM_shake *r = &x->m_7a4[n - 1];
        if (id == r->m_0) {
            r->m_10 = r->m_14 * r->m_8;
            r->m_c = a;
            return;
        }
        if ((r->m_4 < num || r->m_c < r->m_18) && n < 5) {
            r->m_10 = r->m_14;
            r->m_c = r->m_18 * r->m_8;
            x->m_7a4[x->m_7a0].m_0 = id;
            x->m_7a4[x->m_7a0].m_4 = num;
            x->m_7a4[x->m_7a0].m_8 = 0.0f;
            x->m_7a4[x->m_7a0].m_c = a;
            x->m_7a4[x->m_7a0].m_10 = 0.0f;
            x->m_7a4[x->m_7a0].m_14 = b;
            x->m_7a4[x->m_7a0].m_18 = c;
            x->m_7a0++;
        }
    } else {
        x->m_7a4[0].m_0 = id;
        x->m_7a4[0].m_4 = num;
        x->m_7a4[0].m_c = a;
        x->m_7a4[0].m_8 = 0.0f;
        x->m_7a4[0].m_10 = 0.0f;
        x->m_7a4[0].m_14 = b;
        x->m_7a4[0].m_18 = c;
        x->m_7a0 = 1;
    }
}

class c_GAM_brainP {
public:
    void LookAt(c_Vector3 *v, float t, int a, int b); // 0x101a9fb0
};
struct s_GAM_plRef { int m_0; int _04[60]; c_GAM_plP *m_f4; };
// FUNCTION: GAME 0x1017bd20
void c_GAM_plP::LookAtSpeaker(int id)
{
    unsigned long side, grp, mem;
    c_Vector3 v;
    if (!UTXT_GetSayTo(id, &side, &grp, &mem))
        return;
    s_GAM_plRef *o;
    unsigned int i;
    for (i = 0; i < g_plList.m_count; i++)
        if (g_plList.m_players[i]->m_10 == mem && g_plList.m_players[i]->m_0c == grp && g_plList.m_players[i]->m_08 == side)
            goto found;
    return;
found:
    o = (s_GAM_plRef *)g_plList.m_players[i]->m_10c;
    if ((unsigned int)o < 10000)
        COM_message("A sakra: %d", o);
    if (!o || !o->m_f4)
        return;
    if (o->m_f4 == g_curPlayer && g_10778120.Func_10102d30() == 3)
        v = DRV->GetCam()->m_0;
    else
        v = o->m_f4->NeckPosI();
    if (m_678 && !(m_c8 & 0x800000))
        ((c_GAM_brainP *)m_678)->LookAt(&v, 1.0f, 0, 2);
    if (o->m_f4->m_678 && !(o->m_f4->m_c8 & 0x800000) && !PP(int, o->m_f4->m_678, 0xe04)) {
        v = NeckPosI();
        ((c_GAM_brainP *)o->m_f4->m_678)->LookAt(&v, 5.0f, 0, 3);
    }
}

inline float V_Angle(c_Vector3 b, c_Vector3 a)
{
    return (float)atan2(a.x - b.x, a.y - b.y);
}

// FUNCTION: GAME 0x1017af90
void c_GAM_plP::FindNear(c_GAM_player **list, unsigned int *count, float dist, float ang)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *p = g_plList.m_players[i];
        if (p != this && (~m_c8 & 0x2000) && V_DistSq(m_d0, p->m_d0) < dist) {
            float a = COM_hlp_SetZero2Pi(V_Angle(m_d0, p->m_d0));
            float b = m_fc;
            float c = COM_hlp_SetZero2Pi(b);
            if ((float)fabs(COM_hlp_GetAnglesDiff(c, a)) < ang) {
                list[n++] = p;
                if (n == *count)
                    return;
            }
        }
    }
    *count = n;
}

struct s_GAM_animP { float m_0; s_GAM_anim *m_4; void *m_8; };
extern s_GAM_animP *g_10804014[];
int GAM_10163d50(const int *to, const int *v);      // 0x10163d50
void SC_P_Speech2(s_GAM_PL_10c *pl, unsigned long id, float *time); // 0x101ba6c0

inline void c_GAM_plP::Say(int id, int n)
{
    s_GAM_PL_10c *o = m_10c;
    SC_P_Speech2(o, rand() % n + id, 0);
}

// FUNCTION: GAME 0x1017a9a0
void c_GAM_plP::USE_DoHeal(c_GAM_player *who, unsigned int n)
{
    if (PX->m_68c > 0.0f)
        return;
    PX->m_688 = n;
    PX->m_690 = -1;
    if (n > 0 && n <= 2) {
        if (who->m_2d0->m_health > 0.0f && who->m_phaseTime != 2.0f) {
            if (who->m_phaseTime >= 1.0f)
                PX->m_690 = 0x2d1;
            else
                PX->m_690 = 0x2d2;
        } else
            PX->m_690 = 0x2d0;
    } else {
        PX->m_68c = 1.0f;
        COM_message("c_GAM_player::USE_DoHeal error");
    }
    if (PX->m_690 != -1 && g_10804014[PX->m_690])
        PX->m_68c = ANIM_LEN(g_10804014[PX->m_690]->m_4);
    else
        PX->m_68c = 1.0f;
    PX->m_694 = who;
    if (m_678 && m_weaponIds[3] == 0x3e)
        SelectWeapon(3);
    if (g_10777d28.m_00 == 1)
        GAM_10163d50((int *)m_10c, (int *)who->m_10c);
    else
        ((s_GAM_plX *)who)->m_864 = 3.0f;
    if (this == g_curPlayer) {
        if (n == 1)
            g_10803618.Func_101ac350(2, 0);
        else
            g_10803618.Func_101ac350(3, 0);
    }
    if (!g_10777d28.m_00 && who == g_curPlayer && m_10 == 2 && !m_08)
        Say(0x1540, 10);
    SetAb8(PX->m_68c);
    ((c_GAM_plP *)who)->SetAb8(3.1f);
}

struct s_GAM_poseDef { int _00[25]; float m_64; int _68[3]; s_GAM_anim *m_74[3]; };
class c_GAM_poseQ {
public:
    int Tick(float dt, c_GAM_plP *pl);              // 0x1017dd20
    int m_0;
    int _04;
    s_GAM_poseDef *m_8;
    int m_c;
    float m_10;
    float m_14;
    int _18[11];
    float m_44;
    float m_48;
};

static __forceinline float Q_Len(s_GAM_anim *a)
{
    return (float)(a->m_data->m_frames - 1) / a->m_data->m_fps;
}

// FUNCTION: GAME 0x1017dd20
int c_GAM_poseQ::Tick(float dt, c_GAM_plP *pl)
{
    switch (m_c) {
    case 2:
        m_10 += dt;
        if (m_10 > m_14 && m_0 == 3) {
            pl->LeaveHeli(1, 0);
            return 0;
        }
        break;
    case 1: {
        s_GAM_anim **a = &m_8->m_74[m_0 != 3 ? 0 : 2];
        if (*a) {
            m_10 += dt;
            if (m_10 > Q_Len(*a))
                m_10 -= Q_Len(*a);
        }
        break;
    }
    case 0:
        m_10 += dt;
        if (m_10 >= m_14) {
            m_c = 1;
            m_10 = 0.0f;
        }
        break;
    }
    if (m_44 != m_48) {
        float t = m_8->m_64;
        if (m_44 == FLT_MAX)
            m_44 = COM_hlp_SetZero2Pi(t + 3.1415927f);
        float a = COM_hlp_SetZero2Pi(t);
        float b = COM_hlp_SetZero2Pi(m_48);
        float c = COM_hlp_SetZero2Pi(m_44);
        if (b < c)
            b += 6.2831853f;
        if (a < c)
            a += 6.2831853f;
        b -= c;
        if (a - c < b)
            b = -(6.2831853f - b);
        dt *= 6.0f;
        if ((float)fabs(b) < dt) {
            m_44 = m_48;
            return 1;
        }
        if (b > 0.0f)
            m_44 = dt + m_44;
        else
            m_44 = m_44 - dt;
        m_44 = COM_hlp_SetZero2Pi(m_44);
    }
    return 1;
}

// FUNCTION: GAME 0x101728b0
void c_GAM_plP::RecoilTick(float dt)
{
    if (m_360 == 0.0f)
        return;
    m_35c += dt * m_360;
    if (m_35c > 1.0f) {
        m_35c = 1.0f;
        m_360 = 0.0f;
    }
    float k = (float)sqrt(sqrt(m_35c));
    float a = k * m_350 - m_358;
    m_358 += a;
    float b = k * m_34c - m_354;
    m_354 += b;
    switch ((unsigned int)m_14) {
    case 0: {
        float lo, hi;
        float x = m_f4;
        x += a;
        if (m_phaseTime <= 1.0f) {
            lo = -1.55f;
            hi = 1.55f;
        } else {
            float u = 2.0f - m_phaseTime;
            float t = m_320;
            float v = 1.0f - u;
            float w = 1.0f - m_320;
            float a1 = t * -0.45f;
            float b1 = w * -0.25f;
            lo = (a1 + b1) * v - u * 1.55f;
            hi = (w * 0.15f + t * 0.6f) * v + u * 1.55f;
        }
        if (x > hi)
            x = hi;
        else if (x < lo)
            x = lo;
        m_f4 = x;
        m_fc += b;
        break;
    }
    case 1:
    case 2:
    case 3:
        PX->m_2c += a;
        PX->m_30 += b;
        break;
    }
}

struct s_GAM_wdefP { int _00[37]; char m_94[20]; };
extern s_GAM_wdefP *g_10830024[0xa0];

// FUNCTION: GAME 0x1018e570
void c_GAM_plP::ChangeNetWeap(unsigned int id)
{
    unsigned int w = id;
    unsigned int i, j;
    if (w == m_curWeaponId)
        return;
    if (m_curWeapon) {
        m_lastWeaponType = m_curWeapon->m_def->m_00;
        m_curWeapon->Func_101ca7f0();
        m_curWeapon->Func_101c6c60();
    }
    unsigned int v = w;
    if (!(v && v < 0xa0 && g_10830024[v])) {
        m_curWeapon = 0;
        m_curWeaponId = 0;
    }
    else {
        for (i = 0; i < GAM_PL_WEAPONS; i++) {
            if (m_weaponIds[i] == v) {
                m_curWeapon = m_weapons[i];
                m_curWeaponId = v;
                m_curWeapon->Func_101c6bf0();
                return;
            }
        }
        for (j = 0; j < GAM_PL_WEAPONS; j++) {
            if (g_10830024[v]->m_94[j])
                break;
        }
        if (j < GAM_PL_WEAPONS) {
            SetWeaponI(j, v, 0);
            m_curWeapon = m_weapons[j];
            m_curWeaponId = v;
            m_curWeapon->Func_101c6bf0();
        }
        else
            COM_message("ChangeNetWeap() fatal error: %d", v);
    }
}

class c_GAM_senseP {
public:
    float HearShot(c_Vector3 *a, c_Vector3 *b, c_GAM_player *who, int x); // 0x10193a20
    void FriendShot(c_Vector3 *a, c_Vector3 *b);    // 0x10193ce0
    void Add(c_Vector3 *pos, c_GAM_player *who, float a, float b, int c, int d, int e); // 0x10192980
};
struct s_GAM_senseX { c_GAM_player *m_0; int _04[0xc5]; c_GAM_senseP m_318; char _319[0x857]; float m_b70; float m_b74; int _b78[0x8f]; float m_db4; };
class c_GAM_plScrP { public: void ShotAround(c_GAM_player *p); /* 0x101aa840 */ int _00[6]; s_GAM_PL_10c *m_18; };
class c_GAM_tracersP { public: void AddShot(c_Vector3 *a, c_Vector3 *b); /* 0x100d9d00 */ };
extern c_GAM_tracersP g_106c90d8;
extern unsigned int g_1080d454;
extern c_GAM_plScrP *g_10802e18[];

// FUNCTION: GAME 0x1018f410
void GAM_PL_ShotFired(c_Vector3 *a, c_Vector3 *b, c_GAM_player *who, int x)
{
    int side = who->m_08;
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *p = g_plList.m_players[i];
        if (p->m_2d0->m_health > 0.0f && (~p->m_c8 & 0x2000) && !(p->m_cc & 1)) {
            s_GAM_senseX *s = (s_GAM_senseX *)p->m_678;
            if (s) {
                if (!(SIDE_REL(side, p->m_08) > 0.0f)) {
                    float r = s->m_318.HearShot(a, b, who, x);
                    if (s->m_db4 > 0.0f && r < s->m_db4) {
                        s->m_db4 = 0.0f;
                        for (unsigned int j = 0; j < g_1080d454; j++)
                            if (g_10802e18[j]->m_18 == s->m_0->m_10c) {
                                g_10802e18[j]->ShotAround(who);
                                break;
                            }
                    }
                } else if (who == g_curPlayer && g_curPlayer && g_curPlayer->m_08 == s->m_0->m_08 && g_curPlayer->m_0c == s->m_0->m_0c)
                    s->m_318.FriendShot(a, b);
            } else if (p == g_curPlayer && SIDE_REL(side, p->m_08) < 0.0f)
                g_106c90d8.AddShot(a, b);
        }
    }
}

inline float V_DistV(c_Vector3 b, c_Vector3 a)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline c_Vector3 PL_ViewPos0(c_GAM_player *q)
{
    if (q->m_14)
        return q->m_34;
    c_Vector3 p = q->m_d0;
    p += q->GetViewOffset(0.0f, 0);
    return p;
}

// FUNCTION: GAME 0x1018f5d0
void GAM_AiNoise(c_GAM_player *p, c_Vector3 *pos, float r)
{
    if (!(p->m_2d0->m_health > 0.0f))
        return;
    c_GAM_player *q;
    c_Vector3 v;
    int side = p->m_08;
    int i = 0;
    for (; i < g_plList.m_count; i++) {
        q = g_plList.m_players[i];
        if (SIDE_REL(side, q->m_08) < 0.0f && q->m_2d0->m_health > 0.0f && q->m_678 && (~q->m_c8 & 0x2000)) {
            {
                double d = V_DistV(*pos, q->m_d0);
                if (d < ((s_GAM_senseX *)q->m_678)->m_b74 && d < r * (((s_GAM_senseX *)q->m_678)->m_b70)) {
                    v = PL_ViewPos0(p);
                    ((s_GAM_senseX *)q->m_678)->m_318.Add(&v, p, -1.0f, 2.0f, 1, 0, 1);
                }
            }
        }
    }
}

inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: GAME 0x10188880
int c_GAM_plP::Knock(s_sphere *s)
{
    if (!s)
        return 0;
    if (m_sneak)
        return 0;
    if (m_14)
        return 0;
    PX->m_b00 = 1;
    PX->m_b04 = rand() % 5 * 2 + 0x366;

    c_Vector3 d;
    d = V_SubV(m_d0, s->pos);
    m_104 = m_100 = m_fc = (float)atan2(-d.x, -d.y);
    d.z += 1.0f;
    float len = d.Length();
    if (len > 0.0f) {
        len = 1.0f / len;
        d.x *= len;
        d.y *= len;
        d.z *= len;
    }
    d.z += 0.55f;

    float scale = s->radius * 1.5f;
    c_Vector3 *dc = &m_dc;
    *dc = d * scale;
    PX->m_638 = 7;
    return 1;
}
