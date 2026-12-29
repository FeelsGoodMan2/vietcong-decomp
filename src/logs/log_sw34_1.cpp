// logs.dll: sound switches (sound areas) and sound controls.
#include <windows.h>
#include <math.h>
#include <string.h>

extern HANDLE g_110cb9f0;
#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct c_Vector3 {
    float x, y, z;
};
struct c_Matrix {
    float m[16];
};

inline c_Vector3 LOG_MatPos(float *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m[15];
    v.x = m[12] * w;
    v.y = m[13] * w;
    v.z = m[14] * w;
    return v;
}

inline c_Vector3 LOG_Xform(c_Vector3 v, float *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    return r;
}

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

class c_POSm {
public:
    char _00[0xc];
    float m_m[16];
    void GetMatrix(c_Matrix *out); // 0x100087b0
    inline float *Mtx()
    {
        c_Matrix t;
        GetMatrix(&t);
        return m_m;
    }
};

inline c_Vector3 LOG_XformP(c_Vector3 v, c_POSm *o)
{
    return LOG_Xform(v, o->Mtx());
}
inline c_Vector3 LOG_XformC(c_Vector3 v, c_POSm *o)
{
    return LOG_10005de0(&v, o->Mtx());
}
inline c_Vector3 LOG_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 LOG_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline void LOG_SubA(c_Vector3 &a, c_Vector3 b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}
inline float LOG_Dot(c_Vector3 a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float LOG_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}
inline float LOG_F(float f)
{
    return f;
}

struct s_NOD {
    int _00;
    c_POSm *m_pos;          // +0x04
    int _08[24];
    unsigned int m_nChild;  // +0x68
    s_NOD **m_child;        // +0x6c
    int _70[3];
    int m_type;             // +0x7c
    void *m_80;             // +0x80
};

struct s_sphere {
    c_Vector3 c;
    float r;
};

struct s_plane;
class c_PHS_do;

void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag);
int CALC_InterLinePlane(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t);
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, c_PHS_do *skip, int low);

struct s_COM_sarea {
    int _00[10];
    float m_28;
    int _2c[2];
};
extern s_COM_sarea *g_10ff7d28;

class c_COM_sndsw {
public:
    s_NOD *m_nod;           // +0x00
    int m_4;                // +0x04
    float m_8;              // +0x08
    float m_c;              // +0x0c
    unsigned long m_10;     // +0x10
    unsigned long m_14;     // +0x14
    float m_18;             // +0x18
    float m_1c;             // +0x1c
    c_Vector3 m_20;         // +0x20
    c_Vector3 m_2c;         // +0x2c
    float m_38;             // +0x38
    float m_3c;             // +0x3c
    float m_40;             // +0x40

    void M_101085d0();
    void M_101085f0();
    void M_10108810();
    int M_101089b0(c_Vector3 *p1, c_Vector3 *p2, float maxd, unsigned long *a, unsigned long *b, float *r);
    float M_10108cb0(c_Vector3 *pos, c_Vector3 *cam, unsigned long env, unsigned long env2);
};

// FUNCTION: LOGS 0x101085d0
void c_COM_sndsw::M_101085d0()
{
    if (this)
        HeapFree(g_110cb9f0, 0, this);
}

static __forceinline c_Vector3 XformV(c_Vector3 v, float *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m[11] * v.z + m[3] * v.x + m[7] * v.y + m[15]);
    c_Vector3 r;
    r.x = (m[8] * v.z + m[4] * v.y + m[0] * v.x + m[12]) * w;
    r.y = (m[9] * v.z + m[1] * v.x + m[5] * v.y + m[13]) * w;
    r.z = (m[10] * v.z + m[2] * v.x + m[6] * v.y + m[14]) * w;
    return r;
}
static __forceinline c_Vector3 XformN(c_Vector3 v, s_NOD *n)
{
    return XformV(v, n->m_pos->Mtx());
}

