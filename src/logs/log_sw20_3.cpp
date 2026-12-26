// logs.dll: SNDS_Mixer_* wrappers around the Windows mixer.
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

void LOG_1011bfa0(ulong grp, s_SNDS_SoundParams *p); // 0x1011bfa0

// FUNCTION: LOGS 0x1011bfa0
void LOG_1011bfa0(ulong grp, s_SNDS_SoundParams *p)
{
    for (ulong i = 0; i < g_10ff80d8[grp]->m_n; i++) {
        ulong id = g_10ff80d8[grp]->m_ids[i];
        if (id >= 10000) {
            LOG_1011bfa0(id - 10000, p);
        } else {
            if (g_10ff7e9c[id]->m_max < p->m_maxLo)
                p->m_maxLo = g_10ff7e9c[id]->m_max;
            if (g_10ff7e9c[id]->m_max > p->m_maxHi)
                p->m_maxHi = g_10ff7e9c[id]->m_max;
            if (g_10ff7e9c[id]->m_min < p->m_minLo)
                p->m_minLo = g_10ff7e9c[id]->m_min;
            if (g_10ff7e9c[id]->m_min > p->m_minHi)
                p->m_minHi = g_10ff7e9c[id]->m_min;
        }
    }
}

extern s_SNDctl g_10ff7ec0[9];
extern s_SNDctl g_10ff7dc0[9];
extern s_SNDctl g_10ff7ea8;
extern s_SNDctl g_10ff8720;
extern s_SNDctl g_10ff87a0;
extern s_SNDctl g_10ff8890;
extern HMIXER g_10ff875c;
extern ulong g_10ff8790;
extern int g_10ff7db0;

static inline int MIX_Get(s_SNDctl *c, ulong *out)
{
    MIXERCONTROLDETAILS d;
    ulong v;
    LOG_10130670(&d, sizeof(d));
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = &v;
    if (c->m_flags & 1)
        d.cChannels = 1;
    else
        d.cChannels = c->m_chans;
    d.cMultipleItems = c->m_items;
    d.dwControlID = c->m_id;
    if (mixerGetControlDetailsA((HMIXEROBJ)g_10ff875c, &d, 0) == 0) {
        *out = LOG_10131040(v * 0.0015259022f);
        return 1;
    }
    return 0;
}

static inline int MIX_Set(s_SNDctl *c, ulong val)
{
    MIXERCONTROLDETAILS d;
    ulong v;
    LOG_10130670(&d, sizeof(d));
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = &v;
    d.cChannels = 1;
    d.cMultipleItems = c->m_items;
    d.dwControlID = c->m_id;
    v = LOG_10131040(val * 655.35f);
    return mixerSetControlDetails((HMIXEROBJ)g_10ff875c, &d, 0) == 0;
}

// FUNCTION: LOGS 0x1011d660
int SNDS_Mixer_GetLineLevel(ulong line, ulong type, ulong *out)
{
    if (!g_10ff8a6c)
        goto fail;
    if (g_10ff818c)
        return 1;
    if (line >= 9 || !g_10ff7ec0[line].m_used) {
    fail:
        return 0;
    }
    LOG_100e8a60("SNDS_Mixer_GetLineLevel( %d, %d )", line, type);
    int r;
    if (type == 0)
        r = MIX_Get(&g_10ff7ec0[line], out);
    else
        r = MIX_Get(&g_10ff7dc0[line], out);
    LOG_100e8a60("SNDS_Mixer_GetLineLevel() - done (%d)", r);
    return r;
}

// FUNCTION: LOGS 0x1011d810
int SNDS_Mixer_SetLineLevel(ulong line, ulong type, ulong val)
{
    if (!g_10ff8a6c)
        goto fail;
    if (g_10ff818c)
        return 1;
    if (line >= 9 || !g_10ff7ec0[line].m_used) {
    fail:
        return 0;
    }
    LOG_100e8a60("SNDS_Mixer_SetLineLevel( %d, %d )", line, type);
    int r;
    if (type == 0)
        r = MIX_Set(&g_10ff7ec0[line], val);
    else
        r = MIX_Set(&g_10ff7dc0[line], val);
    LOG_100e8a60("SNDS_Mixer_SetLineLevel() - done (%d)", r);
    return r;
}

static inline int MIX_GetSwitch(s_SNDctl *c, ulong *out)
{
    MIXERCONTROLDETAILS d;
    ulong v;
    LOG_10130670(&d, sizeof(d));
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = &v;
    d.cChannels = 1;
    d.cMultipleItems = c->m_items;
    d.dwControlID = c->m_id;
    if (mixerGetControlDetailsA((HMIXEROBJ)g_10ff875c, &d, 0))
        return 0;
    *out = v;
    return 1;
}

