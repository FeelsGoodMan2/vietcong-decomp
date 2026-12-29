// logs.dll: external sound players, their volume fades and the ear wheeze effect.
#include <windows.h>
#include <math.h>
#include <string.h>

struct s_SNDS_PlayerInit {
    unsigned long m_0;
    unsigned long m_4;
    void *m_8;
    void *m_c;
};
struct s_SNDS_PlayerParams {
    unsigned long m_vol;
    unsigned long m_4;
};

int SNDS_Player_Create(s_SNDS_PlayerInit *init, int def, unsigned long *out);
int SNDS_Player_Destroy(unsigned long id);
int SNDS_Player_Play(unsigned long id);
int SNDS_Player_Stop(unsigned long id);
int SNDS_Player_Pause(unsigned long id);
int SNDS_Player_RenderFrame(unsigned long id);
int SNDS_Player_SetParams(unsigned long id, s_SNDS_PlayerParams *par);
int SNDS_PlaySound(unsigned long id, unsigned long snd, void *a, unsigned long b, unsigned long c, unsigned long d,
                   unsigned long e, unsigned long f);
void *COM_SndCtrl_Create(void *p, unsigned long type, unsigned long x);
void COM_message(char *fmt, ...); // 0x101383a0
void LOG_10130670(void *p, unsigned long n); // 0x10130670

extern unsigned long g_10181514[8];
extern char g_10ff7d30[8];

struct s_fade {
    float cur;
    float from;
    float to;
    float t;
    float dur;
};

class c_COM_SndExt_PlayerFade {
public:
    unsigned long m_id;     // +0x00
    s_fade m_f[4];          // +0x04
    unsigned long m_last;   // +0x54

    void M_10109cb0(unsigned long k, float to, float dur); // 0x10109cb0

    inline void Set(unsigned long k, float to, float dur);

    inline void Apply()
    {
        float vol = 1.0f;
        for (int k = 0; k < 4; k++) {
            s_fade &f = m_f[k];
            if (f.to != f.cur) {
                float r = f.t;
                if (r < f.dur) {
                    r /= f.dur;
                    f.cur = (1.0f - r) * f.from + r * f.to;
                } else {
                    f.cur = f.to;
                }
            }
            vol *= f.cur;
        }
        unsigned long v = (unsigned long)(vol * 100.0f);
        if (v != m_last) {
            m_last = v;
            s_SNDS_PlayerParams par;
            par.m_vol = v;
            par.m_4 = 0;
            SNDS_Player_SetParams(g_10181514[m_id], &par);
            SNDS_Player_RenderFrame(g_10181514[m_id]);
        }
    }

    inline void Frame(float dt, unsigned long id)
    {
        float vol = 1.0f;
        for (int k = 0; k < 4; k++) {
            s_fade &f = m_f[k];
            if (f.to != f.cur) {
                f.t += dt;
                if (f.t < f.dur) {
                    float r = f.t / f.dur;
                    f.cur = (1.0f - r) * f.from + r * f.to;
                } else {
                    f.cur = f.to;
                }
            }
            vol *= f.cur;
        }
        unsigned long v = (unsigned long)(vol * 100.0f);
        if (v != m_last) {
            m_last = v;
            s_SNDS_PlayerParams par;
            par.m_vol = v;
            par.m_4 = 0;
            SNDS_Player_SetParams(g_10181514[m_id], &par);
            SNDS_Player_RenderFrame(g_10181514[m_id]);
        } else {
            SNDS_Player_RenderFrame(id);
        }
    }

    inline void Init(unsigned long id)
    {
        m_id = id;
        for (int k = 0; k < 4; k++) {
            s_fade &f = m_f[k];
            f.cur = 1.0f;
            f.from = 1.0f;
            f.to = 1.0f;
            f.t = 0.0f;
            f.dur = 0.0f;
        }
        m_last = 0xffffffff;
        Apply();
    }

    inline void Reset()
    {
        for (unsigned long k = 0; k < 4; k++)
            Set(k, 1.0f, 0.0f);
    }
};

// FUNCTION: LOGS 0x10109cb0
inline void c_COM_SndExt_PlayerFade::Set(unsigned long k, float to, float dur)
{
    if (k >= 4) {
        COM_message("c_COM_SndExt_PlayerFade::Set(%d) - out of range", k);
        return;
    }
    m_f[k].from = m_f[k].cur;
    m_f[k].to = to;
    m_f[k].t = 0.0f;
    m_f[k].dur = dur;
}

void (c_COM_SndExt_PlayerFade::*g_keepSet)(unsigned long, float, float) = &c_COM_SndExt_PlayerFade::Set;

extern c_COM_SndExt_PlayerFade g_10ff7a60[8];

