// logs.dll: SNDS start a sound on a player: limits, stops conflicting voices, fills the new voice.
#include <windows.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220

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
    ulong m_shoots;             // +0x4c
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
    ulong m_18;                 // +0x18
    ulong m_1c;                 // +0x1c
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
    ulong m_maxShoots;          // +0x4c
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
    ulong m_18;                 // +0x18
    ulong m_1c;                 // +0x1c
    ulong m_20;                 // +0x20
    ulong m_n;                  // +0x24
    ulong *m_ids;               // +0x28
};

struct s_SNDS_WorldParams {
    float m_00;
    ulong m_04;
    int m_08[3];
    ulong m_14;
    float m_18;
};

extern HANDLE g_110cb9f0;
extern ulong g_10ff89c4;        // max sound id
extern s_SNDdef **g_10ff7e9c;   // sounds
extern s_SNDgroup **g_10ff80d8; // groups
extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff86c0 (*(s_SNDS_WorldParams *)((char *)&g_10ff8180 + 0x540))
#define g_10ff86c8 (*(ulong *)((char *)&g_10ff8180 + 0x548))
extern float g_10ff8760;

int SNDC_SampleClose(void *h); // 0x101107c0
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10115da0(ulong id, ulong find); // 0x10115da0
int LOG_10117150(s_SNDplayer *p, ulong snd, ulong fl, float dist, ulong t, s_SNDvoice **v); // 0x10117150
ulong LOG_10130d40(); // 0x10130d40
ulong LOG_10130f50(ulong n); // 0x10130f50

static __forceinline void SND_AppRelease(s_SNDapp *a, s_SNDplayer *p, s_SNDcbInfo *info)
{
    if (a->m_ref == 0) {
        LG(1, "Error: Reference count of AppData is already 0");
    } else {
        a->m_ref--;
        if (a->m_ref == 0) {
            p->m_cb(0x80000000, a->m_a, a->m_b, info);
            if (a)
                HeapFree(g_110cb9f0, 0, a);
        }
    }
}

static __forceinline void SND_VoiceStop(s_SNDvoice *v, ulong snd, s_SNDcbInfo *info)
{
    if (v->m_flags & 0x10) {
        if (v->m_snd == snd && (v->m_flags & 0x88) == 8) {
            v->m_flags |= 0x400;
            return;
        }
        if (v->m_flags & 8)
            v->m_buf.m_ds->Stop();
        if (v->m_flags & 0x80) {
            SNDC_SampleClose(v->m_buf.m_file);
            if (v->m_flags & 0x20)
                LOG_10114870(&v->m_buf);
            v->m_flags &= ~0xa0;
        }
        s_SNDplayer *pl = v->m_player;
        v->m_flags &= 0x20;
        v->m_player = 0;
        SND_AppRelease(v->m_app, pl, info);
    } else {
        v->m_flags &= 0x20;
        v->m_player = 0;
    }
}

