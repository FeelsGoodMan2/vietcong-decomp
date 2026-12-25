// Swarm 104, part 3: two widget layouts and a console command parser.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;
extern float g_1071bbb0;

int GAM_FtoI(float f);                              // 0x10023d80

class c_GAM_font {
public:
    int CalcRect(unsigned short *s, RECT *r, int f); // 0x10007680
    void Release();                                 // 0x100054f0
};
class c_GAM_style {
public:
    int GetMetric(int id, void *out);               // 0x10003320
};
class c_GAM_bmp {
public:
    void GetRange(int *a, int *b);                  // 0x10006500
};
struct s_GAM_rc { int x, y, w, h; };

class c_GAM_w871c {
public:
    int Layout();                                   // 0x100df2f0
    int _00[3];
    RECT m_c;
    int _1c;
    c_GAM_style *m_20;
    int _24[51];
    s_GAM_rc m_f0;
    s_GAM_rc m_100;
    s_GAM_rc m_110;
    s_GAM_rc m_120;
    s_GAM_rc m_130;
    s_GAM_rc m_140;
    s_GAM_rc m_150;
    s_GAM_rc m_160;
    s_GAM_rc m_170;
    s_GAM_rc m_180;
};

// STUB: GAME 0x100df2f0 store order
int c_GAM_w871c::Layout()
{
    RECT rc = m_c;
    int fh;
    m_20->GetMetric(0x16, &fh);
    int k = g_1071bac0 + g_1071bb50 * 2 + 1;
    int x = rc.right - k - 1;
    c_GAM_font *font;
    if (m_20->GetMetric(0x11, &font))
        return -1;
    rc.left = 0;
    rc.top = 0;
    font->CalcRect(WTXT_Get(0x20d3), &rc, 0);
    m_f0.x = 0;
    m_f0.y = 0;
    m_f0.w = m_c.right * 3 / 8;
    m_f0.h = m_c.bottom - fh * 4 + 4;
    m_150.x = 0;
    m_150.y = m_f0.h - 1;
    m_150.w = m_f0.w;
    m_150.h = fh;
    m_160.x = 0;
    m_160.y = m_150.y + fh - 1;
    m_160.w = m_f0.w;
    m_160.h = fh;
    m_170.x = 0;
    m_170.y = m_160.y + fh - 1;
    m_170.w = m_f0.w;
    m_170.h = fh;
    m_180.x = 0;
    m_180.y = m_170.y + fh - 1;
    m_180.w = m_f0.w;
    m_180.h = fh;
    m_100.x = m_f0.w + m_f0.x - 1;
    m_100.y = 0;
    m_100.w = m_c.right - m_f0.w - k + 1;
    m_100.h = m_100.w * 186 / 290;
    m_110.x = m_100.x;
    m_110.y = m_100.h - 1;
    m_110.w = m_100.w;
    m_110.h = m_c.bottom - m_110.y;
    m_120.x = x;
    m_120.y = 0;
    m_120.w = k + 1;
    m_120.h = m_c.bottom;
    m_130.y = g_1071bb50 + 1;
    m_130.x = g_1071bb50 + x + 1;
    m_130.w = g_1071bac0;
    m_130.h = fh * 5 - 4;
    m_140.y = m_c.bottom - g_1071bafc - g_1071bb50 - 1;
    m_140.x = g_1071bb50 + x + 1;
    m_140.w = g_1071bac0;
    m_140.h = g_1071bafc;
    font->Release();
    return 0;
}

struct s_GAM_w1e0 { int _00[13]; int m_34; };
class c_GAM_w8774 {
public:
    void Layout();                                  // 0x100e20b0
    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    c_GAM_style *m_20;
    int _24[62];
    s_GAM_rc m_11c;
    s_GAM_rc m_12c;
    s_GAM_rc m_13c;
    s_GAM_rc m_14c;
    s_GAM_rc m_15c;
    s_GAM_rc m_16c;
    s_GAM_rc m_17c;
    s_GAM_rc m_18c;
    s_GAM_rc m_19c;
    s_GAM_rc m_1ac;
    s_GAM_rc m_1bc;
    int m_1cc, m_1d0, m_1d4, m_1d8, m_1dc;
    s_GAM_w1e0 *m_1e0;
    int _1e4[14];
    c_GAM_bmp *m_21c;
    c_GAM_bmp *m_220;
};

