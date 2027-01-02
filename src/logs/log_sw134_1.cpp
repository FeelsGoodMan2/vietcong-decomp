// logs.dll: NetSpeech (NSP_*) voice chat: data events, resampling, coding, player slots, message handling.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

struct s_NetMutex;
struct s_NetEvent;
struct SpeexBits { int _00[9]; };
struct SpeexMode;

struct s_NetEventNode {
    s_NetEventNode *m_next;     // +0x00
    s_NetEvent *m_event;        // +0x04
    void *m_data;               // +0x08
    ulong m_size;               // +0x0c
};

struct s_NSP_InputLevel {
    ulong m_thresh;             // +0x00
    ulong m_hang;               // +0x04
};

struct s_VoiceEnc {             // 0x2c bytes, also the decoder
    void *m_state;              // +0x00
    SpeexBits m_bits;           // +0x04
    int m_frame;                // +0x28
};

struct s_NspPacket {            // 0x20 bytes
    ulong m_time;               // +0x00
    void *m_data;               // +0x04
    ulong m_len;                // +0x08
    void *m_0c;                 // +0x0c
    int _10;
    void *m_14;                 // +0x14
    int _18[2];
};

struct s_NspSource {            // 0x40 bytes
    ulong m_id;                 // +0x00
    uint m_flags;               // +0x04
    int m_08;                   // +0x08
    uint m_count;               // +0x0c
    ulong m_lastTime;           // +0x10
    s_NspPacket *m_queue[8];    // +0x14
    uint m_jitter;              // +0x34
    int _38;
    s_VoiceEnc *m_dec;          // +0x3c
};

struct s_NspPlayer {            // 0x30 bytes, server side
    ulong m_id;                 // +0x00
    int _04[9];
    unsigned char m_seq;        // +0x28
    char _29[3];
    uint m_flags;               // +0x2c
};

#pragma pack(push, 1)
struct s_NspLoginAnswer {       // 0x13 bytes
    unsigned char m_type;       // +0x00
    unsigned short m_samples;   // +0x01
    unsigned short m_rate;      // +0x03
    unsigned short m_maxPlayers; // +0x05
    unsigned short m_07;        // +0x07
    ulong m_snd1;               // +0x09
    ulong m_snd2;               // +0x0d
    unsigned char m_codec;      // +0x11
    unsigned char m_quality;    // +0x12
};
#pragma pack(pop)

struct s_NspDesc {              // 0x28 bytes
    void *m_data;               // +0x00
    int m_len;                  // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    float m_18;                 // +0x18
    float m_pos[3];             // +0x1c
};

typedef void (*f_NspSend)(int, ulong, s_NspDesc *);
typedef int (*f_NspQuery)(int, ulong, s_NspDesc *);

struct s_NSP_ClientInit {
    ulong m_id;                 // +0x00
    int m_04;                   // +0x04
    ulong m_08;                 // +0x08
    f_NspSend m_send;           // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
};

struct s_NSP_ServerInit {       // 0x2c bytes
    int m_mix;                  // +0x00
    ulong m_ms;                 // +0x04
    ulong m_rate;               // +0x08
    f_NspSend m_send;           // +0x0c
    ulong m_maxPlayers;         // +0x10
    ulong m_14;                 // +0x14
    ulong m_snd1;               // +0x18
    ulong m_snd2;               // +0x1c
    ulong m_codec;              // +0x20
    ulong m_quality;            // +0x24
    ulong m_bufSize;            // +0x28
};

struct s_NspClient {            // 0x10efce88, 0x54 bytes
    s_NspSource *m_src;         // +0x00
    int m_wait;                 // +0x04
    int m_gone;                 // +0x08
    int m_rec;                  // +0x0c
    int m_recOff;               // +0x10
    uint m_window;              // +0x14
    int m_talking;              // +0x18
    int m_stopSent;             // +0x1c
    s_NspLoginAnswer m_login;   // +0x20
    char _33[5];
    unsigned char m_seq;        // +0x38
    char _39[3];
    uint m_bufSize;             // +0x3c
    char *m_buf;                // +0x40
    unsigned char *m_msg;       // +0x44
    ulong m_player;             // +0x48
    s_NSP_InputLevel m_level;   // +0x4c
};

struct s_SNDS_BufferFormat {
    ulong m_rate;               // +0x00
    ulong m_bits;               // +0x04
    ulong m_chans;              // +0x08
    int m_0c;
};

struct s_SNDS_InitData {
    int _00[0x434 / 4];
    ulong m_rate;               // +0x434
};

struct s_SNDS_PlayerInit {
    int m_00;                   // +0x00
    ulong m_flags;              // +0x04
    void *m_cb;                 // +0x08
    void *m_wake;               // +0x0c
};

struct s_SNDS_SoundParams {
    int m_group;                // +0x00
    ulong m_loop;               // +0x04
    float m_maxLo;              // +0x08
    float m_maxHi;              // +0x0c
    float m_minLo;              // +0x10
    float m_minHi;              // +0x14
};

struct s_SNDcbInfo {
    int m_00[3];                // +0x00  position
    int m_0c;                   // +0x0c
    int m_10[4];                // +0x10
    void *m_data;               // +0x20
    ulong m_size;               // +0x24
};

typedef void (*t_SNDcapture)(void *, ulong, void *);

