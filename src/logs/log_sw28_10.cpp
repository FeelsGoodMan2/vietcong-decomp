// logs.dll: sound/particle events (c_COM_event) and temporary lights.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct c_Matrix {
    float m[4][4];
};

class c_POS {
public:
    int _00[3];
    c_Matrix m_mat;             // +0x0c
    void GetMatrix(c_Matrix *out); // 0x100087b0
};

struct s_NOD {
    int m_0;                    // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[4];             // +0x08
    char *Name() { return m_name; }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_SNDS_SoundParams {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    float m_radius;             // +0x0c
    int _10[2];
};

struct s_LogEventPtc {
    float m_time;               // +0x00
    int _04[11];
};

class c_COM_event {
public:
    unsigned long m_sound;      // +0x00
    unsigned long m_ptc;        // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int m_mode;                 // +0x10
    float m_period;             // +0x14
    float m_random;             // +0x18
    s_NOD *m_nod;               // +0x1c
    float m_time;               // +0x20
    void Init(s_NOD *n);
    c_COM_event *Clone(s_NOD *n);
    void Delete();
    void DoTick(float dt); // 0x10049c00
};

struct s_LogEventSph {
    s_sphere m_sph;             // +0x00
    c_COM_event *m_event;       // +0x10
};

class c_OctTree {
public:
    int Collide(s_sphere *s, s_LogEventSph **out, unsigned long *n); // 0x1011e990
};

struct s_lig_light {
    int _00[3];
    float m_radius;             // +0x0c
    int _10[4];
    unsigned long m_flags;      // +0x20
    c_POS *m_pos;               // +0x24
    c_Vector3 m_color;          // +0x28
    int _34[4];
};

struct s_LogExLight {
    unsigned long m_flags;      // +0x00
    unsigned long m_handle;     // +0x04
    s_lig_light m_light;        // +0x08
    float m_time;               // +0x4c
    float m_total;              // +0x50
};

struct s_LogCamMat {
    float m[6];
};

struct s_EFF;
struct c_VtFill;

class c_RenDev {
public:
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
    V16(a)
    V4(ba) V4(bb) V4(bc)
    virtual s_LogCamMat *GetCam(); // +0x70
};

class c_RenDevLights {
public:
    V16(a) V16(b) V16(c) V16(d) V16(e) V16(f) V16(g) V16(h) V16(i) V16(j)
    V4(ka) V4(kb) V4(kc) virtual void k0(); virtual void k1(); virtual void k2();
    virtual unsigned long AddLight(s_lig_light *l); // +0x2bc
    virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3();
    virtual void SetLight(unsigned long h, c_Vector3 *col, float radius, int a); // +0x2d0
    virtual void l5(); virtual void l6();
    virtual void DelLight(unsigned long h); // +0x2dc
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern s_LogEventSph *g_1036d898;
extern s_LogEventSph *g_1036d89c[128];
extern s_LogExLight g_1036daa0[64];
extern c_OctTree *g_1036efa0;
extern c_COM_event *g_1036efa4[512];
extern float g_1036f7a4;
extern unsigned int g_1036f7a8;
extern unsigned int g_1036f7ac;
extern void (*g_1036f7b0)(void *, unsigned long);
extern struct s_PtcDef g_10fa3ce0[];
#define g_10fa3cf4 ((s_LogEventPtc *)((char *)&g_10fa3ce0 + 0x14))

void COM_message(char *fmt, ...); // 0x101383a0
void LG(unsigned long level, char *fmt, ...); // 0x10138220
int COM_TXT_strings_same(char *a, char *b); // 0x10138610
c_COM_event *BES_CreateEvent(s_NOD *n, unsigned long flags); // 0x100156e0
s_EFF *PTC_Create(unsigned long k, c_POS *p, float a, float b); // 0x100df2c0
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag); // 0x100e99a0
void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b); // 0x10108f70
unsigned long COM_SndExt_GetPlayer(unsigned long n); // 0x10109a70
int SNDS_PlaySound(unsigned long id, unsigned long snd, void *a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f); // 0x1011b280
int SNDS_GetSoundInfo(unsigned long snd, s_SNDS_SoundParams *p); // 0x1011c0c0
c_OctTree *COM_SphTree_New(); // 0x1011f010
void *COM_SphTree_Build(c_OctTree *t, void *data, unsigned long stride, unsigned long ofs, unsigned long n); // 0x1011f050
void COM_SphTree_Release(c_OctTree *t); // 0x1011f070

