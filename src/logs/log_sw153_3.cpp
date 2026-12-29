// logs.dll: SNDS voice allocation and start.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
void LOG_100e8a60(char *fmt, ...); // 0x100e8a60
void LOG_10130670(void *p, ulong n); // 0x10130670
int LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0

struct s_SNDC_SampleHeader {
    ulong m_len;                // +0x00
    ulong m_04;                 // +0x04
    ulong m_rate;               // +0x08
    ulong m_bits;               // +0x0c
    ulong m_chans;              // +0x10
};

struct s_SNDcbInfo {
    int m_00[11];
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
    ulong m_ref;                // +0x08
    ulong m_grp;                // +0x0c
};

struct s_SNDplayer {
    ulong m_flags;              // +0x00
    int m_04[14];
    t_SNDcb m_cb;               // +0x3c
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
    float m_30;                 // +0x30
    float m_34;                 // +0x34
    float m_38;                 // +0x38
    int m_3c;                   // +0x3c
    ulong m_time;               // +0x40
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
    int _1c[6];
    ulong m_34;                 // +0x34
    ulong m_38;                 // +0x38
    ulong m_3c;                 // +0x3c
    float m_dist;               // +0x40
    float m_44;                 // +0x44
    ulong m_48;                 // +0x48
    ulong m_4c;                 // +0x4c
    ulong m_pos;                // +0x50
    ulong m_music;              // +0x54
    s_SNDapp *m_app;            // +0x58
    int m_5c[10];               // +0x5c
    char *m_84;                 // +0x84
    s_SNDbuf m_buf;             // +0x88
    s_SNDC_SampleHeader m_hdr;  // +0xd4
    ulong m_e8;                 // +0xe8
    ulong m_ec;                 // +0xec
    ulong m_f0;                 // +0xf0
    ulong m_f4;                 // +0xf4
    ulong m_f8;                 // +0xf8
    ulong m_fc;                 // +0xfc
    ulong m_100;                // +0x100
    int m_fmt[4];               // +0x104
};

struct s_SNDdata {
    int _00[18];
    ulong m_size;               // +0x48
    ulong m_flags;              // +0x4c
};

struct s_SNDdef {
    char *m_name;               // +0x00
    int _04[5];
    ulong m_18;                 // +0x18
    int _1c;
    ulong m_refs;               // +0x20
    ulong m_time;               // +0x24
    int _28[4];
    ulong m_len;                // +0x38
    int _3c[3];
    ulong m_48;                 // +0x48
    ulong m_4c;                 // +0x4c
};

extern HANDLE g_110cb9f0;
extern s_SNDdef **g_10ff7e9c;   // sounds

void *SNDC_SampleOpen(char *name, s_SNDC_SampleHeader *hdr); // 0x10110650
int SNDC_SampleClose(void *h); // 0x101107c0
ulong LOG_10110910(void *h, ulong n); // 0x10110910
void LOG_10110b50(s_SNDplayer *p, s_SNDapp *app); // 0x10110b50
int LOG_10114500(s_SNDbuf *b, int *fmt, ulong size, int a, ulong fl, int c, ulong snd); // 0x10114500
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10115680(s_SNDvoice *v, ulong now, int *stop); // 0x10115680
int LOG_10115e80(s_SNDvoice *v, int which); // 0x10115e80
void LOG_10116950(s_SNDvoice *v); // 0x10116950
int LOG_10116f60(s_SNDvoice *v); // 0x10116f60
int LOG_10117450(s_SNDvoice *v, int soft); // 0x10117450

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
        LOG_10110b50(p, v->m_app);
    } else {
        v->m_flags &= 0x20;
        v->m_player = 0;
    }
}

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

static __forceinline void VOICE_KillInl(s_SNDvoice *v)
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

extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
extern ulong g_10ff80a0;
extern ulong g_10ff80e8;
extern ulong g_10ff8798;
extern struct s_SNDS_SoundCapability g_10ff8738;
#define g_10ff873c (*(ulong *)((char *)&g_10ff8738 + 0x4)) // lowest frequency
#define g_10ff8740 (*(ulong *)((char *)&g_10ff8738 + 0x8)) // highest frequency

static __forceinline void BUF_SetFrequency(s_SNDbuf *b, ulong freq)
{
    if (freq > g_10ff8740)
        freq = g_10ff8740;
    if (freq < g_10ff873c)
        freq = g_10ff873c;
    if (b->m_28 != freq) {
        if (b->m_ds->SetFrequency(freq) >= 0)
            b->m_28 = freq;
    }
}

static __forceinline int BUF_Play(s_SNDbuf *b, int loop)
{
    if (b->m_ds->Play(0, 0, loop) < 0) {
        LG(1, "!SNDS_iHAL_Play: can''t play sound buffer");
        return 0;
    }
    b->m_plays++;
    return 1;
}

