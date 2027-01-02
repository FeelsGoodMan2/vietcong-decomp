#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "../c_vector3.h"
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

// Renderer interface; only the slots used here have real signatures.
class c_GAM_drv11 {
public:
    V16(A) V16(B) V16(C) virtual void Z48(); virtual void Z49();
    virtual void DrawPrim(void *v, int n, int fvf, int type, int tex, int a, int b, int c); // 0xc8
    V4(D) V4(E)
    virtual unsigned int FontH(int font);                                      // 0xec
    V4(F)
    virtual float TextW(int font, float size, unsigned short *t);              // 0x100
    virtual int TextFit(int font, float size, float w, unsigned short *t);     // 0x104
    virtual void TextOut(float x, float y, int font, float size, float sy, int col, unsigned short *t); // 0x108
    V16(G) V16(H) V16(I) V16(J) V4(K) V4(L) virtual void Z139(); virtual void Z140();
    virtual int V234(int a, int b, int c, int d, int e);                       // 0x234
};
extern c_GAM_drv11 *g_1077748c;
extern HANDLE g_1077774c;

struct s_GAM_vtxT { float x, y, z, rhw; unsigned int col; float u, v; };

extern int g_10777388, g_1077738c, g_10777390, g_10777394, g_1077739c, g_107773a0, g_107773a4, g_107773a8, g_107773ac;
extern int g_107773b0, g_107773b4, g_107773b8, g_107773bc, g_107773c0, g_107773c4, g_107773c8, g_107773cc, g_107773d0;
extern int g_107773d4, g_107773d8, g_107773dc, g_107773e0, g_107773e4, g_107773e8, g_107773ec, g_107773f0, g_107773f4;
extern int g_107773f8, g_107773fc, g_10777400, g_10777404, g_10777408, g_1077740c, g_10777410, g_10777414;
extern int g_10777418, g_10777424, g_10777428, g_1077742c;
extern float g_10777398, g_1077741c, g_10777420;
extern unsigned short g_10762b04[];
extern int g_1075cd78[9];

void GAM_TipSetText(unsigned short *t, int n); // 0x1011be50
void GAM_TipFrame();                           // 0x1011c090
void GAM_TipTitle(unsigned short *t);          // 0x1011c2f0

#define TIP_SEP(c) ((c) == ' ' || (c) == '\t' || (c) == '.' || (c) == ',' || (c) == ';' || (c) == '\'' || (c) == '"')

