// Swarm 60, part 8: drawing of the score table.
#include <windows.h>

struct s_GAM_teamRow { int _00[4]; int m_10; };
struct s_GAM_scoreRow { unsigned short *m_name; int m_class; unsigned int m_team; int _0c[6]; unsigned int m_color; int m_28; int m_2c; };
struct s_GAM_scoreTab {
    int _00[3];
    unsigned int m_num;             // +0x0c
    s_GAM_scoreRow *m_rows;         // +0x10
    unsigned int m_numTeams;        // +0x14
    s_GAM_teamRow *m_teams;         // +0x18
    int _1c[8];
    unsigned int m_3c;              // +0x3c
};
extern s_GAM_scoreTab *g_107632d4;
extern float g_10723310, g_107632dc, g_107414c0, g_1071d068;
extern unsigned int g_10777458, g_1077745c, g_10777460;
extern int g_102096dc;
extern float g_10768218, g_1076821c, g_10770d28, g_102096c8, g_1076884c, g_10776510, g_107633f0, g_1077646c, g_102096d8;
struct s_GAM_vtx14 { float x, y, z, rhw; unsigned long col; };
struct s_GAM_txt14 { unsigned short *m_0; int m_font; unsigned long m_col; float x, y; };
extern s_GAM_vtx14 g_10770ee0[], g_1075ce20[];
extern s_GAM_txt14 g_10768e90[];

#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
class c_GAM_drv608 {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4)
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual unsigned int TextH(int font);           // +0xec
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, unsigned short *s); // +0x108
    virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75();
    virtual void SetState(int v);                   // +0x130
};
extern c_GAM_drv608 *g_1077748c;

int GAM_CalcHintW();                                // 0x101202a0
int GAM_StatLayout();                               // 0x10120460
int GAM_ScoreHeader();                              // 0x10120660
void GAM_101219a0(unsigned int team);               // 0x101219a0
int GAM_StatRest();                                 // 0x10122480
int GAM_HudRect2(float x0, float y0, float x1, float y1, unsigned long col); // 0x10120530

// STUB: GAME 0x10122590 two instructions swapped in the scaled text loop
void GAM_DrawScore(s_GAM_scoreTab *t)
{
    if (!t)
        return;
    g_107632d4 = t;
    if (t->m_numTeams < 1)
        return;
    unsigned int i;
    for (i = 0; i < g_107632d4->m_numTeams; i++)
        g_107632d4->m_teams[i].m_10 = 0;
    for (i = 0; i < g_107632d4->m_num; i++)
        g_107632d4->m_rows[i].m_2c = 0;
    for (i = 0; i < g_107632d4->m_num; i++)
        if (g_107632d4->m_rows[i].m_team < g_107632d4->m_numTeams)
            g_107632d4->m_teams[g_107632d4->m_rows[i].m_team].m_10++;
    for (i = 0; i < g_107632d4->m_num; i++)
        if (!g_107632d4->m_rows[i].m_color)
            g_107632d4->m_rows[i].m_color = g_107632d4->m_3c;
    g_107632dc = g_10723310;
    g_1071d068 = g_107414c0;
    GAM_CalcHintW();
    GAM_StatLayout();
    g_10777458 = 0;
    g_1077745c = 0;
    g_10777460 = 0;
    g_102096dc = -1;
    g_10768218 = 0;
    g_1076821c = 0;
    GAM_ScoreHeader();
    for (i = 0; i < g_107632d4->m_numTeams; i++)
        if (g_107632d4->m_teams[i].m_10 > 0)
            GAM_101219a0(i);
    GAM_StatRest();
    GAM_HudRect2(g_10768218 + 1.0f, g_1076821c - 1.0f, g_10770d28 + g_10768218 - 1.0f,
                 g_102096c8 + g_1076821c - 2.0f, g_107632d4->m_3c);
    g_1077748c->SetState(0);
    if ((int)g_10777458 > 1) {
        for (int k = 0; k < (int)g_10777458; k++) {
            g_10770ee0[k].x = g_10770ee0[k].x * g_1076884c + g_10776510;
            g_10770ee0[k].y = g_10770ee0[k].y * g_107633f0 + g_1077646c;
        }
        g_1077748c->Draw(g_10770ee0, (int)g_10777458 / 2, 0x44, 2, 0, 3, 0, 1);
    }
    if ((int)g_1077745c > 2) {
        for (int k = 0; k < (int)g_1077745c; k++) {
            g_1075ce20[k].x = g_1075ce20[k].x * g_1076884c + g_10776510;
            g_1075ce20[k].y = g_1075ce20[k].y * g_107633f0 + g_1077646c;
        }
        g_1077748c->Draw(g_1075ce20, (int)g_1077745c / 3, 0x44, 4, 0, 3, 0, 1);
    }
    if (g_107633f0 < g_102096d8) {
        while ((int)--g_10777460 >= 0) {
            float sy = 1.0f - (g_102096d8 - g_107633f0);
            float h1 = g_1077748c->TextH(g_10768e90[g_10777460].m_font) * g_107633f0;
            float d = (h1 - g_1077748c->TextH(g_10768e90[g_10777460].m_font) * sy) * 0.5f;
            g_1077748c->Print(g_1076884c * g_10768e90[g_10777460].x + g_10776510,
                              g_107633f0 * g_10768e90[g_10777460].y + g_1077646c + d,
                              g_10768e90[g_10777460].m_font, g_1076884c, sy, g_10768e90[g_10777460].m_col,
                              g_10768e90[g_10777460].m_0);
        }
    } else {
        while ((int)--g_10777460 >= 0) {
            g_1077748c->Print(g_1076884c * g_10768e90[g_10777460].x + g_10776510,
                              g_107633f0 * g_10768e90[g_10777460].y + g_1077646c,
                              g_10768e90[g_10777460].m_font, g_1076884c, g_107633f0, g_10768e90[g_10777460].m_col,
                              g_10768e90[g_10777460].m_0);
        }
    }
}
