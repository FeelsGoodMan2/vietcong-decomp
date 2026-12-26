// logs.dll: the engine's own memory, string and math helpers (hand written assembly in the original).
#include <math.h>
#include <string.h>
#include <float.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_fill {
    int _00[4];
    ulong m_size;               // +0x10
    ulong *m_data;              // +0x14
};

// STUB: LOGS 0x10068370 original is hand written assembly (ebp frame), logic reproduced in C
ulong STR_Len(char *s)
{
    char *p = s;
    while (*p)
        p++;
    return p - s;
}

#pragma optimize("y", off)
// STUB: LOGS 0x10079510 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10079510(c_Vector3 *v)
{
    volatile float r = v->z + v->y + v->x;
    return r;
}

#pragma optimize("", on)
// STUB: LOGS 0x10124700 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_10124700(void *p)
{
    s_fill *f = (s_fill *)p;
    ulong *d = f->m_data;
    for (ulong n = f->m_size >> 2; n; n--)
        *d++ = 0x7fffffff;
}

// STUB: LOGS 0x1012ef80 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_1012ef80(void *d, void *s, ulong n)
{
    if (d && s)
        memcpy(d, s, n);
}

static inline void Fill(void *p, int size, int n, int v)
{
    if (size == 4) {
        ulong *d = (ulong *)p;
        while (n--)
            *d++ = v;
    } else if (size == 2) {
        unsigned short *d = (unsigned short *)p;
        while (n--)
            *d++ = (unsigned short)v;
    } else
        memset(p, v, n);
}

// STUB: LOGS 0x1012efb0 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_1012efb0(void *p, int size, int n, int v)
{
    if (p)
        Fill(p, size, n, v);
}

// STUB: LOGS 0x1012efe0 original is hand written assembly (ebp frame), logic reproduced in C
int LOG_1012efe0(char *s)
{
    int n = 0;
    if (s)
        n = strlen(s);
    return n;
}

// upper case in place
// STUB: LOGS 0x1012f0a0 original is hand written assembly (ebp frame), logic reproduced in C
ulong LOG_1012f0a0(char *s)
{
    ulong n = 0;
    if (s) {
        char *p = s;
        unsigned char c;
        do {
            c = *p;
            if (c >= 'a' && c <= 'z')
                *p -= 0x20;
            p++;
        } while (c);
        n = p - s - 1;
    }
    return n;
}

// copies the directory part of a path, up to the last backslash
// STUB: LOGS 0x1012f0e0 original is hand written assembly (ebp frame), logic reproduced in C
unsigned int LOG_1012f0e0(char *d, char *s)
{
    unsigned int n = 0;
    if (d) {
        if (!s) {
            *d = 0;
        } else {
            char *p = d;
            char *cut = 0;
            char c;
            do {
                c = *s++;
                *p++ = c;
                if (c == '\\')
                    cut = p;
            } while (c);
            if (cut) {
                *cut = 0;
                n = cut - d;
            } else {
                *d = 0;
            }
        }
    }
    return n;
}

// copies the file name part of a path
// STUB: LOGS 0x1012f140 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_1012f140(char *d, char *s)
{
    if (d) {
        *d = 0;
        if (s) {
            char *p = s;
            char *name = 0;
            char c;
            do {
                c = *p++;
                if (c == '\\')
                    name = p;
            } while (c);
            if (!name)
                name = s;
            memcpy(d, name, p - name);
        }
    }
}

// STUB: LOGS 0x10130640 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_10130640(void *p, int size, int n, int c)
{
    if (p)
        Fill(p, size, n, c);
}

// STUB: LOGS 0x10130670 original is hand written assembly (ebp frame), logic reproduced in C
void LOG_10130670(void *p, ulong n)
{
    if (p)
        memset(p, 0, n);
}

// STUB: LOGS 0x101306a0 original is hand written assembly (ebp frame), logic reproduced in C
unsigned int LOG_101306a0(char *d, char *s)
{
    unsigned int n = 0;
    if (d) {
        if (!s) {
            *d = 0;
        } else {
            char *p = d;
            char c;
            do {
                c = *s++;
                *p++ = c;
            } while (c);
            n = p - d - 1;
        }
    }
    return n;
}

#pragma optimize("y", off)
// STUB: LOGS 0x10130f60 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10130f60(float f)
{
    volatile float r = (float)sqrt(f);
    return r;
}

// STUB: LOGS 0x10130f80 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10130f80(float a)
{
    volatile float r = (float)sin(a);
    return r;
}

// STUB: LOGS 0x10130fa0 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10130fa0(float a)
{
    volatile float r = (float)cos(a);
    return r;
}

// arc cosine
// STUB: LOGS 0x10130fc0 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10130fc0(float f)
{
    return (float)atan2(sqrt((1.0 + f) * (1.0 - f)), f);
}

// STUB: LOGS 0x10130ff0 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10130ff0(float f)
{
    volatile float r = (float)fabs(f);
    return r;
}

#pragma optimize("", on)
// round to the nearest integer, halves to even
static inline double RoundEven(float f)
{
    double r = floor(f);
    double d = f - r;
    if (d > 0.5 || (d == 0.5 && fmod(r, 2.0) != 0.0))
        r += 1.0;
    return r;
}

// STUB: LOGS 0x10131010 original is hand written assembly (ebp frame), logic reproduced in C
float LOG_10131010(float f)
{
    return (float)RoundEven(f);
}

// STUB: LOGS 0x10131040 original is hand written assembly (ebp frame), logic reproduced in C
int LOG_10131040(float f)
{
    return (int)RoundEven(f);
}

// single precision, round to nearest
// STUB: LOGS 0x101397d0 original is hand written assembly (ebp frame), logic reproduced in C
void COM_fpu_set()
{
    _controlfp(_PC_24 | _RC_NEAR, _MCW_PC | _MCW_RC);
}
