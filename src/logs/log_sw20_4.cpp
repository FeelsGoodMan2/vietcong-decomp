// logs.dll: SNDS sound HAL and player internals.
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
extern struct s_SNDS_InitData g_10ff8180;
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


// the VC6 headers have only the versions without the 8; the interfaces used here are the same
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *guid, LPDIRECTSOUND *ds, LPUNKNOWN outer);
extern "C" HRESULT WINAPI DirectSoundCaptureCreate8(const GUID *guid, LPDIRECTSOUNDCAPTURE *ds, LPUNKNOWN outer);
extern IDirectSound *g_10ff8764;
extern IDirectSoundCapture *g_10ff8718;

void *SNDC_SampleOpen(char *name, s_SNDC_SampleHeader *h); // 0x10110650
int SNDC_SampleClose(void *h); // 0x101107c0

struct s_SNDctx {
    GUID *m_guid;               // +0x00
    int m_capture;              // +0x04
};

struct s_SNDwf {
    WORD m_tag;                 // +0x00
    WORD m_chans;               // +0x02
    ulong m_rate;               // +0x04
    ulong m_avg;                // +0x08
    WORD m_align;               // +0x0c
    WORD m_bits;                // +0x0e
    ulong m_n;                  // +0x10
};

struct s_DSCBDESC {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    ulong m_bytes;              // +0x08
    ulong m_res;                // +0x0c
    WAVEFORMATEX *m_wf;         // +0x10
    ulong m_nfx;                // +0x14
    void *m_fx;                 // +0x18
};

struct s_DSBDESC {
    ulong m_size;               // +0x00
    ulong m_flags;              // +0x04
    ulong m_bytes;              // +0x08
    ulong m_res;                // +0x0c
    WAVEFORMATEX *m_wf;         // +0x10
    GUID m_guid;                // +0x14
};

struct s_SNDwait {
    int _00;
    ulong m_04;                 // +0x04
};

extern int g_10ff8a74;
extern s_SNDbuf g_10ff8a18;
extern float g_10ff8760;
extern float g_10ff8174;
extern ulong g_10ff8784;
#define g_10ff8194 (*(ulong *)((char *)&g_10ff8180 + 0x14))
extern struct s_SNDbuf g_10ff89d0;
#define g_10ff89e4 (*(IKsPropertySet **)((char *)&g_10ff89d0 + 0x14))
extern const GUID g_10160fd0;
extern const GUID g_10161020;
extern const GUID g_10161040;
extern struct s_SNDS_SoundCapabilityExt g_10ff80f0;
#define g_10ff8134 ((char *)((char *)&g_10ff80f0 + 0x44))
#define g_10ff80f0 (*(char (*)[64])&g_10ff80f0)
#define g_10ff8710 (*(void (**)(int a, int b, int c))((char *)&g_10ff8180 + 0x590))

ulong LOG_10130f50(ulong n); // 0x10130f50
ulong LOG_1012efe0(const char *s); // 0x1012efe0
int LOG_10110810(void *f, void *buf, ulong n); // 0x10110810
ulong LOG_10110910(void *f, ulong n); // 0x10110910
ulong LOG_10110960(void *f, ulong n); // 0x10110960
int LOG_10117150(s_SNDplayer *p, ulong snd, ulong fl, float dist, ulong t, s_SNDvoice **v); // 0x10117150
void COM_message(char *fmt, ...); // 0x101383a0

static inline int REL_Buf(s_SNDbuf *b)
{
    if (b->m_0c[2])
        b->m_0c[2]->Release();
    if (b->m_0c[0])
        b->m_0c[0]->Release();
    if (b->m_ds)
        b->m_ds->Release();
    if (b->m_0c[1])
        b->m_0c[1]->Release();
    if (b->m_0c[3])
        b->m_0c[3]->Release();
    if (b->m_04)
        b->m_04->Release();
    if (b->m_cap)
        b->m_cap->Release();
    return 1;
}

int LOG_10114380(s_SNDS_BufferFormat *fmt, s_SNDbuf *b); // 0x10114380

