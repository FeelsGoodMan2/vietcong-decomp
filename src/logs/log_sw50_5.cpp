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
    c_LogInteger &AssignCall(const c_LogInteger &o) throw(); // 0x100eebd0
    unit *Reg() const { return reg.m_reg; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); return *this; }
    int IsNegative() const { return (short)reg.m_reg[global_precision - 1] < 0; }
};

class c_LogRng {
public:
    virtual ~c_LogRng() {}
    virtual byte GenerateByte();
    virtual int GenerateBit();
    virtual unsigned long GenerateWord32();
    virtual int M_10044460();
    virtual void GenerateBlock(byte *output, unsigned int size);
};

struct c_A {
    virtual ~c_A() {}
    virtual unsigned int MaxPlaintextLength() = 0;
    virtual unsigned int CipherTextLength() = 0;
};
struct c_C {
    virtual ~c_C() {}
    virtual unsigned int MaxMessageLength() = 0;
    virtual unsigned int SignatureLength() = 0;
};
struct c_Enc : public c_A { virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0; };
struct c_Dec : public c_A { virtual unsigned int Decrypt(const byte *cipher, byte *plain) = 0; };
struct c_Ver : public c_C { virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig) = 0; };
struct c_Sig : public c_C { virtual void Sign(class c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0; };

class c_RSAPub : public c_Enc, public c_Dec, public c_Ver {
public:
    c_LogInteger m_n;           // +0x0c
    c_LogInteger m_e;           // +0x14
    unsigned int m_len;         // +0x1c
    c_RSAPub(const c_LogInteger &n, const c_LogInteger &e); // 0x100ee480

    virtual unsigned int MaxPlaintextLength(); // 0x100ee5b0
    virtual unsigned int CipherTextLength(); // 0x100ee5c0
    virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out);
    virtual unsigned int Decrypt(const byte *cipher, byte *plain);
    virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig);
    virtual unsigned int MaxMessageLength(); // 0x100ee5d0
    virtual unsigned int SignatureLength(); // 0x100eee60
};

class c_InvRSA : public c_RSAPub, public c_Sig {
public:
    c_LogInteger m_d;           // +0x24
    c_LogInteger m_p;           // +0x2c
    c_LogInteger m_q;           // +0x34
    c_LogInteger m_dp;          // +0x3c
    c_LogInteger m_dq;          // +0x44
    c_LogInteger m_u;           // +0x4c
    c_InvRSA(const c_LogInteger &n, const c_LogInteger &e, const c_LogInteger &d, const c_LogInteger &p,
             const c_LogInteger &q, const c_LogInteger &dp, const c_LogInteger &dq, const c_LogInteger &u);
    virtual unsigned int Decrypt(const byte *cipher, byte *plain);
    virtual void Sign(class c_LogRng &rng, const byte *in, unsigned int len, byte *out);
    virtual unsigned int MaxMessageLength(); // 0x100ee5d0
    virtual unsigned int SignatureLength(); // 0x100eee60
};

short mp_compare(const unit *r1, const unit *r2) throw(); // 0x100ebe70

// FUNCTION: LOGS 0x100eeca0
c_InvRSA::c_InvRSA(const c_LogInteger &n, const c_LogInteger &e, const c_LogInteger &d, const c_LogInteger &p,
                   const c_LogInteger &q, const c_LogInteger &dp, const c_LogInteger &dq, const c_LogInteger &u)
    : c_RSAPub(n, e), m_d(c_OutOfLine()), m_p(c_OutOfLine())
{
    m_d = d;
    if (mp_compare(p.Reg(), q.Reg()) < 0) {
        m_p = p;
        m_q = q;
        m_dp = dp;
        m_dq = dq;
    } else {
        m_p = q;
        m_q = p;
        m_dp = dq;
        m_dq = dp;
    }
    m_u.AssignCall(u);
}

// FUNCTION: LOGS 0x100eeea0
// implicit destructor of the class, emitted with the vtable
#if 0
c_InvRSA::~c_InvRSA() {}
#endif
