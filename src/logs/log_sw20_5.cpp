// logs.dll: SNDC_* sample files, voice release callbacks and sound database checks.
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
extern int g_10ff818c;          // no sound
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
extern s_SNDS_WorldParams g_10ff86c0;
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

struct vorbis_info;
struct ogg_sync_state;
extern "C" void vorbis_info_clear(vorbis_info *v);
extern "C" int ogg_sync_clear(ogg_sync_state *o);

struct s_SNDCfmt {
    WORD m_tag;                 // +0x00
    WORD m_chans;               // +0x02
    ulong m_rate;               // +0x04
    ulong m_avg;                // +0x08
    WORD m_align;               // +0x0c
    WORD m_bits;                // +0x0e
    void *m_data;               // +0x10
    int _14;
    ulong m_total;              // +0x18
    int _1c[2];
    ulong m_len;                // +0x24
};

struct s_SNDCfile {
    void *m_f;                  // +0x00
    s_SNDCfmt m_fmt;            // +0x04
    int m_type;                 // +0x2c
    char *m_ogg;                // +0x30
    ulong m_pos;                // +0x34
    int _38[3];
    void *m_buf;                // +0x44
    ulong m_frame;              // +0x48
};

struct s_SNDwaiting {
    int _00[2];
    void *m_08;                 // +0x08
    int _0c[3];
    s_SNDplayer *m_player;      // +0x18
    s_SNDapp *m_app;            // +0x1c
};

extern void *g_10ff7da4;
extern int g_10ff7da8;
extern float g_10181818[5];

void BF_FileClose(void *f); // 0x1001a2c0
int LOG_1010fca0(s_SNDCfile *f, void *buf, ulong n); // 0x1010fca0
int LOG_10110060(s_SNDCfile *f, void *buf, ulong n); // 0x10110060
void *LOG_1010f6d0(char *name, s_SNDCfmt *fmt, char **ogg); // 0x1010f6d0
void *LOG_1010fa30(char *name, s_SNDCfmt *fmt); // 0x1010fa30
ulong LOG_1012efe0(const char *s); // 0x1012efe0
int LOG_101307d0(char *buf, char *fmt, ...); // 0x101307d0
ulong LOG_10130e50(void *tab, ulong id, int a); // 0x10130e50
int LOG_10130f20(void *tab, int a, int b); // 0x10130f20
ulong LOG_10130f50(ulong n); // 0x10130f50
float LOG_10131010(float f); // 0x10131010
int LOG_10114870(s_SNDbuf *b); // 0x10114870

// FUNCTION: LOGS 0x10110530
int LOG_10110530(ulong id, s_SNDCfile *f)
{
    switch (f->m_type) {
    case 2: {
        char *ogg = f->m_ogg;
        void *h = f->m_f;
        if (ogg) {
            vorbis_info_clear((vorbis_info *)(ogg + 0x1b8));
            ogg_sync_clear((ogg_sync_state *)ogg);
            HeapFree(g_110cb9f0, 0, ogg);
        }
        if (f->m_fmt.m_data) {
            HeapFree(g_110cb9f0, 0, f->m_fmt.m_data);
            f->m_fmt.m_data = 0;
        }
        BF_FileClose(h);
        break;
    }
    case 1: {
        void *h = f->m_f;
        if (f->m_fmt.m_data) {
            HeapFree(g_110cb9f0, 0, f->m_fmt.m_data);
            f->m_fmt.m_data = 0;
        }
        BF_FileClose(h);
        break;
    }
    }
    if (f->m_buf) {
        HeapFree(g_110cb9f0, 0, f->m_buf);
        f->m_buf = 0;
    }
    if (f)
        HeapFree(g_110cb9f0, 0, f);
    return 1;
}

// FUNCTION: LOGS 0x101105f0
int LOG_101105f0()
{
    if (g_10ff7da8)
        return 0;
    g_10ff7da4 = LOG_10130f00(LOG_10110530, 0);
    g_10ff7da8 = 1;
    return 1;
}

// FUNCTION: LOGS 0x10110620
int LOG_10110620()
{
    if (!g_10ff7da8)
        return 0;
    LOG_10130f20(g_10ff7da4, 1, 0);
    g_10ff7da8 = 0;
    return 1;
}

static inline void WAV_Close(s_SNDCfile *f)
{
    void *h = f->m_f;
    if (f->m_fmt.m_data) {
        HeapFree(g_110cb9f0, 0, f->m_fmt.m_data);
        f->m_fmt.m_data = 0;
    }
    BF_FileClose(h);
}

