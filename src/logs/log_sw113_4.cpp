// logs.dll: SNDS music database (`MUSIC / `TRACK script).
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

struct s_WTab;

struct s_SNDdef;
struct s_SNDmusicFile;

struct s_SNDmusicDef {          // 0x0c bytes
    ulong m_id;                 // +0x00
    ulong m_n;                  // +0x04
    ulong *m_ids;               // +0x08
};

struct s_SNDtrack {             // 0x2c bytes
    ulong m_id;                 // +0x00
    ulong m_flags;              // +0x04
    int m_type;                 // +0x08
    ulong m_snd[4];             // +0x0c
    int _1c[4];
};

struct s_SNDmusicInfo {
    s_WTab *m_musics;           // +0x00
    s_WTab *m_tracks;           // +0x04
    ulong m_maxMusic;           // +0x08
    ulong m_maxTrack;           // +0x0c
};

extern HANDLE g_110cb9f0;

void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
int LOG_10110c30(ulong id, void *w); // 0x10110c30
int LOG_10110c70(ulong id, void *p); // 0x10110c70
int LOG_1012efe0(char *s); // 0x1012efe0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
void LOG_10130670(void *p, ulong n); // 0x10130670
void LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int LOG_10130810(int v, int s); // 0x10130810
#define LOG_10130810(v, s) LOG_10130810((int)(v), (int)(s))
int LOG_10130900(int d, int s, int delim); // 0x10130900
#define LOG_10130900(d, s, delim) LOG_10130900((int)(d), (int)(s), (int)(delim))
s_WTab *LOG_10130f00(void *f, int a); // 0x10130f00
int LOG_10130d50(s_WTab *t, ulong id, void *obj, ulong timeout); // 0x10130d50
int LOG_10130dd0(s_WTab *t, int id, int obj); // 0x10130dd0
#define LOG_10130dd0(t, id, obj) LOG_10130dd0(t, (int)(id), (int)(obj))
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
ulong LOG_10130ed0(s_WTab *t, ulong **ids, ulong *n); // 0x10130ed0
ulong LOG_10130ef0(ulong *ids); // 0x10130ef0
ulong LOG_10130f20(s_WTab *t, int all, int wait); // 0x10130f20
void LG(ulong lvl, char *fmt, ...); // 0x10138220

static __forceinline void MUS_Free(s_SNDmusicDef *&m)
{
    if (m->m_ids) {
        HeapFree(g_110cb9f0, 0, m->m_ids);
        m->m_ids = 0;
    }
    if (m) {
        HeapFree(g_110cb9f0, 0, m);
        m = 0;
    }
}

static __forceinline void TRK_Free(s_SNDtrack *&t)
{
    if (t) {
        HeapFree(g_110cb9f0, 0, t);
        t = 0;
    }
}

