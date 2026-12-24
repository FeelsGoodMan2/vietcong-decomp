// Worker 71: word wrapped text output into a rectangle.
#include <windows.h>

void GAM_10004c70(unsigned int *sb, int sw, int sh, int a1, int a2, unsigned int *db, int dw, int dh, int a3, int a4, int a5, int a6); // 0x10004c70
class c_GUI_bitmap {
public:
    void Fill(int x0, int y0, int x1, int y1, unsigned int c); // 0x10005ce0
    void Draw(int x, int y, c_GUI_bitmap *s, int a, int b, int w, int h)
    {
        if (s->m_w >= 1 && s->m_h >= 1)
            GAM_10004c70(m_bits, m_w, m_h, x, y, s->m_bits, s->m_w, s->m_h, a, b, w, h);
    }
    int _00[4];
    unsigned int *m_bits;
    int _14;
    int m_w;
    int m_h;
};
struct s_GUI_glyph { int m_w; int m_h; int m_kern; unsigned int m_color; c_GUI_bitmap *m_bm; };
struct s_SW71_ent { s_GUI_glyph *m_g; int m_w; int m_kern; };
int GAM_10023b60(int h, int key, s_GUI_glyph **out); // 0x10023b60
int GAM_10023ba0(int h, int key);                   // 0x10023ba0
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_wcslen(const unsigned short *s);            // 0x10023990
void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_10023140(void *p);                         // 0x10023140

class c_GAM_fwd {
public:
    void Load(unsigned int c, void *a, int b);      // 0x10006cc0
    void Func_100074a0(c_GUI_bitmap *dst, unsigned int color, int mode, int x, int y, char *s); // 0x100074a0
    int Func_100076a0(int mode, int a, int b, int c); // 0x100076a0
    void Func_10008460(c_GUI_bitmap *dst, unsigned int color, int mode, char *s, RECT *rc);
    int _00[4];
    int m_10;
    int _14;
    int m_18;
    int _1c;
    int m_20;
    int _24[2];
    int m_2c[4];
    int m_3c;
};

// STUB: GAME 0x10008460 register and stack slot allocation, frame 4 bytes larger
void c_GAM_fwd::Func_10008460(c_GUI_bitmap *dst, unsigned int color, int mode, char *s, RECT *rc)
{
    unsigned int w = rc->right - rc->left;
    unsigned int h = rc->bottom - rc->top;
    int x = 0;
    int y = 0;
    int start = 1;
    int over = 0;
    unsigned int i = 0;
    if ((unsigned int)(m_18 * 2) > h)
        over = 1;
    unsigned int n;
    if (mode == 1)
        n = GAM_StrLen(s);
    else
        n = GAM_wcslen((unsigned short *)s);
    if (!n)
        return;
    s_SW71_ent *tab = (s_SW71_ent *)GAM_AllocDbg(n * sizeof(s_SW71_ent), "iOutTextRect tmp", 0x12341234);
    unsigned int k;
    for (k = 0; k < n; k++) {
        unsigned int c;
        if (mode == 1)
            c = ((unsigned char *)s)[k];
        else
            c = ((unsigned short *)s)[k];
        if (c != '\n') {
            if (GAM_10023b60(m_20, c, &tab[k].m_g)) {
                if (!(m_10 & 2))
                    goto none;
                Load(c, m_2c, m_3c);
                s_GUI_glyph *g;
                if (GAM_10023b60(m_20, c, &g))
                    goto none;
                if (g->m_h > m_18)
                    m_18 = g->m_h;
                tab[k].m_g = g;
            }
            tab[k].m_w = tab[k].m_g->m_w;
            tab[k].m_kern = tab[k].m_g->m_kern;
        } else {
        none:
            tab[k].m_w = 0;
            tab[k].m_g = 0;
            tab[k].m_kern = 0;
        }
    }
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = 100;
    r.bottom = 100;
    Func_100076a0(1, (int)"...", (int)&r, 5);
    int dots = r.right - r.left;
    unsigned int next;
    if (mode == 1)
        next = *(unsigned char *)s;
    else
        next = *(unsigned short *)s;
    char *p = s;
    while (next) {
        unsigned int cur = next;
        if (mode == 1)
            next = ((unsigned char *)s)[i + 1];
        else
            next = *(unsigned short *)(p + 2);
        int sp;
        if (cur == '\n') {
            if (over)
                break;
            y += m_18;
            x = 0;
            if ((unsigned int)(y + m_18 * 2) > h)
                over = 1;
            start = 1;
        } else if (over) {
            int t = tab[i].m_w + dots + x;
            if (next)
                t -= tab[i].m_kern;
            if ((unsigned int)t > w) {
                int sum = 0;
                for (unsigned int j = i; j < n; j++) {
                    sum += tab[j].m_w;
                    if (j + 1 != n)
                        sum -= tab[j].m_kern;
                }
                if ((unsigned int)(sum + x) > w) {
                    Func_100074a0(dst, color, 1, rc->left + x, rc->top + y, "...");
                    break;
                }
            }
        } else {
            if (cur == ' ' || cur == '\t')
                sp = 1;
            else {
                sp = 0;
                if (start) {
                    unsigned int sum = 0;
                    for (start = i; (unsigned int)start < n;) {
                        sum += tab[start].m_w;
                        if (start + 1 != n)
                            sum -= tab[start].m_kern;
                        start++;
                        unsigned int ch;
                        if (mode == 1)
                            ch = ((unsigned char *)s)[start];
                        else
                            ch = ((unsigned short *)s)[start];
                        if (!ch || ch == '\n' || ch == ' ' || ch == '\t')
                            break;
                    }
                    if (sum + x > w && sum <= w) {
                        y += m_18;
                        x = 0;
                        if ((unsigned int)(y + m_18 * 2) > h)
                            over = 1;
                    }
                    goto done;
                }
            }
            {
                int t = tab[i].m_w + x;
                if (i + 1 != n)
                    t -= tab[i].m_kern;
                if ((unsigned int)t > w) {
                    y += m_18;
                    x = 0;
                    if ((unsigned int)(y + m_18 * 2) > h)
                        over = 1;
                }
            }
        done:
            start = sp;
        }
        s_GUI_glyph *g = tab[i].m_g;
        if (g && (x || cur != ' ')) {
            if ((m_10 & 1) && color != g->m_color) {
                g->m_bm->Fill(0, 0, g->m_w, g->m_h, color);
                g->m_color = color;
            }
            dst->Draw(rc->left + x, rc->top + y, g->m_bm, 0, 0, g->m_w, g->m_h);
            x += g->m_w;
            if (next)
                x -= g->m_kern;
        }
        i++;
        p += 2;
    }
    for (k = 0; k < n; k++)
        if (tab[k].m_g) {
            if (mode == 1)
                GAM_10023ba0(m_20, ((unsigned char *)s)[k]);
            else
                GAM_10023ba0(m_20, ((unsigned short *)s)[k]);
        }
    GAM_10023140(tab);
}
