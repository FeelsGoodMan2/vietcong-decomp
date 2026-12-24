// Scoreboard: column heads, grid and player names of all teams.
#include <windows.h>
#include <string.h>

__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8
int GAM_HudRect3(float x0, float y0, float x1, float y1, unsigned long col); // 0x10122a60

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
class c_GAM_drv14 {
public:
    V16(A) V16(B) V16(C) V4(D) V4(E) virtual void E8(); virtual void E9(); virtual void Ea();
    virtual unsigned int FontH(int font);           // +0xec
    virtual float TextW(int font, float k, char *s); // +0xf0
    virtual int TextFit(int font, float k, float w, char *s); // +0xf4
};
struct s_GAM_vtx20 { float x, y, z, rhw; int col; };
struct s_GAM_sbGrp {
    int m_0;                        // has a head
    int _04[2];
    unsigned long m_c;              // color of the head
    int m_10;                       // players
};
struct s_GAM_sbRow {
    char *m_name;
    int _04;
    unsigned int m_grp;             // +0x8
    int _0c[5];
    int m_20;                       // color of the text
    unsigned long m_24;             // color of the row
    int _28[2];
};
struct s_GAM_sb {
    unsigned long m_0;
    int m_4;
    unsigned int m_8;
    s_GAM_sbRow *m_c;
    unsigned int m_10;
    s_GAM_sbGrp *m_14;
    int _18[7];
    int m_34;
};
struct s_GAM_msgLine {
    unsigned short m_txt[102];
    int m_cc;
    int m_d0;
    float m_d4;
    float m_d8;
};
extern c_GAM_drv14 *g_1077748c;
extern s_GAM_sb *g_10770d24;
extern s_GAM_vtx20 g_10723428[];
extern s_GAM_msgLine g_107414c8[];
extern unsigned int g_10777468;
extern unsigned int g_10777474;
extern float g_102096f4;            // width
extern float g_10209700;            // top of the heads
extern float g_10209704;            // height of the heads
extern float g_1020970c;            // text offset
extern float g_10209710;            // height of a row
extern int g_10209728;              // rows shown
extern int g_10209734;              // font

__forceinline int SB_AddLine(float a, float b, float c, float d, int col)
{
    unsigned int n = g_10777468;
    if (n + 2 < 1000) {
        g_10723428[n].x = a;
        g_10723428[n].y = b;
        g_10723428[n].z = 0;
        g_10723428[n].rhw = 1.0f;
        g_10723428[n].col = col;
        n++;
        g_10723428[n].x = c;
        g_10723428[n].y = d;
        g_10723428[n].z = 0;
        g_10723428[n].rhw = 1.0f;
        g_10723428[n].col = col;
        n++;
        g_10777468 = n;
        return 0;
    }
    return -1;
}

__forceinline int SB_AddText(float x, float y, char *str, int font, int col)
{
    if (g_10777474 + 1 < 500) {
        if (str && strlen(str) < 100) {
            GAM_101d75d8(g_107414c8[g_10777474].m_txt, UNI_AnsiToUniBuf(str, 0));
            g_107414c8[g_10777474].m_cc = font;
            g_107414c8[g_10777474].m_d4 = x;
            g_107414c8[g_10777474].m_d8 = y;
            g_107414c8[g_10777474].m_d0 = col;
            g_10777474++;
            return 0;
        }
        return -2;
    }
    return -1;
}

// Puts the dots over the end of a name that is cut after n characters.
__forceinline void SB_Cut(char *buf, char *name, int n)
{
    strcpy(buf, name);
    buf[--n] = '.';
    buf[++n] = '.';
    buf[++n] = '.';
    buf[n + 1] = 0;
}

