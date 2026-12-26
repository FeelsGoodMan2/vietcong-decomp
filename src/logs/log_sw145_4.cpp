// logs.dll: DXT texture block compression, DXT1 and DXT2/DXT3 blocks.
#pragma optimize("y", off)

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

static inline unsigned int To565(const s_LogColor &c)
{
    return ((c.b & 0xf8) << 8) + ((c.g & 0xfc) << 3) + (c.r >> 3);
}

static inline s_LogColor From565(word w)
{
    s_LogColor c;
    c.r = (unsigned char)(w << 3);
    c.g = (unsigned char)((w >> 3) & 0xfc);
    c.b = (unsigned char)((w >> 8) & 0xf8);
    c.a = 0xff;
    return c;
}

static inline void Ramp4(s_LogColor *col)
{
    col[2].b = col[0].b * 2 / 3 + col[1].b / 3;
    col[2].g = col[0].g * 2 / 3 + col[1].g / 3;
    col[2].r = col[0].r * 2 / 3 + col[1].r / 3;
    col[3].b = col[1].b * 2 / 3 + col[0].b / 3;
    col[3].g = col[1].g * 2 / 3 + col[0].g / 3;
    col[3].r = col[1].r * 2 / 3 + col[0].r / 3;
}

void LOG_10047210(s_LogColor *px, unsigned int n, s_LogColor *c0, s_LogColor *c1, int useAlpha); // 0x10047210

// STUB: LOGS 0x100475a0 16-bit colour packing and register allocation (emutest OK)
int LOG_100475a0(s_LogColor *px, void *out)
{
    word idx = 0;
    s_LogColor col[4];
    LOG_10047210(px, 16, &col[0], &col[1], 0);
    unsigned int n = 4;
    int i;
    for (i = 0; i < 16; i++)
        if (px[i].a == 0)
            n = 3;
    word w0 = (word)To565(col[0]);
    word w1 = (word)To565(col[1]);
    word *w = (word *)out;
    if (n == 4) {
        if (w0 < w1) {
            s_LogColor t = col[0];
            col[0] = col[1];
            col[1] = t;
            w[0] = w1;
            w[1] = w0;
        } else {
            if (w0 == w1) {
                if (w1) {
                    w1--;
                    col[1] = From565(w1);
                } else {
                    w0++;
                    col[0] = From565(w0);
                }
            }
            w[0] = w0;
            w[1] = w1;
        }
        Ramp4(col);
    } else {
        if (w0 > w1) {
            s_LogColor t = col[0];
            col[0] = col[1];
            col[1] = t;
            w[0] = w1;
            w[1] = w0;
        } else {
            w[0] = w0;
            w[1] = w1;
        }
        col[2].b = (col[0].b + col[1].b) / 2;
        col[2].g = (col[0].g + col[1].g) / 2;
        col[2].r = (col[0].r + col[1].r) / 2;
    }
    for (i = 0; i < 16; i++) {
        unsigned int best;
        if (px[i].a == 0) {
            best = 3;
        } else {
            s_LogColor c = px[i];
            int bd = 0x7fffffff;
            for (unsigned int j = 0; j < n; j++) {
                int d = DistSq(c, col[j]);
                if (d < bd) {
                    bd = d;
                    best = j;
                }
            }
        }
        idx = (word)((idx >> 2) | ((best & 3) << 14));
        if (i == 7)
            w[2] = idx;
    }
    w[3] = idx;
    return 8;
}

// STUB: LOGS 0x10047980 register allocation and frame slots (emutest OK)
int LOG_10047980(s_LogColor *px, void *out, int premul)
{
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
    unsigned char *o = (unsigned char *)out;
    word *w = (word *)(o + 8);
    w[0] = (word)To565(col[0]);
    w[1] = (word)To565(col[1]);
    Ramp4(col);
    unsigned char *p = o;
    for (i = 0; i < 16; i++) {
        unsigned int best;
        s_LogColor c = px[i];
        int bd = 0x7fffffff;
        for (unsigned int j = 0; j < 4; j++) {
            int d = DistSq(c, col[j]);
            if (d < bd) {
                bd = d;
                best = j;
            }
        }
        idx = (word)((idx >> 2) | ((best & 3) << 14));
        if (i == 7)
            *(word *)(o + 0xc) = idx;
        unsigned char a = (unsigned char)(px[i].a >> 4);
        if (a < 15 && (px[i].a & 0x1100) == 0x1100)
            a++;
        if (i & 1) {
            *p |= (unsigned char)(a << 4);
            p++;
        } else {
            *p = a;
        }
    }
    *(word *)(o + 0xe) = idx;
    return 16;
}
