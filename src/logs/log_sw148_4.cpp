// logs.dll: SNDC_* sound files: stereo ADPCM block, opening of OGG and WAV files, reading of samples.
#include <windows.h>
#include <mmsystem.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;
extern int g_101815f4[16];
extern int g_10181634[89];

struct ogg_sync_state { int _00[7]; };
struct ogg_page { int _00[4]; };
struct ogg_stream_state { int _00[90]; };
struct ogg_packet { int _00[8]; };
struct vorbis_info { int version; int channels; long rate; int _0c[5]; };
struct vorbis_dsp_state { int _00[28]; };
struct vorbis_block { int _00[28]; };
struct vorbis_comment { char **user_comments; int *comment_lengths; int comments; char *vendor; };

extern "C" int ogg_sync_init(ogg_sync_state *oy); // 0x10148ff0
extern "C" int ogg_sync_clear(ogg_sync_state *oy); // 0x10148fc0
extern "C" char *ogg_sync_buffer(ogg_sync_state *oy, long size); // 0x10148fea
extern "C" int ogg_sync_wrote(ogg_sync_state *oy, long bytes); // 0x10148fe4
extern "C" int ogg_sync_pageout(ogg_sync_state *oy, ogg_page *og); // 0x10148fde
extern "C" int ogg_page_serialno(ogg_page *og); // 0x10148fd8
extern "C" int ogg_stream_init(ogg_stream_state *os, int serialno); // 0x10148fd2
extern "C" int ogg_stream_pagein(ogg_stream_state *os, ogg_page *og); // 0x10148fcc
extern "C" int ogg_stream_packetout(ogg_stream_state *os, ogg_packet *op); // 0x10148fc6
extern "C" void vorbis_info_init(vorbis_info *vi); // 0x10149020
extern "C" void vorbis_info_clear(vorbis_info *vi); // 0x10149008
extern "C" void vorbis_comment_init(vorbis_comment *vc); // 0x1014901a
extern "C" void vorbis_comment_clear(vorbis_comment *vc); // 0x1014900e
extern "C" int vorbis_synthesis_headerin(vorbis_info *vi, vorbis_comment *vc, ogg_packet *op); // 0x10149014
extern "C" int vorbis_synthesis_init(vorbis_dsp_state *v, vorbis_info *vi); // 0x10149002
extern "C" int vorbis_block_init(vorbis_dsp_state *v, vorbis_block *vb); // 0x10148ffc

__declspec(dllexport) void *BF_FileOpen(char *name, ulong mode, int flag);
__declspec(dllexport) void BF_FileClose(void *f);
__declspec(dllexport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, ulong mode);
__declspec(dllexport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos);
__declspec(dllexport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllexport) ulong BF_FileRead(void *f, void *buf, ulong n);
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
int LOG_101306e0(char *a, char *b); // 0x101306e0
int LOG_10130810(int a, int b); // 0x10130810
void LOG_10130670(void *p, ulong n); // 0x10130670

struct s_OggDec {
    ogg_sync_state oy;          // +0x000
    ogg_page og;                // +0x01c
    int _2c;
    ogg_stream_state os;        // +0x030
    ogg_packet op;              // +0x198
    vorbis_info vi;             // +0x1b8
    vorbis_dsp_state vd;        // +0x1d8
    vorbis_block vb;            // +0x248
    int m_needPage;             // +0x2b8
    char *m_buffer;             // +0x2bc
};

struct s_SNDCfmt {
    WORD m_tag;                 // +0x00
    WORD m_chans;               // +0x02
    ulong m_rate;               // +0x04
    ulong m_avg;                // +0x08
    WORD m_align;               // +0x0c
    WORD m_bits;                // +0x0e
    void *m_data;               // +0x10
    int _14;                    // size of the extra data
    ulong m_total;              // +0x18
    ulong _1c[2];               // size and position of the data chunk
    ulong m_len;                // +0x24
};

struct s_SNDCfile {
    void *m_f;                  // +0x00
    s_SNDCfmt m_fmt;            // +0x04
    int m_type;                 // +0x2c
    char *m_ogg;                // +0x30
    ulong m_pos;                // +0x34
    ulong m_cachePos;           // +0x38
    int _3c[2];
    char *m_buf;                // +0x44
    ulong m_frame;              // +0x48
};

int LOG_1010f320(short *outp, int *outBytes, char *in, int *inBytes, int len); // 0x1010f320
int LOG_1010f460(short *outp, int *outBytes, char *in, int *inBytes, int len); // 0x1010f460
void *LOG_1010f6d0(char *name, s_SNDCfmt *fmt, char **ogg); // 0x1010f6d0
void *LOG_1010fa30(char *name, s_SNDCfmt *fmt); // 0x1010fa30
int LOG_1010fca0(s_SNDCfile *f, void *buf, ulong n); // 0x1010fca0

