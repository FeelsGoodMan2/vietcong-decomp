// logs.dll: DXT texture block compression.

struct s_LogColor {
    unsigned char b, g, r, a;
};

typedef unsigned short word;

struct s_LogColorSet {
    s_LogColor m_avg;           // +0x00
    s_LogColor m_col[16];       // +0x04
    unsigned int m_count;       // +0x44
};

static __forceinline int DistSq(s_LogColor c1, s_LogColor c2)
{
    int b = c1.b - c2.b;
    if (b < 0)
        b = -b;
    int g = c1.g - c2.g;
    if (g < 0)
        g = -g;
    int r = c1.r - c2.r;
    if (r < 0)
        r = -r;
    return r * r + g * g + b * b;
}

static __forceinline int LenSq(s_LogColor c)
{
    int b = c.b;
    if (b < 0)
        b = -b;
    int g = c.g;
    if (g < 0)
        g = -g;
    int r = c.r;
    if (r < 0)
        r = -r;
    return r * r + g * g + b * b;
}

// picks the two end colours of a block
// FUNCTION: LOGS 0x10047210
void LOG_10047210(s_LogColor *px, unsigned int n, s_LogColor *c0, s_LogColor *c1, int useAlpha)
{
    s_LogColorSet set[16];
    s_LogColorSet *big;
    unsigned int count = 0;
    unsigned int i, j, k;
    unsigned int best, d, sel;
    *c0 = px[0];
    *c1 = px[0];
    big = set;
    for (i = 0; i < n; i++)
        set[i].m_count = 0;
    for (i = 0; i < n; i++) {
        if (px[i].a == 0 && !useAlpha)
            continue;
        best = 16;
        sel = count;
        for (j = 0; j < count; j++) {
            d = DistSq(px[i], set[j].m_avg);
            if (d < best) {
                best = d;
                sel = j;
            }
        }
        s_LogColorSet *s = &set[sel];
        if (sel == count) {
            s->m_col[0] = px[i];
            s->m_avg = px[i];
            s->m_count++;
            count++;
        } else {
            unsigned int b, g, r;
            s->m_col[s->m_count] = px[i];
            s->m_count++;
            r = g = b = 0;
            for (k = 0; k < s->m_count; k++) {
                b += s->m_col[k].b;
                g += s->m_col[k].g;
                r += s->m_col[k].r;
            }
            s->m_avg.b = b / s->m_count;
            s->m_avg.g = g / s->m_count;
            s->m_avg.r = r / s->m_count;
            if (s->m_count > big->m_count)
                big = s;
        }
    }
    if (big->m_count > 12) {
        best = 0;
        *c0 = big->m_avg;
        for (i = 0; i < count; i++) {
            if (&set[i] == big)
                continue;
            for (j = 0; j < set[i].m_count; j++) {
                d = DistSq(set[i].m_col[j], *c0);
                if (d > best) {
                    best = d;
                    *c1 = set[i].m_col[j];
                }
            }
        }
    } else {
        unsigned int least = 0x7fffffff;
        best = 0;
        for (i = 0; i < n; i++) {
            if (px[i].a == 0 && !useAlpha)
                continue;
            d = LenSq(px[i]);
            if (d > best) {
                best = d;
                *c0 = px[i];
            }
            if (d < least) {
                least = d;
                *c1 = px[i];
            }
        }
    }
}

static inline word Pack565(s_LogColor c)
{
    return ((c.b & 0xf8) << 8) + ((c.g & 0xfc) << 3) + (c.r >> 3);
}

static inline s_LogColor Unpack565(word w)
{
    s_LogColor c;
    c.r = w << 3;
    c.g = (w >> 3) & 0xfc;
    c.b = (w >> 8) & 0xf8;
    c.a = 0xff;
    return c;
}

