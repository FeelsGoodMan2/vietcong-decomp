// logs.dll: SNDS speech lookup, streaming and capture internals.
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

extern float g_10ff8174;
extern float g_10ff8760;
extern int g_10ff80ec;
extern char g_10ff7f98[];
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff86f8 ((ulong *)((char *)&g_10ff8180 + 0x578))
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

void LOG_10116950(s_SNDvoice *v); // 0x10116950

// FUNCTION: LOGS 0x101133e0
int SNDS_iOpenSpeechFile(ulong id, s_SNDC_SampleHeader *h, char *type, char **name)
{
    char c = 0;
    void *f;
    LOG_101307d0(&g_10ff7f98[g_10ff80ec], "%d.wav", id);
    if (f = SNDC_SampleOpen(g_10ff7f98, h))
        goto ok;
    LOG_101307d0(&g_10ff7f98[g_10ff80ec], "%c\\%c%d.wav", 'W', 'W', id);
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'W';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'S';
    g_10ff7f98[g_10ff80ec + 2] = 'S';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'S';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'R';
    g_10ff7f98[g_10ff80ec + 2] = 'R';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'R';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'I';
    g_10ff7f98[g_10ff80ec + 2] = 'I';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'I';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'M';
    g_10ff7f98[g_10ff80ec + 2] = 'M';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'M';
        goto ok;
    }
    LOG_101307d0(&g_10ff7f98[g_10ff80ec], "%d.ogg", id);
    if (f = SNDC_SampleOpen(g_10ff7f98, h))
        goto ok;
    LOG_101307d0(&g_10ff7f98[g_10ff80ec], "%c\\%c%d.ogg", 'W', 'W', id);
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'W';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'S';
    g_10ff7f98[g_10ff80ec + 2] = 'S';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'S';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'R';
    g_10ff7f98[g_10ff80ec + 2] = 'R';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'R';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'I';
    g_10ff7f98[g_10ff80ec + 2] = 'I';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'I';
        goto ok;
    }
    g_10ff7f98[g_10ff80ec] = 'M';
    g_10ff7f98[g_10ff80ec + 2] = 'M';
    if (f = SNDC_SampleOpen(g_10ff7f98, h)) {
        c = 'M';
        goto ok;
    }
    return 0;
ok:
    *type = c;
    *name = g_10ff7f98;
    SNDC_SampleClose(f);
    return 1;
}

// FUNCTION: LOGS 0x10113630
int LOG_10113630(ulong speech, ulong *snd)
{
    s_SNDC_SampleHeader h;
    char *name;
    char type;
    int free = -1;
    ulong pre;
    for (ulong i = 1; i < g_10ff89c4; i++) {
        if (g_10ff7e9c[i]) {
            if (g_10ff7e9c[i]->m_speech == speech) {
                *snd = i;
                return 1;
            }
        } else
            free = i;
    }
    if (!SNDS_iOpenSpeechFile(speech, &h, &type, &name))
        return 0;
    switch (type) {
    case 'W':
        pre = g_10ff86f8[0];
        break;
    case 'S':
        pre = g_10ff86f8[3];
        break;
    case 'R':
        pre = g_10ff86f8[2];
        break;
    case 'I':
        pre = g_10ff86f8[5];
        break;
    case 'M':
        pre = g_10ff86f8[4];
        break;
    default:
        pre = g_10ff86f8[1];
    }
    if (pre > g_10ff89c4 || !g_10ff7e9c[pre]) {
        LG(1, "!SNDS_iAddSpeechSound: preset SoundID missing");
        return 0;
    }
    if (type == 'I' && h.m_rate > 44100) {
        COM_message("Some of soundcards are not able to play 2D sounds with frequency above 44100Hz.\nSound will be ignored now.\n\n\nFile: %s  Frequency: %d", name, h.m_rate);
        return 0;
    }
    s_SNDdef *d = (s_SNDdef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDdef));
    LOG_10130670(d, sizeof(s_SNDdef));
    d->m_db = 2;
    d->m_10 = h.m_rate;
    d->m_min = g_10ff7e9c[pre]->m_min;
    d->m_max = g_10ff7e9c[pre]->m_max;
    d->m_08 = g_10ff7e9c[pre]->m_08;
    d->m_34 = g_10ff7e9c[pre]->m_34;
    d->m_14 = g_10ff7e9c[pre]->m_14;
    d->m_len = h.m_len;
    d->m_flags = g_10ff7e9c[pre]->m_flags;
    d->m_speech = speech;
    d->m_40 = type;
    d->m_name = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(name) + 1);
    LOG_101306a0(d->m_name, name);
    if (free == -1) {
        g_10ff89c4++;
        s_SNDdef **t = (s_SNDdef **)HeapAlloc(g_110cb9f0, 0, g_10ff89c4 * 4 + 4);
        LOG_1012ef80(t, g_10ff7e9c, g_10ff89c4 * 4);
        free = g_10ff89c4;
        if (g_10ff7e9c)
            HeapFree(g_110cb9f0, 0, g_10ff7e9c);
        g_10ff7e9c = t;
    }
    g_10ff7e9c[free] = d;
    *snd = free;
    return 1;
}