// STUB: LOGS 0x10110c90 written from the disassembly
int LOG_10110c90(char *name, s_SNDmusicFile **outp, s_SNDdef **defs, ulong n)
{
    s_SNDmusicInfo *out = (s_SNDmusicInfo *)outp;     // the caller passes the address of the global struct
    int line = 1;
    ulong pos = 0;
    ulong maxMusic = 0;
    ulong maxTrack = 0;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    ulong size = (ulong)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 2);
    if (!buf) {
        BF_FileClose(f);
        return 0;
    }
    if (BF_FileRead(f, buf, size) != size) {
        HeapFree(g_110cb9f0, 0, buf);
        BF_FileClose(f);
        return 0;
    }
    buf[size] = 0;
    BF_FileClose(f);
    s_WTab *tracks = LOG_10130f00((void *)LOG_10110c70, 0);
    s_WTab *musics = LOG_10130f00((void *)LOG_10110c30, 0);
    char msg[200];
    char msg2[300];
    ulong i;
    for (i = 0; i < size; i++)
        if (buf[i] == '\n')
            buf[i] = 0;
    while (pos < size) {
        ulong len = LOG_1012efe0(buf + pos);
        char *p = buf + pos;
        for (i = 0; i < len; i++)
            if (p[i] == '/' && p[i + 1] == '/')
                p[i] = 0;
        ulong words = LOG_10130900(p, p, "\r \t");
        if (words) {
            int val;
            if (*p != '`') {
                LOG_101307d0(msg, "\"%s\" not a command", p);
                goto fail;
            }
            LOG_1012f0a0(p);
            if (!LOG_101306e0(p, "`MUSIC")) {
                if (words - 1 < 2)
                    goto few;
                p += LOG_1012efe0(p) + 1;
                if (LOG_10130810(&val, p) || val < 0)
                    goto notnum;
                if (!LOG_10130dd0(musics, val, 0)) {
                    LOG_101307d0(msg, "music %d already defined", val);
                    LG(1, msg);
                }
                s_SNDmusicDef *m = (s_SNDmusicDef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDmusicDef));
                LOG_10130670(m, sizeof(s_SNDmusicDef));
                m->m_id = val;
                m->m_n = words - 2;
                m->m_ids = (ulong *)HeapAlloc(g_110cb9f0, 0, m->m_n * 4);
                for (i = 0; i < m->m_n; i++) {
                    p += LOG_1012efe0(p) + 1;
                    if (LOG_10130810(&val, p) || val < 0) {
                        LOG_101307d0(msg, "\"%s\" is not a positive number", p);
                        MUS_Free(m);
                        goto fail;
                    }
                    m->m_ids[i] = val;
                }
                if (LOG_10130d50(musics, m->m_id, m, 0xfffffffe)) {
                    LOG_101307d0(msg, "internal error: can't add music %d into MusicList ", m->m_id);
                    MUS_Free(m);
                    goto fail;
                }
                if (maxMusic < m->m_id)
                    maxMusic = m->m_id;
            } else if (!LOG_101306e0(p, "`TRACK")) {
                if (words - 1 < 3)
                    goto few;
                p += LOG_1012efe0(p) + 1;
                if (LOG_10130810(&val, p) || val < 0)
                    goto notnum;
                if (!LOG_10130dd0(tracks, val, 0)) {
                    LOG_101307d0(msg, "track %d already used", val);
                    goto fail;
                }
                s_SNDtrack *t = (s_SNDtrack *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDtrack));
                LOG_10130670(t, sizeof(s_SNDtrack));
                t->m_id = val;
                p += LOG_1012efe0(p) + 1;
                if (LOG_10130810(&val, p) || val < 0) {
                    TRK_Free(t);
                    goto notnum;
                }
                if (val)
                    t->m_flags |= 1;
                ulong nch = words - 3;
                switch (nch) {
                case 1:
                    t->m_type = 0;
                    break;
                case 2:
                    t->m_type = 1;
                    break;
                case 4:
                    t->m_type = 2;
                    break;
                default:
                    LOG_101307d0(msg, "unexpected count of channels");
                    TRK_Free(t);
                    goto fail;
                }
                for (i = 0; i < nch; i++) {
                    p += LOG_1012efe0(p) + 1;
                    if (LOG_10130810(&val, p) || val < 0) {
                        LOG_101307d0(msg, "\"%s\" is not a positive number", p);
                        TRK_Free(t);
                        goto fail;
                    }
                    if ((ulong)val > n || !defs[val]) {
                        LOG_101307d0(msg, "\"%s\" - unexisting sound ID", p);
                        TRK_Free(t);
                        goto fail;
                    }
                    t->m_snd[i] = val;
                }
                if (LOG_10130d50(tracks, t->m_id, t, 0xfffffffe)) {
                    LOG_101307d0(msg, "internal error: can't add Track %d into TrackList ", t->m_id);
                    TRK_Free(t);
                    goto fail;
                }
                if (maxTrack < t->m_id)
                    maxTrack = t->m_id;
            } else {
                LOG_101307d0(msg, "\"%s0x22 is unknown keyword", p);
                goto fail;
            }
            goto next;
        few:
            LOG_101306a0(msg, "too few parameters");
            goto fail;
        notnum:
            LOG_101307d0(msg, "\"%s\" is not a positive number", p);
            goto fail;
        }
    next:
        pos += len + 1;
        line++;
    }
    {
        ulong *ids;
        if (!LOG_10130ed0(musics, &ids, &pos)) {       // pos is reused as the count
            for (i = 0; i < pos; i++) {
                s_SNDmusicDef *m;
                if (!LOG_10130dd0(musics, ids[i], &m)) {
                    for (ulong k = 0; k < m->m_n; k++) {
                        s_SNDtrack *t;
                        if (LOG_10130dd0(tracks, m->m_ids[k], &t)) {
                            LOG_101307d0(msg, "Music %d include unexisting track ID (%d)", ids[i], m->m_ids[k]);
                            goto failCopy;
                        }
                        LOG_10130e30(tracks, m->m_ids[k]);
                    }
                    LOG_10130e30(musics, ids[i]);
                }
            }
            LOG_10130ef0(ids);
        }
    }
    out->m_musics = musics;
    out->m_tracks = tracks;
    out->m_maxMusic = maxMusic;
    out->m_maxTrack = maxTrack;
    HeapFree(g_110cb9f0, 0, buf);
    return 1;
fail:
    if (size) {
        LOG_101307d0(msg2, "Line %d: %s", line, msg);
    } else {
    failCopy:
        LOG_101306a0(msg2, msg);
    }
    LG(1, msg2);
    MessageBoxA(0, msg2, "Music database error !!", 0);
    HeapFree(g_110cb9f0, 0, buf);
    LOG_10130f20(tracks, 1, 0);
    LOG_10130f20(musics, 1, 0);
    return 0;
}
