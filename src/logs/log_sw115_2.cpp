// logs.dll: small exports, list 115 (shadow map, net speech, OSI).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ShmLayer {
    int _00[10];
    void *m_28;                 // +0x28
};

extern HANDLE g_110cb9f0;

class c_SHM {
public:
    c_Vector3 m_org;            // +0x00
    int _0c[3];
    int m_ix, m_iy, m_iz;       // +0x18
    c_Vector3 m_pos;            // +0x24
    float m_w[8];               // +0x30
    int _50[3];
    c_Vector3 m_scale;          // +0x5c
    int _68[3];
    unsigned int m_nLayer;      // +0x74
    s_ShmLayer *m_layer;        // +0x78

    ~c_SHM()
    {
        for (unsigned int i = 0; i < m_nLayer; i++)
            BES_FREE(m_layer[i].m_28);
        BES_FREE(m_layer);
    }
};

extern HANDLE g_110cb9f0;
extern c_SHM *g_10372928;

// FUNCTION: LOGS 0x10084970
void COM_SHM_InitPos(c_Vector3 *pos)
{
    c_SHM *s = g_10372928;
    if (!s)
        return;
    s->m_pos = *pos;
    float fx = (pos->x - s->m_org.x) * s->m_scale.x;
    float fy = (pos->y - s->m_org.y) * s->m_scale.y;
    float fz = (pos->z - s->m_org.z) * s->m_scale.z;
    int ix = (int)fx;
    s->m_ix = ix;
    int iy = (int)fy;
    s->m_iy = iy;
    int iz = (int)fz;
    s->m_iz = iz;
    float dx = fx - ix;
    float dy = fy - iy;
    float dz = fz - iz;
    float cx = 1.0f - dx;
    float cy = 1.0f - dy;
    float cz = 1.0f - dz;
    s->m_w[0] = cz * cy * cx;
    s->m_w[1] = cz * cy * dx;
    s->m_w[2] = cz * dy * dx;
    s->m_w[3] = dz * dy * dx;
    s->m_w[4] = cz * cx * dy;
    s->m_w[5] = cx * dz * dy;
    s->m_w[6] = cy * cx * dz;
    s->m_w[7] = cy * dz * dx;
}

// STUB: LOGS 0x10085af0 register allocation
void COM_SHM_Release()
{
    c_SHM *s = g_10372928;
    if (s) {
        delete s;
        g_10372928 = 0;
    }
}

struct s_NspPlayer {
    ulong m_id;                 // +0x00
    int _04[10];
    unsigned char m_flags;      // +0x2c
    char _2d[3];
};

struct s_NspDesc {
    void *m_data;               // +0x00
    int m_len;                  // +0x04
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int _18[4];
};

typedef void (*f_NspSend)(int, ulong, s_NspDesc *);

struct s_NSP_ClientInit {
    ulong m_id;                 // +0x00
    int _04[2];
    f_NspSend m_send;           // +0x0c
    int m_10;
    int m_14;                   // +0x14
};

void LG(ulong lvl, char *fmt, ...); // 0x10138220
int SNDS_StopCapture(); // 0x1011b950
int SNDS_ReleaseCaptureBuffer(); // 0x1011b8c0
int SNDS_Player_Destroy(ulong id); // 0x1011b130
int SNDS_Player_RenderFrame(ulong id); // 0x1011b0b0
struct s_SNDS_BufferFormat {
    ulong m_rate;               // +0x00
    ulong m_bits;               // +0x04
    ulong m_chans;              // +0x08
    int m_0c;
};
int SNDS_PlayBuffer(ulong id, ulong snd, void *a, ulong b, ulong c, s_SNDS_BufferFormat *fmt, ulong d); // 0x1011b450
unsigned int LOG_10099b60(ulong id, int notify); // 0x10099b60
void LOG_10130670(void *p, ulong n); // 0x10130670
ulong LOG_10130d40(); // 0x10130d40
unsigned int LOG_10130f40(int id, ...); // 0x10130f40
void speex_bits_destroy(void *bits); // 0x1013e5d0
void speex_encoder_destroy(void *state); // 0x1013e9d0