class c_COM_SndExt_EarWheeze {
public:
    float m_0;
    float m_4;
    float m_8;
    void Update(float dt); // 0x1010a060
    inline void Extend(float t)
    {
        m_0 += t;
        m_4 += t;
    }
};
extern c_COM_SndExt_EarWheeze g_10ff7a50;

static inline void LOG_FadeInit()
{
    for (unsigned long i = 0; i < 8; i++)
        g_10ff7a60[i].Init(i);
}

static inline void LOG_Stop()
{
    for (unsigned int i = 0; i < 8; i++)
        if (g_10181514[i] != 0xffffffff)
            SNDS_Player_Stop(g_10181514[i]);
}

static inline void LOG_Play()
{
    for (unsigned int i = 0; i < 8; i++)
        if (g_10181514[i] != 0xffffffff)
            SNDS_Player_Play(g_10181514[i]);
}

// FUNCTION: LOGS 0x10109860
void COM_SndExt_CreatePlayers(void *p)
{
    s_SNDS_PlayerInit init;
    LOG_10130670(g_10ff7d30, 8);
    LOG_10130670(&init, sizeof(init));
    init.m_8 = p;
    init.m_c = g_10ff7d30;
    for (unsigned long i = 0; i < 8; i++) {
        switch (i) {
        case 0:
        case 5:
            init.m_4 = 0x80000003;
            init.m_0 = 0x20;
            break;
        case 6:
        case 7:
            init.m_4 = 0x80000000;
            init.m_0 = 0xa;
            break;
        case 1:
            init.m_4 = 0x20000003;
            init.m_0 = 6;
            break;
        case 2:
            init.m_4 = 0x80000000;
            init.m_0 = 4;
            break;
        case 3:
        case 4:
            init.m_4 = 0x80000000;
            init.m_0 = 2;
            break;
        }
        if (!SNDS_Player_Create(&init, i == 0, &g_10181514[i]))
            COM_message("SNDS_Player_Create() failed %d", i);
    }
    LOG_FadeInit();
}

// FUNCTION: LOGS 0x10109a30
void COM_SndExt_ReleasePlayers()
{
    for (unsigned int i = 0; i < 8; i++) {
        if (g_10181514[i] != 0xffffffff) {
            if (!SNDS_Player_Destroy(g_10181514[i]))
                COM_message("SNDS_Player_Destroy() failed %d", i);
            g_10181514[i] = 0xffffffff;
        }
    }
}

// FUNCTION: LOGS 0x10109a70
unsigned long COM_SndExt_GetPlayer(unsigned long i)
{
    return g_10181514[i];
}

// FUNCTION: LOGS 0x10109a80
void COM_SndExt_RenderFramePlayers(float dt)
{
    g_10ff7a50.Update(dt);

    unsigned long *pId = g_10181514;
    c_COM_SndExt_PlayerFade *pFade = g_10ff7a60;
    do {
        unsigned long id = *pId;
        if (id != 0xffffffff)
            pFade->Frame(dt, id);
        ++pFade;
        ++pId;
    } while (pFade < g_10ff7a60 + 8);
}

// FUNCTION: LOGS 0x10109b80
void COM_SndExt_PausePlayers()
{
    for (unsigned int i = 0; i < 8; i++)
        if (g_10181514[i] != 0xffffffff)
            SNDS_Player_Pause(g_10181514[i]);
}

// FUNCTION: LOGS 0x10109bb0
void COM_SndExt_PlayPlayers()
{
    LOG_Play();
}

// FUNCTION: LOGS 0x10109be0
void COM_SndExt_StopPlayers()
{
    LOG_Stop();
}

// FUNCTION: LOGS 0x10109c10
void COM_SndExt_ResetPlayers()
{
    LOG_Stop();
    LOG_Play();
    for (unsigned int i = 0; i < 8; i++)
        for (unsigned long k = 0; k < 4; k++)
            g_10ff7a60[i].Set(k, 1.0f, 0.0f);
}

// FUNCTION: LOGS 0x10109d00
void COM_SndExt_PlayerFade_Init()
{
    LOG_FadeInit();
}

// FUNCTION: LOGS 0x10109df0
void COM_SndExt_PlayerFade_Set(unsigned long p, unsigned long k, float to, float dur)
{
    g_10ff7a60[p].Set(k, to, dur);
}

// FUNCTION: LOGS 0x10109e50
void COM_SndExt_PlayerFade_ZeroAll()
{
    for (unsigned int i = 0; i < 8; i++) {
        g_10ff7a60[i].Set(1, 0.0f, 0.0f);
        g_10ff7a60[i].Apply();
    }
}

// FUNCTION: LOGS 0x10109f20
void COM_SndExt_PlayerFade_All(float dur, float to)
{
    for (unsigned int i = 0; i < 8; i++) {
        g_10ff7a60[i].Set(1, to, dur);
        g_10ff7a60[i].Apply();
    }
}

