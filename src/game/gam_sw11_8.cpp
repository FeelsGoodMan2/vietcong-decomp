#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class c_Vector3 {
public:
    float x, y, z;
};
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

struct s_INP_UniControl;
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *t, unsigned long f);
__declspec(dllimport) int INP_UC_GetNameW(s_INP_UniControl *c, unsigned long i, unsigned short *out, unsigned long n);

struct s_GAM_musCmd { int m_0, m_4; float m_8, m_c, m_10; int m_14, m_18, m_1c; };
class c_GAM_LevelScript {
public:
    int GetMusic(int id, s_GAM_musCmd *out);        // 0x100c53f0
};
extern c_GAM_LevelScript g_106ad4b8;
extern int g_102039a4, g_106c2c00, g_106ae1e8;
extern float g_106c2bfc, g_106b4500;
void SC_FadeSoundPlayer(unsigned long a, float b, float c); // 0x101b9c20
void SC_SND_MusicPlay(unsigned long a, unsigned long b); // 0x101bd7e0
void SC_SND_MusicStopFade(unsigned long a, unsigned long b); // 0x101bd810
int SC_SND_MusicFadeVolume(unsigned long a, unsigned long b, unsigned long c); // 0x101bd830
#define MUS_NONE ((int)0xaaaaaaaa)

// Level music sequencer: fades the running track out and starts the queued one.
// FUNCTION: GAME 0x100d1fb0
int GAM_MusicTick(float dt)
{
    s_GAM_musCmd c;
    s_GAM_musCmd n;
    if (g_102039a4 != MUS_NONE) {
        g_106ad4b8.GetMusic(g_102039a4, &c);
        g_106c2bfc -= dt;
        if (g_106c2bfc <= 0.0f && !g_106c2c00) {
            SC_SND_MusicStopFade(c.m_0, (int)(c.m_10 * 1000.0f));
            SC_FadeSoundPlayer(2, 1.0f, c.m_10);
            SC_FadeSoundPlayer(0, 1.0f, c.m_10);
            SC_FadeSoundPlayer(5, 1.0f, c.m_10);
            g_106b4500 = c.m_10;
            g_106c2c00 = 1;
        }
        if (g_106c2c00) {
            g_106b4500 -= dt;
            if (g_106b4500 <= 0.0f) {
                g_106c2c00 = 0;
                g_102039a4 = MUS_NONE;
            }
        }
    }
    int id = g_106ae1e8;
    if (id != MUS_NONE) {
        if (!g_106ad4b8.GetMusic(id, &n)) {
            OSI_Set("AdjustGameSound(): wrong param! (SGI_AGS_COMMAND = %d)", id);
            LG(1, "AdjustGameSound(): wrong param! (SGI_AGS_COMMAND = %d)", id);
            g_106ae1e8 = MUS_NONE;
            return 0;
        }
        if (n.m_0 != -1) {
            if (n.m_0) {
                g_102039a4 = id;
                g_106c2c00 = 0;
                g_106c2bfc = n.m_8 + n.m_c;
                SC_SND_MusicPlay(n.m_0, 0);
                SC_SND_MusicFadeVolume(n.m_0, n.m_4, (int)(n.m_8 * 1000.0f));
                if (n.m_14 >= 0)
                    SC_FadeSoundPlayer(2, n.m_14 * 0.01f, n.m_8);
                if (n.m_18 >= 0)
                    SC_FadeSoundPlayer(0, n.m_18 * 0.01f, n.m_8);
                if (n.m_1c >= 0)
                    SC_FadeSoundPlayer(5, n.m_1c * 0.01f, n.m_8);
            } else {
                if (g_102039a4 == MUS_NONE) {
                    OSI_Set("AdjustGameSound(): trying to adjust music but no music is playing!", id);
                    LG(1, "AdjustGameSound(): trying to adjust music but no music is playing!", id);
                    g_106ae1e8 = MUS_NONE;
                    return 0;
                }
                g_106c2c00 = 0;
                if (n.m_4 >= 0)
                    SC_SND_MusicFadeVolume(c.m_0, n.m_4, (int)(n.m_8 * 1000.0f));
                if (n.m_14 >= 0)
                    SC_FadeSoundPlayer(2, n.m_14 * 0.01f, n.m_8);
                if (n.m_18 >= 0)
                    SC_FadeSoundPlayer(0, n.m_18 * 0.01f, n.m_8);
                if (n.m_1c >= 0)
                    SC_FadeSoundPlayer(5, n.m_1c * 0.01f, n.m_8);
            }
        } else {
            if (n.m_14 >= 0)
                SC_FadeSoundPlayer(2, n.m_14 * 0.01f, n.m_10);
            if (n.m_18 >= 0)
                SC_FadeSoundPlayer(0, n.m_18 * 0.01f, n.m_10);
            if (n.m_1c >= 0)
                SC_FadeSoundPlayer(5, n.m_1c * 0.01f, n.m_10);
        }
        g_106ae1e8 = MUS_NONE;
        return 1;
    }
    return 0;
}

