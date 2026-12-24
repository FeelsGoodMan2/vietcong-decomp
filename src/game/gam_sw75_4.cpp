// options window (vtable 101e8e14): box layout
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};
class c_GAM_fwd {
public:
    int Func_10007680(int a, int b, int c);         // 0x10007680
};
class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};
struct s_GAM_box {
    int x, y, w, h;
};

extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;

class c_GAM_w8e14 {
public:
    int Layout();                                   // 0x10107bd0

    int _00[3];
    s_GAM_box m_rc;                                 // +0x0c
    int _1c;
    c_GAM_styleR *m_20;                             // +0x20
    int _24[28];
    c_GAM_fwd *m_94;                                // +0x94
    int _98[22];
    s_GAM_box m_f0, m_100, m_110, m_120, m_130, m_140, m_150, m_160, m_170, m_180; // +0xf0
    s_GAM_box m_190, m_1a0, m_1b0, m_1c0, m_1d0, m_1e0, m_1f0, m_200, m_210, m_220; // +0x190
    s_GAM_box m_230, m_240, m_250, m_260, m_270, m_280, m_290; // +0x230
};

// STUB: GAME 0x10107bd0 stack slot layout differs (frame 0x30 vs 0x3c), values verified by emutest
int c_GAM_w8e14::Layout()
{
    s_GAM_box rc = m_rc;
    int rh;
    c_GAM_fwd *font;
    m_20->GetMetric(0x16, &rh);
    int sw = g_1071bac0 + g_1071bb50 * 2 + 2;
    unsigned int lw = rc.w - sw + 1;
    if (m_20->GetMetric(0x11, &font))
        return -1;

    m_f0.x = 0;
    m_f0.y = 0;
    m_f0.w = lw;
    m_f0.h = rh;

    m_110.x = 0;
    m_110.y = rh - 1;
    m_110.w = lw - 1;
    m_110.h = (rc.h - 5 * rh - g_1071bb50 * 2 - g_1071bafc) / (unsigned int)(rh - 1) * (rh - 1) + 1;

    s_GAM_box sz;
    sz.x = 0;
    sz.y = 0;
    font->Func_10007680((int)WTXT_Get(0x1fb8), (int)&sz, 0);
    m_1b0.x = 0;
    m_1b0.y = rh - 1;
    m_1b0.w = sz.w + 0x28;
    m_1b0.h = m_110.h;

    m_190.x = 0;
    m_190.y = m_110.y + m_110.h - 1;
    m_190.w = lw;
    m_190.h = g_1071bafc + g_1071bb50 * 2;

    m_1a0.x = lw - g_1071bac0 - g_1071bb50;
    m_1a0.y = g_1071bb50 + m_190.y;
    m_1a0.w = g_1071bac0;
    m_1a0.h = g_1071bafc;

    m_120.x = 0;
    m_120.y = m_190.y + m_190.h - 1;
    m_120.w = lw;
    m_120.h = m_rc.h - m_120.y - rh + 1;

    m_130.x = 0;
    m_130.y = m_120.y + m_120.h - 1;
    m_130.w = lw;
    m_130.h = rh;

    m_140.x = lw - 1;
    m_140.y = 0;
    m_140.w = sw;
    m_140.h = m_rc.h;

    m_150.x = lw + g_1071bb50;
    m_150.y = g_1071bb50 + 1;
    m_150.w = g_1071bac0;
    m_150.h = g_1071bafc;

    m_290.x = g_1071bb50 + lw;
    m_290.y = m_150.y + m_150.h + g_1071bb50;
    m_290.w = g_1071bac0;
    m_290.h = g_1071bafc;

    m_160.x = g_1071bb50 + lw;
    m_160.y = m_290.y + g_1071bafc + g_1071bb50 * 2 + rh;
    m_160.w = g_1071bac0;
    m_160.h = g_1071bafc;

    m_170.x = g_1071bb50 + lw;
    m_170.y = m_160.y + m_160.h + g_1071bb50;
    m_170.w = g_1071bac0;
    m_170.h = rh;

    m_180.x = g_1071bb50 + lw;
    m_180.y = m_170.y + (g_1071bb50 + rh) * 2;
    m_180.w = g_1071bac0;
    m_180.h = rh;

    m_1c0.x = 0;
    m_1c0.y = m_f0.h - 1;
    m_1c0.w = lw;
    m_1c0.h = ((unsigned int)(rc.h - rh * 2) >> 1) - rh;

    m_1d0.x = g_1071bb50;
    m_1d0.y = m_1c0.y + g_1071bb50;
    m_1d0.w = (lw - g_1071bb50 * 2) / 3;
    m_1d0.h = rh;

    m_1e0.x = m_1d0.x + m_1d0.w;
    m_1e0.y = m_1d0.y;
    m_1e0.w = m_1d0.w;
    m_1e0.h = rh;

    m_1f0.x = m_1e0.x + m_1d0.w;
    m_1f0.y = m_1d0.y;
    m_1f0.w = m_1d0.w;
    m_1f0.h = rh;

    m_200.x = g_1071bb50;
    m_200.y = g_1071bb50 + m_1d0.y + m_1d0.h;
    m_200.w = m_1d0.w;
    m_200.h = rh;

    int y = m_1c0.h + m_1c0.y - 1;
    sz.x = 0;
    sz.y = 0;
    font->Func_10007680((int)WTXT_Get(0x1fca), (int)&sz, 0);
    m_230.x = 0;
    m_230.y = y;
    m_230.w = sz.w + 10;
    m_230.h = rh;

    sz.x = 0;
    sz.y = 0;
    font->Func_10007680((int)WTXT_Get(0x1fc6), (int)&sz, 0);
    m_210.w = sz.w + 10;
    if (m_230.w < m_210.w)
        m_230.w = m_210.w;
    else
        m_210.w = m_230.w;

    m_210.x = 0;
    m_210.y = y + rh - 1;
    m_210.h = rh;

    m_220.x = m_230.x + m_230.w - 1;
    m_220.y = m_210.y;
    sw = lw - m_230.w + 1;
    m_220.w = sw;
    m_220.h = rh;

    m_240.x = m_230.x + m_230.w - 1;
    m_240.y = y;
    m_240.w = sw;
    m_240.h = rh;

    m_250.x = 0;
    m_250.y = m_210.y + rh - 1;
    m_250.w = lw;
    m_250.h = m_rc.h - m_250.y - rh + 1;

    s_GAM_box sz2;
    sz2.x = 0;
    sz2.y = 0;
    m_94->Func_10007680((int)WTXT_Get(0x1fcc), (int)&sz2, 0);
    m_280.y = m_250.y + (m_250.h - g_1071bafc - g_1071bb50) - 1;
    m_280.w = sz2.w + g_1071bafc * 2;
    m_280.h = g_1071bafc;
    m_280.x = m_250.w - g_1071bb50 - m_280.w - 1;

    m_260.x = g_1071bb50;
    m_260.y = m_250.y + g_1071bb50;
    m_260.w = (lw - g_1071bb50 * 2) >> 1;
    m_260.h = rh;

    m_270.x = g_1071bb50;
    m_270.y = g_1071bb50 + m_260.y + rh;
    m_270.w = m_260.w;
    m_270.h = rh;

    ((c_GAM_ref8 *)font)->Release();
    return 0;
}
