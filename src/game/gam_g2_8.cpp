// Part A (large): credits script line/command parser (0x100353e0).
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) int SNDS_PlaySound(unsigned long player, unsigned long id, void *p, unsigned long a,
                                         unsigned long b, unsigned long c, unsigned long d, unsigned long e);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long n);

#define VT10(a) \
    virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();

class c_GAM_drvC {
public:
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4)
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int FontH(int font);                                   // +0xec
    virtual float TextW(int font, float scale, const char *s);              // +0xf0
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65();
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    VT10(7) VT10(8) VT10(9)
    virtual void V100();
    virtual void V101();
    virtual int LoadTex(char *name, int flags);                             // +0x198
    virtual void FreeTex(int id);                                           // +0x19c
};

struct s_GAM_queued {
    int m_0;
    int m_4;
    float m_8;
    float m_c;
    float m_10;
    float m_14;
    float m_18;
    int m_1c;
    s_GAM_queued *m_20;
};

extern c_GAM_drvC *g_1077748c;
extern HANDLE g_1077774c;

extern int g_10224578;
extern unsigned int g_1022457c;
extern void *g_10224584;
extern void **g_10224588;
extern int g_1022458c;
extern int g_10224590;
extern float g_10224594;
extern float g_10224598;
extern float g_1022459c;
extern char g_102245a8[];
extern int g_102249a8;
extern char g_102249ac[];
extern int g_10224dac;
extern float g_10224db0;
extern float g_10224dd4;
extern int g_10224dd8;
extern char g_10224ddc[];
extern int g_10224fe4;
extern int g_10224fe8;
extern float g_10224ff0;
extern char g_10224ff8[];
extern int g_102253f8;
extern int g_102253fc;
extern float g_10225400;
extern float g_10225404;

int LEX_Number();                                   // 0x100348e0
int LEX_Null();                                     // 0x10036090

static inline void LEX_Next()
{
    if (g_10224ff8[g_102249a8])
        g_102249a8++;
}

static inline void LEX_SkipSpaces()
{
    while (g_10224ff8[g_102249a8] == ' ')
        LEX_Next();
}

