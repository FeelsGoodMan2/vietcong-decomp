// Server inventory pick-up, burning, cover in bushes, weapon drop, third person camera.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    float Len() const { return (float)sqrt(y * y + x * x + z * z); }
    void operator*=(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = Len();
        if (l > 0.0f) {
            float k = 1.0f / l;
            x *= k;
            y *= k;
            z *= k;
        }
    }
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
inline float GAM_Rnd(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }
inline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

class c_ISKE;
struct s_EFF;
struct s_COL_obj;
struct s_COL_past_info;
struct s_COM_COL_sphdo { int _00[13]; int m_34; s_sphere *m_38; };
struct s_COL_obj_init_info { int m_0; unsigned int m_4; s_sphere *m_8; };
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float b, s_COM_COL_sphdo *s, char *name);
__declspec(dllimport) c_Vector3 COL_OBJ_GetPos(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_SetDir(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) int COM_BURN_GetBurning(s_sphere *s);
__declspec(dllimport) void ISKE_BURN_ClearAll(c_ISKE *s);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *pos, float a, float b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);

extern HANDLE g_1077774c;
extern int g_10777d28;

struct s_GAM_state { int _00; int m_4; };
struct s_GAM_mpPl {
    int m_id;
    int _04[9];
    char m_name[0xcc];              // +0x28
    s_GAM_state *m_f4;
};
struct s_GAM_rec2c { unsigned int m_0; int _04[6]; int m_1c; int m_20; int _24[2]; };
class c_GAM_itemR {
public:
    s_GAM_rec2c *Get();                             // 0x100cb9e0
    int _00[2];
    int m_8;
    int _0c[8];
    unsigned int m_2c;
    unsigned char *m_30;
};
struct s_GAM_wpDef { int _00[29]; int m_74; int _78[7]; char m_94[20]; };
struct s_GAM_ammoMax { short m_max; short _02; };
extern s_GAM_wpDef *g_10830024[0xa0];
extern s_GAM_ammoMax g_1082f95a[];
struct s_GAM_invSlot { int m_id; int m_4; float m_8; float m_c; int m_10; };
class c_GAM_srvInv {
public:
    void Add(c_GAM_itemR *it);
    void Put(int i, c_GAM_itemR *it, unsigned short n)
    {
        int old = m_slots[i].m_id;
        if (old) {
            if (m_1e0 == 8) {
                m_1e0--;
                for (unsigned int j = 0; j < m_1e0; j++)
                    m_1e4[j] = m_1e4[j + 1];
            }
            m_1e4[m_1e0].m_id = old;
            m_1e4[m_1e0].m_t = 0;
        }
        memset(&m_slots[i], 0, sizeof(m_slots[i]));
        m_slots[i].m_id = it->Get()->m_0;
        m_slots[i].m_4 = n;
    }

    s_GAM_mpPl *m_0;
    s_GAM_invSlot m_slots[20];
    short m_194[32];
    float m_1d4;
    int m_1d8;
    float m_1dc;
    unsigned int m_1e0;
    struct s_hit { int m_id; float m_t; } m_1e4[8];
};

// FUNCTION: GAME 0x10168a90
void c_GAM_srvInv::Add(c_GAM_itemR *it)
{
    char buf[256];
    unsigned int idx;
    s_GAM_wpDef *w;
    if (g_10777d28 != 1)
        return;
    COM_EXCP_SetProc(0, 0xb0162e);
    if (!m_0 || !m_0->m_f4 || m_0->m_f4->m_4 == 3)
        return;
    COM_EXCP_SetProc(0, 0xb0162f);
    idx = it->Get()->m_0;
    COM_EXCP_SetProc(0, 0xb01630);
    if (idx >= 0xa0)
        return;
    COM_EXCP_SetProc(0, 0xb01631);
    COM_EXCP_SetProc(1, it->m_8);
    COM_EXCP_SetProc(2, idx);
    w = g_10830024[idx];
    COM_EXCP_SetProc(0, 0xb01632);
    if (w) {
        switch (w->m_74) {
        default:
            if (!it->Get()->m_1c) {
                unsigned int i;
                unsigned short n;
                COM_EXCP_SetProc(0, 0x13227a);
                if (w->m_74 == 7)
                    break;
                for (i = 0; i < 20; i++)
                    if (w->m_94[i] && !m_slots[i].m_id)
                        break;
                if (i >= 20)
                    break;
                if (it->m_30 && it->m_2c >= 2)
                    n = *it->m_30;
                else
                    n = 0;
                Put(i, it, n);
                return;
            } else {
                int k;
                COM_EXCP_SetProc(0, 0xb01633);
                k = it->Get()->m_1c;
                m_194[k] += (short)it->Get()->m_20;
                if (m_194[k] > g_1082f95a[k].m_max)
                    m_194[k] = g_1082f95a[k].m_max;
                return;
            }
        case 11:
            sprintf(buf, "%s [%d] PKvc cur: %d weap5: %d", m_0->m_name, m_0->m_id, m_194[23], m_slots[5].m_id);
            if (m_194[23] < g_1082f95a[23].m_max) {
                if (m_slots[5].m_id != 0x32) {
                    m_slots[5].m_id = 0x32;
                    m_194[23] = 1;
                } else
                    m_194[23]++;
            }
            break;
        case 5:
            sprintf(buf, "%s [%d] PKus cur: %d weap4: %d", m_0->m_name, m_0->m_id, m_194[19], m_slots[4].m_id);
            if (m_194[19] < g_1082f95a[19].m_max) {
                if (m_slots[4].m_id != 0x3b) {
                    m_slots[4].m_id = 0x3b;
                    m_194[19] = 1;
                } else
                    m_194[19]++;
            }
            break;
        }
    }
    COM_EXCP_SetProc(0, 0xb01634);
}

