// logs.dll: colour materials (COM_COLMAT_*) and the console command parser.
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct s_COM_EffSph;

class c_Vector3 {
public:
    float x, y, z;
};

class c_COM_ColMat {
public:
    int _00[138];
    float m_228;                // +0x228
    int _22c[775];
    float m_e48;                // +0xe48
    float m_e4c;                // +0xe4c
};

struct s_LogEffSph {
    int _00[4];
    c_COM_ColMat *m_mat;        // +0x10
};

struct s_LogGrowType {
    int m_0[6];
};

struct s_LogToken {
    unsigned int m_types;       // +0x00
    char m_buf[0x100];          // +0x04
    int m_pos;                  // +0x104
    s_LogToken *m_next;         // +0x108
};

struct s_CNS_execommand {
    int m_id;                   // +0x00
    union {
        int i;
        float f;
        char *s;
    } m_arg[10];                // +0x04
    int m_handle;               // +0x2c
};

extern unsigned long g_103682e8;
extern c_COM_ColMat *g_103682ec[26][27];
extern c_COM_ColMat *g_10368de4[26][27];
extern struct s_COM_GROW_type g_103698e0[];
#define g_103698e0 ((s_LogGrowType *)&g_103698e0)
extern s_COM_EffSph **(*g_1036a4e0)(c_Vector3 *, c_Vector3 *, unsigned long *);

extern HANDLE g_110cb9f0;
extern unsigned int g_1036a550[100][10];
extern int g_1036b4f0;
extern s_LogToken g_1036b4f8;
extern char **g_1036b608[100][10];
extern int g_1036c73c[100];
extern char *g_1036c8d0[100];
extern int g_1036ca80;
extern char *g_1036cea4;
extern char g_1036d064[1000];
extern int g_1036d450;
extern int g_1036d454[100];

void COM_message(char *fmt, ...); // 0x101383a0

// FUNCTION: LOGS 0x10040030
void COM_GROW_LoadTypes(unsigned long n, char *base, unsigned long &pos)
{
    unsigned long i;
    g_103682e8 = n;
    for (i = 0; i < g_103682e8; i++) {
        memcpy(&g_103698e0[i], base + pos, sizeof(s_LogGrowType));
        pos += sizeof(s_LogGrowType);
    }
}

// FUNCTION: LOGS 0x10040080
float COL_ColMat_GetEnvVisibility(c_Vector3 *a, c_Vector3 *b, float limit)
{
    float v = 1.0f;
    if (g_1036a4e0) {
        unsigned long n;
        unsigned long i;
        s_LogEffSph **s = (s_LogEffSph **)g_1036a4e0(a, b, &n);
        for (i = 0; i < n; i++) {
            v *= s[i]->m_mat->m_228;
            if (v < limit)
                return 0.0f;
        }
    }
    return v;
}

// FUNCTION: LOGS 0x100400f0
void COM_Register_GAM_GetEffSph(s_COM_EffSph **(*f)(c_Vector3 *, c_Vector3 *, unsigned long *))
{
    g_1036a4e0 = f;
}

// FUNCTION: LOGS 0x10040100
c_COM_ColMat *COM_COLMAT_Get(unsigned long a, unsigned long b)
{
    return g_10368de4[a][b];
}

// FUNCTION: LOGS 0x10040120
float COL_ColMat_GetPhsLooser(unsigned long m)
{
    return ((c_COM_ColMat *)m)->m_e48;
}

// FUNCTION: LOGS 0x10040130
float COL_ColMat_GetPhsFriction(unsigned long m)
{
    return ((c_COM_ColMat *)m)->m_e4c;
}

// FUNCTION: LOGS 0x10040140
void COM_Mat_Reindex_Init()
{
    memcpy(g_103682ec, g_10368de4, sizeof(g_103682ec));
}

// FUNCTION: LOGS 0x10040160
void COM_Mat_Reindex_Release()
{
    memset(g_103682ec, 0, sizeof(g_103682ec));
}

