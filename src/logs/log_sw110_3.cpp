// logs.dll: SNDS start-up, restart, shutdown and capability test.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>

typedef unsigned long ulong;

struct s_SNDS_BufferFormat {
    ulong m_chans;              // +0x00
    ulong m_rate;               // +0x04
    ulong m_bits;               // +0x08
};

struct s_SNDS_InitData {        // 0x594 bytes
    HWND m_hwnd;                // +0x00
    ulong m_voices;             // +0x04
    int m_env;                  // +0x08
    int m_off;                  // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
    ulong m_key;                // +0x1c
    char m_20[0x104];           // +0x20
    char m_envFile[0x104];      // +0x124
    char m_musicFile[0x104];    // +0x228
    char m_dir[0x104];          // +0x32c
    s_SNDS_BufferFormat m_fmt;  // +0x430
    char m_root[0x104];         // +0x43c
    int _540[13];
    ulong m_pct;                // +0x574
    int _578[7];
};

struct s_SNDS_RestartData {
    ulong m_voices;             // +0x00
    int m_env;                  // +0x04
    int m_08;                   // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_10;                 // +0x10
    s_SNDS_BufferFormat m_fmt;  // +0x14
};

struct s_SNDS_SoundCapability { // 0x20 bytes
    ulong m_eax;                // +0x00
    ulong m_minRate;            // +0x04
    ulong m_maxRate;            // +0x08
    ulong m_hwAll;              // +0x0c
    ulong m_hw3d;               // +0x10
    ulong m_speakers;           // +0x14
    ulong m_18;                 // +0x18
    ulong m_hwMem;              // +0x1c
};

struct s_SNDS_SoundCapabilityExt { // 0x84 bytes
    char m_play[0x40];          // +0x00
    char m_capture[0x40];       // +0x40
    ulong m_80;                 // +0x80
};

struct s_SNDctx {
    GUID *m_guid;               // +0x00
    int m_capture;              // +0x04
};

struct s_SNDbuf {
    ulong m_flags;              // +0x00
    IDirectSoundBuffer *m_04;   // +0x04
    IDirectSoundBuffer *m_ds;   // +0x08
    int _0c[15];
    void *m_file;               // +0x48
    int _4c[6];
};

struct s_SNDplayer;
struct s_SNDapp;
struct s_SNDmusic;
struct s_SNDmusicOut;
struct s_SNDCfile;
struct s_SNDdef;
struct s_SNDgroup;
struct s_SNDmusicFile;
struct s_WTab;
struct s_SNDwake;
struct s_SNDcbInfo;
typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDvoice {             // 0x114 bytes
    int _00[2];
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    int _10[18];
    s_SNDapp *m_app;            // +0x58
    int _5c[11];
    s_SNDbuf m_buf;             // +0x88
    int _ec[10];
};

struct s_SNDcapture {
    int _00[3];
    ulong m_flags;              // +0x0c
    int _10[30];
    s_SNDbuf m_buf;             // +0x88
};

struct s_SNDS_PlayerInit {
    int m_00;                   // +0x00
    ulong m_flags;              // +0x04
    void *m_cb;                 // +0x08
    s_SNDwake *m_wake;          // +0x0c
};

struct s_SNDS_DebugInfo {
    ulong m_00, m_04, m_08;     // +0x00
    ulong _0c[22];
};