// FUNCTION: LOGS 0x101138c0
int LOG_101138c0(ulong id)
{
    ulong v = 0;
    if (g_10ff89e4->QuerySupport(g_10160fd0, id, &v) < 0)
        return 0;
    if ((v | 1) && (v | 2))
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10113910
int LOG_10113910(MIXERLINE *line, s_SNDctl *c, int idx, ulong type)
{
    extern HMIXER g_10ff875c;
    MIXERLINECONTROLS lc;
    MIXERCONTROL mc;
    mc.cbStruct = sizeof(mc);
    lc.dwLineID = line->dwLineID;
    lc.cbmxctrl = sizeof(mc);
    lc.cbStruct = sizeof(lc);
    lc.cControls = line->cControls;
    lc.pamxctrl = &mc;
    lc.dwControlType = type;
    if (mixerGetLineControls((HMIXEROBJ)g_10ff875c, &lc, MIXER_GETLINECONTROLSF_ONEBYTYPE) == 0) {
        c->m_id = mc.dwControlID;
        c->m_chans = line->cChannels;
        c->m_items = mc.cMultipleItems;
        c->m_idx = idx;
        c->m_flags = mc.fdwControl;
        c->m_used = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10114380
int LOG_10114380(s_SNDS_BufferFormat *fmt, s_SNDbuf *b)
{
    IDirectSoundBuffer *ds = 0;
    IKsPropertySet *prop = 0;
    IDirectSound3DListener *lis = 0;
    s_DSBDESC desc;
    WAVEFORMATEX wf;
    LOG_10130670(&desc, 0x24);
    desc.m_size = sizeof(desc);
    desc.m_flags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
    desc.m_bytes = 0;
    desc.m_wf = 0;
    if (g_10ff8764->CreateSoundBuffer((DSBUFFERDESC *)&desc, &ds, 0) < 0) {
        LG(1, "!SNDS_iHAL_InitPrimaryBuffer: CreateSoundBuffer");
        return 0;
    }
    LOG_10130670(&wf, sizeof(wf));
    wf.wFormatTag = 1;
    wf.nChannels = (WORD)fmt->m_rate;
    wf.nSamplesPerSec = fmt->m_bits;
    wf.wBitsPerSample = (WORD)fmt->m_chans;
    wf.nBlockAlign = wf.wBitsPerSample / 8 * wf.nChannels;
    wf.nAvgBytesPerSec = wf.nBlockAlign * wf.nSamplesPerSec;
    if (ds->SetFormat(&wf) < 0) {
        LG(1, "!SNDS_iHAL_InitPrimaryBuffer: SetFormat");
        goto fail;
    }
    if (ds->QueryInterface(g_10161040, (void **)&lis) < 0) {
        LG(1, "!SNDS_iHAL_InitPrimaryBuffer: QuerryInterface (3DListener)");
        goto fail;
    }
    if (lis->QueryInterface(g_10161020, (void **)&prop) < 0) {
        LG(1, "!SNDS_iInitSound3DBuffer: Failed to get Property Set Interface");
        goto fail;
    }
    LOG_10130670(b, 0x48);
    b->m_04 = ds;
    b->m_0c[1] = lis;
    b->m_0c[2] = prop;
    return 1;
fail:
    if (prop)
        prop->Release();
    if (lis)
        lis->Release();
    if (ds)
        ds->Release();
    return 0;
}

// FUNCTION: LOGS 0x101147a0
int LOG_101147a0(s_SNDbuf *b, s_SNDS_BufferFormat *fmt, ulong size)
{
    WAVEFORMATEX wf;
    s_DSCBDESC desc;
    LOG_10130670(&wf, sizeof(wf));
    wf.wFormatTag = 1;
    wf.nChannels = (BYTE)fmt->m_chans;
    wf.wBitsPerSample = (BYTE)fmt->m_bits;
    wf.nSamplesPerSec = fmt->m_rate;
    wf.cbSize = sizeof(wf);
    wf.nAvgBytesPerSec = wf.nChannels * wf.wBitsPerSample * wf.nSamplesPerSec / 8;
    wf.nBlockAlign = wf.nChannels * wf.wBitsPerSample / 8;
    memset(&desc, 0, sizeof(desc));
    desc.m_size = sizeof(desc);
    desc.m_bytes = size;
    desc.m_wf = &wf;
    if (g_10ff8718->CreateCaptureBuffer((DSCBUFFERDESC *)&desc, &b->m_cap, 0) < 0)
        return 0;
    b->m_flags |= 0x10;
    return 1;
}

// FUNCTION: LOGS 0x10114870
int LOG_10114870(s_SNDbuf *b)
{
    return REL_Buf(b);
}

// FUNCTION: LOGS 0x101148e0
int LOG_101148e0(HWND hwnd, s_SNDS_BufferFormat *fmt)
{
    if (DirectSoundCreate8(0, &g_10ff8764, 0) < 0) {
        if (g_10ff8a74) {
            MessageBoxA(0, "No soundcard installed on your system or drivers mising!", "Fatal error", 0);
            g_10ff8a74 = 1;
        }
        LG(1, "!SNDS_Init: failed initialization of DirectSound8");
        return 0;
    }
    if (g_10ff8764->SetCooperativeLevel(hwnd, DSSCL_PRIORITY) < 0) {
        LG(1, "!SNDS_Init: SetCooperativeLevel failed");
        goto fail;
    }
    if (g_10ff8764->Compact() < 0) {
        LG(1, "!SNDS_Init: Compact failed");
        goto fail;
    }
    if (!LOG_10114380(fmt, &g_10ff8a18)) {
        LG(1, "!SNDS_Init: Initialization of primary buffer failed");
        goto fail;
    }
    if (DirectSoundCaptureCreate8(0, &g_10ff8718, 0) < 0) {
        LG(1, "!SNDS_Init: initialization of prefered sound capture interface failed");
    fail:
        g_10ff8764->Release();
        g_10ff8764 = 0;
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10114c70
int LOG_10114c70(s_SNDbuf *b, char *data, ulong ofs, ulong size)
{
    void *p1, *p2;
    ulong n1, n2;
    if (b->m_ds->Lock(ofs, size, &p1, &n1, &p2, &n2, 0) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can''t lock sound buffer");
        return 0;
    }
    if (data) {
        LOG_1012ef80(p1, data, n1);
        if (p2)
            LOG_1012ef80(p2, data + n1, n2);
    } else {
        LOG_10130670(p1, n1);
        if (p2)
            LOG_10130670(p2, n2);
    }
    if (b->m_ds->Unlock(p1, n1, p2, n2) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can't unlock sound buffer");
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10114d60
int LOG_10114d60(s_SNDbuf *b, void *f, ulong ofs, ulong size, ulong n)
{
    void *p1, *p2;
    ulong n1, n2;
    int r;
    if (b->m_ds->Lock(ofs, size, &p1, &n1, &p2, &n2, 0) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can''t lock sound buffer");
        return 0;
    }
    if (p2) {
        LG(1, "SNDS_iHAL_FillSoundBufferFromSNDC: 2 part sound!!");
        r = LOG_10110810(f, p1, LOG_10110960(f, n1));
        if (r)
            r = LOG_10110810(f, p2, LOG_10110960(f, n2));
    } else
        r = LOG_10110810(f, p1, n);
    if (b->m_ds->Unlock(p1, n1, p2, n2) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can't unlock sound buffer");
        return 0;
    }
    return r;
}

// FUNCTION: LOGS 0x10114e60
int LOG_10114e60(s_SNDbuf *b, t_SNDcb cb, s_SNDapp *app, ulong ofs, ulong size)
{
    void *p1, *p2;
    ulong n1, n2;
    s_SNDcbInfo info;
    if (b->m_ds->Lock(ofs, size, &p1, &n1, &p2, &n2, 0) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can''t lock sound buffer");
        return 0;
    }
    info.m_buf = p1;
    info.m_size = n1;
    int r = cb(0x40, app->m_a, app->m_b, &info);
    if (r && n1 > info.m_size)
        LOG_10130670((char *)p1 + info.m_size, n1 - info.m_size);
    if (b->m_ds->Unlock(p1, n1, p2, n2) < 0) {
        LG(1, "!SNDS_iHAL_FillSoundBuffer: can't unlock sound buffer");
        return 0;
    }
    return r;
}

static inline void DATA_Free(s_SNDdata *p)
{
    if (p->m_data) {
        HeapFree(g_110cb9f0, 0, p->m_data);
        p->m_data = 0;
    }
    if (p)
        HeapFree(g_110cb9f0, 0, p);
}

static inline void *SND_Open(s_SNDdef *d, s_SNDC_SampleHeader *h)
{
    return SNDC_SampleOpen(d->m_name, h);
}

// FUNCTION: LOGS 0x10114f40
int LOG_10114f40(ulong snd, int force, int loop)
{
    s_SNDC_SampleHeader h;
    s_SNDwf wf;
    s_SNDdef *d = g_10ff7e9c[snd];
    void *f;
    if (d->m_data)
        return 1;
    char *name = d->m_name;
    f = SNDC_SampleOpen(name, &h);
    if (!f)
        return 0;
    if (!force && h.m_rate > 44100) {
        COM_message("Some of soundcards are not able to play 2D sounds with frequency above 44100Hz.\nSound will be ignored now.\n\n\nFile: %s  Frequency: %d", d->m_name, h.m_rate);
        SNDC_SampleClose(f);
        return 0;
    }
    s_SNDdata *p = (s_SNDdata *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDdata));
    LOG_10130670(p, sizeof(s_SNDdata));
    g_10ff7e9c[snd]->m_time = LOG_10130d40();
    g_10ff7e9c[snd]->m_refs = 0;
    wf.m_tag = 1;
    wf.m_bits = (WORD)h.m_bits;
    wf.m_chans = (WORD)h.m_chans;
    wf.m_rate = h.m_rate;
    wf.m_n = h.m_04;
    wf.m_align = wf.m_chans * wf.m_bits / 8;
    wf.m_avg = wf.m_align * wf.m_rate;
    d->m_len = h.m_len;
    p->m_size = LOG_10110910(f, h.m_04);
    p->m_data = HeapAlloc(g_110cb9f0, 0, p->m_size);
    if (!p->m_data)
        goto bad;
    if (!LOG_10110810(f, p->m_data, wf.m_n)) {
    bad:
        DATA_Free(p);
        SNDC_SampleClose(f);
        return 0;
    }
    *(s_SNDwf *)p->m_fmt = wf;
    if (g_10ff7e9c[snd]->m_44)
        g_10ff7e9c[snd]->m_48 = LOG_10110910(f, g_10ff7e9c[snd]->m_44 * h.m_rate / 1000);
    d->m_data = p;
    g_10ff8784 += p->m_size;
    SNDC_SampleClose(f);
    return 1;
}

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

// FUNCTION: LOGS 0x10115150
void LOG_10115150(int a, ulong t)
{
    while (g_10ff8784 > g_10ff8194) {
        int best = -1;
        ulong max = 0;
        for (ulong i = 0; i < g_10ff89c4; i++) {
            if (g_10ff7e9c[i] && g_10ff7e9c[i]->m_data && !(g_10ff7e9c[i]->m_data->m_flags & 1)) {
                ulong e = (g_10ff7e9c[i]->m_refs + 6) * 10000 + g_10ff7e9c[i]->m_time;
                if (t > e && max < t - e) {
                    max = t - e;
                    best = i;
                }
            }
        }
        if (best == -1)
            return;
        SND_FreeData(g_10ff7e9c[best]);
    }
}

static inline void SND_AppAdd(s_SNDapp *a)
{
    a->m_ref++;
}

// FUNCTION: LOGS 0x10118490
int LOG_10118490(s_SNDplayer *p, ulong snd, ulong fl, s_SNDapp *app, s_SNDS_BufferFormat *fmt, ulong n)
{
    s_SNDcbInfo info;
    s_SNDvoice *v;
    s_SNDdef *d = g_10ff7e9c[snd];
    if (fl & 0x80000000) {
        int r = p->m_cb(2, app->m_a, app->m_b, &info);
        if (d->m_flags & 1) {
            if (info.m_dist >= d->m_max)
                return 1;
        } else if (d->m_30 == 0.0f) {
            if (g_10ff8174 * d->m_max < info.m_dist)
                return 1;
        }
        if (!r)
            return 1;
    } else
        info.m_dist = 0;
    ulong t = LOG_10130d40();
    ulong fx = fl & 0xffff;
    if (LOG_10117150(p, snd, fx, info.m_dist, t, &v)) {
        app->m_ref++;
        v->m_app = app;
        v->m_flags &= 0x20;
        v->m_flags |= 0x50;
        v->m_3c = t;
        v->m_2c = t;
        v->m_playerId = p->m_id;
        v->m_player = p;
        v->m_00 = 0;
        v->m_snd = snd;
        v->m_dist = info.m_dist;
        v->m_38 = (g_10ff7e9c[snd]->m_flags & 0xf7ff) | (fl & ~0xf7ff) | 0x800;
        v->m_34 = fx;
        v->m_44 = g_10ff8760 / (g_10ff7e9c[snd]->m_max - g_10ff7e9c[snd]->m_min);
        *(s_SNDS_BufferFormat *)v->m_fmt = *fmt;
        v->m_48 = n;
        v->m_18 = fmt->m_rate;
        v->m_14 = 100;
        v->m_20 = v->m_14;
        v->m_24 = v->m_14;
        if (p->m_flags & 1) {
            if ((g_10ff7e9c[snd]->m_flags & 4) && g_10ff86c0.m_00 * g_10ff7e9c[snd]->m_max > info.m_dist) {
                p->m_28 = LOG_10130f50(g_10ff86c0.m_04) + g_10ff86c0.m_04 + t;
                if ((p->m_flags & 2) && p->m_wake->m_t0 < p->m_28)
                    p->m_wake->m_t0 = p->m_28;
            }
            if (g_10ff7e9c[snd]->m_flags & 0x204) {
                p->m_30 = LOG_10130f50(g_10ff86c0.m_14) + g_10ff86c0.m_14 + t;
                if ((p->m_flags & 2) && p->m_wake->m_t1 < p->m_30)
                    p->m_wake->m_t1 = p->m_30;
            }
        }
    }
    return 1;
}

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

// FUNCTION: LOGS 0x10118700
int LOG_10118700(s_SNDplayer *p)
{
    ulong n;
    ulong *ids;
    s_SNDwait *w;
    if (p->m_state == 2)
        return 1;
    if (p->m_state == 1) {
        p->m_state = 2;
        return 1;
    }
    ulong t = LOG_10130d40();
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if ((g_10ff8794[i].m_flags & 0x10) && (g_10ff8794[i].m_flags & 4) && g_10ff8794[i].m_playerId == p->m_id)
            VOICE_Resume(&g_10ff8794[i], t);
    }
    if (!LOG_10130ed0(p->m_tab, &ids, &n) && n) {
        for (ulong j = 0; j < n; j++) {
            if (!LOG_10130dd0(p->m_tab, ids[j], &w)) {
                w->m_04 += t;
                LOG_10130e30(p->m_tab, ids[j]);
            }
        }
        LOG_10130ef0(ids);
    }
    if (p->m_fadeEnd) {
        p->m_fadeEnd += t;
        p->m_fadeStart += t;
    }
    if (p->m_28) {
        p->m_28 += t;
        p->m_2c += t;
    }
    if (p->m_30)
        p->m_30 += t;
    p->m_state = 2;
    return 1;
}

// FUNCTION: LOGS 0x101188f0
int LOG_101188f0(s_SNDplayer *p)
{
    ulong n;
    ulong *ids;
    s_SNDwait *w;
    if (p->m_state == 4)
        return 1;
    if (p->m_state == 1) {
        p->m_state = 4;
        return 1;
    }
    ulong t = LOG_10130d40();
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if ((g_10ff8794[i].m_flags & 0x10) && (g_10ff8794[i].m_flags & 8) && g_10ff8794[i].m_playerId == p->m_id)
            VOICE_Pause(&g_10ff8794[i], t);
    }
    if (!LOG_10130ed0(p->m_tab, &ids, &n) && n) {
        for (ulong j = 0; j < n; j++) {
            if (!LOG_10130dd0(p->m_tab, ids[j], &w)) {
                w->m_04 -= t;
                LOG_10130e30(p->m_tab, ids[j]);
            }
        }
        LOG_10130ef0(ids);
    }
    if (p->m_fadeEnd > t) {
        p->m_fadeEnd -= t;
        p->m_fadeStart -= t;
    } else
        p->m_fadeEnd = 0;
    if (p->m_28 > t) {
        p->m_28 -= t;
        p->m_2c -= t;
    } else
        p->m_28 = 0;
    if (p->m_30 > t)
        p->m_30 -= t;
    else
        p->m_30 = 0;
    p->m_state = 4;
    return 1;
}

// FUNCTION: LOGS 0x101196c0
int LOG_101196c0(ulong id, int *p)
{
    if (g_10ff8710)
        g_10ff8710(1, p[0], p[48]);
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    return 1;
}

// FUNCTION: LOGS 0x10119980
BOOL CALLBACK LOG_10119980(GUID *guid, const char *desc, const char *mod, s_SNDctx *ctx)
{
    if (guid && !memcmp(guid, ctx->m_guid, sizeof(GUID))) {
        char *d = ctx->m_capture ? g_10ff8134 : g_10ff80f0;
        ulong l = LOG_1012efe0(desc);
        if (l + 1 > 64)
            l = 63;
        LOG_1012ef80(d, (void *)desc, l);
        d[l] = 0;
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x101199f0
HRESULT LOG_101199f0()
{
    DSCCAPS caps;
    caps.dwSize = sizeof(caps);
    return g_10ff8718->GetCaps(&caps);
}
