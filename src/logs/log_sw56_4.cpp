// logs.dll: modular inverse (extended Euclid on the big number class).
#include <string.h>

typedef unsigned short unit;

extern short global_precision; // 0x1017f10c

short significance(const unit *r); // 0x100ebf30
unsigned char mp_addc(unit *r1, const unit *r2, unsigned char carry); // 0x100ebd50

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(); // 0x100eb630
    s_SecBlock(int n); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

struct c_LogTemp {
    unsigned int m_size;
    unit *m_reg;
    c_LogTemp(); // 0x100eb630
    ~c_LogTemp(); // 0x100f0b30
};

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger() {}
    c_LogInteger(const c_LogInteger &o) : reg((int)0x80) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); }
    c_LogInteger(unsigned long value)
    {
        unit *r = reg.m_reg;
        memset(r, 0, global_precision * sizeof(unit));
        for (unsigned int i = 0; i < 32; i += 16)
            *r++ = (unit)(value >> i);
    }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); return *this; }
    c_LogInteger &operator=(const c_LogTemp &o) { unit *s = o.m_reg; memcpy(reg.m_reg, s, 0x80 * sizeof(unit)); return *this; }
    int IsNegative() const { return (short)reg.m_reg[global_precision - 1] < 0; }
    int IsNonZero() const { return reg.m_reg[0] != 0 || significance(reg.m_reg) > 1; }
};

// the same class seen where its destructor and default constructor are not inlined
c_LogTemp LOG_100eb150(c_LogInteger a, const c_LogTemp &b); // 0x100eb150
c_LogTemp LOG_100eb360(const c_LogInteger &a, const c_LogTemp &b); // 0x100eb360
void LOG_100ebaa0(c_LogInteger &remainder, c_LogInteger &quotient, const c_LogInteger &dividend, const c_LogInteger &divisor, int isSigned); // 0x100ebaa0

// STUB: LOGS 0x100ed4c0 complete logic; register choice and one operand load order
c_LogInteger LOG_100ed4c0(const c_LogInteger &a, const c_LogInteger &m)
{
    c_LogInteger g[3] = { m, a };
    c_LogInteger v[3] = { 0UL, 1UL };
    c_LogTemp y;
    unsigned int i;
    for (i = 1; g[i].IsNonZero(); i = i == 2 ? 0 : i + 1) {
        LOG_100ebaa0(g[i == 2 ? 0 : i + 1], *(c_LogInteger *)&y, g[i == 0 ? 2 : i - 1], g[i], 1);
        v[i == 2 ? 0 : i + 1] = LOG_100eb150(v[i == 0 ? 2 : i - 1], LOG_100eb360(v[i], y));
    }
    unsigned int k = i == 0 ? 2 : i - 1;
    if (v[k].IsNegative())
        mp_addc(v[i == 0 ? 2 : i - 1].reg.m_reg, m.reg.m_reg, 0);
    return v[i == 0 ? 2 : i - 1];
}