// The three icon functions draw an icon quad followed by word-wrapped text.
// FUNCTION: GAME 0x1011c510
void GAM_TipIconA(unsigned short *t)
{
    if (t) {
        g_1077740c += g_10777414;
        if (!g_1077742c) {
            s_GAM_vtxT v[4];
            unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_1077739c & 0xffffff);
            v[0].x = (float)(g_10777388 + g_10777408);
            v[0].y = (float)(g_1077738c + g_1077740c);
            v[0].z = 0.0f;
            v[0].rhw = 1.0f;
            v[0].col = col;
            v[0].u = (g_107773d8 + 0.5f) / g_107773a0;
            v[0].v = (g_107773dc + 0.5f) / g_107773a4;
            v[1].x = (float)(g_10777408 + g_107773e0 + g_10777388);
            v[1].y = (float)(g_1077738c + g_1077740c);
            v[1].z = 0.0f;
            v[1].rhw = 1.0f;
            v[1].col = col;
            v[1].u = (g_107773e0 + g_107773d8 + 0.5f) / g_107773a0;
            v[1].v = (g_107773dc + 0.5f) / g_107773a4;
            v[2].x = (float)(g_10777408 + g_107773e0 + g_10777388);
            v[2].y = (float)(g_107773e4 + g_1077738c + g_1077740c);
            v[2].z = 0.0f;
            v[2].rhw = 1.0f;
            v[2].col = col;
            v[2].u = (g_107773e0 + g_107773d8 + 0.5f) / g_107773a0;
            v[2].v = (g_107773e4 + g_107773dc + 0.5f) / g_107773a4;
            v[3].x = (float)(g_10777388 + g_10777408);
            v[3].y = (float)(g_107773e4 + g_1077738c + g_1077740c);
            v[3].z = 0.0f;
            v[3].rhw = 1.0f;
            v[3].u = (g_107773d8 + 0.5f) / g_107773a0;
            v[3].v = (g_107773e4 + g_107773dc + 0.5f) / g_107773a4;
            v[3].col = col;
            g_1077748c->DrawPrim(v, 2, 0x144, 6, g_107773c0, 3, 0, 1);
        }
        GAM_TipSetText(t, wcslen(t));
        unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_10777424 & 0xffffff);
        int x = g_107773cc + g_107773e0 + g_10777408 + g_10777388;
        int w = g_10777390 - x - g_107773d0 + g_10777388;
        int y1 = g_107773e0 + g_1077740c;
        int n = wcslen(t);
        int i = 0;
        while (i < n) {
            int k = g_1077748c->TextFit(g_10777418, g_1077741c, (float)w, &g_10762b04[i]);
            int e = k + i;
            if (e < n && !TIP_SEP(g_10762b04[e])) {
                e--;
                if (e > i) {
                    while (1) {
                        if (TIP_SEP(g_10762b04[e]))
                            break;
                        e--;
                        if (e <= i)
                            break;
                    }
                }
                if (e > i)
                    k = e - i + 1;
            }
            unsigned short c = g_10762b04[i + k];
            g_10762b04[i + k] = 0;
            if (!g_1077742c)
                g_1077748c->TextOut((float)x, (float)g_107773d4 + g_1077738c + g_1077740c, g_10777418, g_1077741c, g_10777420, col, &g_10762b04[i]);
            g_10762b04[i + k] = c;
            g_1077740c += (int)(g_1077748c->FontH(g_10777418) * g_10777420);
            i += k;
        }
        if (g_1077740c < y1)
            g_1077740c = y1;
        g_10777414 = g_107773c8;
    }
}

// FUNCTION: GAME 0x1011c930
void GAM_TipIconB(unsigned short *t)
{
    if (t) {
        g_1077740c += g_10777414;
        if (!g_1077742c) {
            s_GAM_vtxT v[4];
            unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_1077739c & 0xffffff);
            v[0].x = (float)(g_10777388 + g_10777408);
            v[0].y = (float)(g_1077738c + g_1077740c);
            v[0].z = 0.0f;
            v[0].rhw = 1.0f;
            v[0].col = col;
            v[0].u = (g_107773e8 + 0.5f) / g_107773a0;
            v[0].v = (g_107773ec + 0.5f) / g_107773a4;
            v[1].x = (float)(g_10777408 + g_107773f0 + g_10777388);
            v[1].y = (float)(g_1077738c + g_1077740c);
            v[1].z = 0.0f;
            v[1].rhw = 1.0f;
            v[1].col = col;
            v[1].u = (g_107773f0 + g_107773e8 + 0.5f) / g_107773a0;
            v[1].v = (g_107773ec + 0.5f) / g_107773a4;
            v[2].x = (float)(g_10777408 + g_107773f0 + g_10777388);
            v[2].y = (float)(g_107773f4 + g_1077738c + g_1077740c);
            v[2].z = 0.0f;
            v[2].rhw = 1.0f;
            v[2].col = col;
            v[2].u = (g_107773f0 + g_107773e8 + 0.5f) / g_107773a0;
            v[2].v = (g_107773f4 + g_107773ec + 0.5f) / g_107773a4;
            v[3].x = (float)(g_10777388 + g_10777408);
            v[3].y = (float)(g_107773f4 + g_1077738c + g_1077740c);
            v[3].z = 0.0f;
            v[3].rhw = 1.0f;
            v[3].u = (g_107773e8 + 0.5f) / g_107773a0;
            v[3].v = (g_107773f4 + g_107773ec + 0.5f) / g_107773a4;
            v[3].col = col;
            g_1077748c->DrawPrim(v, 2, 0x144, 6, g_107773c0, 3, 0, 1);
        }
        GAM_TipSetText(t, wcslen(t));
        unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_10777424 & 0xffffff);
        int x = g_107773cc + g_107773f0 + g_10777408 + g_10777388;
        int w = g_10777390 - x - g_107773d0 + g_10777388;
        int y1 = g_107773f0 + g_1077740c;
        int n = wcslen(t);
        int i = 0;
        while (i < n) {
            int k = g_1077748c->TextFit(g_10777418, g_1077741c, (float)w, &g_10762b04[i]);
            int e = k + i;
            if (e < n && !TIP_SEP(g_10762b04[e])) {
                e--;
                if (e > i) {
                    while (1) {
                        if (TIP_SEP(g_10762b04[e]))
                            break;
                        e--;
                        if (e <= i)
                            break;
                    }
                }
                if (e > i)
                    k = e - i + 1;
            }
            unsigned short c = g_10762b04[i + k];
            g_10762b04[i + k] = 0;
            if (!g_1077742c)
                g_1077748c->TextOut((float)x, (float)g_107773d4 + g_1077738c + g_1077740c, g_10777418, g_1077741c, g_10777420, col, &g_10762b04[i]);
            g_10762b04[i + k] = c;
            g_1077740c += (int)(g_1077748c->FontH(g_10777418) * g_10777420);
            i += k;
        }
        if (g_1077740c < y1)
            g_1077740c = y1;
        g_10777414 = g_107773c8;
    }
}

