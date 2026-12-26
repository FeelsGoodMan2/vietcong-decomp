// Swarm 120, part 3: debug text overlays.
#include <windows.h>
#include <stdio.h>

struct s_BES_RenderStat { int m_0, m_4, m_8, m_c, m_10; };
struct s_COM_sarea {
    unsigned int m_0;
    char m_4[0x20];
    int m_24;
    float m_28;
    int _2c;
    float m_30;
};
__declspec(dllimport) s_BES_RenderStat *BES_RenderStat_Get();
__declspec(dllimport) void BES_RenderStat_Clear();
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);

struct s_GAM_texStat { int m_0, m_4, m_8, m_c, m_10, m_14; };
class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12) VX4(16)
    virtual void V20();                             // +0x50
    virtual unsigned int GetFaces(unsigned int *blocks); // +0x54
    virtual void V22(); virtual void V23();
    VX4(24)
    virtual float *GetCamera();                     // +0x70
    virtual void V29(); virtual void V30(); virtual void V31();
    VX4(32) VX4(36) VX4(40) VX4(44) VX4(48) VX4(52)
    virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int FontH(int font);           // +0xec
    virtual void V60(); virtual void V61(); virtual void V62();
    virtual void Printf(float x, float y, int font, float sx, float sy, unsigned long col, const char *fmt, ...); // +0xfc
    VX4(64) VX4(68) VX4(72) VX4(76) VX4(80) VX4(84) VX4(88) VX4(92) VX4(96) VX4(100) VX4(104)
    virtual void V108(); virtual void V109();
    virtual s_GAM_texStat *GetTexStat();            // +0x1b8
};
extern c_GAM_drv8 *g_1077748c;

extern float g_107774b8, g_10778f54, g_1077845c, g_1077796c;
extern int g_10778f4c, g_10778f50;

class c_GAM_rec5 {
public:
    unsigned char *At(int i);                       // 0x10088030
    int _0;
};
extern c_GAM_rec5 g_1054dab8;
class c_GAM_ply8 {
public:
    int _00[0x19b];
    unsigned long m_66c;
};
extern c_GAM_ply8 *g_1080d458;

int GAM_DrawNetInfo();                              // 0x10164e50

// FUNCTION: GAME 0x1012a470
void GAM_1012a470()
{
    unsigned int blocks;
    unsigned int faces = g_1077748c->GetFaces(&blocks);
    g_1077748c->V20();
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
                       "fps: %3.1f   faces: %d   blocks: %d   coord: %2.1f / %2.1f", g_1077845c, faces, blocks,
                       g_1077748c->GetCamera()[0], g_1077748c->GetCamera()[1]);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    s_BES_RenderStat *st = BES_RenderStat_Get();
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
                       "nodes: %d  bsph:%d  objs: %d  spo: %d , %d", st->m_0, st->m_4, st->m_8, st->m_10, st->m_c);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    BES_RenderStat_Clear();
}

// FUNCTION: GAME 0x1012a5c0
void GAM_1012a5c0()
{
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
                       "Last missile mat: %s    Last player mat: %s", g_1054dab8.At(0), g_1054dab8.At(1));
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
                       "Soundsystem: %2.2f%%", g_1077796c * 100.0f);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    if (g_1080d458) {
        unsigned long id = g_1080d458->m_66c;
        g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
                           "Env.name: '%s'  EAX: %d   rain: %2.2f   wet: %d   interior: %d   inner obstr.: %2.2f",
                           COM_SAREA_Get(id)->m_4, COM_SAREA_Get(id)->m_24, COM_SAREA_Get(id)->m_30,
                           COM_SAREA_Get(id)->m_0 & 1, (COM_SAREA_Get(id)->m_0 >> 1) & 1, COM_SAREA_Get(id)->m_28);
        g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    }
}

// FUNCTION: GAME 0x1012afb0
void GAM_1012afb0()
{
    char text[256];
    s_GAM_texStat *st = g_1077748c->GetTexStat();
    if (!st)
        return;
    sprintf(text, "Textures: %d  MPix: %2.2f   MB: %2.2f", st->m_0, (unsigned int)st->m_4 * 9.53674316e-07f,
            (unsigned int)st->m_8 * 9.53674316e-07f);
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, text);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    sprintf(text, "Lightmaps: %d  MPix: %2.2f   MB: %2.2f", st->m_c, (unsigned int)st->m_10 * 9.53674316e-07f,
            (unsigned int)st->m_14 * 9.53674316e-07f);
    g_1077748c->Printf(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, text);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
}

extern int g_1079e1d4, g_1079e1e8, g_1079e1ec, g_1079e1f0;
extern int g_1079e154, g_1079e168, g_1079e16c, g_1079e170;
extern int g_1079e194, g_1079e1a8, g_1079e1ac, g_1079e1b0;
extern int g_1079df14, g_1079df28, g_1079df2c, g_1079df30;

// FUNCTION: GAME 0x1012bac0
void GAM_1012bac0()
{
    if (GAM_DrawNetInfo())
        return;
    g_1077748c->Printf(10.0f, g_107774b8, 1, 1.0f, 1.0f, g_10778f50, "NET SRV Send: %d/%d [%d/%d]",
                       g_1079e1ec, g_1079e1f0, g_1079e1d4 * 2, g_1079e1e8 * 2);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    g_1077748c->Printf(10.0f, g_107774b8, 1, 1.0f, 1.0f, g_10778f50, "NET SRV Received: %d/%d [%d/%d]",
                       g_1079e16c, g_1079e170, g_1079e154 * 2, g_1079e168 * 2);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    g_1077748c->Printf(10.0f, g_107774b8, 1, 1.0f, 1.0f, g_10778f50, "NET CLN Send: %d/%d [%d/%d]",
                       g_1079e1ac, g_1079e1b0, g_1079e194 * 2, g_1079e1a8 * 2);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
    g_1077748c->Printf(10.0f, g_107774b8, 1, 1.0f, 1.0f, g_10778f50, "NET CLN Received: %d/%d [%d/%d]",
                       g_1079df2c, g_1079df30, g_1079df14 * 2, g_1079df28 * 2);
    g_107774b8 += (float)g_1077748c->FontH(g_10778f4c) * g_10778f54;
}