static inline int MIX_SetSwitch(s_SNDctl *c, ulong val)
{
    MIXERCONTROLDETAILS d;
    ulong v;
    LOG_10130670(&d, sizeof(d));
    v = val;
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = &v;
    if (c->m_flags & 1)
        d.cChannels = 1;
    else
        d.cChannels = c->m_chans;
    d.cMultipleItems = c->m_items;
    d.dwControlID = c->m_id;
    return mixerSetControlDetails((HMIXEROBJ)g_10ff875c, &d, 0) == 0;
}

// FUNCTION: LOGS 0x1011d990
int SNDS_Mixer_GetExtControl(ulong which, ulong *out)
{
    int r = 0;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    LOG_100e8a60("SNDS_Mixer_GetExtControl( %d )", which);
    switch (which) {
    case 3:
        r = MIX_Get(&g_10ff8720, out);
        break;
    case 2:
        r = MIX_Get(&g_10ff87a0, out);
        break;
    case 1:
        r = MIX_GetSwitch(&g_10ff8890, out);
        break;
    }
    LOG_100e8a60("SNDS_Mixer_GetExtControl() - done (%d)", r);
    return r;
}

// FUNCTION: LOGS 0x1011db90
int SNDS_Mixer_SetExtControl(ulong which, ulong val)
{
    int r = 0;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    LOG_100e8a60("SNDS_Mixer_SetExtControl( %d )", which);
    switch (which) {
    case 3:
        r = MIX_Set(&g_10ff8720, val);
        break;
    case 2:
        r = MIX_Set(&g_10ff87a0, val);
        break;
    case 1:
        r = MIX_SetSwitch(&g_10ff8890, val);
        break;
    }
    LOG_100e8a60("SNDS_Mixer_SetExtControl() - done (%d)", r);
    return r;
}

// FUNCTION: LOGS 0x1011dd60
int SNDS_Mixer_GetInputLine(ulong *out)
{
    MIXERCONTROLDETAILS d;
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!g_10ff8790)
        return 0;
    ulong size = g_10ff8790 * 4;
    ulong *v = (ulong *)HeapAlloc(g_110cb9f0, 0, size);
    LOG_10130670(v, size);
    LOG_100e8a60("SNDS_Mixer_GetInputLine()");
    LOG_10130670(&d, sizeof(d));
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = v;
    if (g_10ff7ea8.m_flags & 1)
        d.cChannels = 1;
    else
        d.cChannels = g_10ff7ea8.m_chans;
    d.cMultipleItems = g_10ff7ea8.m_items;
    d.dwControlID = g_10ff7ea8.m_id;
    mixerGetControlDetailsA((HMIXEROBJ)g_10ff875c, &d, 0);
    LOG_100e8a60("SNDS_Mixer_GetInputLine() - browsing input lines");
    for (ulong i = 0; i < 9; i++) {
        if (g_10ff7db0) {
            if (v[g_10ff8790 - g_10ff7ec0[i].m_idx - 1]) {
                *out = i;
                if (v)
                    HeapFree(g_110cb9f0, 0, v);
                LOG_100e8a60("SNDS_Mixer_GetInputLine() - done (1)");
                return 1;
            }
        } else {
            if (v[g_10ff7ec0[i].m_idx]) {
                *out = i;
                if (v)
                    HeapFree(g_110cb9f0, 0, v);
                LOG_100e8a60("SNDS_Mixer_GetInputLine() - done (1)");
                return 1;
            }
        }
    }
    if (v)
        HeapFree(g_110cb9f0, 0, v);
    LOG_100e8a60("SNDS_Mixer_GetInputLine() - done (0)");
    return 0;
}

// FUNCTION: LOGS 0x1011df00
int SNDS_Mixer_SetInputLine(ulong line)
{
    MIXERCONTROLDETAILS d;
    if (!g_10ff8a6c)
        goto fail;
    if (g_10ff818c)
        return 1;
    if (line >= 9 || !g_10ff7ec0[line].m_used || !g_10ff8790) {
    fail:
        return 0;
    }
    LOG_100e8a60("SNDS_Mixer_SetInputLine( %d )", line);
    ulong size = g_10ff8790 * 4;
    ulong *v = (ulong *)HeapAlloc(g_110cb9f0, 0, size);
    LOG_10130670(v, size);
    if (g_10ff7db0)
        v[g_10ff8790 - g_10ff7ec0[line].m_idx - 1] = 1;
    else
        v[g_10ff7ec0[line].m_idx] = 1;
    LOG_10130670(&d, sizeof(d));
    d.cbStruct = sizeof(d);
    d.cbDetails = 4;
    d.paDetails = v;
    if (g_10ff7ea8.m_flags & 1)
        d.cChannels = 1;
    else
        d.cChannels = g_10ff7ea8.m_chans;
    d.cMultipleItems = g_10ff7ea8.m_items;
    d.dwControlID = g_10ff7ea8.m_id;
    int r = mixerSetControlDetails((HMIXEROBJ)g_10ff875c, &d, 0) == 0;
    if (v)
        HeapFree(g_110cb9f0, 0, v);
    LOG_100e8a60("SNDS_Mixer_SetInputLine() - done (%d)", r);
    return r;
}
