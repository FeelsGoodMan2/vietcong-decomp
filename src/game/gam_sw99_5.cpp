// Swarm worker 99: AI hearing shots, set-up of an AI, forced jump, shooting from a seat, choice of a point.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline void V_AddTo(c_Vector3 &a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_GAM_pos {
    c_Vector3 m_pos;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
class c_ske_stream;
__declspec(dllimport) void COM_Stream_GetHipsPosition(c_ske_stream *s, unsigned long f, c_Vector3 *v);

class c_GAM_player;
class c_GAM_mwp;
struct s_GAM_e920 {
    int _00[0x1d3];
    int m_74c;
};
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
};
class c_GAM_teamTab {
public:
    s_GAM_e920 *Func_100c5e00();                    // 0x100c5e00
};
extern float g_106adef0[10][10];
extern c_GAM_player *g_1080d458;
extern HANDLE g_1077774c;

int GAM_1019e030(c_Vector3 *from, c_Vector3 *to, c_GAM_player *p); // 0x1019e030
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

class c_GAM_ai7;
class c_GAM_seen {
public:
    int Add(c_Vector3 *pos, c_GAM_player *who, float a, float b, int c, int d, int e); // 0x10192980
};
class c_GAM_senseP {
public:
    float HearShot(c_Vector3 *a, c_Vector3 *b, c_GAM_player *who, float x); // 0x10193a20
    c_GAM_player *m_0;
    int _4[0x207];
    float m_820;                                    // +0x820
};

struct s_GAM_life { int _0[2]; float m_8; };
struct s_COL_sph99 { int _00[9]; s_sphere m_24; int m_34; s_sphere *m_38; };
struct s_GAM_seat99 { int _0[0x28]; c_GAM_mwp *m_a0; };

struct s_GAM_wpnEntry { float m_0, m_4; int _8[4]; };
struct s_GAM_wpnBatch { int _00[0x2f]; unsigned int m_bc; s_GAM_wpnEntry *m_c0; };
struct s_GAM_wpnDef99 {
    int _00[0x44];
    unsigned int m_110;
    s_GAM_wpnBatch *m_114;
};
class c_weap { public: s_GAM_wpnDef99 *m_0; };

class c_GAM_ai7 {
public:
    void Func_10196120(c_GAM_player *p, int a);     // 0x10196120
    int Func_101a5840(c_Vector3 *pos);              // 0x101a5840
    int CheckWhileLink();                           // 0x1019f910
    int ShootMounted(c_GAM_mwp *wpn, float step);   // 0x101a0270
    c_GAM_player *m_0;
    int _004[0x6d];
    int m_1b8;                                      // +0x1b8 point
    int m_1bc, m_1c0, m_1c4;
    int _1c8[4];
    float m_1d8;                                    // +0x1d8
    int _1dc[0x29];
    int m_280;                                      // +0x280
    int _284[0xfe];
    int m_67c;
};

struct s_GAM_animHdr { int _0[2]; float m_8; unsigned int m_c; };
struct s_GAM_streamW { s_GAM_animHdr *m_0; };
struct s_GAM_animW { float m_0; s_GAM_streamW *m_4; };
extern s_GAM_animW *g_10804014[];

class c_GAM_ai {
public:
    void FillSeatCmd(struct s_GAM_input *in, float dt); // 0x101a0b60
    c_GAM_player *m_0;
    int _004[0xad];
    float m_2b8_;
    int m_2bc[0x4];
    int m_2cc[0x2ac];
};

struct s_GAM_mat {
    float m[16];
    __forceinline void SetRotZ(float a)
    {
        float c = (float)cos(a);
        memset(this, 0, sizeof(*this));
        m[15] = 1.0f;
        m[10] = 1.0f;
        float s = (float)sin(a);
        m[0] = c;
        m[1] = -s;
        m[4] = s;
        m[5] = c;
    }
};
static inline c_Vector3 GAM_Xform(const s_GAM_mat *m, c_Vector3 v)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[7] * v.y + m->m[11] * v.z + m->m[3] * v.x + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[4] * v.y + m->m[8] * v.z + m->m[0] * v.x + m->m[12]) * w;
    r.y = (m->m[5] * v.y + m->m[9] * v.z + m->m[1] * v.x + m->m[13]) * w;
    r.z = (m->m[6] * v.y + m->m[10] * v.z + m->m[2] * v.x + m->m[14]) * w;
    return r;
}

