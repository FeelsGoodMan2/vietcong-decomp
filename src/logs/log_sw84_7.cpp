// logs.dll: SNDS_* update of one player: queued sounds, voices, wake up times.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220

struct s_WTab;
int LOG_10130df0(s_WTab *t, int b, int c); // 0x10130df0
unsigned long LOG_10130e30(s_WTab *t, unsigned long id); // 0x10130e30
unsigned long LOG_10130f50(unsigned long n); // 0x10130f50
ulong LOG_10130d40(); // 0x10130d40

struct s_SNDcbInfo {
    int m_00[11];
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
    ulong m_ref;                // +0x08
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
    ulong m_24;                 // +0x24
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;                 // +0x34
    s_WTab *m_tab;              // +0x38
    t_SNDcb m_cb;               // +0x3c
    s_SNDwake *m_wake;          // +0x40
};

struct s_SNDbuf {
    ulong m_flags;              // +0x00
    IDirectSoundBuffer *m_04;   // +0x04
    IDirectSoundBuffer *m_ds;   // +0x08
    int _0c[15];
    void *m_file;               // +0x48
};

struct s_SNDvoice {             // 0x114
    int m_00;                   // +0x00
    ulong m_snd;                // +0x04
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    ulong m_playerId;           // +0x10
    ulong m_14;                 // +0x14
    ulong m_18;                 // +0x18
    int _1c;
    ulong m_20;                 // +0x20
    ulong m_24;                 // +0x24
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;                 // +0x34
    ulong m_38;                 // +0x38
    int _3c[7];
    s_SNDapp *m_app;            // +0x58
    int _5c[11];
    s_SNDbuf m_buf;             // +0x88
    int _d4[16];
};

struct s_SNDdef {
    char *m_name;               // +0x00
    ulong m_db;                 // +0x04
    int _08;
    ulong m_flags;              // +0x0c
};

struct s_SNDqueued {
    ulong m_snd;                // +0x00
    ulong m_time;               // +0x04
    ulong m_fl;                 // +0x08
    int m_a;                    // +0x0c
    float m_dist;               // +0x10
    ulong m_d;                  // +0x14
    int _18;
    s_SNDapp *m_app;            // +0x1c
};

extern HANDLE g_110cb9f0;
extern s_SNDdef **g_10ff7e9c;   // sounds
extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff8198 (*(ulong *)((char *)&g_10ff8180 + 0x18))
#define g_10ff86c8 (*(ulong *)((char *)&g_10ff8180 + 0x548))
#define g_10ff86cc (*(ulong *)((char *)&g_10ff8180 + 0x54c))
#define g_10ff86d0 (*(ulong *)((char *)&g_10ff8180 + 0x550))

int SNDC_SampleClose(void *h); // 0x101107c0
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10116070(s_SNDvoice *v, ulong now); // 0x10116070
void LOG_10116990(s_SNDvoice **v, ulong n, ulong now); // 0x10116990
int LOG_10117600(s_SNDplayer *p, ulong snd, s_SNDapp *app, int a, ulong fl, float dist, ulong d); // 0x10117600
int LOG_10117c80(s_SNDvoice *v, ulong now); // 0x10117c80

static __forceinline void SND_AppRelease(s_SNDapp *a, s_SNDplayer *p)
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

static __forceinline void VOICE_Close(s_SNDvoice *v)
{
    if (v->m_flags & 0x80) {
        SNDC_SampleClose(v->m_buf.m_file);
        if (v->m_flags & 0x20)
            LOG_10114870(&v->m_buf);
        v->m_flags &= ~0xa0;
    }
}

static __forceinline void VOICE_Kill(s_SNDvoice *v)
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

