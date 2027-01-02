// Worker 71: scoreboard, row heading lines and the column titles.
#include <windows.h>
#include <string.h>

__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8
int GAM_HudRect3(float x0, float y0, float x1, float y1, unsigned long col); // 0x10122a60
int GAM_AddMsgLineA(float x, float y, char *str, int font, int col); // 0x10122c50
float GAM_10122d00(char *s, int font);              // 0x10122d00

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
class c_GAM_drv14 {
public:
    V16(A) V16(B) V16(C) V4(D) V4(E) virtual void E8(); virtual void E9(); virtual void Ea();
    virtual unsigned int FontH(int font);           // +0xec
    virtual float TextW(int font, float k, char *s); // +0xf0
};
struct s_GAM_vtx20 { float x, y, z, rhw; int col; };
struct s_GAM_sb {
    unsigned long m_0;
    int _04[12];
    int m_34;
    int _38;
    unsigned long m_3c;
    unsigned long m_40;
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
extern char *g_102096e0;
extern char *g_102096e4;
extern char *g_102096e8;
extern float g_10209714;            // top
extern float g_10209718;            // width of the name column
extern float g_1020971c;            // height of a row
extern float g_10209720;            // width of the first column
extern float g_10209724;            // margin
extern int g_10209738;              // font
extern int g_1020973c;              // font of the third title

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

static __forceinline int SB_PutLine(float a, float b, float c, float d, int col)
{
    if (g_10777468 + 2 < 1000) {
        g_10723428[g_10777468].x = a;
        g_10723428[g_10777468].y = b;
        g_10723428[g_10777468].z = 0;
        g_10723428[g_10777468].rhw = 1.0f;
        g_10723428[g_10777468].col = col;
        g_10777468++;
        g_10723428[g_10777468].x = c;
        g_10723428[g_10777468].y = d;
        g_10723428[g_10777468].z = 0;
        g_10723428[g_10777468].rhw = 1.0f;
        g_10723428[g_10777468].col = col;
        g_10777468++;
        return 0;
    }
    return -1;
}

// FUNCTION: GAME 0x10124870
void GAM_SbRows()
{
    SB_PutLine(0, g_10209714, g_10209718, g_10209714, g_10770d24->m_34);
    SB_PutLine(0, g_1020971c + g_10209714, g_10209718, g_1020971c + g_10209714, g_10770d24->m_34);
    SB_PutLine(g_10209720, g_10209714, g_10209720, g_1020971c + g_10209714, g_10770d24->m_34);
    SB_PutLine(g_10209720, g_1020971c + g_10209714, g_10209720, g_1020971c * 2.0f + g_10209714, g_10770d24->m_34);
    SB_PutLine(g_10209718, g_10209714, g_10209718, g_1020971c * 2.0f + g_10209714, g_10770d24->m_34);
    float w = g_102096e0 ? (g_1077748c->TextW(g_10209738, 1.0f, g_102096e0)) : 0.0f;
    SB_AddText(g_10209718 - (w + g_10209724), 0.5f * (g_1020971c - g_1077748c->FontH(g_10209738)) + g_10209714, g_102096e0, g_10209738, g_10770d24->m_34);
    GAM_AddMsgLineA(g_10209718 - (GAM_10122d00(g_102096e4, g_10209738) + g_10209724), (g_1020971c - g_1077748c->FontH(g_10209738)) * 0.5f + g_1020971c + g_10209714, g_102096e4, g_10209738, g_10770d24->m_34);
    GAM_AddMsgLineA((g_10209720 - GAM_10122d00(g_102096e8, g_1020973c)) * 0.5f + 1.0f, (g_1020971c - g_1077748c->FontH(g_1020973c)) * 0.5f + g_1020971c + g_10209714, g_102096e8, g_1020973c, g_10770d24->m_34);
    if (g_10770d24->m_3c) {
        GAM_HudRect3(0, g_10209714, g_10209720, g_1020971c + g_10209714, g_10770d24->m_3c);
        GAM_HudRect3(g_10209720, g_10209714, g_10209718, g_1020971c + g_10209714, g_10770d24->m_3c);
    }
    if (g_10770d24->m_40) {
        GAM_HudRect3(0, g_1020971c + g_10209714, g_10209720, g_1020971c * 2.0f + g_10209714, g_10770d24->m_40);
        GAM_HudRect3(g_10209720, g_1020971c + g_10209714, g_10209718, g_1020971c * 2.0f + g_10209714, g_10770d24->m_40);
    }
}