struct s_GAM_aiS {
    void UpdateOcc();                               // 0x101a4040
    void Func_1019a550(int anim, float ang);        // 0x1019a550
    c_GAM_player *m_0;
    int _04[7];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    int _64[0x43];
    int m_170;
    int _174[0x32a];
    int m_e1c;                                      // +0xe1c
    c_Vector3 m_e20;                                // +0xe20
    int m_e2c;
    float m_e30;
    float m_e34;                                    // length
    float m_e38;
    c_Vector3 m_e3c;
    c_Vector3 m_e48;
};

class c_GAM_player {
public:
    s_sphere *GetSphere(unsigned int set, unsigned int i); // 0x10187780
    c_Vector3 GetViewOffset(float ph, int flags);   // 0x1018be50
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0

    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;                                       // link type
    c_GAM_mwp *m_18;
    s_GAM_seat99 *m_1c;
    int _20[5];
    c_Vector3 m_34;
    int _40[0x24];
    c_Vector3 m_d0;                                 // +0xd0
    int _dc[0x53];
    s_sphere m_228;                                 // +0x228
    int _238[0x33];
    s_COL_sph99 *m_304;                             // +0x304
    int _308[8];
    float m_328;                                    // +0x328
    int _32c[0x47];
    c_weap *m_448;                                  // +0x448
    int _44c[0x8b];
    char *m_678;                                    // +0x678

    __forceinline c_weap *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && *(unsigned int *)(m_678 + 0xc04) < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
};

#define G(type, p, off) (*(type *)((char *)(p) + (off)))

static __forceinline float GetAiHear(char *ai)
{
    return *(float *)(ai + 0xb70);
}

static __forceinline float GetPlayerDist(c_GAM_player *pl, const c_Vector3 *a)
{
    return (float)sqrt(((s_GAM_pos *)&pl->m_d0)->Dist2(*a));
}

static __forceinline float HearDist(s_GAM_pos *pos, const c_Vector3 *a)
{
    return (float)sqrt(pos->Dist2(*a));
}

static __forceinline s_GAM_e920 *HearEntry(int side, unsigned int i)
{
    return ((c_GAM_e920Tab *)g_106adef0)->Get(side, i);
}

// FUNCTION: GAME 0x10193a20
float c_GAM_senseP::HearShot(c_Vector3 *a, c_Vector3 *b, c_GAM_player *who, float x)
{
    COM_EXCP_SetProc(0, 0x2da78960);
    COM_EXCP_SetProc(1, (((m_0->m_8 << 8) + m_0->m_c) << 8) + m_0->m_10);
    float d = HearDist((s_GAM_pos *)&m_0->m_d0, a);
    float f = GetAiHear(m_0->m_678);
    COM_EXCP_SetProc(0, 0x2da78961);
    c_Vector3 v;
    if (f * x > d && G(float, m_0->m_678, 0xb74) > d) {
        float k = d < 15.0f ? 2.5f : 1.0f;
        v = *a;
        if (k == 1.0f) {
            d = G(float, m_0->m_678, 0xb6c) * d * 0.1f;
            v.x += (rand() * 6.10370189e-05f - 1.0f) * d;
            v.y += (rand() * 6.10370189e-05f - 1.0f) * d;
        }
        int r = ((c_GAM_seen *)this)->Add(&v, who, -1.0f, k, 1, 0, 1);
        if (r)
            ((c_GAM_ai7 *)m_0->m_678)->Func_10196120((c_GAM_player *)r, 0);
    }
    COM_EXCP_SetProc(0, 0x2da78962);
    c_Vector3 p = m_0->m_d0;
    p.z += 1.2f;
    CALC_NearestPointLineSegment(&p, a, b, &v);
    COM_EXCP_SetProc(0, 0x2da78963);
    float dx = p.x - v.x;
    float dy = p.y - v.y;
    float dz = p.z - v.z;
    float d2 = dx * dx + dy * dy + dz * dz;
    float s = 1.0f / d2;
    if (s > 50.0f)
        s = 50.0f;
    m_820 += s;
    if (m_820 > 0.5f)
        HearEntry(m_0->m_8, m_0->m_c)->m_74c = 0;
    COM_EXCP_SetProc(0, 0x2da78965);
    return (float)sqrt(d2);
}