class c_GAM_drv16 {
public:
    V4(A) V4(B) V4(C) virtual void Z12(); virtual void Z13(); virtual void Z14();
    virtual unsigned int Width();                   // 0x3c
    V16(D) V16(E) V16(F)
    virtual float TextW(int font, float size, unsigned short *t); // 0x100
    virtual void Z65();
    virtual void TextOut(float x, float y, int font, float size, float sy, int col, unsigned short *t); // 0x108
};
extern c_GAM_drv16 *g_1077748c;
extern unsigned int g_10777d30, g_10777d2c;
extern int g_10778008;
extern float g_10777d38, g_10778004, g_10777484;
extern s_INP_UniControl g_10777bd8[];
void GAM_WcsCpy(unsigned short *d, const unsigned short *s); // 0x101d75d8


// Centre message about the round state and, for spectators, the key help.
// FUNCTION: GAME 0x10115aa0
void GAM_HudState()
{
    unsigned int id;
    float y;
    if (!g_10777d30)
        return;
    float a = g_10777d38;
    if (a > 1.0f)
        a = 1.0f;
    a *= 0.8f;
    if (g_10777d2c == 2) {
        switch (g_10777d30) {
        case 2:
        case 3:
        case 4:
            id = 0x1b72;
            break;
        case 1:
            id = 0x7e9;
            break;
        default:
            return;
        }
        y = g_10777484 * 0.7f;
    } else {
        switch (g_10777d30) {
        case 4:
            id = 0x78d;
            y = g_10777484 * 0.6f;
            break;
        case 2:
            id = 0x7ea;
            y = g_10777484 * 0.7f;
            break;
        case 1:
            id = 0x7e9;
            y = g_10777484 * 0.7f;
            break;
        default:
            return;
        }
    }
    int col = 0xbda86e - ((int)(a * -255.0f) << 24);
    g_1077748c->TextOut((g_1077748c->Width() - g_1077748c->TextW(3, 1.0f, WTXT_Get(id))) * 0.5f, y, 3, 1.0f, 1.0f, col, WTXT_Get(id));
    if (g_10777d30 == 1 && g_10778004 > 0.0f) {
        a = g_10778004;
        if (a > 1.0f)
            a = 1.0f;
        a *= 0.8f;
        col = 0xbda86e - ((int)(a * -255.0f) << 24);
        if (g_10777d2c != 7 && g_10778008) {
            unsigned short k[2][64];
            unsigned short t[128];
            INP_UC_GetNameW(g_10777bd8, 0, k[0], 63);
            if (!INP_UC_GetNameW(g_10777bd8, 1, k[1], 63))
                k[1][0] = 0;
            if (!k[0][0]) {
                GAM_WcsCpy(k[0], k[1]);
                k[1][0] = 0;
            }
            if (k[1][0])
                swprintf(t, UNI_AnsiToUniBuf("%s %s %s %s %s", 0), WTXT_Get(0x7ec), k[0], WTXT_Get(0x7ed), k[1], WTXT_Get(0x7f8));
            else
                swprintf(t, UNI_AnsiToUniBuf("%s %s %s", 0), WTXT_Get(0x7ec), k[0], WTXT_Get(0x7f8));
            g_1077748c->TextOut((g_1077748c->Width() - g_1077748c->TextW(0, 1.0f, t)) * 0.5f, g_10777484 - 70.0f, 0, 1.0f, 1.0f, col, t);
        }
        g_1077748c->TextOut((g_1077748c->Width() - g_1077748c->TextW(0, 1.0f, WTXT_Get(0x7eb))) * 0.5f, g_10777484 - 50.0f, 0, 1.0f, 1.0f,
                            col, WTXT_Get(0x7eb));
        g_1077748c->TextOut((g_1077748c->Width() - g_1077748c->TextW(0, 1.0f, WTXT_Get(0x814))) * 0.5f, g_10777484 - 30.0f, 0, 1.0f, 1.0f,
                            col, WTXT_Get(0x814));
    }
}
