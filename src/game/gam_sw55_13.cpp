// Swarm 55: player list layout.
#include <windows.h>

int GAM_Round(float x);                             // 0x10023d80

extern unsigned int g_1071bac0, g_1071bafc;
extern int g_1071bb50;
extern float g_1071bbb0;

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void GetRange(int *a, int *b);                  // 0x10006500
    void Resize(int w, int h);                      // 0x10005870

    int _00[8];
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_box {
    int x, y, w, h;
};

class c_GAM_plList {
public:
    void Layout();

    int _00[5];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    int _1c;
    c_GAM_styleR *m_20;             // +0x20
    int _24[0x4a];
    s_GAM_box m_14c;                // +0x14c
    s_GAM_box m_15c;                // +0x15c
    s_GAM_box m_16c;                // +0x16c
    s_GAM_box m_17c;                // +0x17c
    s_GAM_box m_18c;                // +0x18c
    s_GAM_box m_19c;                // +0x19c
    s_GAM_box m_1ac;                // +0x1ac
    s_GAM_box m_1bc;                // +0x1bc
    s_GAM_box m_1cc[5];             // +0x1cc
    s_GAM_box m_21c[5];             // +0x21c
    int _26c[0xc];
    c_GAM_bitmap *m_29c;            // +0x29c
    c_GAM_bitmap *m_2a0;
    c_GAM_bitmap *m_2a4;
    c_GAM_bitmap *m_2a8;
};

// STUB: GAME 0x100dfe10 register allocation
void c_GAM_plList::Layout()
{
    int line;
    m_20->GetMetric(0x16, &line);
    int top = g_1071bac0 + g_1071bb50 * 2 + 2;
    m_17c.x = m_14 - top;
    m_17c.y = 0;
    m_17c.w = top;
    m_17c.h = m_18;
    m_14c.h = m_18 - line * 10 + 10;
    m_14c.x = 0;
    m_14c.y = 0;
    m_14c.w = m_17c.x * 2 / 5;
    int i;
    int off = 0;
    for (i = 0; i < 5; i++) {
        m_21c[i].x = 0;
        m_21c[i].y = off + m_14c.y + m_14c.h - 1;
        m_21c[i].w = m_14c.w;
        m_21c[i].h = line;
        off += line * 2 - 2;
    }
    off = 0;
    for (i = 0; i < 5; i++) {
        m_1cc[i].x = 0;
        m_1cc[i].y = off + m_14c.y + line + m_14c.h - 2;
        m_1cc[i].w = m_14c.w;
        m_1cc[i].h = line;
        off += line * 2 - 2;
    }
    m_15c.x = m_14c.w - 1;
    m_15c.w = m_14 - m_14c.w - top + 2;
    m_15c.y = 0;
    m_15c.h = m_15c.w * 186 / 290;
    m_15c.h = GAM_Round((float)m_15c.h * g_1071bbb0);
    m_16c = m_15c;
    m_16c.y += m_16c.h - 1;
    m_16c.h = m_18 - m_16c.y;
    m_1bc.x = g_1071bb50 + 1;
    m_1bc.y = m_17c.h - g_1071bafc - g_1071bb50 - 1;
    m_1bc.w = g_1071bac0;
    m_1bc.h = g_1071bafc;
    m_18c = m_1bc;
    m_18c.y = g_1071bb50 + 1;
    m_18c.h = line * 5 - 4;
    m_19c = m_18c;
    m_19c.y = m_18c.y + m_18c.h + line;
    m_19c.h = line;
    m_1ac = m_19c;
    m_1ac.y += line - 1;
    if (m_29c)
        m_29c->Release();
    if (m_2a0)
        m_2a0->Release();
    if (m_2a4)
        m_2a4->Release();
    if (m_2a8)
        m_2a8->Release();
    m_29c = new c_GAM_bitmap("G\\TEXTURES\\GUI\\US_Flag.tga");
    m_2a0 = new c_GAM_bitmap("G\\TEXTURES\\GUI\\US_Flag_Hilighted.tga");
    m_2a4 = new c_GAM_bitmap("G\\TEXTURES\\GUI\\VC_Flag.tga");
    m_2a8 = new c_GAM_bitmap("G\\TEXTURES\\GUI\\VC_Flag_Hilighted.tga");
    int bw, bh;
    m_29c->GetRange(&bw, &bh);
    m_1ac.h = (m_1ac.w - 2) * bh / bw;
    m_1ac.h = GAM_Round((float)m_1ac.h * g_1071bbb0) + 2;
    bh = m_1ac.h - 2;
    bw = m_1ac.w - 2;
    m_29c->Resize(bw, bh);
    m_2a0->Resize(bw, bh);
    m_2a4->Resize(bw, bh);
    m_2a8->Resize(bw, bh);
}