struct s_GAM_matW { float m[4][4]; };
struct s_GAM_seat { int _00[43]; c_Vector3 m_ac; };
struct s_GAM_wpInfo { int m_0; int _04[28]; int m_74; int _78; int m_7c; };
struct s_GAM_weap {
    s_GAM_wpInfo *m_0;
    int _04[10];
    unsigned char m_2c;
    unsigned char _2d[15];
    unsigned char m_3c;
    unsigned char m_3d;
    unsigned char m_3e;
    unsigned char m_3f;
    int _40[32];
    unsigned int m_c0;
    float m_c4;
    int _c8[5];
    float m_dc;
    int _e0[6];
    int m_f8;
};
struct s_GAM_bush { int _00[134]; int m_218; int m_21c; float m_220; float m_224; };
struct s_GAM_bushSph { c_Vector3 m_pos; float m_r; s_GAM_bush *m_10; unsigned int m_14; };
struct s_GAM_burn { float m_0; float m_4; float m_8[6]; float m_20; };
class c_GAM_player {
public:
    void Burn(int count);                           // 0x1017e6e0
    unsigned int GetCover();                        // 0x10177670
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930
    int IsDead();                                   // 0x1018cc80
    c_Vector3 GetWorldNeckPos();                    // 0x1018bcb0
    c_Vector3 GetPos();                             // 0x1018b9a0
    float Get_2ec();                                // 0x1018c920
    int Stance()
    {
        if (m_328 == 2.0f)
            return 2;
        if (m_328 >= 1.0f)
            return 1;
        return 0;
    }
    void SetCover(unsigned int v)
    {
        m_664 = v;
        m_668 = 1.0f - v * 0.1f;
    }
    void UpdateBurn(float dt);
    void UpdateCover(float dt);
    void DropWeapon();

    int _00[2];
    int m_8;
    int _0c[2];
    int m_14;
    int _18[44];
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    int _dc[12];
    s_GAM_mpPl *m_10c;
    int _110[125];
    s_COM_COL_sphdo *m_304;
    int _308[8];
    float m_328;
    int _32c[3];
    unsigned int m_338;
    int _33c[15];
    c_ISKE *m_378;
    int _37c[51];
    s_GAM_weap *m_448;
    int _44c[132];
    float m_65c;
    float m_660;
    unsigned int m_664;
    float m_668;
    int _66c[16];
    int m_6ac;
    int m_6b0;
    s_GAM_weap *m_6b4;
    int _6b8[105];
    float m_85c;
    int _860[72];
    s_GAM_burn m_980;
    int _9a4[72];
    float m_ac4;
    int _ac8[16];
    s_GAM_seat *m_b08;
};
extern unsigned int g_106b4558;
extern c_GAM_player *g_1080d458;
extern int g_1020da7c;
int GAM_10163170(int to, float v);                  // 0x10163170
void GAM_AiSpeak(c_GAM_player *b, int id, float t, int a, int c); // 0x101c1fa0