// STUB: GAME 0x10122e60 registers of the grid and text loops
void GAM_SbHead()
{
    char buf[100];
    unsigned int i, j, k;
    unsigned int row;
    unsigned int num = 0;
    unsigned int cols = 0;
    unsigned int max;
    int head;
    float w;

    for (i = 0; i < g_10770d24->m_8; i++) {
        if (g_10770d24->m_c[i].m_grp >= g_10770d24->m_10) {
            cols = 1;
            num++;
        }
    }
    cols += g_10770d24->m_10;
    if (cols > 1)
        w = (float)(int)(g_102096f4 / cols + 0.5f);
    else
        w = g_102096f4;
    if (cols > 1) {
        head = 1;
    } else {
        for (i = 0; i < g_10770d24->m_10; i++) {
            if (g_10770d24->m_14[i].m_0) {
                head = 1;
                break;
            }
        }
        if (i == g_10770d24->m_10)
            head = 0;
    }
    if (head)
        SB_AddLine(0, g_10209700, g_102096f4, g_10209700, g_10770d24->m_34);
    SB_AddLine(0, g_10209704 + g_10209700, g_102096f4, g_10209704 + g_10209700, g_10770d24->m_34);

    max = num;
    for (i = 0; i < g_10770d24->m_10; i++) {
        if ((unsigned int)g_10770d24->m_14[i].m_10 > max)
            max = g_10770d24->m_14[i].m_10;
    }
    g_10209728 = max;
    if (max >= 16)
        g_10209728 = 16;
    for (i = 1; i <= (unsigned int)g_10209728; i++)
        SB_AddLine(0, i * g_10209710 + g_10209704 + g_10209700, g_102096f4, i * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_34);

    for (i = 0; i < g_10770d24->m_10; i++) {
        if (g_10770d24->m_14[i].m_0)
            GAM_HudRect3(i * w, g_10209700, (i + 1) * w, g_10209704 + g_10209700, g_10770d24->m_14[i].m_c);
        if (i + 1 < cols) {
            SB_AddLine((i + 1) * w, g_10209700, (i + 1) * w, g_10209704 + g_10209700, g_10770d24->m_34);
            for (j = 0; j <= (unsigned int)(g_10209728 - 1); j++)
                SB_AddLine((i + 1) * w, j * g_10209710 + g_10209704 + g_10209700, (i + 1) * w, (j + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_34);
        }
        if (g_10770d24->m_14[i].m_10 > g_10209728) {
            for (j = 0; j <= (unsigned int)(g_10209728 - 1); j++)
                SB_AddLine((i + 1) * w - w * 0.5f, j * g_10209710 + g_10209704 + g_10209700, (i + 1) * w - w * 0.5f, (j + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_34);
        }
        row = 0;
        for (k = 0; k < g_10770d24->m_8; k++) {
            if (g_10770d24->m_c[k].m_grp == i) {
                if (cols == 1 && g_10770d24->m_14[i].m_10 <= g_10209728) {
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    char *s = g_10770d24->m_c[k].m_name;
                    float y = row * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    float x = (w - g_1077748c->TextW(g_10209734, 1.0f, g_10770d24->m_c[k].m_name)) * 0.5f;
                    SB_AddText(x, y, s, font, col);
                } else if (row < (unsigned int)g_10209728) {
                    int n = g_1077748c->TextFit(g_10209734, 1.0f, (unsigned int)g_10770d24->m_14[i].m_10 <= (unsigned int)g_10209728 ? w : w * 0.5f, g_10770d24->m_c[k].m_name);
                    if (g_10770d24->m_c[k].m_name[n]) {
                        buf[0] = '.';
                        buf[1] = '.';
                        buf[2] = '.';
                        buf[3] = 0;
                        n = g_1077748c->TextFit(g_10209734, 1.0f, ((unsigned int)g_10770d24->m_14[i].m_10 <= (unsigned int)g_10209728 ? w : w * 0.5f) - g_1077748c->TextW(g_10209734, 1.0f, buf), g_10770d24->m_c[k].m_name);
                        SB_Cut(buf, g_10770d24->m_c[k].m_name, n);
                    } else {
                        strcpy(buf, g_10770d24->m_c[k].m_name);
                    }
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    float y = row * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    SB_AddText(i * w + g_1020970c, y, buf, font, col);
                } else {
                    float half = w * 0.5f;
                    int n = g_1077748c->TextFit(g_10209734, 1.0f, half, g_10770d24->m_c[k].m_name);
                    if (g_10770d24->m_c[k].m_name[n]) {
                        buf[0] = '.';
                        buf[1] = '.';
                        buf[2] = '.';
                        buf[3] = 0;
                        n = g_1077748c->TextFit(g_10209734, 1.0f, half - g_1077748c->TextW(g_10209734, 1.0f, buf), g_10770d24->m_c[k].m_name);
                        SB_Cut(buf, g_10770d24->m_c[k].m_name, n);
                    } else {
                        strcpy(buf, g_10770d24->m_c[k].m_name);
                    }
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    float y = (row - g_10209728) * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    SB_AddText((i + 0.5f) * w + g_1020970c, y, buf, font, col);
                }
                if (g_10770d24->m_c[k].m_24) {
                    if (g_10770d24->m_14[i].m_10 > g_10209728) {
                        if (row >= (unsigned int)g_10209728)
                            GAM_HudRect3((i + 0.5f) * w, (row - g_10209728) * g_10209710 + g_10209704 + g_10209700,
                                (i + 1) * w, (row - g_10209728 + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                        else
                            GAM_HudRect3(i * w, row * g_10209710 + g_10209704 + g_10209700,
                                (i + 0.5f) * w, (row + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                    } else {
                        GAM_HudRect3(i * w, row * g_10209710 + g_10209704 + g_10209700,
                            (i + 1) * w, (row + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                    }
                }
                row++;
            }
        }
    }

    for (i = g_10770d24->m_10; i < cols; i++) {
        if (i + 1 < cols) {
            SB_AddLine((i + 1) * w, g_10209700, (i + 1) * w, g_10209704 + g_10209700, g_10770d24->m_34);
            for (j = 0; j <= (unsigned int)(g_10209728 - 1); j++)
                SB_AddLine((i + 1) * w, j * g_10209710 + g_10209704 + g_10209700, (i + 1) * w, (j + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_34);
        }
        if (num > (unsigned int)g_10209728) {
            for (j = 0; j <= (unsigned int)(g_10209728 - 1); j++)
                SB_AddLine((i + 1) * w - w * 0.5f, j * g_10209710 + g_10209704 + g_10209700, (i + 1) * w - w * 0.5f, (j + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_34);
        }
        row = 0;
        for (k = 0; k < g_10770d24->m_8; k++) {
            if (g_10770d24->m_c[k].m_grp >= g_10770d24->m_10) {
                if (!head && num <= (unsigned int)g_10209728) {
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    char *s = g_10770d24->m_c[k].m_name;
                    float y = row * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    float x = (w - g_1077748c->TextW(g_10209734, 1.0f, g_10770d24->m_c[k].m_name)) * 0.5f;
                    SB_AddText(x, y, s, font, col);
                } else if (row < (unsigned int)g_10209728) {
                    int n = g_1077748c->TextFit(g_10209734, 1.0f, num <= (unsigned int)g_10209728 ? w : w * 0.5f, g_10770d24->m_c[k].m_name);
                    if (g_10770d24->m_c[k].m_name[n]) {
                        buf[0] = '.';
                        buf[1] = '.';
                        buf[2] = '.';
                        buf[3] = 0;
                        n = g_1077748c->TextFit(g_10209734, 1.0f, (num <= (unsigned int)g_10209728 ? w : w * 0.5f) - g_1077748c->TextW(g_10209734, 1.0f, buf), g_10770d24->m_c[k].m_name);
                        SB_Cut(buf, g_10770d24->m_c[k].m_name, n);
                    } else {
                        strcpy(buf, g_10770d24->m_c[k].m_name);
                    }
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    float y = row * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    SB_AddText(i * w + g_1020970c, y, buf, font, col);
                } else {
                    float half = w * 0.5f;
                    int n = g_1077748c->TextFit(g_10209734, 1.0f, half, g_10770d24->m_c[k].m_name);
                    if (g_10770d24->m_c[k].m_name[n]) {
                        buf[0] = '.';
                        buf[1] = '.';
                        buf[2] = '.';
                        buf[3] = 0;
                        n = g_1077748c->TextFit(g_10209734, 1.0f, half - g_1077748c->TextW(g_10209734, 1.0f, buf), g_10770d24->m_c[k].m_name);
                        SB_Cut(buf, g_10770d24->m_c[k].m_name, n);
                    } else {
                        strcpy(buf, g_10770d24->m_c[k].m_name);
                    }
                    int col = g_10770d24->m_c[k].m_20;
                    int font = g_10209734;
                    float y = (row - g_10209728) * g_10209710 + (g_10209710 - g_1077748c->FontH(font)) * 0.5f + g_10209704 + g_10209700;
                    SB_AddText((i + 0.5f) * w + g_1020970c, y, buf, font, col);
                }
                if (g_10770d24->m_c[k].m_24) {
                    if (num > (unsigned int)g_10209728) {
                        if (row >= (unsigned int)g_10209728)
                            GAM_HudRect3((i + 0.5f) * w, (row - g_10209728) * g_10209710 + g_10209704 + g_10209700,
                                (i + 1) * w, (row - g_10209728 + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                        else
                            GAM_HudRect3(i * w, row * g_10209710 + g_10209704 + g_10209700,
                                (i + 0.5f) * w, (row + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                    } else {
                        GAM_HudRect3(i * w, row * g_10209710 + g_10209704 + g_10209700,
                            (i + 1) * w, (row + 1) * g_10209710 + g_10209704 + g_10209700, g_10770d24->m_c[k].m_24);
                    }
                }
                row++;
            }
        }
    }
}