extern HANDLE g_110cb9f0;
extern s_SNDS_InitData g_10ff8180;
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff8184 (*(ulong *)((char *)&g_10ff8180 + 0x4)) // voices
#define g_10ff8188 (*(int *)((char *)&g_10ff8180 + 0x8)) // EAX environment
#define g_10ff818c (*(int *)((char *)&g_10ff8180 + 0xc)) // no sound
#define g_10ff8190 (*(int *)((char *)&g_10ff8180 + 0x10))
#define g_10ff8194 (*(ulong *)((char *)&g_10ff8180 + 0x14))
#define g_10ff8198 (*(ulong *)((char *)&g_10ff8180 + 0x18))
extern int g_10ff8a6c;          // initialised
extern int g_10ff8a70;          // capabilities tested
extern int g_10ff8178;          // music on
extern void *g_10ff809c;
#define g_10ff809c (*(s_WTab **)&g_10ff809c) // players
extern s_WTab *g_10ff876c;      // files
extern s_WTab *g_10ff8a60;      // musics
extern ulong g_10ff8714;        // music player
extern ulong g_10ff7e98;
extern ulong g_10ff89c8;
extern ulong g_10ff89c4;        // max sound id
extern s_SNDdef **g_10ff7e9c;
extern s_SNDgroup **g_10ff80d8;
extern ulong g_10ff8788;
extern s_SNDvoice *g_10ff8794;
extern ulong g_10ff80e4;
extern ulong g_10ff7ea0;
extern ulong g_10ff7db4;
extern ulong g_10ff7db8;
extern float g_10ff80dc;
extern float g_10ff8174;
extern ulong g_10ff8784;
extern ulong g_10ff80e8;
extern ulong g_10ff8798;
extern int g_10ff80b0[10];
extern int g_10ff8768;          // length of the sound root
extern char g_10ff7f98[];       // sound directory
extern int g_10ff878c;
extern int g_10ff80ec;
extern s_SNDmusicFile *g_10ff8770;
extern s_WTab *g_10ff8774;
extern ulong g_10ff80a0;
extern ulong g_10ff80a4;
extern int g_10ff80a8;
extern ulong g_10ff80ac;        // speakers found
#define g_10ff86f0 (*(ulong *)((char *)&g_10ff8180 + 0x570)) // speakers wanted
extern ulong g_10ff80e0;
extern ulong g_10ff8780;
extern ulong g_10ff8758;
extern float g_10ff8760;
extern float g_10181804[5];
extern float g_10181834[4];
extern IDirectSound *g_10ff8764;
extern IDirectSoundCapture *g_10ff8718;
extern struct s_SNDbuf g_10ff8a18;
#define g_10ff8a1c (*(IUnknown **)((char *)&g_10ff8a18 + 0x4))
#define g_10ff8a28 (*(IUnknown **)((char *)&g_10ff8a18 + 0x10))
#define g_10ff8a2c (*(IUnknown **)((char *)&g_10ff8a18 + 0x14))
extern unsigned long g_10ff8a68;
#define g_10ff8a68 (*(int *)&g_10ff8a68) // EAX version
extern HMIXER g_10ff875c;
extern s_SNDS_SoundCapability g_10ff8738;
extern s_SNDS_SoundCapabilityExt g_10ff80f0;
extern s_SNDbuf g_10ff89d0;
extern s_SNDcapture g_10ff88b0;
extern const GUID g_101610d8;   // DSDEVID_DefaultCapture
extern const GUID g_101610e8;   // DSDEVID_DefaultPlayback
extern "C" HRESULT WINAPI GetDeviceID(const GUID *src, GUID *dst);

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_100e8a60(char *fmt, ...); // 0x100e8a60
void LOG_10130670(void *p, ulong n); // 0x10130670
int LOG_101105f0(); // 0x101105f0
int LOG_10110620(); // 0x10110620
int SNDC_SampleClose(void *h); // 0x101107c0
int LOG_101109b0(ulong id, s_SNDplayer *p); // 0x101109b0
int LOG_10110b10(ulong id, s_SNDCfile *f); // 0x10110b10
void LOG_10110b50(s_SNDplayer *p, s_SNDapp *app); // 0x10110b50
int LOG_10110c90(char *name, s_SNDmusicFile **out, s_SNDdef **defs, ulong n); // 0x10110c90
int LOG_10111490(char *name); // 0x10111490
void LOG_101116e0(s_SNDdef **d, ulong nd, s_SNDgroup **g, ulong ng); // 0x101116e0
void LOG_10111b20(s_SNDgroup **g, ulong n, ulong pct); // 0x10111b20
int LOG_10111bb0(s_SNDS_InitData *data, s_SNDdef ***defs, ulong *nd, s_SNDgroup ***g, ulong *ng); // 0x10111bb0
void LOG_101139c0(); // 0x101139c0
int LOG_10114870(s_SNDbuf *b); // 0x10114870
int LOG_101148e0(HWND hwnd, s_SNDS_BufferFormat *fmt); // 0x101148e0
int LOG_10115240(s_SNDS_BufferFormat *fmt, int env); // 0x10115240
int LOG_10118700(s_SNDplayer *p); // 0x10118700
int LOG_10118af0(s_SNDplayer *p); // 0x10118af0
int LOG_101196c0(ulong id, int *p); // 0x101196c0
int LOG_10119700(ulong fl, s_SNDmusic *m, ulong idx, s_SNDmusicOut *out); // 0x10119700
BOOL CALLBACK LOG_10119980(GUID *guid, const char *desc, const char *mod, s_SNDctx *ctx); // 0x10119980
HRESULT LOG_101199f0(); // 0x101199f0
unsigned short *WTXT_Get(ulong id); // 0x10127f30
ulong LOG_1012efe0(const char *s); // 0x1012efe0
ulong LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_10130830(float *v, char *s); // 0x10130830
int LOG_10130d00(char *d, unsigned short *s); // 0x10130d00
ulong LOG_10130d40(); // 0x10130d40
s_WTab *LOG_10130f00(void *release, ulong n); // 0x10130f00
ulong LOG_10130f20(s_WTab *t, int all, int wait); // 0x10130f20
unsigned int LOG_10130f40(int id, ...); // 0x10130f40
int LOG_10130dd0(s_WTab *t, ulong id, void *out); // 0x10130dd0
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
ulong LOG_10130ed0(s_WTab *t, ulong **ids, ulong *n); // 0x10130ed0
ulong LOG_10130ef0(ulong *ids); // 0x10130ef0
int SNDS_Player_Create(s_SNDS_PlayerInit *init, int def, ulong *out); // 0x1011ae30
int SNDS_Player_Stop(ulong id); // 0x1011af60
void SNDS_Debug_GetInfo(s_SNDS_DebugInfo *d, int fl); // 0x1011bdd0

