// logs.dll: clipped XOR line into a 24 bit lightmap viewer bitmap.

struct s_LMV_app {
    int _00[18];
    float m_offX;               // +0x48
    float m_offY;               // +0x4c
};
extern s_LMV_app *g_10372930;

struct s_LineBmp {
    int _00[2];
    unsigned char *m_bits;      // +0x08
    int _0c;
    int m_w;                    // +0x10
    int m_h;                    // +0x14
    int m_pitch;                // +0x18
};

#define PUT() (p[0] ^= r, p[1] ^= g, p[2] ^= b)

static __forceinline void DrawLine(s_LineBmp *bm, int x0, int y0, int x1, int y1, unsigned int color)
{
    unsigned char r = (unsigned char)(color >> 16);
    unsigned char g = (unsigned char)(color >> 8);
    unsigned char b = (unsigned char)color;
    if (!bm)
        return;
    unsigned char *bits = bm->m_bits;
    if (!bits)
        return;
    if (x0 > x1) {
        int t = x0;
        x0 = x1;
        x1 = t;
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x1 < 0 || x0 >= bm->m_w)
        return;
    if (y0 < 0 && y1 < 0)
        return;
    if (y0 >= bm->m_h && y1 >= bm->m_h)
        return;
    if (y1 >= y0) {
        int dy = y1 - y0;
        int dx = x1 - x0;
        if (x0 < 0) {
            y0 -= dy * x0 / dx;
            x0 = 0;
        }
        int w = bm->m_w;
        if (x1 >= w) {
            y1 -= (x1 - w + 1) * dy / dx;
            x1 = w - 1;
        }
        dx = x1 - x0;
        dy = y1 - y0;
        int sx = x0;
        int sy = y0;
        if (y0 < 0) {
            if (dy)
                x0 -= y0 * dx / dy;
            else
                x0 = 0;
            y0 = 0;
        }
        if (y1 >= bm->m_h) {
            if (sy >= bm->m_h)
                return;
            x1 = (bm->m_h - sy - 1) * dx / dy + sx;
            y1 = bm->m_h - 1;
        }
        if (x1 < 0 || x0 >= w || y0 < 0 || y1 >= bm->m_h)
            return;
        unsigned char *p = bits + (bm->m_h - y0 - 1) * bm->m_pitch + x0 * 3;
        dx = x1 - x0;
        dy = y1 - y0;
        int n;
        if (x0 == x1) {
            for (n = dy; n > 0; n--) {
                PUT();
                p -= bm->m_pitch;
            }
        } else if (y0 == y1) {
            for (n = dx; n > 0; n--) {
                PUT();
                p += 3;
            }
        } else if (dx > dy) {
            int err = dy * 2 - dx;
            for (n = dx; n > 0; n--) {
                PUT();
                err += dy * 2;
                p += 3;
                if (err > 0) {
                    p -= bm->m_pitch;
                    err -= dx * 2;
                }
            }
        } else {
            int err = dx * 2 - dy;
            for (n = dy; n > 0; n--) {
                PUT();
                err += dx * 2;
                p -= bm->m_pitch;
                if (err > 0) {
                    p += 3;
                    err -= dy * 2;
                }
            }
        }
    } else {
        int dy = y0 - y1;
        int dx = x1 - x0;
        if (x0 < 0) {
            if (dy)
                y0 += dy * x0 / dx;
            else
                y0 = y1;
            x0 = 0;
        }
        int w = bm->m_w;
        if (x1 >= w) {
            if (dx)
                y1 += (x1 - w + 1) * dy / dx;
            x1 = w - 1;
        }
        dx = x1 - x0;
        dy = y0 - y1;
        int sx = x0;
        int sy = y0;
        if (y0 >= bm->m_h) {
            if (dy)
                x0 += (y0 - bm->m_h + 1) * dx / dy;
            y0 = bm->m_h - 1;
        }
        if (y1 < 0) {
            if (dy)
                x1 = dx * sy / dy + sx;
            y1 = 0;
        }
        if (x1 < 0 || x0 >= w || y1 < 0 || y0 >= bm->m_h)
            return;
        unsigned char *p = bits + (bm->m_h - y0 - 1) * bm->m_pitch + x0 * 3;
        dx = x1 - x0;
        dy = y0 - y1;
        int n;
        if (x0 == x1) {
            for (n = dy; n > 0; n--) {
                PUT();
                p += bm->m_pitch;
            }
        } else if (y0 == y1) {
            for (n = dx; n > 0; n--) {
                PUT();
                p += 3;
            }
        } else if (dx > dy) {
            int err = dy * 2 - dx;
            for (n = dx; n > 0; n--) {
                PUT();
                err += dy * 2;
                p += 3;
                if (err > 0) {
                    p += bm->m_pitch;
                    err -= dx * 2;
                }
            }
        } else {
            int err = dx * 2 - dy;
            for (n = dy; n > 0; n--) {
                PUT();
                err += dx * 2;
                p += bm->m_pitch;
                if (err > 0) {
                    p += 3;
                    err -= dy * 2;
                }
            }
        }
    }
}

// STUB: LOGS 0x100863a0 frame and registers differ; emutest OK
void LOG_100863a0(s_LineBmp *bm, const float *a, const float *c, unsigned int color)
{
    int h = bm->m_h;
    DrawLine(bm, (int)(a[0] + g_10372930->m_offX), h - (int)(a[1] + g_10372930->m_offY),
             (int)(c[0] + g_10372930->m_offX), h - (int)(c[1] + g_10372930->m_offY), color);
}
