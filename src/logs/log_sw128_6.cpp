// logs.dll: light map viewer, selection rectangle and edge rasteriser.
#include <windows.h>

struct c_Vector3 {
    float x, y, z;
};

struct s_LineBmp;

struct s_UWpatch {
    int _00[47];
    c_Vector3 m_v[3];           // +0xbc  screen place of the corners
};

// one pixel of the face buffer
struct s_LMpixel {
    int m_z;                    // +0x00
    s_UWpatch *m_face;          // +0x04
};

struct s_LMimage {
    int m_w;                    // +0x00
    int m_h;                    // +0x04
    int m_size;                 // +0x08  of one pixel
    int m_pitch;                // +0x0c
    int m_bytes;                // +0x10
    unsigned char *m_data;      // +0x14
};

struct s_LMV_app {
    HWND m_0;                   // +0x00
    int _04[17];
    float m_48;                 // +0x48
    float m_4c;                 // +0x4c
    int _50[19];
    s_LineBmp *m_9c;            // +0x9c
    int _a0[4];
    POINT m_b0;                 // +0xb0
    POINT m_b8;                 // +0xb8
    int _c0[17];
    s_LMimage *m_image;         // +0x104
};

// one row end of a triangle side
struct s_LMedge {
    int m_x;                    // +0x00  left
    int m_z;                    // +0x04
    int m_x2;                   // +0x08  right
    int m_z2;                   // +0x0c
    int m_y;                    // +0x10
};

extern s_LMV_app *g_10372930;
extern s_LMedge *g_10372a34[];

void LOG_100863a0(s_LineBmp *bm, const float *a, const float *c, unsigned int color); // 0x100863a0