extern HANDLE g_110cb9f0;
extern s_NetEventNode *g_10efce10;
extern s_NetMutex *g_10efce1c;
extern int g_10efce20;
extern float g_10efce24;
extern s_NSP_ClientInit g_10efce28;
extern int g_10efce40;
extern s_NspPlayer *g_10efce44;
extern s_SNDS_BufferFormat g_10efce48;
extern s_NSP_ServerInit g_10efce58;
extern struct s_NSP_ServerInit g_10efce58;
#define g_10efce64 (*(f_NspSend *)((char *)&g_10efce58 + 0xc))
#define g_10efce68 (*(ulong *)((char *)&g_10efce58 + 0x10))
#define g_10efce80 (*(int *)((char *)&g_10efce58 + 0x28))
extern float g_10efce84;
extern s_NspClient g_10efce88;
extern unsigned char *g_10efcedc;
extern int g_10efcee0;
extern int g_10efcee4;
extern struct s_NspClient g_10efce88;
#define g_10efcebc (*(s_VoiceEnc **)((char *)&g_10efce88 + 0x34))
extern "C" SpeexMode speex_nb_mode; // 0x10186358
extern "C" SpeexMode speex_wb_mode; // 0x10186540

void LG(ulong lvl, char *fmt, ...); // 0x10138220
int SNDS_GetHearableRatio(float *f);
int SNDS_GetSoundInfo(ulong snd, s_SNDS_SoundParams *p);
int SNDS_GetInitData(s_SNDS_InitData **p);
int SNDS_CreateCaptureBuffer(t_SNDcapture cb, void *user, s_SNDS_BufferFormat *fmt, ulong ms);
int SNDS_StartCapture();
int SNDS_Player_Create(s_SNDS_PlayerInit *init, int def, ulong *out);
s_VoiceEnc *LOG_10099490(uint mode, int unused, int rate); // 0x10099490
uint LOG_10099b60(ulong id, int notify); // 0x10099b60
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
void LOG_10130640(void *p, int n, int size, int c); // 0x10130640
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130970(s_NetMutex *m, int t); // 0x10130970
ulong LOG_101309a0(s_NetMutex *m); // 0x101309a0
ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
ulong LOG_10130d40(); // 0x10130d40
unsigned int LOG_10130f40(int id, ...); // 0x10130f40
void speex_bits_init(void *bits); // 0x1013e580
void speex_bits_destroy(void *bits); // 0x1013e5d0
void speex_bits_reset(SpeexBits *bits); // 0x1013e5f0
void speex_bits_read_from(SpeexBits *bits, char *bytes, int len); // 0x1013e620
int speex_bits_write(SpeexBits *bits, char *bytes, int max_len); // 0x1013e6c0
void speex_bits_insert_terminator(SpeexBits *bits); // 0x1013e970
void *speex_decoder_init(SpeexMode *mode); // 0x1013e9c0
int speex_encode(void *state, short *in, SpeexBits *bits); // 0x1013e9e0
void speex_decoder_destroy(void *state); // 0x1013ea00
int speex_decode(void *state, SpeexBits *bits, short *out); // 0x1013ea10
int speex_decoder_ctl(void *state, int request, void *ptr); // 0x1013ea50

void LOG_10099580(void *dst, ulong dstRate, int dstBits, ulong *outLen, void *src, ulong srcRate, int srcBits, ulong n); // 0x10099580
void LOG_10099670(s_VoiceEnc *dec, char *in, ulong inLen, short *out, ulong *outLen); // 0x10099670
void LOG_10099780(short *in, ulong samples, char *out, ulong *outLen); // 0x10099780
ulong LOG_10099840(void *data, ulong n, ulong rate, ulong bits, ulong window, ulong thresh, s_NSP_InputLevel *l); // 0x10099840
uint LOG_10099990(ulong id); // 0x10099990
uint LOG_10099c40(ulong from, int seq, void *data, ulong len); // 0x10099c40
int LOG_10099f10(s_NspLoginAnswer *a); // 0x10099f10
int LOG_10099ff0(s_NspLoginAnswer *a); // 0x10099ff0
uint LOG_1009a150(ulong id); // 0x1009a150
uint LOG_1009a2b0(ulong id, int seq, void *data, ulong len); // 0x1009a2b0
void LOG_1009a3d0(s_NspSource *p); // 0x1009a3d0
int LOG_1009a480(ulong msg, ulong id, ulong b, s_SNDcbInfo *info); // 0x1009a480
void LOG_1009a670(void *data, ulong len, void *user); // 0x1009a670

#define BES_FREE(x) if (x) { HeapFree(g_110cb9f0, 0, x); x = 0; }

// FUNCTION: LOGS 0x100991b0
uint LOG_100991b0(ulong id, void *data, int size)
{
    uint r = LOG_10130970(g_10efce1c, -1);
    if (r)
        return r;
    s_NetEventNode *p;
    for (p = g_10efce10; p; p = p->m_next)
        if ((ulong)p->m_event == id)
            goto found;
    LOG_101309a0(g_10efce1c);
    return 3;
found:
    BES_FREE(p->m_data);
    void *mem = HeapAlloc(g_110cb9f0, 0, size);
    p->m_data = mem;
    if (!mem) {
        p->m_size = (ulong)mem;
        LOG_101309a0(g_10efce1c);
        return 6;
    }
    LOG_1012ef80(p->m_data, data, size);
    p->m_size = size;
    LOG_10130a40((HANDLE)p->m_event, 1);
    return LOG_101309a0(g_10efce1c);
}