int SNDS_TestSoundCapabilities(HWND hwnd, s_SNDS_SoundCapability *cap, s_SNDS_SoundCapabilityExt *ext);

static __forceinline void SND_ReleaseDS()
{
    if (g_10ff8a68)
        LOG_10114870(&g_10ff89d0);
    g_10ff8718->Release();
    g_10ff8a2c->Release();
    g_10ff8a1c->Release();
    g_10ff8a28->Release();
    g_10ff8764->Release();
}

// sound root + "\" and the sound directory
static __forceinline void SND_SetDirs(s_SNDS_InitData *data)
{
    g_10ff8768 = LOG_1012efe0(g_10ff8180.m_root);
    if (g_10ff8768 && g_10ff8180.m_root[g_10ff8768 - 1] != '\\')
        g_10ff8180.m_root[g_10ff8768++] = '\\';
    g_10ff878c = LOG_101306a0(g_10ff7f98, g_10ff8180.m_root);
    g_10ff80ec = LOG_101306a0(g_10ff7f98 + g_10ff878c, data->m_dir) + g_10ff878c;
    if (g_10ff80ec && g_10ff7f98[g_10ff80ec - 1] != '\\')
        g_10ff7f98[g_10ff80ec++] = '\\';
}

static __forceinline void SND_PickSpeakers(ulong x)
{
    switch (DSSPEAKER_CONFIG(x)) {
    case DSSPEAKER_HEADPHONE: g_10ff86f0 = 1; break;
    case DSSPEAKER_QUAD: g_10ff86f0 = 3; break;
    case DSSPEAKER_STEREO: g_10ff86f0 = 2; break;
    case 6: g_10ff86f0 = 4; break;
    }
}

// opens the profiling section that LOG_10130f40(id) closes; both are empty and were folded to one address
void LOG_10130f40_a(int id, char *name); // 0x10130f40

static __forceinline int SND_ApplySpeakers(ulong n)
{
    ulong cfg;
    switch (n) {
    case 1: cfg = DSSPEAKER_HEADPHONE; break;
    case 3: cfg = DSSPEAKER_QUAD; break;
    case 2: cfg = DSSPEAKER_STEREO; break;
    case 4: cfg = 6; break;
    default: return 0;
    }
    if (g_10ff8764->SetSpeakerConfig(cfg) < 0)
        return 0;
    return 1;
}

