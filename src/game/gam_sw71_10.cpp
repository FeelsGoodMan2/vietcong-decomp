// Worker 71: splits a subtitle text into lines and places them.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_101d75d8(unsigned short *d, const unsigned short *s);     // 0x101d75d8
unsigned int GAM_101d7632(const unsigned short *s);                // 0x101d7632

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
class c_GAM_drv7 {
public:
    V16(A) V16(B) V16(C) V4(D) V4(E) virtual void E8(); virtual void E9(); virtual void Ea();
    virtual unsigned int FontH(int font);           // +0xec
    V4(F)
    virtual float TextW(int font, float k, unsigned short *s); // +0x100
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_textLine {
    float m_x, m_y, m_sx, m_sy;
    int m_font;
    unsigned short *m_s;
    unsigned int m_color;
};

class c_GAM_viewCfg {
public:
    void Func_10127c30();
    __forceinline float Alpha()
    {
        float a;
        if (m_10 < m_00)
            return 0.0f;
        if (m_10 < m_04)
            a = (m_10 - m_00) / (m_04 - m_00);
        else if (m_10 < m_08)
            return 1.0f;
        else if (m_10 < m_0c)
            a = 1.0f - (m_10 - m_08) / (m_0c - m_08);
        else
            return 0.0f;
        if (a < 0.0f)
            return 0.0f;
        if (a > 1.0f)
            a = 1.0f;
        return a;
    }

    float m_00, m_04, m_08, m_0c;   // fade times
    float m_10;                     // time
    int m_14;                       // font
    int m_18;                       // text id
    int m_1c;                       // color
    float m_20, m_24;               // screen size
    float m_28, m_2c, m_30, m_34;   // left, right, top, bottom as parts of the screen
    int m_38;                       // most lines
    float m_3c;                     // width scale
    s_GAM_textLine *m_40;
    int m_44;                       // lines
    unsigned short *m_48;
    int m_4c, m_50;                 // horizontal and vertical alignment
};

#define GAM_EMIT_LINE                                                                   \
    switch (m_4c) {                                                                     \
    case 0:                                                                             \
        m_40[m_44].m_x = x0;                                                            \
        break;                                                                          \
    case 1: {                                                                           \
        int k = start;                                                                  \
        while (m_48[k] == ' ' || m_48[k] == '\t')                                       \
            k++;                                                                        \
        m_40[m_44].m_x = (x1 - x0) * 0.5f + x0 - g_1077748c->TextW(m_14, sx, m_48 + k) * 0.5f; \
        break;                                                                          \
    }                                                                                   \
    case 2:                                                                             \
        m_40[m_44].m_x = x1 - g_1077748c->TextW(m_14, sx, m_48 + start);                \
        break;                                                                          \
    }                                                                                   \
    m_40[m_44].m_y = m_44 * lh + y0;                                                    \
    m_40[m_44].m_sx = sx;                                                               \
    m_40[m_44].m_sy = sy;                                                               \
    m_40[m_44].m_font = m_14;                                                           \
    m_40[m_44].m_s = m_48 + start;                                                      \
    m_40[m_44].m_color = color;                                                         \
    m_44++;

// STUB: GAME 0x10127c30 frame 4 bytes larger, block order of the fade value and of the line loop
void c_GAM_viewCfg::Func_10127c30()
{
    if (m_48)
        operator delete(m_48);
    if (m_40)
        operator delete(m_40);
    unsigned short *text = WTXT_Get(m_18);
    int len = GAM_101d7632(text);
    if (len < 1)
        return;
    m_48 = new unsigned short[len + 1];
    if (!m_48)
        return;
    GAM_101d75d8(m_48, text);
    if (m_38 < 1)
        return;
    m_40 = (s_GAM_textLine *)operator new(m_38 * sizeof(s_GAM_textLine));
    if (!m_40)
        return;

    float x0 = m_28 * m_20;
    float x1 = m_2c * m_20;
    float y0 = m_30 * m_24;
    float y1 = m_34 * m_24;
    float height = y1 - y0;
    float lh = height / m_38;
    float sy = lh / g_1077748c->FontH(m_14);
    float sx = sy * m_3c;
    unsigned int color = ((int)(Alpha() * 255.0f) << 24) | (m_1c & 0xffffff);

    int start = 0;
    int i = 0;
    m_44 = 0;
    for (; m_48[i]; i++) {
        if (m_44 >= m_38)
            break;
        unsigned short c = m_48[i];
        if (c == '\n' || c == '\r' || c == '\\' && (m_48[i + 1] == 'n' || m_48[i + 1] == 'N')) {
            if (c == '\\' && (m_48[i + 1] == 'n' || m_48[i + 1] == 'N'))
                m_48[i + 1] = ' ';
            m_48[i] = 0;
            GAM_EMIT_LINE
            start = i + 1;
        }
    }
    if (m_44 < m_38 && i != start) {
        m_48[i] = 0;
        GAM_EMIT_LINE
    }

    switch (m_50) {
    case 1: {
        float d = height * 0.5f + y0 - m_44 * lh * 0.5f - y0;
        for (int k = 0; k < m_44; k++)
            m_40[k].m_y += d;
        break;
    }
    case 2: {
        float d = y1 - m_44 * lh - y0;
        for (int k = 0; k < m_44; k++)
            m_40[k].m_y += d;
        break;
    }
    }
}
