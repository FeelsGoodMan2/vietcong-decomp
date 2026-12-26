// logs.dll: SNDS music start and the editor's sound database import.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

struct s_SNDS_ImportSound {     // 0x5c bytes
    char *m_name;               // +0x00
    int _04[21];
    ulong m_id;                 // +0x58
};

struct s_SNDS_ImportMSound {    // 0x30 bytes
    int _00[10];
    ulong *m_ids;               // +0x28
    ulong m_id;                 // +0x2c
};

struct s_SNDdata {
    int _00[18];
    ulong m_size;               // +0x48
    int _4c[6];
    void *m_data;               // +0x64
};

struct s_SNDdef {               // 0x58 bytes
    char *m_name;               // +0x00
    ulong m_db;                 // +0x04
    int _08[6];
    ulong m_refs;               // +0x20
    ulong m_time;               // +0x24
    int _28[5];
    int m_3c;                   // +0x3c
    ulong m_40;                 // +0x40
    int _44[3];
    s_SNDdata *m_data;          // +0x50
    int _54;
};

struct s_SNDgroup {             // 0x58 bytes
    int _00;
    ulong m_db;                 // +0x04
    int _08[3];
    int m_14;                   // +0x14
    int _18;
    ulong m_1c;                 // +0x1c
    int _20;
    ulong m_n;                  // +0x24
    ulong *m_ids;               // +0x28
    int _2c[11];
};

struct s_SNDcbInfo {
    int _00[10];
    int _28;
};

typedef int (*t_SNDcb)(ulong msg, void *a, ulong b, s_SNDcbInfo *info);

struct s_SNDapp {
    void *m_a;                  // +0x00
    ulong m_b;                  // +0x04
    ulong m_ref;                // +0x08
};

struct s_SNDplayer {
    int _00[15];
    t_SNDcb m_cb;               // +0x3c
};

struct IDirectSoundBuffer;
struct s_SNDbuf {
    ulong m_flags;              // +0x00
    void *m_04;                 // +0x04
    IUnknown *m_ds;             // +0x08
    int _0c[15];
    void *m_file;               // +0x48
    int _4c[6];
};

struct s_SNDvoice {             // 0x114 bytes
    int m_00;
    ulong m_snd;                // +0x04
    s_SNDplayer *m_player;      // +0x08
    ulong m_flags;              // +0x0c
    int _10[18];
    s_SNDapp *m_app;            // +0x58
    int _5c[11];
    s_SNDbuf m_buf;             // +0x88
    int _ec[10];
};

struct s_SNDmusicDef {
    int _00;
    ulong m_n;                  // +0x04
    ulong *m_ids;               // +0x08
};

struct s_SNDmusicVar {
    int _00[2];
    int m_type;                 // +0x08
    ulong m_snd[4];             // +0x0c
};

struct s_SNDsrc {               // position of one channel
    float m_x, m_y;             // +0x00
    int _08;
    float m_dist;               // +0x0c
};

struct s_SNDmusic {             // 0xc8 bytes
    ulong m_id;                 // +0x00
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
    int m_refs;                 // +0x38
    s_SNDsrc m_src[4];          // +0x3c
    int _7c[17];
    void *m_user;               // +0xc0
    ulong m_flags;              // +0xc4
};

struct s_SNDS_OptionsParams {
    int m_00;                   // +0x00
    ulong _04[5];
    ulong m_18;                 // +0x18
};

struct s_WTab;