static inline ulong SNDC_BlockBytes(const s_SNDCfmt *fmt, ulong s)
{
    ulong bits = fmt->m_bits * (s - 1);
    ulong bytes;
    if (bits & 0x1f)
        bytes = ((bits >> 3) & ~3) + 4;
    else
        bytes = bits >> 3;
    return fmt->m_chans * (bytes + 4);
}

// bytes of an ADPCM block with s samples
// FUNCTION: LOGS 0x1010f460
int LOG_1010f460(short *outp, int *outBytes, char *in, int *inBytes, int len)
{
    unsigned char *inp;
    short *out;
    int sign0, sign1;
    int delta0, delta1;
    int step0, step1;
    int valpred0, valpred1;
    int vp0, vp1;
    int index0, index1;
    int bufferstep;
    int i, n;

    if (!len) {
        *inBytes = 0;
        *outBytes = 0;
        return 1;
    }
    inp = (unsigned char *)in + 8;
    *inBytes = len + 7;
    *outBytes = len * 4;
    out = outp;
    valpred0 = *(short *)in;
    valpred1 = *(short *)(in + 4);
    index0 = (unsigned char)in[2];
    index1 = (unsigned char)in[6];
    step0 = g_10181634[index0];
    step1 = g_10181634[index1];
    *out++ = valpred0;
    *out++ = valpred1;
    bufferstep = 1;
    i = 0;
    for (n = len - 1; n; n--) {
        if (i && !(i & 7))
            inp += 4;
        if (bufferstep) {
            delta0 = inp[0] & 0xf;
            delta1 = inp[4] & 0xf;
        } else {
            delta0 = inp[0] >> 4;
            delta1 = inp[4] >> 4;
            inp++;
        }
        bufferstep = !bufferstep;
        i++;
        index0 += g_101815f4[delta0];
        if (index0 < 0)
            index0 = 0;
        else if (index0 > 88)
            index0 = 88;
        index1 += g_101815f4[delta1];
        if (index1 < 0)
            index1 = 0;
        else if (index1 > 88)
            index1 = 88;
        sign0 = delta0 & 8;
        sign1 = delta1 & 8;
        delta0 &= 7;
        delta1 &= 7;
        vp0 = step0 >> 3;
        if (delta0 & 4)
            vp0 += step0;
        if (delta0 & 2)
            vp0 += step0 >> 1;
        if (delta0 & 1)
            vp0 += step0 >> 2;
        vp1 = step1 >> 3;
        if (delta1 & 4)
            vp1 += step1;
        if (delta1 & 2)
            vp1 += step1 >> 1;
        if (delta1 & 1)
            vp1 += step1 >> 2;
        if (sign0)
            valpred0 -= vp0;
        else
            valpred0 += vp0;
        if (sign1)
            valpred1 -= vp1;
        else
            valpred1 += vp1;
        if (valpred0 > 32767)
            valpred0 = 32767;
        else if (valpred0 < -32768)
            valpred0 = -32768;
        if (valpred1 > 32767)
            valpred1 = 32767;
        else if (valpred1 < -32768)
            valpred1 = -32768;
        step0 = g_10181634[index0];
        step1 = g_10181634[index1];
        *out++ = valpred0;
        *out++ = valpred1;
    }
    return 1;
}

