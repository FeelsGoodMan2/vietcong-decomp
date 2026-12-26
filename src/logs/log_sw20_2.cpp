// logs.dll: SNDS_* capture, settings, sound info and music.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_100e8a60(char *fmt, ...); // 0x100e8a60
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130d40(); // 0x10130d40
int LOG_10130d50(void *tab, ulong id, void *obj, ulong timeout); // 0x10130d50
int LOG_10130dd0(void *tab, ulong id, void *out); // 0x10130dd0
int LOG_10130e10(void *tab, ulong idx, ulong *id, void *out); // 0x10130e10
int LOG_10130e30(void *tab, ulong id); // 0x10130e30
int LOG_10130ed0(void *tab, ulong **ids, ulong *n); // 0x10130ed0
int LOG_10130ef0(ulong *ids); // 0x10130ef0
void *LOG_10130f00(void *release, ulong n); // 0x10130f00
int LOG_10131040(float f); // 0x10131040
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80

struct s_SNDcbInfo {
    int m_00[3];
    float m_dist;               // +0x0c
    int m_10[7];
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
    ulong m_ref;                // +0x08
    int m_0c;
};

struct s_SNDwake {
    ulong m_t0;
    ulong m_t1;
};

struct s_SNDplayer {
    ulong m_flags;              // +0x00
    ulong m_vol;                // +0x04
    ulong m_volTo;              // +0x08
    ulong m_fadeEnd;            // +0x0c
    ulong m_fadeStart;          // +0x10
    int m_14;                   // +0x14
    ulong m_id;                 // +0x18
    int m_state;                // +0x1c
    ulong m_20;                 // +0x20
    int _24;
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;                 // +0x34
    void *m_tab;                // +0x38
    t_SNDcb m_cb;               // +0x3c
    s_SNDwake *m_wake;          // +0x40
};

struct s_SNDbuf {
    ulong m_flags;              // +0x00
    IDirectSoundBuffer *m_04;   // +0x04
    IDirectSoundBuffer *m_ds;   // +0x08
    IUnknown *m_0c[4];          // +0x0c
    IDirectSoundCaptureBuffer *m_cap; // +0x1c
    int _20[9];
    int m_plays;                // +0x44
    void *m_file;               // +0x48
};

struct s_SNDvoice {
    int m_00;                   // +0x00
    ulong m_snd;                // +0x04
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    ulong m_playerId;           // +0x10
    int m_14;                   // +0x14
    ulong m_18;                 // +0x18
    int _1c[4];
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;                 // +0x34
    ulong m_38;                 // +0x38
    ulong m_3c;                 // +0x3c
    float m_dist;               // +0x40
    float m_44;                 // +0x44
    ulong m_48;                 // +0x48
    int _4c;
    ulong m_pos;                // +0x50
    ulong m_music;              // +0x54
    s_SNDapp *m_app;            // +0x58
    int _5c[11];
    s_SNDbuf m_buf;             // +0x88
    int _d4[12];
    int m_fmt[4];               // +0x104
};

struct s_SNDdata {
    int _00[18];
    ulong m_size;               // +0x48
    ulong m_flags;              // +0x4c
    int m_fmt[5];               // +0x50
    void *m_data;               // +0x64
    int _68;
};

struct s_SNDdef {
    char *m_name;               // +0x00
    ulong m_db;                 // +0x04
    int _08;
    ulong m_flags;              // +0x0c
    int _10[4];
    ulong m_refs;               // +0x20
    ulong m_time;               // +0x24
    float m_min;                // +0x28
    float m_max;                // +0x2c
    float m_30;                 // +0x30
    int _34;
    ulong m_len;                // +0x38
    int _3c;
    ulong m_40;                 // +0x40
    ulong m_44;                 // +0x44
    ulong m_48;                 // +0x48
    int _4c;
    s_SNDdata *m_data;          // +0x50
};

struct s_SNDgroup {
    int _00;
    ulong m_db;                 // +0x04
    int _08[5];
    ulong m_1c;                 // +0x1c
    ulong m_20;                 // +0x20
    ulong m_n;                  // +0x24
    ulong *m_ids;               // +0x28
};

