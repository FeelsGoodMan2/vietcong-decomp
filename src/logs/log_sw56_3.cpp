// logs.dll: prime search with a sieve of small primes.
#include <string.h>

typedef unsigned short unit;

extern short global_precision; // 0x1017f10c
extern unsigned int g_1017f110;
extern unit g_1017f114[];

short mp_compare(const unit *r1, const unit *r2); // 0x100ebe70
unsigned char mp_inc(unit *r); // 0x100ebed0

static inline unsigned char mp_inc_i(unit *r)
{
    short precision = *(int *)&global_precision;
    do {
        if (++(*r))
            return 0;
        r++;
    } while (--precision);
    return 1;
}

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(int n); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

class c_LogInteger {
public:
    s_SecBlock reg;
};

unit LOG_100eb950(const c_LogInteger &dividend, unit divisor); // 0x100eb950
void LOG_100ed240(); // 0x100ed240
bool LOG_100ed870(c_LogInteger *p); // 0x100ed870
bool LOG_100eda90(c_LogInteger *p); // 0x100eda90
bool LOG_100edae0(const c_LogInteger &n, unsigned int count); // 0x100edae0

struct s_PrimeSieve {
    s_SecBlock m_r;
    s_PrimeSieve(const c_LogInteger &p) : m_r((int)g_1017f110)
    {
        for (unsigned int i = 0; i < g_1017f110; i++) {
            unit *r = m_r.m_reg;
            r[i] = LOG_100eb950(p, g_1017f114[i]);
        }
    }
};

// STUB: LOGS 0x100edd70 complete logic; original keeps zero in esi through the increment loops
bool LOG_100edd70(c_LogInteger *p, const c_LogInteger *max, bool blum)
{
    mp_inc_i(p->reg.m_reg);
    if (!(p->reg.m_reg[0] & 1))
        mp_inc_i(p->reg.m_reg);
    if (blum && !(p->reg.m_reg[0] & 2)) {
        mp_inc_i(p->reg.m_reg);
        mp_inc_i(p->reg.m_reg);
    }
    if (mp_compare(p->reg.m_reg, max->reg.m_reg) <= 0) {
        LOG_100ed240();
        s_PrimeSieve sieve(*p);
        do {
            unsigned int i;
            for (i = 0; i < g_1017f110; i++)
                if (!sieve.m_r.m_reg[i])
                    break;
            if (i == g_1017f110) {
                if (LOG_100ed870(p))
                    return true;
                if (LOG_100eda90(p) && LOG_100edae0(*p, 2))
                    return true;
            }
            for (i = 0; i < g_1017f110; i++) {
                sieve.m_r.m_reg[i] += blum ? 4 : 2;
                while (sieve.m_r.m_reg[i] >= g_1017f114[i])
                    sieve.m_r.m_reg[i] -= g_1017f114[i];
            }
            mp_inc(p->reg.m_reg);
            mp_inc_i(p->reg.m_reg);
            if (blum) {
                mp_inc_i(p->reg.m_reg);
                mp_inc_i(p->reg.m_reg);
            }
        } while (mp_compare(p->reg.m_reg, max->reg.m_reg) <= 0);
    }
    return false;
}