extern int g_10efce20;
extern s_NspPlayer *g_10efce44;
extern struct s_NSP_ServerInit g_10efce58;
#define g_10efce64 (*(f_NspSend *)((char *)&g_10efce58 + 0xc))
#define g_10efce68 (*(ulong *)((char *)&g_10efce58 + 0x10))
#define g_10efce80 (*(int *)((char *)&g_10efce58 + 0x28))
extern unsigned char *g_10efcedc;
extern int g_10efcee0;
extern int g_10efcee4;

// STUB: LOGS 0x1009abe0 desc store order
ulong NSP_Server_Close()
{
    LG(3, "NSP_Server_Close()");
    if (!g_10efcee0)
        return 9;
    SNDS_StopCapture();
    for (unsigned int i = 0; i < g_10efce68; i++)
        if (g_10efce44[i].m_flags & 1) {
            LOG_10099b60(g_10efce44[i].m_id, 0);
            g_10efcedc[0] = 6;
            *(unsigned short *)(g_10efcedc + 1) = (unsigned short)g_10efce44[i].m_id;
            s_NspDesc d;
            d.m_data = (void *)g_10efce20;
            d.m_len = g_10efce80 + 3;
            d.m_c = 1;
            g_10efce64(0x100, g_10efce44[i].m_id, &d);
        }
    BES_FREE(*(void **)&g_10efce20);
    BES_FREE(g_10efce44);
    g_10efcee0 = 0;
    LOG_10130f40(0x13131313);
    return 0;
}

struct s_NspEncoder;
struct s_NspSource {
    void *m_data;               // +0x00
    unsigned int m_flags;       // +0x04
    int _08;
    int m_0c;                   // +0x0c
    int _10;
    ulong *m_time;              // +0x14
    int _18[7];
    unsigned int m_34;          // +0x34
    int _38[2];
};

struct s_NspClient {            // 0x10efce88, 0x54 bytes
    s_NspSource *m_src;         // +0x00
    int m_04;                   // +0x04  (0x10efce8c)
    int m_08;                   // +0x08  (0x10efce90)
    int _0c[3];
    int m_18;                   // +0x18  (0x10efcea0)
    int _1c;
    char _20;
    char _21[0x33];
};

extern s_NspClient g_10efce88;
extern struct s_SNDS_BufferFormat g_10efce48;
#define g_10efce48 ((int *)&g_10efce48)
extern s_NSP_ClientInit g_10efce28;
extern struct s_NspClient g_10efce88;
#define g_10efcea9 (*(unsigned short *)((char *)&g_10efce88 + 0x21))
#define g_10efceab (*(unsigned short *)((char *)&g_10efce88 + 0x23))
#define g_10efcead (*(unsigned short *)((char *)&g_10efce88 + 0x25))
#define g_10efceb1 (*(ulong *)((char *)&g_10efce88 + 0x29))
#define g_10efceb9 (*(unsigned char *)((char *)&g_10efce88 + 0x31))
#define g_10efcebc (*(void ***)((char *)&g_10efce88 + 0x34))
#define g_10efcec4 (*(int *)((char *)&g_10efce88 + 0x3c))
#define g_10efcec8 (*(char **)((char *)&g_10efce88 + 0x40))
#define g_10efcecc (*(unsigned char **)((char *)&g_10efce88 + 0x44))
#define g_10efced0 (*(ulong *)((char *)&g_10efce88 + 0x48))

// FUNCTION: LOGS 0x1009afb0
ulong NSP_Client_Init(s_NSP_ClientInit *init)
{
    LG(3, "NSP_Client_Init()");
    if (g_10efcee4)
        return 1;
    if (!g_10efcee0)
        LOG_10130f40(0x13131313, "NetSpeach");
    LOG_10130670(&g_10efce88, 0x54);
    LOG_10130670(g_10efce48, 0x10);
    g_10efcec4 = 0x400;
    g_10efcec8 = (char *)HeapAlloc(g_110cb9f0, 0, init->m_14 + 0x400);
    g_10efcecc = (unsigned char *)(g_10efcec8 + init->m_14);
    g_10efce28 = *init;
    g_10efce88.m_04 = 1;
    LOG_10130670(g_10efcecc, 3);
    g_10efcecc[0] = 4;
    *(unsigned short *)(g_10efcecc + 1) = (unsigned short)g_10efce28.m_id;
    s_NspDesc d;
    d.m_data = g_10efcec8;
    d.m_len = g_10efce28.m_14 + 3;
    d.m_c = 1;
    g_10efce28.m_send(0x100, g_10efce28.m_id, &d);
    g_10efcee4 = 1;
    return 0;
}

