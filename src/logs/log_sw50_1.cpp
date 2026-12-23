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
    short precision = global_precision;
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
    c_LogInteger() : reg(0x80u) {}
    c_LogInteger(const c_LogInteger &o) : reg(0x80u) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); }
    c_LogInteger(const c_LogInteger &o, int) : reg((int)0x80) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); }
    unit *Reg() const { return reg.m_reg; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit)); return *this; }
    c_LogInteger &operator<<=(unsigned int n); // 0x100eb2a0
};

void LOG_100ebaa0(c_LogInteger &remainder, c_LogInteger &quotient, const c_LogInteger &dividend, const c_LogInteger &divisor, int isSigned); // 0x100ebaa0

// FUNCTION: LOGS 0x100eb950
unit LOG_100eb950(const c_LogInteger &dividend, unit divisor)
{
    c_LogInteger q;
    return mp_shortdiv(q.Reg(), dividend.Reg(), divisor);
}

// FUNCTION: LOGS 0x100ee3d0
c_LogInteger LOG_100ee3d0(c_LogInteger a, unsigned int n)
{
    return a <<= n;
}

// FUNCTION: LOGS 0x100eb9e0
c_LogInteger LOG_100eb9e0(const c_LogInteger &a, const c_LogInteger &e, const c_LogInteger &n)
{
    c_LogInteger r;
    mp_modexp(r.Reg(), a.Reg(), e.Reg(), n.Reg());
    return r;
}

// FUNCTION: LOGS 0x100eb650
c_LogInteger LOG_100eb650(c_LogInteger a)
{
    mp_neg_i(a.Reg());
    return a;
}

// FUNCTION: LOGS 0x100ee2e0
c_LogInteger LOG_100ee2e0(c_LogInteger a, const c_LogInteger &b)
{
    mp_addc_i(a.Reg(), b.Reg(), 0);
    return a;
}

// FUNCTION: LOGS 0x100eb150
c_LogInteger LOG_100eb150(c_LogInteger a, const c_LogInteger &b)
{
    mp_subb_i(a.Reg(), b.Reg(), 0);
    return a;
}

// FUNCTION: LOGS 0x100eb730
c_LogInteger LOG_100eb730(const c_LogInteger &a, const c_LogInteger &b)
{
    c_LogInteger r, q;
    LOG_100ebaa0(r, q, a, b, 1);
    return c_LogInteger(q, 0);
}

// FUNCTION: LOGS 0x100eb840
c_LogInteger LOG_100eb840(const c_LogInteger &a, const c_LogInteger &b)
{
    c_LogInteger r, q;
    LOG_100ebaa0(r, q, a, b, 1);
    return c_LogInteger(r, 0);
}
