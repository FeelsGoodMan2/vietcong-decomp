// logs.dll: drawing of the drop down console.

typedef unsigned long ulong;

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
#define V64(n) V16(n##a) V16(n##b) V16(n##c) V16(n##d)
    V16(a) V16(b) V16(c) virtual void c0(); virtual void c1();
    virtual void DrawPrim(void *vtx, int n, int fvf, int prim, int tex, int a, int b, int c); // +0xc8
    V4(d) V4(e)
    virtual unsigned int FontHeight(int font);                                              // +0xec
    virtual float TextWidth(int font, float scale, char *s);                                // +0xf0
    virtual void g0();
    virtual void DrawText(float x, float y, int font, float sx, float sy, unsigned int color, char *s); // +0xf8
    V4(h) V4(i)
    virtual void SetBlend(int a);                                                           // +0x11c
};

extern c_RenDev *g_1036f8a0;
extern unsigned int g_1036a54c;
extern int g_1036b604;
extern float g_1036ca60;
extern int g_1036ca68;
extern int g_1036ca6c;
extern int g_1036ca70;
extern int g_1036ca74;
extern float g_1036ca78;
extern float g_1036ca7c;
extern float g_1036ca84;
extern float g_1036ca88;
extern float g_1036ce8c;
extern int g_1036ce90;
extern char g_1036ce94;
extern char g_1036ce95;
extern int g_1036ce98;
extern unsigned int g_1036ce9c;
extern char g_1036cea8;
extern char g_1036cea9;
extern char *g_1036ceac[100];
extern int g_1036d03c;
extern int g_1036d040;
extern int g_1036d044;
extern int g_1036d04c;
extern float g_1036d050;
extern float g_1036d054;
extern float g_1036d058;
extern float g_1036d05c;
extern float g_1036d060;
extern unsigned int g_1036d44c;
extern char g_1036d5e4[252];
extern float g_1036d870;

struct s_CnsVertex {
    float x, y, z, rhw;
    ulong color;
    void Set(float ax, float ay, ulong c) { x = ax; y = ay; z = 0.0f; rhw = 1.0f; color = c; }
};

#define ROW_Y(row) ((float)(unsigned __int64)(g_1036f8a0->FontHeight(g_1036ca68) * (row)) * g_1036ca78 + g_1036d054 + g_1036d05c)