static inline int WAV_Type(s_SNDCfile *f, char *name, ulong l)
{
    if (l < 2)
        return 0;
    if (name[l - 1] == 'v' || name[l - 1] == 'V')
        f->m_type = 1;
    if (name[l - 1] == 'g' || name[l - 1] == 'G')
        f->m_type = 2;
    return 1;
}

// FUNCTION: LOGS 0x10110650
void *SNDC_SampleOpen(char *name, s_SNDC_SampleHeader *hdr)
{
    if (!g_10ff7da8)
        return 0;
    s_SNDCfile *f = (s_SNDCfile *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDCfile));
    if (!f)
        return 0;
    LOG_10130670(f, sizeof(s_SNDCfile));
    ulong l = LOG_1012efe0(name);
    if (!WAV_Type(f, name, l)) {
        HeapFree(g_110cb9f0, 0, f);
        return 0;
    }
    switch (f->m_type) {
    case 2:
        f->m_f = LOG_1010f6d0(name, &f->m_fmt, &f->m_ogg);
        break;
    case 1:
        f->m_f = LOG_1010fa30(name, &f->m_fmt);
        break;
    default:
        LG(3, "SNDC_SampleOpen: invalid filetype");
        f->m_f = 0;
        break;
    }
    if (!f->m_f) {
        HeapFree(g_110cb9f0, 0, f);
        return 0;
    }
    f->m_frame = f->m_fmt.m_chans * 2;
    if (LOG_10130d50(g_10ff7da4, (ulong)f->m_f, f, 0xffffffff)) {
        WAV_Close(f);
        HeapFree(g_110cb9f0, 0, f);
        return 0;
    }
    hdr->m_bits = 16;
    hdr->m_chans = f->m_fmt.m_chans;
    hdr->m_rate = f->m_fmt.m_rate;
    hdr->m_04 = f->m_fmt.m_total;
    hdr->m_len = f->m_fmt.m_len;
    return f->m_f;
}

// FUNCTION: LOGS 0x101107c0
int SNDC_SampleClose(void *h)
{
    s_SNDCfile f;
    if (LOG_10130dd0(g_10ff7da4, (ulong)h, &f))
        return 0;
    LOG_10130e30(g_10ff7da4, (ulong)h);
    return LOG_10130e50(g_10ff7da4, (ulong)h, 0) == 0;
}

// FUNCTION: LOGS 0x10110810
int LOG_10110810(void *h, void *buf, ulong n)
{
    s_SNDCfile *f;
    int r;
    if (LOG_10130dd0(g_10ff7da4, (ulong)h, &f))
        return 0;
    if (f->m_pos + n > f->m_fmt.m_total)
        n = f->m_fmt.m_total - f->m_pos;
    if (!n) {
        LOG_10130e30(g_10ff7da4, (ulong)h);
        return 1;
    }
    switch (f->m_type) {
    case 2:
        r = LOG_10110060(f, buf, n);
        break;
    case 1:
        r = LOG_1010fca0(f, buf, n);
        break;
    default:
        r = 0;
    }
    LOG_10130e30(g_10ff7da4, (ulong)h);
    return r;
}

// FUNCTION: LOGS 0x10110910
ulong LOG_10110910(void *h, ulong n)
{
    s_SNDCfile *f;
    if (LOG_10130dd0(g_10ff7da4, (ulong)h, &f))
        return 0;
    ulong r = f->m_fmt.m_chans * n * 2;
    LOG_10130e30(g_10ff7da4, (ulong)h);
    return r;
}

// FUNCTION: LOGS 0x10110960
ulong LOG_10110960(void *h, ulong n)
{
    s_SNDCfile *f;
    if (LOG_10130dd0(g_10ff7da4, (ulong)h, &f))
        return 0;
    ulong r = n / (f->m_fmt.m_chans * 2);
    LOG_10130e30(g_10ff7da4, (ulong)h);
    return r;
}

static inline void VOICE_Close(s_SNDvoice *v)
{
    if (v->m_flags & 0x80) {
        SNDC_SampleClose(v->m_buf.m_file);
        if (v->m_flags & 0x20)
            LOG_10114870(&v->m_buf);
        v->m_flags &= ~0xa0;
    }
}

static inline void VOICE_Kill(s_SNDvoice *v)
{
    if (v->m_flags & 0x10) {
        if (v->m_flags & 8)
            v->m_buf.m_ds->Stop();
        VOICE_Close(v);
        s_SNDplayer *p = v->m_player;
        v->m_flags &= 0x20;
        v->m_player = 0;
        SND_AppRelease(v->m_app, p);
    } else {
        v->m_flags &= 0x20;
        v->m_player = 0;
    }
}