// FUNCTION: LOGS 0x10115da0
int LOG_10115da0(ulong id, ulong find)
{
    if (id == find)
        return 1;
    if (id >= 10000) {
        id -= 10000;
        for (ulong i = 0; i < g_10ff80d8[id]->m_n; i++) {
            if (LOG_10115da0(g_10ff80d8[id]->m_ids[i], find))
                return 1;
        }
    }
    return 0;
}

// STUB: LOGS 0x10115e80 logic complete; tail merging of the two fill paths differs
int LOG_10115e80(s_SNDvoice *v, int which)
{
    ulong ofs;
    char *p;
    int r;
    if (!(v->m_flags & 0x80)) {
        LG(1, "!SNDS_iFillStreamingBuffer: not a streaming buffer");
        return 0;
    }
    if (which == 1)
        ofs = 0;
    else
        ofs = v->m_f0;
    if (v->m_38 & 0x800) {
        LOG_100e8a60("SNDS_iFillStreamingBuffer() : GameBuffer");
        r = LOG_10114e60(&v->m_buf, v->m_player->m_cb, v->m_app, ofs, v->m_f0);
    } else {
        if (v->m_f8 >= v->m_hdr[1]) {
            LOG_100e8a60("SNDS_iFillStreamingBuffer() : After EOF");
            p = (char *)HeapAlloc(g_110cb9f0, 0, v->m_f0);
            if (!p)
                return 0;
            LOG_10130670(p, v->m_f0);
        } else {
            ulong n = v->m_hdr[1] - v->m_f8;
            if (n < v->m_ec) {
                p = (char *)HeapAlloc(g_110cb9f0, 0, v->m_f0);
                if (!p)
                    return 0;
                LOG_10130670(p + LOG_10110910(v->m_buf.m_file, n), LOG_10110910(v->m_buf.m_file, v->m_ec - n));
                v->m_f8 += n;
                if (!LOG_10110810(v->m_buf.m_file, p, n)) {
                    LOG_101108b0(v->m_buf.m_file, v->m_f8);
                    LOG_10130670(p, LOG_10110910(v->m_buf.m_file, n));
                    LG(2, "SNDS_iFillStreamingBuffer: can't read sample data");
                }
            } else {
                v->m_f8 += v->m_ec;
                r = LOG_10114d60(&v->m_buf, v->m_buf.m_file, ofs, v->m_f0, v->m_ec);
                return r;
            }
        }
        r = LOG_10114c70(&v->m_buf, p, ofs, v->m_f0);
        HeapFree(g_110cb9f0, 0, p);
    }
    return r;
}

static inline int BUF_Pos(s_SNDbuf *b, ulong *pos)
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

static inline int BUF_Lock(s_SNDbuf *b, ulong ofs, ulong size, void **p1, ulong *n1, void **p2, ulong *n2)
{
    HRESULT r;
    if (b->m_flags & 0x10)
        r = b->m_cap->Lock(ofs, size, p1, n1, p2, n2, 0);
    else
        r = b->m_ds->Lock(ofs, size, p1, n1, p2, n2, 0);
    if (r < 0) {
        COM_message("Error locking sound buffer");
        LG(1, "!SNDS_iHAL_LockBuffer: can''t lock sound buffer");
        return 0;
    }
    return 1;
}

static inline int BUF_Unlock(s_SNDbuf *b, void *p1, ulong n1, void *p2, ulong n2)
{
    HRESULT r;
    if (b->m_flags & 0x10)
        r = b->m_cap->Unlock(p1, n1, p2, n2);
    else
        r = b->m_ds->Unlock(p1, n1, p2, n2);
    if (r < 0) {
        LG(1, "!SNDS_iHAL_UnlockBuffer: can''t unlock sound buffer");
        return 0;
    }
    return 1;
}

typedef void (*t_SNDcapture)(void *, ulong, ulong);

