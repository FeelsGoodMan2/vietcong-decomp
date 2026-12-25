// Score table: draws the header of one team (name, column titles) and then the rows of its players.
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
    virtual void v600(); virtual void v601(); virtual void v602(); virtual void v603();
    virtual float TextW(int font, float size, unsigned short *s);            // +0x100
};

struct s_GAM_statPlr { int _00[11]; int m_2c; };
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
extern int g_102096c0;
extern int g_10777450;
extern float g_10768218, g_1076821c, g_10770d28, g_102096b8, g_102096bc, g_102096d8, g_107633f0;
extern float g_10770ec4, g_10209690, g_10209694, g_10209698, g_1020969c, g_102096a0, g_102096a4, g_102096a8;

int GAM_HudRect2(float x0, float y0, float x1, float y1, unsigned long col); // 0x10120530
void GAM_StatRow(int i);                            // 0x10120a60
int GAM_StatNext(unsigned int g);                   // 0x10121600
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8

#define SCORE_FONT (g_107633f0 < g_102096d8 ? g_102096c0 : g_10777450)

__forceinline void GAM_LineV(float x, float y, unsigned long col)
{
    g_10770ee0[g_10777458].x = x;
    g_10770ee0[g_10777458].y = y;
    g_10770ee0[g_10777458].z = 0.0f;
    g_10770ee0[g_10777458].rhw = 1.0f;
    g_10770ee0[g_10777458].col = col;
    g_10777458++;
}
inline void GAM_TextPtr(int font, float x, float y, unsigned short *s, unsigned long col)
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
inline void GAM_TextW14(int font, float x, float y, unsigned short *s, unsigned long col)
{
    if (s) {
        g_102096dc++;
        GAM_101d75d8(g_10728248[g_102096dc].m_0, s);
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

#define SCORE_COL(id, w)                                                        \
    {                                                                           \
        float cw = GAM_TextWidth(g_10777450, WTXT_Get(id));                     \
        float cx;                                                               \
        if (cw < w)                                                             \
            cx = (w - cw) * 0.5f + g_10768218;                                  \
        else                                                                    \
            cx = g_10768218;                                                    \
        int font = SCORE_FONT;                                                  \
        float cy = (g_102096b8 - (float)g_1077748c->TextH(SCORE_FONT)) * 0.5f + y0; \
        GAM_TextPtr(font, cx, cy, WTXT_Get(id), col);                           \
        g_10768218 += w;                                                        \
    }

// STUB: GAME 0x101219a0 complete, frame 20 B larger and registers differ
int GAM_101219a0(unsigned int team)
{
    float x0 = g_10768218;
    float y0 = g_1076821c;
    float right = g_10770d28 + g_10768218 - 1.0f;
    float bottom = g_102096b8 + g_1076821c - 1.0f;
    unsigned long col = g_107632d4->m_38;
    GAM_LineV(g_10768218, g_1076821c, col);
    GAM_LineV(right, g_1076821c, col);
    GAM_LineV(g_10768218, bottom, col);
    GAM_LineV(right, bottom, col);
    GAM_HudRect2(g_10768218 + 1.0f, g_1076821c, right, bottom, g_107632d4->m_grp[team].m_c);

    unsigned short buf[100];
    if (g_107632d4->m_mode == 1)
        swprintf(buf, UNI_AnsiToUniBuf("%s(%d)", 0), WTXT_Get(g_107632d4->m_grp[team].m_0),
                 g_107632d4->m_grp[team].m_4);
    else if (g_107632d4->m_mode == 2)
        swprintf(buf, UNI_AnsiToUniBuf("%s(%d)", 0), WTXT_Get(g_107632d4->m_grp[team].m_0),
                 g_107632d4->m_grp[team].m_8);
    else {
        unsigned long id = g_107632d4->m_grp[team].m_0;
        if (id)
            swprintf(buf, UNI_AnsiToUniBuf("%s", 0), WTXT_Get(id));
        else
            buf[0] = 0;
    }
    if (buf[0]) {
        int font = SCORE_FONT;
        float ty = (g_102096b8 - (float)g_1077748c->TextH(SCORE_FONT)) * 0.5f + y0;
        float tx = g_102096bc + x0;
        GAM_TextW14(font, tx, ty, buf, col);
    }
    g_10768218 = g_10770ec4 + g_10209690 + g_10768218;

    for (int i = 0; i < 6; i++) {
        if (g_107632d4->m_cols & (1 << i)) {
            switch (1 << i) {
            case 1:
                SCORE_COL(0x45a, g_10209694)
                break;
            case 2:
                SCORE_COL(0x45b, g_10209698)
                break;
            case 4:
                SCORE_COL(0x45c, g_1020969c)
                break;
            case 8:
                SCORE_COL(0x45d, g_102096a0)
                break;
            case 16:
                SCORE_COL(0x45e, g_102096a4)
                break;
            case 32:
                SCORE_COL(0x45f, g_102096a8)
                break;
            }
        }
    }
    g_1076821c = g_102096b8 + g_1076821c;

    int p;
    while ((p = GAM_StatNext(team)) >= 0) {
        g_10768218 = x0;
        GAM_StatRow(p);
        g_107632d4->m_plr[p].m_2c = 1;
    }
    g_10768218 = x0;
    return 0;
}
