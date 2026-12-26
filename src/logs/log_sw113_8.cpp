// logs.dll: SNDS sound database (`SND, `SND_EXT, `SND_IQ, `MSND, `BSND, `GROUP, `GROUP_SWITCH script).
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

struct s_SNDS_InitData {
    int _00[8];
    char m_20[0x104];           // +0x20  sound data file
};

struct s_SNDdef {               // 0x58 bytes
    char *m_name;               // +0x00
    ulong m_db;                 // +0x04
    ulong m_vol;                // +0x08
    ulong m_flags;              // +0x0c
    ulong m_freq;               // +0x10
    int m_rndHz;                // +0x14
    int m_minRepeat;            // +0x18  ms
    ulong m_stopSnd;            // +0x1c
    int _20[2];
    float m_maxVolDist;         // +0x28
    float m_minVolDist;         // +0x2c
    float m_minVolThr;          // +0x30
    ulong m_rndVol;             // +0x34
    int _38[3];
    ulong m_shotLen;            // +0x44
    int _48;
    ulong m_shotCount;          // +0x4c
    int _50[2];
};

struct s_SNDgroup {             // 0x2c bytes (multi sound / batch sound)
    int m_type;                 // +0x00
    int _04;
    ulong m_rndCount;           // +0x08
    int m_stepDelay;            // +0x0c
    int m_batchDelay;           // +0x10
    int _14;
    int m_minRepeat;            // +0x18
    int _1c[2];
    ulong m_n;                  // +0x24
    ulong *m_ids;               // +0x28
};

struct s_SNDvolGroup {
    ulong m_vol;
    ulong m_maxDist;
    ulong m_minDist;
};

extern HANDLE g_110cb9f0;
extern int g_10ff8768;          // length of the sound root
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff85bc ((char *)((char *)&g_10ff8180 + 0x43c)) // sound root

