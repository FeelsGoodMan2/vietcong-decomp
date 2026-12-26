// logs.dll: RSA key generation (Crypto++ 1.x InvertibleRSAFunction).
#include <string.h>

typedef unsigned short unit;
typedef unsigned char byte;

extern short global_precision; // 0x1017f10c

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
    s_SecBlock(); // 0x100eb630
    s_SecBlock(int n); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

struct c_Digits {};
class c_LogRng;

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger() {}
    c_LogInteger(const c_LogInteger &o); // 0x100eb110
    c_LogInteger(unsigned long value); // 0x100eadf0
    __forceinline c_LogInteger(unsigned long value, c_Digits) : reg((int)0x80) { Set(value); }
    __forceinline c_LogInteger(unsigned long value, int)
    {
        Set(value);
    }
    c_LogInteger(c_LogRng &rng, const c_LogInteger &min, const c_LogInteger &max, unsigned int type)
    {
        Generate(&rng, &min, &max, type);
    }
    __forceinline void Set(unsigned long value)
    {
        unit *r = reg.m_reg;
        memset(r, 0, global_precision * sizeof(unit));
        for (unsigned int i = 0; i < 32; i += 16)
            *r++ = (unit)(value >> i);
    }
    void Generate(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max, unsigned int type); // 0x100eb240
    int BitCount() const; // 0x100efc80
    unit *Reg() const { return reg.m_reg; }
    c_LogInteger &operator=(const c_LogInteger &o) { memcpy(Reg(), o.Reg(), 0x80 * sizeof(unit)); return *this; }
};

short mp_compare(const unit *r1, const unit *r2); // 0x100ebe70
int countbits(const unit *r); // 0x100ece00
c_LogInteger LOG_100eb150(c_LogInteger a, const c_LogInteger &b); // 0x100eb150
c_LogInteger LOG_100eb360(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb360
c_LogInteger LOG_100eb730(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb730
c_LogInteger LOG_100eb840(const c_LogInteger &a, const c_LogInteger &b); // 0x100eb840
c_LogInteger LOG_100ed2c0(const c_LogInteger &a, const c_LogInteger &b); // 0x100ed2c0
c_LogInteger LOG_100ed4c0(const c_LogInteger &a, const c_LogInteger &m); // 0x100ed4c0
c_LogInteger LOG_100ee2e0(c_LogInteger a, const c_LogInteger &b); // 0x100ee2e0
c_LogInteger LOG_100ee3d0(c_LogInteger a, unsigned int n); // 0x100ee3d0

class c_LogRng {
public:
    virtual ~c_LogRng() {}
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
struct c_Enc : public c_A {
    c_Enc(); // 0x100efcf0
    virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0;
};
struct c_Dec : public c_A {
    c_Dec(); // 0x100efd00
    virtual unsigned int Decrypt(const byte *cipher, byte *plain) = 0;
};
struct c_Ver : public c_C {
    c_Ver(); // 0x100efd10
    virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig) = 0;
};
struct c_Sig : public c_C { virtual void Sign(class c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0; };

class c_RSAPub : public c_Enc, public c_Dec, public c_Ver {
public:
    c_LogInteger m_n;           // +0x0c
    c_LogInteger m_e;           // +0x14
    unsigned int m_len;         // +0x1c
    c_RSAPub() {}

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
    c_InvRSA(c_LogRng &rng, int keybits, c_LogInteger e);
    virtual unsigned int Decrypt(const byte *cipher, byte *plain);
    virtual void Sign(class c_LogRng &rng, const byte *in, unsigned int len, byte *out);
    virtual unsigned int MaxMessageLength(); // 0x100ee5d0
    virtual unsigned int SignatureLength(); // 0x100eee60
};

// STUB: LOGS 0x100ef070 complete logic; inline or called destructors of the temporaries differ
c_InvRSA::c_InvRSA(c_LogRng &rng, int keybits, c_LogInteger e)
{
    int half = keybits / 2;
    m_p = c_LogInteger(rng, LOG_100ee3d0(c_LogInteger(1UL), half - 1), LOG_100ee3d0(c_LogInteger(1UL), half), 2);
    c_LogInteger minQ = LOG_100ee2e0(LOG_100eb730(LOG_100ee3d0(c_LogInteger(1UL), keybits - 1), m_p), c_LogInteger(1UL, 0));
    c_LogInteger maxQ = LOG_100eb730(LOG_100ee3d0(c_LogInteger(1UL), keybits), m_p);
    for (;;) {
        c_LogInteger q(rng, minQ, maxQ, 2);
        if (mp_compare(m_p.Reg(), q.Reg()) > 0) {
            bool ok = countbits(m_p.Reg()) - LOG_100eb150(m_p, q).BitCount() < 7;
            if (ok) {
                m_q = m_p;
                m_p = q;
                break;
            }
        }
        if (mp_compare(m_p.Reg(), q.Reg()) < 0) {
            bool ok = countbits(q.Reg()) - LOG_100eb150(q, m_p).BitCount() < 7;
            if (ok) {
                m_q = q;
                break;
            }
        }
    }
    c_LogInteger phi = LOG_100eb360(LOG_100eb150(m_p, c_LogInteger(1UL, 0)), LOG_100eb150(m_q, c_LogInteger(1UL, 0)));
    m_e = e;
    while (memcmp(LOG_100ed2c0(m_e, phi).Reg(), c_LogInteger(1UL, c_Digits()).Reg(), 0x80 * sizeof(unit)) != 0) {
        mp_inc_i(m_e.Reg());
        mp_inc_i(m_e.Reg());
    }
    m_d = LOG_100ed4c0(m_e, LOG_100eb730(phi,
        LOG_100ed2c0(LOG_100eb150(m_p, c_LogInteger(1UL, c_Digits())), LOG_100eb150(m_q, c_LogInteger(1UL, c_Digits())))));
    m_dp = LOG_100eb840(m_d, LOG_100eb150(m_p, c_LogInteger(1UL, c_Digits())));
    m_dq = LOG_100eb840(m_d, LOG_100eb150(m_q, c_LogInteger(1UL, c_Digits())));
    m_u = LOG_100ed4c0(m_p, m_q);
    m_n = LOG_100eb360(m_p, m_q);
    m_len = (countbits(m_n.Reg()) + 7) >> 3;
}
