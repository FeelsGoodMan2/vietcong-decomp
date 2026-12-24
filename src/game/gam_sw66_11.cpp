#include <windows.h>

void *operator new(unsigned int n);
void operator delete(void *p);
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150
int GAM_10023b60(int a, int b, int c);                  // 0x10023b60
int GAM_10023ba0(int a, int b);                         // 0x10023ba0

struct s_GAM_fontOpt;
class c_GUI_bitmap;

class c_GUI_measure {
public:
    void Load(unsigned int c, s_GAM_fontOpt *a, HDC dc);        // 0x10006cc0
    unsigned int Draw(c_GUI_bitmap *dst, int color, const unsigned short *s, unsigned int from, unsigned int to,
                      int ox, int oy, unsigned int tab);        // 0x10008220
};

class c_GAM_fwd {
public:
    int Func_10007d30(int a, int b, int c, int d, int e); // 0x10007d30

    __forceinline int Glyph(int c, int **p)
    {
        if (!GAM_10023b60(m_20, c, (int)p))
            return 1;
        if (!(m_10 & 2))
            return 0;
        ((c_GUI_measure *)this)->Load(c, (s_GAM_fontOpt *)m_2c, m_3c);
        int *q;
        if (GAM_10023b60(m_20, c, (int)&q))
            return 0;
        if (q[1] > m_18)
            m_18 = q[1];
        *p = q;
        return 1;
    }

    unsigned char _00[0x10];
    unsigned char m_10;
    unsigned char _11[7];
    int m_18;                       // line height
    int _1c;
    int m_20;                       // glyph table
    int _24[2];
    int m_2c[4];
    HDC m_3c;
};

// STUB: GAME 0x10007d30 frame 4 bytes larger and registers, logic complete
int c_GAM_fwd::Func_10007d30(int a, int b, int c, int d, int e)
{
    int *rect = (int *)e;
    const unsigned short *s = (const unsigned short *)c;
    int h = rect[3] - rect[1];
    int w = rect[2] - rect[0];
    int *ent;
    if (!Glyph('W', &ent))
        return 0;
    if (ent[0] > w) {
        GAM_10023ba0(m_20, 'W');
        return 0;
    }
    unsigned int tab = ent[0] * 4;
    GAM_10023ba0(m_20, 'W');

    int y = 0;
    int height = 0;
    int lines = 0;
    int x = 0;
    int pending = 1;
    unsigned int brk = d;
    unsigned int start = d;
    unsigned int i = d;
    while (s[i]) {
        pending = 1;
        unsigned int ch = s[i];
        switch (ch) {
        case ' ':
            brk = i + 1;
        default:
        measure:
            if (Glyph(ch, &ent)) {
                x += ent[0];
                GAM_10023ba0(m_20, ch);
            }
            break;
        case '\n':
            if (m_18 + y >= h)
                return lines;
            ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, s, start, i, rect[0], rect[1] + y, tab);
            lines++;
            brk = i + 1;
            start = i + 1;
            y += m_18;
            height += m_18;
            pending = 0;
            x = 0;
            goto measure;
        case '\t':
            brk = i + 1;
            x = ((unsigned int)x / tab + 1) * tab;
            break;
        case 0xf:
            if (m_18 + y >= h)
                return lines;
            ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, s, start, i, rect[0], rect[1] + y, tab);
            pending = 0;
            {
                int *dash;
                if (Glyph('-', &dash)) {
                    int n = w / dash[0] + 1;
                    unsigned short *buf = (unsigned short *)operator new(n * 2);
                    GAM_FillMem(buf, 2, n - 1, '-');
                    buf[n - 1] = 0;
                    height += m_18;
                    y += m_18;
                    ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, buf, 0, n - 1, rect[0], rect[1] + y, tab);
                    lines++;
                    operator delete(buf);
                    GAM_10023ba0(m_20, '-');
                }
            }
            lines++;
            y += m_18;
            brk = i + 1;
            start = i + 1;
            height += m_18;
            x = 0;
            break;
        }
        if (x >= w) {
            if (m_18 + y >= h)
                return lines;
            if (start == brk) {
                ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, s, start, i, rect[0], rect[1] + y, tab);
                brk = i;
                pending = 1;
                start = i;
            } else {
                ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, s, start, brk, rect[0], rect[1] + y, tab);
                pending = 0;
                start = brk;
                i = brk;
            }
            lines++;
            y += m_18;
            height += m_18;
            x = 0;
        } else
            i++;
    }
    if (pending) {
        if (m_18 + y < h) {
            ((c_GUI_measure *)this)->Draw((c_GUI_bitmap *)a, b, s, start, i, rect[0], rect[1] + y, tab);
            lines++;
        }
    }
    return lines;
}