// STUB: GAME 0x1017e3d0 stance compared in memory instead of eax
void c_GAM_player::UpdateBurn(float dt)
{
    m_980.m_0 -= dt;
    m_c8 &= ~0x100;
    for (int i = 0; i < 6; i++) {
        if (m_980.m_8[i] > 0.0f) {
            m_980.m_8[i] -= dt;
            m_c8 |= 0x100;
        }
    }
    if ((m_c8 & 0x100) && m_85c > 0.2f) {
        m_c8 &= ~0x100;
        memset(&m_980, 0, sizeof(m_980));
        ISKE_BURN_ClearAll(m_378);
        return;
    }
    if (m_980.m_0 <= 0.0f) {
        s_sphere s;
        m_980.m_0 = GAM_Rnd1() * 0.4f + 2.0f;
        s.m_pos = m_d0;
        switch (Stance()) {
        case 2:
            s.m_pos.z += 0.1f;
            s.m_r = 0.4f;
            break;
        case 1:
            s.m_pos.z += 0.4f;
            s.m_r = 0.4f;
            break;
        case 0:
            s.m_pos.z += 0.7f;
            s.m_r = 0.5f;
            break;
        }
        if (COM_BURN_GetBurning(&s)) {
            if (g_106b4558 > 0) {
                m_980.m_20 += m_980.m_0;
                if (m_980.m_20 > 3.0f)
                    Burn(3);
                GAM_10163170(m_10c->m_id, 20.0f);
            } else if (this == g_1080d458)
                GAM_10163170(m_10c->m_id, 25.0f);
        } else
            m_980.m_20 = 0.0f;
    }
    if (g_106b4558 > 0 && (m_c8 & 0x100)) {
        m_ac4 = 1.8f;
        if (this == g_1080d458)
            GAM_10163170(m_10c->m_id, dt * 10.0f);
        m_980.m_4 -= dt;
        if (m_980.m_4 < 0.0f) {
            m_980.m_4 = 0.8f;
            if (this == g_1080d458 && g_1020da7c == 2) {
                if (!m_8)
                    SNDS_PlaySound(0, 0x2b67, COM_SndCtrl_Create(this, 6, 0), 6, (unsigned long)this, 0x80007000, 0, 0);
                else
                    SNDS_PlaySound(0, 0x2911, COM_SndCtrl_Create(this, 6, 0), 6, (unsigned long)this, 0x80007000, 0, 0);
            } else
                GAM_AiSpeak(this, 0x11, 0.3f, 0, 0);
        }
    }
}

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
class c_GAM_drvW {
public:
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g)
    virtual c_Vector3 *GetCam();                    // +0x70
};
extern c_GAM_drvW *g_1077748c;
s_GAM_bushSph **ED_QuerySpheres(s_sphere *a, unsigned int n, unsigned int *out); // 0x10087d70

// FUNCTION: GAME 0x10177850
void c_GAM_player::UpdateCover(float dt)
{
    unsigned int n, i, v;
    s_GAM_bushSph **arr;
    c_Vector3 p;
    if (!m_304)
        return;
    if (V_DistSq(m_d0, *g_1077748c->GetCam()) < 100.0f) {
        m_65c -= dt;
        m_660 -= dt;
    }
    if (m_65c <= 0.0f) {
        if (this == g_1080d458)
            m_65c = 0.1f;
        else
            m_65c = 0.2f;
        arr = ED_QuerySpheres(m_304->m_38, m_304->m_34, &n);
        v = GetCover();
        for (i = 0; i < n; i++)
            if (v < arr[i]->m_14)
                v = arr[i]->m_14;
        SetCover(v);
        if (m_660 <= 0.0f && n > 0) {
            s_GAM_bushSph *e = arr[(unsigned int)rand() % n];
            if (m_338 & 4) {
                p = e->m_pos;
                p.x += GAM_Rnd(e->m_r * 0.8f);
                p.y += GAM_Rnd(e->m_r * 0.8f);
                p.z += GAM_Rnd(e->m_r * 0.8f);
                if (e->m_10->m_21c)
                    PTC_Create_Static(e->m_10->m_21c, &p, 1.0f, 1.0f);
                if (e->m_10->m_218)
                    SNDS_PlaySound(0, e->m_10->m_218, COM_SndCtrl_Create(&p, 1, 0), 1, (unsigned long)this, 0x80000500, 0, 0);
            }
            m_660 = GAM_Rnd(e->m_10->m_224) + e->m_10->m_220;
        }
    } else {
        v = GetCover();
        if (v > m_664)
            SetCover(v);
    }
}


int GAM_100cd610(int a, int b);                     // 0x100cd610
void GAM_1011ed30();                                // 0x1011ed30
void GAM_SendHit(s_GAM_mpPl *p, int a, void *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2,
                 c_Vector3 *v3, int f, int g, int h); // 0x10161300