// FUNCTION: LOGS 0x101085f0
void c_COM_sndsw::M_101085f0()
{
    s_sphere s;
    s.c = LOG_MatPos(m_nod->m_pos->Mtx());
    s.r = m_c;
    COM_RenderSphere(&s, 10, 0, 0xff00, 1);
    s.c = LOG_MatPos(m_nod->m_pos->Mtx());
    s.r = m_8;
    COM_RenderSphere(&s, 10, 0, 0xaa, 0);
    s.c.x = 0.0f;
    s.c.y = m_8;
    s.c.z = 0.0f;
    s.c = XformN(s.c, m_nod);
    s.r = m_8 * 0.15f;
    COM_RenderSphere(&s, 4, 0, 0xff, 0);
}

// STUB: LOGS 0x10108810 esi/edi swap in vector math
void c_COM_sndsw::M_10108810()
{
    m_20 = LOG_MatPos(m_nod->m_pos->Mtx());
    m_2c.x = 0.0f;
    m_2c.y = 1.0f;
    m_2c.z = 0.0f;
    m_2c = LOG_XformC(m_2c, m_nod->m_pos);
    LOG_SubA(m_2c, m_20);
    float len = LOG_Len(m_2c.x, m_2c.y, m_2c.z);
    if (len > 0.0f) {
        float k = 1.0f / len;
        m_2c.x *= k;
        m_2c.y *= k;
        m_2c.z *= k;
    }
    m_38 = LOG_Dot(m_20, m_2c);
    m_3c = m_8 * m_8;
    m_40 = m_c * m_c;
}

inline float LOG_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline float LOG_DistSq2(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}