// FUNCTION: LOGS 0x10040180
c_COM_ColMat *COM_Mat_Reindex_GetNew(c_COM_ColMat *old)
{
    unsigned int i, j;
    for (i = 0; i < 26; i++)
        for (j = 0; j < 27; j++)
            if (g_103682ec[i][j] == old)
                return g_10368de4[i][j];
    COM_message("COM_Mat_Reindex_GetNew() failed");
    return g_10368de4[0][0];
}

static inline void Next()
{
    if (g_1036cea4[g_1036d450] != 0)
        g_1036d450++;
}

static inline void Error(char *msg)
{
    g_1036b4f0 = g_1036d450;
    strcpy(g_1036d064, msg);
}

#define CUR g_1036cea4[g_1036d450]

// number
// FUNCTION: LOGS 0x100401e0
int LOG_100401e0()
{
    char c;
    int n = 0;
    int start = g_1036d450;
    g_1036b4f8.m_types = 0x1e;
    g_1036b4f8.m_pos = g_1036d450;
    c = CUR;
    if (c == '-') {
        g_1036b4f8.m_buf[0] = c;
        n = 1;
        g_1036b4f8.m_types = 0x1a;
    } else if (isdigit(c)) {
        g_1036b4f8.m_buf[0] = c;
        n = 1;
    } else if (c != '+') {
        Error("symbol '+' or '-' or '0' .. '9' expected");
        return -1;
    }
    Next();
    c = CUR;
    while (isdigit(c)) {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
    }
    if (n == 0 || g_1036b4f8.m_buf[n - 1] == '-') {
        Error("symbol '0' .. '9' expected");
        return -1;
    }
    if (c == '.') {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
    } else if (c == 'e') {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
        if (c == '+' || c == '-') {
            g_1036b4f8.m_buf[n++] = c;
            if (n == 0x100) {
                Error("value buffer overflow");
                return -1;
            }
            Next();
            c = CUR;
        }
    } else {
        if (c != ' ' && c != '\t' && c != 0) {
            Error("number must be followed by ' ' or '\t'");
            g_1036d450 = start;
            return -1;
        }
        g_1036b4f8.m_buf[n] = 0;
        return 0;
    }
    g_1036b4f8.m_types &= ~6;
    if (!isdigit(c)) {
        Error("symbol '0' ..'9' expected");
        return -1;
    }
    while (isdigit(c)) {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
    }
    g_1036b4f8.m_buf[n] = 0;
    if (c != ' ' && c != '\t' && c != 0) {
        Error("number must be followed by ' ' or '\t'");
        g_1036d450 = start;
        return -1;
    }
    return 0;
}

static inline int ErrorR(char *msg)
{
    g_1036b4f0 = g_1036d450;
    strcpy(g_1036d064, msg);
    return -1;
}

// string
// STUB: LOGS 0x10040560 placement of the error block
int LOG_10040560()
{
    char c;
    int n = 0;
    g_1036b4f8.m_types = 0x30;
    g_1036b4f8.m_pos = g_1036d450;
    c = CUR;
    if (c != '_' && !isalpha(c))
        g_1036b4f8.m_types &= ~0x20;
    if (c != '"') {
        if (c != ' ' && c != 0) {
            g_1036b4f8.m_buf[0] = c;
            n = 1;
            do {
                Next();
                c = CUR;
                if (c == '"' || c == ' ' || c == 0)
                    goto done;
                g_1036b4f8.m_buf[n++] = c;
            } while (n != 0x100);
            return ErrorR("value buffer overflow");
        }
        return ErrorR("any non-white string sybmol expected.");
    }
    for (;;) {
        Next();
        c = CUR;
        if (c == '"')
            break;
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            return ErrorR("value buffer overflow");
        }
        if (c == 0) {
            return ErrorR("symbol '\"' expected");
        }
    }
    Next();
done:
    g_1036b4f8.m_buf[n] = 0;
    return 0;
}