// STUB: LOGS 0x1010f6d0 written from the disassembly
void *LOG_1010f6d0(char *name, s_SNDCfmt *fmt, char **ogg)
{
    void *f = BF_FileOpen(name, 0x80000002, 0);
    if (!f)
        return 0;
    s_OggDec *o = (s_OggDec *)HeapAlloc(g_110cb9f0, 0, sizeof(s_OggDec));
    ogg_sync_init(&o->oy);
    o->m_buffer = ogg_sync_buffer(&o->oy, 0x1000);
    char *b = o->m_buffer;
    ulong len = 0x1000;
    ulong left = (ulong)(BF_FileSize(f) - BF_FileSeek(f, 0, 1));
    if ((unsigned __int64)left < len)
        len = left;
    ulong got = BF_FileRead(f, b, len);
    ogg_sync_wrote(&o->oy, got);
    if (ogg_sync_pageout(&o->oy, &o->og) != 1) {
        if (got >= 0x1000) {
            if (o)
                HeapFree(g_110cb9f0, 0, o);
            BF_FileClose(f);
            return 0;
        }
    } else {
        vorbis_comment vc;
        ogg_stream_init(&o->os, ogg_page_serialno(&o->og));
        vorbis_info_init(&o->vi);
        vorbis_comment_init(&vc);
        if (ogg_stream_pagein(&o->os, &o->og) < 0)
            goto fail;
        if (ogg_stream_packetout(&o->os, &o->op) != 1)
            goto fail;
        if (vorbis_synthesis_headerin(&o->vi, &vc, &o->op) < 0)
            goto fail;
        int i;
        for (i = 0; i < 2;) {
            while (i < 2) {
                int r = ogg_sync_pageout(&o->oy, &o->og);
                if (!r)
                    break;
                if (r == 1) {
                    ogg_stream_pagein(&o->os, &o->og);
                    while (i < 2) {
                        r = ogg_stream_packetout(&o->os, &o->op);
                        if (!r)
                            break;
                        if (r < 0)
                            goto fail;
                        vorbis_synthesis_headerin(&o->vi, &vc, &o->op);
                        i++;
                    }
                }
            }
            o->m_buffer = ogg_sync_buffer(&o->oy, 0x1000);
            ulong n = BF_FileRead(f, o->m_buffer, 0x1000);
            if (!n && i < 2)
                goto fail;
            ogg_sync_wrote(&o->oy, n);
        }
        {
            char **p = vc.user_comments;
            int total = 0;
            while (*p) {
                if (total)
                    break;
                char *s = *p;
                int k = 0;
                int l = LOG_1012efe0(s);
                while ((ulong)k < (ulong)l) {
                    if (s[k++] == '=')
                        break;
                }
                if ((ulong)k <= (ulong)l) {
                    s[k - 1] = 0;
                    LOG_1012f0a0(s);
                    if (LOG_101306e0(s, "TOTALSAMPLES")) {
                        total = 0;
                    } else {
                        total = LOG_10130810((int)&k, (int)(s + k)) ? 0 : k;
                    }
                } else {
                    total = 0;
                }
                p++;
            }
            if (total) {
                vorbis_synthesis_init(&o->vd, &o->vi);
                vorbis_block_init(&o->vd, &o->vb);
                vorbis_comment_clear(&vc);
                LOG_10130670(fmt, sizeof(s_SNDCfmt));
                fmt->m_chans = o->vi.channels;
                fmt->m_rate = o->vi.rate;
                fmt->m_total = total;
                fmt->m_len = (ulong)((unsigned __int64)(ulong)total * 1000 / fmt->m_rate);
                *ogg = (char *)o;
                o->m_needPage = 1;
                return f;
            }
        }
        LG(3, "SNDC_iOggOpenFile: cannot detect count of samples");
    fail:
        vorbis_comment_clear(&vc);
        vorbis_info_clear(&o->vi);
    }
    ogg_sync_clear(&o->oy);
    if (o)
        HeapFree(g_110cb9f0, 0, o);
    BF_FileClose(f);
    return 0;
}

// FUNCTION: LOGS 0x1010fa30
void *LOG_1010fa30(char *name, s_SNDCfmt *fmt)
{
    s_SNDCfmt h;
    LOG_10130670(&h, sizeof(h));
    void *f = BF_FileOpen(name, 0x80000002, 0);
    if (!f)
        return 0;
    struct {
        ulong id;
        ulong size;
    } ck;
    ulong wave;
    if (BF_FileRead(f, &ck, 8) != 8 || ck.id != 0x46464952)
        goto fail;
    if ((unsigned __int64)(ck.size + 8) != BF_FileSize(f))
        goto fail;
    if (BF_FileRead(f, &wave, 4) != 4 || wave != 0x45564157)
        goto fail;
    h.m_total = 0xffffffff;
    while (ck.id != 0x61746164) {
        if (BF_FileRead(f, &ck, 8) != 8)
            goto fail;
        switch (ck.id) {
        case 0x20746d66:        // "fmt "
            if (ck.size < 16)
                goto fail;
            if (BF_FileRead(f, &h, 16) != 16)
                goto fail;
            if (ck.size > 16) {
                if (BF_FileRead(f, &h._14, 2) != 2)
                    goto fail;
                h.m_data = HeapAlloc(g_110cb9f0, 0, h._14);
                if (BF_FileRead(f, h.m_data, h._14) != (ulong)h._14)
                    goto fail;
            }
            break;
        case 0x61746164:        // "data"
            h._1c[0] = ck.size;
            h._1c[1] = (ulong)BF_FileSeek(f, 0, 1);
            break;
        case 0x74636166:        // "fact"
            if (ck.size != 4)
                goto fail;
            if (BF_FileRead(f, &h.m_total, 4) != 4)
                goto fail;
            break;
        default:
            BF_FileSeek(f, ck.size, 1);
            break;
        }
    }
    if (h.m_total == 0xffffffff) {
        switch (h.m_tag) {
        case 1:
            if (h.m_chans == 1)
                h.m_total = h._1c[0] >> 1;
            else if (h.m_chans == 2)
                h.m_total = h._1c[0] >> 2;
            break;
        }
    }
    if (h.m_tag == 0x11 && h.m_bits != 4)
        goto fail;
    h.m_len = (ulong)((float)h.m_total / (float)h.m_rate * 1000.0f);
    *fmt = h;
    return f;
fail:
    BF_FileClose(f);
    return 0;
}

