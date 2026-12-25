// Multiplayer server settings page: computes the rectangles of all controls.
class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_box {
    int x, y, w, h;
};

extern int g_1071bb50;

class c_GAM_w88f0 {
public:
    void Layout();

    int _00[5];
    int m_14;                       // +0x14 width
    int m_18;                       // +0x18 height
    int m_1c;
    c_GAM_styleR *m_20;             // +0x20
    int _24[91];
    s_GAM_box m_190, m_1a0, m_1b0, m_1c0, m_1d0, m_1e0, m_1f0, m_200; // +0x190
    s_GAM_box m_210, m_220, m_230, m_240, m_250, m_260, m_270, m_280; // +0x210
    s_GAM_box m_290, m_2a0, m_2b0, m_2c0, m_2d0, m_2e0, m_2f0, m_300; // +0x290
    s_GAM_box m_310, m_320, m_330, m_340, m_350, m_360, m_370, m_380; // +0x310
    s_GAM_box m_390, m_3a0, m_3b0, m_3c0, m_3d0, m_3e0; // +0x390
    s_GAM_box *m_3f0;               // +0x3f0 rows
    s_GAM_box *m_3f4;               // +0x3f4 controls
    int m_3f8, m_3fc;               // +0x3f8
    unsigned int m_400;             // +0x400
    int m_404;
    unsigned int m_408;             // +0x408
    int *m_40c;                     // +0x40c
};

// STUB: GAME 0x100fc640 complete (emutest OK), 93 % aligned, registers and order
void c_GAM_w88f0::Layout()
{
    unsigned int k;
    m_20->GetMetric(0x16, &k);
    int half = m_14 / 2;
    m_1b0.x = 0;
    m_1b0.y = 0;
    m_1b0.w = half;
    m_1b0.h = k;
    m_350 = m_1b0;
    m_350 = m_1b0;
    m_350.y += m_1b0.h - 1;
    int lw = half - k * 3;
    m_350.w = lw;
    m_360 = m_350;
    m_360.x += half - k;
    m_360.w = k;
    m_340 = m_350;
    m_340.x += m_350.w - 1;
    m_340.w = m_360.x - m_350.w + 2;
    m_390 = m_350;
    m_390.y += m_350.h - 1;
    m_3b0 = m_390;
    m_3b0.x += m_390.w - 1;
    m_3b0.w = half - m_3b0.x;
    m_290 = m_390;
    m_290.y += m_1b0.h - 1;
    m_290.w = lw;
    m_330 = m_290;
    m_330.x += half - k;
    m_330.w = k;
    m_280 = m_290;
    m_280.x += m_290.w - 1;
    m_280.w = m_330.x - m_290.w + 2;
    m_240 = m_290;
    m_240.y += k - 1;
    m_2f0 = m_280;
    m_2f0.y = m_240.y;
    m_2b0 = m_330;
    m_2b0.y = m_240.y;
    m_2a0 = m_240;
    m_2a0.y += k - 1;
    m_300 = m_2f0;
    m_300.y = m_2a0.y;
    m_2c0 = m_2b0;
    m_2c0.y = m_2a0.y;
    m_250 = m_2a0;
    m_250.y += k - 1;
    m_310 = m_300;
    m_310.y = m_250.y;
    m_2d0 = m_2c0;
    m_2d0.y = m_250.y;
    m_260 = m_250;
    m_260.y += k - 1;
    m_320 = m_310;
    m_320.y = m_260.y;
    m_2e0 = m_2c0;
    m_2e0.y = m_260.y;
    m_190.x = 0;
    m_190.y = m_260.h + m_260.y - 1;
    m_190.w = half;
    m_190.h = m_18 - m_190.y;
    m_1c0.x = 4;
    unsigned int kh = k >> 1;
    m_1c0.y = kh;
    m_1c0.w = half - g_1071bb50 * 2;
    m_1c0.h = k;
    m_1d0 = m_1c0;
    m_1d0.y += k - 1;
    m_1e0 = m_1d0;
    m_1e0.y += k - 1;
    m_210 = m_1e0;
    m_210.y += k - 1;
    m_1f0 = m_210;
    m_1f0.y += k - 1;
    m_200 = m_1f0;
    m_200.y += k - 1;
    m_270 = m_200;
    m_270.y += k - 1;
    m_220 = m_270;
    m_220.y += kh + k - 1;
    m_230 = m_220;
    m_230.y += k - 1;

    unsigned int i;
    int j = 0;
    for (i = 0; i < m_408; i++) {
        m_3f0[i].x = half - 1;
        m_3f0[i].y = (k - 1) * i;
        m_3f0[i].h = k;
        if (m_40c[i]) {
            m_3f0[i].w = m_14 - half + 1;
        } else {
            m_3f0[i].w = (m_14 - half + 1) * 3 / 5;
            m_3f4[j] = m_3f0[i];
            m_3f4[j].x = m_3f0[i].w + m_3f0[i].x - 1;
            m_3f4[j].w = m_14 - m_3f4[j].x;
            j++;
        }
    }

    if (m_3fc == 2) {
        m_1a0.x = half - 1;
        m_1a0.y = m_3f0[i - 1].y + m_3f0[i - 1].h - 1;
        m_1a0.w = m_14 - half + 1;
        m_1a0.h = m_18 - m_1a0.y;
    } else {
        int x = half - 1;
        m_1a0.x = x;
        m_370.x = x;
        m_1a0.y = m_3f0[i - 1].y + m_3f0[i - 1].h - 1;
        m_1a0.w = m_14 - half + 1;
        m_370.h = k;
        m_1a0.h = m_18 - k * 4 - m_1a0.y + 4;
        m_370.y = m_1a0.y + m_1a0.h - 1;
        m_370.w = m_1a0.w / 2;
        m_3c0 = m_370;
        m_3c0.x += m_370.w - 1;
        m_3c0.w = m_1a0.w - m_370.w + 1;
        m_380 = m_370;
        m_380.y += k - 1;
        m_3d0 = m_3c0;
        m_3d0.y += k - 1;
        m_3a0 = m_3d0;
        m_3a0.x = x;
        m_3a0.w = m_1a0.w;
        m_3a0.y += k - 1;
        m_3e0 = m_3a0;
        m_3e0.y += k - 1;
    }
}
