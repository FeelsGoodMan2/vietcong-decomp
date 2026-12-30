// logs.dll: console (CNS_*): command table, history, line editing.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_CNS_init_info {
    float m_width;              // +0x00
    int m_lines;                // +0x04
    float m_speed;              // +0x08
    int m_maxLine;              // +0x0c
};

struct s_LogCnsParam {
    unsigned int m_type;        // +0x00
    char **m_enum;              // +0x04
};

struct s_CNS_execommand {
    int m_id;                   // +0x00
    char *m_arg[10];            // +0x04
    int m_handle;               // +0x2c
};

struct s_CNS_command {
    int m_id;                   // +0x00
    int (*m_proc)(s_CNS_execommand *, void *); // +0x04
    void *m_user;               // +0x08
    char *m_name;               // +0x0c
    int m_count;                // +0x10
    s_LogCnsParam *m_param;     // +0x14
};

class c_RenDev {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4();
    virtual void DrawPrim(void *vtx, int a, int fvf, int b, int c, int d, int e); // +0xc8
    virtual void v0cc(); virtual void v0d0(); virtual void v0d4(); virtual void v0d8();
    virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8();
    virtual unsigned int FontHeight(int font);                                    // +0xec
    virtual float TextWidth(int font, float scale, char *s);                      // +0xf0
    virtual void v0f4();
    virtual void DrawText(float x, float y, int font, float sx, float sy, unsigned int color, char *s); // +0xf8
    virtual void v0fc(); virtual void v100(); virtual void v104(); virtual void v108();
    virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void SetBlend(int a);                                                 // +0x11c
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern char g_1036a4e8[100];
extern unsigned int g_1036a54c;
extern unsigned int g_1036a550[100][10];
extern int g_1036b4f0;
extern int g_1036b604;
extern char **g_1036b608[100][10];
extern void *g_1036c5a8[100];
extern int g_1036c738;
extern int g_1036c73c[100];
extern int g_1036c8cc;
extern char *g_1036c8d0[100];
extern float g_1036ca60;
extern int g_1036ca64;
extern int g_1036ca68;
extern int g_1036ca6c;
extern int g_1036ca70;
extern int g_1036ca74;
extern float g_1036ca78;
extern float g_1036ca7c;
extern int g_1036ca80;
extern float g_1036ca84;
extern float g_1036ca88;
extern char g_1036ca8c[0x400];
extern float g_1036ce8c;
extern int g_1036ce90;
extern char g_1036ce94;
extern char g_1036ce95;
extern int g_1036ce98;
extern unsigned int g_1036ce9c;
extern int g_1036cea0;
extern char g_1036cea8;
extern char g_1036cea9;
extern char *g_1036ceac[100];
extern int g_1036d03c;
extern int g_1036d040;
extern int g_1036d044;
extern int g_1036d048;
extern int g_1036d04c;
extern float g_1036d050;
extern float g_1036d054;
extern float g_1036d058;
extern float g_1036d05c;
extern float g_1036d060;
extern char g_1036d064[1000];
extern unsigned int g_1036d44c;
extern int g_1036d454[100];
extern char g_1036d5e4[252];
extern int (*g_1036d6e0[100])(s_CNS_execommand *, void *);
extern float g_1036d870;

int LOG_10040860(char *text, s_CNS_execommand *cmd); // 0x10040860

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// FUNCTION: LOGS 0x100411b0
void CNS_Init(s_CNS_init_info *info)
{
    g_1036d44c = g_1036a54c = 0xff00c05c;
    g_1036ca74 = 0;
    g_1036d040 = 0;
    g_1036ca80 = 0;
    g_1036c8cc = 1;
    g_1036ca70 = 0;
    g_1036ce98 = 0;
    g_1036d048 = 0;
    g_1036d044 = 0;
    g_1036cea0 = 200;
    g_1036d04c = 0;
    g_1036ca64 = 0;
    g_1036ca60 = 0;
    g_1036d054 = 0;
    g_1036d060 = 2.0f;
    g_1036d05c = 5.0f;
    g_1036ce8c = 800.0f;
    g_1036ca7c = 1.0f;
    g_1036ca78 = 1.0f;
    g_1036ca68 = 6;
    g_1036ce9c = 0xff00502c;
    g_1036d03c = 10;
    g_1036ce94 = '>';
    g_1036ce95 = ' ';
    g_1036cea9 = '_';
    g_1036cea8 = ' ';
    g_1036ca88 = 0.5f;
    g_1036ca84 = 0.25f;
    g_1036d050 = 800.0f;
    g_1036b604 = 0;
    g_1036d054 = g_1036ca60 - (g_1036f8a0->FontHeight(6) * g_1036d03c * g_1036ca78 + (g_1036d05c + g_1036d05c));
    if (info) {
        g_1036ce8c = info->m_width;
        g_1036d03c = info->m_lines;
        g_1036d050 = info->m_speed;
        g_1036cea0 = info->m_maxLine;
    }
    g_1036c738 = 0;
    g_1036ce90 = 0;
    g_1036ca6c = 1;
}

// FUNCTION: LOGS 0x10041330
void CNS_Release()
{
    unsigned int v;
    int i, j, k;
    g_1036ca74 = 0;
    g_1036d040 = 0;
    for (i = 0; i < g_1036ca80; i++) {
        FREE(g_1036c8d0[i]);
        for (j = 0; g_1036a550[i][j]; j++) {
            v = g_1036a550[i][j];
            switch (v) {
            case 5:
                {
                    for (k = 0; g_1036b608[i][j][k]; k++) {
                        FREE(g_1036b608[i][j][k]);
                    }
                    FREE(g_1036b608[i][j]);
                }
                break;
            }
        }
    }
    g_1036ca80 = 0;
    for (i = g_1036ca70; i != g_1036ce98; i = (i + 1) % 100) {
        FREE(g_1036ceac[i]);
    }
    {
        g_1036ca70 = 0;
        g_1036ce98 = 0;
        g_1036c738 = 0;
        g_1036ce90 = 0;
        g_1036ca6c = 1;
    }
}

// removes entry `i` from the command table
// FUNCTION: LOGS 0x100414b0
void LOG_100414b0(int i)
{
    int j, k;
    if (g_1036ca80 <= 0)
        return;
    FREE(g_1036c8d0[i]);
    for (j = 0; j < 10; j++) {
        if (g_1036a550[i][j] == 5 && g_1036b608[i][j]) {
            for (k = 0; g_1036b608[i][j][k]; k++)
                FREE(g_1036b608[i][j][k]);
            FREE(g_1036b608[i][j]);
        }
    }
    g_1036ca80--;
    for (k = i; k < g_1036ca80; k++) {
        g_1036c8d0[k] = g_1036c8d0[k + 1];
        g_1036d454[k] = g_1036d454[k + 1];
        g_1036d6e0[k] = g_1036d6e0[k + 1];
        g_1036c5a8[k] = g_1036c5a8[k + 1];
        g_1036c73c[k] = g_1036c73c[k + 1];
        for (j = 0; j < 10; j++) {
            g_1036a550[k][j] = g_1036a550[k + 1][j];
            g_1036b608[k][j] = g_1036b608[k + 1][j];
        }
    }
}

// FUNCTION: LOGS 0x10041620
void CNS_AddCommand(s_CNS_command *c)
{
    int i, j, k, n;
    int lo, hi;
    if (g_1036ca80 >= 100 || (unsigned int)c->m_count > 10)
        return;
    for (i = 0; i < c->m_count; i++)
        if (c->m_param[i].m_type <= 0 || c->m_param[i].m_type > 5)
            return;
    lo = 0;
    hi = g_1036ca80;
    if (g_1036ca80 > 0) {
        do {
            int m = (hi + lo) / 2;
            int r = _stricmp(c->m_name, g_1036c8d0[m]);
            if (r == 0) {
                for (j = 0; j < c->m_count; j++) {
                    if (g_1036a550[m][j] == 0) {
                        lo = m + 1;
                        break;
                    }
                    if (c->m_param[j].m_type < g_1036a550[m][j]) {
                        hi = m;
                        break;
                    }
                    if (c->m_param[j].m_type > g_1036a550[m][j]) {
                        lo = m + 1;
                        break;
                    }
                }
                if (j == c->m_count)
                    hi = m;
                if (j == c->m_count) {
                    if (j == 10)
                        return;
                    if (g_1036a550[m][j] == 0)
                        return;
                }
            } else if (r < 0) {
                hi = m;
            } else {
                lo = m + 1;
            }
        } while (lo < hi);
    }
    for (i = g_1036ca80; i > lo; i--) {
        g_1036c8d0[i] = g_1036c8d0[i - 1];
        g_1036d454[i] = g_1036d454[i - 1];
        g_1036d6e0[i] = g_1036d6e0[i - 1];
        g_1036c5a8[i] = g_1036c5a8[i - 1];
        g_1036c73c[i] = g_1036c73c[i - 1];
        for (j = 0; j < 10; j++) {
            g_1036a550[i][j] = g_1036a550[i - 1][j];
            g_1036b608[i][j] = g_1036b608[i - 1][j];
        }
    }
    g_1036ca80++;
    g_1036c8d0[lo] = 0;
    g_1036d454[lo] = 0;
    g_1036d6e0[lo] = 0;
    g_1036c5a8[lo] = 0;
    g_1036c73c[lo] = 0;
    for (j = 0; j < 10; j++) {
        g_1036a550[lo][j] = 0;
        g_1036b608[lo][j] = 0;
    }
    g_1036c8d0[lo] = (char *)HeapAlloc(g_110cb9f0, 0, strlen(c->m_name) + 1);
    if (!g_1036c8d0[lo]) {
        LOG_100414b0(lo);
        return;
    }
    strcpy(g_1036c8d0[lo], c->m_name);
    g_1036d454[lo] = c->m_id;
    g_1036d6e0[lo] = c->m_proc;
    g_1036c5a8[lo] = c->m_user;
    g_1036c73c[lo] = g_1036c8cc;
    for (j = 0; j < c->m_count; j++) {
        g_1036a550[lo][j] = c->m_param[j].m_type;
        if (g_1036a550[lo][j] == 5) {
            n = 0;
            while (c->m_param[j].m_enum[n])
                n++;
            if (n == 0) {
                LOG_100414b0(lo);
                return;
            }
            g_1036b608[lo][j] = (char **)HeapAlloc(g_110cb9f0, 0, n * 4 + 4);
            if (!g_1036b608[lo][j]) {
                LOG_100414b0(lo);
                return;
            }
            for (k = 0; c->m_param[j].m_enum[k]; k++) {
                g_1036b608[lo][j][k] = (char *)HeapAlloc(g_110cb9f0, 0, strlen(c->m_param[j].m_enum[k]) + 1);
                if (!g_1036b608[lo][j][k]) {
                    LOG_100414b0(lo);
                    return;
                }
                strcpy(g_1036b608[lo][j][k], c->m_param[j].m_enum[k]);
            }
            g_1036b608[lo][j][k] = 0;
        } else {
            g_1036b608[lo][j] = 0;
        }
    }
    for (; j < 10; j++) {
        g_1036a550[lo][j] = 0;
        g_1036b608[lo][j] = 0;
    }
    g_1036c8cc++;
}

// FUNCTION: LOGS 0x10041aa0
void CNS_DelCommand(s_CNS_command *c)
{
    int i, j, k, n;
    for (i = 0; i < g_1036ca80; i++) {
        if (g_1036d454[i] == c->m_id && !_stricmp(g_1036c8d0[i], c->m_name)) {
            n = 0;
            while (g_1036a550[i][n])
                n++;
            if (n != c->m_count)
                return;
            for (j = 0; g_1036a550[i][j]; j++) {
                if (g_1036a550[i][j] != c->m_param[j].m_type)
                    break;
                if (g_1036a550[i][j] == 5) {
                    for (k = 0; g_1036b608[i][j][k]; k++)
                        if (_stricmp(c->m_param[j].m_enum[k], g_1036b608[i][j][k]))
                            break;
                    if (g_1036b608[i][j][k])
                        break;
                }
            }
            if (g_1036a550[i][j] == 0) {
                LOG_100414b0(i);
                return;
            }
        }
    }
}

// FUNCTION: LOGS 0x10041c00
void CNS_RelCommand(s_CNS_execommand *e)
{
    int i, j;
    for (i = 0; i < g_1036ca80; i++)
        if (g_1036c73c[i] == e->m_handle)
            break;
    if (i != g_1036ca80) {
        for (j = 0; g_1036a550[i][j]; j++)
            if (g_1036a550[i][j] == 4)
                FREE(e->m_arg[j]);
    }
}

// FUNCTION: LOGS 0x10041c90
void CNS_Clear()
{
    int i;
    for (i = g_1036ca70; i != g_1036ce98; i = (i + 1) % 100)
        FREE(g_1036ceac[i]);
    g_1036ca70 = 0;
    g_1036ce98 = 0;
    g_1036d048 = 0;
    g_1036d044 = 0;
    g_1036d04c = 0;
}

void LOG_10041d70(char *s, int n, char isCmd);

static inline void AddLines(char *s, char isCmd)
{
    int p = 0;
    int l = strlen(s);
    l++;
    while (l > g_1036cea0) {
        LOG_10041d70(s + p, g_1036cea0 - 1, isCmd);
        l += 1 - g_1036cea0;
        p += g_1036cea0 - 1;
    }
    LOG_10041d70(s + p, l, isCmd);
    g_1036d044 = g_1036d048 = g_1036ce98;
}

// FUNCTION: LOGS 0x10041d00
void CNS_AddTxt(char *s)
{
    AddLines(s, 0);
}

// appends one line to the history ring
// FUNCTION: LOGS 0x10041d70
void LOG_10041d70(char *s, int n, char isCmd)
{
    if ((g_1036ce98 + 1) % 100 == g_1036ca70) {
        FREE(g_1036ceac[g_1036ca70]);
        if (g_1036d048 == g_1036ca70)
            g_1036d048 = (g_1036d048 + 1) % 100;
        if (g_1036d044 == g_1036ca70)
            g_1036d044 = (g_1036d044 + 1) % 100;
        g_1036ca70 = (g_1036ca70 + 1) % 100;
    }
    g_1036ceac[g_1036ce98] = (char *)HeapAlloc(g_110cb9f0, 0, n + 1);
    memcpy(g_1036ceac[g_1036ce98], s, n);
    g_1036ceac[g_1036ce98][n] = 0;
    g_1036a4e8[g_1036ce98] = isCmd;
    g_1036ce98 = (g_1036ce98 + 1) % 100;
    g_1036d04c++;
}

// FUNCTION: LOGS 0x10041e70
void CNS_AddTxtSysTime(char *s)
{
    SYSTEMTIME t;
    if (g_1036ca64 == 1) {
        GetLocalTime(&t);
        sprintf(g_1036ca8c, "[%02d:%02d:%02d] %s", t.wHour, t.wMinute, t.wSecond, s);
        AddLines(g_1036ca8c, 0);
    } else {
        AddLines(s, 0);
    }
}

// FUNCTION: LOGS 0x10041fa0
void CNS_EnableTxtSysTime(int on)
{
    g_1036ca64 = on;
}

static inline int CmdCrsBack()
{
    int old;
    if (!g_1036ce90)
        return 0;
    if (g_1036ca70 == g_1036ce98)
        return 0;
    old = g_1036d048;
    while (g_1036d048 != g_1036ca70) {
        g_1036d048 = (g_1036d048 + 99) % 100;
        if (g_1036a4e8[g_1036d048]) {
            if (old == g_1036ce98)
                break;
            if (strcmp(g_1036ceac[old], g_1036ceac[g_1036d048]) != 0)
                break;
        }
    }
    if (!g_1036a4e8[g_1036d048]) {
        g_1036d048 = old;
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10041fb0
int CNS_HistoryCmdCrsBack()
{
    return CmdCrsBack();
}

static inline int CmdCrsNext()
{
    int old;
    if (g_1036ce90 && g_1036ca70 != g_1036ce98 && g_1036d048 != g_1036ce98) {
        old = g_1036d048;
        while (g_1036d048 != g_1036ce98) {
            g_1036d048 = (g_1036d048 + 1) % 100;
            if (g_1036d048 == g_1036ce98)
                break;
            if (g_1036a4e8[g_1036d048] && strcmp(g_1036ceac[old], g_1036ceac[g_1036d048]) != 0)
                break;
        }
        if (g_1036d048 != g_1036ce98 && g_1036a4e8[g_1036d048])
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10042070
int CNS_HistoryCmdCrsNext()
{
    return CmdCrsNext();
}

static inline void LookBack()
{
    int i, old;
    if (!g_1036ce90)
        return;
    old = g_1036d044;
    for (i = 1; i < g_1036d03c; i++) {
        if (g_1036d044 == g_1036ca70)
            break;
        g_1036d044 = (g_1036d044 + 99) % 100;
    }
    if (g_1036d044 == g_1036ca70) {
        g_1036d044 = old;
        return;
    }
    if (g_1036ca6c == 1 && g_1036d04c >= g_1036d03c)
        g_1036d044 = (g_1036d044 + 2) % 100;
}

// FUNCTION: LOGS 0x10042120
void CNS_HistoryLookBack()
{
    int i, old;
    if (!g_1036ce90)
        return;
    old = g_1036d044;
    for (i = 1; i < g_1036d03c; i++) {
        if (g_1036d044 == g_1036ca70) {
            g_1036d044 = old;
            return;
        }
        g_1036d044 = (g_1036d044 + 99) % 100;
    }
    if (g_1036d044 == g_1036ca70) {
        g_1036d044 = old;
        return;
    }
    if (g_1036ca6c == 1 && g_1036d04c >= g_1036d03c)
        g_1036d044 = (g_1036d044 + 2) % 100;
}

static inline void LookNext()
{
    int i, n;
    if (!g_1036ce90)
        return;
    n = g_1036d03c;
    if (g_1036ca6c == 1)
        n -= 2;
    for (i = 1; i < n; i++) {
        if (g_1036d044 == g_1036ce98)
            break;
        g_1036d044 = (g_1036d044 + 1) % 100;
    }
}

// FUNCTION: LOGS 0x100421b0
void CNS_HistoryLookNext()
{
    int i, n;
    if (!g_1036ce90)
        return;
    n = g_1036d03c;
    if (g_1036ca6c == 1)
        n = g_1036d03c - 2;
    for (i = 1; i < n; i++) {
        if (g_1036d044 == g_1036ce98)
            break;
        g_1036d044 = (g_1036d044 + 1) % 100;
    }
}

// FUNCTION: LOGS 0x10042210
int CNS_HistoryLookIndex()
{
    int i;
    if (!g_1036ce90)
        return -1;
    if (g_1036d044 == g_1036ce98)
        return (g_1036d044 + 99) % 100;
    i = g_1036ca70;
    while (i != g_1036d044)
        i = (i + 1) % 100;
    return i;
}

// FUNCTION: LOGS 0x10042260
void CNS_KeyPressed(int c)
{
    int i;
    if (!g_1036ce90 || c == 0x60 || g_1036c738 == 1 || !g_1036ca6c || g_1036ca74 >= 250)
        return;
    if (c != 13 && c != 10 && (c < 32 || c > 126))
        return;
    if (c != 13 && c != 10 && c != 0) {
        i = g_1036ca74;
        if (g_1036ca74 > g_1036d040) {
            do {
                g_1036d5e4[i] = g_1036d5e4[i - 1];
                i--;
            } while (i > g_1036d040);
        }
        g_1036d5e4[g_1036d040] = c;
        g_1036d040++;
        g_1036ca74++;
    } else {
        g_1036d5e4[g_1036ca74] = 0;
        g_1036ca74++;
        g_1036c738 = 1;
    }
}

static __forceinline void HistoryBack()
{
    int i, old;
    if (!g_1036ce90)
        return;
    old = g_1036d044;
    for (i = 1; i < g_1036d03c; i++) {
        if (g_1036d044 == g_1036ca70) {
            g_1036d044 = old;
            return;
        }
        g_1036d044 = (g_1036d044 + 99) % 100;
    }
    if (g_1036d044 == g_1036ca70) {
        g_1036d044 = old;
        return;
    }
    if (g_1036ca6c == 1 && g_1036d04c >= g_1036d03c)
        g_1036d044 = (g_1036d044 + 2) % 100;
}

static __forceinline void HistoryNext()
{
    int i, n;
    if (!g_1036ce90)
        return;
    n = g_1036d03c;
    if (g_1036ca6c == 1)
        n = g_1036d03c - 2;
    for (i = 1; i < n; i++) {
        if (g_1036d044 == g_1036ce98)
            break;
        g_1036d044 = (g_1036d044 + 1) % 100;
    }
}

// FUNCTION: LOGS 0x10042310
void CNS_KeyDown(int k)
{
    int i;
    if (!g_1036ce90 || k == 0xc0 || g_1036c738 == 1 || !g_1036ca6c)
        return;
    if (k == VK_TAB) {
        CNS_KeyPressed(' ');
        CNS_KeyPressed(' ');
        CNS_KeyPressed(' ');
        CNS_KeyPressed(' ');
    } else if (k == VK_BACK) {
        if (g_1036d040 > 0) {
            i = g_1036d040;
            if (g_1036d040 < g_1036ca74) {
                do {
                    g_1036d5e4[i - 1] = g_1036d5e4[i];
                    i++;
                } while (i < g_1036ca74);
            }
            g_1036d040--;
            g_1036ca74--;
        }
    } else if (k == VK_DELETE) {
        if (g_1036d040 < g_1036ca74) {
            for (i = g_1036d040; i < g_1036ca74; i++)
                g_1036d5e4[i] = g_1036d5e4[i + 1];
            g_1036ca74--;
        }
    } else if (k == VK_LEFT) {
        if (g_1036d040 > 0)
            g_1036d040--;
    } else if (k == VK_RIGHT) {
        if (g_1036d040 < g_1036ca74)
            g_1036d040++;
    } else if (k == VK_END) {
        g_1036d040 = g_1036ca74;
    } else if (k == VK_HOME) {
        g_1036d040 = 0;
    } else if (k == VK_UP) {
        if (CmdCrsBack()) {
            strcpy(g_1036d5e4, g_1036ceac[g_1036d048]);
            g_1036d040 = g_1036ca74 = strlen(g_1036ceac[g_1036d048]);
        }
    } else if (k == VK_DOWN) {
        CmdCrsNext();
        if (g_1036d048 != g_1036ce98) {
            strcpy(g_1036d5e4, g_1036ceac[g_1036d048]);
            g_1036d040 = g_1036ca74 = strlen(g_1036ceac[g_1036d048]);
        } else {
            g_1036d040 = g_1036ca74 = 0;
        }
    } else if (k == VK_PRIOR) {
        HistoryBack();
    } else if (k == VK_NEXT) {
        HistoryNext();
    }
}

// FUNCTION: LOGS 0x100426b0
int CNS_GetCommand(s_CNS_execommand *e)
{
    int i;
    int ret;
    if (!g_1036ce90)
        return 0;
    if (!g_1036c738)
        return 0;
    AddLines(g_1036d5e4, 1);
    ret = 1;
    if (LOG_10040860(g_1036d5e4, e)) {
        sprintf(g_1036ca8c, "  [%d]error: %s.", g_1036b4f0, g_1036d064);
        AddLines(g_1036ca8c, 0);
        ret = 0;
    }
    g_1036c738 = 0;
    g_1036d040 = 0;
    g_1036ca74 = 0;
    if (ret == 1) {
        for (i = 0; i < g_1036ca80; i++)
            if (g_1036c73c[i] == e->m_handle)
                break;
        if (i < g_1036ca80 && g_1036d6e0[i]) {
            if (g_1036d6e0[i](e, g_1036c5a8[i]) == 1)
                CNS_RelCommand(e);
            ret = 0;
        }
    }
    return ret;
}

// FUNCTION: LOGS 0x10042850
void CNS_AddCmdTxt(char *s)
{
    int l = strlen(s);
    l++;
    if (l > 250) {
        memcpy(g_1036d5e4, s, 250);
        g_1036d040 = g_1036ca74 = 250;
    } else {
        strcpy(g_1036d5e4, s);
        g_1036d040 = g_1036ca74 = l;
        g_1036c738 = 1;
    }
}

// FUNCTION: LOGS 0x100428d0
void CNS_Open(int mode)
{
    g_1036ca6c = mode;
    g_1036ce90 = 1;
    g_1036d040 = 0;
    g_1036ca74 = 0;
    g_1036d044 = g_1036d048 = g_1036ce98;
    g_1036b604 = 1;
}

// FUNCTION: LOGS 0x10042910
int CNS_IsOpen()
{
    if (g_1036b604 == 1)
        return 1;
    return g_1036ce90;
}

// FUNCTION: LOGS 0x10042930
void CNS_Close(int anim)
{
    if (g_1036ca6c) {
        g_1036ce90 = 0;
        g_1036b604 = anim;
    }
}

static inline void CopyLine(char *out, char *s, int max)
{
    int l = strlen(s) + 1;
    if (l > max) {
        memcpy(out, s, max - 1);
        out[max - 1] = 0;
    } else {
        strcpy(out, s);
    }
}

// FUNCTION: LOGS 0x10042ec0
int CNS_GetHistoryline(int n, char *out, int max)
{
    int i;
    if (g_1036ce90 && g_1036ca70 != g_1036ce98 && n >= 0) {
        if (g_1036d04c >= 100)
            n += 99 - g_1036d04c;
        if (n < 0)
            return n;
        for (i = g_1036ca70; n > 0; n--) {
            if (i == g_1036ce98)
                break;
            i = (i + 1) % 100;
        }
        if (n == 0 && i != g_1036ce98) {
            CopyLine(out, g_1036ceac[i], max);
            return 0;
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10042fa0
int CNS_GetCmdHistoryline(int n, char *out, int max)
{
    int i;
    if (g_1036ce90 && g_1036ca70 != g_1036ce98 && n >= 0) {
        if (g_1036d04c >= 100)
            n += 99 - g_1036d04c;
        if (n < 0)
            return n;
        for (i = g_1036ca70; n > 0; n--) {
            if (i == g_1036ce98)
                break;
            i = (i + 1) % 100;
        }
        if (n == 0 && i != g_1036ce98 && g_1036a4e8[i]) {
            CopyLine(out, g_1036ceac[i], max);
            return 0;
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10043080
void CNS_GetCmdCrsHistoryLine(char *out, int max)
{
    if (!g_1036ce90) {
        out[0] = 0;
        return;
    }
    if (g_1036d048 == g_1036ce98) {
        out[0] = 0;
        return;
    }
    CopyLine(out, g_1036ceac[g_1036d048], max);
}