// FUNCTION: LOGS 0x10109ff0
void COM_SndExt_PlayerFade_SetAll(float dur)
{
    for (unsigned int i = 0; i < 8; i++)
        g_10ff7a60[i].Set(1, 1.0f, dur);
}

// FUNCTION: LOGS 0x1010a020
void COM_SndExt_PlayerFade_SetInWater(float to, float dur)
{
    for (unsigned int i = 0; i < 8; i++)
        if (i < 3 || i > 4)
            g_10ff7a60[i].Set(3, to, dur);
}

// STUB: LOGS 0x1010a060 two stack float slots swapped
void c_COM_SndExt_EarWheeze::Update(float dt)
{
    float lim;
    float b;
    float a;
    m_0 -= dt;
    if (m_0 < 0.0f) {
        b = 0.0f;
        a = 0.0f;
    } else {
        if (m_0 < 3.0f)
            lim = m_0 * 0.33333334f;
        else
            lim = 1.0f;
        dt = m_4 - m_0;
        float x;
        if (dt < 1.5f) {
            b = dt * 0.6666667f;
            if (dt < 1.0f)
                x = 0.0f;
            else
                x = (dt - 1.0f) * 2.0f;
        } else {
            x = 1.0f;
            b = 1.0f;
        }
        dt = (b < lim ? b : lim) * m_8;
        b = (x < lim ? x : lim) * m_8;
        a = dt;
    }
    float y = 1.0f - a;
    if (y < 0.0f)
        y = 0.0f;
    float v = (float)sqrt(y) * 0.6f + 0.4f;
    g_10ff7a60[0].Set(2, v, 0.0f);
    g_10ff7a60[1].Set(2, v, 0.0f);
    g_10ff7a60[2].Set(2, v, 0.0f);
    g_10ff7a60[5].Set(2, v, 0.0f);
    g_10ff7a60[7].Set(2, v, 0.0f);
    g_10ff7a60[7].M_10109cb0(2, v, 0.0f);
    g_10ff7a60[3].Set(2, (float)sqrt(b) * 0.8f, 0.0f);
}

// FUNCTION: LOGS 0x1010a280
void COM_SndExt_MakeEarWheeze(float a, float b, int snd)
{
    if (g_10ff7a50.m_0 > 0.0f) {
        if (g_10ff7a50.m_8 > b) {
            g_10ff7a50.m_0 = b * 3.0f + g_10ff7a50.m_0;
            g_10ff7a50.m_4 = b * 3.0f + g_10ff7a50.m_4;
            return;
        }
        g_10ff7a50.m_0 = a - 1.5f;
    } else {
        g_10ff7a50.m_0 = a;
    }
    g_10ff7a50.m_8 = b;
    g_10ff7a50.m_4 = a;
    if (snd) {
        unsigned long id = g_10181514[3];
        SNDS_PlaySound(id, 0x12c, COM_SndCtrl_Create(0, 0x16, 0), 0x16, 0, 0x9000, 0, 0);
    }
}

// FUNCTION: LOGS 0x1010a340
void COM_SndExt_ClearEarWheeze()
{
    g_10ff7a50.m_0 = 0.0f;
    g_10ff7a50.Update(0.1f);
}

// FUNCTION: LOGS 0x1010a360
int COM_SndExt_IsEarWheeze()
{
    return g_10ff7a50.m_0 > 0.0f;
}

// FUNCTION: LOGS 0x1010a380
unsigned long COM_SndExt_Save(char *p)
{
    *(c_COM_SndExt_EarWheeze *)p = g_10ff7a50;
    memcpy(p + 0xc, g_10ff7a60, sizeof(g_10ff7a60));
    return 0x2cc;
}

// FUNCTION: LOGS 0x1010a3c0
void COM_SndExt_Load(char *p, unsigned long &pos)
{
    g_10ff7a50 = *(c_COM_SndExt_EarWheeze *)(p + pos);
    pos += 0xc;
    memcpy(g_10ff7a60, p + pos, sizeof(g_10ff7a60));
    pos += 0x2c0;
    for (unsigned int i = 0; i < 8; i++) {
        c_COM_SndExt_PlayerFade &f = g_10ff7a60[i];
        f.m_last = 0xffffffff;
        f.m_f[1].cur = 0.0f;
        f.m_f[1].dur = 1.0f;
        f.m_f[1].t = 1.0f;
        f.m_f[1].to = 0.0f;
        f.m_f[1].from = 0.0f;
        f.Apply();
    }
}

extern void (*g_10ff7d24)(void *, int);

// FUNCTION: LOGS 0x1010a4e0
void COM_Register_GAM_PlayerAddRefRelease(void (*f)(void *, int))
{
    g_10ff7d24 = f;
}
