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

__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *t, unsigned long f);
extern HANDLE g_1077774c;
class c_GAM_drv13 {
public:
    V16(A) V16(B) V16(C) V4(D) V4(E) V4(F) V4(G)
    virtual float TextW(int font, float size, unsigned short *t);              // 0x100
    virtual unsigned int TextFit(int font, float size, float w, unsigned short *t); // 0x104
};
extern c_GAM_drv13 *g_1077748c;

class c_GAM_plx {
public:
    void Inc334();                                  // 0x1016fc00
    int m_0;
    int m_4;
};
struct s_GAM_subt {
    unsigned int m_0;
    unsigned short **m_4;
    int m_8, m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30;
    float m_34, m_38;
    int m_3c, m_40;
    c_GAM_plx *m_44;
    int m_48;
};
extern s_GAM_subt g_10775d00[25];
extern unsigned int g_10770d54;
extern int g_10768778, g_10768770, g_1076877c, g_10768784, g_10777350, g_10777354, g_10777358, g_10777d28;
extern int g_107776d0, g_10779290, g_10779294, g_10777324;
extern float g_10777488;

// Adds a subtitle or radio line and wraps it into at most 20 rows.
// STUB: GAME 0x10118ee0 word-wrap loop registers
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, c_GAM_plx *pl, int a4, int a5, float *time, int a7, int a8, int a9)
{
    unsigned short *lines[20];
    unsigned short buf[256];
    if (g_10770d54 == 25)
        return;
    s_GAM_subt *e = &g_10775d00[g_10770d54++];
    if (g_10768778) {
        if (time && *time < 1.46f)
            *time = 1.46f;
        g_10768778 = 0;
    }
    e->m_2c = 0;
    if (g_10770d54 > 1) {
        
        if ((g_10775d00[g_10770d54 - 2].m_14 == g_10768770 && g_10768770) || (g_10775d00[g_10770d54 - 2].m_18 == g_1076877c && g_1076877c)) {
            if (pl) {
                g_10775d00[g_10770d54 - 1].m_2c |= 4;
                g_10775d00[g_10770d54 - 2].m_2c &= ~4;
            } else if (g_10775d00[g_10770d54 - 2].m_44)
                g_10775d00[g_10770d54 - 2].m_2c |= 4;
            else
                g_10775d00[g_10770d54 - 2].m_2c &= ~4;
        }
    }
    e->m_48 = -1;
    e->m_8 = a4;
    e->m_c = a5;
    if (time)
        e->m_38 = *time;
    else
        e->m_38 = 0;
    e->m_3c = a7;
    e->m_10 = a8;
    e->m_14 = g_10768770;
    e->m_18 = g_1076877c;
    e->m_30 = a9;
    if (g_10777350)
        e->m_2c |= 1;
    if (g_10777354)
        e->m_2c |= 2;
    if (g_10777358)
        e->m_2c |= 0x10;
    if (g_10768784) {
        e->m_20 = 1;
        g_10768784 = 0;
    } else
        e->m_20 = 0;
    e->m_24 = 0;
    e->m_1c = 0;
    if (pl == (c_GAM_plx *)-1) {
        e->m_40 = 1;
        e->m_44 = 0;
    } else {
        e->m_40 = 0;
        if (pl) {
            e->m_44 = pl;
            pl->Inc334();
            if (pl->m_4 == 1)
                name = NULL;
        } else
            e->m_44 = 0;
    }
    if (text && *text) {
        unsigned short *s;
        if (g_10777d28 == 1 && name && *name) {
            unsigned int n = wcslen(text) + wcslen(name) + 4;
            if (n < 256)
                s = buf;
            else
                s = (unsigned short *)HeapAlloc(g_1077774c, 0, n * 2);
            swprintf(s, UNI_AnsiToUniBuf("%s: ", 0), name);
            e->m_34 = g_1077748c->TextW(0, 1.0f, s);
            swprintf(s, UNI_AnsiToUniBuf("%s: %s", 0), name, text);
        } else {
            unsigned int n = wcslen(text) + 2;
            if (n < 256)
                s = buf;
            else
                s = (unsigned short *)HeapAlloc(g_1077774c, 0, n * 2);
            e->m_34 = 0;
            swprintf(s, UNI_AnsiToUniBuf("%s", 0), text);
        }
        int cnt = 0;
        float w;
        if (!g_107776d0 && !g_10779290 && !g_10779294 && !g_10777324)
            w = g_10777488 - 270.0f;
        else {
            w = 600.0f;
            e->m_2c |= 8;
        }
        unsigned int pos = 0;
        unsigned int k = g_1077748c->TextFit(0, 1.0f, w, s);
        while (k) {
            unsigned int k0 = k;
            unsigned short *p = &s[pos + k];
            if (*p && *p != ' ') {
                while (*p != '.' && *p != ',' && k > 0) {
                    p--;
                    k--;
                    if (*p == ' ')
                        break;
                }
            }
            if (k == 0)
                k = k0;
            else if (s[pos + k])
                k++;
            lines[cnt] = (unsigned short *)HeapAlloc(g_1077774c, 0, (k + 1) * 2);
            memcpy(lines[cnt], &s[pos], k * 2);
            lines[cnt][k] = 0;
            pos += k;
            cnt++;
            while (s[pos] == ' ')
                pos++;
            k = g_1077748c->TextFit(0, 1.0f, w - e->m_34, &s[pos]);
        }
        e->m_0 = cnt;
        e->m_4 = (unsigned short **)HeapAlloc(g_1077774c, 0, cnt * 4);
        for (unsigned int i = 0; i < e->m_0; i++)
            e->m_4[i] = lines[i];
        if (s != buf && s)
            HeapFree(g_1077774c, 0, s);
    } else {
        e->m_0 = 0;
        e->m_4 = 0;
    }
}