struct s_SNDmusic {
    int _00;
    float m_vol;                // +0x04
    float m_from;               // +0x08
    float m_to;                 // +0x0c
    ulong m_t0;                 // +0x10
    ulong m_t1;                 // +0x14
    int _18;
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    float m_24;                 // +0x24
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;                 // +0x34
    int _38[33];
    int m_pause;                // +0xbc
    int _c0;
    ulong m_flags;              // +0xc4
};

struct s_SNDS_WorldParams {
    float m_00;
    ulong m_04;
    int m_08[3];
    ulong m_14;
    int m_18;
};

struct s_SNDS_OptionsParams {
    int m_00;                   // +0x00
    ulong m_04;                 // +0x04
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    int m_10;                   // +0x10
    ulong m_14;                 // +0x14
    ulong m_18;                 // +0x18
};

struct s_SNDctl {
    int m_used;                 // +0x00
    ulong m_id;                 // +0x04
    ulong m_items;              // +0x08
    ulong m_chans;              // +0x0c
    int m_idx;                  // +0x10
    ulong m_flags;              // +0x14
};

struct s_SNDS_SoundParams {
    int m_group;                // +0x00
    ulong m_loop;               // +0x04
    float m_maxLo;              // +0x08
    float m_maxHi;              // +0x0c
    float m_minLo;              // +0x10
    float m_minHi;              // +0x14
};

struct s_SNDC_SampleHeader {
    ulong m_len;
    ulong m_04;
    ulong m_rate;
    ulong m_bits;
    ulong m_chans;
};

struct s_SNDS_BufferFormat {
    ulong m_rate;               // +0x00
    ulong m_bits;               // +0x04
    ulong m_chans;              // +0x08
    int m_0c;
};

extern HANDLE g_110cb9f0;
extern int g_10ff8a6c;          // initialised
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff818c (*(int *)((char *)&g_10ff8180 + 0xc)) // no sound
extern int g_10ff8178;          // music on
extern void *g_10ff809c;        // players
extern struct s_WTab *g_10ff8a60;
#define g_10ff8a60 (*(void **)&g_10ff8a60) // musics
extern ulong g_10ff8714;        // music player
extern ulong g_10ff7e98;        // default player
extern ulong g_10ff89c8;        // next player id
extern ulong g_10ff89c4;        // max sound id
extern s_SNDdef **g_10ff7e9c;   // sounds
extern s_SNDgroup **g_10ff80d8; // groups
extern ulong g_10ff8788;        // max group id
extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
#define g_10ff8184 (*(ulong *)((char *)&g_10ff8180 + 0x4)) // voices
#define g_10ff86c0 (*(s_SNDS_WorldParams *)((char *)&g_10ff8180 + 0x540))
#define g_10ff86dc (*(s_SNDS_OptionsParams *)((char *)&g_10ff8180 + 0x55c))

static inline void SND_AppRelease(s_SNDapp *a, s_SNDplayer *p)
{
    s_SNDcbInfo info;
    if (a->m_ref == 0) {
        LG(1, "Error: Reference count of AppData is already 0");
    } else {
        a->m_ref--;
        if (a->m_ref == 0) {
            p->m_cb(0x80000000, a->m_a, a->m_b, &info);
            if (a)
                HeapFree(g_110cb9f0, 0, a);
        }
    }
}

void LOG_1011bfa0(ulong grp, s_SNDS_SoundParams *p); // 0x1011bfa0
int LOG_10119430(ulong a, ulong b, float f); // 0x10119430
int LOG_101147a0(s_SNDbuf *b, s_SNDS_BufferFormat *fmt, ulong size); // 0x101147a0
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10114f40(ulong snd, int force, int loop); // 0x10114f40
void LOG_10111b20(s_SNDgroup **g, ulong n, ulong pct); // 0x10111b20
int LOG_10113630(ulong speech, ulong *snd); // 0x10113630
int LOG_10118700(s_SNDplayer *p); // 0x10118700
int LOG_10118af0(s_SNDplayer *p); // 0x10118af0
void *SNDC_SampleOpen(char *name, s_SNDC_SampleHeader *h); // 0x10110650
int SNDC_SampleClose(void *h); // 0x101107c0

struct s_SNDS_SpeechInfo {
    ulong m_len;
    ulong m_04;
};

