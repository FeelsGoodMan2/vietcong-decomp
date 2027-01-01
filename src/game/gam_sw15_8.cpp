// Voice positions, ladder movement, AI mines and cover, spectator cameras, class menu, main tick.
#include <windows.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void operator+=(c_Vector3 v);                   // 0x100264c0
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_DistSqV(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Dist2Sq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    float r = V_Len3(x, y, z);
    return r;
}
inline c_Vector3 V_SubR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_SubVV(const c_Vector3 &p, const c_Vector3 &q)
{
    c_Vector3 r;
    c_Vector3 a = p;
    c_Vector3 b = q;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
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
inline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}
inline float GAM_Rnd(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
struct s_GAM_mat { float m[4][4]; };
inline c_Vector3 GAM_MatMul(const c_Vector3 &v, const s_GAM_mat *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (m->m[0][3] * v.x + m->m[1][3] * v.y + m->m[2][3] * v.z + m->m[3][3]);
    r.x = (m->m[0][0] * v.x + m->m[1][0] * v.y + m->m[2][0] * v.z + m->m[3][0]) * w;
    r.y = (m->m[0][1] * v.x + m->m[1][1] * v.y + m->m[2][1] * v.z + m->m[3][1]) * w;
    r.z = (m->m[0][2] * v.x + m->m[1][2] * v.y + m->m[2][2] * v.z + m->m[3][2]) * w;
    return r;
}
inline c_Vector3 GAM_MatPos(const s_GAM_mat *m)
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

#define GAM_MIN(a, b) ((a) < (b) ? (a) : (b))
struct s_NOD;
struct s_COL_obj;
class c_PHS_do;
class c_ske_skelet;
class c_ISKE { public: c_ske_skelet *m_0; };
struct s_COM_SceneLightFog { int m_0; int _04[2]; float m_c; float m_10; };
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);
__declspec(dllimport) float COM_InterpolateAngles(float a, float b, float t);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) s_COM_SceneLightFog *COM_REN_GetSceneLightFog();
__declspec(dllimport) void BES_FindNodNameBeginEntity(s_NOD *n, char *name, unsigned long len, s_NOD **out, unsigned long *num, unsigned long max);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *out);
__declspec(dllimport) void INP_ClearAllDevices();
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_PROF2_Begin(unsigned long a);
__declspec(dllimport) void COM_PROF2_End(unsigned long a);
__declspec(dllimport) void PHS_DoTick(float dt);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) unsigned long *COM_LDR_Get(unsigned long i);
__declspec(dllimport) int INP_GetMouseExclusive();
__declspec(dllimport) void INP_MouseSwitchCoopMode(int on);

extern HANDLE g_1077774c;
struct s_GAM_camera { c_Vector3 m_0; int _0c[2]; float m_14; };
class c_GAM_render {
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
    virtual s_GAM_camera *GetCamera();
#define V4X(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    V4X(29) V4X(33) V4X(37) V4X(41) V4X(45) V4X(49) V4X(53) V4X(57) V4X(61) V4X(65) V4X(69) V4X(73)
    V4X(77) V4X(81) V4X(85) V4X(89) V4X(93) V4X(97)
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void Tick(float dt);
};
extern c_GAM_render *g_1077748c;

struct s_GAM_state { int _00[2]; float m_8; };
class c_GAM_weapon { public: int CanReload(); };    // 0x101ca6a0
struct s_GAM_input {
    float m_0, m_4, m_8, m_c, m_10;
    int _14[53];
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    int IsDead();                                   // 0x1018cc80
    void Set_830(int v);                            // 0x1017bd00
    void FilterInput(s_GAM_input *in);              // 0x1017f3c0
    void Sabotage();                                // 0x10181340
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930
    void UpdateMove(float dt);
    c_Vector3 ViewPos(int a)
    {
        if (m_14)
            return m_34;
        c_Vector3 r = m_d0;
        float t = m_328;
        r += GetViewOffset(t, a);
        return r;
    }

