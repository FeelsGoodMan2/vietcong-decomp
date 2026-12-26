// logs.dll: scalar deleting destructors, getters and the small virtuals of the Crypto++ classes.
#include <stdlib.h>

typedef unsigned short unit;
typedef unsigned char byte;

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
};
class c_LogInteger {
public:
    s_SecBlock reg;
};

class c_LogRng {
public:
    virtual ~c_LogRng() {}
    void *M_10044480(unsigned int flags);
};

struct c_A {
    virtual ~c_A() {}
    virtual unsigned int MaxPlaintextLength() = 0;
    virtual unsigned int CipherTextLength() = 0;
    void *M_100ee610(unsigned int flags);
    void *M_100ee700(unsigned int flags);
};
struct c_C {
    virtual ~c_C() {}
    virtual unsigned int MaxMessageLength() = 0;
    virtual unsigned int SignatureLength() = 0;
    void *M_100ee630(unsigned int flags);
    void *M_100ef050(unsigned int flags);
};
struct c_Enc : public c_A { virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0; };
struct c_Dec : public c_A { virtual unsigned int Decrypt(const byte *cipher, byte *plain) = 0; };
struct c_Ver : public c_C { virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig) = 0; };

class c_RSAPub : public c_Enc, public c_Dec, public c_Ver {
public:
    c_LogInteger m_n;           // +0x0c
    c_LogInteger m_e;           // +0x14
    unsigned int m_len;         // +0x1c

    virtual unsigned int MaxPlaintextLength(); // 0x100ee5b0
    virtual unsigned int CipherTextLength();
    virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out);
    virtual unsigned int Decrypt(const byte *cipher, byte *plain);
    virtual bool Verify(const byte *message, unsigned int messageLen, const byte *sig);
    virtual unsigned int MaxMessageLength(); // 0x100ee5d0
    virtual unsigned int SignatureLength();
};

// FUNCTION: LOGS 0x100ee5c0
unsigned int c_RSAPub::CipherTextLength()
{
    return m_len;
}

// FUNCTION: LOGS 0x100eee60
unsigned int c_RSAPub::SignatureLength()
{
    return m_len;
}

// adjustor thunks the compiler emits with the vtables of c_RSAPub and c_InvRSA
// FUNCTION: LOGS 0x100f0bb0
#if 0
unsigned int c_RSAPub::MaxPlaintextLength() {}
#endif

// FUNCTION: LOGS 0x100f0bc0
#if 0
unsigned int c_RSAPub::CipherTextLength() {}
#endif

// FUNCTION: LOGS 0x100f0c10
#if 0
unsigned int c_InvRSA::MaxMessageLength() {}
#endif

// scalar deleting destructors, written out: the compiler's own ones cannot be annotated

// FUNCTION: LOGS 0x10044480
void *c_LogRng::M_10044480(unsigned int flags)
{
    this->c_LogRng::~c_LogRng();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x100ee610
void *c_A::M_100ee610(unsigned int flags)
{
    this->c_A::~c_A();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x100ee630
void *c_C::M_100ee630(unsigned int flags)
{
    this->c_C::~c_C();
    if (flags & 1)
        operator delete(this);
    return this;
}

struct c_Dtor100ee650 {
    ~c_Dtor100ee650(); // 0x100ee650
    void *M_100ee5e0(unsigned int flags);
};
struct c_Dtor100eeea0 {
    ~c_Dtor100eeea0(); // 0x100eeea0
    void *M_100eee70(unsigned int flags);
};
class c_PHS_obj {
public:
    ~c_PHS_obj(); // 0x100aa660
    void *M_100b9a90(unsigned int flags);
};

// FUNCTION: LOGS 0x100ee5e0
void *c_Dtor100ee650::M_100ee5e0(unsigned int flags)
{
    this->c_Dtor100ee650::~c_Dtor100ee650();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x100eee70
void *c_Dtor100eeea0::M_100eee70(unsigned int flags)
{
    this->c_Dtor100eeea0::~c_Dtor100eeea0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x100b9a90
void *c_PHS_obj::M_100b9a90(unsigned int flags)
{
    this->c_PHS_obj::~c_PHS_obj();
    if (flags & 1)
        operator delete(this);
    return this;
}

struct c_LogTemp {
    unsigned int m_size;
    unit *m_reg;                // +0x04
    unit *GetReg() const;
};

// FUNCTION: LOGS 0x100f0b60
unit *c_LogTemp::GetReg() const
{
    return m_reg;
}

class c_RecvQueue {
public:
    int _00[7];
    int m_1c;                   // +0x1c
    int _20[11];
    int m_4c;                   // +0x4c
    void M_101262d0();
    int M_10126880();
};

// FUNCTION: LOGS 0x101262d0
void c_RecvQueue::M_101262d0()
{
    m_4c++;
}

// FUNCTION: LOGS 0x10126880
int c_RecvQueue::M_10126880()
{
    return m_1c;
}

// without inlining, so that the out of line copies of the two inline destructors are emitted
#pragma inline_depth(0)

// FUNCTION: LOGS 0x100ee600
#if 0
c_A::~c_A() {}
#endif

// FUNCTION: LOGS 0x100eee90
#if 0
c_C::~c_C() {}
#endif

// FUNCTION: LOGS 0x100ee700
void *c_A::M_100ee700(unsigned int flags)
{
    this->c_A::~c_A();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x100ef050
void *c_C::M_100ef050(unsigned int flags)
{
    this->c_C::~c_C();
    if (flags & 1)
        operator delete(this);
    return this;
}