struct s_SNDS_InitData;
struct s_SNDS_DebugInfo {
    ulong m_00;                 // +0x00
    ulong m_04;                 // +0x04
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_10;                 // +0x10
    ulong m_14;                 // +0x14
    ulong m_18;                 // +0x18
    ulong m_1c;                 // +0x1c
    int _20;
    ulong m_24;                 // +0x24
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    int m_30[10];               // +0x30
    ulong m_58;                 // +0x58
    ulong m_5c;                 // +0x5c
    ulong m_60;                 // +0x60
};

struct s_SNDS_PlayerDebugInfo {
    ulong m_wait;               // +0x00
    int m_wake;                 // +0x04
    int m_08;                   // +0x08
    ulong m_n;                  // +0x0c
    ulong m_vol;                // +0x10
};

typedef void (*t_SNDcapture)(void *, ulong, void *);

struct s_SNDcapture {
    t_SNDcapture m_cb;          // +0x00
    int _04[2];
    ulong m_flags;              // +0x0c
    void *m_user;               // +0x10
    int _14[29];
    s_SNDbuf m_buf;             // +0x88
    int _d4[5];
    int m_e8;                   // +0xe8
    ulong m_ec;                 // +0xec
    ulong m_f0;                 // +0xf0
    ulong m_f4;                 // +0xf4
    int m_f8;                   // +0xf8
    int _fc[6];
};

extern s_SNDcapture g_10ff88b0;
extern s_SNDS_InitData g_10ff8180;
extern float g_10ff8174;
extern ulong g_10ff7db8;
extern ulong g_10ff7db4;
extern float g_10ff80dc;
extern ulong g_10ff80e8;
extern ulong g_10ff8798;
extern ulong g_10ff8784;
extern ulong g_10ff80a4;
extern int g_10ff80b0[10];
extern IDirectSound *g_10ff8764;
extern ulong g_10ff8758;
extern float g_10ff8760;
extern float g_10181804[5];

// FUNCTION: LOGS 0x1011b7d0
int SNDS_CreateCaptureBuffer(t_SNDcapture cb, void *user, s_SNDS_BufferFormat *fmt, ulong ms)
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!cb || !fmt)
        return 0;
    if (g_10ff88b0.m_flags & 0x20)
        return 0;
    LOG_10130670(&g_10ff88b0, sizeof(s_SNDcapture));
    ulong size = fmt->m_chans * fmt->m_bits / 8 * fmt->m_rate * ms / 1000;
    if (!LOG_101147a0(&g_10ff88b0.m_buf, fmt, size * 2))
        return 0;
    g_10ff88b0.m_f0 = size;
    g_10ff88b0.m_flags = 0x1b0;
    g_10ff88b0.m_ec = fmt->m_rate * ms / 1000;
    g_10ff88b0.m_f4 = ms;
    g_10ff88b0.m_cb = cb;
    g_10ff88b0.m_e8 = 0;
    g_10ff88b0.m_f8 = 0;
    g_10ff88b0.m_user = user;
    return 1;
}

// FUNCTION: LOGS 0x1011b8c0
int SNDS_ReleaseCaptureBuffer()
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!(g_10ff88b0.m_flags & 0x20))
        return 0;
    int r = LOG_10114870(&g_10ff88b0.m_buf);
    g_10ff88b0.m_flags = 0;
    return r;
}

// FUNCTION: LOGS 0x1011b900
int SNDS_StartCapture()
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!(g_10ff88b0.m_flags & 0x20))
        return 0;
    if (g_10ff88b0.m_flags & 0x200)
        return 1;
    if (g_10ff88b0.m_buf.m_cap->Start(DSCBSTART_LOOPING) < 0)
        return 0;
    g_10ff88b0.m_flags |= 0x200;
    return 1;
}

// FUNCTION: LOGS 0x1011b950
int SNDS_StopCapture()
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!(g_10ff88b0.m_flags & 0x20))
        return 0;
    if (!(g_10ff88b0.m_flags & 0x200))
        return 0;
    HRESULT r = g_10ff88b0.m_buf.m_cap->Stop();
    g_10ff88b0.m_flags &= ~0x200;
    return r >= 0;
}