// FUNCTION: LOGS 0x101109b0
int LOG_101109b0(ulong id, s_SNDplayer *p)
{
    LG(3, "SNDS_iPlayerReleaseCallback");
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if ((g_10ff8794[i].m_flags & 0x10) && g_10ff8794[i].m_playerId == p->m_id)
            VOICE_Kill(&g_10ff8794[i]);
    }
    LOG_10130f20(p->m_tab, 1, 0);
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    return 1;
}

// FUNCTION: LOGS 0x10110b10
int LOG_10110b10(ulong id, s_SNDCfile *f)
{
    if (f->m_buf) {
        HeapFree(g_110cb9f0, 0, f->m_buf);
        f->m_buf = 0;
    }
    if (f)
        HeapFree(g_110cb9f0, 0, f);
    return 1;
}

// FUNCTION: LOGS 0x10110b50
void LOG_10110b50(s_SNDplayer *p, s_SNDapp *app)
{
    SND_AppRelease(app, p);
}

// FUNCTION: LOGS 0x10110bb0
int LOG_10110bb0(ulong id, s_SNDwaiting *w)
{
    SND_AppRelease(w->m_app, w->m_player);
    if (w)
        HeapFree(g_110cb9f0, 0, w);
    return 1;
}

// FUNCTION: LOGS 0x10110c30
int LOG_10110c30(ulong id, s_SNDwaiting *w)
{
    if (w->m_08) {
        HeapFree(g_110cb9f0, 0, w->m_08);
        w->m_08 = 0;
    }
    if (w)
        HeapFree(g_110cb9f0, 0, w);
    return 1;
}

// FUNCTION: LOGS 0x10110c70
int LOG_10110c70(ulong id, void *p)
{
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    return 1;
}