extern HANDLE g_110cb9f0;
extern int g_10ff8a6c;
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff818c (*(int *)((char *)&g_10ff8180 + 0xc))
extern int g_10ff8178;
#define g_10ff8710 (*(void (**)(int a, int b, int c))((char *)&g_10ff8180 + 0x590))
extern struct s_SNDmusicFile *g_10ff8770;
#define g_10ff8770 (*(s_WTab **)&g_10ff8770) // music definitions
extern s_WTab *g_10ff8774;      // music variants
extern s_WTab *g_10ff8a60;      // musics
extern ulong g_10ff8714;        // music player
extern struct s_SNDS_SoundCapability g_10ff8738;
#define g_10ff8748 (*(ulong *)((char *)&g_10ff8738 + 0x10))
#define g_10ff86dc (*(s_SNDS_OptionsParams *)((char *)&g_10ff8180 + 0x55c))
#define g_10ff86f0 (*(ulong *)((char *)&g_10ff8180 + 0x570))
#define g_10ff86f4 (*(ulong *)((char *)&g_10ff8180 + 0x574))
extern s_SNDdef **g_10ff7e9c;
extern s_SNDgroup **g_10ff80d8;
extern ulong g_10ff89c4;        // max sound id
extern ulong g_10ff8788;        // max group id
extern ulong g_10ff8784;        // bytes of loaded sounds
extern ulong g_10ff80e4;        // voices
extern s_SNDvoice *g_10ff8794;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
int SNDC_SampleClose(void *h); // 0x101107c0
void LOG_10111b20(s_SNDgroup **g, ulong n, ulong pct); // 0x10111b20
int LOG_10114870(s_SNDbuf *b); // 0x10114870
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
ulong LOG_1012efe0(const char *s); // 0x1012efe0
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int LOG_10130d50(s_WTab *t, ulong id, void *obj, ulong timeout); // 0x10130d50
int LOG_10130dd0(s_WTab *t, ulong id, void *out); // 0x10130dd0
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
ulong LOG_10130f50(ulong n); // 0x10130f50
float LOG_10130f80(float a); // 0x10130f80
float LOG_10130fa0(float a); // 0x10130fa0
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f); // 0x1011b280

static __forceinline void SND_SetSrc(s_SNDsrc *s, float a)
{
    s->m_x = LOG_10130f80(a) * 30.0f;
    s->m_y = LOG_10130fa0(a) * 30.0f;
}

