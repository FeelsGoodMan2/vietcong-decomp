// logs.dll: SNDS_* players and playing of sounds.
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
    int m_cc;                   // +0xcc
    void *m_file;               // +0xd0
    int _d4[16];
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
extern void *g_10ff8a60;        // musics
extern ulong g_10ff8714;        // music player
extern ulong g_10ff7e98;        // default player
extern ulong g_10ff89c8;        // next player id
extern ulong g_10ff89c4;        // max sound id
extern s_SNDdef **g_10ff7e9c;   // sounds
extern s_SNDgroup **g_10ff80d8; // groups
extern ulong g_10ff8788;        // max group id
extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
extern ulong g_10ff8184;        // voices
#define g_10ff86c0 (*(s_SNDS_WorldParams *)((char *)&g_10ff8180 + 0x540))
extern s_SNDS_OptionsParams g_10ff86dc;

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

int LOG_10118290(s_SNDplayer *p, ulong snd, s_SNDapp *app, ulong a, ulong b, ulong c, ulong d); // 0x10118290
int LOG_10118490(s_SNDplayer *p, ulong snd, ulong fl, s_SNDapp *app, s_SNDS_BufferFormat *fmt, ulong d); // 0x10118490
int LOG_10118700(s_SNDplayer *p); // 0x10118700
int LOG_101188f0(s_SNDplayer *p); // 0x101188f0
int LOG_10118af0(s_SNDplayer *p); // 0x10118af0
int LOG_10118c80(s_SNDplayer *p); // 0x10118c80
void LOG_10119130(); // 0x10119130
int LOG_10113630(ulong speech, ulong *snd); // 0x10113630
int LOG_10110bb0(ulong id, struct s_SNDwaiting *w); // 0x10110bb0

struct s_SNDS_PlayerInit {
    int m_00;                   // +0x00
    ulong m_flags;              // +0x04
    t_SNDcb m_cb;               // +0x08
    s_SNDwake *m_wake;          // +0x0c
};

struct s_SNDS_PlayerParams {
    ulong m_vol;                // +0x00
    ulong m_time;               // +0x04
};

static inline int SND_StopAll()
{
    ulong n;
    ulong *ids;
    s_SNDplayer *p;
    if (LOG_10130ed0(g_10ff809c, &ids, &n))
        return 0;
    if (n) {
        for (ulong i = 0; i < n; i++) {
            if (LOG_10130dd0(g_10ff809c, ids[i], &p))
                return 0;
            LOG_10118af0(p);
            LOG_10118700(p);
            LOG_10130e30(g_10ff809c, ids[i]);
        }
        LOG_10130ef0(ids);
    }
    return 1;
}

// FUNCTION: LOGS 0x1011aa40
int SNDS_StopAllSounds()
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    return SND_StopAll();
}

// FUNCTION: LOGS 0x1011ae30
int SNDS_Player_Create(s_SNDS_PlayerInit *init, int def, ulong *out)
{
    if (g_10ff8a6c) {
        s_SNDplayer *p = (s_SNDplayer *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDplayer));
        if (!p)
            return 0;
        LOG_10130670(p, sizeof(s_SNDplayer));
        ulong id = g_10ff89c8++;
        if (LOG_10130d50(g_10ff809c, id, p, 0xffffffff)) {
            HeapFree(g_110cb9f0, 0, p);
            return 0;
        }
        p->m_tab = LOG_10130f00(LOG_10110bb0, 0);
        if (!p->m_tab) {
            LOG_10130e30(g_10ff809c, id);
            HeapFree(g_110cb9f0, 0, p);
            return 0;
        }
        if (init->m_flags & 2)
            p->m_wake = init->m_wake;
        p->m_flags = init->m_flags;
        if (!(p->m_flags & 0xe0000000))
            p->m_flags |= 0x80000000;
        p->m_vol = 100;
        p->m_id = id;
        p->m_14 = init->m_00;
        p->m_cb = init->m_cb;
        p->m_20 = p->m_2c = p->m_28 = p->m_30 = LOG_10130d40();
        p->m_30 += g_10ff86c0.m_14;
        p->m_34 = 0;
        p->m_fadeEnd = 0;
        p->m_volTo = p->m_vol;
        p->m_state = 2;
        if (def)
            g_10ff7e98 = id;
        *out = id;
    }
    return 1;
}

// FUNCTION: LOGS 0x1011af60
int SNDS_Player_Stop(ulong id)
{
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    int r = LOG_10118af0(p);
    LOG_10130e30(g_10ff809c, id);
    return r;
}

// FUNCTION: LOGS 0x1011afd0
int SNDS_Player_Play(ulong id)
{
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    int r = LOG_10118700(p);
    LOG_10130e30(g_10ff809c, id);
    return r;
}

// FUNCTION: LOGS 0x1011b040
int SNDS_Player_Pause(ulong id)
{
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    int r = LOG_101188f0(p);
    LOG_10130e30(g_10ff809c, id);
    return r;
}

