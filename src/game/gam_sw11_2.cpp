#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class c_Vector3 {
public:
    float x, y, z;
};
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_TipDraw(int *t); // 0x1011d170

struct s_GAM_tipLine { unsigned int m_0; unsigned int m_4; };
extern s_GAM_tipLine g_107632f0[];
extern unsigned int g_1072341c;
extern int g_107408e8[];
extern int g_10768850[];

// FUNCTION: GAME 0x1011d500
void GAM_TipObjectives(float x, float y, float w, float alpha)
{
    float sx = 1.0f;
    float sy = 1.0f;
    if (g_1072341c > 0) {
        int *t = g_107408e8;
        t[0] = 1;       t[1] = (int)(x + 0.5f);
        t[2] = 2;       t[3] = (int)(y + 0.5f);
        t[4] = 3;       t[5] = (int)(w + 0.5f);
        t[6] = 4;       t[7] = 500;
        t[8] = 0x20;    t[9] = *(int *)&alpha;
        t[10] = 0x28;   t[11] = -1;
        t[12] = 5;      t[13] = 4;
        t[14] = 6;      t[15] = 0x80;
        t[16] = 7;      t[17] = 0x80;
        t[18] = 8;      t[19] = 1;
        t[20] = 9;      t[21] = 1;
        t[22] = 0xa;    t[23] = 0x7e;
        t[24] = 0xb;    t[25] = 0x64;
        t[26] = 0xc;    t[27] = 1;
        t[28] = 0xd;    t[29] = 1;
        t[30] = 0xe;    t[31] = 0xa;
        t[32] = 0x29;   t[33] = 0xa;
        t[34] = 0xf;    t[35] = 0xa;
        t[36] = 0x10;   t[37] = 0xa;
        t[38] = 0x2f;   t[39] = 3;
        t[40] = 0x11;   t[41] = 2;
        t[42] = 0x12;   t[43] = 0x67;
        t[44] = 0x13;   t[45] = 0x16;
        t[46] = 0x14;   t[47] = 0x16;
        t[48] = 0x16;   t[49] = 0x1a;
        t[50] = 0x17;   t[51] = 0x67;
        t[52] = 0x18;   t[53] = 0x16;
        t[54] = 0x19;   t[55] = 0x16;
        t[56] = 0x1b;   t[57] = 0x32;
        t[58] = 0x1c;   t[59] = 0x67;
        t[60] = 0x1d;   t[61] = 0x16;
        t[62] = 0x1e;   t[63] = 0x16;
        t[64] = 0x24;   t[65] = 1;
        t[66] = 0x25;   t[67] = *(int *)&sx;
        t[68] = 0x26;   t[69] = *(int *)&sy;
        t[70] = 0x27;   t[71] = 0xffe6deaa;
        t[72] = 0x2b;   t[73] = 1;
        t[74] = 0x22;   t[75] = 0;
        t[76] = 0x23;   t[77] = 0;
        t[78] = 0x2c;   t[79] = 0xa;
        t[80] = 0x22;   t[81] = 0;
        t[82] = 0x23;   t[83] = 0;
        t[84] = 0x21;   t[85] = 0;
        int n = 86;
        for (unsigned int i = 0; i < g_1072341c; i++) {
            switch (g_107632f0[i].m_4) {
            case 1:
                g_107408e8[n++] = 0x1f;
                g_107408e8[n++] = (int)WTXT_Get(g_107632f0[i].m_0);
                break;
            case 0:
                g_107408e8[n++] = 0x15;
                g_107408e8[n++] = (int)WTXT_Get(g_107632f0[i].m_0);
                break;
            case 2:
                g_107408e8[n++] = 0x1a;
                g_107408e8[n++] = (int)WTXT_Get(g_107632f0[i].m_0);
                break;
            case -1:
                g_107408e8[n++] = 0x2a;
                g_107408e8[n++] = (int)WTXT_Get(g_107632f0[i].m_0);
                break;
            }
        }
        g_107408e8[n] = 0xffffff;
        g_107408e8[n + 1] = 0;
        GAM_TipDraw(g_107408e8);
    }
}

// FUNCTION: GAME 0x1011dba0
void GAM_TipGauges(float x, float y, float a, float b, float alpha)
{
    int *t = g_10768850;
    t[0] = 1;       t[1] = (int)(x + 0.5f);
    t[2] = 2;       t[3] = (int)(y + 0.5f);
    t[4] = 3;       t[5] = 0x70;
    t[6] = 4;       t[7] = 0xb;
    t[8] = 0x20;    t[9] = *(int *)&alpha;
    t[10] = 0x28;   t[11] = -1;
    t[12] = 5;      t[13] = 0;
    t[14] = 6;      t[15] = 0x100;
    t[16] = 7;      t[17] = 0x100;
    t[18] = 8;      t[19] = 3;
    t[20] = 9;      t[21] = 0xb2;
    t[22] = 0xa;    t[23] = 0x71;
    t[24] = 0xb;    t[25] = 0xc;
    t[26] = 0xc;    t[27] = 1;
    t[28] = 0xd;    t[29] = 1;
    t[30] = 0x2b;   t[31] = 0;
    t[32] = 0x22;   t[33] = 0;
    t[34] = 0x23;   t[35] = 0;
    t[36] = 0x21;   t[37] = 0;
    if (a < 0.0f)
        a = 0.0f;
    else if (a > 1.0f)
        a = 1.0f;
    int x0, y0;
    t[38] = 1;      t[39] = x0 = (int)(x + 2.5f);
    t[40] = 2;      t[41] = y0 = (int)(y + 2.5f);
    t[42] = 3;      t[43] = (int)(a * 108.0f + 0.5f);
    t[44] = 4;      t[45] = 7;
    t[46] = 8;      t[47] = 5;
    t[48] = 9;      t[49] = 0xa5;
    t[50] = 0xa;    t[51] = 0x6d;
    t[52] = 0xb;    t[53] = 8;
    t[54] = 0xc;    t[55] = 0;
    t[56] = 0xd;    t[57] = 0;
    t[58] = 0x21;   t[59] = 0;
    int n = 60;
    if (b < 0.0f)
        b = 0.0f;
    else if (b > 1.0f)
        b = 1.0f;
    int x1 = (int)(b * 108.0f + x + 2.5f);
    int w = x0 - x1 + 108;
    if (w) {
        t[60] = 1;      t[61] = x1;
        t[62] = 2;      t[63] = y0;
        t[64] = 3;      t[65] = w;
        t[66] = 4;      t[67] = 7;
        t[68] = 8;      t[69] = 5;
        t[70] = 9;      t[71] = 0x96;
        t[72] = 0x21;   t[73] = 0;
        n = 74;
    }
    g_10768850[n] = 0xffffff;
    g_10768850[n + 1] = 0;
    GAM_TipDraw(g_10768850);
}