// STUB: LOGS 0x1011c190 written from the disassembly
int SNDS_Music_Play(ulong id, ulong vol, void *user)
{
    if (!g_10ff8a6c)
        return 0;
    if (!g_10ff8178)
        return 0;
    if (g_10ff818c) {
        if (g_10ff8710)
            g_10ff8710(1, id, (int)user);
        return 1;
    }
    if (vol > 100)
        vol = 100;
    s_SNDmusicDef *def;
    if (LOG_10130dd0(g_10ff8770, id, &def)) {
        if (g_10ff8710)
            g_10ff8710(1, id, (int)user);
        return 0;
    }
    ulong pick[3];
    pick[2] = (ulong)-1;
    pick[0] = (ulong)-1;
    pick[1] = (ulong)-1;
    ulong i;
    for (i = 0; i < def->m_n; i++) {
        s_SNDmusicVar *v;
        if (!LOG_10130dd0(g_10ff8774, def->m_ids[i], &v)) {
            if ((LOG_10130f50(13) & 1) || pick[v->m_type] == (ulong)-1)
                pick[v->m_type] = i;
            LOG_10130e30(g_10ff8774, def->m_ids[i]);
        }
    }
    LOG_10130e30(g_10ff8770, id);
    ulong at = pick[0];
    if (g_10ff8748 > 1 && g_10ff86dc.m_00 && (g_10ff86f0 & 7)) {
        if (pick[1] != (ulong)-1)
            at = pick[1];
        if (pick[2] != (ulong)-1)
            at = pick[2];
    }
    if (at == (ulong)-1) {
        if (g_10ff8710)
            g_10ff8710(1, id, (int)user);
        return 0;
    }
    s_SNDmusicVar *v;
    LOG_10130dd0(g_10ff8774, def->m_ids[at], &v);
    s_SNDmusic *m = (s_SNDmusic *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDmusic));
    LOG_10130670(m, sizeof(s_SNDmusic));
    m->m_id = id;
    m->m_user = user;
    m->m_refs = 1;
    m->m_t0 = 0xffffffff;
    m->m_vol = vol * 0.01f;
    m->m_t1 = 0xffffffff;
    m->m_30 = 0xffffffff;
    m->m_34 = 0xffffffff;
    m->m_28 = 0xffffffff;
    m->m_2c = 0xffffffff;
    m->m_1c = 1.0f;
    switch (v->m_type) {
    case 2:
        m->m_refs = 2;
        SND_SetSrc(&m->m_src[0], 5.4977871f);
        m->m_src[0].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[0], m, 0, 0, 0x8280ffff, 0, id);
        m->m_refs++;
        SND_SetSrc(&m->m_src[1], 0.78539819f);
        m->m_src[1].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[1], m, 1, 0, 0x8280ffff, 0, id);
        m->m_refs++;
        SND_SetSrc(&m->m_src[2], 3.9269907f);
        m->m_src[2].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[2], m, 2, 0, 0x8280fffe, 0, id);
        m->m_refs++;
        SND_SetSrc(&m->m_src[3], 2.3561945f);
        m->m_src[3].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[3], m, 3, 0, 0x8280fffe, 0, id);
        break;
    case 1:
        m->m_refs = 2;
        SND_SetSrc(&m->m_src[0], 5.4977871f);
        m->m_src[0].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[0], m, 0, 0, 0x8280ffff, 0, id);
        m->m_refs++;
        SND_SetSrc(&m->m_src[1], 0.78539819f);
        m->m_src[1].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[1], m, 1, 0, 0x8280ffff, 0, id);
        m->m_refs++;
        SND_SetSrc(&m->m_src[2], 3.1415927f);
        m->m_src[2].m_dist = 30.0f;
        SNDS_PlaySound(g_10ff8714, v->m_snd[2], m, 2, 0, 0x8280fffe, 0, id);
        break;
    case 0:
        m->m_refs = 2;
        SNDS_PlaySound(g_10ff8714, v->m_snd[0], m, 0, 0, 0x280ffff, 0, id);
        break;
    }
    LOG_10130e30(g_10ff8774, def->m_ids[at]);
    if (!--m->m_refs) {
        if (m)
            HeapFree(g_110cb9f0, 0, m);
        return 1;
    }
    LOG_10130d50(g_10ff8a60, id, m, 0xffffffff);
    return 1;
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

static __forceinline void SND_StopVoice(s_SNDvoice *v)
{
    if (v->m_flags & 0x10) {
        if (v->m_flags & 8)
            ((void (__stdcall *)(IUnknown *))(*(void ***)v->m_buf.m_ds)[18])(v->m_buf.m_ds);
        if (v->m_flags & 0x80) {
            SNDC_SampleClose(v->m_buf.m_file);
            if (v->m_flags & 0x20)
                LOG_10114870(&v->m_buf);
            v->m_flags &= ~0xa0;
        }
        v->m_flags &= 0x20;
        s_SNDplayer *p = v->m_player;
        v->m_player = 0;
        SND_AppRelease(v->m_app, p);
    } else {
        v->m_flags &= 0x20;
        v->m_player = 0;
    }
}

static __forceinline void SND_FreeDef(s_SNDdef *d)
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
    if (d->m_name) {
        HeapFree(g_110cb9f0, 0, d->m_name);
        d->m_name = 0;
    }
    if (d)
        HeapFree(g_110cb9f0, 0, d);
}