// FUNCTION: LOGS 0x1011b9a0
int SNDS_SetEnvironment(ulong a, ulong b, float f)
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    return LOG_10119430(a, b, f);
}

// FUNCTION: LOGS 0x1011b9e0
int SNDS_GetEnvironment(ulong *a, ulong *b, float *f)
{
    if (!g_10ff8a6c)
        return 0;
    *a = g_10ff7db8;
    *b = g_10ff7db4;
    *f = g_10ff80dc;
    return 1;
}

// FUNCTION: LOGS 0x1011baa0
int SNDS_PreloadSound(ulong snd, int force)
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (snd > g_10ff89c4 || !g_10ff7e9c[snd])
        return 0;
    if (g_10ff7e9c[snd]->m_flags & 0x400)
        return 1;
    int r = LOG_10114f40(snd, force, g_10ff7e9c[snd]->m_flags & 1);
    if (r)
        g_10ff7e9c[snd]->m_data->m_flags |= 1;
    return r;
}

static inline int SND_Len(s_SNDdef *d, ulong snd, ulong *len)
{
    s_SNDC_SampleHeader h;
    if (!d->m_len) {
        char *name = g_10ff7e9c[snd]->m_name;
        void *f = SNDC_SampleOpen(name, &h);
        if (!f)
            return 0;
        g_10ff7e9c[snd]->m_len = h.m_len;
        SNDC_SampleClose(f);
    }
    *len = g_10ff7e9c[snd]->m_len;
    return 1;
}

// FUNCTION: LOGS 0x1011bb10
int SNDS_GetSoundLength(ulong snd, ulong *len)
{
    if (!g_10ff8a6c || snd > g_10ff89c4)
        return 0;
    s_SNDdef *d = g_10ff7e9c[snd];
    if (!d) {
        LG(1, "!SNDS_GetSoundLength: unexisting sound ID");
        return 0;
    }
    return SND_Len(d, snd, len);
}

// FUNCTION: LOGS 0x1011bba0
int SNDS_GetInitData(s_SNDS_InitData **p)
{
    if (g_10ff8a6c)
        *p = &g_10ff8180;
    return 0;
}

// FUNCTION: LOGS 0x1011bbc0
int SNDS_SetHearableRatio(float f)
{
    if (!g_10ff8a6c)
        return 0;
    if (f <= 0.0f)
        return 0;
    g_10ff8174 = f;
    return 1;
}

// FUNCTION: LOGS 0x1011bbf0
int SNDS_GetHearableRatio(float *f)
{
    if (!g_10ff8a6c)
        return 0;
    *f = g_10ff8174;
    return 1;
}

// FUNCTION: LOGS 0x1011bc10
int SNDS_SetWorldParams(s_SNDS_WorldParams *p)
{
    if (!g_10ff8a6c)
        return 0;
    g_10ff86c0 = *p;
    return 1;
}

// FUNCTION: LOGS 0x1011bc40
int SNDS_GetWorldParams(s_SNDS_WorldParams *p)
{
    if (!g_10ff8a6c)
        return 0;
    *p = g_10ff86c0;
    return 1;
}

// FUNCTION: LOGS 0x1011bc70
int SNDS_GetOptionsParams(s_SNDS_OptionsParams *p)
{
    if (!g_10ff8a6c)
        return 0;
    *p = g_10ff86dc;
    return 1;
}

static inline int SND_SetSpeakers(ulong n)
{
    ulong cfg;
    switch (n) {
    case 1: cfg = DSSPEAKER_HEADPHONE; break;
    case 3: cfg = DSSPEAKER_QUAD; break;
    case 2: cfg = DSSPEAKER_STEREO; break;
    case 4: cfg = 6; break;
    default: return 0;
    }
    if (g_10ff8764->SetSpeakerConfig(cfg) < 0)
        return 0;
    g_10ff8758 = n;
    g_10ff8760 = g_10181804[n];
    return 1;
}

static inline void SND_SetPct(ulong pct)
{
    g_10ff86dc.m_18 = pct;
    LOG_10111b20(g_10ff80d8, g_10ff8788 + 1, pct);
}