// FUNCTION: LOGS 0x10119f30
int SNDS_Init(s_SNDS_InitData *data)
{
    g_10ff7ea0 = data->m_key - 0x4128743;
    if (g_10ff8a6c) {
        LG(1, "!SNDS_Init: SoundSystem has been already initialized");
        return 0;
    }
    DWORD spk;
    float v;
    char buf[20];
    for (unsigned int i = 1; i < 5; i++) {
        LOG_10130d00(buf, WTXT_Get(i + 0x1b4d));
        if (!LOG_10130830(&v, buf))
            g_10181834[i - 1] = v;
    }
    if (!g_10ff8a70) {
        s_SNDS_SoundCapability cap;
        SNDS_TestSoundCapabilities(data->m_hwnd, &cap, 0);
    }
    if (data->m_off) {
        memcpy(&g_10ff8180, data, sizeof(s_SNDS_InitData));
        g_10ff809c = LOG_10130f00(LOG_101109b0, 0);
        if (!g_10ff809c)
            goto fail;
        if (!LOG_101105f0()) {
            LG(1, "!SNDS_Init: SNDC_Init failed");
            goto fail;
        }
        SND_SetDirs(data);
        if (!LOG_10111bb0(data, &g_10ff7e9c, &g_10ff89c4, &g_10ff80d8, &g_10ff8788)) {
            LG(1, "!SNDS_Init: can't load sound data");
            goto fail;
        }
        g_10ff8a6c = 1;
        return 1;
    }
    if (!data || !data->m_20 || !data->m_root)
        return 0;
    g_10ff7db8 = (ulong)-1;
    g_10ff7db4 = (ulong)-1;
    g_10ff80dc = 0.0f;
    g_10ff8174 = 1.0f;
    g_10ff7e98 = 0;
    memcpy(&g_10ff8180, data, sizeof(s_SNDS_InitData));
    g_10ff8794 = 0;
    g_10ff8784 = 0;
    g_10ff89c8 = 1;
    g_10ff809c = 0;
    g_10ff876c = 0;
    g_10ff80e8 = 0;
    g_10ff8798 = 1;
    LOG_10130670(&g_10ff89d0, 0x48);
    LOG_10130670(g_10ff80b0, sizeof(g_10ff80b0));
    LOG_10130f40_a(0x77880000, "SNDS");
    if (!LOG_101148e0(data->m_hwnd, &data->m_fmt))
        return 0;
    if (!LOG_101105f0()) {
        LG(1, "!SNDS_Init: SNDC_Init failed");
        goto fail;
    }
    {
        g_10ff80ac = 2;
        if (g_10ff8764->GetSpeakerConfig(&spk) >= 0) {
            switch (DSSPEAKER_CONFIG(spk)) {
            case DSSPEAKER_HEADPHONE: g_10ff80ac = 1; break;
            case DSSPEAKER_QUAD: g_10ff80ac = 3; break;
            case DSSPEAKER_STEREO: g_10ff80ac = 2; break;
            case 6: g_10ff80ac = 4; break;
            }
        }
        if (!g_10ff86f0) {
            if (g_10ff8764->GetSpeakerConfig(&spk) >= 0)
                SND_PickSpeakers(spk);
        } else {
            if (!SND_ApplySpeakers(g_10ff86f0) && g_10ff8764->GetSpeakerConfig(&spk) >= 0)
                SND_PickSpeakers(spk);
        }
        g_10ff8760 = g_10181804[2];
        g_10ff8758 = 2;
        if (g_10ff86f0 > 0 && g_10ff86f0 <= 4) {
            g_10ff8758 = g_10ff86f0;
            g_10ff8760 = g_10181804[g_10ff86f0];
        }
    }
    if (data->m_env && !data->m_10 && g_10ff8738.m_eax) {
        g_10ff8a68 = LOG_10115240(&data->m_fmt, data->m_env);
        if (!g_10ff8a68) {
            LG(1, "!SNDS_Init: can't initialize EAX");
            goto fail;
        }
        g_10ff876c = LOG_10130f00(LOG_10110b10, 0);
        if (!g_10ff876c)
            goto fail;
        if (!LOG_10111490(data->m_envFile)) {
            LG(1, "!SNDS_Init: load sound environment data");
            goto fail;
        }
    } else
        g_10ff8188 = 0;
    g_10ff8794 = (s_SNDvoice *)HeapAlloc(g_110cb9f0, 0, data->m_voices * sizeof(s_SNDvoice));
    if (!g_10ff8794)
        goto fail;
    LOG_10130670(g_10ff8794, data->m_voices * sizeof(s_SNDvoice));
    g_10ff809c = LOG_10130f00(LOG_101109b0, 0);
    if (!g_10ff809c)
        goto fail;
    SND_SetDirs(data);
    if (!LOG_10111bb0(data, &g_10ff7e9c, &g_10ff89c4, &g_10ff80d8, &g_10ff8788)) {
        LG(1, "!SNDS_Init: can't load sound data");
        goto fail;
    }
    LOG_10111b20(g_10ff80d8, g_10ff8788 + 1, data->m_pct);
    g_10ff8178 = 0;
    if (data->m_musicFile[0]) {
        if (!LOG_10110c90(data->m_musicFile, &g_10ff8770, g_10ff7e9c, g_10ff89c4)) {
            LG(1, "!SNDS_Init: can't load music data file");
            LOG_101116e0(g_10ff7e9c, g_10ff89c4, g_10ff80d8, g_10ff8788);
            goto fail;
        }
        g_10ff8178 = 1;
    }
    g_10ff80e4 = data->m_voices;
    g_10ff80a4 = 0;
    g_10ff80a8 = 0;
    g_10ff80e0 = LOG_10130d40();
    g_10ff8780 = g_10ff80e0;
    g_10ff8a6c = 1;
    if (g_10ff8178) {
        s_SNDS_PlayerInit init;
        LOG_10130670(&init, sizeof(init));
        init.m_cb = (void *)LOG_10119700;
        init.m_00 = 8;
        init.m_flags = 0x40000000;
        if (!SNDS_Player_Create(&init, 0, &g_10ff8714)) {
            g_10ff8a6c = 0;
            goto fail;
        }
        g_10ff8a60 = LOG_10130f00(LOG_101196c0, 0);
        if (!g_10ff8a60) {
            g_10ff8a6c = 0;
            goto fail;
        }
    }
    LOG_101139c0();
    {
        s_SNDS_DebugInfo di;
        SNDS_Debug_GetInfo(&di, 0);
        ulong n;
        if (di.m_08 > 2 && !g_10ff8190) {
            n = di.m_08 - 1;
            if (g_10ff8188)
                n--;
            if (n > g_10ff8184)
                n = g_10ff8184;
        } else
            n = 0;
        g_10ff80a0 = n;
    }
    return 1;

fail:
    if (g_10ff809c)
        LOG_10130f20(g_10ff809c, 1, 0);
    if (g_10ff876c)
        LOG_10130f20(g_10ff876c, 1, 0);
    if (g_10ff8794) {
        HeapFree(g_110cb9f0, 0, g_10ff8794);
        g_10ff8794 = 0;
    }
    SND_ReleaseDS();
    LOG_10130f40(0x77880000);
    return 0;
}