// FUNCTION: LOGS 0x10099280
uint LOG_10099280(ulong id, void *data, int *size)
{
    if (!size)
        return 5;
    uint r = LOG_10130970(g_10efce1c, -1);
    if (r)
        return r;
    s_NetEventNode *p;
    for (p = g_10efce10; p; p = p->m_next)
        if ((ulong)p->m_event == id)
            goto found;
    LOG_101309a0(g_10efce1c);
    return 3;
found:
    if (data && p->m_size <= (ulong)*size) {
        if (p->m_data && p->m_size) {
            LOG_1012ef80(data, p->m_data, p->m_size);
            *size = p->m_size;
            LOG_10130a40((HANDLE)p->m_event, 0);
            return LOG_101309a0(g_10efce1c);
        }
        *size = 0;
        LOG_101309a0(g_10efce1c);
        return 0x10b;
    }
    *size = p->m_size;
    LOG_101309a0(g_10efce1c);
    return 0xa;
}

// FUNCTION: LOGS 0x10099580
void LOG_10099580(void *dst, ulong dstRate, int dstBits, ulong *outLen, void *src, ulong srcRate, int srcBits, ulong n)
{
    if (dstBits == 8 && srcBits == 8) {
        if (dstRate >= srcRate) {
            if (src != dst)
                LOG_1012ef80(dst, src, n);
            *outLen = n;
            return;
        } else {
            uint acc = srcRate >> 1;
            char *d = (char *)dst;
            char *s = (char *)src;
            for (uint i = n; i > 0; i--, s++) {
                acc += dstRate;
                if (acc >= srcRate) {
                    *d = *s;
                    acc -= srcRate;
                    d++;
                }
            }
            *outLen = d - (char *)dst;
        }
    } else if (dstBits == 16 && srcBits == 16) {
        if (dstRate >= srcRate) {
            if (src != dst)
                LOG_1012ef80(dst, src, n * 2);
            *outLen = n;
            return;
        } else {
            uint acc = srcRate >> 1;
            short *d = (short *)dst;
            short *s = (short *)src;
            for (uint i = n; i > 0; i--, s++) {
                acc += dstRate;
                if (acc >= srcRate) {
                    *d = *s;
                    acc -= srcRate;
                    d++;
                }
            }
            *outLen = (char *)d - (char *)dst;
        }
    }
}

// STUB: LOGS 0x10099670 loop register allocation and stack slots
void LOG_10099670(s_VoiceEnc *dec, char *in, ulong inLen, short *out, ulong *outLen)
{
    ulong remain = *outLen;
    *outLen = 0;
    void *state = dec->m_state;
    ulong frame = dec->m_frame;
    ulong total = 0;
    SpeexBits *bits = &dec->m_bits;
    for (ulong pos = 0; pos < inLen; ) {
        if (remain < frame) {
            *outLen = total;
            return;
        }
        if ((in[pos] & 0xf0) != 0xf0)
            MessageBoxA(0, "invalid data on input", "NetSpeech system", 0);
        ulong n = (((unsigned char)in[pos] & 0xf) << 12) + (unsigned char)in[pos + 1];
        speex_bits_read_from(bits, in + pos + 2, n);
        speex_decode(state, bits, out);
        total += frame;
        remain -= frame;
        pos += n + 2;
        out += frame;
    }
    *outLen = total;
}

// FUNCTION: LOGS 0x10099780
void LOG_10099780(short *in, ulong samples, char *out, ulong *outLen)
{
    *outLen = 0;
    ulong remain = samples;
    s_VoiceEnc *e = g_10efcebc;
    ulong pos = 0;
    void *state = e->m_state;
    SpeexBits *bits = &e->m_bits;
    ulong frame = e->m_frame;
    if (remain >= frame) {
        short *src = in;
        do {
            speex_encode(state, src, bits);
            remain -= frame;
            src += frame;
            speex_bits_insert_terminator(bits);
            int n = speex_bits_write(bits, out + pos + 2, 2000);
            ulong v = n | 0xf000;
            out[pos] = (char)(v >> 8);
            out[pos + 1] = (char)v;
            pos += n + 2;
            speex_bits_reset(bits);
        } while (remain >= frame);
    }
    *outLen = pos;
}

// FUNCTION: LOGS 0x10099840
ulong LOG_10099840(void *data, ulong n, ulong rate, ulong bits, ulong window, ulong thresh, s_NSP_InputLevel *l)
{
    if (bits != 16 && bits != 8)
        return 0;
    ulong t = thresh;
    if (l && l->m_thresh < thresh && l->m_thresh)
        t = l->m_thresh;
    ulong limit = ((t >> 1) + 5) * window;
    ulong sum;
    if (bits == 16) {
        __asm {
            mov esi, data
            mov ecx, window
            inc esi                 // high bytes of the 16 bit samples
            xor eax, eax
            xor ebx, ebx
        first16:
            mov al, [esi]
            add esi, 2
            test al, 0x80
            je positive1
            neg al
        positive1:
            add ebx, eax
            loop first16
            mov edx, window
            shl edx, 1
            neg edx
            mov ecx, n
            sub ecx, window
            je done16
        slide16:
            cmp ebx, limit
            jae done16
            mov al, [esi + edx]
            test al, 0x80
            je positive2
            neg al
        positive2:
            sub ebx, eax
            mov al, [esi]
            test al, 0x80
            je positive3
            neg al
        positive3:
            add ebx, eax
            add esi, 2
            loop slide16
        done16:
            mov sum, ebx
        }
    } else if (bits == 8) {
        __asm {
            mov esi, data
            mov ecx, window
            xor eax, eax
            xor ebx, ebx
        first8:
            mov al, [esi]
            inc esi
            sub al, 0x80
            jae positive4
            neg al
        positive4:
            add ebx, eax
            loop first8
            mov edx, window
            neg edx
            mov ecx, n
            sub ecx, window
            je done8
        slide8:
            cmp ebx, limit
            jae done8
            mov al, [esi + edx]
            sub al, 0x80
            jae positive5
            neg al
        positive5:
            sub ebx, eax
            mov al, [esi]
            sub al, 0x80
            jae positive6
            neg al
        positive6:
            add ebx, eax
            inc esi
            loop slide8
        done8:
            mov sum, ebx
        }
    }
    if (l) {
        if (sum >= limit) {
            l->m_thresh = thresh >> 1;
            l->m_hang = 250 / (n * 1000 / rate) + 1;
            return 1;
        }
        if (l->m_hang) {
            l->m_hang--;
            return 1;
        }
        l->m_thresh = thresh;
        return 0;
    }
    return sum >= limit;
}
#pragma optimize("", on)

