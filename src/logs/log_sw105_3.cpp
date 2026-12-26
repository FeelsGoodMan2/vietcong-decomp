// logs.dll: SNDS, per frame update of a playing voice: 3D callback, distance, fade, frequency and volume.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

typedef unsigned long ulong;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_10130670(void *p, ulong n); // 0x10130670
float LOG_10130f60(float f); // 0x10130f60
float LOG_10115600(float *v, float x, float n); // 0x10115600

// filled by the player's callback
struct s_SNDcbInfo {
    float m_x, m_y, m_z;        // +0x00  position relative to the listener
    float m_dist;               // +0x0c
    float m_occ;                // +0x10  occlusion 0..1
    float m_freq;               // +0x14  frequency factor
    float m_vol;                // +0x18  0..1
    float m_pan;                // +0x1c  -1..1
    void *m_buf;                // +0x20
    ulong m_size;               // +0x24
    int _28;
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
};

struct s_SNDplayer {
    ulong m_flags;              // +0x00
    ulong m_vol;                // +0x04
    int _08[13];
    t_SNDcb m_cb;               // +0x3c
};

struct s_SNDbuf {
    ulong m_flags;              // +0x00
    IDirectSoundBuffer *m_04;   // +0x04
    IDirectSoundBuffer *m_ds;   // +0x08
    IUnknown *m_0c;             // +0x0c  3D buffer
    int _10;
    IKsPropertySet *m_14;       // +0x14  EAX properties
    int _18[2];
    ulong m_snd;                // +0x20
    ulong m_24;                 // +0x24  volume set
    ulong m_28;                 // +0x28  frequency set
    int m_2c;                   // +0x2c  pan set
    int _30[3];
    float m_3c;                 // +0x3c  occlusion set
    int _40[3];
};

struct s_SNDvoice {
    int m_00;
    ulong m_snd;                // +0x04
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    int _10;
    ulong m_14;                 // +0x14  fade volume now
    ulong m_18;                 // +0x18  base frequency
    int _1c[2];
    ulong m_24;                 // +0x24  fade: end volume
    ulong m_28;                 // +0x28  fade: start volume
    ulong m_2c;                 // +0x2c  fade: end time
    ulong m_30;                 // +0x30  fade: start time
    int _34;
    ulong m_38;                 // +0x38
    int _3c;
    float m_dist;               // +0x40
    float m_44;                 // +0x44  distance scale
    int m_48;                   // +0x48  roll off curve
    int _4c[3];
    s_SNDapp *m_app;            // +0x58
    s_SNDcbInfo m_5c;           // +0x5c
    s_SNDbuf m_buf;             // +0x88
};

struct s_SNDdef {
    char *m_name;               // +0x00
    int _04[2];
    ulong m_flags;              // +0x0c
    int _10[6];
    float m_min;                // +0x28
    float m_max;                // +0x2c
    float m_30;                 // +0x30
};

struct s_SNDS_OptionsParams {
    int m_00;                   // +0x00
    ulong m_04;                 // +0x04  volume of players with flag 0x80000000
    ulong m_08;                 // +0x08  volume of players with flag 0x40000000
    ulong m_0c;                 // +0x0c  volume of players with flag 0x20000000
    int m_10;                   // +0x10  swap left and right
    ulong m_14;
    ulong m_18;
};

extern s_SNDdef **g_10ff7e9c;   // sounds
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff86dc (*(s_SNDS_OptionsParams *)((char *)&g_10ff8180 + 0x55c))
extern float g_10ff8174;
extern struct s_SNDS_SoundCapability g_10ff8738;
#define g_10ff873c (*(ulong *)((char *)&g_10ff8738 + 0x4)) // lowest frequency
#define g_10ff8740 (*(ulong *)((char *)&g_10ff8738 + 0x8)) // highest frequency
extern ulong g_10ff8a68;        // EAX version
extern float g_10181830[];
extern float g_10181848[];
extern const GUID g_10160fe0;

int LOG_101149c0(s_SNDbuf *b, s_SNDcbInfo *info, ulong *vol); // 0x101149c0

static __forceinline void BUF_SetEax(s_SNDbuf *b, ulong id, long val)
{
    if (b->m_0c && b->m_14)
        b->m_14->Set(g_10160fe0, id, 0, 0, &val, 4);
}

static __forceinline void BUF_SetOcclusion(s_SNDbuf *b, float f)
{
    if (b->m_3c != f) {
        if (g_10ff8a68 > 1 && (b->m_flags & 1)) {
            int e = (int)(f * -2500.0f);
            BUF_SetEax(b, 7, e * 2);
            BUF_SetEax(b, 9, e);
        }
        b->m_3c = f;
    }
}

static __forceinline void BUF_SetPan(s_SNDbuf *b, int pan)
{
    if (g_10ff86dc.m_10)
        pan = 100 - pan;
    if (b->m_2c != pan) {
        if (b->m_ds->SetPan(pan * 4000 / 100 - 2000) >= 0)
            b->m_2c = pan;
    }
}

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

static __forceinline void BUF_SetVolume(s_SNDbuf *b, ulong vol)
{
    if (b->m_24 != vol) {
        if (b->m_snd == 0x19b)
            b->m_snd = 0x19b;   // breakpoint line left in the original
        if (vol > 100) {
            LG(2, "SNDS_iHAL_SetVolume: Volume exceeded SNDS_MAXVOLUME");
            vol = 100;
        }
        if (b->m_ds->SetVolume((long)(vol * 5000 / 100) - 5000) >= 0)
            b->m_24 = vol;
    }
}