// FUNCTION: LOGS 0x100481a0
int LOG_100481a0(s_LogColor *out, word *in)
{
    s_LogColor c[4];
    unsigned int i, bits;
    c[0] = Unpack565(in[0]);
    c[1] = Unpack565(in[1]);
    c[2].a = 0xff;
    if (in[0] > in[1]) {
        c[2].b = c[0].b * 2 / 3 + c[1].b / 3;
        c[2].g = c[0].g * 2 / 3 + c[1].g / 3;
        c[2].r = c[0].r * 2 / 3 + c[1].r / 3;
        c[3].b = c[1].b * 2 / 3 + c[0].b / 3;
        c[3].g = c[1].g * 2 / 3 + c[0].g / 3;
        c[3].r = c[1].r * 2 / 3 + c[0].r / 3;
        c[3].a = 0xff;
    } else {
        c[2].b = (c[1].b + c[0].b) / 2;
        c[2].g = (c[1].g + c[0].g) / 2;
        c[2].r = (c[1].r + c[0].r) / 2;
        c[3].a = 0;
    }
    bits = in[2];
    for (i = 0; i < 16; i++) {
        out[i] = c[bits & 3];
        if (i == 7)
            bits = in[3];
        else
            bits >>= 2;
    }
    return 8;
}

// FUNCTION: LOGS 0x100483d0
int LOG_100483d0(s_LogColor *out, word *in)
{
    s_LogColor c[4];
    unsigned int i, bits;
    unsigned char *alpha;
    c[0] = Unpack565(in[4]);
    c[1] = Unpack565(in[5]);
    c[2].b = c[0].b * 2 / 3 + c[1].b / 3;
    c[2].g = c[0].g * 2 / 3 + c[1].g / 3;
    c[2].r = c[0].r * 2 / 3 + c[1].r / 3;
    c[3].b = c[1].b * 2 / 3 + c[0].b / 3;
    c[3].g = c[1].g * 2 / 3 + c[0].g / 3;
    c[3].r = c[1].r * 2 / 3 + c[0].r / 3;
    bits = in[6];
    alpha = (unsigned char *)in;
    for (i = 0; i < 16; i++) {
        out[i] = c[bits & 3];
        if (i == 7)
            bits = in[7];
        else
            bits >>= 2;
        if (i & 1)
            out[i].a = *alpha++ & 0xf0;
        else
            out[i].a = *alpha << 4;
    }
    return 16;
}

// FUNCTION: LOGS 0x100485c0
int LOG_100485c0(s_LogColor *out, word *in)
{
    s_LogColor c[4];
    unsigned char a[8];
    unsigned int i, n, bits;
    unsigned char shift;
    unsigned char *p;
    c[0] = Unpack565(in[4]);
    c[1] = Unpack565(in[5]);
    if (in[4] <= in[5]) {
        c[2].b = (unsigned int)(c[1].b + c[0].b) / 2;
        c[2].g = (unsigned int)(c[1].g + c[0].g) / 2;
        c[2].r = (unsigned int)(c[1].r + c[0].r) / 2;
        c[3].b = 0;
        c[3].g = 0;
        c[3].r = 0;
    } else {
        c[2].b = c[0].b * 2 / 3 + c[1].b / 3;
        c[2].g = c[0].g * 2 / 3 + c[1].g / 3;
        c[2].r = c[0].r * 2 / 3 + c[1].r / 3;
        c[3].b = c[1].b * 2 / 3 + c[0].b / 3;
        c[3].g = c[1].g * 2 / 3 + c[0].g / 3;
        c[3].r = c[1].r * 2 / 3 + c[0].r / 3;
    }
    a[0] = ((unsigned char *)in)[0];
    a[1] = ((unsigned char *)in)[1];
    if (a[0] > a[1]) {
        n = 7;
    } else {
        n = 5;
        a[6] = 0;
        a[7] = 0xff;
    }
    for (i = 1; i < n; i++)
        a[i + 1] = ((n - i) * a[0] + i * a[1]) / n;
    bits = in[6];
    shift = 0;
    p = (unsigned char *)in + 2;
    for (i = 0; i < 16; i++) {
        out[i] = c[bits & 3];
        if (i == 7)
            bits = in[7];
        else
            bits >>= 2;
        n = (*(unsigned int *)p >> shift) & 7;
        if (shift > 26) {
            shift -= 8;
            p++;
        }
        shift += 3;
        out[i].a = a[n];
    }
    return 16;
}