// STUB: LOGS 0x10118c80 complete logic (emutest OK); register and stack slot allocation
int LOG_10118c80(s_SNDplayer *p)
{
    int more = 1;
    ulong count = 0;
    ulong now = LOG_10130d40();
    ulong i;
    if (p->m_fadeEnd > now) {
        p->m_vol = ((now - p->m_fadeStart) * p->m_volTo + (p->m_fadeEnd - now) * p->m_vol) / (p->m_fadeEnd - p->m_fadeStart);
        p->m_fadeStart = now;
    } else {
        p->m_vol = p->m_volTo;
    }
    do {
        ulong id;
        s_SNDqueued *e;
        if (LOG_10130df0(p->m_tab, (int)&id, (int)&e))
            break;
        if (e->m_time <= now) {
            LOG_10117600(p, e->m_snd, e->m_app, e->m_a, e->m_fl, e->m_dist, e->m_d);
            LOG_10130e30(p->m_tab, id);
        } else {
            more = 0;
        }
        LOG_10130e30(p->m_tab, id);
    } while (more);

    s_SNDvoice *list[64];
    for (i = 0; i < g_10ff80e4; i++) {
        s_SNDvoice *v = &g_10ff8794[i];
        if ((v->m_flags & 0x40) && v->m_playerId == p->m_id) {
            if ((v->m_38 & 0xc00) == 0x400)
                list[count++] = v;
            else
                LOG_10117c80(v, now);
        }
    }
    if (count) {
        if (count > 1)
            LOG_10116990(list, count, now);
        else
            LOG_10117c80(list[0], now);
    }
    for (i = 0; i < g_10ff80e4; i++) {
        s_SNDvoice *v = &g_10ff8794[i];
        if ((v->m_flags & 0x10) && v->m_playerId == p->m_id && (v->m_flags & 0x80) && !LOG_10116070(v, now)) {
            VOICE_Kill(v);
            break;
        }
    }
    if (now - p->m_24 >= g_10ff8198) {
        if (p->m_flags & 1) {
            if (p->m_28 < p->m_wake->m_t0)
                p->m_28 = p->m_wake->m_t0;
            if (p->m_30 < p->m_wake->m_t1)
                p->m_30 = p->m_wake->m_t1;
        }
        for (i = 0; i < g_10ff80e4; i++) {
            s_SNDvoice *v = &g_10ff8794[i];
            if ((v->m_flags & 0x10) && v->m_playerId == p->m_id && (p->m_flags & 1)) {
                if (p->m_28 > p->m_2c && p->m_28 > now) {
                    if (g_10ff7e9c[v->m_snd]->m_flags & 0x10) {
                        v->m_28 = v->m_14;
                        v->m_24 = v->m_20 * g_10ff86c8 / 100;
                        v->m_2c = LOG_10130f50(g_10ff86cc) + g_10ff86cc + now + 1;
                        v->m_30 = now;
                    }
                    if ((g_10ff7e9c[v->m_snd]->m_flags & 9) == 9) {
                        v->m_28 = v->m_14;
                        v->m_24 = v->m_20 * 4 / 100;
                        v->m_2c = LOG_10130f50(g_10ff86cc) + g_10ff86cc + now + 1;
                        v->m_30 = now;
                    }
                    if (g_10ff7e9c[v->m_snd]->m_flags & 0x20) {
                        v->m_28 = v->m_14;
                        v->m_24 = 0;
                        v->m_2c = LOG_10130f50(g_10ff86cc) + g_10ff86cc + now + 1;
                        v->m_30 = now;
                    }
                }
                if (p->m_28 > p->m_20 && p->m_28 < now) {
                    p->m_34 = 0;
                    if (g_10ff7e9c[v->m_snd]->m_flags & 0x10) {
                        v->m_28 = v->m_14;
                        v->m_24 = v->m_20;
                        v->m_2c = LOG_10130f50(g_10ff86d0) + g_10ff86d0 + now + 1;
                        v->m_30 = now;
                    }
                    if ((g_10ff7e9c[v->m_snd]->m_flags & 9) == 9) {
                        v->m_28 = v->m_14;
                        v->m_24 = v->m_20;
                        v->m_2c = LOG_10130f50(g_10ff86d0) + g_10ff86d0 + now + 1;
                        v->m_30 = now;
                    }
                }
            }
        }
        p->m_2c = p->m_28;
        p->m_24 = now;
        p->m_20 = now;
    }
    return 1;
}