// FUNCTION: LOGS 0x10049b10
void c_COM_event::Init(s_NOD *n)
{
    m_nod = n;
    m_mode = 0;
    m_time = 0;
    m_sound = 0;
    m_ptc = 0;
    m_8 = 0;
    m_period = 5.0f;
    m_random = 0;
    if (g_1036f7a8 < 512)
        g_1036efa4[g_1036f7a8++] = this;
    else
        COM_message("COM_EVLIST_Add() failed");
}

static inline float FF(float f)
{
    return f;
}

// FUNCTION: LOGS 0x10049b60
c_COM_event *c_COM_event::Clone(s_NOD *n)
{
    c_COM_event *e = BES_CreateEvent(n, 0);
    e->m_ptc = m_ptc;
    e->m_8 = m_8;
    e->m_mode = m_mode;
    e->m_period = FF(m_period);
    e->m_random = FF(m_random);
    e->m_sound = m_sound;
    return e;
}

// FUNCTION: LOGS 0x10049ba0
void c_COM_event::Delete()
{
    unsigned int i;
    for (i = 0; i < g_1036f7a8; i++)
        if (g_1036efa4[i] == this)
            break;
    if (i < g_1036f7a8)
        g_1036efa4[i] = g_1036efa4[--g_1036f7a8];
    else
        COM_message("COM_EVLIST_Remove failed");
    c_COM_event *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

static inline float RandRange(float r)
{
    return (rand() * (2.0f / 32767.0f) - 1.0f) * r;
}

// FUNCTION: LOGS 0x10049c00
void c_COM_event::DoTick(float dt)
{
    s_SNDS_SoundParams info;
    if (m_mode == 0) {
        if (m_c == 0)
            return;
        m_c = 0;
    } else {
        if (*(int *)&m_time == 0x7f7fffff)
            return;
        if (m_time == 0.0f) {
            switch (m_mode) {
            case 2:
                m_time = RandRange(m_random) + m_period;
                if (m_time <= 0.0f)
                    m_time = 0.0001f;
                break;
            case 1:
                m_time = g_10fa3cf4[m_ptc].m_time;
                break;
            }
        }
        m_time -= dt;
        if (!(m_time < 0.0f))
            return;
        m_time = 0.0f;
    }
    if (m_ptc)
        PTC_Create(m_ptc, m_nod->m_pos, 1.0f, 1.0f);
    if (m_sound) {
        SNDS_GetSoundInfo(m_sound, &info);
        unsigned long h = info.m_4 ? (unsigned long)this : 0;
        SNDS_PlaySound(COM_SndExt_GetPlayer(5), m_sound,
                       COM_SndCtrl_Create(m_nod->m_pos, 2, 0), 2,
                       h, 0x80000300, 0, 0);
    }
}

// FUNCTION: LOGS 0x10049d30
c_COM_event *COM_EVLIST_Find(char *name)
{
    int i;
    s_NOD *n;
    for (i = 0; (unsigned int)i < g_1036f7a8; i++) {
        n = g_1036efa4[i]->m_nod;
        if (COM_TXT_strings_same(name, n->Name()))
            return g_1036efa4[i];
    }
    return 0;
}

// FUNCTION: LOGS 0x10049d80
void COM_EVENTS_ZeroTimer()
{
    unsigned int i;
    for (i = 0; i < g_1036f7a8; i++)
        g_1036efa4[i]->m_time = 0.01f;
}

static inline void ReleaseTree()
{
    if (g_1036efa0) {
        COM_SphTree_Release(g_1036efa0);
        g_1036efa0 = 0;
    }
    if (g_1036d898) {
        HeapFree(g_110cb9f0, 0, g_1036d898);
        g_1036d898 = 0;
    }
}

// FUNCTION: LOGS 0x10049db0
void COM_EVENTS_Tree_Release()
{
    ReleaseTree();
}

static inline c_Vector3 MatPos(c_Matrix *m)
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

static inline c_Vector3 WorldPos(c_POS *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return MatPos(&p->m_mat);
}

// FUNCTION: LOGS 0x10049df0
void COM_EVENTS_Tree_Build()
{
    unsigned int i;
    s_SNDS_SoundParams info;
    ReleaseTree();
    if (!g_1036f7a8)
        return;
    g_1036efa0 = COM_SphTree_New();
    g_1036d898 = (s_LogEventSph *)HeapAlloc(g_110cb9f0, 0, g_1036f7a8 * sizeof(s_LogEventSph));
    for (i = 0; i < g_1036f7a8; i++) {
        g_1036d898[i].m_event = g_1036efa4[i];
        c_COM_event *e = g_1036d898[i].m_event;
        g_1036d898[i].m_sph.m_pos = WorldPos(e->m_nod->m_pos);
        if (e->m_sound) {
            if (SNDS_GetSoundInfo(e->m_sound, &info)) {
                g_1036d898[i].m_sph.m_r = info.m_radius;
                if (g_1036d898[i].m_sph.m_r < 1.0)
                    g_1036d898[i].m_sph.m_r = 1.0f;
            } else {
                LG(2, "event: %s , sound: %d undefined", e->m_nod->m_name, e->m_sound);
                g_1036d898[i].m_sph.m_r = 1.0f;
            }
        } else {
            g_1036d898[i].m_sph.m_r = 20.0f;
        }
    }
    COM_SphTree_Build(g_1036efa0, g_1036d898, sizeof(s_LogEventSph), 0, g_1036f7a8);
}

// FUNCTION: LOGS 0x10049fb0
void COM_EVLIST_DoTick(float dt)
{
    unsigned long n;
    unsigned int i;
    float t;
    s_sphere s;
    g_1036f7a4 -= dt;
    if (g_1036f7a4 > 0.0f)
        return;
    t = 0.11f - g_1036f7a4;
    g_1036f7a4 = 0.11f;
    if (!g_1036efa0) {
        for (i = 0; i < g_1036f7a8; i++)
            g_1036efa4[i]->DoTick(t);
        return;
    }
    n = 128;
    s.m_pos = *(c_Vector3 *)g_1036f8a0->GetCam();
    s.m_r = g_1036f8a0->GetCam()->m[5];
    if (g_1036efa0->Collide(&s, g_1036d89c, &n)) {
        for (i = 0; i < n; i++)
            g_1036d89c[i]->m_event->DoTick(t);
    }
}

// FUNCTION: LOGS 0x1004a0c0
void COM_EVENT_RenderRads(c_COM_event *e)
{
    s_SNDS_SoundParams info;
    s_sphere s;
    if (e->m_sound && SNDS_GetSoundInfo(e->m_sound, &info)) {
        s.m_pos = WorldPos(e->m_nod->m_pos);
        s.m_r = info.m_radius;
        COM_RenderSphere(&s, 16, 0, 0xffff00ff, 1);
    }
}

// FUNCTION: LOGS 0x1004a170
void COM_ExLight_Add(s_lig_light *l, float time, unsigned long flags)
{
    s_LogExLight *e;
    if (g_1036f7ac == 64)
        return;
    e = &g_1036daa0[g_1036f7ac++];
    e->m_flags = flags;
    e->m_light = *l;
    e->m_light.m_flags |= 0x80;
    e->m_total = e->m_time = time;
    e->m_handle = ((c_RenDevLights *)g_1036f8a0)->AddLight(&e->m_light);
}

// FUNCTION: LOGS 0x1004a1e0
void COM_ExLights_DoTick(float dt)
{
    unsigned int i;
    for (i = 0; i < g_1036f7ac; i++) {
        if ((g_1036daa0[i].m_time -= dt) <= 0.0f) {
            ((c_RenDevLights *)g_1036f8a0)->DelLight(g_1036daa0[i].m_handle);
            g_1036f7ac--;
            g_1036daa0[i] = g_1036daa0[g_1036f7ac];
            i--;
        } else if (g_1036daa0[i].m_flags & 1) {
            ((c_RenDevLights *)g_1036f8a0)->SetLight(g_1036daa0[i].m_handle, &g_1036daa0[i].m_light.m_color,
                g_1036daa0[i].m_time / g_1036daa0[i].m_total * g_1036daa0[i].m_light.m_radius, 0);
        }
    }
}

// FUNCTION: LOGS 0x1004a340
void COM_Register_GAM_CurveSndFce(void (*f)(void *, unsigned long))
{
    g_1036f7b0 = f;
}
