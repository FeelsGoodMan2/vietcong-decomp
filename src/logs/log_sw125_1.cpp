// logs.dll: text tokenizer of the COM script compiler.
typedef unsigned long ulong;

extern int g_10fa3870;          // line
extern char *g_10fa3874;        // text
extern int g_10fa3878;          // errors
extern int g_10fa387c;          // size
extern int g_10fa38d0;          // keyword expected
extern int g_10fa3cd8;          // position

void LG(ulong lvl, char *fmt, ...); // 0x10138220

// STUB: LOGS 0x100dd590 register allocation
void LOG_100dd590(char *token)
{
    for (;;) {
        char c;
        while (g_10fa3cd8 < g_10fa387c && ((c = g_10fa3874[g_10fa3cd8]) < '!' || c > 0x8a)) {
            if (c == '\r')
                g_10fa3870++;
            g_10fa3cd8++;
        }
        if (g_10fa3cd8 == g_10fa387c) {
            *token = 0;
            return;
        }
        if (g_10fa3874[g_10fa3cd8] == '/' && g_10fa3874[g_10fa3cd8 + 1] == '/') {
            while (g_10fa3cd8 < g_10fa387c) {
                g_10fa3cd8++;
                if (g_10fa3874[g_10fa3cd8] == '\r')
                    break;
            }
            continue;
        }
        if (g_10fa3874[g_10fa3cd8] == '/' && g_10fa3874[g_10fa3cd8 + 1] == '*') {
            while (g_10fa3cd8 < g_10fa387c) {
                if (g_10fa3874[g_10fa3cd8] == '*' && g_10fa3874[g_10fa3cd8 + 1] == '/') {
                    g_10fa3cd8 += 2;
                    break;
                }
                if (g_10fa3874[g_10fa3cd8] == '\r')
                    g_10fa3870++;
                g_10fa3cd8++;
            }
            continue;
        }
        break;
    }
    if ((g_10fa3874[g_10fa3cd8] == '`') != g_10fa38d0) {
        LG(1, g_10fa38d0 ? "keyword expected, line %d" : "keyword don't expected, line %d", g_10fa3870);
        g_10fa3878++;
    }
    while (g_10fa3874[g_10fa3cd8] > ' ' && g_10fa3874[g_10fa3cd8] <= 0x8a)
        *token++ = g_10fa3874[g_10fa3cd8++];
    *token = 0;
}
