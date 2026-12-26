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

struct c_OutOfLine {};
class c_LogRng;

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger() : reg((int)0x80) {}
    c_LogInteger(const c_LogInteger &o) : reg((int)0x80) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); }
    c_LogInteger(c_OutOfLine) : reg((int)0x80) {}
    unit *Reg() const { return reg.m_reg; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); return *this; }
    int IsNegative() const { return (short)reg.m_reg[global_precision - 1] < 0; }
    c_LogInteger(unsigned long value); // 0x100eadf0
};

#include <stdlib.h>
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

class c_LogRng {
public:
    virtual ~c_LogRng() {}
    virtual byte GenerateByte() = 0;
    virtual int GenerateBit(); // 0x100f01e0
    virtual unsigned long GenerateWord32(unsigned long lo, unsigned long hi); // 0x100f0240
    virtual int M_10044460(unsigned short a, unsigned short b); // 0x10044460
    virtual void GenerateBlock(byte *output, unsigned int size); // 0x100f0210
};

class c_CRPT_Random : public c_LogRng {
public:
    virtual byte GenerateByte();
};

class c_InvRSA {
public:
    int _00[0x54 / 4];
    c_InvRSA(c_LogRng &rng, unsigned int keybits, c_LogInteger e); // 0x100ef070
};

class c_CRPT_Key {
public:
    void *m_0;                  // +0x00
    c_InvRSA *m_4;              // +0x04
    int Generate();
};

// FUNCTION: LOGS 0x100442e0
int c_CRPT_Key::Generate()
{
    c_CRPT_Random rng;
    c_LogInteger e;
    srand(timeGetTime());
    {
        c_LogInteger t(123456789UL);
        e = t;
    }
    m_4 = new c_InvRSA(rng, 0x400, e);
    if (m_4)
        return 1;
    return 0;
}