static __forceinline void NspSend(ulong to, int len)
{
    s_NspDesc d;
    d.m_data = (void *)g_10efce20;
    d.m_len = g_10efce80 + len;
    d.m_c = 1;
    g_10efce64(0x100, to, &d);
}

// FUNCTION: LOGS 0x10099990
uint LOG_10099990(ulong id)
{
    uint i;
    s_NspPlayer *p;
    for (i = 0, p = 0; i < g_10efce68 && !p; i++)
        if (!(g_10efce44[i].m_flags & 1))
            p = &g_10efce44[i];
    if (!p) {
        LG(3, "NSP_iSever_AddPlayer: can't establish new player (full)");
        return 4;
    }
    p->m_flags = 0xd;
    p->m_id = id;
    LOG_10130670(g_10efcedc, 0x13);
    s_NspLoginAnswer *a = (s_NspLoginAnswer *)g_10efcedc;
    a->m_type = 5;
    a->m_maxPlayers = (unsigned short)g_10efce58.m_maxPlayers;
    a->m_07 = (unsigned short)g_10efce58.m_14;
    a->m_samples = (unsigned short)g_10efce58.m_ms;
    a->m_snd1 = g_10efce58.m_snd1;
    a->m_snd2 = g_10efce58.m_snd2;
    a->m_rate = (unsigned short)g_10efce58.m_rate;
    a->m_codec = (unsigned char)g_10efce58.m_codec;
    a->m_quality = (unsigned char)g_10efce58.m_quality;
    NspSend(id, 0x13);
    for (i = 0; i < g_10efce68; i++) {
        if ((g_10efce44[i].m_flags & 1) && g_10efce44[i].m_id != id) {
            g_10efcedc[0] = 4;
            *(unsigned short *)(g_10efcedc + 1) = (unsigned short)id;
            NspSend(g_10efce44[i].m_id, 3);
            g_10efcedc[0] = 4;
            *(unsigned short *)(g_10efcedc + 1) = (unsigned short)g_10efce44[i].m_id;
            NspSend(id, 3);
        }
    }
    return 0;
}