// STUB: LOGS 0x1011ce10 written from the disassembly
int SNDS_ImportSoundDatabase(s_SNDS_ImportSound *s, ulong n, s_SNDS_ImportMSound *ms, ulong mn, char *dir, ulong flags)
{
    if (!g_10ff8a6c)
        return 0;
    flags |= 0x80000000;
    char path[260];
    ulong len = LOG_101306a0(path, dir);
    if (len && path[len - 1] != '\\') {
        path[len++] = '\\';
        path[len] = 0;
    }
    ulong max = 0;
    ulong i;
    for (i = 0; i < n; i++)
        if (s[i].m_id > max)
            max = s[i].m_id;
    if (max > g_10ff89c4) {
        s_SNDdef **t = (s_SNDdef **)HeapAlloc(g_110cb9f0, 0, max * 4 + 4);
        LOG_1012ef80(t, g_10ff7e9c, g_10ff89c4 * 4 + 4);
        if (g_10ff7e9c)
            HeapFree(g_110cb9f0, 0, g_10ff7e9c);
        g_10ff7e9c = t;
        LOG_10130670(t + g_10ff89c4 + 1, (max - g_10ff89c4) * 4);
        g_10ff89c4 = max;
    }
    for (i = 0; i < n; i++) {
        if (g_10ff7e9c[s->m_id]) {
            for (ulong j = 0; j < g_10ff80e4; j++) {
                if (g_10ff8794[j].m_snd == s->m_id) {
                    if (g_10ff8794[j].m_flags & 0x10)
                        SND_StopVoice(&g_10ff8794[j]);
                    if (g_10ff8794[j].m_flags & 0x20)
                        LOG_10114870(&g_10ff8794[j].m_buf);
                    g_10ff8794[j].m_flags = 0;
                }
            }
            SND_FreeDef(g_10ff7e9c[s->m_id]);
        }
        s_SNDdef *d = (s_SNDdef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDdef));
        if (!d)
            return 0;
        memcpy(d, s, sizeof(s_SNDdef));
        d->m_db = flags;
        d->m_time = 0;
        d->m_refs = 0;
        d->m_3c = 0;
        d->m_40 = 0;
        d->m_data = 0;
        d->m_name = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(s->m_name) + len + 1);
        if (dir)
            LOG_101307d0(d->m_name, "%s%s", path, s->m_name);
        else
            LOG_101306a0(d->m_name, s->m_name);
        g_10ff7e9c[s->m_id] = d;
        s++;
    }
    ulong maxg = 0;
    for (i = 0; i < mn; i++) {
        if (ms[i].m_id < 10000) {
            LG(1, "!SNDS_ImportSoundDatabase: MSound ID less than SNDS_MSOUND_FIRSTINDEX");
            return 0;
        }
        if (ms[i].m_id - 10000 > maxg)
            maxg = ms[i].m_id - 10000;
    }
    if (maxg > g_10ff8788) {
        s_SNDgroup **t = (s_SNDgroup **)HeapAlloc(g_110cb9f0, 0, maxg * 4 + 4);
        LOG_1012ef80(t, g_10ff80d8, g_10ff8788 * 4 + 4);
        if (g_10ff80d8)
            HeapFree(g_110cb9f0, 0, g_10ff80d8);
        g_10ff80d8 = t;
        LOG_10130670(t + g_10ff8788 + 1, (maxg - g_10ff8788) * 4);
        g_10ff8788 = maxg;
    }
    for (i = 0; i < mn; i++) {
        ulong k = ms->m_id;
        s_SNDgroup *g = g_10ff80d8[k - 10000];
        k -= 10000;
        if (g) {
            if (g->m_ids) {
                HeapFree(g_110cb9f0, 0, g->m_ids);
                g->m_ids = 0;
            }
            if (g)
                HeapFree(g_110cb9f0, 0, g);
        }
        g = (s_SNDgroup *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDgroup));
        if (!g)
            return 0;
        memcpy(g, ms, 0x2c);
        g->m_ids = (ulong *)HeapAlloc(g_110cb9f0, 0, g->m_n * 4);
        LOG_1012ef80(g->m_ids, ms->m_ids, g->m_n * 4);
        g->m_db = flags;
        g->m_14 = 0;
        g->m_1c = 0;
        ms++;
        g_10ff80d8[k] = g;
    }
    if (mn)
        LOG_10111b20(g_10ff80d8, g_10ff8788 + 1, g_10ff86f4);
    return 1;
}
