// logs.dll: string helpers that are inline assembly in the original (number parser, compare, wildcard match).
#include <string.h>

// 0x10130830: decimal string with '.' or ',' and optional '-' to float; 0 on success, 5 on a bad character.
// STUB: LOGS 0x10130830 original is inline asm, logic only
int LOG_10130830(float *v, char *s)
{
    int neg = 0;
    float val;
    unsigned char *p = (unsigned char *)s;
    unsigned int n = 0;
    if (*p == '-') {
        p++;
        neg = 1;
    }
    for (;;) {
        unsigned int c = *p;
        if (c == '.' || c == ',')
            break;
        if (!c) {
            val = (float)(int)n;
            goto done;
        }
        n *= 10;
        c -= '0';
        if (c > 9)
            return 5;
        n += c;
        p++;
    }
    {
        val = (float)(int)n;
        unsigned int scale = 1;
        n = 0;
        p++;
        for (;;) {
            unsigned int c = *p;
            if (!c)
                break;
            n *= 10;
            scale *= 10;
            c -= '0';
            if (c > 9)
                return 5;
            n += c;
            p++;
        }
        if (n)
            val = (float)((double)(int)n / (double)(int)scale + val);
    }
done:
    unsigned int bits = *(unsigned int *)&val;
    if (neg & 1)
        bits |= 0x80000000;
    *(unsigned int *)v = bits;
    return 0;
}

static __forceinline int Str_Cmp(char *a, char *b)
{
    unsigned int la = 0;
    if (a)
        la = strlen(a);
    unsigned int lb = 0;
    if (b)
        lb = strlen(b);
    if (lb == la && !lb)
        return 0;
    if (!lb)
        return 1;
    if (!la)
        return -1;
    unsigned int n = lb < la ? lb : la;
    int c = memcmp(a, b, n);
    if (c > 0)
        return 1;
    if (c < 0)
        return -1;
    if (la > lb)
        return 1;
    if (la == lb)
        return 0;
    return -1;
}

// STUB: LOGS 0x1012f010 original is inline asm, logic only
int LOG_1012f010(char *a, char *b)
{
    return Str_Cmp(a, b);
}

static __forceinline unsigned int Str_Copy(char *d, char *s)
{
    unsigned int n = 0;
    if (d) {
        if (s) {
            strcpy(d, s);
            n = strlen(d);
        } else {
            d[0] = 0;
        }
    }
    return n;
}

static __forceinline void Str_Upper(char *s)
{
    for (; *s; s++)
        if (*(unsigned char *)s >= 'a' && *(unsigned char *)s <= 'z')
            *s -= 0x20;
}

// copy of s cut after the last backslash (empty when there is none)
static __forceinline void Str_Dir(char *d, char *s)
{
    char *cut = 0;
    char c;
    char *o = d;
    do {
        c = *s++;
        *o++ = c;
        if (c == '\\')
            cut = o;
    } while (c);
    if (cut)
        *cut = 0;
    else
        d[0] = 0;
}

// 0x1012f5e0: does the file name match the mask ('*', '?'), both including the directory part.
// STUB: LOGS 0x1012f5e0 original is inline asm, logic only
int LOG_1012f5e0(char *name, char *mask)
{
    char m[260];
    char n[260];
    char ndir[260];
    char mdir[260];
    unsigned int ml = Str_Copy(m, mask);
    unsigned int nl = Str_Copy(n, name);
    if (ml > nl + 2)
        return 0;
    Str_Upper(m);
    Str_Upper(n);
    Str_Dir(mdir, m);
    Str_Dir(ndir, n);
    if (Str_Cmp(mdir, ndir))
        return 0;
    int star = 0;
    unsigned int i = 0;
    unsigned int j = 0;
    for (; i < ml; i++) {
        if (j >= nl)
            break;
        char c = m[i];
        if (c == '*') {
            if (!star) {
                j = nl;
                while (j > 0) {
                    j--;
                    if (n[j] == '.')
                        break;
                }
                if (!j)
                    j = nl;
                star = 1;
            } else {
                j = nl;
            }
        } else if (c == '?' || c == n[j]) {
            j++;
        } else {
            return 0;
        }
    }
    if (j < nl)
        return 0;
    if (i >= ml)
        return 1;
    if (m[i] != '.' || m[i + 1] != '*')
        return 0;
    return 1;
}
