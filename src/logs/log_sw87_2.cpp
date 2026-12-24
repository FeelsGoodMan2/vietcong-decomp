// logs.dll: decode of an OGG Vorbis sample file into 16 bit PCM.
#include <windows.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct ogg_sync_state { int _00[7]; };
struct ogg_page { int _00[4]; };
struct ogg_stream_state { int _00[90]; };
struct ogg_packet { int _00[8]; };
struct vorbis_info { int m_0; int channels; int _08[6]; };
struct vorbis_dsp_state { int _00[28]; };
struct vorbis_block { int _00[28]; };

extern "C" int ogg_sync_pageout(ogg_sync_state *oy, ogg_page *og); // 0x10148fde
extern "C" char *ogg_sync_buffer(ogg_sync_state *oy, long size); // 0x10148fea
extern "C" int ogg_sync_wrote(ogg_sync_state *oy, long bytes); // 0x10148fe4
extern "C" int ogg_stream_pagein(ogg_stream_state *os, ogg_page *og); // 0x10148fcc
extern "C" int ogg_stream_packetout(ogg_stream_state *os, ogg_packet *op); // 0x10148fc6
extern "C" int ogg_page_eos(ogg_page *og); // 0x10148ff6
extern "C" int vorbis_synthesis(vorbis_block *vb, ogg_packet *op); // 0x10149038
extern "C" int vorbis_synthesis_blockin(vorbis_dsp_state *v, vorbis_block *vb); // 0x10149032
extern "C" int vorbis_synthesis_pcmout(vorbis_dsp_state *v, float ***pcm); // 0x1014902c
extern "C" int vorbis_synthesis_read(vorbis_dsp_state *v, int samples); // 0x10149026

unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, unsigned long mode); // 0x1001a3b0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80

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

struct s_SNDCfile {
    void *m_f;                  // +0x00
    int _04[11];
    s_OggDec *m_ogg;            // +0x30
    ulong m_pos;                // +0x34
    ulong m_cachePos;           // +0x38
    ulong m_cacheLen;           // +0x3c
    ulong m_cacheMax;           // +0x40
    char *m_buf;                // +0x44
    ulong m_frame;              // +0x48
};

static inline void SNDC_Convert(short *d, const float *s, ulong from, ulong to, ulong step)
{
    for (ulong k = from; k < to; k++) {
        int v = (int)(s[k] * 32767.0f);
        if (v > 32767)
            v = 32767;
        else if (v < -32768)
            v = -32768;
        *d = (short)v;
        d += step;
    }
}

// STUB: LOGS 0x10110060 complete logic, frame and register allocation of the sample loops differ
int LOG_10110060(s_SNDCfile *f, void *buf, ulong n)
{
    s_OggDec *o = f->m_ogg;

    if (f->m_buf && f->m_pos >= f->m_cachePos && f->m_pos < f->m_cachePos + f->m_cacheLen) {
        ulong off = f->m_pos - f->m_cachePos;
        char *p = f->m_buf + f->m_frame * off;
        if (off + n <= f->m_cacheLen) {
            LOG_1012ef80(buf, p, f->m_frame * n);
            f->m_pos += n;
            return 1;
        }
        ulong avail = f->m_cacheLen - off;
        LOG_1012ef80(buf, p, f->m_frame * avail);
        f->m_pos += avail;
        n -= avail;
        buf = (char *)buf + avail * f->m_frame;
    }

    short *out = (short *)buf;
    while (n) {
        while (n) {
            if (o->m_needPage) {
                int r = ogg_sync_pageout(&o->oy, &o->og); // 0x10148fde
                if (r == 0)
                    break;
                if (r < 0)
                    continue;
            }
            if (o->m_needPage) {
                ogg_stream_pagein(&o->os, &o->og); // 0x10148fcc
                o->m_needPage = 0;
            }
            for (;;) {
                int r = ogg_stream_packetout(&o->os, &o->op); // 0x10148fc6
                if (r == 0) {
                    o->m_needPage = 1;
                    break;
                }
                if (r < 0)
                    continue;
                if (vorbis_synthesis(&o->vb, &o->op) == 0)
                    vorbis_synthesis_blockin(&o->vd, &o->vb); // 0x10149032
                float **pcm;
                ulong samples = vorbis_synthesis_pcmout(&o->vd, &pcm); // 0x1014902c
                if (!samples)
                    continue;
                if (samples > n) {
                    ulong i;
                    for (i = 0; i < (ulong)o->vi.channels; i++)
                        SNDC_Convert(out + i, pcm[i], 0, n, o->vi.channels);
                    out += o->vi.channels * n;
                    ulong rest = samples - n;
                    if (f->m_cacheMax < rest) {
                        f->m_cacheMax = rest;
                        if (f->m_buf) {
                            HeapFree(g_110cb9f0, 0, f->m_buf);
                            f->m_buf = 0;
                        }
                        f->m_buf = (char *)HeapAlloc(g_110cb9f0, 0, f->m_frame * f->m_cacheMax);
                    }
                    for (i = 0; i < (ulong)o->vi.channels; i++)
                        SNDC_Convert((short *)f->m_buf + i, pcm[i], n, samples, o->vi.channels);
                    f->m_cachePos = f->m_pos + n;
                    f->m_cacheLen = rest;
                    f->m_pos = f->m_cachePos;
                    n = 0;
                } else {
                    for (ulong i = 0; i < (ulong)o->vi.channels; i++)
                        SNDC_Convert(out + i, pcm[i], 0, samples, o->vi.channels);
                    out += o->vi.channels * samples;
                    f->m_pos += samples;
                    n -= samples;
                }
                vorbis_synthesis_read(&o->vd, samples); // 0x10149026
                if (!n)
                    break;
            }
            if (ogg_page_eos(&o->og))
                return 1;
        }
        if (!n)
            break;

        o->m_buffer = ogg_sync_buffer(&o->oy, 0x1000); // 0x10148fea
        char *b = o->m_buffer;
        void *h = f->m_f;
        ulong len = 0x1000;
        ulong left = (ulong)(BF_FileSize(h) - BF_FileSeek(h, 0, 1));
        if ((unsigned __int64)left < len)
            len = left;
        ulong got = BF_FileRead(h, b, len);
        ogg_sync_wrote(&o->oy, got); // 0x10148fe4
        if (!got)
            break;
    }
    return 1;
}
