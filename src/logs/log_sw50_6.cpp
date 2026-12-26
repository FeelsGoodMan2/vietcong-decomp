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
    s_SecBlock(); // 0x100eb630
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

struct c_OutOfLine {};
struct c_Inline {};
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
    c_LogInteger(c_Inline) : reg(0x80u) {}
    c_LogInteger(const byte *input, unsigned int inputLen, c_OutOfLine) : reg((int)0x80) { Decode(input, inputLen, 0); }
    c_LogInteger(const byte *input, unsigned int inputLen) : reg() { Decode(input, inputLen, 0); }
    c_LogInteger &AssignCall(const c_LogInteger &o) throw(); // 0x100eebd0
    void Decode(const byte *input, unsigned int inputLen, unsigned int sign) throw(); // 0x100eae50
    __forceinline void Encode(byte *output, unsigned int outputLen) const;
    __forceinline void EncodeCall(byte *output, unsigned int outputLen) const;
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
        virtual unsigned int MaxPlaintextLength();
    virtual unsigned int CipherTextLength();
    virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out);
    virtual unsigned int Decrypt(const byte *cipher, byte *plain);
    virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig);
    virtual unsigned int MaxMessageLength();
    virtual unsigned int SignatureLength();
    __forceinline c_LogInteger Apply(const c_LogInteger &x) const;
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
    void SignRaw(byte *in, unsigned int len, byte *out);
    __forceinline c_LogInteger Inverse(const c_LogInteger &x) const;
    virtual unsigned int MaxMessageLength();
    virtual unsigned int SignatureLength();
};

c_LogInteger LOG_100eb9e0(const c_LogInteger &a, const c_LogInteger &e, const c_LogInteger &n); // 0x100eb9e0
c_LogInteger LOG_100ee080(const c_LogInteger &a, const c_LogInteger &dp, const c_LogInteger &dq, const c_LogInteger &p, const c_LogInteger &q, const c_LogInteger &u); // 0x100ee080
void LOG_100ebd20(byte *r1, short n); // 0x100ebd20

__forceinline c_LogInteger c_RSAPub::Apply(const c_LogInteger &x) const
{
    return LOG_100eb9e0(x, m_e, m_n);
}

__forceinline c_LogInteger c_InvRSA::Inverse(const c_LogInteger &x) const
{
    return LOG_100ee080(x, m_dp, m_dq, m_p, m_q, m_u);
}

static __inline void hiloswap(byte *r1, short n)
{
    byte *r2 = &r1[n - 1];
    while (r1 < r2) {
        byte b = *r1;
        *r1++ = *r2;
        *r2-- = b;
    }
}

__forceinline void c_LogInteger::Encode(byte *output, unsigned int outputLen) const
{
    const byte sign = IsNegative() ? 0xff : 0;
    if (outputLen > 0x100) {
        memcpy(output, Reg(), 0x100);
        memset(output + 0x100, sign, outputLen - 0x100);
    } else
        memcpy(output, Reg(), outputLen);
    hiloswap(output, (short)outputLen);
}

__forceinline void c_LogInteger::EncodeCall(byte *output, unsigned int outputLen) const
{
    const byte sign = IsNegative() ? 0xff : 0;
    if (outputLen > 0x100) {
        memcpy(output, Reg(), 0x100);
        memset(output + 0x100, sign, outputLen - 0x100);
    } else
        memcpy(output, Reg(), outputLen);
    LOG_100ebd20(output, (short)outputLen);
}

struct s_SecByteBlock {
    unsigned int m_size;
    byte *m_ptr;
    s_SecByteBlock(unsigned int n) : m_size(n), m_ptr(new byte[n]) {}
    ~s_SecByteBlock() { memset(m_ptr, 0, m_size); delete m_ptr; }
};

