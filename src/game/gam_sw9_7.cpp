// Player sneak spheres, weapon reload check, AI waypoints and properties, aiming helper, spectator selection.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z; };
struct s_sphere { c_Vector3 m_c; float m_r; };
struct s_GAM_hvec { float x, y, z, w; };
struct s_GAM_matrix { float m[16]; };
class c_ske_skelet;
class c_COM_WP;
struct I3D_CameraProp { int _00[15]; int m_3c; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_SNEAK_GetSphere(void *o, unsigned long i, s_sphere *s);
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) int REN_sphere_visible(c_Vector3 *v, float r);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

inline float GAM_PosLen(c_Vector3 *p) { return V_Len(p->x, p->y, p->z); }

struct s_GAM_2d0 { int _00[2]; float m_8; };
struct s_GAM_aiS;
struct s_GAM_304 { int _00[14]; s_sphere *m_38; };
class c_GAM_player {
public:
    void UpdateSpheres_80b90();                           // 0x10180b90
    float Get_320();                                // 0x1018d5f0
    int Get_ac0();                                  // 0x1018df50
    short GetAmmo(short type);                      // 0x101883a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int m_0;
    int _04;
    int m_8;
    int _0c[49];
    c_Vector3 m_d0;
    int _dc[125];
    s_GAM_2d0 *m_2d0;
    int _2d4[12];
    s_GAM_304 *m_304;
    void *m_308;
    int _30c[27];
    c_ske_skelet **m_378;
    int _37c[0xbf];
    s_GAM_aiS *m_678;
    int _67c[0x130];
    s_sphere m_b3c[3];
};
extern c_GAM_player *g_1080d458;
void GAM_101d14a0(s_sphere *a, s_sphere *b, float r); // 0x101d14a0

// FUNCTION: GAME 0x10180b90
void c_GAM_player::UpdateSpheres_80b90()
{
    s_sphere s[3];
    unsigned int i;
    if (m_308) {
        for (i = 0; i < 3; i++)
            COM_SNEAK_GetSphere(m_308, i, &s[i]);
    } else {
        if (!m_304)
            return;
        for (i = 0; i < 3; i++)
            s[i] = m_304->m_38[i];
    }
    for (i = 0; i < 3; i++) {
        if (m_b3c[i].m_r > 0.0f && V_Dist(m_b3c[i].m_c, s[i].m_c) < 5.0f)
            GAM_101d14a0(&m_b3c[i], &s[i], s[i].m_r);
        else
            GAM_101d14a0(&s[i], &s[i], s[i].m_r);
        m_b3c[i] = s[i];
    }
}

struct s_GAM_wslot { short m_0; short m_2; int _04[12]; };
struct s_GAM_wclip { int _00[4]; short m_10; short m_12; int _14[44]; };
struct s_GAM_weapS {
    int _00[29];
    int m_74;
    int _78[12];
    s_GAM_wslot m_a8[2];
    unsigned int m_110;
    s_GAM_wclip *m_114;
};
struct s_GAM_ammoDef { short m_0; short m_2; };
extern s_GAM_ammoDef g_1082f95a[];
class c_weap {
public:
    int CanReload();                                // 0x101ca6a0
    short GetCurBatchMagazineId()
    {
        if (m_0->m_74)
            return 0;
        if (m_2c >= m_0->m_110) {
            LG(2, "c_weap::GetCurBatchMagazineId error");
            return 0;
        }
        return m_0->m_114[m_2c].m_10;
    }
    s_GAM_weapS *m_0;
    c_GAM_player *m_4;
    int _08[7];
    float m_24;
    int _28;
    unsigned int m_2c;
    unsigned int m_30;
    int _34[2];
    short m_3c[2];
    float m_40;
};

// STUB: GAME 0x101ca6a0 return 1 blocks merged
int c_weap::CanReload()
{
    short id, need;
    if (m_0->m_74)
        goto no;
    if (m_40 > 0.0f)
        goto no;
    if (m_4) {
        if (m_4->Get_320() > 0.0f && m_4->Get_320() < 1.0f)
            goto no;
        if (m_4 == g_1080d458 && m_4->Get_ac0())
            goto no;
    }
    if (m_24 < 1.0f)
        goto no;
    id = GetCurBatchMagazineId();
    need = m_0->m_114[m_30].m_12;
    if (m_4) {
        if (m_0->m_a8[id].m_0 > 0) {
            if (m_3c[id] >= need)
                return 1;
        } else {
            if (m_4->GetAmmo(m_0->m_a8[id].m_2) >= need)
                return 1;
            if (!g_1082f95a[m_0->m_a8[id].m_2].m_0)
                return 1;
        }
    } else
        return 1;
no:
    return 0;
}

