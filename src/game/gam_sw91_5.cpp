// Swarm 91, part 5: builds the HUD menu (radio orders): frame, lines and texts.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
class c_GAM_drv13 {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
    V16(A) V16(B) V16(C) V16(D)
    virtual float TextW(int font, float size, unsigned short *t); // +0x100
};
extern c_GAM_drv13 *g_1077748c;

struct s_GAM_vtxC {
    float x, y, z, w;
    unsigned long col;
    __forceinline void Set(float ax, float ay, unsigned long c)
    {
        x = ax;
        y = ay;
        z = 0;
        w = 1.0f;
        col = c;
    }
};
struct s_GAM_hudTxt { short m_0; short m_2; unsigned short *m_4; int m_8; unsigned long m_c; float m_10; float m_14; };
struct s_GAM_menuIt {
    char m_0;                       // key
    int m_4;                        // text
    float m_8;                      // highlight
    unsigned short *m_c;            // description
    int m_10;
};
struct s_GAM_menuT {
    int m_0;                        // title
    unsigned short m_4[0x40];
    float m_84;
    unsigned long m_88;             // +0x88 colour of the highlight
    int _8c[2];
    s_GAM_menuIt m_94[13];
};
extern s_GAM_menuT *g_107620f0;
extern s_GAM_vtxC g_107633f8[];     // triangles
extern int g_10777440;
extern unsigned long g_107703c0;
extern s_GAM_vtxC g_1076b5a0[];     // lines
extern int g_1077743c;
extern unsigned long g_10776d18;
extern s_GAM_hudTxt g_1071db90[];
extern int g_10777444;
extern float g_107414b8, g_107414bc; // left, top
extern float g_1020966c, g_10209670; // width, height
extern float g_10209674, g_10209678, g_1020967c, g_10209680, g_10209684;
extern float g_107633f4, g_1071d070;

void GAM_HudRect1(float x0, float y0, float x1, float y1, unsigned long col); // 0x1011eee0
void GAM_HudWrap(unsigned short *s);                // 0x1011f010
void GAM_HudClock(unsigned short *t);               // 0x1011f3c0

__forceinline void HUD_Fill(float x, float y)
{
    g_107633f8[g_10777440].Set(x, y, g_107703c0);
    g_10777440++;
}
__forceinline void HUD_Line(float x, float y)
{
    g_1076b5a0[g_1077743c].Set(x, y, g_10776d18);
    g_1077743c++;
}