// enum
// FUNCTION: LOGS 0x10040710
int LOG_10040710()
{
    char c;
    int n;
    int start = g_1036d450;
    g_1036b4f8.m_types = 0x30;
    g_1036b4f8.m_pos = g_1036d450;
    c = CUR;
    if (c != '_' && !isalpha(c)) {
        Error("symbol '_' or 'A' .. 'Z' or 'a' .. 'z' expected");
        return -1;
    }
    g_1036b4f8.m_buf[0] = c;
    n = 1;
    Next();
    c = CUR;
    while (isalpha(c) || isdigit(c)) {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
    }
    g_1036b4f8.m_buf[n] = 0;
    if (c != ' ' && c != '\t' && c != 0) {
        Error("enum must be followed by ' ' or '\t'");
        g_1036d450 = start;
        return -1;
    }
    return 0;
}

static inline int Keyword()
{
    char c;
    int n = 0;
    g_1036b4f8.m_types = 1;
    g_1036b4f8.m_pos = g_1036d450;
    c = CUR;
    while (c != ' ' && c != 0) {
        g_1036b4f8.m_buf[n++] = c;
        if (n == 0x100) {
            Error("value buffer overflow");
            return -1;
        }
        Next();
        c = CUR;
    }
    if (n == 0) {
        Error("keyword expected");
        return -1;
    }
    g_1036b4f8.m_buf[n] = 0;
    return 0;
}

static inline int Value()
{
    int pos = g_1036d450;
    if (!LOG_100401e0())
        return 0;
    if (g_1036d450 != pos)
        return -1;
    if (!LOG_10040710())
        return 0;
    if (g_1036d450 != pos)
        return -1;
    if (!LOG_10040560())
        return 0;
    return -1;
}

