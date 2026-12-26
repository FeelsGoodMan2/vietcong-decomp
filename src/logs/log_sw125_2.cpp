// logs.dll: keyword lookup of the COM script compiler.
typedef unsigned long ulong;

extern int g_10fa3870;
extern int g_10fa3878;
extern char g_1017dfe4[80][30];

void LG(ulong lvl, char *fmt, ...); // 0x10138220

static inline int SameWord(char *a, char *b)
{
    for (char *s = a; *b == *s; ) {
        if (!*s)
            return 1;
        b++;
        s++;
        if (s - a >= 19)
            return 1;
    }
    return 0;
}

// STUB: LOGS 0x100dd6d0 register allocation
int LOG_100dd6d0(char *token)
{
    if (*token == '`') {
        for (int i = 0; i < 80; i++)
            if (SameWord(token + 1, g_1017dfe4[i]))
                return i;
        LG(1, "'%s', line %d", token, g_10fa3870);
        g_10fa3878++;
    }
    return -1;
}
