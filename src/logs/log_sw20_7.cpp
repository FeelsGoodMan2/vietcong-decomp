// logs.dll: SNDS start of sounds, batches and music fading.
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
    float m_00[3];
    float m_dist;               // +0x0c
    int _10[4];
    void *m_buf;                // +0x20
    ulong m_size;               // +0x24
    int _28;
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
    ulong m_ref;                // +0x08
    ulong m_grp;                // +0x0c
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
    ulong m_snd;                // +0x20
    int m_24;                   // +0x24
    int m_28;                   // +0x28
    int m_2c;                   // +0x2c
    int m_30;                   // +0x30
    int m_34;                   // +0x34
    int m_38;                   // +0x38
    int m_3c;                   // +0x3c
    int _40;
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
    int _1c;
    int m_20;                   // +0x20
    int m_24;                   // +0x24
    int _28;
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
    int m_5c[5];                // +0x5c
    float m_70;                 // +0x70
    int _74;
    float m_78;                 // +0x78
    int _7c[3];
    s_SNDbuf m_buf;             // +0x88
    ulong m_hdr[5];             // +0xd4
    ulong m_e8;                 // +0xe8
    ulong m_ec;                 // +0xec
    ulong m_f0;                 // +0xf0
    ulong m_f4;                 // +0xf4
    ulong m_f8;                 // +0xf8
    int _fc[2];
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
    int m_08;                   // +0x08
    ulong m_flags;              // +0x0c
    ulong m_10;                 // +0x10
    int m_14;                   // +0x14
    int _18[2];
    ulong m_refs;               // +0x20
    ulong m_time;               // +0x24
    float m_min;                // +0x28
    float m_max;                // +0x2c
    float m_30;                 // +0x30
    int m_34;
    ulong m_len;                // +0x38
    ulong m_speech;             // +0x3c
    ulong m_40;                 // +0x40
    ulong m_44;                 // +0x44
    ulong m_48;                 // +0x48
    int _4c;
    s_SNDdata *m_data;          // +0x50
    ulong m_54;                 // +0x54
};

struct s_SNDgroup {
    int m_type;                 // +0x00
    ulong m_db;                 // +0x04
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_10;                 // +0x10
    ulong m_14;                 // +0x14
    int _18;
    ulong m_1c;                 // +0x1c
    ulong m_20;                 // +0x20
    ulong m_n;                  // +0x24
    ulong *m_ids;               // +0x28
};

struct s_SNDmusicItem {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};

struct s_SNDmusic {
    ulong m_id;                 // +0x00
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
    int m_refs;                 // +0x38
    s_SNDmusicItem m_items[8];  // +0x3c
    int m_pause;                // +0xbc
    int _c0;
    ulong m_flags;              // +0xc4
};

