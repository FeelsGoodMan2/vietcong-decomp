// logs.dll: keyword lookup of the COM script compiler.
typedef unsigned long ulong;

extern int g_10fa3870;
extern int g_10fa3878;
extern char g_1017dfe4[80][30];

void LG(ulong lvl, char *fmt, ...); // 0x10138220

// FUNCTION: LOGS 0x100dd6d0
int LOG_100dd6d0(char *token)
{
    if (*token == '`') {
        int i = 0;
        while (1) {
            int n = 0;
            while (1) {
                if (g_1017dfe4[i][n] != token[n + 1])
                    break;
                if (!token[n + 1])
                    return i;
                n++;
                if (n >= 19)
                    return i;
            }
            i++;
            if (i >= 80)
                break;
        }
        LG(1, "'%s', line %d", token, g_10fa3870);
        g_10fa3878++;
    }
    return -1;
}