// FUNCTION: LOGS 0x10116430
int LOG_10116430(s_SNDvoice *v)
{
    t_SNDcapture cb = (t_SNDcapture)v->m_00;
    int go = 0;
    ulong pos, ofs;
    void *p1, *p2;
    ulong n1, n2;
    if (!BUF_Pos(&v->m_buf, &pos))
        return 0;
    if (v->m_e8 < v->m_f0) {
        if (pos >= v->m_f0) {
            ofs = 0;
            go = 1;
        }
    } else if (pos < v->m_f0) {
        go = 1;
        ofs = v->m_f0;
    }
    v->m_e8 = pos;
    if (go) {
        if (!BUF_Lock(&v->m_buf, ofs, v->m_f0, &p1, &n1, &p2, &n2))
            return 0;
        cb(p1, n1, v->m_playerId);
        if (p2)
            cb(p2, n2, v->m_playerId);
        if (!BUF_Unlock(&v->m_buf, p1, n1, p2, n2))
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10116f60
int LOG_10116f60(s_SNDvoice *v)
{
    if ((g_10ff7e9c[v->m_snd]->m_flags & 0x400) && !(g_10ff7e9c[v->m_snd]->m_54 & 1)) {
        int r = LOG_101165f0(v, 1);
        if (r == 13) {
            v->m_38 &= ~0x400;
            g_10ff7e9c[v->m_snd]->m_54 |= 1;
        } else {
            if (r)
                return 0;
            if (!LOG_10115e80(v, 1)) {
                SNDC_SampleClose(v->m_buf.m_file);
                if (v->m_flags & 0x20)
                    LOG_10114870(&v->m_buf);
                v->m_flags &= ~0xa0;
                return 0;
            }
            goto init;
        }
    }
    if (!LOG_10114f40(v->m_snd, v->m_38 & 0x80000000, v->m_38 & 1))
        return 0;
    if (v->m_flags & 0x20) {
        if (v->m_buf.m_snd == v->m_snd) {
            if (!(v->m_buf.m_flags & 0x10))
                v->m_buf.m_ds->SetCurrentPosition(0);
            return 1;
        }
        LOG_10114870(&v->m_buf);
        v->m_flags &= ~0x20;
    }
    if (!LOG_10114500(&v->m_buf, g_10ff7e9c[v->m_snd]->m_data->m_fmt, g_10ff7e9c[v->m_snd]->m_data->m_size, 0, v->m_38 & 0x80000000, 0, v->m_snd))
        return 0;
    if (!LOG_10114c70(&v->m_buf, g_10ff7e9c[v->m_snd]->m_data->m_data, 0, g_10ff7e9c[v->m_snd]->m_data->m_size)) {
        LOG_10114870(&v->m_buf);
        return 0;
    }
init:
    v->m_buf.m_snd = v->m_snd;
    v->m_buf.m_28 = -1;
    v->m_buf.m_24 = -1;
    v->m_buf.m_2c = -1;
    v->m_buf.m_30 = 0;
    v->m_buf.m_34 = 0;
    v->m_buf.m_38 = 0;
    v->m_buf.m_3c = 0;
    LOG_10130670(v->m_5c, 0x2c);
    v->m_70 = 1.0f;
    v->m_78 = 0.5f;
    v->m_flags |= 0x20;
    return 1;
}

// FUNCTION: LOGS 0x10117450
int LOG_10117450(s_SNDvoice *v, int soft)
{
    if (v->m_flags & 0x10) {
        if (soft && (v->m_flags & 0x88) == 8) {
            v->m_flags |= 0x400;
            return 1;
        }
        if (v->m_flags & 8)
            v->m_buf.m_ds->Stop();
        VOICE_Close(v);
        s_SNDplayer *p = v->m_player;
        v->m_flags &= 0x20;
        v->m_player = 0;
        SND_AppRelease(v->m_app, p);
        return 1;
    }
    v->m_flags &= 0x20;
    v->m_player = 0;
    return 1;
}

// FUNCTION: LOGS 0x10117560
int LOG_10117560(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, float dist, ulong delay, ulong d)
{
    s_SNDwaiting *w = (s_SNDwaiting *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDwaiting));
    if (!w)
        return 0;
    LOG_10130670(w, sizeof(s_SNDwaiting));
    w->m_app = app;
    w->m_snd = snd;
    ulong t = LOG_10130d40() + delay;
    w->m_time = t;
    w->m_fl = fl;
    w->m_a = a;
    w->m_dist = dist;
    w->m_player = p;
    w->m_d = d;
    if (LOG_10130d50(p->m_tab, w->m_time, w, 0xfffffffe)) {
        HeapFree(g_110cb9f0, 0, w);
        return 0;
    }
    app->m_ref++;
    return 1;
}