static __forceinline void AddOffset(c_Vector3 &pos, c_Vector3 off)
{
    float x = off.x;
    pos.x = x + pos.x;
    pos.y += off.y;
    pos.z += off.z;
}

static __forceinline c_Vector3 ShotFrom(c_GAM_player *p)
{
    if (p->m_14) {
        c_Vector3 *seat = &p->m_34;
        return *seat;
    }
    c_Vector3 v = p->m_d0;
    float ph = p->m_328;
    AddOffset(v, p->GetViewOffset(ph, 1));
    return v;
}

// FUNCTION: GAME 0x101a0b60
void c_GAM_ai::FillSeatCmd(s_GAM_input *in, float dt)
{
    memset(in, 0, 0xe8);
    if (G(float, this, 0xd88) > 0.0f)
        return;
    if (!G(int, this, 0x2b0))
        return;
    if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c
        && ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00()->m_74c)
        return;
    int r;
    switch (m_0->m_14) {
    case 1:
    case 2:
        r = ((c_GAM_ai7 *)this)->CheckWhileLink();
        break;
    case 3: {
        c_GAM_mwp *gun = m_0->m_1c->m_a0;
        if (gun && ((c_GAM_ai7 *)this)->ShootMounted(gun, dt)) {
            G(int, in, 0x78) = 1;
            G(int, in, 0x74) = 1;
        }
        return;
    }
    case 4:
        if (((c_GAM_ai7 *)this)->ShootMounted(m_0->m_18, dt)) {
            G(int, in, 0x78) = 1;
            G(int, in, 0x74) = 1;
        }
        break;
    default:
        return;
    }
    if (!r)
        return;
    switch (G(int, this, 0x2b4)) {
    case 1: {
        c_Vector3 from = ShotFrom(m_0);
        c_Vector3 to = G(c_Vector3, this, 0x2bc);
        V_AddTo(to, G(c_Vector3, this, 0x2cc));
        if (GAM_1019e030(&from, &to, m_0)) {
            G(int, in, 0x78) = 1;
            G(int, in, 0x74) = 1;
            G(c_Vector3, in, 0xdc) = to;
            GAM_AiSay(m_0, 5, 1.0f, 0, 0);
            G(int, this, 0xc64) = 1;
            G(int, this, 0xc68) = G(int, this, 0x2b8);
        }
        break;
    }
    }
}

static __forceinline s_GAM_wpnDef99 *WpnDef(c_GAM_player *p)
{
    c_weap *w = p->GetWeapon();
    if (w == 0)
        return 0;
    return w->m_0;
}

static __forceinline float VecDist(c_Vector3 a, c_Vector3 b)
{
    float d = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    d = (float)sqrt(d * d + dy * dy + dz * dz);
    return d;
}

static __forceinline void SetShootMode(c_GAM_ai7 *ai, s_GAM_wpnEntry *e)
{
    ai->m_1b8 = (int)e;
    ai->m_1bc = 1;
    ai->m_1c4 = 0;
    ai->m_1c0 = 0;
}

