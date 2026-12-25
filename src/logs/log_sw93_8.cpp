// logs.dll: light map viewer, drawing the whole view.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

struct s_RenInfo;

struct c_Vector3 {
    float x, y, z;
};

struct s_LMmat {
    int _00[6];
    int m_tex;                  // +0x18
};

struct s_UWpatch {
    ulong m_flags;              // +0x00
    int _04[40];
    c_Vector3 m_normal;         // +0xa4
    int _b0[3];
    c_Vector3 m_v[3];           // +0xbc  screen place of the corners
    int _e0[22];
    s_LMmat *m_mat;             // +0x138
    int _13c[11];
};

struct s_LMfaces {
    unsigned int m_n;           // +0x00
    s_UWpatch *m_f;             // +0x04
};

struct s_LMbits {
    int _00[2];
    unsigned char *m_bits;      // +0x08
    int _0c[3];
    int m_pitch;                // +0x18
};

// one pixel of the face buffer
struct s_LMpixel {
    unsigned char m_b, m_g, m_r, m_a;   // +0x00
    s_UWpatch *m_face;          // +0x04
    int m_8;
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
    int _00[5];
    c_Vector3 m_dir;            // +0x14
    int _20[3];
    ulong m_flags;              // +0x2c
    int _30[4];
    float m_w;                  // +0x40
    float m_h;                  // +0x44
    int _48[21];
    s_LMbits *m_9c;             // +0x9c
    int _a0;
    float m_zMin;               // +0xa4
    float m_zMax;               // +0xa8
    int _ac[22];
    s_LMimage *m_image;         // +0x104
};

struct s_LMG_app {
    int _00[27];
    s_LMfaces *m_6c;            // +0x6c
    int _70[9];
    char m_94[36];              // +0x94
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;
extern int g_1037383c;          // last column of the face buffer
extern int g_10373840;          // last row

void LOG_10076040(int id, s_RenInfo *d); // 0x10076040
void LOG_100785d0(); // 0x100785d0
int LOG_10087590(s_UWpatch *f); // 0x10087590
void LOG_100882b0(int n, s_UWpatch *f); // 0x100882b0
void LOG_10088570(void *p); // 0x10088570
void LOG_10088ac0(); // 0x10088ac0
void LOG_10089b00(int x, int y, s_UWpatch *f, ulong *out); // 0x10089b00

// STUB: LOGS 0x10089f30 registers and stack slots; emutest OK (with 0x1015064a treated as operator new)
void LOG_10089f30()
{
    if (g_10372930->m_flags & 0x20)
        return;
    g_10372930->m_flags |= 0x20;
    float range = g_10372930->m_zMax - g_10372930->m_zMin;
    if (range == 0.0f)
        range = 1.0f;
    int w = (int)g_10372930->m_w;
    int h = (int)g_10372930->m_h;
    int halfW = w >> 1;
    int halfH = h >> 1;
    int bytes = w * h * 12;
    s_LMimage *img = (s_LMimage *)operator new(bytes + sizeof(s_LMimage));
    memset(img, 0, bytes + sizeof(s_LMimage));
    img->m_w = w;
    img->m_h = h;
    img->m_pitch = w * 12;
    img->m_bytes = bytes;
    img->m_data = (unsigned char *)(img + 1);
    img->m_size = 12;
    g_1037383c = img->m_w - 1;
    g_10373840 = img->m_h - 1;
    g_10372930->m_image = img;
    unsigned char *p = img->m_data;
    int x, y;
    for (y = 0; y < img->m_h; y++) {
        for (x = 0; x < img->m_w; x++) {
            p[2] = 0xff;
            p[1] = 0xff;
            p[0] = 0xff;
            p[3] = 0x7f;
            p += img->m_size;
        }
    }
    s_UWpatch *f = g_10372924->m_6c->m_f;
    unsigned int i;
    for (i = 0; i < g_10372924->m_6c->m_n; i++, f++) {
        if ((f->m_flags & 0x10) && (f->m_flags & 0x20) &&
            g_10372930->m_dir.z * f->m_normal.z + g_10372930->m_dir.y * f->m_normal.y + g_10372930->m_dir.x * f->m_normal.x < 0.0f) {
            f->m_v[0].x += halfW;
            f->m_v[0].y += halfH;
            f->m_v[1].x += halfW;
            f->m_v[1].y += halfH;
            f->m_v[2].x += halfW;
            f->m_v[2].y += halfH;
            f->m_v[0].z = (f->m_v[0].z - g_10372930->m_zMin) / range * 65536.0f;
            f->m_v[1].z = (f->m_v[1].z - g_10372930->m_zMin) / range * 65536.0f;
            f->m_v[2].z = (f->m_v[2].z - g_10372930->m_zMin) / range * 65536.0f;
            LOG_100882b0(LOG_10087590(f), f);
        }
    }
    unsigned char *row = g_10372930->m_9c->m_bits;
    s_LMpixel *src = (s_LMpixel *)g_10372930->m_image->m_data;
    s_UWpatch *lastFace = 0;
    int lastTex = 0;
    for (y = 0; y < h; y++) {
        unsigned char *dst = row;
        for (x = 0; x < w; x++) {
            if (src->m_face) {
                if (src->m_face != lastFace) {
                    LOG_100785d0();
                    lastFace = src->m_face;
                }
                if (src->m_face->m_mat->m_tex != lastTex) {
                    lastTex = src->m_face->m_mat->m_tex;
                    LOG_10076040(lastTex, (s_RenInfo *)g_10372924->m_94);
                }
                ulong col;
                LOG_10089b00(x, y, src->m_face, &col);
                dst[0] = ((unsigned char *)&col)[0];
                dst[1] = ((unsigned char *)&col)[1];
                dst[2] = ((unsigned char *)&col)[2];
            }
            if (g_10372930->m_flags & 0x40)
                break;
            src = (s_LMpixel *)((char *)src + g_10372930->m_image->m_size);
            dst += 3;
        }
        row += g_10372930->m_9c->m_pitch;
        if (!(y & 7)) {
            LOG_10088ac0();
            if (g_10372930->m_flags & 0x40)
                break;
            LOG_10088570(g_10372930->m_9c);
        }
    }
    if (img)
        operator delete(img);
    f = g_10372924->m_6c->m_f;
    for (i = 0; i < g_10372924->m_6c->m_n; i++, f++) {
        if ((f->m_flags & 0x10) && (f->m_flags & 0x20) &&
            g_10372930->m_dir.z * f->m_normal.z + g_10372930->m_dir.y * f->m_normal.y + g_10372930->m_dir.x * f->m_normal.x < 0.0f) {
            f->m_v[0].x -= halfW;
            f->m_v[0].y -= halfH;
            f->m_v[1].x -= halfW;
            f->m_v[1].y -= halfH;
            f->m_v[2].x -= halfW;
            f->m_v[2].y -= halfH;
            f->m_v[0].z = range * f->m_v[0].z * 1.52587891e-05f;
            f->m_v[0].z += g_10372930->m_zMin;
            f->m_v[1].z = range * f->m_v[1].z * 1.52587891e-05f;
            f->m_v[1].z += g_10372930->m_zMin;
            f->m_v[2].z = range * f->m_v[2].z * 1.52587891e-05f;
            f->m_v[2].z += g_10372930->m_zMin;
        }
    }
    LOG_10088570(g_10372930->m_9c);
    g_10372930->m_flags &= ~0x20;
    g_10372930->m_flags &= ~0x40;
}