// STUB: GAME 0x10177d60 x87 order in the 2D normalise
void c_GAM_player::DropWeapon()
{
    c_Vector3 pos, rot, dir;
    int it;
    unsigned char b[3];
    if (!m_448 || m_6ac || (m_c8 & 3) || m_448->m_dc > 0.0f)
        return;
    if (g_10777d28 == 1 && (m_448->m_0->m_7c & 8))
        return;
    if ((m_448->m_0->m_74 == 5 || m_448->m_0->m_74 == 11) && (m_448->m_c4 != 0.0f || m_448->m_c0))
        return;
    if (m_448->m_0->m_74 == 12 && (m_448->m_c0 < 2 || !m_448->m_f8))
        return;
    it = GAM_100cd610(m_448->m_0->m_0, 0);
    if (!it)
        return;
    if (this == g_1080d458)
        GAM_1011ed30();
    pos = m_d0;
    pos.z += 1.0f;
    m_6ac = m_6b0;
    m_6b0++;
    m_6b4 = m_448;
    rot.y = GAM_Rnd1() * 8.0f;
    rot.x = GAM_Rnd1() * 6.0f;
    rot.z = GAM_Rnd1();
    GetDir(&dir, 0.5f, 0);
    dir.z = 0.0f;
    dir.Normalize();
    dir *= 2.0f;
    switch (m_448->m_0->m_74) {
    default:
        b[0] = m_448->m_3c;
        b[1] = m_448->m_3e;
        b[2] = m_448->m_2c;
        GAM_SendHit(m_10c, it, b, 3, &pos, m_6ac, &dir, &rot, 0, 0, 0, 0);
        break;
    case 12:
        if (m_448->m_c0 < 2 || !m_448->m_f8)
            return;
        GAM_SendHit(m_10c, it, &m_448->m_f8, 4, &pos, m_6ac, 0, &rot, 0, 0, 0, 0);
        break;
    case 5:
    case 11: {
        struct { float m_0; int m_4; } c;
        c.m_0 = m_448->m_c4;
        c.m_4 = m_10c->m_id;
        GAM_SendHit(m_10c, it, &c, 8, &pos, m_6ac, 0, &rot, 0, 0, 0, 0);
        break;
    }
    }
}

inline c_Vector3 V_Xform(const c_Vector3 &v, const s_GAM_matW *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}

inline void V_SubBy(c_Vector3 &a, c_Vector3 b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}
extern s_COL_obj *g_107781a0;

static __forceinline void V_Set(c_Vector3 *d, const c_Vector3 &s)
{
    *d = s;
}

// FUNCTION: GAME 0x1012e570
void GAM_Get3pvCamera(c_GAM_player *pl, s_GAM_matW *m, c_Vector3 *pos, c_Vector3 *look, float dist)
{
    c_Vector3 a, off, r, d;
    s_COL_obj_init_info info;
    if (!g_107781a0) {
        info.m_4 = 1;
        info.m_8 = (s_sphere *)HeapAlloc(g_1077774c, 0, sizeof(s_sphere));
        info.m_8->m_pos.z = 0.0f;
        info.m_8->m_pos.y = 0.0f;
        info.m_8->m_pos.x = 0.0f;
        info.m_8->m_r = 0.2f;
        info.m_0 = 1;
        g_107781a0 = COL_OBJ_Create(&info);
    }
    off.z = 0.0f;
    off.x = 0.0f;
    if (dist > 0.0f)
        off.y = dist;
    else
        off.y = pl->m_14 ? 7.0f : 2.0f;
    if (!m)
        r = off;
    else
        r = V_Xform(off, m);
    if (pl->IsDead()) {
        a = pl->GetWorldNeckPos();
        a.z += 0.3f;
        COL_OBJ_SetPos(g_107781a0, &a);
        if (!COL_OBJ_NoCollideStatic(g_107781a0, 0)) {
            a = pl->GetPos();
            if (pl->m_b08)
                V_SubBy(a, pl->m_b08->m_ac);
            a.z += pl->Get_2ec();
        }
    } else
        a = pl->GetWorldNeckPos();
    d = V_Sub(V_Sub(a, r), a);
    COL_OBJ_SetPos(g_107781a0, &a);
    COL_OBJ_SetDir(g_107781a0, &d);
    COL_OBJ_DoTick(g_107781a0, 1.0f, 0, 0.0f, 0, "3pv camera");
    V_Set(pos, COL_OBJ_GetPos(g_107781a0));
    *look = a;
}