// FUNCTION: GAME 0x101a5840
int c_GAM_ai7::Func_101a5840(c_Vector3 *pos)
{
    s_GAM_wpnDef99 *def = WpnDef(m_0);
    if (def == 0)
        return 0;

    s_GAM_wpnEntry *list[8];
    unsigned int n = 0;
    unsigned int i, j;

    if (m_1d8 > 0.0f) {
        i = 0;
        while (i < def->m_110) {
            s_GAM_wpnBatch *b = &def->m_114[i];
            j = 0;
            while (j < b->m_bc) {
                s_GAM_wpnEntry *e = &b->m_c0[j];
                if (e->m_0 == 0.0f && e->m_4 == 0.0f)
                    list[n++] = e;
                j++;
            }
            i++;
        }
    } else if (m_280 != 0) {
        i = 0;
        while (i < def->m_110) {
            s_GAM_wpnBatch *b = &def->m_114[i];
            j = 0;
            while (j < b->m_bc) {
                s_GAM_wpnEntry *e = &b->m_c0[j];
                if (e->m_0 < 0.0f && e->m_4 < 0.0f)
                    list[n++] = e;
                j++;
            }
            i++;
        }
    } else {
        float d = VecDist(m_0->m_d0, *pos);

        i = 0;
        while (i < def->m_110) {
            s_GAM_wpnBatch *b = &def->m_114[i];
            j = 0;
            while (j < b->m_bc) {
                s_GAM_wpnEntry *e = &b->m_c0[j];
                if (e->m_0 <= d && e->m_4 >= d)
                    list[n++] = e;
                j++;
            }
            i++;
        }
    }

    if (n == 0)
        return 0;
    SetShootMode(this, list[rand() % n]);
    return 1;
}

// STUB: GAME 0x1019a550 matrix transform code differs
void s_GAM_aiS::Func_1019a550(int anim, float ang)
{
    m_20 = 0;
    m_50 = 0;
    m_60 = 0;
    m_170 = 0;
    UpdateOcc();
    c_Vector3 h0;
    COM_Stream_GetHipsPosition((c_ske_stream *)g_10804014[0xcb]->m_4, 0, &h0);
    m_e38 = ang;
    m_e1c = 2;
    m_e2c = anim;
    s_GAM_streamW *s = g_10804014[anim]->m_4;
    m_e30 = 0;
    m_e34 = (float)(s->m_0->m_c - 1) / s->m_0->m_8;
    c_Vector3 h1;
    COM_Stream_GetHipsPosition((c_ske_stream *)s, s->m_0->m_c - 1, &h1);
    c_Vector3 d;
    d.x = h1.x - h0.x;
    d.y = h1.y - h0.y;
    d.z = h1.z - h0.z;
    s_GAM_mat m;
    m.SetRotZ(ang);
    d = GAM_Xform(&m, d);
    c_Vector3 p = m_0->m_d0;
    c_Vector3 q;
    q.x = m_e20.x - p.x;
    q.y = m_e20.y - p.y;
    q.z = m_e20.z - p.z;
    q.x -= d.x;
    q.y -= d.y;
    q.z -= d.z;
    m_e3c = q;
    m_e48 = m_0->m_d0;
    c_GAM_player *pl = m_0;
    if (pl->m_304) {
        for (unsigned int i = 0; i < 3; i++) {
            pl->m_304->m_38[i] = *pl->GetSphere(1, i);
            V_AddTo(pl->m_304->m_38[i].m_pos, m_e20);
        }
        pl->m_304->m_24 = pl->m_228;
        V_AddTo(pl->m_304->m_24.m_pos, m_e20);
    }
}

class c_GAM_aiCfg {
public:
    void Init(void *p);                             // 0x10194270
    void Init(int a);                               // 0x101941a0
    void UpdateOcc();                               // 0x101a4040
};
#define I(off) (*(int *)((char *)this + (off)))
#define F(off) (*(float *)((char *)this + (off)))
struct s_GAM_cfg5 { int m_0, m_4, m_8, m_c, m_10; };
struct s_GAM_cfg4 { int m_0, m_4, m_8, m_c; };
struct s_GAM_cfg9 { int m_0[9]; };
struct s_GAM_cfg3 { int m_0, m_4, m_8; };
struct s_GAM_cfgB { void *m_0; int m_4[10]; };
#define S(type, off) (*(type *)((char *)this + (off)))