// FUNCTION: LOGS 0x10117150
int LOG_10117150(s_SNDplayer *p, ulong snd, ulong fl, float dist, ulong t, s_SNDvoice **v)
{
    int sel = -1;
    ulong n = 0;
    ulong i;
    g_10ff8798++;
    if (g_10ff80a0) {
        for (i = 0; i < g_10ff80e4; i++) {
            s_SNDvoice *w = &g_10ff8794[i];
            if ((w->m_buf.m_flags & 4) && (w->m_flags & 0x20)) {
                n++;
                if (w->m_snd == snd && ((w->m_flags & 0x400) || !(w->m_flags & 0x10)))
                    sel = i;
            }
        }
        if (sel != -1) {
            g_10ff80e8++;
            goto found;
        }
        if (n > g_10ff80a0) {
            ulong best = 0;
            for (i = 0; i < g_10ff80e4; i++) {
                s_SNDvoice *w = &g_10ff8794[i];
                if ((w->m_buf.m_flags & 4) && (w->m_flags & 0x30) == 0x20) {
                    ulong q = (t - w->m_buf.m_time) / w->m_buf.m_plays;
                    if (q > best) {
                        best = q;
                        sel = i;
                    }
                }
            }
            if (sel != -1)
                goto found;
        }
    }
    for (i = 0; i < g_10ff80e4; i++) {
        s_SNDvoice *w = &g_10ff8794[i];
        if ((w->m_flags & 0x20) && w->m_buf.m_snd == snd && ((w->m_flags & 0x400) || !(w->m_flags & 0x10)))
            sel = i;
    }
    if (sel != -1) {
        g_10ff80e8++;
        goto found;
    }
    for (i = 0; i < g_10ff80e4; i++) {
        if (!(g_10ff8794[i].m_flags & 0x30))
            sel = i;
    }
    if (sel != -1)
        goto found;
    {
        ulong best = 0;
        for (i = 0; i < g_10ff80e4; i++) {
            s_SNDvoice *w = &g_10ff8794[i];
            if ((w->m_flags & 0x30) == 0x20) {
                ulong q = (t - w->m_buf.m_time) / w->m_buf.m_plays;
                if (q > best) {
                    best = q;
                    sel = i;
                }
            }
        }
    }
    if (sel != -1)
        goto found;
    {
        ulong pri = fl;
        for (i = 0; i < g_10ff80e4; i++) {
            s_SNDvoice *w = &g_10ff8794[i];
            if ((w->m_34 == pri && w->m_dist > dist) || w->m_34 < pri) {
                dist = w->m_dist;
                pri = w->m_34;
                sel = i;
            }
        }
    }
    if (sel == -1)
        return 0;
    VOICE_KillInl(&g_10ff8794[sel]);
found:
    *v = &g_10ff8794[sel];
    return 1;
}

// STUB: LOGS 0x10117c80 logic complete; register and stack slot allocation
int LOG_10117c80(s_SNDvoice *v, ulong now)
{
    int stop = 0;
    s_SNDdef *d = g_10ff7e9c[v->m_snd];
    if (d->m_time > now - d->m_18) {
        VOICE_Kill(v);
        return 1;
    }
    int r = LOG_10116f60(v);
    if (!r) {
        LOG_10117450(v, 0);
        return r;
    }
    g_10ff7e9c[v->m_snd]->m_time = now;
    g_10ff7e9c[v->m_snd]->m_refs++;
    LOG_10115680(v, now, &stop);
    if (stop) {
        VOICE_Kill(v);
        return 1;
    }
    BUF_SetFrequency(&v->m_buf, v->m_18);
    if ((v->m_38 & 0x1000) && v->m_4c) {
        v->m_4c = (g_10ff7e9c[v->m_snd]->m_4c - v->m_4c) * g_10ff7e9c[v->m_snd]->m_48;
        if (!(v->m_buf.m_flags & 0x10))
            v->m_buf.m_ds->SetCurrentPosition(v->m_4c);
    }
    if (v->m_flags & 0x400) {
        DWORD st;
        ulong playing = 0;
        if (v->m_buf.m_ds->GetStatus(&st) < 0) {
            LG(1, "SNDS_STATE_FAKESTOP: Buffer f pici");
        } else {
            if (st & 1)
                playing = 8;
            if (!(playing & 8)) {
                int loop = 0;
                if (v->m_38 & 0x401)
                    loop = 1;
                if (!BUF_Play(&v->m_buf, loop)) {
                    char msg[100];
                    LOG_101307d0(msg, "SNDS_STATE_FAKESTOP: error resuming buffer (%d)", v->m_snd);
                    LG(1, msg);
                }
            }
        }
        v->m_flags &= ~0x400;
        r = 1;
    } else {
        int loop = 0;
        if (v->m_38 & 0x401)
            loop = 1;
        r = BUF_Play(&v->m_buf, loop);
        if (!r) {
            if (v->m_flags & 0x10) {
                if (v->m_flags & 8)
                    v->m_buf.m_ds->Stop();
                if (v->m_flags & 0x80)
                    LOG_10116950(v);
                s_SNDplayer *p = v->m_player;
                v->m_flags &= 0x20;
                v->m_player = 0;
                LOG_10110b50(p, v->m_app);
            } else {
                v->m_flags &= 0x20;
                v->m_player = 0;
            }
            return r;
        }
    }
    if (v->m_flags & 0x1000) {
        v->m_buf.m_28 = -1;
        v->m_buf.m_24 = -1;
        v->m_buf.m_2c = -1;
        v->m_buf.m_30 = 333.0f;
        v->m_buf.m_34 = 3333.0f;
        v->m_buf.m_38 = 33333.0f;
        LOG_10115680(v, now, &stop);
        v->m_flags &= ~0x1000;
    }
    if (v->m_38 & 0x20000000) {
        v->m_84 = g_10ff7e9c[v->m_snd]->m_name;
        v->m_player->m_cb(0x80, v->m_app->m_a, v->m_app->m_b, (s_SNDcbInfo *)v->m_5c);
    }
    v->m_flags &= ~0x40;
    v->m_flags |= 8;
    return r;
}
