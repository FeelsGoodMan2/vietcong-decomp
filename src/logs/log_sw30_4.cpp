// logs.dll: image file dispatcher, JPEG front end, INI_read_file.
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

extern HANDLE g_110cb9f0;

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void LG(unsigned long level, char *fmt, ...); // 0x10138220
void *INI_read(char *buf, unsigned long len, char *sect, char *fmt, unsigned long *n, int a); // 0x10068410
bool LOG_1005c240(char *name, int *w, int *h, unsigned char **rgb, unsigned char **pal, int *a); // 0x1005c240
int LOG_10049350(char *name, unsigned long skip, st_img_imageinfo *info, unsigned long mode); // 0x10049350
int LOG_10067650(void *f, st_img_imageinfo *info, unsigned long mode); // 0x10067650
int LOG_10067890(void *f, st_img_imageinfo *info, unsigned long mode); // 0x10067890

// FUNCTION: LOGS 0x10067630
void *LOG_10067630(unsigned long n)
{
    return malloc(n);
}

// FUNCTION: LOGS 0x10067640
void IMG_Free(void *p)
{
    if (p)
        free(p);
}

// FUNCTION: LOGS 0x10068030
int LOG_10068030(char *name, st_img_imageinfo *info, unsigned long mode)
{
    int w, h;
    unsigned char *rgb;
    unsigned char *pal;

    if (!LOG_1005c240(name, &w, &h, &rgb, &pal, (int *)&name))
        return 0;
    if (pal) {
        free(pal);
        pal = 0;
        if (rgb)
            free(rgb);
        return 0;
    }
    info->m_width = w;
    info->m_height = h;
    info->m_size = w * h * 3;
    info->m_bpp = 3;
    info->m_data = rgb;
    if ((mode & 0x10000000) && rgb) {
        free(rgb);
        info->m_data = 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x100680f0
int LOG_100680f0(char *a, char *b)
{
    if (a && b) {
        unsigned int len = strlen(a);
        if (len != strlen(b))
            return 0;
        for (unsigned int i = 0; i < len; i++) {
            unsigned char c = a[i];
            unsigned char d = b[i];
            if (c >= 'a' && c <= 'z')
                c -= 0x20;
            if (d >= 'a' && d <= 'z')
                d -= 0x20;
            if (c != d)
                return 0;
        }
        return 1;
    }
    return a == b;
}

// FUNCTION: LOGS 0x10068170
int LOG_10068170(char *name, st_img_imageinfo *info, unsigned long mode)
{
    int type, r;
    void *f;

    if (!info || !name || !*name)
        return 0;
    unsigned long t = info->m_0;
    memset(info, 0, sizeof(*info));
    info->m_0 = t;
    info->m_1c = 1;
    unsigned int i = strlen(name) - 1;
    while (i && name[i] != '.' && name[i] != '\\')
        i--;
    if (name[i] != '.')
        return 0;
    char *ext = &name[i + 1];
    if (!*ext)
        return 0;
    if (LOG_100680f0(ext, "bmp"))
        type = 1;
    else if (LOG_100680f0(ext, "jpg"))
        type = 2;
    else if (LOG_100680f0(ext, "jpeg"))
        type = 2;
    else if (LOG_100680f0(ext, "tga"))
        type = 3;
    else if (LOG_100680f0(ext, "dds"))
        type = 4;
    else
        return 0;
    f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    r = 0;
    switch (type) {
    case 1:
        r = LOG_10067650(f, info, mode);
        break;
    case 3:
        r = LOG_10067890(f, info, mode);
        break;
    case 2:
        BF_FileClose(f);
        return LOG_10068030(name, info, mode);
    case 4:
        BF_FileClose(f);
        return LOG_10049350(name, info->m_0, info, mode);
    }
    BF_FileClose(f);
    return r;
}

// FUNCTION: LOGS 0x10068310
int IMG_GetImageInfo(char *name, st_img_imageinfo *info)
{
    return LOG_10068170(name, info, 0x10000000);
}

// FUNCTION: LOGS 0x10068330
int IMG_LoadDDSFromNthMipmap(char *name, st_img_imageinfo *info, unsigned long n)
{
    return LOG_10068170(name, info, n);
}

// FUNCTION: LOGS 0x10068350
int IMG_LoadImage(char *name, st_img_imageinfo *info)
{
    return LOG_10068170(name, info, 0);
}

// FUNCTION: LOGS 0x10068880
void *INI_read_file(const char *file, char *sect, char *fmt, unsigned long *n, int a)
{
    void *f = BF_FileOpen((char *)file, 0);
    if (!f) {
        LG(2, "INI_read_file() failed");
        *n = 0;
        return 0;
    }
    unsigned long size = (unsigned long)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 10);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    strcpy(buf + size, "\nend\n");
    void *r = INI_read(buf, size + 5, sect, fmt, n, a);
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return r;
}

// FUNCTION: LOGS 0x10068950
void INI_release(void *p)
{
    if (p)
        HeapFree(g_110cb9f0, 0, p);
}
