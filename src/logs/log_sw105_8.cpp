// logs.dll: image files, TGA loader (dispatcher in log_sw30_4.cpp).
#include <stdlib.h>
#include <string.h>

struct st_img_imageinfo {
    unsigned long m_0;          // +0x00
    int m_width;                // +0x04
    int m_height;               // +0x08
    unsigned long m_flags;      // +0x0c  1 = alpha
    unsigned long m_size;       // +0x10
    int m_bpp;                  // +0x14  bytes per pixel
    int m_18;
    int m_1c;
    unsigned char *m_data;      // +0x20
};

#pragma pack(1)
struct s_TGAHead {
    unsigned char m_idLen;      // +0x00
    unsigned char m_cmapType;
    unsigned char m_type;       // +0x02
    unsigned short m_cmapOrg;
    unsigned short m_cmapLen;   // +0x05
    unsigned char m_cmapBits;   // +0x07
    unsigned short m_x, m_y;
    unsigned short m_w;         // +0x0c
    unsigned short m_h;         // +0x0e
    unsigned char m_bpp;        // +0x10
    unsigned char m_desc;       // +0x11
};
#pragma pack()

unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, unsigned long mode); // 0x1001a3b0

#pragma optimize("y", off)
// reads a TGA file (types 1, 2, 3, 9, 10, 11) into info->m_data as 3 or 4 bytes per pixel, lines from the top.
// mode & 0x10000000: size only.
// STUB: LOGS 0x10067890 complete; registers and stack slots
int LOG_10067890(void *f, st_img_imageinfo *info, unsigned long mode)
{
    s_TGAHead hdr;
    BF_FileRead(f, &hdr, sizeof(hdr));
    unsigned char top = (hdr.m_desc >> 5) & 1;
    unsigned char alpha = hdr.m_desc & 0xf;
    int cmapBytes = hdr.m_cmapBits >> 3;
    unsigned int cmapSize = (hdr.m_cmapLen * hdr.m_cmapBits) >> 3;
    unsigned int w = hdr.m_w;
    unsigned int h = hdr.m_h;
    unsigned int bits = hdr.m_bpp * h * w;
    unsigned int size;
    if (bits & 7)
        size = (bits >> 3) + 1;
    else
        size = bits >> 3;
    int rowBytes = (hdr.m_bpp * w) >> 3;
    int pixBytes = hdr.m_bpp >> 3;
    unsigned char *buf = (unsigned char *)malloc(size);
    unsigned char *end = buf + size;
    if (hdr.m_idLen)
        BF_FileSeek(f, (int)hdr.m_idLen, 1);

    int dstRow = w * 3;
    info->m_bpp = 3;
    if (alpha && (hdr.m_type == 2 || hdr.m_type == 10) && hdr.m_bpp >= 24) {
        dstRow = w * 4;
        info->m_bpp = 4;
    }
    info->m_width = w;
    info->m_size = dstRow * h;
    info->m_height = h;
    if (mode & 0x10000000) {
        if (buf)
            free(buf);
        return 1;
    }
    info->m_data = (unsigned char *)malloc(info->m_size);

    unsigned char *cmap;
    if (cmapSize) {
        cmap = (unsigned char *)malloc(cmapSize);
        if (cmap)
            BF_FileRead(f, cmap, cmapSize);
    } else
        cmap = 0;
    BF_FileRead(f, buf, size);

    unsigned char *s = buf;
    unsigned char *dline;
    unsigned char *sline;
    unsigned char *d;
    unsigned int x, y;
    unsigned char count;
    unsigned char run;

    switch (hdr.m_type) {
    case 1:
        if (!cmap)
            goto bad;
        dline = info->m_data;
        sline = buf;
        for (y = 0; y < h; y++) {
            d = dline;
            s = sline;
            for (x = 0; x < w; x++) {
                if (s > end)
                    goto done;
                unsigned int o = *s * cmapBytes;
                d[0] = cmap[o];
                d[1] = cmap[o + 1];
                d[2] = cmap[o + 2];
                d += 3;
                s += pixBytes;
            }
            dline += dstRow;
            sline += rowBytes;
        }
        break;
    case 2:
        if (hdr.m_bpp >= 24) {
            if (alpha)
                info->m_flags |= 1;
            dline = info->m_data;
            sline = buf;
            for (y = 0; y < h; y++) {
                d = dline;
                s = sline;
                for (x = 0; x < w; x++) {
                    if (s > end)
                        goto done;
                    d[2] = s[0];
                    d[1] = s[1];
                    d[0] = s[2];
                    if (alpha) {
                        d[3] = s[3];
                        d += 4;
                    } else
                        d += 3;
                    s += pixBytes;
                }
                sline += rowBytes;
                dline += dstRow;
            }
        } else {
            dline = info->m_data;
            sline = buf;
            for (y = 0; y < h; y++) {
                d = dline;
                s = sline;
                for (x = 0; x < w; x++) {
                    if (s > end)
                        goto done;
                    unsigned short v = (unsigned short)((s[1] << 8) + s[0]);
                    d[2] = (unsigned char)((v >> 10) << 3);
                    d[1] = (unsigned char)((v >> 5) << 3);
                    d[0] = (unsigned char)(v << 3);
                    s += pixBytes;
                    d += 3;
                }
                sline += rowBytes;
                dline += dstRow;
            }
        }
        break;
    case 3:
        dline = info->m_data;
        sline = buf;
        for (y = 0; y < h; y++) {
            d = dline;
            s = sline;
            for (x = 0; x < w; x++) {
                if (s > end)
                    goto done;
                unsigned char g = *s;
                d[2] = g;
                d[1] = g;
                d[0] = g;
                s += pixBytes;
                d += 3;
            }
            sline += rowBytes;
            dline += dstRow;
        }
        break;
    case 10: {
        if (hdr.m_bpp < 24)
            goto bad;
        dline = info->m_data;
        count = 0;
        if (alpha)
            info->m_flags |= 1;
        unsigned char c0, c1, c2, c3;
        for (y = 0; y < h; y++) {
            d = dline;
            for (x = 0; x < w; x++) {
                if (count) {
                    count--;
                    if (!run) {
                        if (s > end)
                            goto done;
                        c1 = s[1];
                        c0 = s[0];
                        c2 = s[2];
                        if (alpha)
                            c3 = s[3];
                        s += pixBytes;
                    }
                } else {
                    if (s > end)
                        goto done;
                    count = *s & 0x7f;
                    run = *s & 0x80;
                    c0 = s[1];
                    s++;
                    c1 = s[1];
                    c2 = s[2];
                    if (alpha)
                        c3 = s[3];
                    s += pixBytes;
                }
                d[0] = c2;
                d[1] = c1;
                d[2] = c0;
                if (alpha) {
                    d[3] = c3;
                    d += 4;
                } else
                    d += 3;
            }
            dline += dstRow;
        }
        break;
    }
    case 9: {
        if (!cmap)
            goto bad;
        count = 0;
        dline = info->m_data;
        unsigned char c0, c1, c2;
        for (y = 0; y < h; y++) {
            d = dline;
            for (x = 0; x < w; x++) {
                if (count) {
                    count--;
                    if (!run) {
                        if (s > end)
                            goto done;
                        unsigned int o = *s * cmapBytes;
                        c0 = cmap[o];
                        c1 = cmap[o + 1];
                        c2 = cmap[o + 2];
                        // one byte more than the index is skipped here, as in the original
                        s++;
                        s += pixBytes;
                    }
                } else {
                    if (s > end)
                        goto done;
                    count = *s & 0x7f;
                    run = *s & 0x80;
                    unsigned int o = s[1] * cmapBytes;
                    s++;
                    c0 = cmap[o];
                    c1 = cmap[o + 1];
                    c2 = cmap[o + 2];
                    s += pixBytes;
                }
                d[0] = c2;
                d[1] = c1;
                d[2] = c0;
                d += 3;
            }
            dline += dstRow;
        }
        break;
    }
    case 11: {
        dline = info->m_data;
        count = 0;
        unsigned char g;
        for (y = 0; y < h; y++) {
            d = dline;
            for (x = 0; x < w; x++) {
                if (count) {
                    count--;
                    if (!run) {
                        if (s > end)
                            goto done;
                        g = *s;
                        s += pixBytes;
                    }
                } else {
                    if (s > end)
                        goto done;
                    count = *s & 0x7f;
                    run = *s & 0x80;
                    g = s[1];
                    s++;
                    s += pixBytes;
                }
                d[2] = g;
                d[1] = g;
                d[0] = g;
                d += 3;
            }
            dline += dstRow;
        }
        break;
    }
    default:
        goto bad;
    }

done:
    if (!top) {
        unsigned int n = info->m_width * info->m_bpp;
        unsigned char *up = info->m_data;
        unsigned char *down = up - n + info->m_size;
        unsigned char *tmp = (unsigned char *)malloc(n);
        for (y = h >> 1; y; y--) {
            memcpy(tmp, down, n);
            memcpy(down, up, n);
            memcpy(up, tmp, n);
            up += n;
            down -= n;
        }
        if (tmp)
            free(tmp);
    }
    goto release;

bad:
    if (info->m_data) {
        free(info->m_data);
        info->m_data = 0;
    }
release:
    if (buf)
        free(buf);
    if (cmap)
        free(cmap);
    return info->m_data != 0;
}
#pragma optimize("", on)