// STUB: GAME 0x100e20b0 register allocation and store order
void c_GAM_w8774::Layout()
{
    int fh;
    m_20->GetMetric(0x16, &fh);
    m_17c.w = g_1071bac0 + g_1071bb50 * 2 + 2;
    m_17c.x = m_14 - m_17c.w;
    m_17c.y = 0;
    m_17c.h = m_18;
    m_11c.x = 0;
    m_11c.y = 0;
    m_11c.w = m_17c.x + 1;
    m_11c.h = fh;
    int hh = m_18 - fh * 9 + 9;
    int a, b;
    m_220->GetRange(&a, &b);
    int split = m_17c.x - GAM_FtoI((float)hh / b * a * g_1071bbb0);
    int half = split / 2;
    m_12c.x = 0;
    m_12c.y = fh + m_11c.y - 1;
    m_12c.w = split + 1;
    m_12c.h = m_18 - fh * 12 + 12;
    m_13c.x = 0;
    m_13c.y = m_12c.h + m_12c.y - 1;
    m_13c.w = half + 1;
    m_13c.h = fh;
    m_14c = m_13c;
    m_14c.x = half;
    m_14c.w = split - half + 1;
    if (!m_1e0->m_34)
        m_14c.h = 1;
    m_16c.x = split;
    m_16c.y = m_11c.h + m_11c.y - 1;
    m_16c.w = m_17c.x - split + 1;
    m_16c.h = hh;
    m_15c.x = split;
    m_15c.y = m_16c.y + hh - 1;
    m_15c.w = m_17c.x - split + 1;
    m_15c.h = fh;
    m_19c.x = g_1071bb50 + 1;
    m_19c.y = m_17c.h - g_1071bafc - g_1071bb50 - 1;
    m_19c.w = g_1071bac0;
    m_19c.h = g_1071bafc;
    m_18c = m_19c;
    m_18c.y += -1 - g_1071bafc - g_1071bb50;
    m_1ac = m_19c;
    m_1ac.y = g_1071bb50 + 1;
    int c, d;
    m_21c->GetRange(&c, &d);
    m_1bc = m_1ac;
    m_1bc.y = m_1bc.y + m_1bc.h - 1;
    m_1bc.h = (m_1bc.w - 2) * d / c;
    m_1bc.h = GAM_FtoI((float)m_1bc.h * g_1071bbb0) + 2;
    m_1cc = half * 35 / 100;
    m_1d0 = half / 4;
    m_1d4 = half * 48 / 100;
    m_1d8 = (split - half) / 5;
    m_1dc = (m_17c.x - split) * 48 / 100;
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_GetToken(char *dst, char *src, char open, char close, char *skip); // 0x100ea2a0
int GAM_StrToInt(char *s);                          // 0x100eaa50
class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};
extern c_GAM_ref8 *g_1071bac8, *g_1071bb5c;

struct s_GAM_conRec {
    int m_0, m_4, m_8, m_c, m_10;
    char _14[3];
    char m_17, m_18, m_19, m_1a, m_1b;
    char m_1c[32];
};
class c_GAM_console {
public:
    int Func_100e9630(int kind, char *s);           // 0x100e9630
    int _00[4];
    c_GAM_ref8 *m_10;
    c_GAM_ref8 *m_14;
    int _18[8];
    int m_38;
    int _3c;
    int m_40, m_44, m_48, m_4c;
};

// FUNCTION: GAME 0x100e9630
int c_GAM_console::Func_100e9630(int kind, char *s)
{
    char skip[4];
    s_GAM_conRec r;
    char tok[260];
    skip[0] = ' ';
    skip[1] = '\t';
    skip[2] = 0;
    GAM_ZeroMem(&r, sizeof(r));
    r.m_19 = 2;
    r.m_1a = 2;
    r.m_17 = 1;
    r.m_18 = 3;
    r.m_1b = 0x22;
    int pos;
    switch (kind) {
    case 1:
        pos = GAM_GetToken(tok, s, '"', '"', skip) - 1;
        GAM_StrCpy(r.m_1c, tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        m_40 = GAM_StrToInt(tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        m_44 = GAM_StrToInt(tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        m_48 = GAM_StrToInt(tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        m_4c = GAM_StrToInt(tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        r.m_0 = -GAM_StrToInt(tok);
        GAM_GetToken(tok, s + pos, ',', ')', skip);
        r.m_10 = GAM_StrToInt(tok);
        if (m_10)
            m_10->Release();
        m_10 = g_1071bac8;
        m_10->Acquire();
        break;
    case 2:
        pos = GAM_GetToken(tok, s, '"', '"', skip) - 1;
        GAM_StrCpy(r.m_1c, tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        m_38 = GAM_StrToInt(tok);
        pos += GAM_GetToken(tok, s + pos, ',', ',', skip) - 1;
        r.m_0 = -GAM_StrToInt(tok);
        GAM_GetToken(tok, s + pos, ',', ')', skip);
        r.m_10 = GAM_StrToInt(tok);
        if (m_14)
            m_14->Release();
        m_14 = g_1071bb5c;
        m_14->Acquire();
        break;
    }
    return 1;
}
