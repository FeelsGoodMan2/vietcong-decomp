// Word wrapping of a wide string against a box: how many lines fit and where the next page starts.
#include <windows.h>

struct s_GUI_glyph { int m_0, m_4; };              // width, height
int GUI_HashGet(void *h, int k, s_GUI_glyph **out); // 0x10023b60
int GUI_HashDel(void *h, int k);                    // 0x10023ba0
struct s_GAM_fontOpt;
class c_GUI_measure {
public:
    void Load(unsigned int c, s_GAM_fontOpt *a, HDC dc); // 0x10006cc0
    s_GUI_glyph *Glyph(int ch, s_GUI_glyph **g);

    int _00[4];
    unsigned char m_10;
    int _14;
    int m_18;                       // line height
    int _1c;
    void *m_20;                     // glyph table
    int _24[2];
    int m_2c[4];
    HDC m_3c;
};
struct s_GUI_fit { int m_0, m_4, m_8, m_c; };      // width, used height, lines, next offset
class c_GAM_fwd {
public:
    int Func_100078e0(unsigned short *text, int start, int w, int h, s_GUI_fit *out);
};

__forceinline int GUI_GetGlyph114(c_GUI_measure *m, int ch, s_GUI_glyph **g)
{
    if (!GUI_HashGet(m->m_20, ch, g))
        return 1;
    if (!(m->m_10 & 2))
        return 0;
    m->Load(ch, (s_GAM_fontOpt *)m->m_2c, m->m_3c);
    s_GUI_glyph *n;
    if (GUI_HashGet(m->m_20, ch, &n))
        return 0;
    if (n->m_4 > m->m_18)
        m->m_18 = n->m_4;
    *g = n;
    return 1;
}

// STUB: GAME 0x100078e0 registers and block layout, logic complete
int c_GAM_fwd::Func_100078e0(unsigned short *text, int start, int w, int h, s_GUI_fit *out)
{
    c_GUI_measure *m = (c_GUI_measure *)this;
    s_GUI_glyph *g;
    unsigned int tab;
    if (GUI_GetGlyph114(m, 'W', &g)) {
        int gw = g->m_0;
        if (gw > w) {
            GUI_HashDel(m->m_20, 'W');
            out->m_0 = w;
            out->m_4 = 0;
            out->m_8 = 0;
            out->m_c = 0;
            return 0;
        }
        tab = gw * 4;
        GUI_HashDel(m->m_20, 'W');
    }
    int used = 0;
    int lines = 0;
    int width = 0;
    int next = start;
    int lineStart = start;
    int brk = start;
    int i = start;
    int pending;
    while (text[i]) {
        unsigned short ch = text[i];
        pending = 1;
        switch (ch) {
        case '\t':
            width = ((unsigned int)width / tab + 1) * tab;
            brk = i + 1;
            break;
        case '\n':
            if (m->m_18 + used >= h)
                goto full;
            lines++;
            used += m->m_18;
            brk = i + 1;
            next = i;
            pending = 0;
            lineStart = brk;
            width = 0;
            goto glyph;
        case 0x0f:
            if (m->m_18 + used >= h)
                goto full;
            next = i;
            pending = 0;
            if (GUI_GetGlyph114(m, '-', &g)) {
                used += m->m_18;
                lines++;
                GUI_HashDel(m->m_20, '-');
            }
            lines++;
            used += m->m_18;
            brk = i + 1;
            lineStart = brk;
            width = 0;
            break;
        case ' ':
            brk = i + 1;
        default:
        glyph:
            if (GUI_GetGlyph114(m, ch, &g)) {
                width += g->m_0;
                GUI_HashDel(m->m_20, ch);
            }
            break;
        }
        if (width >= w) {
            if (m->m_18 + used >= h)
                goto full;
            if (lineStart == brk) {
                next = i;
                pending = 1;
                brk = i;
                lineStart = i;
            } else {
                next = brk;
                pending = 0;
                lineStart = brk;
                i = brk;
            }
            lines++;
            used += m->m_18;
            width = 0;
        } else
            i++;
    }
    if (i == start || pending) {
        if (m->m_18 + used < h) {
            next = i;
            lines++;
        }
    }
    out->m_0 = w;
    out->m_4 = m->m_18 + used;
    out->m_8 = lines;
    out->m_c = next;
    return 0;
full:
    out->m_0 = w;
    out->m_4 = used;
    out->m_8 = lines;
    out->m_c = next;
    return 1;
}