// FUNCTION: LOGS 0x10115680
int LOG_10115680(s_SNDvoice *v, ulong now, int *stop)
{
    ulong vol = 100;
    int loop = g_10ff7e9c[v->m_snd]->m_flags & 0x400;
    s_SNDcbInfo info = v->m_5c;
    ulong fl;

    if (v->m_38 & 0x80000000) {
        if ((v->m_38 & 0x40000002) == 0x40000002) {
            LOG_10130670(&info, sizeof(info));
            fl = 0;
            if (v->m_38 & 0x4000000)
                fl = 0x20;
            if (v->m_38 & 0x2000000)
                fl |= 8;
            if (fl)
                v->m_player->m_cb(fl, v->m_app->m_a, v->m_app->m_b, &info);
            else
                info.m_freq = 1.0f;
        } else {
            fl = 3;
            if (v->m_38 & 0x10000000) {
                fl = 7;
                v->m_38 &= ~0x10000000;
            }
            if (v->m_38 & 0x8000000)
                fl |= 4;
            if (v->m_38 & 0x4000000)
                fl |= 0x20;
            if (v->m_38 & 0x2000000)
                fl |= 8;
            if (!v->m_player->m_cb(fl, v->m_app->m_a, v->m_app->m_b, &info)) {
                *stop = 1;
                return 1;
            }
            v->m_dist = info.m_dist;
            s_SNDdef *&d = g_10ff7e9c[v->m_snd];
            int far_ = 0;
            if (d->m_flags & 1) {
                if (!(info.m_dist < d->m_max))
                    far_ = 1;
            } else {
                if (d->m_30 == 0.0f && g_10ff8174 * d->m_max < info.m_dist)
                    far_ = 1;
            }
            if (far_ && !loop) {
                *stop = 1;
                return 1;
            }
            float mn = d->m_min;
            if (info.m_dist <= mn) {
                info.m_x = 0;
                info.m_y = 0;
                info.m_z = 0;
                info.m_dist = 0;
            } else {
                if (d->m_30 != 0.0f && info.m_dist > d->m_30) {
                    float k = d->m_30 / info.m_dist;
                    info.m_dist = d->m_30;
                    info.m_x *= k;
                    info.m_y *= k;
                    info.m_z *= k;
                }
                float k = mn / info.m_dist;
                info.m_x -= info.m_x * k;
                info.m_y -= info.m_y * k;
                info.m_z -= info.m_z * k;
                if (v->m_48 == 2) {
                    info.m_x = LOG_10115600(g_10181830, info.m_x, g_10ff7e9c[v->m_snd]->m_max);
                    info.m_y = LOG_10115600(g_10181830, info.m_y, g_10ff7e9c[v->m_snd]->m_max);
                    info.m_z = LOG_10115600(g_10181830, info.m_z, g_10ff7e9c[v->m_snd]->m_max);
                }
                if (v->m_48 == 3) {
                    info.m_x = LOG_10115600(g_10181848, info.m_x, g_10ff7e9c[v->m_snd]->m_max);
                    info.m_y = LOG_10115600(g_10181848, info.m_y, g_10ff7e9c[v->m_snd]->m_max);
                    info.m_z = LOG_10115600(g_10181848, info.m_z, g_10ff7e9c[v->m_snd]->m_max);
                }
                info.m_x *= v->m_44;
                info.m_y *= v->m_44;
                info.m_z *= v->m_44;
                info.m_dist = LOG_10130f60(info.m_z * info.m_z + info.m_y * info.m_y + info.m_x * info.m_x);
            }
        }
        LOG_101149c0(&v->m_buf, &info, &vol);
        if (fl & 8) {
            vol = vol * (ulong)(info.m_vol * 100.0f) / 100;
            if (vol > 100)
                vol = 100;
        }
        if (fl & 4)
            BUF_SetOcclusion(&v->m_buf, info.m_occ);
    } else {
        fl = 8;
        if (v->m_38 & 0x4000000)
            fl = 0x28;
        if (v->m_38 & 0x1000000)
            fl |= 0x10;
        if (!v->m_player->m_cb(fl, v->m_app->m_a, v->m_app->m_b, &info)) {
            *stop = 1;
            return 1;
        }
        if (v->m_38 & 0x1000000)
            BUF_SetPan(&v->m_buf, (int)((info.m_pan + 1.0f) * 50.0f));
        vol = (ulong)(info.m_vol * 100.0f);
        if (vol > 100)
            vol = 100;
    }

    if (v->m_2c > now)
        v->m_14 = ((v->m_2c - now) * v->m_28 + (now - v->m_30) * v->m_24) / (v->m_2c - v->m_30);
    else
        v->m_14 = v->m_24;
    if (!v->m_14 && (!loop || (v->m_38 & 0x820))) {
        *stop = 1;
        return 1;
    }

    if (fl & 0x20)
        BUF_SetFrequency(&v->m_buf, (ulong)(v->m_18 * info.m_freq));

    vol = vol * v->m_14 / 100;
    vol = v->m_player->m_vol * vol / 100;
    if (v->m_player->m_flags & 0x40000000)
        vol = g_10ff86dc.m_08 * vol / 100;
    if (v->m_player->m_flags & 0x80000000)
        vol = g_10ff86dc.m_04 * vol / 100;
    if (v->m_player->m_flags & 0x20000000)
        vol = g_10ff86dc.m_0c * vol / 100;
    BUF_SetVolume(&v->m_buf, vol);

    v->m_5c = info;
    *stop = 0;
    return 1;
}
