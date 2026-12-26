// logs.dll: SNDS direct sound buffer creation and 3D update.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130d40(); // 0x10130d40
int LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
float LOG_10130f60(float f); // 0x10130f60
float LOG_10130fc0(float f); // 0x10130fc0
float LOG_10130ff0(float f); // 0x10130ff0

struct s_SNDcbInfo {
    float m_x;                  // +0x00
    float m_y;                  // +0x04
    float m_z;                  // +0x08
    float m_dist;               // +0x0c
    int _10[7];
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
};

struct s_DSBUFFERDESC {
    DWORD m_size;
    DWORD m_flags;
    DWORD m_bytes;
    DWORD m_res;
    WAVEFORMATEX *m_wf;
    GUID m_guid;
};

extern IDirectSound *g_10ff8764;
extern float g_10ff8760;
extern int g_10ff80a8;
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff8190 (*(int *)((char *)&g_10ff8180 + 0x10))
#define g_10ff86ec (*(int *)((char *)&g_10ff8180 + 0x56c))
extern struct s_SNDS_SoundCapability g_10ff8738;
#define g_10ff8748 (*(ulong *)((char *)&g_10ff8738 + 0x10))
extern struct _GUID const g_10161020;
extern int g_101610b0[10];
#define g_101610c8 (*(const GUID *)&g_101610b0[6])

// FUNCTION: LOGS 0x10114500
int LOG_10114500(s_SNDbuf *b, int *fmt, ulong size, int a, ulong fl, int c, ulong snd)
{
    s_DSBUFFERDESC desc;
    WAVEFORMATEX wf;
    IDirectSoundBuffer *ds = 0;
    IDirectSoundBuffer *buf8 = 0;
    IUnknown *d3 = 0;
    IUnknown *prop = 0;
    HRESULT r;
    ulong loc;
    LOG_10130670(&desc, 0x24);
    WAVEFORMATEX *f = (WAVEFORMATEX *)fmt;
    wf.nAvgBytesPerSec = f->nAvgBytesPerSec;
    wf.cbSize = 0;
    wf.nBlockAlign = f->nBlockAlign;
    wf.nSamplesPerSec = f->nSamplesPerSec;
    wf.nChannels = f->nChannels;
    wf.wBitsPerSample = f->wBitsPerSample;
    wf.wFormatTag = f->wFormatTag;
    desc.m_size = 0x24;
    desc.m_bytes = size;
    desc.m_wf = &wf;
    if (fl) {
        desc.m_flags = 0xb0;
    } else {
        desc.m_flags = 0xe0;
        if (wf.nSamplesPerSec > 0xac44) {
            COM_message("2D Buffer with frequency above 44100");
            return 0;
        }
    }
    if (!a && (g_10ff8748 <= 1 || g_10ff8190)) {
        loc = 8;
        desc.m_flags |= loc;
        r = g_10ff8764->CreateSoundBuffer((DSBUFFERDESC *)&desc, &ds, 0);
    } else {
        desc.m_flags |= 4;
        loc = 4;
        r = g_10ff8764->CreateSoundBuffer((DSBUFFERDESC *)&desc, &ds, 0);
        if (r < 0 && !a) {
            LG(3, "SNDS_iHAL_CreateSoundBuffer: Failed to create HW buffer, trying SW...");
            desc.m_flags = (desc.m_flags & ~4) | 8;
            loc = 8;
            r = g_10ff8764->CreateSoundBuffer((DSBUFFERDESC *)&desc, &ds, 0);
        }
    }
    if (r < 0) {
        char msg[100];
        LOG_101307d0(msg, "!SNDS_iHAL_CreateSoundBuffer: Failed to create Direct Sound buffer ( %d ), error = %x", snd, r);
        LG(1, msg);
        return 0;
    }
    if (ds->QueryInterface(g_101610c8, (void **)&buf8) < 0) {
        LG(1, "!SNDS_iHAL_CreateSoundBuffer: Failed to query for DirectSound8 buffer interface");
        goto fail;
    }
    if (a) {
        if (buf8->QueryInterface(IID_IDirectSound3DBuffer, (void **)&d3) < 0) {
            LG(1, "!SNDS_iHAL_CreateSoundBuffer: Failed to query for 3D Interface on Direct Sound buffer");
            goto fail;
        }
        if (d3->QueryInterface(g_10161020, (void **)&prop) < 0) {
            LG(1, "!SNDS_iHAL_CreateSoundBuffer: Failed to get Property Set Interface");
            goto fail;
        }
    } else if (fl) {
        if (buf8->QueryInterface(IID_IDirectSound3DBuffer, (void **)&d3) < 0) {
            LG(1, "!SNDS_iHAL_CreateSoundBuffer: Failed to query for 3D Interface on Direct Sound buffer");
            goto fail;
        }
    }
    LOG_10130670(b, 0x48);
    b->m_04 = ds;
    b->m_ds = buf8;
    b->m_0c[0] = d3;
    b->m_0c[2] = prop;
    b->m_0c[3] = 0;
    b->m_0c[1] = 0;
    b->m_flags = loc;
    b->m_time = LOG_10130d40();
    b->m_plays = 1;
    if (d3)
        b->m_flags |= 1;
    return 1;
fail:
    if (d3)
        d3->Release();
    if (buf8)
        buf8->Release();
    if (ds)
        ds->Release();
    return 0;
}

static inline float SND_Curve(s_SNDbuf *b, float v)
{
    if (v != 0.0f) {
        int neg = 0;
        if (v < 0.0f) {
            v *= -1.0f;
            neg = 1;
        }
        float t = v + 1.0f;
        if (b->m_flags & 4)
            v = (t * t - 1.0f) * 0.0015625f;
        else
            v = (t * t - 1.0f) * 0.0015625f;
        if (neg)
            v *= -1.0f;
    }
    return v;
}

// STUB: LOGS 0x101149c0 logic complete; x87 stack slot use and dead flag test
int LOG_101149c0(s_SNDbuf *b, s_SNDcbInfo *info, ulong *vol)
{
    int v = 100;
    if (g_10ff86ec)
        info->m_x *= -1.0f;
    if (b->m_30 == info->m_x && b->m_34 == info->m_y && b->m_38 == info->m_z)
        return 1;
    float p3[3];
    p3[0] = SND_Curve(b, info->m_x);
    p3[1] = SND_Curve(b, info->m_y);
    p3[2] = SND_Curve(b, info->m_z);
    float len = LOG_10130f60(p3[2] * p3[2] + p3[1] * p3[1] + p3[0] * p3[0]);
    if (b->m_flags & 1) {
        HRESULT r = ((IDirectSound3DBuffer *)b->m_0c[0])->SetPosition(p3[0], LOG_10130ff0(p3[2]), p3[1], 0);
        b->m_30 = info->m_x;
        b->m_34 = info->m_y;
        b->m_38 = info->m_z;
        g_10ff80a8 = 1;
        if (r < 0)
            return 0;
    } else {
        int pan;
        if (len == 0.0f) {
            pan = 0;
        } else {
            pan = -10000 - (int)(LOG_10130fc0(p3[0] * -1.0f / len) * 0.318309873f * -20000.0f);
            if (len > g_10ff8760)
                v = 0;
            else
                v = 100 - (int)(len / g_10ff8760 * 100.0f);
        }
        int p = pan;
        if (g_10ff86ec)
            p = 100 - pan;
        if (b->m_2c != p) {
            if (b->m_ds->SetPan(p * 4000 / 100 - 2000) >= 0)
                b->m_2c = p;
        }
    }
    *vol = v;
    return 1;
}