// FUNCTION: LOGS 0x10119a10
int SNDS_TestSoundCapabilities(HWND hwnd, s_SNDS_SoundCapability *cap, s_SNDS_SoundCapabilityExt *ext)
{
    if (g_10ff8a70) {
        *cap = g_10ff8738;
        if (ext)
            *ext = g_10ff80f0;
        return 1;
    }
    LOG_10130670(&g_10ff80f0, sizeof(g_10ff80f0));
    if (g_10ff8a6c)
        return 0;
    {
        GUID dev;
        GUID id;
        s_SNDctx ctx;
        ctx.m_guid = &dev;
        id = g_101610e8;
        if (GetDeviceID(&id, &dev) >= 0) {
            ctx.m_capture = 0;
            DirectSoundEnumerateA((LPDSENUMCALLBACKA)LOG_10119980, &ctx);
        }
        id = g_101610d8;
        if (GetDeviceID(&id, &dev) >= 0) {
            ctx.m_capture = 1;
            DirectSoundCaptureEnumerateA((LPDSENUMCALLBACKA)LOG_10119980, &ctx);
        }
    }
    g_10ff7e98 = 0;
    g_10ff8188 = -1;
    g_10ff818c = 0;
    g_10ff8180.m_hwnd = hwnd;
    g_10ff8180.m_fmt.m_bits = 16;
    g_10ff8180.m_fmt.m_chans = 2;
    g_10ff8180.m_fmt.m_rate = 22050;
    g_10ff8794 = 0;
    g_10ff8784 = 0;
    g_10ff89c8 = 1;
    g_10ff809c = 0;
    g_10ff876c = 0;
    LOG_10130670(&g_10ff88b0, 0x48);
    LOG_10130670(&g_10ff89d0, 0x48);
    if (!LOG_101148e0(g_10ff8180.m_hwnd, &g_10ff8180.m_fmt))
        return 0;
    cap->m_eax = LOG_10115240(&g_10ff8180.m_fmt, -1);
    LOG_100e8a60("SNDS_TestSoundCapabilities: detected EAX version: %d", cap->m_eax);
    DSCAPS c;
    c.dwSize = sizeof(c);
    if (g_10ff8764->GetCaps(&c) < 0) {
        SND_ReleaseDS();
        return 0;
    }
    LOG_100e8a60("Playback driver name\t\t\t: %s", g_10ff80f0.m_play);
    LOG_100e8a60("Capture driver name\t\t\t: %s", g_10ff80f0.m_play);
    LOG_100e8a60("dwFlags\t\t\t\t\t: 0x%08x", c.dwFlags);
    LOG_100e8a60("dwFreeHw3DAllBuffers\t\t\t: %d", c.dwFreeHw3DAllBuffers);
    LOG_100e8a60("dwFreeHw3DStaticBuffers\t\t\t: %d", c.dwFreeHw3DStaticBuffers);
    LOG_100e8a60("dwFreeHw3DStreamingBuffers\t\t: %d", c.dwFreeHw3DStreamingBuffers);
    LOG_100e8a60("dwFreeHwMemBytes\t\t\t: %d", c.dwFreeHwMemBytes);
    LOG_100e8a60("dwFreeHwMixingAllBuffers\t\t: %d", c.dwFreeHwMixingAllBuffers);
    LOG_100e8a60("dwFreeHwMixingStaticBuffers\t\t: %d", c.dwFreeHwMixingStaticBuffers);
    LOG_100e8a60("dwFreeHwMixingStreamingBuffers\t\t: %d", c.dwFreeHwMixingStreamingBuffers);
    LOG_100e8a60("dwMaxContigFreeHwMemBytes\t\t: %d", c.dwMaxContigFreeHwMemBytes);
    LOG_100e8a60("dwMaxHw3DAllBuffers\t\t\t: %d", c.dwMaxHw3DAllBuffers);
    LOG_100e8a60("dwMaxHw3DStaticBuffers\t\t\t: %d", c.dwMaxHw3DStaticBuffers);
    LOG_100e8a60("dwMaxHw3DStreamingBuffers\t\t: %d", c.dwMaxHw3DStreamingBuffers);
    LOG_100e8a60("dwMaxHwMixingAllBuffers\t\t\t: %d", c.dwMaxHwMixingAllBuffers);
    LOG_100e8a60("dwMaxHwMixingStaticBuffers\t\t: %d", c.dwMaxHwMixingStaticBuffers);
    LOG_100e8a60("dwMaxHwMixingStreamingBuffers\t\t: %d", c.dwMaxHwMixingStreamingBuffers);
    LOG_100e8a60("dwMaxSecondarySampleRate\t\t: %d", c.dwMaxSecondarySampleRate);
    LOG_100e8a60("dwMinSecondarySampleRate\t\t: %d", c.dwMinSecondarySampleRate);
    LOG_100e8a60("dwPlayCpuOverheadSwBuffers\t\t: %d", c.dwPlayCpuOverheadSwBuffers);
    LOG_100e8a60("dwPrimaryBuffers\t\t\t: %d", c.dwPrimaryBuffers);
    LOG_100e8a60("dwTotalHwMemBytes\t\t\t: %d", c.dwTotalHwMemBytes);
    LOG_100e8a60("dwUnlockTransferRateHwBuffers\t\t: %d", c.dwUnlockTransferRateHwBuffers);
    LOG_100e8a60("dwReserved1\t\t\t\t: %d", c.dwReserved1);
    LOG_100e8a60("dwReserved2\t\t\t\t: %d", c.dwReserved2);
    LOG_101199f0();
    cap->m_maxRate = c.dwMaxSecondarySampleRate;
    cap->m_minRate = c.dwMinSecondarySampleRate;
    cap->m_hwMem = c.dwTotalHwMemBytes;
    cap->m_hwAll = c.dwMaxHwMixingAllBuffers;
    cap->m_hw3d = c.dwMaxHw3DAllBuffers;
    cap->m_speakers = 2;
    {
        DWORD spk;
        if (g_10ff8764->GetSpeakerConfig(&spk) >= 0) {
            switch (DSSPEAKER_CONFIG(spk)) {
            case DSSPEAKER_HEADPHONE: cap->m_speakers = 1; break;
            case DSSPEAKER_QUAD: cap->m_speakers = 3; break;
            case DSSPEAKER_STEREO: cap->m_speakers = 2; break;
            case 6: cap->m_speakers = 4; break;
            }
        }
    }
    SND_ReleaseDS();
    g_10ff8a70 = 1;
    g_10ff8738 = *cap;
    return 1;
}

