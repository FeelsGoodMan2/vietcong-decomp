// logs.dll: SNDS streaming voice test and fill.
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
    int _1c[7];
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

// STUB: LOGS 0x10116070 logic complete; register allocation
int LOG_10116070(s_SNDvoice *v, ulong now)
{
    ulong pos;
    int r = 1;
    LOG_100e8a60("SNDS_iTestStreamingBuffer ");
    if (v->m_100 > now)
        return 1;
    LOG_100e8a60("SNDS_iTestStreamingBuffer ENTER");
    if (!BUF_Pos(&v->m_buf, &pos))
        return 0;
    if (v->m_f8 >= v->m_hdr.m_04)
        r = 1;
    v->m_100 = v->m_f4 / 10 + now;
    if (pos > v->m_f0 && v->m_e8 < v->m_f0) {
        if (!(v->m_38 & 0x800) && v->m_f8 >= v->m_hdr.m_04) {
            if (v->m_fc) {
                VOICE_Kill(v);
                return 1;
            }
            v->m_fc = 1;
        }
        LOG_100e8a60("SNDS_iFillStreamingBuffer( 1 )");
        r = LOG_10115e80(v, 1);
        if (r) {
            v->m_100 = now + v->m_f4;
            v->m_100 -= (pos * 1000 - v->m_f0 * 1000) / (v->m_hdr.m_chans * v->m_hdr.m_bits * v->m_18 >> 3);
        }
    }
    if (pos < v->m_f0 && v->m_e8 > v->m_f0) {
        if (!(v->m_38 & 0x800) && v->m_f8 >= v->m_hdr.m_04) {
            if (v->m_fc) {
                VOICE_KillInl(v);
                return 1;
            }
            v->m_fc = 1;
        }
        LOG_100e8a60("SNDS_iFillStreamingBuffer( 2 )");
        r = LOG_10115e80(v, 2);
        if (r) {
            v->m_100 = now + v->m_f4;
            v->m_100 -= pos * 1000 / (v->m_hdr.m_chans * v->m_hdr.m_bits * v->m_18 >> 3);
        }
    }
    v->m_e8 = pos;
    LOG_100e8a60("SNDS_iTestStreamingBuffer EXIT");
    return r;
}

// STUB: LOGS 0x101165f0 logic complete; register and stack slot allocation
int LOG_101165f0(s_SNDvoice *v, int a)
{
    s_SNDdef *d = g_10ff7e9c[v->m_snd];
    WAVEFORMATEX wf;
    if (v->m_38 & 0x800) {
        if (v->m_flags & 0x20) {
            LOG_10114870(&v->m_buf);
            v->m_flags &= ~0x20;
        }
        wf.wBitsPerSample = (BYTE)v->m_fmt[1];
        wf.nChannels = (BYTE)v->m_fmt[2];
        wf.nSamplesPerSec = v->m_fmt[0];
        wf.nBlockAlign = wf.wBitsPerSample * wf.nChannels / 8;
        wf.nAvgBytesPerSec = wf.nBlockAlign * wf.nSamplesPerSec;
        ulong half = wf.nAvgBytesPerSec * v->m_fmt[3] / 1000;
        wf.wFormatTag = 1;
        if (!LOG_10114500(&v->m_buf, (int *)&wf, half * 2, 0, v->m_38 & 0x80000000, 1, 0))
            return 4;
        v->m_flags |= 0x80;
        LOG_10130670(&v->m_buf.m_file, 0x34);
        v->m_buf.m_file = 0;
        v->m_ec = half / wf.nBlockAlign;
        v->m_f4 = v->m_fmt[3];
        v->m_hdr.m_chans = wf.nChannels;
        v->m_f0 = half;
        v->m_hdr.m_04 = 0;
        v->m_hdr.m_len = 0;
        v->m_hdr.m_bits = wf.wBitsPerSample;
        v->m_hdr.m_rate = wf.nSamplesPerSec;
        v->m_e8 = half + 1;
        d->m_len = 0;
        return 0;
    } else {
        s_SNDC_SampleHeader hdr;
        void *h = SNDC_SampleOpen(d->m_name, &hdr);
        if (!h)
            return 4;
        if (a && hdr.m_len < 5000) {
            SNDC_SampleClose(h);
            return 0xd;
        }
        if (!(v->m_38 & 0x80000000) && hdr.m_rate > 0xac44) {
            COM_message("Some of soundcards are not able to play 2D sounds with frequency above 44100Hz.\nSound will be ignored now.\n\n\nFile: %s  Frequency: %d", d->m_name, hdr.m_rate);
            SNDC_SampleClose(h);
            return 5;
        }
        if (v->m_flags & 0x20) {
            LOG_10114870(&v->m_buf);
            v->m_flags &= ~0x20;
        }
        wf.nChannels = (WORD)hdr.m_chans;
        wf.wBitsPerSample = (WORD)hdr.m_bits;
        wf.nBlockAlign = wf.wBitsPerSample * wf.nChannels / 8;
        wf.nSamplesPerSec = hdr.m_rate;
        wf.nAvgBytesPerSec = wf.nBlockAlign * hdr.m_rate;
        ulong ms = 1000;
        wf.wFormatTag = 1;
        ulong half = LOG_10110910(h, hdr.m_rate * ms / 1000);
        if (!LOG_10114500(&v->m_buf, (int *)&wf, half * 2, 0, v->m_38 & 0x80000000, 1, v->m_snd)) {
            SNDC_SampleClose(h);
            return 4;
        }
        v->m_flags |= 0x80;
        LOG_10130670(&v->m_buf.m_file, 0x34);
        v->m_buf.m_file = h;
        v->m_f0 = half;
        v->m_hdr = hdr;
        v->m_ec = hdr.m_rate * ms / 1000;
        v->m_e8 = half + 1;
        v->m_f4 = 1000;
        d->m_len = hdr.m_len;
        return 0;
    }
}