// STUB: LOGS 0x1010fca0 written from the disassembly
int LOG_1010fca0(s_SNDCfile *f, void *buf, ulong n)
{
    switch (f->m_fmt.m_tag) {
    case 1: {
        ulong align = f->m_fmt.m_align;
        BF_FileSeek(f->m_f, (ulong)(f->m_pos * align + f->m_fmt._1c[1]));
        ulong bytes = align * n;
        if (BF_FileRead(f->m_f, buf, bytes) != bytes)
            return 0;
        break;
    }
    case 0x11: {
        WORD *spb = (WORD *)f->m_fmt.m_data;
        ulong pos = f->m_pos;
        ulong start = pos - pos % *spb;
        char *in = 0;
        char *out = (char *)buf;
        ulong left = n;
        ulong blockBytes;
        if (*spb == 0)
            blockBytes = 0;
        else
            blockBytes = SNDC_BlockBytes(&f->m_fmt, *spb);
        ulong outBlock = f->m_frame * *spb;
        char *tmp = (char *)HeapAlloc(g_110cb9f0, 0, outBlock);
        ulong last;
        int ok;
        if (n) do {
            if (f->m_buf && f->m_cachePos == start) {
                LOG_1012ef80(tmp, f->m_buf, outBlock);
            } else {
                if (!in)
                    in = (char *)HeapAlloc(g_110cb9f0, 0, blockBytes);
                int bytes = pos / *spb * blockBytes + f->m_fmt._1c[1];
                BF_FileSeek(f->m_f, (ulong)bytes);
                ulong remain = f->m_fmt.m_total - start;
                ulong samples = *spb;
                if (remain >= samples) {
                    bytes = blockBytes;
                } else {
                    samples = remain;
                    if (!remain)
                        bytes = 0;
                    else {
                        switch (f->m_fmt.m_tag) {
                        case 1:
                            bytes = f->m_fmt.m_align * remain;
                            break;
                        case 0x11:
                            bytes = SNDC_BlockBytes(&f->m_fmt, remain);
                            break;
                        default:
                            bytes = 0;
                            break;
                        }
                    }
                }
                if (BF_FileRead(f->m_f, in, bytes) != (ulong)bytes) {
                    if (tmp)
                        HeapFree(g_110cb9f0, 0, tmp);
                    if (in)
                        HeapFree(g_110cb9f0, 0, in);
                    return 0;
                }
                int used;
                switch (f->m_fmt.m_chans) {
                case 1:
                    ok = LOG_1010f320((short *)tmp, &bytes, in, &used, samples);
                    break;
                case 2:
                    ok = LOG_1010f460((short *)tmp, &bytes, in, &used, samples);
                    break;
                }
                if (!ok) {
                    if (tmp)
                        HeapFree(g_110cb9f0, 0, tmp);
                    if (in)
                        HeapFree(g_110cb9f0, 0, in);
                    return 0;
                }
            }
            ulong per = *spb;
            ulong k = left;
            if (k > per)
                k = per;
            char *src;
            if (pos != start) {
                if (k + pos > per + start)
                    k = per - pos + start;
                src = tmp + (pos - start) * f->m_frame;
            } else
                src = tmp;
            LOG_1012ef80(out, src, f->m_frame * k);
            out += f->m_frame * k;
            left -= k;
            pos += k;
            last = start;
            start = pos;
        } while (left);
        if (f->m_buf) {
            HeapFree(g_110cb9f0, 0, f->m_buf);
            f->m_buf = 0;
        }
        f->m_buf = tmp;
        f->m_cachePos = last;
        if (in)
            HeapFree(g_110cb9f0, 0, in);
        break;
    }
    default:
        return 0;
    }
    f->m_pos += n;
    return 1;
}