// STUB: LOGS 0x101089b0 frame larger than original in vector temps
int c_COM_sndsw::M_101089b0(c_Vector3 *p1, c_Vector3 *p2, float maxd, unsigned long *a, unsigned long *b, float *r)
{
    float d;
    float ratio;
    if (fabs(p2->z - m_20.z) < 1.5f && (d = LOG_DistSq2(m_20, *p2)) < maxd) {
        ratio = d / maxd;
    } else {
        c_Vector3 dir = LOG_SubV(*p2, *p1);
        float t;
        if (!CALC_InterLinePlane(p1, &dir, (s_plane *)&m_2c, &t))
            return 0;
        if (t < 0.0f || t > 1.0f)
            return 0;
        c_Vector3 h;
        h.x = dir.x * t + p1->x;
        h.y = dir.y * t + p1->y;
        h.z = dir.z * t + p1->z;
        if (!(LOG_DistSq(h, m_20) < maxd))
            return 0;
        ratio = 1.0f;
    }
    c_Vector3 l;
    c_Vector3 c = m_20;
    l.x = p2->x - c.x;
    l.y = p2->y - c.y;
    l.z = p2->z - c.z;
    c_Vector3 n = m_2c;
    if (n.x * l.x + n.y * l.y + n.z * l.z > 0.0f) {
        if (ratio == 1.0f) {
            *a = m_10;
            *r = 1.0f;
        } else if (m_4 & 1) {
            *a = m_10;
            *b = m_14;
            *r = ratio * 0.5f + 0.5f;
        } else {
            *a = m_10;
            *b = m_14;
            *r = ratio;
        }
    } else {
        if (ratio != 1.0f && (m_4 & 1)) {
            *a = m_14;
            *b = m_10;
            *r = ratio * 0.5f + 0.5f;
        } else {
            *a = m_14;
            *r = 1.0f;
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10108cb0
float c_COM_sndsw::M_10108cb0(c_Vector3 *pos, c_Vector3 *cam, unsigned long env, unsigned long env2)
{
    float d = LOG_DistSq(m_20, *cam);
    unsigned long v = env;
    float w = LOG_F(m_1c);
    float res = w;
    if (d >= m_40) {
        return res;
    }
    w = ((float)sqrt(d) / m_c);
    c_Vector3 dir = LOG_SubV(*pos, m_20);
    float k;
    if (!COL_GetLineCollision(&m_20, &dir, 1, 0, 1))
        k = 1.0f;
    else {
        pos = pos;
        k = 1.0f - g_10ff7d28[v].m_28;
    }
    return k * (1.0f - w) + res * w;
}

static inline c_COM_sndsw *LOG_NewSndSw(s_NOD *n)
{
    c_COM_sndsw *s = (c_COM_sndsw *)HeapAlloc(g_110cb9f0, 0, sizeof(c_COM_sndsw));
    s->m_nod = n;
    s->m_4 = 0;
    s->m_8 = 1.0f;
    s->m_c = 2.0f;
    s->m_10 = 0;
    s->m_14 = 0;
    s->m_18 = 0.05f;
    s->m_1c = 0.3f;
    return s;
}

// FUNCTION: LOGS 0x10108dd0
c_COM_sndsw *COM_SndSw_Create(s_NOD *n)
{
    return LOG_NewSndSw(n);
}

// FUNCTION: LOGS 0x10108e30
c_COM_sndsw *LOG_10108e30(s_NOD *n, c_COM_sndsw *src)
{
    c_COM_sndsw *s = LOG_NewSndSw(n);
    s->m_10 = src->m_10;
    s->m_14 = src->m_14;
    s->m_8 = src->m_8;
    s->m_c = src->m_c;
    s->m_18 = src->m_18;
    s->m_1c = src->m_1c;
    s->m_4 = src->m_4;
    return s;
}

// FUNCTION: LOGS 0x10108eb0
void COM_SAREA_Init(unsigned long n)
{
    BES_FREE(g_10ff7d28);
    if (n > 0) {
        unsigned int size = n * sizeof(s_COM_sarea);
        g_10ff7d28 = (s_COM_sarea *)HeapAlloc(g_110cb9f0, 0, size);
        memset(g_10ff7d28, 0, size);
    }
}

// FUNCTION: LOGS 0x10108f20
void COM_SAREA_Release()
{
    BES_FREE(g_10ff7d28);
}

// FUNCTION: LOGS 0x10108f50
s_COM_sarea *COM_SAREA_Get(unsigned long i)
{
    return &g_10ff7d28[i];
}

class c_COM_Car;
class c_COM_Ship;
class c_COM_Heli;
void COM_CAR_EngineSoundStopped(c_COM_Car *c, unsigned long i);
void COM_SHIP_EngineSoundStopped(c_COM_Ship *c, unsigned long i);
void COM_HELI_EngineSoundStopped(c_COM_Heli *h, unsigned long i);
void PHS_DO_Release(c_PHS_do *p, int ext);
void COM_message(char *fmt, ...); // 0x101383a0

extern void (*g_10ff7d24)(void *, int);
extern void (__cdecl *g_1036f7b0)(void *,unsigned long);
#define g_1036f7b0 (*(void (**)(void *, int))&g_1036f7b0)

class c_POS {
public:
    void Release(unsigned long *link); // 0x10008250
};

struct s_sndVec {
    c_Vector3 v;
};
struct s_sndVec2 {
    c_Vector3 v;
    unsigned long x;
};
struct s_sndRef {
    void *p;
    unsigned long x;
};
struct s_sndObj {
    c_POS *m_0;
    int _04;
    void *m_8;
    int _0c[6];
    int m_24;
    int _28[13];
    void *m_5c;
    int m_refs;             // +0x60
    unsigned long m_64;
    void *m_68;
};

// FUNCTION: LOGS 0x10108f70
void *COM_SndCtrl_Create(void *p, unsigned long type, unsigned long x)
{
    switch (type) {
    case 3: {
        s_sndVec2 *r = (s_sndVec2 *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndVec2));
        r->v = *(c_Vector3 *)p;
        r->x = x;
        return r;
    }
    case 1: {
        s_sndVec *r = (s_sndVec *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndVec));
        r->v = *(c_Vector3 *)p;
        return r;
    }
    case 2:
        ((s_sndObj *)p)->m_refs++;
        return p;
    case 6:
    case 7:
        g_10ff7d24(p, 1);
        return p;
    case 11: {
        s_sndRef *r = (s_sndRef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndRef));
        r->p = p;
        r->x = x;
        return r;
    }
    case 8:
    case 12: {
        s_sndRef *r = (s_sndRef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndRef));
        r->p = p;
        r->x = x;
        return r;
    }
    case 18: {
        unsigned long *r = (unsigned long *)HeapAlloc(g_110cb9f0, 0, 4);
        *r = *(unsigned long *)p;
        return r;
    }
    case 9: {
        s_sndRef *r = (s_sndRef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndRef));
        r->p = p;
        ((s_sndObj *)p)->m_24++;
        r->x = x;
        return r;
    }
    case 13:
        g_1036f7b0(p, 1);
        return p;
    case 10:
    case 15:
    case 17:
    case 20:
    case 24:
    case 25:
        return p;
    case 16:
    case 19:
    case 21:
    case 26: {
        s_sndRef *r = (s_sndRef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_sndRef));
        r->p = p;
        r->x = x;
        if (p)
            g_10ff7d24(p, 1);
        return r;
    }
    case 4:
    case 5:
    case 14:
    case 22:
    case 23:
        break;
    default:
        COM_message("COM_SndCtrl_Create, unknown type : %d", type);
        break;
    }
    return 0;
}

