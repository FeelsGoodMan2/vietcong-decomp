// logs.dll: voice encoder setup and GameSpy server shutdown.
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned int uint;

#define NET_OK(r) ((r) == 0 || (r) == 0x10b || (r) == 0xa)

struct SpeexMode { int _00; };
struct qr_implementation_s;

struct s_VoiceEnc {
    void *m_state;              // +0x00
    int m_bits[9];              // +0x04
    int m_frame;                // +0x28
};

struct s_SpyConn {
    int _00[0x10c / 4];
    int m_10c;                  // +0x10c
    int _110[0x28];
    qr_implementation_s *m_qr;  // +0x1b0
};

extern "C" SpeexMode speex_nb_mode; // 0x10186358
extern "C" SpeexMode speex_wb_mode; // 0x10186540
extern int g_10efce0c;
extern HANDLE g_110cb9f0;

void NET_Trace(char *fmt, ...); // 0x100e8a60
void LOG_10130670(void *p, ulong n); // 0x10130670
extern "C" {
void speex_bits_init(void *bits); // 0x1013e580
void *speex_encoder_init(SpeexMode *mode); // 0x1013e9b0
int speex_encoder_ctl(void *state, int request, void *ptr); // 0x1013ea30
}
void qr_send_exiting(qr_implementation_s *qrec); // 0x101493e0
void qr_shutdown(qr_implementation_s *qrec); // 0x10149400
uint LOG_10096e10(void *h, s_SpyConn **out); // 0x10096e10
uint LOG_10096f00(void *h, int a); // 0x10096f00

// FUNCTION: LOGS 0x10099490
s_VoiceEnc *LOG_10099490(uint mode, int unused, int rate)
{
    switch (mode) {
    case 1:
        return 0;
    case 3:
    case 2:
        break;
    default:
        return 0;
    }
    s_VoiceEnc *e = (s_VoiceEnc *)HeapAlloc(g_110cb9f0, 0, sizeof(s_VoiceEnc));
    LOG_10130670(e, sizeof(s_VoiceEnc));
    if (mode == 2)
        e->m_state = speex_encoder_init(&speex_nb_mode);
    else
        e->m_state = speex_encoder_init(&speex_wb_mode);
    speex_encoder_ctl(e->m_state, 3, &e->m_frame);
    int v = 3;
    speex_encoder_ctl(e->m_state, 0x10, &v);
    v = rate;
    speex_encoder_ctl(e->m_state, 0x18, &v);
    v = 1;
    speex_encoder_ctl(e->m_state, 0xc, &v);
    v = 0x1f40;
    speex_encoder_ctl(e->m_state, 0x20, &v);
    v = 1;
    speex_encoder_ctl(e->m_state, 0x22, &v);
    speex_bits_init(e->m_bits);
    return e;
}

inline uint SPY_Lock(void *h, s_SpyConn **out)
{
    if (!out)
        return 5;
    return LOG_10096e10(h, out);
}

// FUNCTION: LOGS 0x10098530
uint LOG_10098530(void *h)
{
    s_SpyConn *c;
    NET_Trace("SPY_StopGameServer( 0x%04x )", h);
    uint r = SPY_Lock(h, &c);
    if (!NET_OK(r)) {
        NET_Trace("!SPY_StopGameServer( 0x%04x ) #1", h);
        return r;
    }
    if (!c->m_10c) {
        if (g_10efce0c)
            LOG_10096f00(h, 1);
        NET_Trace("!SPY_StopGameServer( 0x%04x ) #2", h);
        return 9;
    }
    qr_send_exiting(c->m_qr);
    qr_shutdown(c->m_qr);
    c->m_10c = 0;
    c->m_qr = 0;
    if (!g_10efce0c)
        r = 9;
    else
        r = LOG_10096f00(h, 1);
    NET_Trace("SPY_StopGameServer( 0x%04x ) #3", h);
    return r;
}
