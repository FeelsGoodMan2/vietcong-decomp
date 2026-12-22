// logs.dll: multiprecision integer library (PGP "mpilib", 16-bit units) used by the crypto code.
#include <string.h>

typedef unsigned short unit;
typedef unsigned short word16;
typedef unsigned char byte;

#define UNITSIZE 16
#define MAX_UNIT_PRECISION 128
#define MAX_PRIMES 3511

extern int g_1017f10c;             // a short: its owner loads it as a dword
#define global_precision ((short)g_1017f10c)
extern unsigned int g_1017f110;
extern unit g_1017f114[MAX_PRIMES];

unit LOG_100eb950(unit *dividend, unit divisor); // 0x100eb950

#define make_msbptr(r, prec) (r) += (prec) - 1
#define post_higherunit(r) ((r)++)
#define post_lowerunit(r) ((r)--)
#define sniff_bit(r, mask) (*(r) & (mask))
#define stuff_bit(r, mask) *(r) |= (mask)
#define bitmsk(n) (1 << ((n) & (UNITSIZE - 1)))
#define bits2units(n) (((n) + UNITSIZE - 1) >> 4)
#define testeq(r, i) (*(r) == (i) && significanceIn(r) <= 1)

#define init_bitsniffer(r, mask, prec, bits) \
    prec = significanceIn(r); \
    if (!prec) \
        return 0; \
    bits = prec * UNITSIZE; \
    make_msbptr(r, prec); \
    mask = 0x8000; \
    while (!sniff_bit(r, mask)) { \
        mask >>= 1; \
        bits--; \
    }

inline short significanceIn(unit *r)
{
    short precision = global_precision;
    make_msbptr(r, precision);
    do {
        if (*post_lowerunit(r))
            return precision;
    } while (--precision);
    return precision;
}

inline bool mp_addcIn(unit *r1, unit *r2, bool carry)
{
    unit x;
    short precision = global_precision;
    while (precision--) {
        if (carry) {
            x = *r1 + *r2 + 1;
            carry = *r2 >= (unit)~*r1;
        } else {
            x = *r1 + *r2;
            carry = x < *r1;
        }
        post_higherunit(r2);
        *post_higherunit(r1) = x;
    }
    return carry;
}

inline bool mp_subbIn(unit *r1, unit *r2, bool borrow)
{
    unit x;
    short precision = global_precision;
    while (precision--) {
        if (borrow) {
            x = *r1 - *r2 - 1;
            borrow = *r1 <= *r2;
        } else {
            x = *r1 - *r2;
            borrow = *r1 < *r2;
        }
        post_higherunit(r2);
        *post_higherunit(r1) = x;
    }
    return borrow;
}

inline bool mp_rotate_leftIn(unit *r1, bool carry)
{
    int precision = global_precision;
    unsigned int mcarry = carry, nextcarry = 0;
    while (precision--) {
        nextcarry = (short)*r1 < 0;
        *r1 = (*r1 << 1) | mcarry;
        mcarry = nextcarry;
        r1++;
    }
    return nextcarry != 0;
}

inline short mp_compareIn(unit *r1, unit *r2)
{
    short precision = global_precision;
    make_msbptr(r1, precision);
    make_msbptr(r2, precision);
    do {
        if (*r1 < *r2)
            return -1;
        if (*post_lowerunit(r1) > *post_lowerunit(r2))
            return 1;
    } while (--precision);
    return 0;
}

inline void mp_init0(unit *r)
{
    memset(r, 0, global_precision * sizeof(unit));
    *r = 0;
}

// FUNCTION: LOGS 0x100ebd20
void LOG_100ebd20(byte *r1, short n)
{
    byte *r2 = &r1[n - 1];
    while (r1 < r2) {
        byte b = *r1;
        *r1++ = *r2;
        *r2-- = b;
    }
}

// FUNCTION: LOGS 0x100ebd50
bool LOG_100ebd50(unit *r1, unit *r2, bool carry)
{
    unit x;
    short precision = global_precision;
    while (precision--) {
        if (carry) {
            x = *r1 + *r2 + 1;
            carry = *r2 >= (unit)~*r1;
        } else {
            x = *r1 + *r2;
            carry = x < *r1;
        }
        post_higherunit(r2);
        *post_higherunit(r1) = x;
    }
    return carry;
}

// FUNCTION: LOGS 0x100ebdc0
void LOG_100ebdc0(unit *r1, short bits)
{
    unit carry, nextcarry, bitmask;
    short unbits, precision;
    if (bits == 0)
        return;
    carry = 0;
    bitmask = (1 << bits) - 1;
    unbits = UNITSIZE - bits;
    precision = global_precision;
    make_msbptr(r1, precision);
    if (bits == UNITSIZE) {
        while (precision--) {
            nextcarry = *r1;
            *r1 = carry;
            carry = nextcarry;
            post_lowerunit(r1);
        }
    } else {
        while (precision--) {
            nextcarry = *r1 & bitmask;
            *r1 >>= bits;
            *r1 |= carry << unbits;
            carry = nextcarry;
            post_lowerunit(r1);
        }
    }
}

// FUNCTION: LOGS 0x100ebe70
short LOG_100ebe70(unit *r1, unit *r2)
{
    short precision = global_precision;
    make_msbptr(r1, precision);
    make_msbptr(r2, precision);
    do {
        if (*r1 < *r2)
            return -1;
        if (*post_lowerunit(r1) > *post_lowerunit(r2))
            return 1;
    } while (--precision);
    return 0;
}