static __forceinline void SetVec(float *v, float x, float y, float z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

// FUNCTION: LOGS 0x10088600
void LOG_10088600()
{
    POINT p1 = g_10372930->m_b0;
    POINT p2 = g_10372930->m_b8;
    ScreenToClient(g_10372930->m_0, &p1);
    ScreenToClient(g_10372930->m_0, &p2);
    p1.x -= (int)g_10372930->m_48;
    p1.y = (int)g_10372930->m_4c - p1.y;
    p2.x -= (int)g_10372930->m_48;
    p2.y = (int)g_10372930->m_4c - p2.y;
    float a[3], b[3];
    SetVec(a, (float)p1.x, (float)p1.y, 0);
    SetVec(b, (float)p2.x, (float)p1.y, 0);
    LOG_100863a0(g_10372930->m_9c, a, b, 0xffffff);
    SetVec(a, (float)p2.x, (float)p1.y, 0);
    SetVec(b, (float)p2.x, (float)p2.y, 0);
    LOG_100863a0(g_10372930->m_9c, a, b, 0xffffff);
    SetVec(a, (float)p2.x, (float)p2.y, 0);
    SetVec(b, (float)p1.x, (float)p2.y, 0);
    LOG_100863a0(g_10372930->m_9c, a, b, 0xffffff);
    SetVec(a, (float)p1.x, (float)p2.y, 0);
    SetVec(b, (float)p1.x, (float)p1.y, 0);
    LOG_100863a0(g_10372930->m_9c, a, b, 0xffffff);
}

// FUNCTION: LOGS 0x100887d0
int LOG_100887d0(s_UWpatch *f)
{
    POINT p1 = g_10372930->m_b0;
    POINT p2 = g_10372930->m_b8;
    ScreenToClient(g_10372930->m_0, &p1);
    ScreenToClient(g_10372930->m_0, &p2);
    s_LMV_app *app = g_10372930;
    p1.x -= (int)app->m_48;
    p1.y = (int)app->m_4c - p1.y;
    p2.x -= (int)app->m_48;
    p2.y = (int)app->m_4c - p2.y;
    unsigned int all = ((unsigned int)~(unsigned short)GetKeyState('Z') >> 15) & 1;
    int x0, x1, y0, y1;
    if (p2.x > p1.x) {
        x0 = p1.x;
        x1 = p2.x;
    }
    else {
        x0 = p2.x;
        x1 = p1.x;
    }
    if (p2.y > p1.y) {
        y0 = p1.y;
        y1 = p2.y;
    }
    else {
        y0 = p2.y;
        y1 = p1.y;
    }
    if (!(f->m_v[0].x < (float)x0) && !((float)x1 < f->m_v[0].x) && !((float)y0 > f->m_v[0].y) &&
        !((float)y1 < f->m_v[0].y)) {
        if (!all)
            return 1;
    }
    else if (all == 1)
        return 0;
    if (!(f->m_v[1].x < (float)x0) && !((float)x1 < f->m_v[1].x) && !((float)y0 > f->m_v[1].y) &&
        !((float)y1 < f->m_v[1].y)) {
        if (!all)
            return 1;
    }
    else if (all == 1)
        return 0;
    if (!(f->m_v[2].x < (float)x0) && !((float)x1 < f->m_v[2].x) && !((float)y0 > f->m_v[2].y) &&
        !((float)y1 < f->m_v[2].y)) {
        if (!all)
            return 1;
        if (all == 1)
            return all;
    }
    return 0;
}

#define DIFF1(d, ad, s, a, b) \
    d = (b) - (a);            \
    if (d < 0) {              \
        ad = -d;              \
        s = -1;               \
    } else {                  \
        ad = d;               \
        s = d > 0;            \
    }

#define ZPUT(zz)                  \
    {                             \
        s_LMpixel *px = (s_LMpixel *)p; \
        if (px->m_z > (zz)) {     \
            px->m_z = (zz);       \
            px->m_face = f;       \
        }                         \
    }

// STUB: LOGS 0x100882b0 register allocation and stack slots
void LOG_100882b0(int n, s_UWpatch *f)
{
    if (n <= 0)
        return;
    int size = g_10372930->m_image->m_size;
    s_LMedge **tab = g_10372a34;
    do {
        s_LMedge *e0 = tab[0];
        s_LMedge *e1 = tab[1];
        int len = e1->m_y - e0->m_y;
        int dx, adx, sx, dx2, adx2, sx2, dz, adz, sz, dz2, adz2, sz2;
        DIFF1(dx, adx, sx, e0->m_x, e1->m_x)
        DIFF1(dx2, adx2, sx2, e0->m_x2, e1->m_x2)
        DIFF1(dz, adz, sz, e0->m_z, e1->m_z)
        DIFF1(dz2, adz2, sz2, e0->m_z2, e1->m_z2)
        int x = e0->m_x;
        int xr = e0->m_x2;
        int z = e0->m_z;
        int zr = e0->m_z2;
        adz2 *= 2;
        adx *= 2;
        adx2 *= 2;
        adz *= 2;
        int errzr = adz2 - len;
        int errx = adx - len;
        int errxr = adx2 - len;
        int errz = adz - len;
        s_LMimage *img = g_10372930->m_image;
        int pitch = img->m_pitch;
        unsigned char *row = img->m_data + img->m_pitch * e0->m_y + x * size;
        int step = img->m_size;
        if (sx < 0)
            step = -step;
        int len2 = len * 2;
        for (int rows = len + 1; rows; rows--) {
            unsigned char *p = row;
            if (xr == x) {
                ZPUT(z)
            }
            else {
                int w = xr - x;
                int d = zr - z;
                int cur = z;
                int sd;
                if (d < 0) {
                    d = -d;
                    sd = -1;
                }
                else
                    sd = d > 0;
                d *= 2;
                int err = d - w;
                int w2 = w * 2;
                if (x <= xr) {
                    for (int k = w + 1; k; k--) {
                        ZPUT(cur)
                        if (w2) {
                            while (err > 0) {
                                cur += sd;
                                err -= w2;
                            }
                            p += size;
                            err += d;
                        }
                    }
                }
            }
            if (len2) {
                if (errx > 0) {
                    do {
                        row += step;
                        errx -= len2;
                        x += sx;
                    } while (errx > 0);
                }
                errx += adx;
                while (errxr > 0) {
                    xr += sx2;
                    errxr -= len2;
                }
                errxr += adx2;
                while (errz > 0) {
                    z += sz;
                    errz -= len2;
                }
                errz += adz;
                while (errzr > 0) {
                    zr += sz2;
                    errzr -= len2;
                }
                errzr += adz2;
            }
            row += pitch;
        }
        tab++;
    } while (--n);
}