// FUNCTION: LOGS 0x1011b0b0
int SNDS_Player_RenderFrame(ulong id)
{
    s_SNDplayer *p;
    int r;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (p->m_state == 2)
        r = LOG_10118c80(p);
    else
        r = 1;
    LOG_10130e30(g_10ff809c, id);
    return r;
}

static inline int SND_Stop(ulong id)
{
    s_SNDplayer *p;
    if (g_10ff818c)
        return 1;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    int r = LOG_10118af0(p);
    LOG_10130e30(g_10ff809c, id);
    return r;
}

// FUNCTION: LOGS 0x1011b130
int SNDS_Player_Destroy(ulong id)
{
    if (!g_10ff8a6c)
        return 1;
    SND_Stop(id);
    LG(3, "SNDS_Player_Destroy");
    return LOG_10130e30(g_10ff809c, id) == 0;
}

// FUNCTION: LOGS 0x1011b1b0
int SNDS_Player_SetParams(ulong id, s_SNDS_PlayerParams *par)
{
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (par->m_vol > 100)
        par->m_vol = 100;
    if (par->m_time == 0) {
        p->m_vol = par->m_vol;
        p->m_volTo = par->m_vol;
        p->m_fadeEnd = 0;
    } else {
        p->m_volTo = par->m_vol;
        if (!(p->m_state & 5)) {
            ulong t = LOG_10130d40();
            p->m_fadeEnd = t + par->m_time;
            p->m_fadeStart = t;
        } else {
            p->m_fadeEnd = par->m_time;
            p->m_fadeStart = 0;
        }
    }
    LOG_10130e30(g_10ff809c, id);
    return 1;
}

// FUNCTION: LOGS 0x1011b280
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f)
{
    s_SNDcbInfo info;
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (p->m_state != 1 && p->m_state != 4) {
        if (g_10ff818c) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        s_SNDapp *app = (s_SNDapp *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDapp));
        if (!app) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        app->m_a = a;
        app->m_b = b;
        app->m_ref = 1;
        LOG_10118290(p, snd, app, c, d, e, f);
        SND_AppRelease(app, p);
        LOG_10130e30(g_10ff809c, id);
        return 1;
    }
    p->m_cb(0x80000000, a, b, &info);
    LOG_10130e30(g_10ff809c, id);
    return 1;
}

// FUNCTION: LOGS 0x1011b450
int SNDS_PlayBuffer(ulong id, ulong snd, void *a, ulong b, ulong c, s_SNDS_BufferFormat *fmt, ulong d)
{
    s_SNDcbInfo info;
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (!id)
        id = g_10ff7e98;
    if (g_10ff818c)
        return 0;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (p->m_state != 1 && p->m_state != 4) {
        if (snd > g_10ff89c4 || !g_10ff7e9c[snd]) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        s_SNDapp *app = (s_SNDapp *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDapp));
        if (!app) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        app->m_a = a;
        app->m_b = b;
        app->m_ref = 1;
        LOG_10118490(p, snd, c, app, fmt, d);
        SND_AppRelease(app, p);
        LOG_10130e30(g_10ff809c, id);
        return 1;
    }
    p->m_cb(0x80000000, a, b, &info);
    LOG_10130e30(g_10ff809c, id);
    return 1;
}

// FUNCTION: LOGS 0x1011b600
int SNDS_PlaySpeech(ulong id, ulong speech, void *a, ulong b, ulong c, ulong d, ulong e)
{
    s_SNDcbInfo info;
    ulong snd;
    s_SNDplayer *p;
    if (!g_10ff8a6c)
        return 0;
    if (!id)
        id = g_10ff7e98;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (p->m_state != 1 && p->m_state != 4) {
        if (!LOG_10113630(speech, &snd)) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        if (g_10ff818c) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        s_SNDapp *app = (s_SNDapp *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDapp));
        if (!app) {
            p->m_cb(0x80000000, a, b, &info);
            LOG_10130e30(g_10ff809c, id);
            return 1;
        }
        app->m_a = a;
        app->m_b = b;
        app->m_ref = 1;
        LOG_10118290(p, snd, app, c, d, e, 0);
        SND_AppRelease(app, p);
        LOG_10130e30(g_10ff809c, id);
        return 1;
    }
    p->m_cb(0x80000000, a, b, &info);
    LOG_10130e30(g_10ff809c, id);
    return 1;
}

static inline int SND_RenderFrame(ulong id)
{
    s_SNDplayer *p;
    int r;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (LOG_10130dd0(g_10ff809c, id, &p))
        return 0;
    if (p->m_state == 2)
        r = LOG_10118c80(p);
    else
        r = 1;
    LOG_10130e30(g_10ff809c, id);
    return r;
}

// FUNCTION: LOGS 0x1011ba20
void SNDS_DoTick()
{
    if (g_10ff8a6c && !g_10ff818c) {
        LOG_10119130();
        if (g_10ff8178)
            SND_RenderFrame(g_10ff8714);
    }
}
