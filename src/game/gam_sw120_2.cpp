// Swarm 120, part 2: HUD overlays.
#include <windows.h>
#include <math.h>
#include <stdio.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);

struct s_GAM_vtx { float x, y, z, w; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};

class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8)
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();                    // +0x3c
    virtual unsigned int GetH();                    // +0x40
    virtual void V17(); virtual void V18(); virtual void V19();
    VX4(20) VX4(24) VX4(28)
    virtual void V32();
    virtual void GetView(float *x, float *y, float *w, float *h); // +0x84
    virtual void V34(); virtual void V35();
    VX4(36) VX4(40) VX4(44)
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51();
    VX4(52) VX4(56)
    virtual float TextWA(int font, float sx, char *text); // +0xf0
    virtual void V61();
    virtual void PrintA(float x, float y, int font, float sx, float sy, unsigned long col, char *text); // +0xf8
    virtual void V63();
    VX4(64)
    virtual void V68();
    virtual void SetState(int on);                  // +0x114
    VX4(70) VX4(74) VX4(78) VX4(82) VX4(86) VX4(90) VX4(94) VX4(98)
    virtual void V102(); virtual void V103(); virtual void V104();
    virtual void GetTexSize(void *tex, unsigned int *w, unsigned int *h); // +0x1a4
};
extern c_GAM_drv8 *g_1077748c;

extern float g_10777374, g_10777484, g_10777488, g_10770d30;
extern int g_1075cd78;
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70

// STUB: GAME 0x1011e260 frame and register details
void GAM_1011e260(int a)
{
    if (a)
        g_10777374 = 2.0f;
    else if (!(g_10777374 > 0.0f))
        return;
    s_GAM_vtx v[12];
    s_GAM_quadW q;
    unsigned int num = 0;
    q.num = &num;
    q.buf = v;
    q.u0 = 0;
    q.v0 = 0;
    q.u1 = 1.0f;
    q.v1 = 1.0f;
    q.x0 = -2.0f;
    q.y0 = -2.0f;
    q.x1 = (float)g_1077748c->GetW() + 2.0f;
    float t = 1.0f < g_10777374 ? 1.0f : g_10777374;
    q.col = 0xff000000;
    q.y1 = (float)g_1077748c->GetH() * t * 0.15f;
    GAM_AddQuadW(&q, 1.0f);
    t = 1.0f < g_10777374 ? 1.0f : g_10777374;
    q.y0 = (float)g_1077748c->GetH() * (1.0f - t * 0.15f);
    q.y1 = (float)g_1077748c->GetH() + 2.0f;
    GAM_AddQuadW(&q, 1.0f);
    g_1077748c->Draw(v, num / 3, 0x144, 4, 0, 3, 1, 1);
}

struct s_GAM_tex120 { int _00[0x8f]; void *m_23c; };
extern s_GAM_tex120 *g_10830024[0xa0];

class c_GAM_wmenu91 {
public:
    void Draw();                                    // 0x1011e990
    int m_0, _4;
    float m_8, m_c;
    int m_10;
    unsigned int m_14;
    int m_18[1];
};

// STUB: GAME 0x1011e990 frame and register details
void c_GAM_wmenu91::Draw()
{
    s_GAM_vtx v[6];
    s_GAM_quadW q;
    unsigned int num, i, w, h;
    if (!m_0)
        return;
    q.num = &num;
    q.buf = v;
    float y = 10.0f;
    for (i = 0; i < m_14; i++) {
        if (m_c > 0.0f && m_10 == i) {
            if (fmod(m_c, 0.15000000596046448) < 0.079999998211860657)
                q.col = 0xffffffff;
            else
                q.col = 0x55ffffff;
        } else if (m_10 == i)
            q.col = 0xffffff - ((int)(m_8 * -255.0f) << 24);
        else
            q.col = 0xffffff - ((int)(m_8 * -127.5f) << 24);
        num = 0;
        q.u0 = 0;
        q.u1 = 1.0f;
        q.v0 = 0.5f;
        if (i != m_10)
            q.v0 = 0;
        q.v1 = q.v0 + 0.5f;
        q.y0 = y;
        q.y1 = y + 64.0f;
        q.x1 = g_10777488 - 10.0f;
        if (g_10830024[m_18[i]]->m_23c)
            g_1077748c->GetTexSize(g_10830024[m_18[i]]->m_23c, &w, &h);
        else
            w = 0x40;
        q.x0 = q.x1 - (float)w;
        GAM_AddQuadW(&q, 1.0f);
        g_1077748c->Draw(v, num / 3, 0x144, 4, (int)g_10830024[m_18[i]]->m_23c, 3, 1, 1);
        y += 67.0f;
    }
}

