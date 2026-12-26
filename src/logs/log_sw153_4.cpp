// logs.dll: SNDS tick and environment.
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

struct s_WTab;
struct s_SNDcapture { int m[69]; };

struct s_SNDenv {
    int m_00[2];
    int m_08;                   // +0x08
    int m_0c;                   // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
    int m_1c;                   // +0x1c
    float m_20;                 // +0x20
    int m_24;                   // +0x24
    float m_28;                 // +0x28
    int m_2c;                   // +0x2c
    float m_30;                 // +0x30
    float m_34;                 // +0x34
    float m_38;                 // +0x38
    int m_3c[3];
};

int LOG_10116430(s_SNDvoice *v); // 0x10116430
void LOG_10115150(int a, ulong t); // 0x10115150
ulong LOG_10130d40(); // 0x10130d40
int LOG_10130dd0(s_WTab *t, int b, int c); // 0x10130dd0
unsigned long LOG_10130e30(s_WTab *t, unsigned long id); // 0x10130e30

extern s_SNDvoice *g_10ff8794;  // voices
extern ulong g_10ff80e4;        // voices
extern struct s_SNDcapture g_10ff88b0;
extern ulong g_10ff80e0;
extern ulong g_10ff8780;
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff8188 (*(int *)((char *)&g_10ff8180 + 0x8))
#define g_10ff8194 (*(ulong *)((char *)&g_10ff8180 + 0x14))
#define g_10ff8198 (*(ulong *)((char *)&g_10ff8180 + 0x18))
extern ulong g_10ff7db4;
extern ulong g_10ff7db8;
extern float g_10ff80dc;
extern s_WTab *g_10ff876c;
extern struct s_SNDbuf g_10ff89d0;
#define g_10ff89e4 (*(IKsPropertySet **)((char *)&g_10ff89d0 + 0x14))
extern const GUID g_10160fd0;

static __forceinline int BUF_Playing(s_SNDbuf *b, ulong *playing)
{
    DWORD st;
    ulong f = 0;
    if (b->m_ds->GetStatus(&st) < 0)
        return 0;
    if (st & 1)
        f = 8;
    *playing = f;
    return 1;
}

// FUNCTION: LOGS 0x10119130
void LOG_10119130()
{
    if ((g_10ff88b0.m[3] & 0x220) == 0x220)
        LOG_10116430((s_SNDvoice *)&g_10ff88b0);
    ulong now = LOG_10130d40();
    if (now - g_10ff80e0 >= g_10ff8198) {
        LOG_100e8a60("SNDS_iDoTick() ENTER");
        g_10ff80e0 = now;
        for (ulong i = 0; i < g_10ff80e4; i++) {
            if ((g_10ff8794[i].m_flags & 0x7c) == 0x38) {
                ulong playing;
                int stop = BUF_Playing(&g_10ff8794[i].m_buf, &playing);
                if (stop && (playing & 8)) {
                    s_SNDvoice *v = &g_10ff8794[i];
                    if ((v->m_38 & 0x401) || g_10ff7e9c[v->m_snd]->m_len > g_10ff8198 * 3) {
                        LOG_10115680(v, now, &stop);
                        if (stop)
                            VOICE_KillInl(&g_10ff8794[i]);
                    }
                } else {
                    g_10ff8794[i].m_flags &= ~8;
                    VOICE_KillInl(&g_10ff8794[i]);
                }
            }
        }
        if (g_10ff8780 + 10000 < now) {
            g_10ff8780 = now;
            LOG_10115150(g_10ff8194, now);
        }
    }
}

// STUB: LOGS 0x10119430 logic complete; x87 order and stack slots
int LOG_10119430(ulong a, ulong b, float f)
{
    if (!g_10ff8188) {
        g_10ff7db8 = a;
    } else {
        if (g_10ff7db8 == a && g_10ff7db4 == b && f == g_10ff80dc)
            return 1;
        s_SNDenv *ea;
        s_SNDenv *eb;
        s_SNDenv mix;
        s_SNDenv *e;
        if (LOG_10130dd0(g_10ff876c, a, (int)&ea))
            return 0;
        if (f > 0.99f) {
            e = ea;
        } else {
            if (LOG_10130dd0(g_10ff876c, b, (int)&eb)) {
                LOG_10130e30(g_10ff876c, a);
                return 0;
            }
            if (ea->m_2c != eb->m_2c) {
                if (f < 0.5f)
                    e = eb;
                else
                    e = ea;
            } else {
                mix = *ea;
                mix.m_38 = eb->m_38 - (eb->m_38 - mix.m_38) * f;
                mix.m_18 = eb->m_18 - (eb->m_18 - mix.m_18) * f;
                mix.m_14 = eb->m_14 - (eb->m_14 - mix.m_14) * f;
                mix.m_34 = eb->m_34 - (eb->m_34 - mix.m_34) * f;
                mix.m_30 = eb->m_30 - (eb->m_30 - mix.m_30) * f;
                mix.m_20 = eb->m_20 - (eb->m_20 - mix.m_20) * f;
                mix.m_28 = eb->m_28 - (eb->m_28 - mix.m_28) * f;
                mix.m_10 = eb->m_10 - (eb->m_10 - mix.m_10) * f;
                mix.m_1c = eb->m_1c - (int)((float)(eb->m_1c - mix.m_1c) * f);
                mix.m_24 = eb->m_24 - (int)((float)(eb->m_24 - mix.m_24) * f);
                mix.m_08 = eb->m_08 - (int)((float)(eb->m_08 - mix.m_08) * f);
                mix.m_0c = eb->m_0c - (int)((float)(eb->m_0c - mix.m_0c) * f);
                e = &mix;
            }
            LOG_10130e30(g_10ff876c, b);
        }
        g_10ff89e4->Set(g_10160fd0, 1, 0, 0, &e->m_08, 0x38);
        LOG_10130e30(g_10ff876c, a);
        g_10ff7db8 = a;
    }
    g_10ff7db4 = b;
    g_10ff80dc = f;
    return 1;
}