// STUB: GAME 0x1011f4d0 counters kept in registers; emutest OK 25/26 branches
void GAM_HudMenuBuild()
{
    float x1, y0, y1, x2, y2, xa, yb, yc;
    int i;
    y0 = g_107414bc - 1.0f;
    x1 = g_1020966c + g_107414b8;
    y1 = g_10209670 + g_107414bc;
    HUD_Fill(g_107414b8, y0);
    HUD_Fill(x1, y0);
    HUD_Fill(x1, y1);
    HUD_Fill(g_107414b8, y0);
    HUD_Fill(x1, y1);
    HUD_Fill(g_107414b8, y1);

    x2 = x1 - 1.0f;
    y2 = y1 - 1.0f;
    HUD_Line(g_107414b8, g_107414bc);
    HUD_Line(x2, g_107414bc);
    HUD_Line(x2, g_107414bc);
    HUD_Line(x2, y2);
    HUD_Line(x2, y2);
    HUD_Line(g_107414b8, y2);
    HUD_Line(g_107414b8, y2);
    HUD_Line(g_107414b8, g_107414bc);
    y2 = g_10209674 + g_107414bc - 1.0f;
    HUD_Line(g_107414b8 + 1.0f, y2);
    HUD_Line(x2, y2);
    xa = x1 - g_1020967c - 1.0f;
    yb = g_10209680 + g_10209674 + g_107414bc - 1.0f;
    HUD_Line(xa, yb);
    HUD_Line(x2, yb);
    yc = g_10209680 * 10.0f + g_10209674 + g_107414bc - 1.0f;
    HUD_Line(xa, yc);
    HUD_Line(x2, yc);
    HUD_Line(xa, yb + 1.0f);
    HUD_Line(xa, yc);

    if (g_107620f0->m_0) {
        g_1071db90[g_10777444].m_0 = 0;
        g_1071db90[g_10777444].m_4 = WTXT_Get(g_107620f0->m_0);
        if (g_1071db90[g_10777444].m_4) {
            g_1071db90[g_10777444].m_8 = 4;
            g_1071db90[g_10777444].m_10 = g_10209678 + g_107414b8;
            g_1071db90[g_10777444].m_14 = (g_10209674 - g_107633f4) * 0.5f + g_107414bc;
            g_1071db90[g_10777444].m_c = g_10776d18;
            g_10777444++;
        }
    }
    if (g_107620f0->m_4[0])
        GAM_HudClock(g_107620f0->m_4);

    float y = g_10209674 + g_107414bc - 1.0f;
    for (i = 0; i < 13; i++) {
        if (g_107620f0->m_94[i].m_4) {
            float xk, xr, yn;
            if (i > 0) {
                HUD_Line(g_107414b8 + 1.0f, y);
                HUD_Line(g_1020967c + g_107414b8 - 1.0f + 1.0f, y);
            }
            xk = g_10209684 + g_107414b8 - 1.0f;
            yn = g_10209680 + y - 1.0f;
            xr = g_1020967c + g_107414b8 - 1.0f;
            HUD_Line(xk, y + 1.0f);
            HUD_Line(xk, yn);
            HUD_Line(xr, y + 1.0f);
            HUD_Line(xr, yn);
            if (i + 1 < 13 && !g_107620f0->m_94[i + 1].m_4) {
                HUD_Line(g_107414b8 + 1.0f, yn);
                HUD_Line(xr + 1.0f, yn);
            }
            if (g_107620f0->m_94[i].m_8 > 0.0f) {
                unsigned long col = (g_107620f0->m_88 & 0xffffff) - ((int)(g_107620f0->m_84 * g_107620f0->m_94[i].m_8 * -255.0f) << 24);
                GAM_HudRect1(g_107414b8 + 1.0f, y, xk, yn, col);
                GAM_HudRect1(g_10209684 + g_107414b8, y, g_1020967c + g_107414b8 - 1.0f, g_10209680 + y - 1.0f, col);
            }
            s_GAM_hudTxt *t = &g_1071db90[g_10777444];
            t->m_0 = g_107620f0->m_94[i].m_0;
            t->m_2 = 0;
            t->m_4 = (unsigned short *)&t->m_0;
            t->m_8 = 0;
            t->m_10 = (g_10209684 - g_1077748c->TextW(0, 1.0f, t->m_4)) * 0.5f + g_107414b8;
            t->m_14 = g_1071d070 + y;
            t->m_c = g_10776d18;
            g_10777444++;
            if (g_107620f0->m_94[i].m_4) {
                g_1071db90[g_10777444].m_0 = 0;
                g_1071db90[g_10777444].m_4 = WTXT_Get(g_107620f0->m_94[i].m_4);
                t = &g_1071db90[g_10777444];
                if (t->m_4) {
                    t->m_8 = 0;
                    float x = g_1020967c + g_107414b8 - 10.0f;
                    t->m_10 = x - g_1077748c->TextW(0, 1.0f, t->m_4);
                    t->m_14 = g_1071d070 + y;
                    t->m_c = g_10776d18;
                    g_10777444++;
                }
            }
            if (g_107620f0->m_94[i].m_8 > 0.0f && g_107620f0->m_94[i].m_c)
                GAM_HudWrap(g_107620f0->m_94[i].m_c);
        }
        y += g_10209680 - 1.0f;
    }
}
