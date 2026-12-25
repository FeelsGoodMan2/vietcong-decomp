// logs.dll: SNDS_*, synchronised start of several streamed voices.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_10130670(void *p, ulong n); // 0x10130670
int LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int SNDC_SampleClose(void *h); // 0x101107c0
int LOG_10110810(void *f, void *buf, ulong n); // 0x10110810
ulong LOG_10110910(void *f, ulong n); // 0x10110910
ulong LOG_10110960(void *f, ulong n); // 0x10110960

extern HANDLE g_110cb9f0;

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

struct s_SNDplayer {
    int _00[15];
    t_SNDcb m_cb;               // +0x3c
};

struct s_SNDbuf {
    ulong m_flags;              // +0x00
    IDirectSoundBuffer *m_04;   // +0x04
    IDirectSoundBuffer *m_ds;   // +0x08
    IUnknown *m_0c[4];          // +0x0c
    IDirectSoundCaptureBuffer *m_cap; // +0x1c
    ulong m_20;                 // +0x20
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

struct s_SNDparm {
    int _00[5];
    float m_14;                 // +0x14
    int _18[5];
};

struct s_SNDvoice {
    int m_00;                   // +0x00
    ulong m_snd;                // +0x04
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    int _10[10];
    ulong m_38;                 // +0x38
    int _3c[7];
    s_SNDapp *m_app;            // +0x58
    s_SNDparm m_5c;             // +0x5c
    s_SNDbuf m_buf;             // +0x88
    int _d4[5];
    ulong m_e8;                 // +0xe8
    ulong m_ec;                 // +0xec
    ulong m_f0;                 // +0xf0
    ulong m_f4;
    ulong m_f8;                 // +0xf8
    ulong m_fc;
    ulong m_100;                // +0x100
};

int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_10114c70(s_SNDbuf *b, void *data, ulong ofs, ulong size); // 0x10114c70
int LOG_10114d60(s_SNDbuf *b, void *f, ulong ofs, ulong size, ulong n); // 0x10114d60
int LOG_10115680(s_SNDvoice *v, ulong now, int *stop); // 0x10115680
int LOG_101165f0(s_SNDvoice *v, int a); // 0x101165f0

struct s_SNDsync {
    DWORD m_a;
    DWORD m_b;
    void *m_data;
};

static inline void Play(s_SNDbuf *b, int loop)
{
    if (b->m_ds->Play(0, 0, loop) < 0)
        LG(1, "!SNDS_iHAL_Play: can''t play sound buffer");
    else
        b->m_plays++;
}

static inline void GetPos(s_SNDbuf *b, DWORD *pos)
{
    DWORD a, c;
    if (b->m_flags & 0x10) {
        if (b->m_cap->GetCurrentPosition(&a, &c) >= 0)
            *pos = c;
    } else {
        if (b->m_ds->GetCurrentPosition(&a, &c) >= 0)
            *pos = a;
    }
}

static inline void Stop(s_SNDvoice *w)
{
    if (w->m_flags & 0x10) {
        if (w->m_flags & 8)
            w->m_buf.m_ds->Stop();
        if (w->m_flags & 0x80) {
            SNDC_SampleClose(w->m_buf.m_file);
            if (w->m_flags & 0x20)
                LOG_10114870(&w->m_buf);
            w->m_flags &= 0xffffff5f;
        }
        s_SNDplayer *pl = w->m_player;
        w->m_flags &= 0x20;
        w->m_player = 0;
        s_SNDapp *app = w->m_app;
        if (app->m_ref == 0) {
            LG(1, "Error: Reference count of AppData is already 0");
            return;
        }
        if (--app->m_ref == 0) {
            s_SNDcbInfo info;
            pl->m_cb(0x80000000, app->m_a, app->m_b, &info);
            if (app)
                HeapFree(g_110cb9f0, 0, app);
        }
    } else {
        w->m_flags &= 0x20;
        w->m_player = 0;
    }
}

// STUB: LOGS 0x10116990 reverse loop countdown and registers (aligned near-match, emutest OK 60/74)
int LOG_10116990(s_SNDvoice **v, ulong n, ulong now)
{
    char text[260];
    s_SNDsync rec[64];
    int stop;
    ulong i, k;

    LG(3, "SNDS_iStreamedSynchronizeStart --------------------------------------");
    for (i = 0; i < n; i++) {
        if (LOG_101165f0(v[i], 0)) {
            v[i]->m_flags &= ~0x40;
            LG(1, "!SNDS_iStreamedSynchronizeStart: SNDS_iInitStreamingBuffer failed");
            for (k = 0; k < i; k++)
                Stop(v[k]);
            return 0;
        }
    }
    for (i = 0; i < n; i++) {
        rec[i].m_data = HeapAlloc(g_110cb9f0, 0, v[i]->m_f0);
        LOG_10114c70(&v[i]->m_buf, 0, 0, v[i]->m_f0);
        LOG_10110810(v[i]->m_buf.m_file, rec[i].m_data, v[i]->m_ec);
    }
    for (i = 0; i < n; i++) {
        LOG_10115680(v[i], now, &stop);
        if (stop) {
            LG(1, "SNDS_iStreamedSynchronizeStart: buffer stopped - why?");
            if (rec[i].m_data) {
                HeapFree(g_110cb9f0, 0, rec[i].m_data);
                rec[i].m_data = 0;
            }
            LOG_10114870(&v[i]->m_buf);
            v[i]->m_flags &= 0xffffff5f;
            n--;
            for (k = i; k < n; k++) {
                v[k] = v[k + 1];
                rec[k] = rec[k + 1];
            }
        } else {
            s_SNDvoice *w = v[i];
            int loop = 0;
            if (w->m_38 & 0x401)
                loop = 1;
            Play(&w->m_buf, loop);
        }
    }
    for (i = 0; i < n; i++)
        GetPos(&v[i]->m_buf, &rec[i].m_a);
    for (i = n; i > 0; i--)
        GetPos(&v[i - 1]->m_buf, &rec[i - 1].m_b);
    for (i = 0; i < n; i++) {
        ulong pos = LOG_10110910(v[i]->m_buf.m_file, v[i]->m_ec >> 3) + rec[i].m_b + rec[i].m_a;
        LOG_101307d0(text, "synchro: %d of %d: %d  (%d, %d)", i, n, pos, rec[i].m_a, rec[i].m_b);
        LG(3, text);
        LOG_10114c70(&v[i]->m_buf, rec[i].m_data, pos, v[i]->m_f0);
        v[i]->m_100 = pos;
        v[i]->m_f8 = LOG_10110960(v[i]->m_buf.m_file, pos);
    }
    for (i = 0; i < n; i++) {
        LOG_10114d60(&v[i]->m_buf, v[i]->m_buf.m_file, v[i]->m_100 + v[i]->m_f0, v[i]->m_f0 - v[i]->m_100,
                     v[i]->m_ec - v[i]->m_f8);
        v[i]->m_f8 = v[i]->m_ec * 2 - v[i]->m_f8;
        v[i]->m_e8 = v[i]->m_f8;
        v[i]->m_100 = 0;
        v[i]->m_buf.m_20 = v[i]->m_snd;
        v[i]->m_buf.m_28 = -1;
        v[i]->m_buf.m_24 = -1;
        v[i]->m_buf.m_2c = -1;
        v[i]->m_buf.m_30 = 0;
        v[i]->m_buf.m_34 = 0;
        v[i]->m_buf.m_38 = 0;
        v[i]->m_buf.m_3c = 0;
        LOG_10130670(&v[i]->m_5c, sizeof(s_SNDparm));
        v[i]->m_5c.m_14 = 1.0f;
        v[i]->m_flags |= 0x20;
        v[i]->m_flags |= 8;
        v[i]->m_flags &= ~0x40;
        if (rec[i].m_data) {
            HeapFree(g_110cb9f0, 0, rec[i].m_data);
            rec[i].m_data = 0;
        }
    }
    LG(3, "SNDS_iStreamedSynchronizeStart --------------------------------------");
    return 1;
}
