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
    c_LogInteger(); // 0x100eb630
    c_LogInteger(const c_LogInteger &o); // 0x100eb110
    c_LogInteger(c_OutOfLine) : reg((int)0x80) {}
    unit *Reg() const { return reg.m_reg; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); return *this; }
    int IsNegative() const { return (short)reg.m_reg[global_precision - 1] < 0; }
    __forceinline c_LogInteger(unsigned long value) : reg((int)0x80) {
        unit *r = reg.m_reg;
        memset(r, 0, global_precision * sizeof(unit));
        for (unsigned int i = 0; i < 32; i += 16)
            *r++ = (unit)(value >> i);
    }
    int BitCount() const;
    void Randomize(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max);
    void Decode(const byte *input, unsigned int inputLen, unsigned int sign); // 0x100eae50
};

extern unit g_1017f114[];

class c_LogRng {
public:
    virtual ~c_LogRng();
    virtual byte GenerateByte();
    virtual int GenerateBit();
    virtual unsigned long GenerateWord32();
    virtual int M_10044460();
    virtual void GenerateBlock(byte *output, unsigned int size); // +0x14
};

c_LogInteger LOG_100eb9e0(const c_LogInteger &a, const c_LogInteger &e, const c_LogInteger &n); // 0x100eb9e0
c_LogInteger LOG_100eb150(c_LogInteger a, const c_LogInteger &b); // 0x100eb150
c_LogInteger LOG_100ee2e0(c_LogInteger a, const c_LogInteger &b); // 0x100ee2e0
c_LogInteger LOG_100eb360(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb360
c_LogInteger LOG_100eb840(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb840

#define make_msbptr_(r, precision) ((r) += (precision) - 1)
#define normalize_(r, precision) \
    { precision = global_precision; make_msbptr_(r, precision); do { if (*r--) break; } while (--precision); }
#define init_bitsniffer_(r, bitmask, prec, bits) \
    { normalize_(r, prec); if (!prec) return 0; bits = prec << 4; r = base; make_msbptr_(r, prec); \
      bitmask = 0x8000; while (!(*r & bitmask)) { bitmask >>= 1; --bits; } }

static __forceinline int CountBits(const unit *base)
{
    int bits;
    short prec;
    unit bitmask;
    const unit *r = base;
    init_bitsniffer_(r, bitmask, prec, bits);
    return bits;
}

static __inline short mp_compare_i(const unit *r1, const unit *r2)
{
    short precision = global_precision;
    r1 += precision - 1;
    r2 += precision - 1;
    do {
        if (*r1 < *r2)
            return -1;
        if (*r1-- > *r2--)
            return 1;
    } while (--precision);
    return 0;
}

struct s_SecByteBlock {
    unsigned int m_size;
    byte *m_ptr;
    s_SecByteBlock(unsigned int n) : m_size(n), m_ptr(new byte[n]) {}
    ~s_SecByteBlock() { memset(m_ptr, 0, m_size); delete m_ptr; }
};

// FUNCTION: LOGS 0x100eaf00
void c_LogInteger::Randomize(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max)
{
    c_LogInteger range = LOG_100eb150(*max, *min);
    const unsigned int nbits = CountBits(range.reg.m_reg);
    const unsigned int nbytes = nbits / 8 + 1;
    const byte mask = (byte)((1 << (nbits % 8)) - 1);
    do {
        s_SecByteBlock buf(nbytes);
        rng->GenerateBlock(buf.m_ptr, nbytes);
        buf.m_ptr[0] &= mask;
        Decode(buf.m_ptr, nbytes, 0);
    } while (mp_compare_i(Reg(), range.Reg()) > 0);
    mp_addc_i(Reg(), min->Reg(), 0);
}

static __forceinline int IntegerDiffers(const c_LogInteger &a, const c_LogInteger &b)
{
    return memcmp(a.reg.m_reg, b.reg.m_reg, 0x80 * sizeof(unit)) != 0;
}

// FUNCTION: LOGS 0x100edae0
bool LOG_100edae0(const c_LogInteger &n, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++) {
        int differs;
        {
            c_LogInteger one(1UL);
            c_LogInteger one2(1UL);
            c_LogInteger b((unsigned long)g_1017f114[i]);
            differs = IntegerDiffers(LOG_100eb9e0(b, LOG_100eb150(n, one2), n), one);
        }
        if (differs)
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x100ee080
c_LogInteger LOG_100ee080(const c_LogInteger &a, const c_LogInteger &dp, const c_LogInteger &dq, const c_LogInteger &p, const c_LogInteger &q, const c_LogInteger &u)
{
    c_LogInteger p2 = LOG_100eb9e0(LOG_100eb840(a, p), dp, p);
    c_LogInteger d = LOG_100eb150(LOG_100eb9e0(LOG_100eb840(a, q), dq, q), p2);
    if (d.IsNegative())
        mp_addc(d.Reg(), q.Reg(), 0);
    return LOG_100ee2e0(p2, LOG_100eb360(p, LOG_100eb840(LOG_100eb360(u, d), q)));
}
