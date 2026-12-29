// logs.dll: small exports, list 115 (info window, question box, BMP helpers).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <float.h>
#include "fmtargs.h"

typedef unsigned long ulong;

struct s_NOD;

class c_RenDev {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void FlipToGDI();
    virtual HWND GetHWnd();
};

extern void (*g_1018f094)(s_NOD *, int, void *);
extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;

// FUNCTION: LOGS 0x10138850
void COM_INFW_SetText(char *fmt, ...)
{
    char buf[1000];
    FMT_SPRINTF(buf, fmt)
    if (g_1018f094)
        g_1018f094(0, 0xf, buf);
}

// FUNCTION: LOGS 0x10138c80
int COM_question(char *fmt, ...)
{
    char buf[1000];
    char title[200];
    FMT_SPRINTF(buf, fmt);
    if (g_1036f8a0)
        g_1036f8a0->FlipToGDI();
    sprintf(title, "%s : Question", "Ptero-Engine-II");
    if (g_1036f8a0) {
        switch (MessageBoxA(g_1036f8a0->GetHWnd(), buf, title, MB_YESNO)) {
        case IDYES:
            return 1;
        }
        return 0;
    }
    switch (MessageBoxA(0, buf, title, MB_YESNO)) {
    case IDYES:
        return 1;
    }
    return 0;
}

struct st_img_imageinfo {
    int m_0;
    unsigned int m_w;           // +0x04
    unsigned int m_h;           // +0x08
    int _0c[5];
    unsigned char *m_data;      // +0x20
};

int IMG_LoadImage(char *name, st_img_imageinfo *info); // 0x10068350
void IMG_Free(void *p); // 0x10067640

// FUNCTION: LOGS 0x10139030
void COM_DrawImageHDC(HDC dc, char *name, int x, int y)
{
    st_img_imageinfo info;
    memset(&info, 0, sizeof info);
    IMG_LoadImage(name, &info);
    unsigned char *bits = (unsigned char *)HeapAlloc(g_110cb9f0, 0, info.m_w * info.m_h * 3);
    for (unsigned int row = 0; row < info.m_h; row++) {
        unsigned char *src = info.m_data + row * info.m_w * 3;
        unsigned char *dst = bits + (info.m_h - row - 1) * info.m_w * 3;
        for (unsigned int col = 0; col < info.m_w; col++) {
            dst[0] = src[2];
            dst[1] = src[1];
            dst[2] = src[0];
            dst += 3;
            src += 3;
        }
    }
    BITMAPINFO bmi;
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = info.m_w;
    bmi.bmiHeader.biHeight = info.m_h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24;
    bmi.bmiHeader.biClrImportant = 0;
    bmi.bmiHeader.biClrUsed = 0;
    bmi.bmiHeader.biCompression = 0;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biHeight = info.m_h;
    bmi.bmiHeader.biXPelsPerMeter = 0;
    bmi.bmiHeader.biYPelsPerMeter = 0;
    bmi.bmiHeader.biWidth = info.m_w;
    bmi.bmiHeader.biSizeImage = info.m_w * info.m_h * 3;
    StretchDIBits(dc, x, y, info.m_w, info.m_h, 0, 0, info.m_w, info.m_h, bits, &bmi, DIB_RGB_COLORS, SRCCOPY);
    if (bits)
        HeapFree(g_110cb9f0, 0, bits);
    IMG_Free(info.m_data);
}

// FUNCTION: LOGS 0x10139180
int COM_BMP_Save(char *name, void *data, ulong w, ulong h, ulong bpp)
{
    FILE *f = fopen(name, "wb");
    if (!f)
        return 0;
    ulong padded = (bpp >> 3) * w;
    ulong row = padded;
    while (padded & 3)
        padded++;
    ulong size = padded * h;
    ulong pad = padded - row;
    int type = 0x4d42;
    ulong v;
    fwrite(&type, 1, 2, f);
    v = size + 0x36;
    fwrite(&v, 1, 4, f);
    v = 0;
    fwrite(&v, 1, 4, f);
    v = 0x36;
    fwrite(&v, 1, 4, f);
    BITMAPINFOHEADER bi;
    bi.biBitCount = 24;
    bi.biClrImportant = 0;
    bi.biClrUsed = 0;
    bi.biCompression = 0;
    bi.biHeight = h;
    bi.biPlanes = 1;
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biSizeImage = size;
    bi.biWidth = w;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    fwrite(&bi, 1, sizeof bi, f);
    unsigned char *p = (unsigned char *)data;
    for (ulong i = 1; i < h; i++) {
        fwrite(p, 1, padded, f);
        p += row;
    }
    fwrite(p, 1, (bpp >> 3) * w, f);
    if (pad)
        fwrite(p, 1, pad, f);
    fclose(f);
    return 1;
}

