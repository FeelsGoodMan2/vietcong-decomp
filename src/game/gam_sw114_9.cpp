// Enlarge a 32 bit picture, blending the neighbouring source pixels.

// STUB: GAME 0x100050a0 registers and stack slots, logic complete
void GUI_Grow(unsigned int *d, int dw, int dh, unsigned int *s, int sw, int sh)
{
    unsigned int area = sw * sh;
    unsigned char *out = (unsigned char *)d;
    unsigned char *row = (unsigned char *)s;
    unsigned int fy = 0;
    for (unsigned int y = dh; y; y--) {
        unsigned int fx = 0;
        unsigned int wy0 = dh - fy;
        unsigned char *p = row;
        if (wy0 < (unsigned int)sh) {
            unsigned int wy1 = sh - wy0;
            unsigned char *q = p + sw * 4;
            for (unsigned int x = dw; x; x--) {
                unsigned int wx = dw - fx;
                if (wx < (unsigned int)sw) {
                    unsigned int rx = sw - wx;
                    unsigned int a = wy0 * wx, b = wy0 * rx, c = wx * wy1, e = wy1 * rx;
                    unsigned int c0 = p[0] * a + p[4] * b + q[0] * c + q[4] * e;
                    unsigned int c1 = p[1] * a + p[5] * b + q[1] * c + q[5] * e;
                    unsigned int c2 = p[2] * a + p[6] * b + q[2] * c + q[6] * e;
                    unsigned int c3 = p[3] * a + p[7] * b + q[3] * c + q[7] * e;
                    p += 4;
                    q += 4;
                    out[2] = (unsigned char)(c2 / area);
                    out[1] = (unsigned char)(c1 / area);
                    out[0] = (unsigned char)(c0 / area);
                    out[3] = (unsigned char)(c3 / area);
                    fx = rx;
                } else {
                    unsigned int c0 = p[0] * wy0 + q[0] * wy1;
                    unsigned int c1 = q[1] * wy1 + p[1] * wy0;
                    unsigned int c2 = q[2] * wy1 + p[2] * wy0;
                    unsigned int c3 = q[3] * wy1 + p[3] * wy0;
                    out[2] = (unsigned char)(c2 / sh);
                    out[1] = (unsigned char)(c1 / sh);
                    out[0] = (unsigned char)(c0 / sh);
                    out[3] = (unsigned char)(c3 / sh);
                    fx += sw;
                    if (fx == (unsigned int)dw) {
                        p += 4;
                        q += 4;
                        fx = 0;
                    }
                }
                out += 4;
            }
            fy = wy1;
            row = p;
        } else {
            for (unsigned int x = dw; x; x--) {
                unsigned int wx = dw - fx;
                if (wx < (unsigned int)sw) {
                    unsigned int rx = sw - wx;
                    unsigned int c0 = p[0] * wx + p[4] * rx;
                    unsigned int c1 = p[1] * wx + p[5] * rx;
                    unsigned int c2 = p[2] * wx + p[6] * rx;
                    unsigned int c3 = p[3] * wx + p[7] * rx;
                    p += 4;
                    out[2] = (unsigned char)(c2 / sw);
                    out[1] = (unsigned char)(c1 / sw);
                    out[0] = (unsigned char)(c0 / sw);
                    out[3] = (unsigned char)(c3 / sw);
                    fx = rx;
                } else {
                    *(unsigned int *)out = *(unsigned int *)p;
                    fx += sw;
                    if (fx == (unsigned int)dw) {
                        p += 4;
                        fx = 0;
                    }
                }
                out += 4;
            }
            fy += sh;
            if (fy == (unsigned int)dh) {
                fy = 0;
                row = p;
            }
        }
    }
}
