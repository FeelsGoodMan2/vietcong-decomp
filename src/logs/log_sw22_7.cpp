// logs.dll: helpers around the PGP multiprecision library (src/logs/mpilib).
typedef unsigned short unit;
typedef unsigned char byte;

#define MAX_PRIMES 3511

extern unsigned int g_1017f110;
extern unit g_1017f114[MAX_PRIMES];

unit LOG_100eb950(unit *dividend, unit divisor); // 0x100eb950

// FUNCTION: LOGS 0x100ebd20
void LOG_100ebd20(byte *r1, short n)
{
    byte *r2 = &r1[n - 1];
    while (r1 < r2) {
        byte b = *r1;
        *r1++ = *r2;
        *r2-- = b;
    }
}

// FUNCTION: LOGS 0x100ed240
void LOG_100ed240()
{
    unsigned int p = g_1017f114[g_1017f110 - 1];
    while (g_1017f110 < MAX_PRIMES) {
        int j;
        do {
            p += 2;
            for (j = 1; j < 54; j++)
                if (p % (unsigned int)g_1017f114[j] == 0)
                    break;
        } while (j != 54);
        g_1017f114[g_1017f110++] = p;
    }
    g_1017f110 = MAX_PRIMES;
}

// FUNCTION: LOGS 0x100eda90
bool LOG_100eda90(unit *p)
{
    for (unsigned int i = 0; i < g_1017f110; i++)
        if (LOG_100eb950(p, g_1017f114[i]) == 0)
            return 0;
    return 1;
}