    int _00;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;
    int _18[7];
    c_Vector3 m_34;
    int _40[8];
    int m_60;
    int m_64;
    float m_68;
    float m_6c;
    float m_70;
    float m_74;
    float m_78;
    float m_7c;
    float m_80;
    int _84;
    int m_88;
    float m_8c;
    int _90;
    int m_94;
    c_Vector3 m_98;
    c_Vector3 m_a4;
    c_Vector3 m_b0;
    c_Vector3 m_bc;
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[3];
    float m_f4;
    int _f8;
    float m_fc;
    float m_100;
    float m_104;
    int _108[114];
    s_GAM_state *m_2d0;
    int _2d4[15];
    int m_310;
    int _314[5];
    float m_328;
    int _32c[19];
    c_ISKE *m_378;
    int _37c[51];
    c_GAM_weapon *m_448;
    int _44c[19];
    s_COL_obj *m_498;
    int _49c[25];
    int m_500;
    int _504;
    int m_508;
    int m_50c;
    float m_510;
    float m_514;
    float m_518;
    float m_51c;
    float m_520;
    int _524[343];
    float m_a80;
    int _a84[13];
    float m_ab8;
};
extern c_GAM_player *g_1080d458;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];

struct s_GAM_mpPl { int m_id; int _04[60]; c_GAM_player *m_f4; int _f8[3194]; int m_32e0; };
extern s_GAM_mpPl *g_107ae9c8[64];
inline s_GAM_mpPl *GNET_Find(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}
struct s_GAM_voiceMsg {
    char *m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    float m_18;
    c_Vector3 m_1c;
};
struct s_GAM_camSrc { c_Vector3 m_0; int _0c[6]; c_Vector3 m_24; c_Vector3 m_30; };
extern s_GAM_camSrc g_10800a38;
s_GAM_mat *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, s_GAM_mat *m); // 0x10028c80
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640

// STUB: GAME 0x10162d40 stack slots of the vector temporaries
int GAM_VoiceProc(unsigned int msg, int id, s_GAM_voiceMsg *v)
{
    s_GAM_mpPl *pl;
    switch (msg) {
    case 0x10:
        OSI_Set("RECORD_ON");
        return 1;
    case 1: {
        c_Vector3 pos, right;
        s_GAM_mat m;
        pl = GNET_Find(id);
        if (!pl)
            return 2;
        c_GAM_player *p = pl->m_f4;
        if (!p)
            return 3;
        pos = p->Get_d0();
        pos.z += 1.0f;
        pos = V_SubV(pos, g_10800a38.m_0);
        right = V_Cross(g_10800a38.m_24, g_10800a38.m_30);
        GAM_MatFromAxes(&right, &g_10800a38.m_24, &g_10800a38.m_30, &m);
        pos.x = -pos.x;
        c_Vector3 t = GAM_MatMul(pos, &m);
        v->m_8 = g_1080d458 && !g_1080d458->IsDead() ? 1 : 0;
        v->m_10 = p->IsDead() == 0;
        v->m_1c.x = -t.x;
        v->m_1c.y = t.y;
        v->m_1c.z = t.z;
        v->m_18 = V_Len3(t.x, t.y, t.z);
        return 1;
    }
    case 0x20:
        OSI_Set("RECORD_OFF");
        return 1;
    case 0x200:
        pl = GNET_Find(id);
        if (!pl)
            return 2;
        pl->m_32e0 = v->m_14;
        if (pl->m_f4) {
            if (v->m_14)
                pl->m_f4->Set_830(3);
            else
                pl->m_f4->Set_830(0);
        }
        return 1;
    case 0x100:
        *v->m_0 = 0x64;
        GAM_CliSend(id, v->m_0, v->m_4, v->m_c, 0);
        return 1;
    }
    return 1;
}

void GAM_GetInput(s_GAM_input *in, float dt);       // 0x10175ef0
class c_GAM_animSnd {
public:
    void Play(c_GAM_player *p, float t0, float t1, float len, int a); // 0x10177250
};
inline float GAM_Axis(float a, float m, float k) { return a * m * k; }