// FUNCTION: LOGS 0x100ee720
void c_RSAPub::Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out)
{
    s_SecByteBlock pkcs(m_len);
    pkcs.m_ptr[0] = 0;
    pkcs.m_ptr[1] = 2;
    unsigned int i;
    for (i = 2; i < m_len - len - 1; i++) {
        do {
            pkcs.m_ptr[i] = rng.GenerateByte();
        } while (!pkcs.m_ptr[i]);
    }
    pkcs.m_ptr[i++] = 0;
    memcpy(pkcs.m_ptr + i, in, len);
    c_LogInteger y((c_Inline()));
    {
        c_LogInteger x(pkcs.m_ptr, m_len, c_OutOfLine());
        y = LOG_100eb9e0(x, m_e, m_n);
    }
    y.Encode(out, m_len);
}

// STUB: LOGS 0x100ee970 complete logic; original destroys the two temporaries with calls to 0x100f0b30, ours inline
unsigned int c_RSAPub::Decrypt(const byte *cipher, byte *plain)
{
    c_LogInteger x;
    {
        c_LogInteger y(cipher, m_len);
        x.AssignCall(Apply(y));
    }
    s_SecByteBlock pkcs(m_len);
    x.EncodeCall(pkcs.m_ptr, m_len);
    if (pkcs.m_ptr[0] != 0 || pkcs.m_ptr[1] != 1)
        return 0;
    unsigned int i = 2;
    while (i < m_len - 1 && pkcs.m_ptr[i] == 0xff)
        i++;
    if (pkcs.m_ptr[i++] != 0)
        return 0;
    unsigned int outLen = m_len - i;
    if (outLen > MaxPlaintextLength())
        return 0;
    memcpy(plain, pkcs.m_ptr + i, outLen);
    return outLen;
}

// STUB: LOGS 0x100eff70 complete logic; original destroys the two temporaries with calls to 0x100f0b30, ours inline
unsigned int c_InvRSA::Decrypt(const byte *cipher, byte *plain)
{
    c_LogInteger x((c_OutOfLine()));
    {
        c_LogInteger y(cipher, m_len);
        x.AssignCall(Inverse(y));
    }
    s_SecByteBlock pkcs(m_len);
    x.EncodeCall(pkcs.m_ptr, m_len);
    if (pkcs.m_ptr[0] != 0 || pkcs.m_ptr[1] != 2)
        return 0;
    unsigned int i = 2;
    while (i < m_len - 1 && pkcs.m_ptr[i] != 0)
        i++;
    i++;
    if (i >= m_len)
        return 0;
    unsigned int outLen = m_len - i;
    if (outLen > MaxPlaintextLength())
        return 0;
    memcpy(plain, pkcs.m_ptr + i, outLen);
    return outLen;
}

// FUNCTION: LOGS 0x100efd20
void c_InvRSA::SignRaw(byte *in, unsigned int len, byte *out)
{
    s_SecByteBlock pkcs(m_len);
    pkcs.m_ptr[0] = 0;
    pkcs.m_ptr[1] = 1;
    unsigned int i;
    for (i = 2; i < m_len - len - 1; i++)
        pkcs.m_ptr[i] = 0xff;
    pkcs.m_ptr[i++] = 0;
    memcpy(pkcs.m_ptr + i, in, len);
    c_LogInteger y((c_Inline()));
    {
        c_LogInteger x(pkcs.m_ptr, m_len, c_OutOfLine());
        y = LOG_100ee080(x, m_dp, m_dq, m_p, m_q, m_u);
    }
    y.Encode(out, m_len);
}

// FUNCTION: LOGS 0x100eebf0
bool c_RSAPub::Verify(const byte *message, unsigned int messageLen, const byte *sig)
{
    s_SecByteBlock decrypted(MaxMessageLength());
    unsigned int n = c_RSAPub::Decrypt(sig, decrypted.m_ptr);
    return n == messageLen && memcmp(message, decrypted.m_ptr, n) == 0;
}