// FUNCTION: LOGS 0x1011bca0
int SNDS_SetOptionsParams(s_SNDS_OptionsParams *p)
{
    if (!g_10ff8a6c)
        return 0;
    g_10ff86dc.m_08 = p->m_08 > 100 ? 100 : p->m_08;
    g_10ff86dc.m_04 = p->m_04 > 100 ? 100 : p->m_04;
    g_10ff86dc.m_0c = p->m_0c > 100 ? 100 : p->m_0c;
    g_10ff86dc.m_10 = p->m_10;
    g_10ff86dc.m_00 = p->m_00;
    if (p->m_18 > 100)
        p->m_18 = 100;
    if (g_10ff86dc.m_18 != p->m_18) {
        SND_SetPct(p->m_18);
    }
    if (g_10ff86dc.m_14 != p->m_14) {
        if (g_10ff818c) {
            g_10ff86dc.m_14 = p->m_14;
            return 1;
        }
        if (!SND_SetSpeakers(p->m_14))
            return 0;
        g_10ff86dc.m_14 = p->m_14;
    }
    return 1;
}

// FUNCTION: LOGS 0x1011bdd0
void SNDS_Debug_GetInfo(s_SNDS_DebugInfo *d, int fl)
{
    DSCAPS caps;
    LOG_10130670(d, 0x64);
    if (!g_10ff8a6c || g_10ff818c)
        return;
    ulong n = 0;
    for (ulong i = 0; i < g_10ff80e4; i++)
        if (!(g_10ff8794[i].m_flags & 0x10))
            n++;
    d->m_60 = g_10ff80e8;
    d->m_5c = g_10ff8798;
    d->m_10 = g_10ff80e4;
    d->m_14 = n;
    d->m_58 = g_10ff8784;
    d->m_24 = g_10ff89c4;
    d->m_28 = g_10ff8788 + 10000;
    d->m_2c = g_10ff80a4;
    LOG_1012ef80(d->m_30, g_10ff80b0, sizeof(d->m_30));
    caps.dwSize = sizeof(caps);
    if (g_10ff8764->GetCaps(&caps) >= 0) {
        d->m_0c = caps.dwFreeHw3DAllBuffers;
        d->m_08 = caps.dwMaxHw3DAllBuffers;
        d->m_00 = caps.dwMaxHwMixingAllBuffers;
        d->m_04 = caps.dwFreeHwMixingAllBuffers;
        d->m_18 = caps.dwMaxHw3DStreamingBuffers;
        d->m_1c = caps.dwFreeHw3DStreamingBuffers;
    }
}

// FUNCTION: LOGS 0x1011bed0
void SNDS_Debug_GetPlayerInfo(ulong id, s_SNDS_PlayerDebugInfo *d, int fl)
{
    s_SNDplayer *p;
    LOG_10130670(d, sizeof(*d));
    if (!g_10ff8a6c || g_10ff818c)
        return;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return;
    ulong t = LOG_10130d40();
    if (p->m_30 < t)
        d->m_wake = 1;
    if (p->m_28 > t)
        d->m_wait = p->m_28 - t;
    d->m_08 = p->m_14;
    d->m_vol = p->m_vol;
    for (ulong i = 0; i < g_10ff8184; i++) {
        if (g_10ff8794[i].m_playerId == id && (g_10ff8794[i].m_flags & 8))
            d->m_n++;
    }
    LOG_10130e30(g_10ff809c, id);
}

// FUNCTION: LOGS 0x1011c070
int SNDS_GetSpeechInfo(ulong speech, s_SNDS_SpeechInfo *p)
{
    ulong snd;
    if (!g_10ff8a6c)
        return 0;
    if (!LOG_10113630(speech, &snd))
        return 0;
    p->m_len = g_10ff7e9c[snd]->m_len;
    p->m_04 = g_10ff7e9c[snd]->m_40;
    return 1;
}