// STUB: GAME 0x1017bff0 clamp copies the value before the compare
void c_GAM_player::UpdateMove(float dt)
{
    s_GAM_input in;
    float lim, k, k1, old, mv;
    switch (m_4) {
    default:
        memset(&in, 0, sizeof(in));
        break;
    case 1:
        GAM_GetInput(&in, dt);
        FilterInput(&in);
        break;
    }
    mv = GAM_Axis(in.m_c, in.m_0, -0.01f);
    m_78 += mv + GAM_Axis(in.m_10, in.m_0, 0.01f);
    mv = GAM_Axis(in.m_4, in.m_0, -0.01f);
    m_74 += mv + GAM_Axis(in.m_8, in.m_0, 0.01f);
    lim = m_7c - 1.0f;
    m_78 = m_78 > lim ? m_78 : lim;
    lim = m_7c + 1.0f;
    m_78 = m_78 < lim ? m_78 : lim;
    lim = m_80 - 1.6f;
    m_74 = m_74 > lim ? m_74 : lim;
    lim = m_80 + 1.6f;
    m_74 = m_74 < lim ? m_74 : lim;
    switch (m_64) {
    case 0:
        m_68 += dt;
        if (m_68 < 0.2f) {
            k = m_68 * 5.0f;
            k1 = 1.0f - k;
            m_d0 = V_Add(V_Scale(m_a4, k), V_Scale(m_98, k1));
            m_100 = m_104 = m_fc = COM_InterpolateAngles(m_6c, m_70, k);
            return;
        }
        m_64 = 1;
        m_68 = 0.0f;
    case 1:
        old = m_68;
        m_68 += dt;
        if (m_88)
            ((c_GAM_animSnd *)m_88)->Play(this, old, m_68, m_8c, 1);
        k = m_68 / m_8c;
        m_d0 = V_Add(m_a4, V_Scale(m_bc, k));
        m_100 = m_104 = m_fc = m_70;
        if (m_68 < m_8c)
            return;
        m_64 = 2;
        m_68 = 0.0f;
    case 2:
        m_310 = 0;
        switch (m_94) {
        case 1:
            m_328 = 1.0f;
            m_50c = 200;
            break;
        case 0:
            m_328 = 0.0f;
            m_50c = 0;
            break;
        }
        m_51c = 1.0f;
        m_520 = 1.0f;
        m_500 = 1;
        m_510 = 0.0f;
        m_514 = 0.0f;
        m_508 = 0;
        m_518 = 0.3f;
        m_d0 = m_b0;
        COL_OBJ_SetPos(m_498, &m_d0);
        memset(&m_dc, 0, sizeof(m_dc));
        m_dc.z = -1.0f;
        if (this == g_1080d458) {
            m_f4 = m_78;
            m_100 = m_104 = m_fc = m_74;
        }
        m_60 = 0;
        break;
    }
}

struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW { int _00; s_GAM_animInfo **m_4; };
extern s_GAM_animW *g_10804014[];
inline float GAM_AnimLen(int id) { return ((*g_10804014[id]->m_4)->m_frames - 1) / (*g_10804014[id]->m_4)->m_fps; }
extern int g_1021105c[];

class c_GAM_ai {
public:
    void Func_101a4040();                           // 0x101a4040
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    c_GAM_player *FindMine(float best, float r, c_Vector3 *pos); // 0x101a7540
    void LookAt(c_Vector3 *v, float t, int a, int b); // 0x101a9fb0
    int Func_1019ea00(int a, float b);              // 0x1019ea00
    void SetSpread(float amp, float dist, int none); // 0x10196800
    void UpdateBody(float dt);
    int CanSee(c_GAM_player *o, float dist, int need);
    int TryGrenade();
    void Reset()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        Func_101a4040();
    }
    float ViewDist()
    {
        float d = FLT_MAX;
        s_COM_SceneLightFog *f = COM_REN_GetSceneLightFog();
        if (f->m_0)
            d = (f->m_10 - f->m_c) * 0.85f + f->m_c;
        d = GAM_MIN(d, g_1077748c->GetCamera()->m_14);
        return GAM_MIN(d, m_b44);
    }

    c_GAM_player *m_0;
    int _04[7];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    int _64[67];
    int m_170;
    int _174[3];
    c_Vector3 m_180;
    int _18c[43];
    int m_238;
    int _23c;
    int m_240;
    int _244[14];
    int m_27c;
    int _280[13];
    int m_2b4;
    int m_2b8;
    c_Vector3 m_2bc;
    float m_2c8;
    c_Vector3 m_2cc;
    float m_2d8;
    int m_2dc;
    int _2e0;
    int m_2e4;
    int m_2e8;
    int m_2ec;
    int _2f0[14];
    int m_328;
    int _32c[516];
    float m_b3c;
    int m_b40;
    float m_b44;
    int _b48[4];
    float m_b58;
    int _b5c[2];
    float m_b64;
    float m_b68;
    int _b6c[65];
    int m_c70;
    int _c74[69];
    float m_d88;
    int _d8c[32];
    c_GAM_player *m_e0c;
    float m_e10;
    float m_e14;
    int m_e18;
    int _e1c[14];
    int m_e54;
};