struct s_SNDS_WorldParams {
    float m_00;
    ulong m_04;
    int m_08[3];
    ulong m_14;
    float m_18;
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
extern int g_10ff818c;          // no sound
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
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff8184 (*(ulong *)((char *)&g_10ff8180 + 0x4)) // voices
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


extern IDirectSound *g_10ff8764;
extern IDirectSoundCapture *g_10ff8718;

void *SNDC_SampleOpen(char *name, s_SNDC_SampleHeader *h); // 0x10110650
int SNDC_SampleClose(void *h); // 0x101107c0

extern float g_10ff8174;
extern float g_10ff8760;
extern int g_10ff80ec;
extern char g_10ff7f98[];
extern ulong g_10ff86f8[6];
extern void *g_10ff876c;
extern ulong g_10ff7db8;
extern ulong g_10ff7db4;
extern float g_10ff80dc;
extern int g_10ff8188;
extern int g_10ff80a8;
extern IKsPropertySet *g_10ff89e4;
extern const GUID g_10160fd0;

ulong LOG_10130f50(ulong n); // 0x10130f50
ulong LOG_1012efe0(const char *s); // 0x1012efe0
int LOG_10110810(void *f, void *buf, ulong n); // 0x10110810
int LOG_101108b0(void *f, ulong pos); // 0x101108b0
ulong LOG_10110910(void *f, ulong n); // 0x10110910
int LOG_10114500(s_SNDbuf *b, int *fmt, ulong size, int a, ulong fl, int c, ulong snd); // 0x10114500
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10114c70(s_SNDbuf *b, void *data, ulong ofs, ulong size); // 0x10114c70
int LOG_10114d60(s_SNDbuf *b, void *f, ulong ofs, ulong size, ulong n); // 0x10114d60
int LOG_10114e60(s_SNDbuf *b, t_SNDcb cb, s_SNDapp *app, ulong ofs, ulong size); // 0x10114e60
int LOG_10114f40(ulong snd, int force, int loop); // 0x10114f40
ulong LOG_10115e10(ulong id); // 0x10115e10
int LOG_101165f0(s_SNDvoice *v, int a); // 0x101165f0
int LOG_10117600(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, float dist, ulong d); // 0x10117600
int SNDS_iOpenSpeechFile(ulong id, s_SNDC_SampleHeader *h, char *type, char **name); // 0x101133e0
int LOG_101307d0(char *buf, char *fmt, ...); // 0x101307d0
int LOG_101306a0(char *d, char *s); // 0x101306a0
float LOG_10130f60(float f); // 0x10130f60
float LOG_10130fc0(float f); // 0x10130fc0
float LOG_10130ff0(float f); // 0x10130ff0
void COM_message(char *fmt, ...); // 0x101383a0

struct s_SNDwaiting {
    ulong m_snd;                // +0x00
    ulong m_time;               // +0x04
    ulong m_fl;                 // +0x08
    int m_a;                    // +0x0c
    float m_dist;               // +0x10
    ulong m_d;                  // +0x14
    s_SNDplayer *m_player;      // +0x18
    s_SNDapp *m_app;            // +0x1c
};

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

int LOG_10117560(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, float dist, ulong delay, ulong d); // 0x10117560

// STUB: LOGS 0x10118090 logic complete; shared return 1 block and load of fl differ
int LOG_10118090(s_SNDplayer *p, s_SNDgroup *g, s_SNDapp *app, int a, ulong fl, ulong delay)
{
    s_SNDcbInfo info;
    ulong len = 0;
    ulong ofs;
    int r;
    ulong t = LOG_10130d40();
    if (t < g->m_14)
        goto out;
    app->m_grp = 0;
    if (fl & 0x80000000)
        r = p->m_cb(2, app->m_a, app->m_b, &info);
    else {
        r = fl;
        info.m_dist = 0;
    }
    s_SNDdef *d;
    d = g_10ff7e9c[g->m_ids[0]];
    if (d->m_flags & 1) {
        if (info.m_dist >= d->m_max) {
        out:
            return 1;
        }
    } else if (d->m_30 == 0.0f) {
        if (g_10ff8174 * d->m_max < info.m_dist)
            goto out2;
    }
    if (!r) {
    out2:
        return 1;
    }
    ulong n, i;
    ofs = 0;
    if (delay)
        ofs = delay;
    else if (g_10ff86c0.m_18 != 0.0f)
        ofs = (ulong)(info.m_dist / g_10ff86c0.m_18 * 1000.0f);
    n = LOG_10130f50(g->m_08) + 1;
    for (i = 0; i < n; i++) {
        ulong k = LOG_10130f50(g->m_n);
        if (ofs < 100)
            LOG_10117600(p, g->m_ids[k], app, a, fl, info.m_dist, 0);
        else
            LOG_10117560(p, g->m_ids[k], app, a, fl, info.m_dist, ofs, 0);
        ulong snd = g->m_ids[k];
        SND_Len(g_10ff7e9c[snd], snd, &len);
        ofs += LOG_10130f50(g->m_0c) + len;
    }
    g->m_14 = LOG_10130f50(g->m_10) + g->m_10 + ofs + t;
    return 1;
}

// FUNCTION: LOGS 0x10118290
int LOG_10118290(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, ulong delay, ulong d)
{
    s_SNDcbInfo info;
    if (snd >= 10000) {
        ulong gi = snd - 10000;
        if (gi > g_10ff8788 || !g_10ff80d8[gi])
            return 0;
        if (g_10ff80d8[gi]->m_type == 2)
            return LOG_10118090(p, g_10ff80d8[gi], app, a, fl, delay);
        app->m_grp = snd;
        snd = LOG_10115e10(snd);
    } else {
        app->m_grp = 0;
        if (snd > g_10ff89c4 || !g_10ff7e9c[snd])
            return 0;
    }
    if (fl & 0x80000000) {
        if ((g_10ff7e9c[snd]->m_flags & 0x40000002) == 0x40000002) {
            info.m_00[0] = 0;
            info.m_00[1] = 0;
            info.m_00[2] = 0;
            info.m_dist = 0;
        } else {
            int r = p->m_cb(2, app->m_a, app->m_b, &info);
            if (g_10ff7e9c[snd]->m_flags & 1) {
                if (info.m_dist >= g_10ff7e9c[snd]->m_max)
                    return 1;
            } else if (g_10ff7e9c[snd]->m_30 == 0.0f) {
                if (g_10ff8174 * g_10ff7e9c[snd]->m_max < info.m_dist)
                    goto out;
            }
            if (!r) {
            out:
                return 1;
            }
        }
    } else
        info.m_dist = 0;
    if (!delay && g_10ff86c0.m_18 != 0.0f && !(g_10ff7e9c[snd]->m_flags & 1))
        delay = (ulong)(info.m_dist / g_10ff86c0.m_18 * 1000.0f);
    if (delay < 20)
        return LOG_10117600(p, snd, app, a, fl, info.m_dist, d);
    return LOG_10117560(p, snd, app, a, fl, info.m_dist, delay, d);
}

struct s_SNDmusicOut {
    int m_00[4];                // +0x00
    int _10[2];
    float m_vol;                // +0x18
};

// FUNCTION: LOGS 0x10119700
int LOG_10119700(ulong fl, s_SNDmusic *m, ulong idx, s_SNDmusicOut *out)
{
    if (fl & 0x80000000) {
        if (--m->m_refs == 0)
            LOG_10130e30(g_10ff8a60, m->m_id);
        return 1;
    }
    ulong t = LOG_10130d40();
    if (m->m_30 != 0xffffffff && m->m_30 <= t)
        return 0;
    if (m->m_34 != 0xffffffff && m->m_34 <= t) {
        ulong id = m->m_id;
        for (ulong i = 0; i < g_10ff8184; i++) {
            if ((g_10ff8794[i].m_38 & 0x800000) && g_10ff8794[i].m_music == id && (g_10ff8794[i].m_flags & 0x10))
                VOICE_Pause(&g_10ff8794[i], t);
        }
        m->m_flags |= 4;
        m->m_34 = 0xffffffff;
    }
    if (fl & 8) {
        if (m->m_2c != 0xffffffff) {
            if (m->m_2c <= t) {
                m->m_1c = m->m_24;
                m->m_2c = 0xffffffff;
            } else
                m->m_1c = (float)(t - m->m_28) / (float)(m->m_2c - m->m_28) * (m->m_24 - m->m_20) + m->m_20;
        }
        if (m->m_t1 != 0xffffffff && !m->m_pause) {
            if (m->m_t1 <= t) {
                m->m_t1 = 0xffffffff;
                m->m_vol = m->m_to;
            } else
                m->m_vol = (float)(t - m->m_t0) / (float)(m->m_t1 - m->m_t0) * (m->m_to - m->m_from) + m->m_from;
        }
        out->m_vol = m->m_1c * m->m_vol;
    }
    if (fl & 1) {
        out->m_00[0] = m->m_items[idx].m_00;
        out->m_00[1] = m->m_items[idx].m_04;
        out->m_00[2] = m->m_items[idx].m_08;
    }
    if (fl & 2)
        out->m_00[3] = m->m_items[idx].m_0c;
    return 1;
}