static __forceinline int SND_SetSpeakers(ulong n)
{
    ulong cfg;
    switch (n) {
    case 1: cfg = DSSPEAKER_HEADPHONE; break;
    case 3: cfg = DSSPEAKER_QUAD; break;
    case 2: cfg = DSSPEAKER_STEREO; break;
    case 4: cfg = 6; break;
    default: return 0;
    }
    if (g_10ff8764->SetSpeakerConfig(cfg) < 0)
        return 0;
    g_10ff8758 = n;
    g_10ff8760 = g_10181804[n];
    return 1;
}

static __forceinline void SND_ReleaseCapture()
{
    if (g_10ff88b0.m_flags & 0x20) {
        LOG_10114870(&g_10ff88b0.m_buf);
        g_10ff88b0.m_flags = 0;
    }
}

static __forceinline void SND_FreeVoiceBuffers()
{
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if (g_10ff8794[i].m_flags & 0x20) {
            LOG_10114870(&g_10ff8794[i].m_buf);
            g_10ff8794[i].m_flags = 0;
        }
    }
}

static __forceinline void SND_StopVoice(s_SNDvoice *v)
{
    if (v->m_flags & 0x10) {
        if (v->m_flags & 8)
            v->m_buf.m_ds->Stop();
        if (v->m_flags & 0x80) {
            SNDC_SampleClose(v->m_buf.m_file);
            if (v->m_flags & 0x20)
                LOG_10114870(&v->m_buf);
            v->m_flags &= ~0xa0;
        }
        v->m_flags &= 0x20;
        s_SNDplayer *p = v->m_player;
        v->m_player = 0;
        LOG_10110b50(p, v->m_app);
    } else {
        v->m_flags &= 0x20;
        v->m_player = 0;
    }
}