// STUB: LOGS 0x10117600 voice loop register allocation and stack slot reuse
int LOG_10117600(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, float dist, ulong d)
{
    s_SNDcbInfo info;
    int found = 0;
    if (p->m_state == 1 || p->m_state == 4)
        return 1;
    if (snd > g_10ff89c4 || !g_10ff7e9c[snd])
        return 0;
    ulong t = LOG_10130d40();
    if (app->m_grp >= 10000 && g_10ff80d8[app->m_grp - 10000]->m_14 > t)
        return 1;
    s_SNDdef *def = g_10ff7e9c[snd];
    if (def->m_time > t - def->m_18)
        return 1;
    ulong excl = def->m_1c;
    if (p->m_flags & 1) {
        if (t < p->m_28) {
            if (def->m_flags & 0x28)
                return 1;
            if ((def->m_flags & 0x80) && p->m_34)
                return 1;
        }
        if (t < p->m_30 && (def->m_flags & 0x100))
            return 1;
        if (t > p->m_28 && (def->m_flags & 0xc0))
            return 1;
    }

    for (ulong i = 0; i < g_10ff80e4; i++) {
        s_SNDvoice *v = &g_10ff8794[i];
        if ((v->m_flags & 0x10) && v->m_playerId == p->m_id && v->m_00 == a) {
            if (excl) {
                if (excl == v->m_snd) {
                    SND_VoiceStop(&g_10ff8794[i], snd, &info);
                    continue;
                }
                if (excl >= 10000) {
                    ulong k;
                    for (k = 0; k < g_10ff80d8[excl - 10000]->m_n; k++) {
                        if (LOG_10115da0(g_10ff80d8[excl - 10000]->m_ids[k], g_10ff8794[i].m_snd))
                            break;
                    }
                    if (k < g_10ff80d8[excl - 10000]->m_n) {
                        SND_VoiceStop(&g_10ff8794[i], snd, &info);
                        continue;
                    }
                }
            }
            if (g_10ff8794[i].m_snd == snd && (g_10ff7e9c[snd]->m_flags & 0x401))
                found = 1;
        }
    }
    if (found)
        return 1;

    s_SNDvoice *v;
    ulong low = fl & 0xffff;
    if (!LOG_10117150(p, snd, low, dist, t, &v))
        return 1;
    app->m_ref++;
    if (v->m_flags & 0x400)
        SND_AppRelease(v->m_app, v->m_player, &info);
    v->m_app = app;
    v->m_flags &= 0x420;
    v->m_flags |= 0x50;
    v->m_3c = t;
    v->m_2c = t;
    v->m_playerId = p->m_id;
    v->m_player = p;
    v->m_00 = a;
    v->m_snd = snd;
    v->m_dist = dist;
    v->m_34 = low;
    v->m_44 = g_10ff8760 / (g_10ff7e9c[snd]->m_max - g_10ff7e9c[snd]->m_min);
    v->m_38 = (g_10ff7e9c[snd]->m_flags & 0xffff) | (fl & 0xffff0000);
    if (g_10ff7e9c[snd]->m_54 & 1)
        v->m_38 &= ~0x400;
    if (g_10ff7e9c[snd]->m_speech) {
        if (g_10ff7e9c[snd]->m_40 && g_10ff7e9c[snd]->m_40 != 'S')
            v->m_48 = 1;
        else
            v->m_48 = 2;
    } else
        v->m_48 = 1;
    if (g_10ff7e9c[snd]->m_flags & 0x1000) {
        if (d > g_10ff7e9c[snd]->m_maxShoots) {
            LG(2, "!SNDS_iBufferPlaySound: max count of shoots exceeded");
            d = g_10ff7e9c[snd]->m_maxShoots;
        }
        v->m_shoots = d;
    }
    if (v->m_38 & 0x800000)
        v->m_music = d;
    if (g_10ff7e9c[snd]->m_14)
        v->m_18 = LOG_10130f50(g_10ff7e9c[snd]->m_14) + g_10ff7e9c[snd]->m_10;
    else
        v->m_18 = g_10ff7e9c[snd]->m_10;
    if (g_10ff7e9c[snd]->m_34)
        v->m_14 = (ulong)g_10ff7e9c[snd]->m_08 * (100 - LOG_10130f50(g_10ff7e9c[snd]->m_34)) / 100;
    else
        v->m_14 = g_10ff7e9c[snd]->m_08;
    v->m_20 = v->m_14;
    v->m_24 = v->m_14;
    if (p->m_flags & 1) {
        if (p->m_28 > t && (g_10ff7e9c[snd]->m_flags & 0x10))
            v->m_14 = (ulong)v->m_14 * g_10ff86c8 / 100;
        if ((g_10ff7e9c[snd]->m_flags & 4) && g_10ff86c0.m_00 * g_10ff7e9c[snd]->m_max > dist) {
            p->m_28 = LOG_10130f50(g_10ff86c0.m_04) + g_10ff86c0.m_04 + t;
            if ((p->m_flags & 2) && p->m_wake->m_t0 < p->m_28)
                p->m_wake->m_t0 = p->m_28;
        }
        if (g_10ff7e9c[snd]->m_flags & 0x204) {
            p->m_30 = LOG_10130f50(g_10ff86c0.m_14) + g_10ff86c0.m_14 + t;
            if ((p->m_flags & 2) && p->m_wake->m_t1 < p->m_30)
                p->m_wake->m_t1 = p->m_30;
        }
        if (g_10ff7e9c[snd]->m_flags & 0x80)
            p->m_34 = 1;
    }
    if (v->m_app->m_grp >= 10000) {
        s_SNDgroup *g = g_10ff80d8[app->m_grp - 10000];
        g->m_14 = LOG_10130f50(g->m_18) + g->m_18 + t;
    }
    return 1;
}