// FUNCTION: GAME 0x1011cd50
void GAM_TipIconC(unsigned short *t)
{
    if (t) {
        g_1077740c += g_10777414;
        if (!g_1077742c) {
            s_GAM_vtxT v[4];
            unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_1077739c & 0xffffff);
            v[0].x = (float)(g_10777388 + g_10777408);
            v[0].y = (float)(g_1077738c + g_1077740c);
            v[0].z = 0.0f;
            v[0].rhw = 1.0f;
            v[0].col = col;
            v[0].u = (g_107773f8 + 0.5f) / g_107773a0;
            v[0].v = (g_107773fc + 0.5f) / g_107773a4;
            v[1].x = (float)(g_10777408 + g_10777400 + g_10777388);
            v[1].y = (float)(g_1077738c + g_1077740c);
            v[1].z = 0.0f;
            v[1].rhw = 1.0f;
            v[1].col = col;
            v[1].u = (g_10777400 + g_107773f8 + 0.5f) / g_107773a0;
            v[1].v = (g_107773fc + 0.5f) / g_107773a4;
            v[2].x = (float)(g_10777408 + g_10777400 + g_10777388);
            v[2].y = (float)(g_10777404 + g_1077738c + g_1077740c);
            v[2].z = 0.0f;
            v[2].rhw = 1.0f;
            v[2].col = col;
            v[2].u = (g_10777400 + g_107773f8 + 0.5f) / g_107773a0;
            v[2].v = (g_10777404 + g_107773fc + 0.5f) / g_107773a4;
            v[3].x = (float)(g_10777388 + g_10777408);
            v[3].y = (float)(g_10777404 + g_1077738c + g_1077740c);
            v[3].z = 0.0f;
            v[3].rhw = 1.0f;
            v[3].u = (g_107773f8 + 0.5f) / g_107773a0;
            v[3].v = (g_10777404 + g_107773fc + 0.5f) / g_107773a4;
            v[3].col = col;
            g_1077748c->DrawPrim(v, 2, 0x144, 6, g_107773c0, 3, 0, 1);
        }
        GAM_TipSetText(t, wcslen(t));
        unsigned int col = ((int)(g_10777398 * 255.0f) << 24) | (g_10777424 & 0xffffff);
        int x = g_10777408 + g_107773cc + g_10777400 + g_10777388;
        int w = g_10777390 - (x - g_10777388) - g_107773d0;
        int y1 = g_10777400 + g_1077740c;
        int n = wcslen(t);
        int i = 0;
        while (i < n) {
            int k = g_1077748c->TextFit(g_10777418, g_1077741c, (float)w, &g_10762b04[i]);
            int e = k + i;
            if (e < n && !TIP_SEP(g_10762b04[e])) {
                e--;
                if (e > i) {
                    while (1) {
                        if (TIP_SEP(g_10762b04[e]))
                            break;
                        e--;
                        if (e <= i)
                            break;
                    }
                }
                if (e > i)
                    k = e - i + 1;
            }
            unsigned short c = g_10762b04[i + k];
            g_10762b04[i + k] = 0;
            if (!g_1077742c)
                g_1077748c->TextOut((float)x, (float)g_107773d4 + g_1077738c + g_1077740c, g_10777418, g_1077741c, g_10777420, col, &g_10762b04[i]);
            g_10762b04[i + k] = c;
            g_1077740c += (int)(g_1077748c->FontH(g_10777418) * g_10777420);
            i += k;
        }
        if (g_1077740c < y1)
            g_1077740c = y1;
        g_10777414 = g_107773c8;
    }
}