static inline void FreeTokens(s_LogToken *l)
{
    while (l) {
        s_LogToken *t = l;
        l = l->m_next;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

static inline int ParamCount(int i)
{
    int n = 0;
    while (g_1036a550[i][n])
        n++;
    return n;
}

// parses a console line into `cmd`; 0 = ok, -1 = error in g_1036d064
// STUB: LOGS 0x10040860 complete logic; list lives in the arg slot, registers differ
int LOG_10040860(char *text, s_CNS_execommand *cmd)
{
    s_LogToken *list = 0;
    s_LogToken *t;
    int i, j, lo, hi, n;
    int count, badParam, bad;

    g_1036cea4 = text;
    g_1036d450 = 0;
    g_1036d064[0] = 0;
    while (CUR == ' ')
        Next();
    if (Keyword())
        return -1;

    hi = g_1036ca80 - 1;
    lo = 0;
    while (lo < hi) {
        int m = (hi + lo) / 2;
        int r = _stricmp(g_1036b4f8.m_buf, g_1036c8d0[m]);
        if (r == 0)
            hi = m;
        else if (r < 0)
            hi = m - 1;
        else
            lo = m + 1;
    }
    if (_stricmp(g_1036b4f8.m_buf, g_1036c8d0[lo])) {
        g_1036b4f0 = g_1036b4f8.m_pos;
        sprintf(g_1036d064, "'%s' undefined command", g_1036b4f8.m_buf);
        return -1;
    }

    for (i = 0; i < 10; i++) {
        while (CUR == ' ')
            Next();
        if (CUR == 0)
            break;
        if (Value() == 0) {
            t = (s_LogToken *)HeapAlloc(g_110cb9f0, 0, sizeof(s_LogToken));
            if (t) {
                *t = g_1036b4f8;
                t->m_next = 0;
                if (!list) {
                    list = t;
                } else {
                    s_LogToken *e = list;
                    while (e->m_next)
                        e = e->m_next;
                    e->m_next = t;
                }
            } else {
                FreeTokens(list);
                Error("out of memory");
                return -1;
            }
        } else {
            FreeTokens(list);
            return -1;
        }
    }

    count = -1;
    badParam = -1;
    bad = lo;
    for (i = lo; i < g_1036ca80; i++) {
        if (_stricmp(g_1036c8d0[i], g_1036c8d0[lo]))
            break;
        n = ParamCount(i);
        for (t = list; t; t = t->m_next)
            n--;
        if (n)
            continue;
        if (count < 0) {
            bad = i;
            count = ParamCount(i);
        }
        int ok = 1;
        for (t = list, j = 0; t && ok == 1; t = t->m_next, j++) {
            if (badParam < j) {
                bad = i;
                badParam = j;
            }
            switch (g_1036a550[i][j]) {
            case 1:
                if (0 == (t->m_types & 2))
                    ok = 0;
                break;
            case 2:
                if (0 == (t->m_types & 4))
                    ok = 0;
                break;
            case 3:
                if (0 == (t->m_types & 8))
                    ok = 0;
                break;
            case 4:
                if (0 == (t->m_types & 0x10))
                    ok = 0;
                break;
            case 5:
                if (0 != (t->m_types & 0x20)) {
                    int k = 0;
                    while (g_1036b608[i][j][k]) {
                        if (!_stricmp(t->m_buf, g_1036b608[i][j][k]))
                            break;
                        k++;
                    }
                    if (!g_1036b608[i][j][k])
                        ok = 0;
                } else {
                    ok = 0;
                }
                break;
            }
        }
        if (ok == 1) {
            cmd->m_id = g_1036d454[i];
            cmd->m_handle = g_1036c73c[i];
            for (t = list, j = 0; g_1036a550[i][j]; t = t->m_next, j++) {
                switch (g_1036a550[i][j]) {
                case 1:
                    cmd->m_arg[j].i = atoi(t->m_buf);
                    break;
                case 2:
                    cmd->m_arg[j].i = atoi(t->m_buf);
                    break;
                case 3:
                    cmd->m_arg[j].f = (float)atof(t->m_buf);
                    break;
                case 4: {
                    char *s = (char *)HeapAlloc(g_110cb9f0, 0, strlen(t->m_buf) + 1);
                    if (!s) {
                        FreeTokens(list);
                        Error("out of memory");
                        return -1;
                    }
                    strcpy(s, t->m_buf);
                    cmd->m_arg[j].s = s;
                    break;
                }
                case 5:
                    for (int k = 0; g_1036b608[i][j][k]; k++) {
                        if (!_stricmp(t->m_buf, g_1036b608[i][j][k])) {
                            cmd->m_arg[j].i = k;
                            break;
                        }
                    }
                    break;
                }
            }
            FreeTokens(list);
            return 0;
        }
    }

    g_1036b4f0 = g_1036d450;
    if (count < 0) {
        n = 0;
        for (t = list; t; t = t->m_next)
            n++;
        sprintf(g_1036d064, "command '%s' - bad parameter count [%d / %d]", g_1036c8d0[bad], n, ParamCount(bad));
    } else if (badParam >= 0) {
        sprintf(g_1036d064, "command '%s' - bad parameter type.", g_1036c8d0[bad]);
        t = list;
        for (i = 0; i < badParam; i++)
            t = t->m_next;
        switch (g_1036a550[bad][badParam]) {
        case 1:
            sprintf(g_1036d064, "command '%s' - bad parameter %d type / INT", g_1036c8d0[bad], badParam);
            break;
        case 2:
            sprintf(g_1036d064, "command '%s' - bad parameter %d type / UINT", g_1036c8d0[bad], badParam);
            break;
        case 3:
            sprintf(g_1036d064, "command '%s' - bad parameter %d type / FLT", g_1036c8d0[bad], badParam);
            break;
        case 4:
            sprintf(g_1036d064, "command '%s' - bad parameter %d type / STR", g_1036c8d0[bad], badParam);
            break;
        case 5: {
            sprintf(g_1036d064, "command '%s' - bad parameter %d type / ENUM(", g_1036c8d0[bad], badParam);
            char **e = g_1036b608[bad][badParam];
            for (i = 0; e[i]; i++) {
                if (strlen(g_1036d064) + strlen(e[i]) + 2 < 1000) {
                    strcat(g_1036d064, e[i]);
                    strcat(g_1036d064, ",");
                }
            }
            n = strlen(g_1036d064);
            g_1036d064[n - 1] = ')';
            g_1036d064[n] = 0;
            break;
        }
        }
    }
    FreeTokens(list);
    return -1;
}