static __forceinline void SetFloat(float &dst, float v)
{
    dst = v;
}

// FUNCTION: GAME 0x101a76c0
void c_GAM_ai::UpdateBody(float dt)
{
    c_Vector3 v;
    int kind = 0;
    if (m_328 || m_238 != 3 || !m_27c) {
        m_e0c = 0;
        m_e10 = 0.0f;
        m_e14 = 0.0f;
        return;
    }
    if (m_c70)
        return;
    if (m_e10 > 0.0f) {
        if (!m_e0c) {
            m_e10 = 0.0f;
            m_e14 = 0.0f;
        } else {
            SKE_GetBoneEndLoc(m_e0c->m_378->m_0, 0x17, &v);
            if (m_e14 > 0.0f) {
                float old = m_e14;
                dt = m_e14 - dt;
                m_e14 = dt;
                if (old > 1.5f && dt <= 1.5f) {
                    m_2bc = v;
                    m_2b4 = 2;
                    m_2b8 = 0;
                    SetFloat(m_2c8, m_0->m_328);
                    memset(&m_2cc, 0, sizeof(m_2cc));
                    m_2d8 = 0.5f;
                    m_2dc = 1;
                }
                m_b40 = 2;
                m_b3c = 3.0f;
            } else {
                m_e10 -= dt;
                if (!(m_e10 > 0.0f)) {
                    m_e0c = 0;
                    goto none;
                }
            }
            if (m_e14 > 0.0f)
                kind = 1;
            LookAt(&v, m_e10, kind, 6);
            return;
        }
    }
none:
    if (m_e0c) {
        SKE_GetBoneEndLoc(m_e0c->m_378->m_0, 4, &v);
        if (V_Dist2Sq(v, m_0->m_d0) < 0.3f && V_LenSq(m_0->m_dc.x, m_0->m_dc.y, m_0->m_dc.z) < 0.8f) {
            Reset();
            m_e18 = rand() % 3 + 0x391;
            m_e10 = GAM_AnimLen(m_e18);
            if (rand() % 8 == 4) {
                m_e14 = 3.0f;
                m_0->m_ab8 = m_e10 + 3.0f;
            } else
                SetFloat(m_0->m_ab8, m_e10);
            return;
        }
        if (m_170 != 1 || !((float)fabs(v.x - m_180.x) < 1.0f) || !((float)fabs(v.y - m_180.y) < 1.0f)
            || !((float)fabs(v.z - m_180.z) < 1.0f)) {
            MoveTo(&v, -1, 0.0f);
            m_e54 = 1;
        }
    }
    if (m_e0c)
        return;
    c_GAM_player *p = FindMine(100.0f, 20.0f, &g_1080d458->m_d0);
    if (p) {
        m_e10 = 0.0f;
        m_e0c = p;
        p->m_c8 |= 0x200000;
        m_240 = 0;
        m_2e8 = 0;
        m_2ec = 0;
        m_2e4 = 2;
        return;
    }
    m_238 = 1;
}