void *BF_FileOpen(char *name, ulong mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void LOG_101116e0(s_SNDdef **d, ulong nd, s_SNDgroup **g, ulong ng); // 0x101116e0
int LOG_10111860(s_SNDdef **snds, ulong nsnd, s_SNDgroup **grps, ulong ngrp, char *err); // 0x10111860
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
void LOG_10130670(void *p, ulong n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int LOG_10130830(float *v, char *s); // 0x10130830
int LOG_10130810(int v, int s); // 0x10130810
#define LOG_10130810(v, s) LOG_10130810((int)(v), (int)(s))
int LOG_10130900(int d, int s, int delim); // 0x10130900
#define LOG_10130900(d, s, delim) LOG_10130900((int)(d), (int)(s), (int)(delim))
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

static __forceinline char *SND_NextWord(char *s)
{
    return s + LOG_1012efe0(s) + 1;
}

// STUB: LOGS 0x10111bb0 written from the disassembly
int LOG_10111bb0(s_SNDS_InitData *data, s_SNDdef ***defs, ulong *nd, s_SNDgroup ***grpOut, ulong *ng)
{
    int groupsOn = 0;
    int first = 1;
    ulong curGroup = 0;
    s_SNDvolGroup vol[100];
    int k;
    for (k = 0; k < 100; k++) {
        LOG_10130670(&vol[k], sizeof(vol[k]));
        vol[k].m_vol = 100;
        vol[k].m_maxDist = 100;
        vol[k].m_minDist = 100;
    }
    ulong words = 0;
    s_SNDgroup **grps = 0;
    char *tok = 0;
    s_SNDdef tmpl;
    LOG_10130670(&tmpl, sizeof(tmpl));
    void *f = BF_FileOpen(data->m_20, 0, 1);
    if (!f) {
        LG(1, "!SNDS_iLoadSoundData: Can't open sound data file");
        return 0;
    }
    ulong size = (ulong)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    if (!buf) {
        BF_FileClose(f);
        return 0;
    }
    ulong got = BF_FileRead(f, buf, size);
    BF_FileClose(f);
    s_SNDdef **snds;
    ulong maxSnd;
    ulong maxMs;
    ulong outPos;
    int cur;
    int v;
    float fv;
    char msg[0x5b4 - 0x4b0 + 4];
    if (got != size || !size) {
        LG(1, "!SNDS_iLoadSoundData: Can't read sound data file");
        goto failEarly;
    }
    tok = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    if (!tok)
        goto failEarly;
    {
        // join lines, drop // comments
        ulong n = 0;
        int comment = 0;
        ulong i;
        buf[size] = 0;
        for (i = 0; i < size; i++) {
            char c = buf[i];
            if (c == '\n' || c == '\r') {
                buf[n++] = 0;
                comment = 0;
            } else if (!comment) {
                if (c == '/' && buf[i + 1] == '/')
                    comment = 1;
                else
                    buf[n++] = c;
            }
        }
        buf[n] = 0;
        // first pass: check the syntax, find the highest indices, keep the command lines
        outPos = 0;
        ulong line = 1;
        maxSnd = 0;
        maxMs = 0;
        int block = 0;
        ulong pos;
        ulong len;
        for (pos = 0; pos < n; pos += len + 1) {
            line++;
            len = LOG_1012efe0(buf + pos);
            if (len <= 1)
                continue;
            char c = buf[pos];
            if (block) {
                if (c == '*' && buf[pos + 1] == '/')
                    block = 0;
                continue;
            }
            if (c == '/') {
                if (buf[pos + 1] == '*')
                    block = 1;
                continue;
            }
            if (buf[pos + 1] == '/')
                continue;
            ulong cnt = LOG_10130900(tok, buf + pos, " \t");
            if (cnt <= 1)
                continue;
            LOG_1012f0a0(tok);
            if (!LOG_101306e0(tok, "`SND")) {
                if (cnt < 8) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: unexpected count of parameters at line %d", line >> 1);
                    goto failEarly;
                }
                if (LOG_10130810(&v, SND_NextWord(tok)) || v < 1) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound index has wrong format or value at line %d", line >> 1);
                    goto failEarly;
                }
                if (maxSnd < (ulong)v)
                    maxSnd = v;
            } else if (!LOG_101306e0(tok, "`SND_EXT")) {
                if (cnt < 6) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: unexpected count of parameters at line %d", line >> 1);
                    goto failEarly;
                }
            } else if (!LOG_101306e0(tok, "`MSND")) {
                if (cnt < 3) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: too few parameters at line %d", line >> 1);
                    goto failEarly;
                }
                if (LOG_10130810(&v, SND_NextWord(tok)) || v < 10000) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: MSound index has wrong format or value at line %d", line >> 1);
                    goto failEarly;
                }
                if (maxMs < (ulong)v)
                    maxMs = v;
            } else if (!LOG_101306e0(tok, "`BSND")) {
                if (cnt < 6) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: too few parameters at line %d", line >> 1);
                    goto failEarly;
                }
                if (LOG_10130810(&v, SND_NextWord(tok)) || v < 10000) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BSound index has wrong format or value at line %d", line >> 1);
                    goto failEarly;
                }
                if (maxMs < (ulong)v)
                    maxMs = v;
            } else if (!LOG_101306e0(tok, "`SND_IQ")) {
                if (cnt != 2) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: unexpected count of parameters at line %d", line >> 1);
                    goto failEarly;
                }
            } else if (!LOG_101306e0(tok, "`GROUP")) {
                if (cnt < 3 || cnt > 5) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: GROUP: unexpected count of parameters at line %d", line >> 1);
                    goto failEarly;
                }
            } else if (!LOG_101306e0(tok, "`GROUP_SWITCH")) {
                if (cnt != 2) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: GROUP_SWITCH: unexpected count of parameters at line %d", line >> 1);
                    goto failEarly;
                }
            } else {
                LOG_10130900(tok, buf + pos, " \t");
                LOG_101307d0(msg, "!SNDS_iLoadSoundData: unknown command \"%s\" at line %d", tok, line >> 1);
                LG(1, msg);
                goto failEarly;
            }
            LOG_101306a0(buf + outPos, buf + pos);
            outPos += len + 1;
        }
        if (maxMs)
            maxMs -= 10000;
    }
    snds = (s_SNDdef **)HeapAlloc(g_110cb9f0, 0, maxSnd * 4 + 4);
    if (!snds)
        goto fail;
    grps = (s_SNDgroup **)HeapAlloc(g_110cb9f0, 0, maxMs * 4 + 4);
    if (!grps) {
        HeapFree(g_110cb9f0, 0, snds);
        snds = 0;
        goto fail;
    }
    LOG_10130670(snds, maxSnd * 4 + 4);
    LOG_10130670(grps, maxMs * 4 + 4);
    cur = -1;
    {
        // second pass
        ulong pos;
        for (pos = 0; pos < outPos; ) {
            char *line = buf + pos;
            words = LOG_10130900(tok, line, " \t");
            LOG_1012f0a0(tok);
            char *p = SND_NextWord(tok);
            if (!LOG_101306e0(tok, "`SND")) {
                LOG_10130810(&cur, p);
                if (snds[cur]) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d already defined", cur);
                    if (first) {
                        COM_message(msg);
                        first = 0;
                    }
                    LG(1, msg);
                }
                snds[cur] = (s_SNDdef *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDdef));
                if (!snds[cur])
                    goto fail;
                LOG_10130670(snds[cur], sizeof(s_SNDdef));
                *snds[cur] = tmpl;
                snds[cur]->m_db = 1;
                p = SND_NextWord(p);
                int len = LOG_101306a0(msg, p);
                p += len + 1;
                int i = len;
                int ext = 0;
                while (i) {
                    i--;
                    if (msg[i] == '.') {
                        ext = i != 0;
                        break;
                    }
                }
                if (!ext)
                    len += LOG_101306a0(msg + len, ".wav");
                snds[cur]->m_name = (char *)HeapAlloc(g_110cb9f0, 0, g_10ff8768 + 1 + len);
                if (!snds[cur]->m_name)
                    goto fail;
                LOG_1012ef80(snds[cur]->m_name, g_10ff85bc, g_10ff8768);
                LOG_101306a0(snds[cur]->m_name + g_10ff8768, msg);
                LOG_1012f0a0(snds[cur]->m_name);
                if (LOG_10130810(&v, p) || v < 0 || v > 100) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: GlobalVolume", cur);
                    goto fail;
                }
                if (groupsOn) {
                    v = (ulong)(vol[curGroup].m_vol * v) / 100;
                    if (v > 100)
                        v = 100;
                }
                snds[cur]->m_vol = v;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p) || v < 2000) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: Frequency", cur);
                    goto fail;
                }
                snds[cur]->m_freq = v;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: RndHz", cur);
                    goto fail;
                }
                snds[cur]->m_rndHz = v;
                p = SND_NextWord(p);
                if (LOG_10130830(&fv, p) || fv < 0.0f) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: MaxVolumeDistance", cur);
                    goto fail;
                }
                if (groupsOn)
                    fv = (float)((double)vol[curGroup].m_maxDist * fv * 0.01f);
                snds[cur]->m_maxVolDist = fv;
                p = SND_NextWord(p);
                if (LOG_10130830(&fv, p) || fv < 0.0f) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: MinVolumeDistance", cur);
                    goto fail;
                }
                if (groupsOn)
                    fv = (float)((double)vol[curGroup].m_minDist * fv * 0.01f);
                snds[cur]->m_minVolDist = fv;
                if (snds[cur]->m_maxVolDist > snds[cur]->m_minVolDist) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - MaxVolumeDistance is greater than MinVolumeDistance", cur);
                    goto fail;
                }
                if (words > 8) {
                    p = SND_NextWord(p);
                    if (LOG_10130830(&fv, p) || fv < 0.0f) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - wrong parameter: MinVolumeThrashold", cur);
                        goto fail;
                    }
                    if (groupsOn)
                        fv = (float)((double)vol[curGroup].m_minDist * fv * 0.01f);
                } else {
                    fv = 0.0f;
                }
                snds[cur]->m_minVolThr = fv;
            } else if (!LOG_101306e0(tok, "`SND_EXT")) {
                if (cur == -1) {
                    LOG_101306a0(msg, "!SNDS_iLoadSoundData: SND_EXT structure without SND structure");
                    goto fail;
                }
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter Looping in SND_EXT structure", cur);
                    goto fail;
                }
                switch (v) {
                case 0:
                    snds[cur]->m_flags &= 0xffffebfe;
                    tmpl.m_flags &= 0xffffebfe;
                    break;
                case 1:
                    snds[cur]->m_flags &= 0xffffebff;
                    tmpl.m_flags &= 0xffffebff;
                    snds[cur]->m_flags |= 1;
                    tmpl.m_flags |= 1;
                    break;
                case 2:
                    snds[cur]->m_flags &= 0xffffeffe;
                    tmpl.m_flags &= 0xffffeffe;
                    snds[cur]->m_flags |= 0x400;
                    tmpl.m_flags |= 0x400;
                    break;
                case 3:
                    snds[cur]->m_flags &= 0xfffffbfe;
                    tmpl.m_flags &= 0xfffffbfe;
                    snds[cur]->m_flags |= 0x1000;
                    tmpl.m_flags |= 0x1000;
                    break;
                default:
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d - unexpected value in first parameter", cur);
                    goto fail;
                }
                p = SND_NextWord(p);
                if (LOG_10130830(&fv, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter MinRepeat in SND_EXT structure", cur);
                    goto fail;
                }
                snds[cur]->m_minRepeat = (long)((double)fv * 1000.0f);
                tmpl.m_minRepeat = snds[cur]->m_minRepeat;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter StopSnd in SND_EXT structure", cur);
                    goto fail;
                }
                if (v < 0 || ((ulong)v > maxSnd && v < 10000) || (ulong)v > maxMs + 10000) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d SND_EXT structure: index out of range", cur);
                    goto fail;
                }
                snds[cur]->m_stopSnd = v;
                tmpl.m_stopSnd = v;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter RndVolume in SND_EXT structure", cur);
                    goto fail;
                }
                if (v < 0 || v > 100) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d SND_EXT structure: RndVolume value out of range", cur);
                    goto fail;
                }
                snds[cur]->m_rndVol = v;
                tmpl.m_rndVol = v;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter PasteCamera in SND_EXT structure", cur);
                    goto fail;
                }
                if (v)
                    snds[cur]->m_flags |= 2;
                else
                    snds[cur]->m_flags &= ~2;
                tmpl.m_flags = snds[cur]->m_flags;
                if (snds[cur]->m_flags & 0x1000) {
                    if (words < 8) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d, SND_EXT structure - missing ShotCount or ShotLength parameter", cur);
                        goto fail;
                    }
                    p = SND_NextWord(p);
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter ShotCount in SND_EXT structure", cur);
                        goto fail;
                    }
                    snds[cur]->m_shotCount = v;
                    tmpl.m_shotCount = v;
                    p = SND_NextWord(p);
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter ShotLength in SND_EXT structure", cur);
                        goto fail;
                    }
                    snds[cur]->m_shotLen = v;
                    tmpl.m_shotLen = v;
                }
            } else if (!LOG_101306e0(tok, "`SND_IQ")) {
                if (cur == -1) {
                    LOG_101306a0(msg, "!SNDS_iLoadSoundData: SND_IQ structure without SND structure");
                    goto fail;
                }
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: sound %d has wrong parameter in SND_IQ structure", cur);
                    goto fail;
                }
                snds[cur]->m_flags &= 0xfffffc03;
                tmpl.m_flags &= 0xfffffc03;
                ulong bit;
                switch (v) {
                case 0:
                    goto next;
                case 1:
                    bit = 0x10;
                    break;
                case 2:
                    bit = 8;
                    break;
                case 3:
                    bit = 0x20;
                    break;
                case 4:
                    bit = 0x80;
                    break;
                case 5:
                    bit = 0x40;
                    break;
                case 6:
                    bit = 0x100;
                    break;
                case 7:
                    bit = 0x200;
                    break;
                case 9:
                    bit = 4;
                    break;
                default:
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: SND_IQ - unknown type of alarm (%d)", v);
                    goto fail;
                }
                snds[cur]->m_flags |= bit;
                tmpl.m_flags |= bit;
            } else if (!LOG_101306e0(tok, "`GROUP")) {
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: wrong parameter in GROUP definition");
                    goto fail;
                }
                int grp = v;
                if (grp < 0 || grp >= 100) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: GroupID out of range <0, %d>", 99);
                    goto fail;
                }
                words -= 2;
                for (int i = 0; words; i++, words--) {
                    p = SND_NextWord(p);
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: GROUP: Volume parameter not a number (%s)", p);
                        goto fail;
                    }
                    if (v < 0)
                        v = 0;
                    switch (i) {
                    case 0:
                        vol[grp].m_vol = v;
                        break;
                    case 1:
                        vol[grp].m_maxDist = v;
                        break;
                    case 2:
                        vol[grp].m_minDist = v;
                        break;
                    }
                }
            } else if (!LOG_101306e0(tok, "`GROUP_SWITCH")) {
                if (!LOG_101306e0(p, "OFF")) {
                    groupsOn = 0;
                } else if (!LOG_101306e0(p, "ON")) {
                    groupsOn = 1;
                } else {
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: GROUP_SWITCH: not a number (%s)", p);
                        goto fail;
                    }
                    if (v < 0 || v >= 100) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: GroupID out of range <0, %d>", 99);
                        goto fail;
                    }
                    curGroup = v;
                    groupsOn = 1;
                }
            } else if (!LOG_101306e0(tok, "`MSND")) {
                words -= 2;
                LOG_10130810(&cur, p);
                cur -= 10000;
                if (grps[cur]) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: multisound %d already defined", cur + 10000);
                    if (first) {
                        COM_message(msg);
                        first = 0;
                    }
                    LG(1, msg);
                }
                grps[cur] = (s_SNDgroup *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDgroup));
                if (!grps[cur])
                    goto fail;
                LOG_10130670(grps[cur], sizeof(s_SNDgroup));
                grps[cur]->m_ids = (ulong *)HeapAlloc(g_110cb9f0, 0, words * 4);
                if (!grps[cur]->m_ids)
                    goto fail;
                for (ulong i = 0; i < words; i++) {
                    p = SND_NextWord(p);
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: multisound %d - index is not number", cur + 10000);
                        goto fail;
                    }
                    if (v < 0 || ((ulong)v > maxSnd && v < 10000) || (ulong)v > maxMs + 10000) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: multisound %d - wrong index (%d)", cur + 10000, v);
                        goto fail;
                    }
                    grps[cur]->m_ids[i] = v;
                }
                grps[cur]->m_n = words;
                grps[cur]->m_type = 1;
            } else if (!LOG_101306e0(tok, "`BSND")) {
                LOG_10130810(&cur, p);
                cur -= 10000;
                if (grps[cur]) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: MultiSound(BatchSound) %d already defined", cur + 10000);
                    goto fail;
                }
                grps[cur] = (s_SNDgroup *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDgroup));
                if (!grps[cur])
                    goto fail;
                LOG_10130670(grps[cur], sizeof(s_SNDgroup));
                words -= 5;
                grps[cur]->m_ids = (ulong *)HeapAlloc(g_110cb9f0, 0, words * 4);
                if (!grps[cur]->m_ids)
                    goto fail;
                grps[cur]->m_n = words;
                grps[cur]->m_type = 2;
                p = SND_NextWord(p);
                if (LOG_10130810(&v, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndCount is not a number", cur + 10000);
                    goto fail;
                }
                if (v < 1) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndCount is too low", cur + 10000, v);
                    goto fail;
                }
                grps[cur]->m_rndCount = v;
                p = SND_NextWord(p);
                if (LOG_10130830(&fv, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndStepDelay is not a real number", cur + 10000);
                    goto fail;
                }
                if (fv < 0.0f) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndStepDelay can't be a minus number", cur + 10000, v);
                    goto fail;
                }
                grps[cur]->m_stepDelay = (long)((double)fv * 1000.0f);
                p = SND_NextWord(p);
                if (LOG_10130830(&fv, p)) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndBatchDelay is not a real number", cur + 10000);
                    goto fail;
                }
                if (fv < 0.0f) {
                    LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - RndBatchDelay can't be a minus number", cur + 10000, v);
                    goto fail;
                }
                grps[cur]->m_batchDelay = (long)((double)fv * 1000.0f);
                for (ulong i = 0; i < words; i++) {
                    p = SND_NextWord(p);
                    if (LOG_10130810(&v, p)) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - index is not number", cur + 10000);
                        goto fail;
                    }
                    if (v < 0 || ((ulong)v > maxSnd && v < 10000) || (ulong)v > maxMs + 10000) {
                        LOG_101307d0(msg, "!SNDS_iLoadSoundData: BatchSound %d - wrong index (%d)", cur + 10000, v);
                        goto fail;
                    }
                    grps[cur]->m_ids[i] = v;
                }
            }
        next:
            pos += LOG_1012efe0(line) + 1;
        }
    }
    if (!LOG_10111860(snds, maxSnd, grps, maxMs, msg))
        goto fail;
    {
        for (ulong i = 0; i < maxMs; i++) {
            s_SNDgroup *g = grps[i];
            if (g) {
                ulong id = g->m_ids[0];
                s_SNDdef *s = id < 10000 ? snds[id] : snds[id - 10000];
                g->m_minRepeat = s->m_minRepeat;
            }
        }
    }
    *defs = snds;
    *grpOut = grps;
    *nd = maxSnd;
    *ng = maxMs;
    HeapFree(g_110cb9f0, 0, tok);
    HeapFree(g_110cb9f0, 0, buf);
    return 1;
failEarly:
    snds = 0;
fail:
    LG(1, msg);
    if (tok)
        HeapFree(g_110cb9f0, 0, tok);
    HeapFree(g_110cb9f0, 0, buf);
    if (snds && grps)
        LOG_101116e0(snds, maxSnd, grps, maxMs);
    return 0;
}