c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
class c_GAM_nodM {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize(&m_c);
    }
    int _00[3];
    s_GAM_hvec m_c;
};
struct s_GAM_wpNod { int _00; c_GAM_nodM *m_4; };
class c_COM_WP {
public:
    c_Vector3 &GetPos()
    {
        if (m_c & 4) {
            m_pos = m_14->m_4->GetWorldPos();
            m_c &= ~4;
        }
        return m_pos;
    }
    c_Vector3 m_pos;
    unsigned int m_c;
    int _10;
    s_GAM_wpNod *m_14;
};
class c_GAM_PLAY_occ {
public:
    void RemOccHD(unsigned short v);                // 0x100c6f80
    int _00[7];
};
extern c_GAM_PLAY_occ g_106ae080[];
struct s_GAM_aiProp {
    float m_0, m_4, m_8, m_c, m_10, m_14;
    int m_18;
    float m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48;
    int m_4c;
    float m_50, m_54, m_58, m_5c, m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c;
};
struct s_GAM_aiS {
    void UpdateOcc();                               // 0x101a4040
    void SetProps(s_GAM_aiProp *p);                 // 0x101a4d10
    c_GAM_player *m_0;
    int _04[108];
    int m_1b4;
    int _1b8[9];
    int m_1dc;
    int _1e0[11];
    int m_20c;
    int _210[27];
    int m_27c;
    int _280[0x231];
    s_GAM_aiProp m_b44;
    int _bc4[0x40];
    int m_cc4;
};

// STUB: GAME 0x101a4040 copy of the world position goes through eax
void s_GAM_aiS::UpdateOcc()
{
    if (m_1b4 == -1)
        return;
    if (m_0->m_0 == 1 && m_0->m_2d0->m_8 > 0.0f) {
        c_Vector3 p = COM_WP_Get((unsigned short)m_1b4)->GetPos();
        p.z = m_0->m_d0.z;
        float l = V_Dist(p, m_0->m_d0);
        if (l > 1.5f) {
            g_106ae080[m_0->m_8].RemOccHD((unsigned short)m_1b4);
            m_1b4 = -1;
        }
    } else {
        g_106ae080[m_0->m_8].RemOccHD((unsigned short)m_1b4);
        m_1b4 = -1;
    }
}

inline float F_Get(float v) { return v; }
inline void F_Set(float &d, float v) { d = v; }
inline void F_Clamp01(float &d, float v)
{
    if (v < 0.0f)
        d = 0.0f;
    else if (v > 1.0f)
        d = 1.0f;
    else
        d = v;
}
inline float F_Rnd(float v, float k) { return ((rand() * (2.0f / 32767.0f) - 1.0f) * k + 1.0f) * v; }

// FUNCTION: GAME 0x101a4d10
void s_GAM_aiS::SetProps(s_GAM_aiProp *p)
{
    m_b44.m_0 = F_Get(p->m_0);
    m_b44.m_8 = F_Get(p->m_8);
    m_b44.m_4 = F_Get(p->m_4);
    m_b44.m_c = F_Get(p->m_c);
    m_b44.m_10 = F_Get(p->m_10);
    m_b44.m_14 = F_Get(p->m_14);
    m_b44.m_18 = p->m_18;
    F_Clamp01(m_b44.m_1c, p->m_1c);
    float v = F_Get(p->m_20);
    m_b44.m_20 = v;
    m_b44.m_24 = F_Get(p->m_24);
    m_b44.m_28 = F_Get(p->m_28);
    m_b44.m_2c = F_Get(p->m_2c);
    m_b44.m_30 = F_Get(p->m_30);
    m_b44.m_34 = F_Get(p->m_34);
    m_b44.m_3c = F_Get(p->m_3c);
    m_b44.m_38 = F_Get(p->m_38);
    float q = F_Rnd(p->m_40, 0.2f);
    m_b44.m_40 = q;
    s_GAM_aiProp *w = p;
    m_b44.m_44 = F_Get(w->m_44);
    m_b44.m_48 = F_Get(w->m_48);
    m_b44.m_4c = w->m_4c;
    m_b44.m_54 = F_Get(w->m_54);
    m_b44.m_50 = F_Get(w->m_50);
    m_b44.m_58 = F_Get(w->m_58);
    m_b44.m_5c = F_Get(w->m_5c);
    m_b44.m_60 = F_Get(w->m_60);
    m_b44.m_64 = F_Get(w->m_64);
    m_b44.m_68 = F_Get(w->m_68);
    m_b44.m_6c = F_Get(w->m_6c);
    m_b44.m_70 = F_Get(w->m_70);
    m_b44.m_74 = F_Get(w->m_74);
    m_b44.m_78 = F_Get(w->m_78);
    F_Set(m_b44.m_7c, w->m_7c);
}

struct s_GAM_side920 { int _00[16]; int m_40; int _44[0x1c2]; int m_74c; };
class c_GAM_teamTab {
public:
    s_GAM_side920 *Get();                           // 0x100c5e00
};
extern c_GAM_teamTab g_106adef0;
extern int g_1080366c;
extern int g_10803670;
extern float g_10803674;
extern float g_10803678;
float GAM_SpeechMaxTimeId(c_GAM_player *p);         // 0x10118e30
void GAM_GetCurGroupAI(c_GAM_player **out, unsigned int *count); // 0x100ce4c0
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