// FUNCTION: LOGS 0x10109130
void COM_SndCtrl_Release(void *p, unsigned long type)
{
    switch (type) {
    case 1:
    case 3:
        if (p)
            HeapFree(g_110cb9f0, 0, p);
        break;
    case 2: {
        s_sndObj *o = (s_sndObj *)p;
        if (--o->m_refs == 0) {
            if (o->m_0)
                o->m_0->Release(&o->m_64);
            BES_FREE(o->m_8);
            BES_FREE(o->m_68);
            BES_FREE(o->m_5c);
            if (o)
                HeapFree(g_110cb9f0, 0, o);
        }
        break;
    }
    case 6:
    case 7:
        g_10ff7d24(p, 0);
        break;
    case 11: {
        s_sndRef *r = (s_sndRef *)p;
        COM_SHIP_EngineSoundStopped((c_COM_Ship *)r->p, r->x);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 8: {
        s_sndRef *r = (s_sndRef *)p;
        COM_CAR_EngineSoundStopped((c_COM_Car *)r->p, r->x);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 12: {
        s_sndRef *r = (s_sndRef *)p;
        COM_HELI_EngineSoundStopped((c_COM_Heli *)r->p, r->x);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 18:
        if (p)
            HeapFree(g_110cb9f0, 0, p);
        break;
    case 9: {
        s_sndRef *r = (s_sndRef *)p;
        PHS_DO_Release((c_PHS_do *)r->p, 1);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 13:
        g_1036f7b0(p, 2);
        break;
    case 16:
    case 19:
    case 21: {
        s_sndRef *r = (s_sndRef *)p;
        if (r->p)
            g_10ff7d24(r->p, 0);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 26: {
        s_sndRef *r = (s_sndRef *)p;
        if (r->p)
            g_10ff7d24(r->p, 0);
        if (r)
            HeapFree(g_110cb9f0, 0, r);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 14:
    case 15:
    case 17:
    case 20:
    case 22:
    case 23:
    case 24:
    case 25:
        break;
    default:
        COM_message("COM_SndCtrl_Release, unknown type : %d", type);
        break;
    }
}

extern unsigned int g_10ff7d20;
extern c_COM_sndsw **g_10ff7a5c;
extern unsigned long g_10ff7a48;

// FUNCTION: LOGS 0x101093c0
inline void LOG_101093c0(s_NOD *n, unsigned int *count, c_COM_sndsw **list)
{
    if (n->m_type == 10) {
        if (list)
            list[*count] = (c_COM_sndsw *)n->m_80;
        (*count)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_101093c0(n->m_child[i], count, list);
}

// FUNCTION: LOGS 0x10109410
void COM_SndSw_List_Init(s_NOD *n)
{
    g_10ff7d20 = 0;
    BES_FREE(g_10ff7a5c);
    unsigned int cnt = 0;
    LOG_101093c0(n, &cnt, 0);
    g_10ff7d20 = cnt;
    g_10ff7a5c = (c_COM_sndsw **)HeapAlloc(g_110cb9f0, 0, cnt * 4);
    cnt = 0;
    LOG_101093c0(n, &cnt, g_10ff7a5c);
    for (cnt = 0; cnt < g_10ff7d20; cnt++)
        g_10ff7a5c[cnt]->M_10108810();
}

// FUNCTION: LOGS 0x10109520
void COM_SndSw_List_Release()
{
    g_10ff7d20 = 0;
    BES_FREE(g_10ff7a5c);
}

struct s_COM_sareas_info {
    unsigned long m_0;
    unsigned long m_4;
    float m_8;
};

// FUNCTION: LOGS 0x10109550
int COM_SndSw_List_GetChangeEnvId(c_Vector3 *p1, c_Vector3 *p2, s_COM_sareas_info *info)
{
    unsigned long a, b;
    float r;
    for (unsigned int i = 0; i < g_10ff7d20; i++) {
        if (g_10ff7a5c[i]->M_101089b0(p1, p2, g_10ff7a5c[i]->m_3c, &a, &b, &r)) {
            if (info->m_8 == r && info->m_0 == a && (info->m_8 == 1.0f || info->m_4 == b))
                return 0;
            info->m_0 = a;
            info->m_4 = b;
            info->m_8 = r;
            return 1;
        }
    }
    if (info->m_8 != 1.0f) {
        info->m_8 = 1.0f;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10109600
int COM_SndSw_List_GetComeFromEnv(c_Vector3 *p1, c_Vector3 *p2, unsigned long *env)
{
    unsigned long a, b;
    float r;
    for (unsigned int i = 0; i < g_10ff7d20; i++) {
        if (g_10ff7a5c[i]->M_101089b0(p2, p1, g_10ff7a5c[i]->m_3c, &a, &b, &r)) {
            *env = a;
            return 1;
        }
    }
    return 0;
}

struct s_COM_sndctrl_vecext {
    c_Vector3 pos;
    unsigned long env;
};

class c_RenDevCam {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual c_Vector3 *GetCamPos();
};
extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_RenDevCam **)&g_1036f8a0)
unsigned long COM_WAY_FindSndSw(c_Vector3 *p); // 0x101329a0

// FUNCTION: LOGS 0x10109670
float COM_SndCtrl_GetObstructionRatio(s_COM_sndctrl_vecext *v)
{
    c_Vector3 cam = *g_1036f8a0->GetCamPos();
    unsigned long env = g_10ff7a48 ? g_10ff7a48 : COM_WAY_FindSndSw(&cam);
    c_Vector3 dir = LOG_Sub(v->pos, cam);
    if (!COL_GetLineCollision(&cam, &dir, 1, 0, 1))
        return 0.0f;
    if (env == v->env)
        return g_10ff7d28[env].m_28;
    float ratio = 1.0f;
    for (unsigned int i = 0; i < g_10ff7d20; i++) {
        c_COM_sndsw *s = g_10ff7a5c[i];
        if ((s->m_10 == env && s->m_14 == v->env) || (s->m_14 == env && s->m_10 == v->env))
            ratio -= s->M_10108cb0(&v->pos, &cam, v->env, env);
    }
    if (ratio < 0.0f)
        ratio = 0.0f;
    return ratio;
}

// FUNCTION: LOGS 0x101097b0
void COM_SndExt_SetCameraEnv(unsigned long env)
{
    g_10ff7a48 = env;
}

// FUNCTION: LOGS 0x101097c0
c_COM_sndsw *COM_SndSw_FindNearest(c_Vector3 *pos)
{
    float best = 3.402823466e+38f;
    c_COM_sndsw *res = 0;
    for (unsigned int i = 0; i < g_10ff7d20; i++) {
        c_COM_sndsw *s = g_10ff7a5c[i];
        float d = LOG_DistSq(*pos, s->m_20);
        if (d < best) {
            best = d;
            res = s;
        }
    }
    return res;
}