// STUB: GAME 0x10194270 register allocation
void c_GAM_aiCfg::Init(void *p)
{
    if (I(0x278)) {
        HeapFree(g_1077774c, 0, S(void *, 0x278));
        I(0x278) = 0;
    }
    I(0x270) = 0;
    I(0x274) = 0;
    memset(this, 0, 0xe9c);
    S(void *, 0) = p;
    I(0x20) = 0;
    I(0x3c) = 0;
    I(0x30) = 0;
    F(0x34) = 10.0f;
    I(0x50) = 0;
    I(0xe90) = 0;
    I(0x2b4) = 0;
    I(0x18c) = 0;
    I(0x1b4) = -1;
    I(0x1d8) = 0;
    I(0x1cc) = 0;
    I(0x170) = 0;
    UpdateOcc();
    I(0x27c) = 1;
    I(0x2b0) = 1;
    ((c_GAM_aiCfg *)((char *)this + 0xb44))->Init((int)p);
    F(0xbc4) = 1.0f;
    F(0xbcc) = 1.0f;
    F(0xbc8) = 1.0f;
    F(0xbd0) = 1.0f;
    S(void *, 0x318) = p;
    I(0x320) = 0;
    I(0x324) = 0;
    I(0x328) = 0;
    ((s_GAM_cfg5 *)((char *)this + 0x320))->m_4 = 0;
    I(0x32c) = 0;
    I(0xb30) = 0x7f7fffff;
    I(0xb34) = 0;
    s_GAM_cfg5 *cfg5 = (s_GAM_cfg5 *)((char *)this + 0x1b8);
    memset(cfg5, 0, sizeof(*cfg5));
    cfg5->m_4 = 4;
    s_GAM_cfg4 *cfg4 = (s_GAM_cfg4 *)((char *)this + 0x2e4);
    memset(cfg4, 0, sizeof(*cfg4));
    memset(&S(s_GAM_cfg9, 0x1e8), 0, sizeof(s_GAM_cfg9));
    I(0x20c) = 1;
    I(0x284) = 0;
    I(0x280) = 0;
    I(0x314) = 1;
    float r = (float)rand();
    F(0xbdc) = 1.0f;
    I(0xbe0) = 0;
    I(0xc30) = 100;
    F(0xc34) = 1.0f;
    I(0xc38) = 0;
    I(0xc04) = 0;
    F(0x29c) = (r * 6.10370189e-05f - 1.0f) * 2.4f + 12.0f;
    I(0xc0c) = 0;
    r = (float)rand();
    I(0xc6c) = 2;
    I(0xc70) = 0;
    I(0xc7c) = 0;
    I(0xc78) = 0;
    I(0xcc0) = 0;
    I(0xd88) = 0;
    I(0xd8c) = 0;
    I(0xdb4) = 0;
    S(short, 0xdb8) = 0;
    F(0xc08) = (r * 6.10370189e-05f - 1.0f) * 2.0f + 5.0f;
    memset(&S(s_GAM_cfg3, 0xdbc), 0, sizeof(s_GAM_cfg3));
    r = (float)rand();
    void *owner = S(void *, 0);
    F(0xdd0) = 20.0f;
    F(0x38) = 0.3f;
    F(0xdc8) = r * 3.05185094e-05f;
    memset(&S(s_GAM_cfgB, 0xdd8), 0, sizeof(s_GAM_cfgB));
    S(s_GAM_cfgB, 0xdd8).m_0 = owner;
    I(0xe04) = 0;
    I(0xe58) = 0;
    I(0xe5c) = 0;
    I(0xe6c) = 0;
    I(0xe94) = 0;
    memset(&S(s_GAM_cfg5, 0xe74), 0, sizeof(s_GAM_cfg5));
    I(0xe88) = 0;
    I(0xe98) = 0;
}
