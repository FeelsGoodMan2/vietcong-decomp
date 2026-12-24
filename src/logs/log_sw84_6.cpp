// logs.dll: DXT texture block compression, DXT4/DXT5 block (interpolated alpha).

struct s_LogColor {
    unsigned char b, g, r, a;
};

typedef unsigned short word;

static inline int DistSq(s_LogColor c1, s_LogColor c2)
{
    int b = c2.b - c1.b;
    int g = c2.g - c1.g;
    int r = c2.r - c1.r;
    if (b < 0)
        b = -b;
    if (g < 0)
        g = -g;
    if (r < 0)
        r = -r;
    return r * r + g * g + b * b;
}

static inline word To565(const s_LogColor &c)
{
    return (word)(((c.b & 0xf8) << 8) + ((c.g & 0xfc) << 3) + (c.r >> 3));
}

void LOG_10047210(s_LogColor *px, unsigned int n, s_LogColor *c0, s_LogColor *c1, int useAlpha); // 0x10047210

// STUB: LOGS 0x10047d00 complete logic (emutest OK 57/58); frame pointer and register allocation
int LOG_10047d00(s_LogColor *px, void *out, int premul)
{
    unsigned char *o = (unsigned char *)out;
    word idx = 0;
    int i;
    if (premul) {
        for (i = 0; i < 16; i++) {
            px[i].b = px[i].b * px[i].a / 255;
            px[i].g = px[i].g * px[i].a / 255;
            px[i].r = px[i].r * px[i].a / 255;
        }
    }
    s_LogColor col[4];
    LOG_10047210(px, 16, &col[0], &col[1], premul);
    word *w = (word *)(o + 8);
    w[0] = To565(col[0]);
    w[1] = To565(col[1]);
    if (w[0] < w[1]) {
        s_LogColor t = col[0];
        col[0] = col[1];
        col[1] = t;
        word tw = w[0];
        w[0] = w[1];
        w[1] = tw;
    }
    int flags = 0;
    for (i = 0; i < 16; i++) {
        if (px[i].a == 0xff)
            flags |= 1;
        if (px[i].a == 0)
            flags |= 2;
    }
    unsigned char max = 0;
    unsigned char min = 0xff;
    unsigned int n;
    unsigned char tab[8];
    if (flags == 3) {
        for (i = 0; i < 16; i++) {
            unsigned char a = px[i].a;
            if (a > max && a < 0xff)
                max = a;
            if (a < min && a > 0)
                min = a;
        }
        n = 5;
        o[0] = min;
        o[1] = max;
        tab[0] = min;
        tab[1] = max;
        tab[6] = 0;
        tab[7] = 0xff;
    } else {
        for (i = 0; i < 16; i++) {
            unsigned char a = px[i].a;
            if (a > max)
                max = a;
            if (a < min)
                min = a;
        }
        n = 7;
        o[0] = max;
        o[1] = min;
        tab[0] = max;
        tab[1] = min;
    }
    for (unsigned int k = 1; k < n; k++)
        tab[k + 1] = (unsigned char)(((n - k) * tab[0] + k * tab[1]) / n);
    col[2].b = col[0].b * 2 / 3 + col[1].b / 3;
    col[2].g = col[0].g * 2 / 3 + col[1].g / 3;
    col[2].r = col[0].r * 2 / 3 + col[1].r / 3;
    col[3].b = col[1].b * 2 / 3 + col[0].b / 3;
    col[3].g = col[1].g * 2 / 3 + col[0].g / 3;
    col[3].r = col[1].r * 2 / 3 + col[0].r / 3;
    unsigned char shift = 0;
    unsigned char *p = o + 2;
    *(word *)(o + 2) = 0;
    *(word *)(o + 4) = 0;
    *(word *)(o + 6) = 0;
    for (i = 0; i < 16; i++) {
        unsigned int best;
        if (w[0] == w[1]) {
            best = 0;
        } else {
            s_LogColor c = px[i];
            int bd = 0x7fffffff;
            for (unsigned int j = 0; j < 4; j++) {
                int d = DistSq(c, col[j]);
                if (d < bd) {
                    bd = d;
                    best = j;
                }
            }
        }
        idx = (word)((idx >> 2) | ((best & 3) << 14));
        if (i == 7)
            *(word *)(o + 0xc) = idx;
        int a = px[i].a;
        unsigned char ad = 0xff;
        for (unsigned char m = 0; m < 8; m++) {
            int d = a - tab[m];
            if (d < 0)
                d = -d;
            if ((unsigned char)d < ad) {
                ad = (unsigned char)d;
                max = m;
            }
        }
        *(unsigned int *)p |= (max & 7) << shift;
        if (shift > 26) {
            shift -= 8;
            p++;
        }
        shift += 3;
    }
    *(word *)(o + 0xe) = idx;
    return 0x10;
}