// STUB: GAME 0x100353e0 0-register caching in ebp and shared epilogue placement differ, logic complete
int GAM_CreditsLine()
{
    g_102249a8 = 0;
    LEX_SkipSpaces();
    if (g_10224ff8[g_102249a8] != '\\')
        return 1;
    LEX_Next();

    switch (g_10224ff8[g_102249a8]) {
    case 'C':
    case 'c': {
        LEX_Next();
        LEX_SkipSpaces();
        int n = 0;
        g_10224dd8 = 1;
        if (LEX_Null() != 0) {
            if (!isdigit(g_10224ff8[g_102249a8]) &&
                (g_10224ff8[g_102249a8] < 'a' || g_10224ff8[g_102249a8] > 'f') &&
                (g_10224ff8[g_102249a8] < 'A' || g_10224ff8[g_102249a8] > 'F'))
                return -1;
            do {
                g_10224ddc[n++] = (char)tolower(g_10224ff8[g_102249a8]);
                LEX_Next();
            } while (isdigit(g_10224ff8[g_102249a8]) ||
                     (g_10224ff8[g_102249a8] >= 'a' && g_10224ff8[g_102249a8] <= 'f') ||
                     (g_10224ff8[g_102249a8] >= 'A' && g_10224ff8[g_102249a8] <= 'F'));
            if (n > 8)
                return -1;
            g_10224ddc[n] = 0;
        }
        if (_stricmp(g_10224ddc, "NULL") == 0) {
            g_10224578 = 0xffffffff;
        } else {
            int len = strlen(g_10224ddc);
            g_10224578 = 0;
            for (int i = 0; i < len; i++) {
                if (isdigit(g_10224ddc[i]))
                    g_10224578 |= (g_10224ddc[i] - '0') << ((len - 1 - i) * 4);
                else
                    g_10224578 |= (g_10224ddc[i] - 0x57) << ((len - 1 - i) * 4);
            }
        }
        g_10224fe4 = g_10224578;
        return 0;
    }

    case 'D':
    case 'd':
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        g_10225404 = (float)atof(g_10224ddc) * 0.001f;
        return 0;

    case 'F':
    case 'f': {
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        float f1 = (float)atof(g_10224ddc);
        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',')
            return -2;
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        float f2 = (float)atof(g_10224ddc);
        g_10224ff0 = f1 * 0.001f;
        g_10224dd4 = f2 * 0.001f;
        return 0;
    }

    case 'P':
    case 'p': {
        s_GAM_queued pic;
        LEX_Next();
        LEX_SkipSpaces();
        g_10224dd8 = 0x10;
        if (LEX_Null() != 0) {
            int n = 0;
            if (g_10224ff8[g_102249a8] == ',')
                return -1;
            while (g_10224ff8[g_102249a8] != 0 && g_10224ff8[g_102249a8] != ',') {
                g_10224ddc[n++] = (char)tolower(g_10224ff8[g_102249a8]);
                LEX_Next();
            }
            if (n == 0)
                return -1;
            g_10224ddc[n] = 0;
        }
        if (strcmp(g_10224ddc, "null") == 0) {
            pic.m_4 = 0;
        } else {
            sprintf(g_102245a8, "%s\\%s", g_102249ac, g_10224ddc);
            pic.m_4 = g_1077748c->LoadTex(g_102245a8, 0);
            if (!pic.m_4)
                return -2;
        }
        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',') {
            if (pic.m_4)
                g_1077748c->FreeTex(pic.m_4);
            return -2;
        }
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0) {
            if (pic.m_4)
                g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        if (0 == (g_10224dd8 & 2)) {
            if (pic.m_4)
                g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        pic.m_0 = atoi(g_10224ddc);
        if (!pic.m_4) {
            for (s_GAM_queued *q = (s_GAM_queued *)g_10224584; q; q = q->m_20) {
                if (q->m_0 == pic.m_0) {
                    q->m_1c = 2;
                    return 0;
                }
            }
            return 0;
        }
        for (s_GAM_queued *q = (s_GAM_queued *)g_10224584; q; q = q->m_20) {
            if (q->m_0 == pic.m_0)
                return -1;
        }
        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',') {
            g_1077748c->FreeTex(pic.m_4);
            return -2;
        }
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0) {
            g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        pic.m_8 = (float)atof(g_10224ddc);

        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',') {
            g_1077748c->FreeTex(pic.m_4);
            return -2;
        }
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0) {
            g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        pic.m_c = (float)atof(g_10224ddc);

        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',') {
            g_1077748c->FreeTex(pic.m_4);
            return -2;
        }
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0) {
            g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        pic.m_10 = (float)atof(g_10224ddc);

        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',') {
            g_1077748c->FreeTex(pic.m_4);
            return -2;
        }
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0) {
            g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        pic.m_14 = (float)atof(g_10224ddc) * pic.m_10;

        s_GAM_queued *node = (s_GAM_queued *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_queued));
        if (!node) {
            g_1077748c->FreeTex(pic.m_4);
            return -1;
        }
        *node = pic;
        node->m_18 = 0.0f;
        node->m_1c = 0;
        node->m_20 = 0;
        if (!g_10224584) {
            g_10224584 = node;
            return 0;
        }
        s_GAM_queued *tail = (s_GAM_queued *)g_10224584;
        while (tail->m_20)
            tail = tail->m_20;
        tail->m_20 = node;
        return 0;
    }

    case 'S':
    case 's': {
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        if (0 == (g_10224dd8 & 2))
            return -1;
        int snd = (int)atof(g_10224ddc);
        SNDS_PlaySound(COM_SndExt_GetPlayer(2), snd, 0, 5, 0, 0xffff, 0, 0);
        return 0;
    }

    case 'B':
    case 'b':
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        g_10224db0 = (float)atof(g_10224ddc) * 0.001f;
        return 0;

    case 'J':
    case 'j':
        LEX_Next();
        LEX_SkipSpaces();
        switch (g_10224ff8[g_102249a8]) {
        case 'L':
        case 'l':
            g_102253f8 = (g_102253f8 & ~6) | 1;
            break;
        case 'C':
        case 'c':
            g_102253f8 = (g_102253f8 & ~5) | 2;
            break;
        case 'R':
        case 'r':
            g_102253f8 = (g_102253f8 & ~3) | 4;
            break;
        default:
            return -1;
        }
        LEX_Next();
        return 0;

    case 'M':
    case 'm': {
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        if (0 == (g_10224dd8 & 2))
            return -1;
        int rows = atoi(g_10224ddc);
        if (rows < 1 || rows >= 100)
            return -1;
        LEX_SkipSpaces();
        if (g_10224ff8[g_102249a8] != ',')
            return -2;
        LEX_Next();
        LEX_SkipSpaces();
        if (LEX_Number() != 0)
            return -1;
        if (0 == (g_10224dd8 & 2))
            return -1;
        int cols = atoi(g_10224ddc);
        if (cols < 1)
            return -1;
        g_10224fe8 = rows - 1;
        while (g_10224590 > g_10224fe8) {
            if (g_10224588[g_10224dac]) {
                HeapFree(g_1077774c, 0, g_10224588[g_10224dac]);
                g_10224588[g_10224dac] = 0;
            }
            g_10224dac = (g_10224dac + 1) % (int)g_1022457c;
            g_10224590--;
        }
        float line_h = g_10224594 / (float)rows;
        g_1022459c = line_h / (float)g_1077748c->FontH(g_1022458c);
        float max_w = (g_10225400 * 0.5f) / (float)cols;
        if (g_1077748c->TextW(g_1022458c, g_1022459c, "M") > max_w)
            g_10224598 = max_w / g_1077748c->TextW(g_1022458c, 1.0f, "M");
        else
            g_10224598 = g_1022459c;
        return 0;
    }

    case 'Y':
    case 'y':
        SNDS_PlaySound(COM_SndExt_GetPlayer(2), g_102253fc, 0, 5, 0, 0xffff, 0, 0);
        return 0;

    case '*':
        return 0;

    default:
        return -2;
    }
}
