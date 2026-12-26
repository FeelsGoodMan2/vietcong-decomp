// logs.dll: small classes around 0x100f0000: Crypto++ random generator and block helpers, name table.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned char byte;
typedef unsigned long word32;

class c_RandomNumberGenerator {
public:
    virtual ~c_RandomNumberGenerator();
    virtual byte GenerateByte() = 0;    // +0x04
    int GenerateBit();
    void GenerateBlock(byte *output, unsigned int size);
    word32 GenerateWord32(word32 min, word32 max);
};

static inline int BytePrecision(unsigned long value)
{
    int i;
    for (i = 4; i; --i)
        if (value >> (i - 1) * 8)
            break;
    return i;
}

static inline int BitPrecision(unsigned long value)
{
    int i;
    for (i = 32; i; --i)
        if (value >> (i - 1))
            break;
    return i;
}

static inline word32 Crop(word32 value, int bits)
{
    return value & ((1 << bits) - 1);
}

// FUNCTION: LOGS 0x100f01e0
int c_RandomNumberGenerator::GenerateBit()
{
    int n = 0;
    for (unsigned long v = GenerateByte(); v; v &= v - 1)
        n++;
    return n % 2;
}

// FUNCTION: LOGS 0x100f0210
void c_RandomNumberGenerator::GenerateBlock(byte *output, unsigned int size)
{
    while (size--)
        *output++ = GenerateByte();
}

// STUB: LOGS 0x100f0240 register allocation: range in eax instead of ebp
word32 c_RandomNumberGenerator::GenerateWord32(word32 lo, word32 hi)
{
    const word32 range = hi - lo;
    int maxBytes, maxBits;
    for (maxBytes = 4; maxBytes; --maxBytes)
        if (range >> (maxBytes - 1) * 8)
            break;
    for (maxBits = 32; maxBits; --maxBits)
        if (range >> (maxBits - 1))
            break;
    word32 value;
    do {
        value = 0;
        for (int i = 0; i < maxBytes; i++)
            value = (value << 8) | GenerateByte();
        value = Crop(value, maxBits);
    } while (value > range);
    return value + lo;
}

class c_LogEncryptor {
public:
    virtual void V00();
    virtual unsigned int MaxPlain();    // +0x04
    virtual unsigned int CipherLen();   // +0x08
    void M_100efd20(byte *in, unsigned int len, byte *out); // 0x100efd20
    void M_100f0a10(byte *in, unsigned int len, byte *out, unsigned int *outLen);
};

// FUNCTION: LOGS 0x100f0a10
void c_LogEncryptor::M_100f0a10(byte *in, unsigned int len, byte *out, unsigned int *outLen)
{
    unsigned int total = 0;
    while (len > 0) {
        unsigned int n = min(len, MaxPlain());
        M_100efd20(in, n, out);
        in += n;
        len -= n;
        out += CipherLen();
        total += CipherLen();
    }
    *outLen = total;
}

class c_LogPrivKey {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual unsigned int Decrypt(byte *in, byte *out); // +0x0c
};

class c_LogDecryptor {
public:
    virtual void V00();
    virtual void V04();
    virtual unsigned int CipherLen();   // +0x08
    c_LogPrivKey m_key;                 // +0x04
    unsigned int M_100f0aa0(byte *in, byte *out, unsigned int len);
};

// FUNCTION: LOGS 0x100f0aa0
unsigned int c_LogDecryptor::M_100f0aa0(byte *in, byte *out, unsigned int len)
{
    unsigned int total = 0;
    while (len > 0) {
        unsigned int n = m_key.Decrypt(in, out);
        in += CipherLen();
        len -= CipherLen();
        out += n;
        total += n;
    }
    return total;
}

class c_LogRng {
public:
    virtual ~c_LogRng() {}
    virtual byte GenerateByte() = 0;
};
class c_CRPT_Random : public c_LogRng {
public:
    virtual byte GenerateByte();
};

// FUNCTION: LOGS 0x100f0b10
byte c_CRPT_Random::GenerateByte()
{
    return rand() % 256;
}

struct s_SecBlockW {
    unsigned int m_size;        // +0x00
    unsigned short *m_ptr;      // +0x04
    void M_100f0b30();
};

struct s_SecBlockB {
    unsigned int m_size;        // +0x00
    byte *m_ptr;                // +0x04
    void M_100f0b70();
};

// FUNCTION: LOGS 0x100f0b30
void s_SecBlockW::M_100f0b30()
{
    memset(m_ptr, 0, m_size * 2);
    delete m_ptr;
}

// FUNCTION: LOGS 0x100f0b70
void s_SecBlockB::M_100f0b70()
{
    memset(m_ptr, 0, m_size);
    delete m_ptr;
}

struct s_VarItem {              // 0x1c
    char *m_name;               // +0x00
    void *m_value;              // +0x04
    int _08[4];
    int m_last;                 // +0x18
};

class c_LogVarTab {
public:
    int m_0, m_4, m_8;
    void *m_c;                  // +0x0c
    s_VarItem *m_item;          // +0x10
    void *m_14;                 // +0x14
    void *m_18;                 // +0x18
    int m_1c, m_20, m_24, m_28, m_2c;
    int m_n;                    // +0x30
    int _34[3];
    void *m_40;                 // +0x40

    int M_100f12c0(char *name, void *value);
    void M_100f4290();
};

// STUB: LOGS 0x100f12c0 register allocation: item pointer is spilled
int c_LogVarTab::M_100f12c0(char *name, void *value)
{
    s_VarItem *t = m_item;
    if (t) {
        int i = 0;
        int last;
        do {
            if (strcmp(t[i].m_name, name) == 0) {
                t[i].m_value = value;
                return 0;
            }
            last = t[i].m_last;
            i++;
        } while (!last);
    }
    return -1;
}

// FUNCTION: LOGS 0x100f4290
void c_LogVarTab::M_100f4290()
{
    if (m_item) {
        for (int i = 0; i < m_n; i++)
            delete m_item[i].m_name;
        delete m_item;
        m_item = 0;
    }
    if (m_14) {
        delete m_14;
        m_14 = 0;
    }
    if (m_18) {
        delete m_18;
        m_18 = 0;
    }
    m_1c = 0;
    if (m_c) {
        delete m_c;
        m_c = 0;
    }
    m_8 = -1;
    m_4 = -1;
    m_0 = -1;
    m_28 = -1;
    m_2c = -1;
    m_24 = -1;
    m_20 = -1;
    if (m_40) {
        delete m_40;
        m_40 = 0;
    }
}