// FUNCTION: LOGS 0x100ebed0
bool LOG_100ebed0(unit *r)
{
    short precision = global_precision;
    do {
        if (++*r)
            return 0;
        post_higherunit(r);
    } while (--precision);
    return 1;
}

// FUNCTION: LOGS 0x100ebf00
bool LOG_100ebf00(unit *r)
{
    short precision = global_precision;
    do {
        if ((short)--*r != (short)-1)
            return 0;
        post_higherunit(r);
    } while (--precision);
    return 1;
}

// FUNCTION: LOGS 0x100ebf30
short LOG_100ebf30(unit *r)
{
    short precision = global_precision;
    make_msbptr(r, precision);
    do {
        if (*post_lowerunit(r))
            return precision;
    } while (--precision);
    return precision;
}

// STUB: LOGS 0x100ebf70 ecx/edx choice for the sniffed bit
int LOG_100ebf70(unit *remainder, unit *quotient, unit *dividend, unit *divisor)
{
    int bits;
    short dprec;
    unit bitmask;
    if (testeq(divisor, 0))
        return -1;
    mp_init0(remainder);
    mp_init0(quotient);
    init_bitsniffer(dividend, bitmask, dprec, bits)
    make_msbptr(quotient, dprec);
    while (bits--) {
        mp_rotate_leftIn(remainder, sniff_bit(dividend, bitmask) != 0);
        if (mp_compareIn(remainder, divisor) >= 0) {
            mp_subbIn(remainder, divisor, 0);
            stuff_bit(quotient, bitmask);
        }
        if (!(bitmask >>= 1)) {
            bitmask = 0x8000;
            post_lowerunit(dividend);
            post_lowerunit(quotient);
        }
    }
    return 0;
}

inline int countbitsIn(unit *r)
{
    int bits;
    short prec;
    unit bitmask;
    init_bitsniffer(r, bitmask, prec, bits)
    return bits;
}

// STUB: LOGS 0x100ec1d0 register allocation of the divisor pointer
int LOG_100ec1d0(unit *quotient, unit *divisor)
{
    int bits;
    short qprec;
    unit bitmask;
    unit remainder[MAX_UNIT_PRECISION];
    if (testeq(divisor, 0))
        return -1;
    mp_init0(remainder);
    mp_init0(quotient);
    bits = countbitsIn(divisor);
    bitmask = bitmsk(bits);
    qprec = bits2units(bits + 1);
    remainder[bits2units(bits) - 1] |= bitmsk(bits - 1);
    make_msbptr(quotient, qprec);
    while (bits--) {
        mp_rotate_leftIn(remainder, 0);
        if (mp_compareIn(remainder, divisor) >= 0) {
            mp_subbIn(remainder, divisor, 0);
            stuff_bit(quotient, bitmask);
        }
        if (!(bitmask >>= 1)) {
            bitmask = 0x8000;
            post_lowerunit(quotient);
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x100ec430
word16 LOG_100ec430(unit *quotient, unit *dividend, word16 divisor)
{
    int bits;
    short dprec;
    unit bitmask;
    word16 remainder;
    if (!divisor)
        return (word16)-1;
    remainder = 0;
    mp_init0(quotient);
    init_bitsniffer(dividend, bitmask, dprec, bits)
    make_msbptr(quotient, dprec);
    while (bits--) {
        remainder <<= 1;
        if (sniff_bit(dividend, bitmask))
            remainder++;
        if (remainder >= divisor) {
            remainder -= divisor;
            stuff_bit(quotient, bitmask);
        }
        if (!(bitmask >>= 1)) {
            bitmask = 0x8000;
            post_lowerunit(dividend);
            post_lowerunit(quotient);
        }
    }
    return remainder;
}

// FUNCTION: LOGS 0x100ec530
int LOG_100ec530(unit *prod, unit *multiplicand, unit *multiplier)
{
    int bits;
    unit bitmask;
    short mprec;
    mp_init0(prod);
    if (testeq(multiplicand, 0))
        return 0;
    init_bitsniffer(multiplier, bitmask, mprec, bits)
    while (bits--) {
        mp_rotate_leftIn(prod, 0);
        if (sniff_bit(multiplier, bitmask))
            mp_addcIn(prod, multiplicand, 0);
        if (!(bitmask >>= 1)) {
            bitmask = 0x8000;
            post_lowerunit(multiplier);
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x100ece00
int LOG_100ece00(unit *r)
{
    return countbitsIn(r);
}

// FUNCTION: LOGS 0x100ed240
void LOG_100ed240()
{
    unsigned int p = g_1017f114[g_1017f110 - 1];
    while (g_1017f110 < MAX_PRIMES) {
        int j;
        do {
            p += 2;
            for (j = 1; j < 54; j++)
                if (p % (unsigned int)g_1017f114[j] == 0)
                    break;
        } while (j != 54);
        g_1017f114[g_1017f110++] = p;
    }
    g_1017f110 = MAX_PRIMES;
}

// FUNCTION: LOGS 0x100eda90
bool LOG_100eda90(unit *p)
{
    for (unsigned int i = 0; i < g_1017f110; i++)
        if (LOG_100eb950(p, g_1017f114[i]) == 0)
            return 0;
    return 1;
}
