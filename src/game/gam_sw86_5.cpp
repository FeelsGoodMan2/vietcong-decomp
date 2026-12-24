// Swarm worker 86: apply the control colours and sensitivities read from the options.
#include <string.h>

struct s_GAM_rgba {
    unsigned char m_0, m_1, m_2, m_3;
};
struct s_GAM_ctrls {
    int m_code;
    union {
        float f;
        int i;
        s_GAM_rgba c;
    } v;
};
struct s_GAM_Controls {
    unsigned char m_0;
    unsigned char _01;
    unsigned char m_2;
    unsigned char _03;
    unsigned char m_4;
    unsigned char _05;
    unsigned char m_6;
    unsigned char _07;
    unsigned char m_8;
    unsigned char _09;
    unsigned char m_a;
    unsigned char _0b;
    unsigned char m_c;
    unsigned char _0d;
    unsigned char m_e;
    unsigned char _0f;
    s_GAM_rgba m_rgb[(0x104 - 0x10) / 4];           // +0x10
    float m_104;
    float m_108;
    int m_10c;
    int m_110;
    char _114[0x1a4 - 0x114];
};
void GAM_CopyRgba(s_GAM_rgba *dst, s_GAM_rgba *src); // 0x101b38d0
void GAM_set_Controls_Properties(s_GAM_Controls *c); // 0x10137ee0

static __forceinline void GAM_SetRgba86(s_GAM_rgba *dst, s_GAM_rgba *src)
{
    dst->m_2 = src->m_2;
    dst->m_3 = src->m_3;
    dst->m_0 = src->m_0;
    dst->m_1 = src->m_1;
}
#define RGB_AT(o) s.m_rgb[((o) - 0x10) / 4]