// FUNCTION: GAME 0x101a2fa0
void GAM_AI_OrderFollow()
{
    unsigned int n;
    c_GAM_player *pl[6];
    s_GAM_side920 *s = g_106adef0.Get();
    if (s->m_74c && !g_1080366c) {
        g_1080366c = 1;
        g_10803674 = 0;
        g_10803678 = 0.2f;
        g_10803670 = 3;
    }
    if (GAM_SpeechMaxTimeId(g_1080d458) < 0.1f && !REN_Get_REN_camera()->m_3c) {
        int id;
        if (g_1080d458->m_8 == 0) {
            if (!s->m_40)
                id = 0x2a9f;
            else
                id = s->m_74c ? 0x28a7 : 0x28a8;
        } else {
            if (!s->m_40)
                id = 0x28f0;
            else
                id = s->m_74c ? 0x28f1 : 0x28f2;
        }
        SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(g_1080d458, 6, 0), 6, (unsigned long)g_1080d458, 0x80007000, 0, 0);
    }
    n = 6;
    GAM_GetCurGroupAI(pl, &n);
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_aiS *a = pl[i]->m_678;
        if (a->m_27c == 1) {
            a->m_cc4 = 0;
            if (a->m_1dc == 4)
                a->m_1dc = 0;
            a->m_20c = 2;
            GAM_AiSay(a->m_0, 0x17, 4.0f, 1.5f, 0);
        }
    }
}

#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_iface {
public:
    V8(0) V8(1) V8(2)
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual c_Vector3 *GetCam();                    // +0x70
    virtual void V35();
    virtual void V36();
    virtual void V37();
    V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16)
    virtual void V170();
    virtual void V171();
    virtual int Project(int n, c_Vector3 *in, c_Vector3 *out, int a, int b); // +0x228
};
extern c_GAM_iface *g_1077748c;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];

// STUB: GAME 0x101b7000 side kept in ebp instead of the stack
int SC_GetNearestEnemyScr(float *x, float *y)
{
    c_Vector3 scr;
    c_Vector3 bpos;
    c_Vector3 v;
    c_Vector3 cam;
    if (g_1080d458) {
    int side = g_1080d458->m_8;
    c_GAM_player *best = 0;
    float bd = 3.402823466e+38f;
    cam = *g_1077748c->GetCam();
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p->m_0 == 1 && p->m_8 != side) {
            c_Vector3 q = p->m_d0;
            float dx = q.x - cam.x;
            float dy = q.y - cam.y;
            float dz = q.z - cam.z;
            float d = dx * dx + dy * dy + dz * dz;
            if (d < bd && SKE_GetBoneEndLoc(*p->m_378, 0x16, &v) && REN_sphere_visible(&v, 0.1f)) {
                bd = d;
                best = g_1080c774[i];
                bpos = v;
            }
        }
    }
    if (best) {
    g_1077748c->Project(1, &bpos, &scr, 0, 0);
    *x = scr.x;
    *y = scr.y;
    return 1;
    }
    }
    return 0;
}

struct s_GAM_mpPl {
    unsigned int m_id;
    int _04[4];
    int m_team;                     // +0x14
    int m_18;
    int _1c[54];
    c_GAM_player *m_ply;            // +0xf4
};
extern s_GAM_mpPl *g_107ae9c8[64];
extern s_GAM_mpPl *g_107c0fa0;
inline s_GAM_mpPl *GAM_MpPl(unsigned int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// FUNCTION: GAME 0x101636b0
unsigned int GAM_NextSpectated(unsigned int id, int dir, int same)
{
    unsigned int ids[64];
    int team = g_107c0fa0->m_team;
    int i, k;
    if (!dir) {
        s_GAM_mpPl *p = GAM_MpPl(id);
        if (p && (!same || p->m_team == team))
            return id;
        dir = 1;
    }
    int n = 0;
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_ply && (g_107ae9c8[i]->m_ply->m_0 == 1 || g_107ae9c8[i]->m_ply->m_0 == 2) && !g_107ae9c8[i]->m_18
            && GAM_PosLen(g_107ae9c8[i]->m_ply->GetPos()) > 0.1f && (!same || team == g_107ae9c8[i]->m_team))
            ids[n++] = g_107ae9c8[i]->m_id;
    }
    if (!n)
        return id;
    for (i = 0; i < n; i++) {
        for (k = 0; k < n - 1; k++) {
            if (ids[k] > ids[k + 1]) {
                unsigned int t = ids[k];
                ids[k] = ids[k + 1];
                ids[k + 1] = t;
            }
        }
    }
    for (k = 0; k < n; k++)
        if (ids[k] == id)
            break;
    if (k == n)
        k = 0;
    k += dir;
    if (k == n)
        k = 0;
    else if (k < 0)
        k = n - 1;
    return ids[k];
}
