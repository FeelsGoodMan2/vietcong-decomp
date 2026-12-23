// logs.dll: big number multiplication with sign handling.
#include <string.h>

typedef unsigned short unit;

extern short global_precision; // 0x1017f10c

int mp_mult(unit *prod, unit *multiplicand, unit *multiplier); // 0x100ec530
unsigned char mp_dec(unit *r); // 0x100ebf00

static inline unsigned char mp_dec_i(unit *r)
{
    short precision = *(int *)&global_precision;
    do {
        if ((short)(--(*r)) != (short)-1)
            return 0;
        r++;
    } while (--precision);
    return 1;
}

static inline void mp_neg_i(unit *r)
{
    short precision = *(int *)&global_precision;
    mp_dec_i(r);
    do {
        *r = ~(*r);
        r++;
    } while (--precision);
}

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(); // 0x100eb630
    s_SecBlock(int n); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

struct c_CopyA {};
struct c_CopyB {};

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger() {}
    c_LogInteger(const c_LogInteger &o); // 0x100eb110
    c_LogInteger(const c_LogInteger &o, c_CopyA) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); }
    c_LogInteger(const c_LogInteger &o, c_CopyB) : reg((int)0x80) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); }
    unit *Reg() const { return reg.m_reg; }
    unit *GetReg() const; // 0x100f0b60
    int IsNegative() const { return (short)reg.m_reg[global_precision - 1] < 0; }
};

c_LogInteger LOG_100eb650(c_LogInteger a); // 0x100eb650

// the same function seen with a result whose destructor is not inlined
struct c_LogTemp {
    unsigned int m_size;
    unit *m_reg;
    ~c_LogTemp(); // 0x100f0b30
    unit *GetReg() const; // 0x100f0b60
};
c_LogTemp LOG_100eb650x(c_LogInteger a); // 0x100eb650

// STUB: LOGS 0x100eb360 complete logic; eax/ecx/edx register choice only
c_LogInteger LOG_100eb360(const c_LogInteger &a, const c_LogInteger &b)
{
    c_LogInteger r;
    if (a.IsNegative()) {
        if (b.IsNegative()) {
            mp_mult(r.GetReg(), LOG_100eb650x(a).GetReg(), LOG_100eb650x(c_LogInteger(b, c_CopyA())).m_reg);
        } else {
            mp_mult(r.GetReg(), LOG_100eb650(a).GetReg(), b.Reg());
            mp_neg_i(r.Reg());
        }
    } else if (b.IsNegative()) {
        mp_mult(r.Reg(), a.Reg(), LOG_100eb650(c_LogInteger(b, c_CopyB())).Reg());
        mp_neg_i(r.Reg());
    } else {
        mp_mult(r.Reg(), a.Reg(), b.Reg());
    }
    return r;
}