// STUB: LOGS 0x10099c40 register allocation and block layout
uint LOG_10099c40(ulong from, int seq, void *data, ulong len)
{
    s_NspPlayer *p = 0;
    for (uint i = 0; i < g_10efce68; i++) {
        if ((g_10efce44[i].m_flags & 1) && g_10efce44[i].m_id == from)
            p = &g_10efce44[i];
        if (p)
            break;
    }
    if (!p)
        return 3;
    if (len)
        p->m_flags &= ~4;
    else
        p->m_flags |= 4;
    if (g_10efce58.m_mix != 2) {
        LG(3, "!NSP_iServer_AddVoiceData: unsupported mixing mode");
        return 7;
    }
    for (uint j = 0; j < g_10efce68; j++) {
        if ((g_10efce44[j].m_flags & 1) && g_10efce44[j].m_id != from) {
            s_NspDesc q;
            int r = ((f_NspQuery)g_10efce64)(1, g_10efce44[j].m_id, &q);
            if (r == 1) {
                float vol = 1.0f;
                SNDS_GetHearableRatio(&vol);
                vol *= g_10efce84;
                if (q.m_18 < vol && len) {
                    int need = len + 6;
                    if ((uint)need > (uint)g_10efce40) {
                        BES_FREE(*(void **)&g_10efce20);
                        g_10efce40 = need;
                        g_10efce20 = (int)HeapAlloc(g_110cb9f0, 0, g_10efce80 + need);
                        g_10efcedc = (unsigned char *)(g_10efce20 + g_10efce80);
                    }
                    g_10efcedc[0] = 2;
                    g_10efce44[j].m_seq++;
                    g_10efcedc[3] = g_10efce44[j].m_seq;
                    *(unsigned short *)(g_10efcedc + 1) = (unsigned short)from;
                    *(unsigned short *)(g_10efcedc + 4) = (unsigned short)len;
                    LOG_1012ef80(g_10efcedc + 6, data, len);
                    s_NspDesc d;
                    d.m_data = (void *)g_10efce20;
                    d.m_len = g_10efce80 + need;
                    d.m_c = 0;
                    g_10efce64(0x100, g_10efce44[j].m_id, &d);
                    g_10efce44[j].m_flags &= ~8;
                } else if (!(g_10efce44[j].m_flags & 8)) {
                    g_10efcedc[0] = 8;
                    *(unsigned short *)(g_10efcedc + 1) = (unsigned short)from;
                    s_NspDesc d;
                    d.m_data = (void *)g_10efce20;
                    d.m_len = g_10efce80 + 3;
                    d.m_c = 0;
                    g_10efce64(0x100, g_10efce44[j].m_id, &d);
                    g_10efce44[j].m_flags |= 8;
                }
            } else if (r == 2) {
                LOG_10099b60(from, 1);
                return 0;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10099f10
int LOG_10099f10(s_NspLoginAnswer *a)
{
    s_SNDS_InitData *sd;
    SNDS_GetInitData(&sd);
    LOG_10130670(&g_10efce48, 0x10);
    g_10efce48.m_rate = a->m_rate;
    g_10efce48.m_chans = 1;
    switch ((int)a->m_codec) {
    case 1:
        g_10efce48.m_bits = 8;
        break;
    case 2:
        g_10efce48.m_bits = 16;
        break;
    case 3:
        g_10efce48.m_bits = 16;
        break;
    }
    g_10efce88.m_window = g_10efce48.m_rate / 20;
    int r = SNDS_CreateCaptureBuffer(LOG_1009a670, 0, &g_10efce48, a->m_samples);
    if (r)
        return r;
    if (g_10efce48.m_rate != sd->m_rate) {
        g_10efce48.m_rate = sd->m_rate;
        r = SNDS_CreateCaptureBuffer(LOG_1009a670, 0, &g_10efce48, a->m_samples);
        if (r)
            return r;
    }
    LG(3, "!NSP_iCreateCaptureBuffer: error creating capture buffer");
    return r;
}

// FUNCTION: LOGS 0x10099ff0
int LOG_10099ff0(s_NspLoginAnswer *a)
{
    g_10efce88.m_src = (s_NspSource *)HeapAlloc(g_110cb9f0, 0, a->m_maxPlayers << 6);
    LOG_10130670(g_10efce88.m_src, a->m_maxPlayers << 6);
    g_10efce88.m_wait = 0;
    g_10efce88.m_login = *a;
    g_10efce88.m_stopSent = 1;
    LOG_10130670(&g_10efce48, 0x10);
    s_SNDS_PlayerInit init;
    LOG_10130670(&init, 0x10);
    init.m_00 = g_10efce28.m_10;
    init.m_cb = (void *)LOG_1009a480;
    init.m_flags = 0x20000000;
    if (!SNDS_Player_Create(&init, 0, &g_10efce88.m_player)) {
        LG(3, "NSP_iClient_LoginAnswer: Can't create SoundPlayer");
        return 4;
    }
    s_SNDS_SoundParams sp;
    SNDS_GetSoundInfo(a->m_snd1, &sp);
    g_10efce84 = sp.m_maxLo;
    SNDS_GetSoundInfo(a->m_snd2, &sp);
    g_10efce24 = sp.m_maxLo;
    g_10efcebc = LOG_10099490(a->m_codec, a->m_quality, a->m_rate);
    if (!LOG_10099f10(a))
        return 4;
    SNDS_StartCapture();
    return 0;
}

// FUNCTION: LOGS 0x1009a150
uint LOG_1009a150(ulong id)
{
    uint i = 0;
    s_NspSource *p = 0;
    for (; i < g_10efce88.m_login.m_maxPlayers && !p; i++)
        if ((g_10efce88.m_src[i].m_flags & 1) && g_10efce88.m_src[i].m_id == id)
            p = &g_10efce88.m_src[i];
    if (!p) {
        LG(3, "!NSP_iClient_DeletePlayer: unknown PlayerID");
        return 5;
    }
    p->m_flags &= 0x20;
    if (p->m_flags) {
        p->m_flags &= ~0x20;
        s_NspDesc d;
        d.m_14 = 0;
        g_10efce28.m_send(0x200, p->m_id, &d);
    }
    p->m_flags &= ~1;
    for (uint j = 0; j < p->m_count; j++) {
        BES_FREE(p->m_queue[j]->m_data);
        BES_FREE(p->m_queue[j]->m_0c);
        BES_FREE(p->m_queue[j]->m_14);
        BES_FREE(p->m_queue[j]);
    }
    s_VoiceEnc *dec = p->m_dec;
    if (dec) {
        uint type = g_10efce88.m_login.m_codec;
        if (type >= 2 && type <= 3) {
            speex_decoder_destroy(dec->m_state);
            speex_bits_destroy(&dec->m_bits);
        }
        HeapFree(g_110cb9f0, 0, dec);
    }
    return 0;
}

// FUNCTION: LOGS 0x1009a2b0
uint LOG_1009a2b0(ulong id, int seq, void *data, ulong len)
{
    s_NspSource *p = 0;
    for (uint i = 0; i < g_10efce88.m_login.m_maxPlayers && !p; i++) {
        if (g_10efce88.m_src[i].m_id == id && (g_10efce88.m_src[i].m_flags & 1))
            p = &g_10efce88.m_src[i];
    }
    if (!p)
        return 3;
    if (p->m_count >= 8) {
        LG(3, "!NSP_iClient_AddVoiceData: voice data queue is full");
        return 0xa;
    }
    s_NspPacket *q = (s_NspPacket *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NspPacket));
    p->m_queue[p->m_count] = q;
    LOG_10130670(q, sizeof(s_NspPacket));
    if (len) {
        q->m_time = LOG_10130d40();
        if (!(p->m_flags & 4)) {
            ulong d = q->m_time - p->m_lastTime;
            ulong s = g_10efce88.m_login.m_samples;
            if (d > s)
                d -= s;
            else
                d = s - d;
            p->m_jitter = p->m_jitter - (p->m_jitter >> 3) + d;
        }
        q->m_data = HeapAlloc(g_110cb9f0, 0, len);
        LOG_1012ef80(q->m_data, data, len);
        q->m_len = len;
        p->m_lastTime = q->m_time;
        p->m_flags = p->m_flags & (~4);
    }
    else {
        p->m_flags |= 4;
        p->m_08++;
    }
    p->m_count++;
    return 0;
}

// FUNCTION: LOGS 0x1009a3d0
void LOG_1009a3d0(s_NspSource *p)
{
    if (!p->m_count)
        return;
    if (!p->m_queue[0]->m_data)
        p->m_08--;
    else {
        HeapFree(g_110cb9f0, 0, p->m_queue[0]->m_data);
        p->m_queue[0]->m_data = 0;
    }
    BES_FREE(p->m_queue[0]->m_0c);
    BES_FREE(p->m_queue[0]->m_14);
    BES_FREE(p->m_queue[0]);
    uint i;
    for (i = 0; i < p->m_count - 1; i++)
        p->m_queue[i] = p->m_queue[i + 1];
    p->m_queue[i] = 0;
    p->m_count--;
}

// STUB: LOGS 0x1009a480 register allocation
int LOG_1009a480(ulong msg, ulong id, ulong b, s_SNDcbInfo *info)
{
    s_NspSource *p = 0;
    for (uint i = 0; i < g_10efce88.m_login.m_maxPlayers && !p; i++)
        if ((g_10efce88.m_src[i].m_flags & 1) && g_10efce88.m_src[i].m_id == id)
            p = &g_10efce88.m_src[i];
    if (!p)
        return 0;
    s_NspDesc d;
    s_NspDesc q2;
    if (msg & 0x80000000) {
        LG(3, "NSP_SNDS_PlayerCallback: SNDS_CALLBACK_RELEASE_DATA");
        if (p->m_flags & 0x10)
            LOG_1009a3d0(p);
        if (p->m_flags & 0x20) {
            p->m_flags &= ~0x20;
            d.m_14 = 0;
            g_10efce28.m_send(0x200, p->m_id, &d);
        }
        p->m_flags &= 0xffffffed;
        return 1;
    }
    if ((msg & 2) || (msg & 1)) {
        switch (((f_NspQuery)g_10efce28.m_send)(1, p->m_id, &q2)) {
        case 1:
            if (msg & 2)
                info->m_0c = *(int *)&q2.m_18;
            if (msg & 1) {
                info->m_00[0] = *(int *)&q2.m_pos[0];
                info->m_00[1] = *(int *)&q2.m_pos[1];
                info->m_00[2] = *(int *)&q2.m_pos[2];
            }
            break;
        case 2:
            LG(3, "NSP_SNDS_PlayerCallback: player removed by the game");
            return 0;
        }
    }
    if (msg & 0x40) {
        p->m_flags &= ~0x10;
        if (!p->m_count) {
            LG(3, "NSP_SNDS_PlayerCallback: No sound data");
            return 0;
        }
        s_NspPacket *q = p->m_queue[0];
        if (!q->m_data) {
            LG(3, "NSP_SNDS_PlayerCallback: StopBuffer");
            LOG_1009a3d0(p);
            return 0;
        }
        switch (g_10efce88.m_login.m_codec) {
        case 1: {
            ulong n = q->m_len;
            if (n > info->m_size)
                n = info->m_size;
            LOG_1012ef80(info->m_data, q->m_data, n);
            break;
        }
        case 2:
        case 3:
            info->m_size >>= 1;
            LOG_10099670(p->m_dec, (char *)q->m_data, q->m_len, (short *)info->m_data, &info->m_size);
            info->m_size <<= 1;
            break;
        }
        LOG_1009a3d0(p);
    }
    return 1;
}

// STUB: LOGS 0x1009a670 register allocation and loop layout
void LOG_1009a670(void *data, ulong len, void *user)
{
    int rec = g_10efce88.m_rec;
    if (g_10efce88.m_recOff)
        g_10efce88.m_rec = 0;
    uint i = 0;
    int talking = 0;
    s_NspDesc d;
    s_NspDesc q;
    do {
        if (i >= g_10efce88.m_login.m_maxPlayers)
            break;
        if (g_10efce88.m_src[i].m_flags & 1) {
            if (g_10efce88.m_src[i].m_id == g_10efce28.m_id)
                LG(3, "NSP_SNDS_CaptureCallback: PlayerID should not be equal to local player");
            switch (((f_NspQuery)g_10efce28.m_send)(1, g_10efce88.m_src[i].m_id, &q)) {
            case 1: {
                float vol = 1.0f;
                SNDS_GetHearableRatio(&vol);
                float v = g_10efce84 * vol;
                if (q.m_18 < v && q.m_10 && q.m_8)
                    talking = 1;
                break;
            }
            case 2:
                LG(3, "GameCallback: Player is dead?");
                LOG_1009a150(g_10efce88.m_src[i].m_id);
                break;
            }
        }
        i++;
    } while (!talking);
    if (talking) {
        if (rec && talking)
            goto send;
        if (g_10efce28.m_04 == 2) {
            ulong vad;
            if (g_10efce48.m_bits != 8)
                vad = LOG_10099840(data, len >> 1, g_10efce48.m_rate, 16, g_10efce88.m_window, g_10efce28.m_08,
                    &g_10efce88.m_level);
            else
                vad = LOG_10099840(data, len, g_10efce48.m_rate, 8, g_10efce88.m_window, g_10efce28.m_08,
                    &g_10efce88.m_level);
            if (vad)
                goto send;
        }
    } else
        LOG_10130670(&g_10efce88.m_level, 8);
    if (g_10efce88.m_talking) {
        if (!g_10efce88.m_stopSent) {
            LG(3, "NSP_SNDS_CaptureCallback: sending NSP_MSG_STOPDATA");
            g_10efce88.m_msg[0] = 7;
            d.m_data = g_10efce88.m_buf;
            d.m_len = g_10efce28.m_14 + 1;
            d.m_c = 0;
            g_10efce28.m_send(0x100, g_10efce28.m_id, &d);
            g_10efce88.m_stopSent = 1;
        }
        g_10efce28.m_send(0x20, g_10efce88.m_src[i].m_id, &q);
        g_10efce88.m_talking = 0;
    }
    return;
send:
    ulong need = len + 4;
    if (need > g_10efce88.m_bufSize) {
        BES_FREE(g_10efce88.m_buf);
        g_10efce88.m_bufSize = need;
        g_10efce88.m_buf = (char *)HeapAlloc(g_110cb9f0, 0, g_10efce28.m_14 + need);
        g_10efce88.m_msg = (unsigned char *)(g_10efce88.m_buf + g_10efce28.m_14);
    }
    switch (g_10efce88.m_login.m_codec) {
    case 1:
        LOG_10099580(g_10efce88.m_msg + 4, g_10efce88.m_login.m_rate, 8, &len, data, g_10efce48.m_rate,
            g_10efce48.m_bits, len);
        break;
    case 2:
    case 3:
        LOG_10099580(data, g_10efce88.m_login.m_rate, 16, &len, data, g_10efce48.m_rate, g_10efce48.m_bits, len);
        LOG_10099780((short *)data, len >> 1, (char *)g_10efce88.m_msg + 4, &len);
        break;
    }
    g_10efce88.m_msg[0] = 1;
    *(unsigned short *)(g_10efce88.m_msg + 2) = (unsigned short)len;
    g_10efce88.m_seq++;
    g_10efce88.m_msg[1] = g_10efce88.m_seq;
    d.m_data = g_10efce88.m_buf;
    d.m_len = g_10efce28.m_14 + len + 4;
    d.m_c = 0;
    g_10efce28.m_send(0x100, g_10efce28.m_id, &d);
    if (!g_10efce88.m_talking)
        g_10efce28.m_send(0x10, g_10efce88.m_src[i].m_id, &q);
    g_10efce88.m_stopSent = 0;
    g_10efce88.m_talking = 1;
}

// FUNCTION: LOGS 0x1009aa30
ulong NSP_Server_Init(s_NSP_ServerInit *init)
{
    LG(3, "NSP_Server_Init()");
    if (g_10efcee0)
        return 1;
    if (!init->m_codec || init->m_codec > 3)
        return 5;
    LOG_10130f40(0x13131313, "NetSpeach");
    g_10efce58 = *init;
    g_10efce44 = (s_NspPlayer *)HeapAlloc(g_110cb9f0, 0, init->m_maxPlayers * sizeof(s_NspPlayer));
    LOG_10130670(g_10efce44, init->m_maxPlayers * sizeof(s_NspPlayer));
    g_10efce40 = 0x400;
    g_10efce20 = (int)HeapAlloc(g_110cb9f0, 0, init->m_bufSize + 0x400);
    g_10efcedc = (unsigned char *)(g_10efce20 + init->m_bufSize);
    s_SNDS_SoundParams sp;
    SNDS_GetSoundInfo(init->m_snd1, &sp);
    g_10efce84 = sp.m_maxLo;
    SNDS_GetSoundInfo(init->m_snd2, &sp);
    g_10efce24 = sp.m_maxLo;
    ulong codec = init->m_codec;
    if (codec == 2 || codec == 3) {
        SpeexMode *mode;
        switch (codec) {
        case 2:
            mode = &speex_nb_mode;
            g_10efce58.m_rate = 8000;
            break;
        case 3:
            mode = &speex_wb_mode;
            g_10efce58.m_rate = 16000;
            break;
        }
        void *st = speex_decoder_init(mode);
        uint frame;
        speex_decoder_ctl(st, 3, &frame);
        speex_decoder_destroy(st);
        uint n = init->m_ms * g_10efce58.m_rate / 1000;
        if (n % frame)
            g_10efce58.m_ms = (n / frame + 1) * frame * 1000 / g_10efce58.m_rate;
    }
    g_10efcee0 = 1;
    return 0;
}

// FUNCTION: LOGS 0x1009ad10
ulong NSP_Server_PutMessage(ulong id, void *msg, ulong *size)
{
    unsigned char *m = (unsigned char *)msg;
    ulong n;
    if (!g_10efcee0) {
        switch (m[0]) {
        case 4:
        case 6:
            n = 3;
            break;
        case 1:
            n = *(unsigned short *)(m + 2) + 4;
            break;
        case 2:
            n = *(unsigned short *)(m + 4) + 6;
            break;
        case 7:
            n = 1;
            break;
        default:
            LG(3, "!NSP_Server_PutMessage: unknown message ID");
            *size = 1;
            return 5;
        }
        LG(3, "!NSP_Server_PutMessage: The server is not initialized");
        *size = n;
        return 9;
    }
    switch (m[0]) {
    case 4:
        LG(3, "NSP_Server_PutMessage: NSP_MSG_LOGINREQUEST ");
        LOG_10099990(*(unsigned short *)(m + 1));
        n = 3;
        break;
    case 6:
        LG(3, "NSP_Server_PutMessage: NSP_MSG_LOGOUT ");
        LOG_10099b60(*(unsigned short *)(m + 1), 1);
        n = 3;
        break;
    case 1:
        LG(3, "NSP_Server_PutMessage: NSP_MSG_VOICEDATA ");
        LOG_10099c40(id, m[1], m + 4, *(unsigned short *)(m + 2));
        n = *(unsigned short *)(m + 2) + 4;
        break;
    case 2:
        LG(3, "NSP_Server_PutMessage: NSP_MSG_VOICEDATA2");
        LOG_10099c40(*(unsigned short *)(m + 1), m[3], m + 6, *(unsigned short *)(m + 4));
        n = *(unsigned short *)(m + 4) + 6;
        break;
    case 7:
        LG(3, "NSP_Server_PutMessage: NSP_MSG_STOPDATA");
        LOG_10099c40(id, 0, 0, 0);
        n = 1;
        break;
    default:
        LG(3, "!NSP_Server_PutMessage: unknown message ID");
        *size = 1;
        return 5;
    }
    *size = n;
    return 0;
}

static inline s_VoiceEnc *NSP_CreateDecoder(int codec)
{
    s_VoiceEnc *e;
    switch (codec) {
    case 1:
        return 0;
    case 2:
        e = (s_VoiceEnc *)HeapAlloc(g_110cb9f0, 0, sizeof(s_VoiceEnc));
        LOG_10130670(e, sizeof(s_VoiceEnc));
        e->m_state = speex_decoder_init(&speex_nb_mode);
        break;
    case 3:
        e = (s_VoiceEnc *)HeapAlloc(g_110cb9f0, 0, sizeof(s_VoiceEnc));
        LOG_10130670(e, sizeof(s_VoiceEnc));
        e->m_state = speex_decoder_init(&speex_wb_mode);
        break;
    default:
        return 0;
    }
    speex_decoder_ctl(e->m_state, 3, &e->m_frame);
    speex_bits_init(&e->m_bits);
    return e;
}

static __forceinline s_VoiceEnc *NSP_NewDecoder(int codec)
{
    s_VoiceEnc *e;
    switch (codec) {
    case 1:
        return 0;
    case 2:
        e = (s_VoiceEnc *)HeapAlloc(g_110cb9f0, 0, sizeof(s_VoiceEnc));
        LOG_10130670(e, sizeof(s_VoiceEnc));
        e->m_state = speex_decoder_init(&speex_nb_mode);
        speex_decoder_ctl(e->m_state, 3, &e->m_frame);
        speex_bits_init(&e->m_bits);
        return e;
    case 3:
        e = (s_VoiceEnc *)HeapAlloc(g_110cb9f0, 0, sizeof(s_VoiceEnc));
        LOG_10130670(e, sizeof(s_VoiceEnc));
        e->m_state = speex_decoder_init(&speex_wb_mode);
        speex_decoder_ctl(e->m_state, 3, &e->m_frame);
        speex_bits_init(&e->m_bits);
        return e;
    }
    return 0;
}

static __forceinline void NSP_AddPlayer(ulong id)
{
    uint i = 0;
    s_NspSource *p = 0;
    for (; i < g_10efce88.m_login.m_maxPlayers && !p; i++)
        if (!(g_10efce88.m_src[i].m_flags & 1))
            p = &g_10efce88.m_src[i];
    if (!p) {
        LG(3, "!NSP_iClient_AddPlayer: can't add player (not empty slot)");
        return;
    }
    LOG_10130670(p, sizeof(s_NspSource));
    p->m_flags = 5;
    p->m_id = id;
    p->m_jitter = 0x320;
    p->m_dec = NSP_NewDecoder(g_10efce88.m_login.m_codec);
}

static __forceinline void NSP_Logout(ulong id)
{
    if (g_10efce28.m_id == id) {
        for (uint i = 0; i < g_10efce88.m_login.m_maxPlayers; i++)
            if (g_10efce88.m_src[i].m_flags & 1)
                LOG_1009a150(g_10efce88.m_src[i].m_id);
        g_10efce88.m_gone = 1;
    } else
        LOG_1009a150(id);
}

// FUNCTION: LOGS 0x1009b220
ulong NSP_Client_PutMessage(void *msg, ulong *size)
{
    unsigned char *m = (unsigned char *)msg;
    ulong n;
    if (!g_10efcee4 || (g_10efce88.m_wait && m[0] != 5)) {
        switch (m[0]) {
        case 4:
        case 6:
        case 8:
            n = 3;
            break;
        case 5:
            n = 0x13;
            break;
        case 2:
            n = *(unsigned short *)(m + 4) + 6;
            break;
        default:
            LG(3, "!NSP_Client_PutMessage: unknown message ID");
            n = 1;
            break;
        }
        *size = n;
        if (g_10efcee4) { // sic: the two messages are swapped in the original
            LG(3, "!NSP_Client_PutMessage: Client not initialized");
            return 9;
        }
        LG(3, "!NSP_Client_PutMessage: Client is waiting NSP_MSG_LOGINANSWER message");
        return 5;
    }
    switch (m[0]) {
    case 4:
        LG(3, "NSP_Client_PutMessage: NSP_MSG_LOGINREQUEST");
        NSP_AddPlayer(*(unsigned short *)(m + 1));
        n = 3;
        break;
    case 5:
        LG(3, "NSP_Client_PutMessage: NSP_MSG_LOGINANSWER");
        LOG_10099ff0((s_NspLoginAnswer *)m);
        n = 0x13;
        break;
    case 6:
        LG(3, "NSP_Client_PutMessage: NSP_MSG_LOGOUT");
        NSP_Logout(*(unsigned short *)(m + 1));
        n = 3;
        break;
    case 2:
        LG(3, "NSP_Client_PutMessage: NSP_MSG_VOICEDATA2");
        LOG_1009a2b0(*(unsigned short *)(m + 1), m[3], m + 6, *(unsigned short *)(m + 4));
        n = *(unsigned short *)(m + 4) + 6;
        break;
    case 8:
        LG(3, "NSP_Client_PutMessage: NSP_MSG_STOPDATA2");
        LOG_1009a2b0(*(unsigned short *)(m + 1), 0, 0, 0);
        n = 3;
        break;
    default:
        LG(3, "!NSP_Client_PutMessage: unknown message ID");
        *size = 1;
        return 5;
    }
    *size = n;
    return 0;
}