// FUNCTION: LOGS 0x10042950
void CNS_Render(float dt)
{
    char line[256];
    s_CnsVertex v[4];
    if (!g_1036b604 && !g_1036ce90)
        return;
    if (!g_1036ca6c)
        return;
    float h = (float)(g_1036f8a0->FontHeight(g_1036ca68) * g_1036d03c) * g_1036ca78 + (g_1036d05c + g_1036d05c);
    if (g_1036b604 == 1) {
        if (g_1036ce90 == 1) {
            g_1036d054 += g_1036d050 * dt;
            if (g_1036d054 > g_1036ca60) {
                g_1036d054 = g_1036ca60;
                g_1036b604 = 0;
            }
        } else {
            g_1036d054 -= g_1036d050 * dt;
            if (g_1036d054 < g_1036ca60 - h) {
                g_1036d054 = g_1036ca60 - h;
                g_1036b604 = 0;
            }
        }
        g_1036d870 = 0.0f;
    }
    g_1036f8a0->SetBlend(1);
    v[0].x = g_1036d058;
    v[0].y = g_1036d054;
    v[0].z = 0.0f;
    v[0].rhw = 1.0f;
    v[0].color = g_1036ce9c;
    float y1 = g_1036d054 + h;
    v[1].x = g_1036d058;
    v[1].y = y1;
    v[1].z = 0.0f;
    v[1].rhw = 1.0f;
    v[1].color = g_1036ce9c;
    float x1 = g_1036ce8c + g_1036d058;
    v[2].x = x1;
    v[2].y = y1;
    v[2].z = 0.0f;
    v[2].rhw = 1.0f;
    v[2].color = g_1036ce9c;
    v[3].x = x1;
    v[3].y = g_1036d054;
    v[3].z = 0.0f;
    v[3].rhw = 1.0f;
    v[3].color = g_1036ce9c;
    g_1036f8a0->DrawPrim(v, 2, 0x44, 6, 0, 6, 0, 1);
    float cursor = g_1036d058 - 1.0f;
    line[0] = g_1036ce94;
    line[1] = g_1036ce95;
    int i;
    for (i = 0; i < g_1036ca74; i++) {
        if (i == g_1036d040) {
            line[i + 2] = 0;
            cursor = g_1036f8a0->TextWidth(g_1036ca68, g_1036ca7c, line) + g_1036d060 + g_1036d058;
        }
        line[i + 2] = g_1036d5e4[i];
    }
    line[i + 2] = 0;
    if (cursor < g_1036d058)
        cursor = g_1036f8a0->TextWidth(g_1036ca68, g_1036ca7c, line) + g_1036d060 + g_1036d058;
    g_1036f8a0->DrawText(g_1036d060 + g_1036d058, g_1036d054 + (float)(g_1036f8a0->FontHeight(g_1036ca68) * (g_1036d03c - 1)) * g_1036ca78 + g_1036d05c, g_1036ca68, g_1036ca7c, g_1036ca78,
                         g_1036a54c, line);
    g_1036d870 += dt;
    if (g_1036ca88 + g_1036ca84 < g_1036d870)
        g_1036d870 = 0.0f;
    if (g_1036d870 <= g_1036ca88)
        line[0] = g_1036cea9;
    else
        line[0] = g_1036cea8;
    line[1] = 0;
    g_1036f8a0->DrawText(cursor, g_1036d054 + (float)(g_1036f8a0->FontHeight(g_1036ca68) * (g_1036d03c - 1)) * g_1036ca78 + g_1036d05c, g_1036ca68, g_1036ca7c, g_1036ca78, g_1036d44c, line);

    if (g_1036ca70 == g_1036ce98)
        return;
    if (g_1036d044 == g_1036ca70)
        return;
    int idx = (g_1036d044 + 99) % 100;
    for (int row = g_1036d03c - 1; row > 0; row--) {
        if (g_1036d04c >= g_1036d03c && row == g_1036d03c - 1 && g_1036d044 != g_1036ce98) {
            g_1036f8a0->DrawText(g_1036d060 + g_1036d058, g_1036d054 + (float)(g_1036f8a0->FontHeight(g_1036ca68) * (row - 1)) * g_1036ca78 + g_1036d05c, g_1036ca68, g_1036ca7c, g_1036ca78,
                                 g_1036a54c, "vvvvvvvvvvvvvvvvvvvvv Press PAGE DOWN key vvvvvvvvvvvvvvvvvvvvv");
        } else if (g_1036d04c >= g_1036d03c && row == 1 && idx != g_1036ca70) {
            g_1036f8a0->DrawText(g_1036d060 + g_1036d058,
                                 g_1036d054 + (float)(g_1036f8a0->FontHeight(g_1036ca68) * (row - 1)) * g_1036ca78 + g_1036d05c,
                                 g_1036ca68, g_1036ca7c, g_1036ca78, g_1036a54c,
                                 "^^^^^^^^^^^^^^^^^^^^^ Press PAGE UP key ^^^^^^^^^^^^^^^^^^^^^");
        } else {
            g_1036f8a0->DrawText(g_1036d060 + g_1036d058, g_1036d054 + (float)(g_1036f8a0->FontHeight(g_1036ca68) * (row - 1)) * g_1036ca78 + g_1036d05c, g_1036ca68, g_1036ca7c, g_1036ca78,
                                 g_1036a54c, g_1036ceac[idx]);
        }
        if (idx == g_1036ca70)
            break;
        idx = (idx + 99) % 100;
    }
}