// FUNCTION: LOGS 0x101117f0
int LOG_101117f0(s_SNDgroup **grps, ulong n, s_SNDgroup *g, ulong depth)
{
    if (!depth)
        return 0;
    for (ulong i = 0; i < g->m_n; i++) {
        ulong id = g->m_ids[i];
        if (id >= 10000 && id <= n + 10000) {
            if (!LOG_101117f0(grps, n, grps[id - 10000], depth - 1))
                return 0;
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10111860
int LOG_10111860(s_SNDdef **snds, ulong nsnd, s_SNDgroup **grps, ulong ngrp, char *err)
{
    char buf[260];
    ulong i, j;
    if (!snds || !grps)
        return 0;
    if (!nsnd || !ngrp)
        goto done;
    for (i = 0; i < nsnd; i++) {
        if (!snds[i])
            LOG_101307d0(buf, "Sound %d is unused.", i);
    }
    for (i = 0; i < ngrp; i++) {
        if (!grps[i])
            LOG_101307d0(buf, "Multisound %d is unused.", i + 10000);
    }
    for (i = 0; i <= ngrp; i++) {
        s_SNDgroup *g = grps[i];
        if (g) {
            for (j = 0; j < g->m_n; j++) {
                if (g->m_ids[j] <= nsnd) {
                    if (!snds[g->m_ids[j]]) {
                        LOG_101307d0(err, "SNDS_iTestSoundDatabase: MultiSound %d points to unexisting sound %d", i + 10000, grps[i]->m_ids[j]);
                        return 0;
                    }
                } else if (g->m_ids[j] >= 10000 && g->m_ids[j] <= ngrp + 10000) {
                    if (g->_00 == 2) {
                        LOG_101307d0(err, "SNDS_iTestSoundDatabase: BatchSound %d points to another MultiSound / BatchSound", i + 10000);
                        return 0;
                    }
                    if (!grps[g->m_ids[j] - 10000]) {
                        LOG_101307d0(err, "SNDS_iTestSoundDatabase: MultiSound %d points to unexisting multisound %d", i + 10000, grps[i]->m_ids[j]);
                        return 0;
                    }
                } else {
                    LOG_101307d0(err, "SNDS_iTestSoundDatabase: MultiSound %d points out of range (%d)", i + 10000, grps[i]->m_ids[j]);
                    return 0;
                }
            }
        }
    }
    i = 0;
    while (1) {
        s_SNDgroup *g = grps[i];
        if (g) {
            for (j = 0; j < g->m_n; j++) {
                ulong id = g->m_ids[j];
                if (id >= 10000 && id <= ngrp + 10000) {
                    if (!LOG_101117f0(grps, ngrp, grps[id - 10000], ngrp - 1)) {
                        LOG_101307d0(err, "SNDS_iTestSoundDatabase: overcrossed MultiSound %d", i + 10000);
                        return 0;
                    }
                }
            }
        }
        i++;
        if (i > ngrp)
            break;
    }
done:
    return 1;
}

// FUNCTION: LOGS 0x10111b20
void LOG_10111b20(s_SNDgroup **g, ulong n, ulong pct)
{
    if (pct > 100)
        pct = 100;
    for (ulong i = 0; i < n; i++) {
        if (g[i] && g[i]->m_n) {
            g[i]->m_20 = (int)LOG_10131010((float)g[i]->m_n * (float)pct * 0.01f);
            if (!g[i]->m_20)
                g[i]->m_20 = 1;
            g[i]->m_1c = g[i]->m_n + 1;
        }
    }
}

// FUNCTION: LOGS 0x10115600
float LOG_10115600(float *v, float x, float n)
{
    float a = x / n;
    int neg = 0;
    if (a < 0) {
        a *= -1.0f;
        neg = 1;
    }
    ulong i;
    for (i = 1; i < 5; i++)
        if (a < g_10181818[i])
            break;
    float r = ((a - g_10181818[i - 1]) / (g_10181818[i] - g_10181818[i - 1]) * (v[i] - v[i - 1]) + v[i - 1]) * n;
    if (neg)
        r = -r;
    return r;
}

// FUNCTION: LOGS 0x10115e10
ulong LOG_10115e10(ulong id)
{
    id -= 10000;
    ulong r = LOG_10130f50(g_10ff80d8[id]->m_20);
    if (r == g_10ff80d8[id]->m_1c && g_10ff80d8[id]->m_20 > 2) {
        r++;
        if (r >= g_10ff80d8[id]->m_20)
            r = 0;
    }
    g_10ff80d8[id]->m_1c = r;
    if (g_10ff80d8[id]->m_ids[r] >= 10000)
        return LOG_10115e10(g_10ff80d8[id]->m_ids[r]);
    return g_10ff80d8[id]->m_ids[r];
}

// FUNCTION: LOGS 0x10116950
void LOG_10116950(s_SNDvoice *v)
{
    SNDC_SampleClose(v->m_buf.m_file);
    if (v->m_flags & 0x20)
        LOG_10114870(&v->m_buf);
    v->m_flags &= ~0xa0;
}

// FUNCTION: LOGS 0x10118af0
int LOG_10118af0(s_SNDplayer *p)
{
    ulong n;
    ulong *ids;
    if (!LOG_10130ed0(p->m_tab, &ids, &n) && n) {
        for (ulong j = 0; j < n; j++)
            LOG_10130e30(p->m_tab, ids[j]);
        LOG_10130ef0(ids);
    }
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if ((g_10ff8794[i].m_flags & 0x10) && g_10ff8794[i].m_playerId == p->m_id)
            VOICE_Kill(&g_10ff8794[i]);
    }
    p->m_2c = 0;
    p->m_28 = 0;
    p->m_34 = 0;
    p->m_fadeEnd = 0;
    p->m_state = 1;
    return 1;
}

extern ulong g_10ff8784;

static inline void SND_FreeData(s_SNDdef *d)
{
    if (d->m_data) {
        if (d->m_data->m_data) {
            HeapFree(g_110cb9f0, 0, d->m_data->m_data);
            d->m_data->m_data = 0;
        }
        g_10ff8784 -= d->m_data->m_size;
        if (d->m_data) {
            HeapFree(g_110cb9f0, 0, d->m_data);
            d->m_data = 0;
        }
        d->m_data = 0;
    }
}

// FUNCTION: LOGS 0x1011d3f0
int SNDS_UnloadSoundDatabase(ulong db)
{
    if (!g_10ff8a6c)
        return 0;
    db |= 0x80000000;
    ulong i;
    for (i = 0; i <= g_10ff8788; i++) {
        s_SNDgroup *g = g_10ff80d8[i];
        if (g && (!db || g->m_db == db)) {
            if (g->m_ids) {
                HeapFree(g_110cb9f0, 0, g->m_ids);
                g->m_ids = 0;
            }
            HeapFree(g_110cb9f0, 0, g);
            g_10ff80d8[i] = 0;
        }
    }
    for (i = 0; i <= g_10ff89c4; i++) {
        s_SNDdef *d = g_10ff7e9c[i];
        if (d && (d->m_db == db || !db)) {
            for (ulong j = 0; j < g_10ff80e4; j++) {
                if (g_10ff8794[j].m_snd == i) {
                    if (g_10ff8794[j].m_flags & 0x10)
                        VOICE_Kill(&g_10ff8794[j]);
                    if (g_10ff8794[j].m_flags & 0x20)
                        LOG_10114870(&g_10ff8794[j].m_buf);
                    g_10ff8794[j].m_flags = 0;
                }
            }
            SND_FreeData(d);
            if (d->m_name) {
                HeapFree(g_110cb9f0, 0, d->m_name);
                d->m_name = 0;
            }
            HeapFree(g_110cb9f0, 0, d);
            g_10ff7e9c[i] = 0;
        }
    }
    return 1;
}