// FUNCTION: LOGS 0x1009b0c0
ulong NSP_Client_Close()
{
    LG(3, "NSP_Client_Close()");
    if (!g_10efcee4)
        return 9;
    SNDS_ReleaseCaptureBuffer();
    if (!g_10efce88.m_04) {
        if (!g_10efce88.m_08) {
            LOG_10130670(g_10efcecc, 3);
            g_10efcecc[0] = 6;
            *(unsigned short *)(g_10efcecc + 1) = (unsigned short)g_10efce28.m_id;
            s_NspDesc d;
            d.m_data = g_10efcec8;
            d.m_len = g_10efce28.m_14 + 3;
            d.m_c = 1;
            g_10efce28.m_send(0x100, g_10efce28.m_id, &d);
        }
        SNDS_Player_Destroy(g_10efced0);
        void **enc = g_10efcebc;
        if (enc) {
            unsigned int type = g_10efceb9;
            if (type >= 2 && type <= 3) {
                speex_encoder_destroy(enc[0]);
                speex_bits_destroy(enc + 1);
            }
            HeapFree(g_110cb9f0, 0, enc);
        }
        BES_FREE(g_10efce88.m_src);
    }
    BES_FREE(g_10efcec8);
    g_10efcee4 = 0;
    if (!g_10efcee0)
        LOG_10130f40(0x13131313);
    return 0;
}

// FUNCTION: LOGS 0x1009b580
ulong NSP_Client_DoTick()
{
    if (!g_10efcee4)
        return 9;
    if (g_10efce88.m_04)
        return 0;
    ulong now = LOG_10130d40();
    for (unsigned int i = 0; i < g_10efcead; i++) {
        s_NspSource *p = &g_10efce88.m_src[i];
        if ((p->m_flags & 3) == 1 && p->m_0c
            && *p->m_time + (p->m_34 >> 3) * 2 + g_10efcea9 < now) {
            s_SNDS_BufferFormat fmt;
            switch (g_10efceb9) {
            case 2:
            case 3:
                fmt.m_bits = 0x10;
                fmt.m_chans = 1;
                fmt.m_rate = g_10efceab;
                fmt.m_0c = g_10efcea9;
                break;
            case 1:
                fmt.m_bits = 8;
                fmt.m_chans = 1;
                fmt.m_rate = g_10efceab;
                fmt.m_0c = g_10efcea9;
                break;
            }
            LG(3, "NSP_Client_DoTick(): SNDS_PlayBuffer");
            p->m_flags |= 0x12;
            SNDS_PlayBuffer(g_10efced0, g_10efceb1, p->m_data, 0, 0x80000000, &fmt, 3);
            if (p->m_flags & 2) {
                p->m_flags |= 0x20;
                s_NspDesc d;
                d.m_14 = 1;
                g_10efce28.m_send(0x200, (ulong)p->m_data, &d);
            }
        }
    }
    if (g_10efce88.m_18)
        g_10efce88.m_18 = 1;
    SNDS_Player_RenderFrame(g_10efced0);
    return 0;
}

extern float g_10efcefc;
extern char g_10efcf00[];

// STUB: LOGS 0x100a1c10 original copies varargs with inline asm, ours uses vsprintf
void OSI_Set(char *fmt, ...)
{
    char buf[1000];
    va_list va;
    va_start(va, fmt);
    vsprintf(buf, fmt, va);
    va_end(va);
    buf[99] = 0;
    strcpy(g_10efcf00, buf);
    g_10efcefc = 3.0f;
}