// FUNCTION: GAME 0x101b38f0
void GAM_101b38f0(s_GAM_ctrls *c, int n)
{
    s_GAM_Controls s;
    memset(&s, 0, sizeof(s));
    RGB_AT(0x6c).m_0 = 1;
    RGB_AT(0x6c).m_2 = 0x37;
    for (unsigned int i = 0; i < (unsigned int)n; i++) {
        switch (c[i].m_code) {
        case 1:
            GAM_SetRgba86(&RGB_AT(0x24), &c[i].v.c);
            break;
        case 2:
            GAM_SetRgba86(&RGB_AT(0x28), &c[i].v.c);
            break;
        case 3:
            GAM_SetRgba86(&RGB_AT(0x2c), &c[i].v.c);
            break;
        case 4:
            GAM_SetRgba86(&RGB_AT(0x30), &c[i].v.c);
            break;
        case 5:
            GAM_SetRgba86(&RGB_AT(0x10), &c[i].v.c);
            break;
        case 6:
            GAM_SetRgba86(&RGB_AT(0x14), &c[i].v.c);
            break;
        case 7:
            GAM_SetRgba86(&RGB_AT(0x18), &c[i].v.c);
            break;
        case 8:
            GAM_SetRgba86(&RGB_AT(0x1c), &c[i].v.c);
            break;
        case 9:
            GAM_SetRgba86(&RGB_AT(0x20), &c[i].v.c);
            break;
        case 10:
            GAM_SetRgba86(&RGB_AT(0x34), &c[i].v.c);
            break;
        case 11:
            GAM_SetRgba86(&RGB_AT(0x38), &c[i].v.c);
            break;
        case 12:
            GAM_SetRgba86(&RGB_AT(0x3c), &c[i].v.c);
            break;
        case 13:
            GAM_SetRgba86(&RGB_AT(0x40), &c[i].v.c);
            break;
        case 14:
            GAM_SetRgba86(&RGB_AT(0x44), &c[i].v.c);
            break;
        case 15:
            GAM_SetRgba86(&RGB_AT(0x48), &c[i].v.c);
            break;
        case 16:
            GAM_SetRgba86(&RGB_AT(0x58), &c[i].v.c);
            break;
        case 17:
            GAM_SetRgba86(&RGB_AT(0x4c), &c[i].v.c);
            break;
        case 18:
            GAM_SetRgba86(&RGB_AT(0x60), &c[i].v.c);
            break;
        case 19:
            GAM_SetRgba86(&RGB_AT(0x5c), &c[i].v.c);
            break;
        case 20:
            GAM_SetRgba86(&RGB_AT(0x64), &c[i].v.c);
            break;
        case 21:
            GAM_SetRgba86(&RGB_AT(0x68), &c[i].v.c);
            break;
        case 59:
            GAM_SetRgba86(&RGB_AT(0x6c), &c[i].v.c);
            break;
        case 22:
            GAM_SetRgba86(&RGB_AT(0x74), &c[i].v.c);
            break;
        case 23:
            GAM_SetRgba86(&RGB_AT(0x70), &c[i].v.c);
            break;
        case 24:
            GAM_SetRgba86(&RGB_AT(0x78), &c[i].v.c);
            break;
        case 55:
            GAM_SetRgba86(&RGB_AT(0x7c), &c[i].v.c);
            break;
        case 44:
            GAM_SetRgba86(&RGB_AT(0x80), &c[i].v.c);
            break;
        case 56:
            GAM_SetRgba86(&RGB_AT(0x84), &c[i].v.c);
            break;
        case 57:
            GAM_SetRgba86(&RGB_AT(0x88), &c[i].v.c);
            break;
        case 25:
            GAM_SetRgba86(&RGB_AT(0xa4), &c[i].v.c);
            break;
        case 26:
            GAM_SetRgba86(&RGB_AT(0xa8), &c[i].v.c);
            break;
        case 27:
            GAM_SetRgba86(&RGB_AT(0xac), &c[i].v.c);
            break;
        case 28:
            GAM_SetRgba86(&RGB_AT(0xb0), &c[i].v.c);
            break;
        case 29:
            GAM_SetRgba86(&RGB_AT(0xb4), &c[i].v.c);
            break;
        case 30:
            GAM_SetRgba86(&RGB_AT(0xb8), &c[i].v.c);
            break;
        case 31:
            GAM_SetRgba86(&RGB_AT(0xbc), &c[i].v.c);
            break;
        case 32:
            GAM_SetRgba86(&RGB_AT(0xc0), &c[i].v.c);
            break;
        case 45:
            GAM_SetRgba86(&RGB_AT(0xc4), &c[i].v.c);
            break;
        case 46:
            GAM_SetRgba86(&RGB_AT(0xc8), &c[i].v.c);
            break;
        case 49:
            GAM_SetRgba86(&RGB_AT(0xcc), &c[i].v.c);
            break;
        case 58:
            GAM_CopyRgba(&RGB_AT(0xd0), &c[i].v.c);
            break;
        case 50:
            GAM_CopyRgba(&RGB_AT(0x94), &c[i].v.c);
            break;
        case 53:
            GAM_CopyRgba(&RGB_AT(0x98), &c[i].v.c);
            break;
        case 51:
            GAM_CopyRgba(&RGB_AT(0x9c), &c[i].v.c);
            break;
        case 52:
            GAM_CopyRgba(&RGB_AT(0xa0), &c[i].v.c);
            break;
        case 47:
            GAM_CopyRgba(&RGB_AT(0x8c), &c[i].v.c);
            break;
        case 48:
            GAM_CopyRgba(&RGB_AT(0x90), &c[i].v.c);
            break;
        case 33:
            GAM_CopyRgba(&RGB_AT(0xf0), &c[i].v.c);
            break;
        case 34:
            GAM_CopyRgba(&RGB_AT(0xf4), &c[i].v.c);
            break;
        case 35:
            GAM_CopyRgba(&RGB_AT(0xf8), &c[i].v.c);
            break;
        case 36:
            GAM_CopyRgba(&RGB_AT(0xfc), &c[i].v.c);
            break;
        case 37:
            GAM_CopyRgba(&RGB_AT(0x100), &c[i].v.c);
            break;
        case 38:
            GAM_CopyRgba(&RGB_AT(0x50), &c[i].v.c);
            break;
        case 39:
            GAM_CopyRgba(&RGB_AT(0x54), &c[i].v.c);
            break;
        case 42:
            s.m_104 = c[i].v.f + 0.1f;
            break;
        case 43:
            s.m_108 = c[i].v.f * 5.0f + 0.1f;
            break;
        case 40:
            s.m_10c = c[i].v.i;
            break;
        case 41:
            s.m_110 = c[i].v.i;
            break;
        }
    }
    s.m_0 = 2;
    s.m_2 = 1;
    s.m_4 = 2;
    s.m_6 = 0;
    s.m_8 = 2;
    s.m_c = 2;
    if (s.m_10c) {
        s.m_a = 2;
        s.m_e = 3;
    } else {
        s.m_e = 2;
        s.m_a = 3;
    }
    GAM_set_Controls_Properties(&s);
}
