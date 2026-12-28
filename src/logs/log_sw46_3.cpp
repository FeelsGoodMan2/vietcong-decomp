// logs.dll: big number class (Crypto++ 1.x Integer on top of PGP mpilib).
#include <string.h>

typedef unsigned short unit;

extern short global_precision; // 0x1017f10c

class c_LogRng;
class c_LogInteger;

bool LOG_100edd70(c_LogInteger *p, const c_LogInteger *max, bool blum); // 0x100edd70

class c_LogInteger {
public:
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04

    c_LogInteger(unsigned long value);
    c_LogInteger(const c_LogInteger &o);
    void Randomize(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max); // 0x100eaf00
    void Generate(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max, unsigned int type);
    int BitCount() const;
};

// FUNCTION: LOGS 0x100eadf0
c_LogInteger::c_LogInteger(unsigned long value)
{
    m_size = 0x80;
    m_reg = new unit[0x80];
    unit *r = m_reg;
    memset(r, 0, global_precision * sizeof(unit));
    for (unsigned int i = 0; i < 32; i += 16)
        *r++ = (unit)(value >> i);
}

// FUNCTION: LOGS 0x100eb110
c_LogInteger::c_LogInteger(const c_LogInteger &o)
{
    m_size = 0x80;
    m_reg = new unit[0x80];
    memcpy(m_reg, o.m_reg, 0x80 * sizeof(unit));
}

// FUNCTION: LOGS 0x100eb240
void c_LogInteger::Generate(c_LogRng *rng, const c_LogInteger *min, const c_LogInteger *max, unsigned int type)
{
    for (;;) {
        Randomize(rng, min, max);
        switch (type) {
        case 0:
            return;
        case 1:
            m_reg[0] |= 1;
            return;
        case 2:
        case 3:
            if (LOG_100edd70(this, max, type == 3))
                return;
            break;
        }
    }
}

// countbits of mpilib, inlined
#define make_msbptr(r, precision) ((r) += (precision) - 1)
#define normalize(r, precision) \
    { precision = global_precision; make_msbptr(r, precision); do { if (*r--) break; } while (--precision); }
#define init_bitsniffer(r, bitmask, prec, bits) \
    { normalize(r, prec); if (!prec) return 0; bits = prec << 4; r = base; make_msbptr(r, prec); \
      bitmask = 0x8000; while (!(*r & bitmask)) { bitmask >>= 1; --bits; } }

static __forceinline int CountBits(const unit *base)
{
    int bits;
    short prec;
    unit bitmask;
    const unit *r = base;
    init_bitsniffer(r, bitmask, prec, bits);
    return bits;
}

// FUNCTION: LOGS 0x100efc80
int c_LogInteger::BitCount() const
{
    int bits;
    int prec;
    unit bitmask;
    const unit *r = m_reg;

    prec = *(int *)&global_precision;
    r += (short)prec - 1;
    do {
        if (*r--)
            break;
    } while ((short)--prec);

    if (!(short)prec)
        return 0;

    prec = (short)prec;
    bits = prec << 4;
    r = m_reg;
    r += prec - 1;
    bitmask = 0x8000;
    while (!(*r & bitmask)) {
        bitmask >>= 1;
        --bits;
    }

    return bits;
}
