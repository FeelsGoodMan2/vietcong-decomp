// Score table: draws the row of one player (name, class, kills, deaths, ...).
#include <stdio.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long i);

struct s_GAM_vtx14 { float x, y, z, rhw; unsigned long col; };
struct s_GAM_txt14 { unsigned short *m_0; int m_font; unsigned long m_col; float x, y; };
struct s_GAM_txtBuf14 { unsigned short m_0[100]; };

#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
class c_GAM_ren14 {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4)
    virtual void v500(); virtual void v501(); virtual void v502(); virtual void v503(); virtual void v504();
    virtual void v505(); virtual void v506(); virtual void v507(); virtual void v508();
    virtual unsigned int TextH(int font);                                    // +0xec
    virtual float TextWA(int font, float size, char *s);                     // +0xf0
    virtual void v601(); virtual void v602(); virtual void v603();
    virtual float TextW(int font, float size, unsigned short *s);            // +0x100
};

struct s_GAM_statPlr {
    char *m_0;                      // name
    unsigned long m_4;              // text id
    int _08;
    int m_c, m_10, m_14, m_18, m_1c;
    unsigned long m_20;             // text color
    unsigned long m_24;             // background color
    int _28;
    int m_2c;
};
struct s_GAM_statGrp { unsigned long m_0; int m_4, m_8; unsigned long m_c; int m_10; };
struct s_GAM_stats {
    int _00[3];
    unsigned int m_numPlr;
    s_GAM_statPlr *m_plr;           // +0x10
    unsigned int m_numGrp;
    s_GAM_statGrp *m_grp;           // +0x18
    unsigned int m_cols;            // +0x1c
    int m_mode;                     // +0x20
    int _24[5];
    unsigned long m_38;             // +0x38
};

extern c_GAM_ren14 *g_1077748c;
extern s_GAM_stats *g_107632d4;
extern s_GAM_vtx14 g_10770ee0[];
extern unsigned int g_10777458;
extern s_GAM_txt14 g_10768e90[];
extern unsigned int g_10777460;
extern s_GAM_txtBuf14 g_10728248[];
extern int g_102096dc;
extern int g_102096d0;
extern int g_10777454;
extern float g_10768218, g_1076821c, g_10770d28, g_102096c4, g_102096cc, g_102096d8, g_107633f0;
extern float g_10770ec4, g_10209690, g_10209694, g_10209698, g_1020969c, g_102096a0, g_102096a4, g_102096a8;

int GAM_HudRect2(float x0, float y0, float x1, float y1, unsigned long col); // 0x10120530
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8

#define SCORE_FONT (g_107633f0 < g_102096d8 ? g_102096d0 : g_10777454)

__forceinline void GAM_TextPtr(int font, float x, float y, unsigned short *s, unsigned long col)
{
    g_10768e90[g_10777460].m_0 = s;
    if (s) {
        g_10768e90[g_10777460].m_font = font;
        g_10768e90[g_10777460].x = x;
        g_10768e90[g_10777460].y = y;
        g_10768e90[g_10777460].m_col = col;
        g_10777460++;
    }
}
__forceinline void GAM_TextA14(int font, float x, float y, char *s, unsigned long col)
{
    if (s) {
        g_102096dc++;
        GAM_101d75d8(g_10728248[g_102096dc].m_0, UNI_AnsiToUniBuf(s, 0));
        g_10768e90[g_10777460].m_0 = g_10728248[g_102096dc].m_0;
        g_10768e90[g_10777460].m_font = font;
        g_10768e90[g_10777460].x = x;
        g_10768e90[g_10777460].y = y;
        g_10768e90[g_10777460].m_col = col;
        g_10777460++;
    }
}
inline float GAM_TextWidth(int font, unsigned short *s)
{
    return s ? g_1077748c->TextW(font, 1.0f, s) : 0.0f;
}
inline float GAM_TextWidthA(int font, char *s)
{
    return s ? g_1077748c->TextWA(font, 1.0f, s) : 0.0f;
}
inline float GAM_Center(float w, float tw)
{
    if (tw < w)
        return (w - tw) * 0.5f + g_10768218;
    return g_10768218;
}

#define SCORE_NUM(v, w)                                                         \
    {                                                                           \
        sprintf(num, "%d", v);                                                  \
        float cx = GAM_Center(w, GAM_TextWidthA(g_10777454, num));              \
        int font = SCORE_FONT;                                                  \
        unsigned long c = g_107632d4->m_plr[i].m_20;                            \
        float cy = (g_102096c4 - (float)g_1077748c->TextH(SCORE_FONT)) * 0.5f + g_1076821c; \
        GAM_TextA14(font, cx, cy, num, c);                                      \
    }

// STUB: GAME 0x10120a60 complete, registers and stack slots differ
int GAM_StatRow(int i)
{
    if (g_107632d4->m_plr[i].m_24)
        GAM_HudRect2(g_10768218 + 1.0f, g_1076821c - 1.0f, g_10770d28 + g_10768218 - 1.0f,
                     g_102096c4 + g_1076821c - 1.0f, g_107632d4->m_plr[i].m_24);
    {
        int font = SCORE_FONT;
        unsigned long c = g_107632d4->m_plr[i].m_20;
        char *name = g_107632d4->m_plr[i].m_0;
        float ty = (g_102096c4 - (float)g_1077748c->TextH(SCORE_FONT)) * 0.5f + g_1076821c;
        float tx = g_102096cc + g_10768218;
        GAM_TextA14(font, tx, ty, name, c);
    }
    g_10768218 = g_10770ec4 + g_10209690 + g_10768218;
    char num[100];

    for (int col = 0; col < 6; col++) {
        if (g_107632d4->m_cols & (1 << col)) {
            switch (1 << col) {
            case 1:
                if (g_107632d4->m_plr[i].m_4) {
                    float cx = GAM_Center(g_10209694,
                                          GAM_TextWidth(g_10777454, WTXT_Get(g_107632d4->m_plr[i].m_4)));
                    int font = SCORE_FONT;
                    unsigned long c = g_107632d4->m_plr[i].m_20;
                    unsigned long id = g_107632d4->m_plr[i].m_4;
                    float cy = (g_102096c4 - (float)g_1077748c->TextH(SCORE_FONT)) * 0.5f + g_1076821c;
                    GAM_TextPtr(font, cx, cy, WTXT_Get(id), c);
                }
                g_10768218 += g_10209694;
                break;
            case 2:
                if (g_107632d4->m_plr[i].m_c > -10000)
                    SCORE_NUM(g_107632d4->m_plr[i].m_c, g_10209698)
                g_10768218 += g_10209698;
                break;
            case 4:
                if (g_107632d4->m_plr[i].m_10 > -10000)
                    SCORE_NUM(g_107632d4->m_plr[i].m_10, g_1020969c)
                g_10768218 += g_1020969c;
                break;
            case 8:
                if (g_107632d4->m_plr[i].m_14 > -10000)
                    SCORE_NUM(g_107632d4->m_plr[i].m_14, g_102096a0)
                g_10768218 += g_102096a0;
                break;
            case 16:
                if (g_107632d4->m_plr[i].m_18 > -10000)
                    SCORE_NUM(g_107632d4->m_plr[i].m_18, g_102096a4)
                g_10768218 += g_102096a4;
                break;
            case 32:
                SCORE_NUM(g_107632d4->m_plr[i].m_1c, g_102096a8)
                g_10768218 += g_102096a8;
                break;
            }
        }
    }
    g_1076821c = g_102096c4 + g_1076821c;
    return 0;
}