// Tag list interpreter: pairs (tag, value), ends at an unknown tag.
// FUNCTION: GAME 0x1011d170
void GAM_TipDraw(int *t)
{
    for (int i = 0; i < 400; i += 2) {
        switch (t[i]) {
        case 0: Sleep(t[i + 1]); break;
        case 1: g_10777388 = t[i + 1]; break;
        case 2: g_1077738c = t[i + 1]; break;
        case 3: g_10777390 = t[i + 1]; break;
        case 4: g_10777394 = t[i + 1]; break;
        case 0x2c:
            g_1077742c = 1;
            GAM_TipDraw(&t[i + 2]);
            g_10777394 = t[i + 1] + g_1077740c;
            g_1077742c = 0;
            break;
        case 0x20: *(int *)&g_10777398 = t[i + 1]; break;
        case 0x28: g_1077739c = t[i + 1]; break;
        case 5: g_107773c0 = g_1075cd78[t[i + 1]]; break;
        case 6: g_107773a0 = t[i + 1]; break;
        case 7: g_107773a4 = t[i + 1]; break;
        case 8: g_107773a8 = t[i + 1]; break;
        case 9: g_107773ac = t[i + 1]; break;
        case 0xa: g_107773b0 = t[i + 1]; break;
        case 0xb: g_107773b4 = t[i + 1]; break;
        case 0xc: g_107773b8 = t[i + 1]; break;
        case 0xd: g_107773bc = t[i + 1]; break;
        case 0xe: g_107773c4 = t[i + 1]; break;
        case 0x29: g_107773c8 = t[i + 1]; break;
        case 0xf: g_107773cc = t[i + 1]; break;
        case 0x10: g_107773d0 = t[i + 1]; break;
        case 0x2f: g_107773d4 = t[i + 1]; break;
        case 0x11: g_107773d8 = t[i + 1]; break;
        case 0x12: g_107773dc = t[i + 1]; break;
        case 0x13: g_107773e0 = t[i + 1]; break;
        case 0x14: g_107773e4 = t[i + 1]; break;
        case 0x16: g_107773e8 = t[i + 1]; break;
        case 0x17: g_107773ec = t[i + 1]; break;
        case 0x18: g_107773f0 = t[i + 1]; break;
        case 0x19: g_107773f4 = t[i + 1]; break;
        case 0x1b: g_107773f8 = t[i + 1]; break;
        case 0x1c: g_107773fc = t[i + 1]; break;
        case 0x1d: g_10777400 = t[i + 1]; break;
        case 0x1e: g_10777404 = t[i + 1]; break;
        case 0x24: g_10777418 = t[i + 1]; break;
        case 0x25: *(int *)&g_1077741c = t[i + 1]; break;
        case 0x26: *(int *)&g_10777420 = t[i + 1]; break;
        case 0x27: g_10777424 = t[i + 1]; break;
        case 0x21: GAM_TipFrame(); break;
        case 0x2a: GAM_TipTitle((unsigned short *)t[i + 1]); break;
        case 0x15: GAM_TipIconA((unsigned short *)t[i + 1]); break;
        case 0x1a: GAM_TipIconB((unsigned short *)t[i + 1]); break;
        case 0x1f: GAM_TipIconC((unsigned short *)t[i + 1]); break;
        case 0x22: g_10777408 = t[i + 1] + g_107773c4; g_10777410 = 0; break;
        case 0x23: g_1077740c = t[i + 1] + g_107773c8; g_10777414 = 0; break;
        case 0x2d: g_10777408 += t[i + 1]; break;
        case 0x2e: g_1077740c += t[i + 1]; break;
        case 0x2b: g_10777428 = t[i + 1]; break;
        default: return;
        }
    }
}