struct s_GAM_mat;
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat *m);                    // 0x10032ee0
    int _00[3];
    s_GAM_mat m_c;
};
struct s_GAM_treeEnt { char m_0; char _01[3]; int m_4; };
struct s_GAM_tree {
    int _00;
    c_GAM_wnode *m_4;
    char m_8[0x50];
    int m_58;
    int _5c[3];
    unsigned int m_68;
    s_GAM_tree **m_6c;
    int _70[3];
    int m_7c;
    s_GAM_treeEnt *m_80;
    int _84[5];
    int m_98;
};
extern s_NOD *g_1022fc90;
int SC_ggi(unsigned int id);                        // 0x101b8c00
void GAM_TreeCollect(s_GAM_tree *t, char c, s_GAM_tree **out, unsigned int *n, unsigned int max); // 0x10148be0
inline void GAM_TreeCollect1(s_GAM_tree *t, char c, s_GAM_tree **out, unsigned int *n, unsigned int max)
{
    if (t->m_7c == 0x105 && t->m_80 && t->m_80->m_0 == c && *n < max) {
        out[*n] = t;
        (*n)++;
    }
    for (unsigned int i = 0; i < t->m_68; i++)
        if (t->m_6c[i]->m_58 & 8)
            GAM_TreeCollect(t->m_6c[i], c, out, n, max);
}
struct s_GAM_specCam {
    c_Vector3 m_0;
    float m_c;
    float m_10;
    int m_14;
    unsigned short *m_18;
    float m_1c;
};
class c_GAM_spect {
public:
    void LoadCams();
    int _00[3];
    unsigned int m_c;
    int m_10;
    s_GAM_specCam *m_14;
    int _18[406];
    char m_670;
};

// STUB: GAME 0x10148c60 side letter and loop counter in registers instead of the stack
void c_GAM_spect::LoadCams()
{
    char c;
    char name[8];
    s_GAM_tree *list[20];
    s_GAM_mat m, m2;
    unsigned long n;
    unsigned int i;
    c_Vector3 v, p, d;
    if (m_670)
        c = m_670;
    else {
        switch (SC_ggi(0x1f3)) {
        case 8:
            c = 'R';
            break;
        case 5:
            c = 'C';
            break;
        case 3:
            c = 'A';
            break;
        default:
            return;
        }
    }
    sprintf(name, "Cam%c", c);
    n = 0;
    BES_FindNodNameBeginEntity(g_1022fc90, name, 4, (s_NOD **)list, &n, 20);
    s_GAM_tree *root = (s_GAM_tree *)g_1022fc90;
    if (root) {
        i = 0;
        GAM_TreeCollect1(root, c, &list[n], &i, 20 - n);
        n += i;
    }
    if (!n)
        return;
    m_c = n;
    m_10 = 0;
    m_14 = (s_GAM_specCam *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_specCam));
    for (i = 0; i < m_c; i++) {
        c_GAM_wnode *w = list[i]->m_4;
        w->GetWorld(&m);
        m_14[i].m_0 = GAM_MatPos(&w->m_c);
        m_14[i].m_18 = 0;
        if (list[i]->m_7c == 0x105) {
            m_14[i].m_14 = list[i]->m_80->m_4;
            if (!m_14[i].m_14)
                m_14[i].m_14 = list[i]->m_98 - 0x10000000;
            m_14[i].m_18 = (unsigned short *)HeapAlloc(g_1077774c, 0, strlen(list[i]->m_8) * 2 + 2);
            UNI_AnsiToUni(list[i]->m_8, m_14[i].m_18);
        } else
            m_14[i].m_14 = atoi(list[i]->m_8 + 5);
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        w = list[i]->m_4;
        w->GetWorld(&m2);
        p = GAM_MatMul(v, &w->m_c);
        d = V_SubV(p, m_14[i].m_0);
        m_14[i].m_10 = -(float)atan2(d.x, d.y);
        m_14[i].m_c = -(float)atan2(d.z, sqrt(d.x * d.x + d.y * d.y));
        m_14[i].m_1c = 1.0f;
    }
}

inline float GAM_Sq(float a) { return a * a; }

