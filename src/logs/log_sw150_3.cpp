// logs.dll: BMP image loader.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

struct st_img_imageinfo {
    unsigned long m_0;          // +0x00
    int m_width;                // +0x04
    int m_height;               // +0x08
    unsigned long m_flags;      // +0x0c
    unsigned long m_size;       // +0x10
    int m_bpp;                  // +0x14
    int m_18;
    int m_1c;                   // +0x1c
    unsigned char *m_data;      // +0x20
};

unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0

static inline void BMP_Free(void *p)
{
    if (p)
        free(p);
}

// FUNCTION: LOGS 0x10067650
int LOG_10067650(void *f, st_img_imageinfo *info, unsigned long mode)
{
    unsigned short magic;
    unsigned int h, w;
    unsigned long offBits, reserved, fileSize;
    unsigned int pad, row;
    char skip[8];
    BITMAPINFOHEADER bi;

    BF_FileRead(f, &magic, 2);
    if (magic != 0x4d42)
        return 0;
    BF_FileRead(f, &fileSize, 4);
    BF_FileRead(f, &reserved, 4);
    BF_FileRead(f, &offBits, 4);
    BF_FileRead(f, &bi, 0x28);
    if (bi.biCompression)
        return 0;
    w = bi.biWidth;
    h = bi.biHeight;
    row = w * 3;
    unsigned int n = row;
    while (row & 3)
        row++;
    pad = row - n;
    row -= pad;
    unsigned int size = h * w * 3;
    info->m_size = size;
    info->m_width = w;
    info->m_height = h;
    if (mode & 0x10000000) {
        if (bi.biBitCount == 24 || bi.biBitCount == 8)
            return 1;
        return 0;
    }
    unsigned char *p = (unsigned char *)malloc(size);
    if (!p)
        return 0;
    info->m_data = p;
    p += size - row;
    switch (bi.biBitCount) {
    default:
        if (info->m_data) {
            free(info->m_data);
            info->m_data = 0;
        }
        return 0;
    case 24:
        for (; h > 0; h--) {
            BF_FileRead(f, p, row);
            if (pad)
                BF_FileRead(f, skip, pad);
            unsigned char *q = p;
            for (unsigned int x = 0; x < w; x++) {
                __asm {
                    mov ebx, q
                    mov al, [ebx]
                    mov ah, [ebx + 2]
                    mov [ebx], ah
                    mov [ebx + 2], al
                    add q, 3
                }
            }
            p -= row;
        }
        break;
    case 8: {
        unsigned char *pal = (unsigned char *)malloc(0x400);
        unsigned int count = h * w;
        unsigned char *idx = (unsigned char *)malloc(count);
        BF_FileRead(f, pal, 0x400);
        BF_FileRead(f, idx, count);
        unsigned char *src = idx;
        unsigned char *dst = info->m_data;
        for (unsigned int y = 0; y < h; y++) {
            for (unsigned int x = 0; x < w; x++) {
                int k = *src * 4;
                dst[2] = pal[k++];
                dst[1] = pal[k];
                dst[0] = pal[k + 1];
                dst += 3;
                src++;
            }
        }
        BMP_Free(idx);
        BMP_Free(pal);
        break;
    }
    }
    info->m_bpp = 3;
    return 1;
}
