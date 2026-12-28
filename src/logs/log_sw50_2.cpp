#include <string.h>

typedef unsigned short unit;
typedef unsigned char byte;

extern short global_precision; // 0x1017f10c

int mp_modexp(unit *expout, unit *expin, const unit *exponent, const unit *modulus); // 0x100ece70
int mp_udiv(unit *remainder, unit *quotient, unit *dividend, unit *divisor); // 0x100ebf70
unsigned short mp_shortdiv(unit *quotient, unit *dividend, unit divisor); // 0x100ec430
unsigned char mp_addc(unit *r1, const unit *r2, unsigned char carry); // 0x100ebd50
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

static inline void mp_neg(unit *r)
{
    short precision = *(int *)&global_precision;
    mp_dec(r);
    do {
        *r = ~(*r);
        r++;
    } while (--precision);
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

static inline unsigned char mp_addc_i(unit *r1, const unit *r2, unsigned char carry)
{
    unit x;
    short precision = *(int *)&global_precision;
    while (precision--) {
        if (carry) {
            x = *r1 + *r2 + 1;
            carry = (*r2 >= (unit)(~*r1));
        } else {
            x = *r1 + *r2;
            carry = (x < *r1);
        }
        r2++;
        *r1++ = x;
    }
    return carry;
}

static inline unsigned char mp_subb_i(unit *r1, const unit *r2, unsigned char borrow)
{
    unit x;
    short precision;
    precision = *(int *)&global_precision;
    while (precision--) {
        if (borrow) {
            x = *r1 - *r2 - 1;
            borrow = (*r1 <= *r2);
        } else {
            x = *r1 - *r2;
            borrow = (*r1 < *r2);
        }
        r2++;
        *r1++ = x;
    }
    return borrow;
}

static __forceinline short significance(const unit *r)
{
    short precision = *(int *)&global_precision;
    r += precision - 1;
    do {
        if (*r--)
            return precision;
    } while (--precision);
    return precision;
}

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(unsigned int n) : m_size(n), m_reg(new unit[n]) {}
    s_SecBlock(int n); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger(); // 0x100eb630
    c_LogInteger(const c_LogInteger &o) : reg((int)0x80) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); }
    c_LogInteger(const c_LogInteger &o, int) : reg((int)0x80) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); }
    unit *Reg() const { return reg.m_reg; }
    int operator!() const { return !reg.m_reg[0] && significance(reg.m_reg) <= 1; }
    int IsNegative() const { return (short)reg.m_reg[(short)*(int *)&global_precision - 1] < 0; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); return *this; }
    c_LogInteger &operator<<=(unsigned int n); // 0x100eb2a0
};

struct c_DivideByZero {};

c_LogInteger LOG_100eb840(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb840

// FUNCTION: LOGS 0x100ed2c0
c_LogInteger LOG_100ed2c0(const c_LogInteger &a, const c_LogInteger &n)
{
    c_LogInteger g[3] = { n, a };
    unsigned int i = 1;
    while (!!g[i]) {
        g[i == 2 ? 0 : i + 1] = LOG_100eb840(g[i == 0 ? 2 : i - 1], g[i]);
        i = i == 2 ? 0 : i + 1;
    }
    return g[i == 0 ? 2 : i - 1];
}

static __forceinline int LOG_IsNegative(const c_LogInteger &v)
{
    short precision = *(int *)&global_precision;
    return (short)v.Reg()[precision - 1] < 0;
}

// STUB: LOGS 0x100ebaa0 complete logic; register allocation of the precision counter in the inlined negations
void LOG_100ebaa0(c_LogInteger &remainder, c_LogInteger &quotient,
                  const c_LogInteger &dividend, const c_LogInteger &divisor,
                  int isSigned)
{
    int err;
    if (isSigned == 1) {
        unsigned char neg = 0;
        c_LogInteger x;
        x = dividend;
        c_LogInteger y;
        y = divisor;
        if (LOG_IsNegative(dividend)) {
            mp_neg(x.Reg());
            neg = 1;
        }
        if (LOG_IsNegative(divisor)) {
            mp_neg(y.Reg());
            neg = !neg;
        }
        err = mp_udiv(remainder.Reg(), quotient.Reg(), x.Reg(), y.Reg());
        if (neg) {
            mp_neg(quotient.Reg());
            if (!!remainder) {
                mp_dec_i(quotient.Reg());
                mp_neg(remainder.Reg());
                mp_addc(remainder.Reg(), y.Reg(), 0);
            }
        }
    } else {
        err = mp_udiv(remainder.Reg(), quotient.Reg(),
                      dividend.Reg(), divisor.Reg());
    }
    if (err < 0)
        throw c_DivideByZero();
}