// STUB: GAME 0x101a5b20 stack slots of the angles
int c_GAM_ai::CanSee(c_GAM_player *o, float dist, int need)
{
    float maxd, d2, fov;
    int vis;
    c_Vector3 d, eye, b;
    maxd = GAM_MIN(GAM_Sq(ViewDist()), dist * dist);
    if ((~o->m_c8 & 0x2000) && !(o->m_cc & 1)) {
        c_GAM_player *me = m_0;
        vis = 0;
        d2 = V_DistSqV(o->m_d0, me->m_d0);
        if (d2 < maxd) {
            fov = ((float)sqrt(d2) < 10.0f ? m_b68 : m_b64) * 0.5f;
            d = V_SubVV(o->m_d0, me->m_d0);
            float a = (float)atan2(d.x, d.y);
            float ang = me->m_fc;
            if ((float)fabs(COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(ang), COM_hlp_SetZero2Pi(a))) < fov) {
                eye = me->ViewPos(1);
                for (int *t = g_1021105c; *t != -1; t++) {
                    SKE_GetBoneEndLoc(o->m_378->m_0, *t, &b);
                    d = V_SubR(b, eye);
                    if (!COL_GetLineCollision(&eye, &d, 1, 0, 0)) {
                        vis++;
                        if (vis == need)
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// STUB: GAME 0x1019f4f0 register rotation and scheduling in the normalise
int c_GAM_ai::TryGrenade()
{
    c_Vector3 d, e, p;
    float l;
    if (m_2b4 || m_d88 > 0.0f || !m_0->m_448 || !m_0->m_448->CanReload())
        return 0;
    if (m_0->m_a80 > 0.1f && V_LenSq(m_0->m_dc.x, m_0->m_dc.y, m_0->m_dc.z) > 0.001f)
        return 0;
    if (Func_1019ea00(1, 50.0f))
        return 1;
    m_0->GetDir(&d, 0, 0);
    d.z = 0.0f;
    l = (float)sqrt(d.x * d.x + d.y * d.y);
    if (l > 0.0f) {
        l = 1.0f / l;
        d.x *= l;
        d.y *= l;
        d.z = 0.0f;
    }
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *o = g_1080c774[i];
        if (o->m_8 == m_0->m_8 && V_DistSq(o->m_d0, m_0->m_d0) < 4.0f) {
            e = V_SubVV(o->m_d0, m_0->m_d0);
            l = V_Len3(e.x, e.y, e.z);
            if (l > 0.0f) {
                l = 1.0f / l;
                e.x *= l;
                e.y *= l;
                e.z *= l;
            }
            if (e.x * d.x + e.y * d.y + e.z * d.z > 0.3f)
                return 0;
        }
    }
    d.x *= 5.0f;
    d.y *= 5.0f;
    d.z = 15.0f;
    p = V_Add(m_0->ViewPos(1), d);
    m_2b4 = 2;
    m_2b8 = 0;
    m_2bc = p;
    m_2c8 = m_0->m_328;
    SetSpread(m_b58, V_Dist(p, m_0->m_d0), 0);
    return 0;
}

struct s_GAM_spawn {
    int _00[5];
    float m_14[20];
    float m_64[9];
    float m_88;
    float m_8c;
    unsigned int m_90;
    int _94[24];
};
extern s_GAM_spawn g_10797df0[2][40];
struct s_GAM_memList { int m_0; int m_4; unsigned int m_num; struct { void *a, *b; } m_c[1]; };
extern s_GAM_memList g_10779350;
struct s_GAM_clsTab { int m_id; unsigned int m_num; int m_cls[20]; };
extern s_GAM_clsTab g_1020da94[2];
extern int g_107ad074;
extern int g_107c0f4c;
extern unsigned int g_107c0f58;
struct s_GAM_wpDef { int _00[29]; int m_74; };
extern s_GAM_wpDef *g_10830024[0xa0];
class c_GAM_client { public: void Send1f(char v); int _00[8]; int m_20; }; // 0x10163310
extern c_GAM_client *g_107c0fa0;
int GAM_ActiveSide();                               // 0x100367d0
void GAM_101264b0();                                // 0x101264b0
int GAM_PlaySound5(unsigned long id);               // 0x101263f0
void GAM_ApplyLoadout(int a);                       // 0x10162310
int GAM_PickSide(c_GAM_client *self);               // 0x10164aa0
inline int GAM_WeapId(s_GAM_spawn *s, float x)
{
    float f = x / s->m_8c - s->m_88;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GetWeap() failed");
    return 0;
}
#define GAM_FREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

class c_GAM_joinMenu {
public:
    int SetPage(int key, int snd);
    void Join(int force);                           // 0x1013cf00
    int GetInfo(void *out);                         // 0x1013d530
    int m_0;
    int m_4;
    int _08[2];
    int m_10;
    int m_14;
    int m_18;
    int _1c[114];
    int m_1e4[17];
    float m_228;
};

// FUNCTION: GAME 0x1013da00
int c_GAM_joinMenu::SetPage(int key, int snd)
{
    unsigned int i;
    if (g_1080d458)
        g_1080d458->m_c8 |= 4;
    INP_ClearAllDevices();
    GAM_101264b0();
    for (i = 0; i < g_10779350.m_num; i++) {
        GAM_FREE(g_10779350.m_c[i].a)
        GAM_FREE(g_10779350.m_c[i].b)
    }
    g_10779350.m_4 = -1;
    g_10779350.m_0 = -1;
    if (snd)
        GAM_PlaySound5(0x2b5c);
    switch (m_0) {
    case 3:
        switch (key) {
        case 11:
            return 0;
        case 12:
            return 0;
        }
        if ((unsigned int)key < g_10797df0[GAM_ActiveSide()][m_14].m_90) {
            s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
            m_18 = GAM_WeapId(s, s->m_64[key]);
        } else
            m_18 = 0;
        m_0 = 0;
        g_1020da94[1].m_num = 20;
        for (i = 0; i < 20; i++) {
            s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
            int w = GAM_WeapId(s, s->m_14[i]);
            g_1020da94[1].m_cls[i] = w;
            if (w && g_10830024[w] && g_10830024[w]->m_74 == 10 && !g_107ad074)
                g_1020da94[1].m_cls[i] = 0;
        }
        g_1020da94[1].m_cls[2] = m_18;
        GAM_ApplyLoadout(0);
        if (g_107c0f58 == 7) {
            g_107c0f58 = 8;
            g_107c0fa0->m_20 = 3;
        }
        return 0;
    case 2:
        if (!g_107c0fa0)
            return 0;
        if ((unsigned int)key < 11 || (unsigned int)key > 12) {
            COM_EXCP_SetProc(2, 2);
            g_107c0fa0->Send1f((char)m_1e4[key]);
            m_0 = 5;
            m_228 = 90.0f;
            return 0;
        }
        m_0 = 0;
        return 0;
    case 1:
        switch (key) {
        case 1:
            m_10 = 0;
            break;
        case 3:
            m_10 = 1;
            break;
        case 9: {
            char b;
            g_107c0f58 = 9;
            b = 0x60;
            GAM_CliSend(g_107c0f4c, &b, 1, 1, 0);
            m_0 = 0;
            return 1;
        }
        case 11:
            m_10 = GAM_PickSide(g_107c0fa0);
            break;
        case 12:
            m_0 = 0;
            return 0;
        default:
            return 0;
        }
        if (m_4 && !g_107c0fa0) {
            g_1020da94[0].m_id = m_10;
            g_1020da94[0].m_num = 0;
            memset(g_1020da94[0].m_cls, 0, sizeof(g_1020da94[0].m_cls));
            g_1020da94[1] = g_1020da94[0];
            g_107c0f58 = 6;
        } else {
            if (g_107c0f58 < 7)
                g_107c0f58 = 7;
            g_1020da94[1].m_id = m_10;
            g_1020da94[1].m_num = 0;
            memset(g_1020da94[1].m_cls, 0, sizeof(g_1020da94[1].m_cls));
        }
        Join(m_4);
        return 1;
    }
    return 0;
}

extern int g_10777858;
extern float g_10777714;
extern int g_107774bc;
extern float g_10777748;
extern int g_10779258;
extern float g_1077832c;
extern int g_10777c94[36];
struct s_GAM_keySnd { int m_key; int _04; };
extern s_GAM_keySnd g_1020a21c[36];
extern int g_1020a338[12];
extern int g_10797180;
extern c_GAM_joinMenu g_107965d8;
class c_GAM_tracers { public: void Tick(float dt); }; // 0x100d9a60
extern c_GAM_tracers g_106c90d8;
class c_GAM_breath { public: void Tick(float dt); }; // 0x101c2790
extern c_GAM_breath g_108125f0;
void GAM_101ab820(float dt);                        // 0x101ab820
void GAM_100310e0(float dt);                        // 0x100310e0
void GAM_10138dc0(float dt);                        // 0x10138dc0
void GAM_10086ea0(float dt);                        // 0x10086ea0
void GAM_100e6830(float dt);                        // 0x100e6830
void GAM_PLAY_Scene_DoTick(float dt, int all);      // 0x100cf910
void GAM_FrameTick(float dt);                       // 0x10131af0

// STUB: GAME 0x10131f10 push scheduling around the z offset
void GAM_MainTick()
{
    int excl;
    c_Vector3 v;
    switch (g_10777858) {
    case 1:
    case 2:
        COM_EXCP_SetProc(0, 100);
        COM_EXCP_SetProc(0, 1001);
        COM_EXCP_SetProc(0, 1002);
        if (g_10777858 == 1) {
            COM_EXCP_SetProc(0, 1003);
            COM_EXCP_SetProc(0, 1004);
        } else {
            COM_EXCP_SetProc(0, 1005);
            COM_PROF2_Begin(0x14);
            GAM_101ab820(g_10777714);
            COM_PROF2_End(0x14);
            COM_EXCP_SetProc(0, 1006);
        }
        COM_EXCP_SetProc(0, 1007);
        COM_PROF2_Begin(0x16);
        g_1077748c->Tick(g_10777714);
        COM_PROF2_End(0x16);
        COM_EXCP_SetProc(0, 101);
        COM_PROF2_Begin(7);
        PHS_DoTick(g_10777714);
        COM_PROF2_End(7);
        COM_EXCP_SetProc(0, 102);
        COM_PROF2_Begin(0x15);
        if (g_107774bc) {
            g_10777748 += g_10777714;
            if (g_10777748 > 0.1f) {
                v = g_1077748c->GetCamera()->m_0;
                v.x += GAM_Rnd(5.0f);
                v.y += GAM_Rnd(5.0f);
                v.z += GAM_Rnd(1.0f);
                SNDS_PlaySound(0, g_1020a338[rand() % 12], COM_SndCtrl_Create(&v, 1, 0), 1, 0, 0x80000000, 0, 0);
            }
        }
        if (g_10779258)
            GAM_100310e0(g_10777714);
        COM_EXCP_SetProc(0, 103);
        COM_PROF2_End(0x15);
        break;
    case 3:
        g_10777714 = g_1077832c * g_10777714;
        GAM_10138dc0(g_10777714);
        break;
    case 4:
        {
            for (unsigned int i = 0; i < 36; i++) {
                if (g_10777c94[i] && INP_GetKeyJustPressed(g_1020a21c[i].m_key)) {
                    OSI_Set("Play sound: %d", g_10777c94[i]);
                    SNDS_PlaySound(0, g_10777c94[i], COM_SndCtrl_Create(&g_10800a38, 1, 0), 1, 0, 0x80000000, 0, 0);
                }
            }
        }
        break;
    case 7:
        PHS_DoTick(g_10777714);
        break;
    case 6:
        GAM_10086ea0(g_10777714);
        break;
    case 8:
        COM_EXCP_SetProc(0, 0x477af25);
        GAM_100e6830(g_10777714);
        COM_EXCP_SetProc(0, 0x477af26);
        break;
    case 16:
        GAM_100e6830(g_10777714);
        break;
    case 17:
        GAM_100e6830(g_10777714);
        GAM_PLAY_Scene_DoTick(g_10777714, 0);
        break;
    }
    COM_EXCP_SetProc(0, 104);
    GAM_FrameTick(g_10777714);
    COM_EXCP_SetProc(0, 105);
    g_108125f0.Tick(g_10777714);
    COM_PROF2_Begin(0x15);
    unsigned long *ldr = COM_LDR_Get(0);
    if (*ldr && g_1080c770 > 1) {
        g_1080c774[(unsigned int)rand() % g_1080c770]->Sabotage();
        COM_EXCP_SetProc(5, 1);
        *ldr = 0;
    }
    g_106c90d8.Tick(g_10777714);
    switch (g_10777858) {
    default:
        excl = 0;
        break;
    case 2:
        if (g_107c0f58 == 10)
            excl = 1;
        else if (g_107965d8.GetInfo(0))
            excl = 0;
        else
            excl = g_10797180 == 0;
        break;
    }
    if (excl != INP_GetMouseExclusive())
        INP_MouseSwitchCoopMode(excl);
    COM_PROF2_End(0x15);
}