// FUNCTION: LOGS 0x1011ab10
int SNDS_Exit()
{
    if (!g_10ff8a6c)
        return 1;
    if (g_10ff818c) {
        if (g_10ff809c)
            LOG_10130f20(g_10ff809c, 1, 0);
        LOG_101116e0(g_10ff7e9c, g_10ff89c4, g_10ff80d8, g_10ff8788);
        LOG_10110620();
        g_10ff8a6c = 0;
        return 1;
    }
    if (g_10ff8178) {
        ulong id = g_10ff8714;
        SNDS_Player_Stop(id);
        LG(3, "SNDS_Player_Destroy");
        LOG_10130e30(g_10ff809c, id);
        LOG_10130f20(g_10ff8a60, 1, 0);
    }
    for (ulong i = 0; i < g_10ff80e4; i++) {
        if (g_10ff8794[i].m_flags & 0x10)
            SND_StopVoice(&g_10ff8794[i]);
    }
    if (g_10ff809c)
        LOG_10130f20(g_10ff809c, 1, 0);
    if (g_10ff876c)
        LOG_10130f20(g_10ff876c, 1, 0);
    SND_ReleaseCapture();
    SND_FreeVoiceBuffers();
    LOG_101116e0(g_10ff7e9c, g_10ff89c4, g_10ff80d8, g_10ff8788);
    if (g_10ff8178) {
        LOG_10130f20((s_WTab *)g_10ff8770, 1, 0);
        LOG_10130f20(g_10ff8774, 1, 0);
    }
    SND_SetSpeakers(g_10ff80ac);
    if (g_10ff8a68)
        LOG_10114870(&g_10ff89d0);
    g_10ff8718->Release();
    g_10ff8a2c->Release();
    g_10ff8a1c->Release();
    g_10ff8a28->Release();
    g_10ff8764->Release();
    if (g_10ff8794) {
        HeapFree(g_110cb9f0, 0, g_10ff8794);
        g_10ff8794 = 0;
    }
    LOG_10110620();
    mixerClose(g_10ff875c);
    LOG_10130f40(0x77880000);
    g_10ff8a6c = 0;
    return 1;
}