struct s_GAM_viewCfg;
class c_GAM_loadOut {
public:
    int _00[0x19];
    int m_64, m_68, m_6c, m_70, _74, m_78;
    int _7c;
};
class c_GAM_1080c910 {
public:
    void Func_101b4300(c_GAM_loadOut *c);           // 0x101b4300
    void AddTimeEx(float t);                        // 0x101b4c20
    void Func_101b4c40();                           // 0x101b4c40
    int _0;
};
extern c_GAM_1080c910 g_10740f28;
void GAM_ChatRect(float *pos, float *size);         // 0x1011edb0

// STUB: GAME 0x101264c0 frame and register details
void GAM_101264c0(float dt, c_GAM_loadOut *p)
{
    float pos[2], size[2];
    COM_EXCP_SetProc(0, 0x82a64a);
    GAM_ChatRect(pos, size);
    COM_EXCP_SetProc(0, 0x82a64b);
    if ((float)g_1077748c->GetW() > pos[0] && (float)g_1077748c->GetH() > pos[1] && !(size[0] < 0.0f) && !(size[1] < 0.0f)) {
        COM_EXCP_SetProc(0, 0x82a64c);
        p->m_64 = (int)(pos[0] >= 0.0f ? pos[0] : 0.0f);
        p->m_68 = (int)(pos[1] >= 0.0f ? pos[1] : 0.0f);
        size[0] -= pos[0];
        size[1] -= pos[1];
        p->m_6c = (int)((float)g_1077748c->GetW() < (float)(unsigned int)p->m_64 + size[0] ? (float)(g_1077748c->GetW() - p->m_64) : size[0]);
        p->m_70 = (int)((float)g_1077748c->GetH() < (float)(unsigned int)p->m_68 + size[1] ? (float)(g_1077748c->GetH() - p->m_68) : size[1]);
        p->m_78 = 1;
        COM_EXCP_SetProc(0, 0x82a64d);
        g_10740f28.Func_101b4300(p);
        COM_EXCP_SetProc(0, 0x82a64e);
        g_10740f28.AddTimeEx(dt);
        COM_EXCP_SetProc(0, 0x82a64f);
        g_10740f28.Func_101b4c40();
        COM_EXCP_SetProc(0, 0x82a650);
    }
}

// STUB: GAME 0x101269f0 frame and register details
void GAM_101269f0(float a, int b)
{
    s_GAM_vtx v[12];
    s_GAM_quadW q;
    char text[16];
    float x, y, w, h;
    unsigned int num = 0;
    g_1077748c->GetView(&x, &y, &w, &h);
    q.num = &num;
    q.buf = v;
    float px = x + w - 41.0f;
    float py = y + h - 122.0f;
    q.u0 = 59.0f;
    q.v0 = 114.0f;
    q.u1 = 92.0f;
    q.v1 = 147.0f;
    q.x0 = px;
    q.y0 = py;
    q.x1 = px + 33.0f;
    q.y1 = py + 33.0f;
    switch (b) {
    case 0:
    case 2:
        q.col = 0xffffffff;
        break;
    case 1:
        q.col = 0x50ffffff;
        break;
    }
    GAM_AddQuadW(&q, 1.0f / g_10770d30);
    g_1077748c->SetState(0);
    g_1077748c->Draw(v, num / 3, 0x144, 4, g_1075cd78, 3, 1, 1);
    g_1077748c->SetState(1);
    if (a > 0.0f) {
        sprintf(text, "%d", (int)(a + 1.0f));
        px -= 4.0f;
        g_1077748c->PrintA(px - g_1077748c->TextWA(3, 1.0f, text), py - 2.0f, 3, 1.0f, 1.0f, 0xaabda86e, text);
    }
}