extern float g_10770e80, g_10768540;
extern float g_1020966c, g_10209670, g_10209674, g_1020967c, g_10209688, g_107414b8, g_107414bc;
struct s_GAM_hudTxt { short m_0; short m_2; unsigned short *m_4; int m_8; int m_c; float m_10; float m_14; };
extern s_GAM_hudTxt g_1071db90[];
extern int g_10777444, g_10777448, g_10776d18;
extern unsigned short g_1075c280[];

#define HUD_ADDLINE() \
{ \
    int e = g_10777448 + n; \
    n = 0; \
    g_1071db90[g_10777444].m_0 = 0; \
    g_1071db90[g_10777444].m_4 = &g_1075c280[g_10777448]; \
    g_1071db90[g_10777444].m_8 = 0; \
    g_1071db90[g_10777444].m_10 = x; \
    g_1071db90[g_10777444].m_14 = y; \
    g_1071db90[g_10777444].m_c = g_10776d18; \
    g_1075c280[e] = 0; \
    g_10777444++; \
    g_10777448 = e + 1; \
}
#define HUD_WS(c) ((c) == ' ' || (c) == '\t' || (c) == '\r' || (c) == '\n')

// Splits a briefing text into lines of the HUD text table.
static __forceinline int HUD_IsBreak(unsigned short c)
{
    return c == ' ' || c == '.' || c == ',' || c == '-' || c == ';' || c == '?' || c == '!' ||
        c == ':' || c == '\t' || c == '\r' || c == '\n' || c == '\\';
}

// FUNCTION: GAME 0x1011f010
void GAM_HudWrap(unsigned short *s)
{
    int start = 0;
    int i = 0;
    int n = 0;
    float x = g_1020967c + g_10770e80;
    x += g_107414b8;
    float y = g_107414bc + g_10209674 + g_10768540;
    float v = g_10770e80 + g_1020967c;
    v = g_1020966c - ((v) + (v));
    while (s[i]) {
        if (g_10777448 + n + 1 > 1000)
            return;
        g_1075c280[g_10777448 + n] = s[i];
        i++;
        n++;
        if (!(s[i - 1] == '\\' && s[i] == 'n')) {
            g_1075c280[n + g_10777448] = 0;
            if (g_1077748c->TextW(0, 1.0f, &g_1075c280[g_10777448]) > v) {
                i--;
                n--;
                int k;
                for (k = i - 1; k > start; k--) {
                    if (HUD_IsBreak(s[k]))
                        break;
                }
                if (k > start) {
                    n = n + (k - i + 1);
                    i = 1 + k;
                }
                while (HUD_WS(s[i]))
                    i++;
                HUD_ADDLINE();
                start = i;
                y = y + (g_1077748c->FontH(0) + g_10209688);
                if (g_1077748c->FontH(0) + y > g_10209670 + g_107414bc - g_10768540)
                    return;
            }
        }
        else {
            n--;
            i++;
            while (HUD_WS(s[i]))
                i++;
            HUD_ADDLINE();
            start = i;
            y += g_10209688 + g_1077748c->FontH(0);
            if (g_1077748c->FontH(0) + y > g_10209670 + g_107414bc - g_10768540)
                return;
        }
    }
    HUD_ADDLINE();
}
