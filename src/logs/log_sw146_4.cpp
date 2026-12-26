// logs.dll: big integer decode and the small prime test (Crypto++ 1.x on mpilib)
#include <string.h>

typedef unsigned char byte;
typedef unsigned short unit;

void operator delete(void *) throw();
extern short global_precision;      // 0x1017f10c
extern unsigned int g_1017f110;
extern unit g_1017f114[];

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(int n) throw(); // 0x10044920
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

class c_LogInteger {
public:
    s_SecBlock reg;

    __forceinline c_LogInteger(unsigned long value) : reg((int)0x80) {
        unit *r = reg.m_reg;
        memset(r, 0, global_precision * sizeof(unit));
        for (unsigned int i = 0; i < 32; i += 16)
            *r++ = (unit)(value >> i);
    }
    void Decode(const byte *input, unsigned int inputLen, unsigned int sign); // 0x100eae50
};

// big endian bytes to a 2048 bit number, sign extended
// FUNCTION: LOGS 0x100eae50
void c_LogInteger::Decode(const byte *input, unsigned int inputLen, unsigned int sign)
{
    byte fill = (sign == 1 && (*input & 0x80)) ? 0xff : 0;
    if (inputLen < 0x100) {
        memset(reg.m_reg, fill, 0x100 - inputLen);
        memcpy((byte *)reg.m_reg - inputLen + 0x100, input, inputLen);
    } else {
        memcpy(reg.m_reg, input + inputLen - 0x100, 0x100);
    }
    byte *a = (byte *)reg.m_reg;
    byte *b = a + 0xff;
    while (a < b) {
        byte t = *a;
        *a++ = *b;
        *b-- = t;
    }
}

static __forceinline int Compare(const unit *r1, const unit *r2)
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

// fills the table of the first 3511 primes
static __forceinline void BuildPrimeTable()
{
    if (g_1017f110 < 0xdb7) {
        unsigned int p = g_1017f114[g_1017f110 - 1];
        unit *q = &g_1017f114[g_1017f110];
        do {
            int i;
            do {
                p += 2;
                for (i = 1; i < 54; i++)
                    if (p % g_1017f114[i] == 0)
                        break;
            } while (i != 54);
            *q++ = (unit)p;
        } while (q < g_1017f114 + 0xdb7);
        g_1017f110 = 0xdb7;
    }
}

// is p one of the small primes?
// STUB: LOGS 0x100ed870 complete; registers of the sieve and frame slots
bool LOG_100ed870(c_LogInteger *p)
{
    BuildPrimeTable();
    short c;
    {
        c_LogInteger last((unsigned long)g_1017f114[g_1017f110 - 1]);
        c = Compare(p->reg.m_reg, last.reg.m_reg);
    }
    if (c <= 0) {
        for (unsigned int i = 0; i < g_1017f110; i++) {
            c_LogInteger t((unsigned long)g_1017f114[i]);
            if (memcmp(p->reg.m_reg, t.reg.m_reg, 0x100) == 0)
                return true;
        }
    }
    return false;
}