static __forceinline void SND_DestroyAllPlayers()
{
    ulong *ids;
    s_SNDplayer *p;
    ulong n;
    if (!LOG_10130ed0(g_10ff809c, &ids, &n) && n) {
        for (ulong i = 0; i < n; i++) {
            if (LOG_10130dd0(g_10ff809c, ids[i], &p))
                return;
            LOG_10118af0(p);
            LOG_10118700(p);
            LOG_10130e30(g_10ff809c, ids[i]);
        }
        LOG_10130ef0(ids);
    }
}

// FUNCTION: LOGS 0x1011a750
int SNDS_Restart(s_SNDS_RestartData *rd)
{
    if (!g_10ff8a6c)
        return 0;
    if (g_10ff818c)
        return 1;
    if (!g_10ff8a70) {
        s_SNDS_SoundCapability cap;
        SNDS_TestSoundCapabilities(g_10ff8180.m_hwnd, &cap, 0);
    }
    g_10ff8a6c = 0;
    SND_DestroyAllPlayers();
    SND_ReleaseCapture();
    SND_FreeVoiceBuffers();
    if (g_10ff8794)
        HeapFree(g_110cb9f0, 0, g_10ff8794);
    g_10ff8794 = 0;
    SND_ReleaseDS();
    if (!LOG_101148e0(g_10ff8180.m_hwnd, &rd->m_fmt))
        return 0;
    if (rd->m_env && !rd->m_08 && g_10ff8738.m_eax) {
        g_10ff8a68 = LOG_10115240(&rd->m_fmt, rd->m_env);
        if (!g_10ff876c) {
            g_10ff876c = LOG_10130f00(LOG_10110b10, 0);
            if (g_10ff876c) {
                if (!LOG_10111490(g_10ff8180.m_envFile)) {
                    LG(1, "!SNDS_Init: load sound environment data");
                    return 0;
                }
            } else
                return 0;
        }
    } else
        g_10ff8a68 = 0;
    g_10ff8794 = (s_SNDvoice *)HeapAlloc(g_110cb9f0, 0, rd->m_voices * sizeof(s_SNDvoice));
    if (!g_10ff8794)
        return 0;
    LOG_10130670(g_10ff8794, rd->m_voices * sizeof(s_SNDvoice));
    g_10ff8184 = rd->m_voices;
    g_10ff8188 = g_10ff8a68;
    g_10ff8190 = rd->m_08;
    g_10ff8194 = rd->m_0c;
    g_10ff8180.m_fmt = rd->m_fmt;
    g_10ff8198 = rd->m_10;
    g_10ff80e4 = rd->m_voices;
    g_10ff8a6c = 1;
    return 1;
}