// FUNCTION: LOGS 0x1011c0c0
int SNDS_GetSoundInfo(ulong snd, s_SNDS_SoundParams *p)
{
    if (g_10ff8a6c) {
        if (snd <= g_10ff89c4) {
            if (g_10ff7e9c[snd]) {
                p->m_group = 0;
                p->m_maxHi = p->m_maxLo = g_10ff7e9c[snd]->m_max;
                p->m_minHi = p->m_minLo = g_10ff7e9c[snd]->m_min;
                p->m_loop = g_10ff7e9c[snd]->m_flags & 1;
                return 1;
            }
        } else if (snd >= 10000 && snd <= g_10ff8788 + 10000) {
            ulong g = snd - 10000;
            if (g_10ff80d8[g]) {
                p->m_group = 1;
                p->m_maxLo = 1000000.0f;
                *(int *)&p->m_maxHi = 0;
                p->m_minLo = 1000000.0f;
                *(int *)&p->m_minHi = 0;
                p->m_loop = 0;
                LOG_1011bfa0(g, p);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1011c6d0
int SNDS_Music_Stop(ulong id)
{
    s_SNDmusic *m;
    if (g_10ff8a6c) {
        if (g_10ff818c)
            return 1;
        if (g_10ff8178) {
            if (LOG_10130dd0(g_10ff8a60, id, &m) == 0) {
                m->m_30 = LOG_10130d40();
                LOG_10130e30(g_10ff8a60, id);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1011c740
int SNDS_Music_FadeVolume(ulong id, ulong vol, ulong ms)
{
    s_SNDmusic *m;
    if (g_10ff8a6c) {
        if (g_10ff818c)
            return 1;
        if (g_10ff8178) {
            if (vol > 100)
                vol = 100;
            if (LOG_10130dd0(g_10ff8a60, id, &m) == 0) {
                if (!ms) {
                    m->m_vol = vol * 0.01f;
                    m->m_t1 = 0xffffffff;
                } else {
                    m->m_t0 = LOG_10130d40();
                    m->m_t1 = m->m_t0 + ms;
                    m->m_from = m->m_vol;
                    m->m_to = vol * 0.01f;
                }
                LOG_10130e30(g_10ff8a60, id);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1011c840
int SNDS_Music_StopFade(ulong id, ulong ms)
{
    s_SNDmusic *m;
    if (g_10ff8a6c) {
        if (g_10ff818c)
            return 1;
        if (g_10ff8178) {
            if (LOG_10130dd0(g_10ff8a60, id, &m) == 0) {
                if (ms) {
                    m->m_28 = LOG_10130d40();
                    m->m_2c = m->m_28 + ms;
                    m->m_30 = m->m_28 + ms;
                    m->m_20 = m->m_1c;
                    m->m_24 = 0;
                } else {
                    m->m_2c = 0xffffffff;
                    m->m_30 = LOG_10130d40();
                }
                LOG_10130e30(g_10ff8a60, id);
                return 1;
            }
        }
    }
    return 0;
}

static inline int BUF_GetPos(s_SNDbuf *b, ulong *pos)
{
    ulong play, write;
    if (b->m_flags & 0x10) {
        if (b->m_cap->GetCurrentPosition(&play, &write) < 0)
            return 0;
        *pos = write;
    } else {
        if (b->m_ds->GetCurrentPosition(&play, &write) < 0)
            return 0;
        *pos = play;
    }
    return 1;
}

static inline int BUF_Stop(s_SNDbuf *b)
{
    return b->m_ds->Stop() >= 0;
}

static inline int BUF_Play(s_SNDbuf *b, ulong loop)
{
    if (b->m_ds->Play(0, 0, loop) < 0) {
        LG(1, "!SNDS_iHAL_Play: can''t play sound buffer");
        return 0;
    }
    b->m_plays++;
    return 1;
}

static inline int VOICE_Pause(s_SNDvoice *v, ulong t)
{
    if (!(v->m_flags & 0x10))
        return 0;
    if (!(v->m_flags & 8))
        return 0;
    if (v->m_2c > t) {
        v->m_2c -= t;
        v->m_30 -= t;
    } else {
        v->m_2c = 0;
        v->m_30 = 0;
    }
    if (v->m_flags & 4)
        return 1;
    if (!BUF_GetPos(&v->m_buf, &v->m_pos))
        return 0;
    if (!BUF_Stop(&v->m_buf))
        return 0;
    v->m_flags |= 4;
    return 1;
}

static inline int VOICE_Resume(s_SNDvoice *v, ulong t)
{
    if (!(v->m_flags & 0x10))
        return 0;
    if (!(v->m_flags & 4))
        return 0;
    if (v->m_2c) {
        v->m_2c += t;
        v->m_30 += t;
    }
    if (!BUF_GetPos(&v->m_buf, &v->m_pos))
        return 0;
    ulong fl = 0;
    if (v->m_38 & 0x401)
        fl = DSBPLAY_LOOPING;
    if (!BUF_Play(&v->m_buf, fl))
        return 0;
    v->m_flags &= ~4;
    return 1;
}

static inline void MUS_PauseVoices(ulong id, ulong t)
{
    for (ulong i = 0; i < g_10ff8184; i++) {
        if ((g_10ff8794[i].m_38 & 0x800000) && g_10ff8794[i].m_music == id && (g_10ff8794[i].m_flags & 0x10))
            VOICE_Pause(&g_10ff8794[i], t);
    }
}

static inline void MUS_ResumeVoices(ulong id, ulong t)
{
    for (ulong i = 0; i < g_10ff8184; i++) {
        if ((g_10ff8794[i].m_38 & 0x800000) && g_10ff8794[i].m_music == id && (g_10ff8794[i].m_flags & 0x10))
            VOICE_Resume(&g_10ff8794[i], t);
    }
}

// FUNCTION: LOGS 0x1011c900
int SNDS_Music_PauseAll(ulong ms)
{
    ulong i = 0;
    ulong id;
    s_SNDmusic *m;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!g_10ff8178)
        return 0;
    ulong t = LOG_10130d40();
    while (!LOG_10130e10(g_10ff8a60, i, &id, &m)) {
        if (!ms) {
            if (!(m->m_flags & 4)) {
                MUS_PauseVoices(id, t);
                m->m_flags |= 4;
                m->m_34 = 0xffffffff;
                if (m->m_t1 != 0xffffffff) {
                    m->m_t1 -= t;
                    m->m_t0 -= t;
                }
            }
        } else if (!m->m_pause) {
            m->m_28 = t;
            m->m_2c = m->m_28 + ms;
            m->m_20 = m->m_1c;
            m->m_24 = 0.1f;
            m->m_34 = m->m_2c;
            if (m->m_t1 != 0xffffffff) {
                m->m_t1 -= t;
                m->m_t0 -= t;
            }
        }
        m->m_pause++;
        LOG_10130e30(g_10ff8a60, id);
        i++;
    }
    return 1;
}

// FUNCTION: LOGS 0x1011cb40
int SNDS_Music_UnPauseAll(ulong ms)
{
    ulong i = 0;
    ulong id;
    s_SNDmusic *m;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!g_10ff8178)
        return 0;
    ulong t = LOG_10130d40();
    while (!LOG_10130e10(g_10ff8a60, i, &id, &m)) {
        if (m->m_pause) {
            m->m_pause--;
            if (!m->m_pause && m->m_30 == 0xffffffff) {
                if (m->m_flags & 4) {
                    MUS_ResumeVoices(id, t);
                    m->m_flags &= ~4;
                }
                m->m_20 = m->m_1c;
                m->m_24 = 1.0f;
                m->m_28 = t;
                m->m_2c = t + ms;
                if (m->m_t1 != 0xffffffff) {
                    m->m_t1 += t;
                    m->m_t0 += t;
                }
            }
        }
        LOG_10130e30(g_10ff8a60, id);
        i++;
    }
    return 1;
}

// FUNCTION: LOGS 0x1011cd90
int SNDS_Music_StopAll()
{
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (LOG_10130dd0(g_10ff809c, g_10ff8714, &p))
        return 0;
    int r = LOG_10118af0(p);
    if (r)
        r = LOG_10118700(p);
    LOG_10130e30(g_10ff809c, g_10ff8714);
    return r;
}

// FUNCTION: LOGS 0x1011e060
int SNDS_SetUnhearableDistances(float *f)
{
    LOG_1012ef80(g_10181804, f, 20);
    g_10ff8760 = g_10181804[g_10ff8758];
    return 1;
}

// FUNCTION: LOGS 0x1011e090
int SNDS_GetUnhearableDistances(float *f)
{
    LOG_1012ef80(f, g_10181804, 20);
    return 1;
}
