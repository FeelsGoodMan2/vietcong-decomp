// Swarm 69, part 3: credits drawing.
#include <windows.h>

struct s_GAM_vtx { float x, y, z, w; unsigned int color; float u, v; };

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drvC {
public:
    V10(A) V10(B) V10(C) V10(D) V10(E)
    virtual void Draw(s_GAM_vtx *v, unsigned int n, unsigned long fvf, int a, int tex, int b, int c, int d); // +0xc8
    virtual void F1(); virtual void F2(); virtual void F3(); virtual void F4(); virtual void F5();
    virtual void F6(); virtual void F7(); virtual void F8();
    virtual unsigned int FontH(int font);           // +0xec
    virtual float TextW(int font, float scale, char *text);    // +0xf0
    virtual void G1();
    virtual void Print(float x, float y, int font, float sx, float sy, int color, char *text);    // +0xf8
    virtual void H1(); virtual void H2(); virtual void H3(); virtual void H4(); virtual void H5(); virtual void H6();
    virtual void V114(int a);                       // +0x114
    virtual void V118(int a);                       // +0x118
    virtual void V11c(int a);                       // +0x11c
};
extern c_GAM_drvC *g_1077748c;

struct s_GAM_queued { int m_0; int m_4; float m_8, m_c, m_10, m_14, m_18; int m_1c; s_GAM_queued *m_20; };

extern unsigned int g_10224db4;
extern int g_102253f8, g_10224dc0, g_10224fe4, g_10224dac, g_10224ff4, g_1022458c;
extern unsigned int g_1022457c;
extern s_GAM_queued *g_10224584;
extern void *g_10224588, *g_10224dcc, *g_10224580;
extern float g_10224598, g_1022459c, g_10224dc4, g_10224dc8, g_10225400, g_10224594, g_10224ff0, g_10224dd4;
extern char g_10224ff8[];

// STUB: GAME 0x100361a0 frame 8 bytes smaller, position temporaries in other slots
int GAM_CreditsDraw()
{
    if (0 == (g_10224db4 & 1))
        return -1;
    g_1077748c->V114(1);
    g_1077748c->V118(1);
    if (0 == (g_10224db4 & 2)) {
        float x;
        if (0 != (g_102253f8 & 1))
            x = g_10225400 * 0.5f + g_10224dc4;
        else if (0 != (g_102253f8 & 2))
            x = g_10225400 * 0.75f + g_10224dc4 - g_1077748c->TextW(g_1022458c, g_10224598, g_10224ff8) * 0.5f;
        else
            x = g_10225400 + g_10224dc4 - g_1077748c->TextW(g_1022458c, g_10224598, g_10224ff8);
        float y = g_10224594 + g_10224dc8;
        char c = g_10224ff8[g_10224dc0];
        g_10224ff8[g_10224dc0] = 0;
        g_1077748c->Print(x, y - g_1077748c->FontH(g_1022458c) * g_1022459c, g_1022458c, g_10224598, g_1022459c,
                          g_10224fe4, g_10224ff8);
        g_10224ff8[g_10224dc0] = c;
    }
    if (g_10224dac != g_10224ff4) {
        float y = g_10224594 + g_10224dc8;
        y = y - g_1077748c->FontH(g_1022458c) * g_1022459c * 2.0f;
        int i = g_1022457c + g_10224ff4 - 1;
        for (;;) {
            i = i % (int)g_1022457c;
            int f = ((int *)g_10224580)[i];
            float x;
            if (0 != (f & 1))
                x = g_10225400 * 0.5f + g_10224dc4;
            else if (0 != (f & 2))
                x = g_10225400 * 0.75f + g_10224dc4
                    - g_1077748c->TextW(g_1022458c, g_10224598, ((char **)g_10224588)[i]) * 0.5f;
            else
                x = g_10225400 + g_10224dc4 - g_1077748c->TextW(g_1022458c, g_10224598, ((char **)g_10224588)[i]);
            g_1077748c->Print(x, y, g_1022458c, g_10224598, g_1022459c, ((int *)g_10224dcc)[i],
                              ((char **)g_10224588)[i]);
            if (i == g_10224dac)
                break;
            y -= g_1077748c->FontH(g_1022458c) * g_1022459c;
            i = g_1022457c + i - 1;
        }
    }
    g_1077748c->V11c(1);
    for (s_GAM_queued *q = g_10224584; q; q = q->m_20) {
        unsigned int color;
        switch (q->m_1c) {
        case 2:
            color = ((int)((1.0f - q->m_18 / g_10224dd4) * 255.0f) << 24) | 0xffffff;
            break;
        case 1:
            color = 0xffffffff;
            break;
        case 0:
            color = ((int)(q->m_18 / g_10224ff0 * 255.0f) << 24) | 0xffffff;
            break;
        default:
            color = 0;
            break;
        }
        s_GAM_vtx v[4];
        v[0].x = g_10225400 * q->m_8 + g_10224dc4;
        v[0].y = g_10224594 * q->m_c + g_10224dc8;
        v[0].z = 0;
        v[0].w = 1.0f;
        v[0].color = color;
        v[0].u = 0;
        v[0].v = 0;
        v[1].x = g_10225400 * q->m_8 + g_10224dc4;
        v[1].y = g_10225400 * q->m_14 + g_10224594 * q->m_c + g_10224dc8;
        v[1].z = 0;
        v[1].w = 1.0f;
        v[1].color = color;
        v[1].u = 0;
        v[1].v = 1.0f;
        v[2].x = (q->m_10 + q->m_8) * g_10225400 + g_10224dc4;
        v[2].y = g_10225400 * q->m_14 + g_10224594 * q->m_c + g_10224dc8;
        v[2].z = 0;
        v[2].w = 1.0f;
        v[2].color = color;
        v[2].u = 1.0f;
        v[2].v = 1.0f;
        v[3].x = (q->m_10 + q->m_8) * g_10225400 + g_10224dc4;
        v[3].y = g_10224594 * q->m_c + g_10224dc8;
        v[3].z = 0;
        v[3].w = 1.0f;
        v[3].color = color;
        v[3].u = 1.0f;
        v[3].v = 0;
        g_1077748c->Draw(v, 2, 0x144, 6, q->m_4, 6, 0, 1);
    }
    return 0;
}