// FUNCTION: LOGS 0x10139660
void COM_DisplayImage(char *name)
{
    st_img_imageinfo info;
    memset(&info, 0, sizeof info);
    IMG_LoadImage(name, &info);
    unsigned char *bits = (unsigned char *)HeapAlloc(g_110cb9f0, 0, info.m_w * info.m_h * 3);
    for (unsigned int row = 0; row < info.m_h; row++) {
        unsigned char *src = info.m_data + row * info.m_w * 3;
        unsigned char *dst = bits + (info.m_h - row - 1) * info.m_w * 3;
        for (unsigned int col = 0; col < info.m_w; col++) {
            dst[0] = src[2];
            dst[1] = src[1];
            dst[2] = src[0];
            dst += 3;
            src += 3;
        }
    }
    BITMAPINFO bmi;
    bmi.bmiHeader.biBitCount = 24;
    bmi.bmiHeader.biClrImportant = 0;
    bmi.bmiHeader.biClrUsed = 0;
    bmi.bmiHeader.biCompression = 0;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biSizeImage = info.m_w * info.m_h * 3;
    bmi.bmiHeader.biWidth = info.m_w;
    bmi.bmiHeader.biHeight = info.m_h;
    bmi.bmiHeader.biXPelsPerMeter = 0;
    bmi.bmiHeader.biYPelsPerMeter = 0;
    HDC dc = GetDC(g_1036f8a0->GetHWnd());
    RECT rc;
    GetWindowRect(g_1036f8a0->GetHWnd(), &rc);
    StretchDIBits(dc, 0, 0, info.m_w, info.m_h, 0, 0, info.m_w, info.m_h, bits, &bmi, DIB_RGB_COLORS, SRCCOPY);
    ReleaseDC(g_1036f8a0->GetHWnd(), dc);
    if (bits)
        HeapFree(g_110cb9f0, 0, bits);
    IMG_Free(info.m_data);
}

void COM_message(char *fmt, ...); // 0x101383a0

// The original reads the control word with fstcw; _control87 reports the same two fields.
// FUNCTION: LOGS 0x101397f0
void COM_fpu_test()
{
    char rounding[32];
    char precision[32];
    int cw;
    __asm fstcw word ptr cw
    int rc = (cw >> 10) & 3;
    int pc = (cw >> 8) & 3;
    switch (rc) {
    case 3:
        strcpy(rounding, "chop");
        break;
    case 2:
        strcpy(rounding, "up");
        break;
    case 1:
        strcpy(rounding, "down");
        break;
    case 0:
        strcpy(rounding, "near");
        break;
    }
    switch (pc) {
    case 3:
        strcpy(precision, "64b");
        break;
    case 2:
        strcpy(precision, "53b");
        break;
    case 0:
        strcpy(precision, "24b");
        break;
    }
    COM_message("%s  %s", rounding, precision);
}

class s_COM_CBFH_DiferencesTable {
public:
    int m_count;                // +0x00
    int m_cap;                  // +0x04
    int m_hashSize;             // +0x08
    int HashSize(); // 0x100460e0
    int Count(int i); // 0x100460f0
    int Find(char *name); // 0x10046110
    unsigned char *Hash(int i, int k); // 0x10046160
};

// FUNCTION: LOGS 0x1013dab0
int COM_DIFTABLE_IsValidHash(void *table, char *name, unsigned char *hash)
{
    s_COM_CBFH_DiferencesTable *t = (s_COM_CBFH_DiferencesTable *)table;
    int i = t->Find(name);
    if (i == -5)
        return 0;
    int n = t->HashSize();
    int res = 0;
    for (int k = 0; k < t->Count(i); k++) {
        unsigned char *h = t->Hash(i, k);
        int j;
        for (j = 0; j < n; j++)
            if (h[j] != hash[j])
                break;
        if (j == n) {
            res = 1;
            break;
        }
    }
    return res;
}
