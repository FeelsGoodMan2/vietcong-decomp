// logs.dll: loading of the unicode font.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

int BF_FileExist(char *name);
void *BF_FileOpen(char *name, ulong mode);
void BF_FileClose(void *f);
ulong BF_FileRead(void *f, void *buf, ulong n);
void *INI_read_file(const char *file, char *sect, char *fmt, ulong *n, int a);
void INI_release(void *p);

extern HANDLE g_110cb9f0;

class c_RenDev {
public:
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f)
    virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4(); virtual void g5(); virtual void g6();
    virtual void SetUnicodeFont(void *f); // +0x10c
};

extern c_RenDev *g_1036f8a0;

// ini record: char font[0x40]; int size, weight / 100, quality; float scale

struct s_UniCfg {
    char m_font[0x24];          // +0x00
    int m_size;                 // +0x24
    int m_weight;               // +0x28
    float m_scale;              // +0x2c
    ulong m_quality;            // +0x30
    ulong m_nchars;             // +0x34
};

struct s_UniMap {
    char *m_name;               // +0x00
    int m_4;                    // +0x04
    int m_n;                    // +0x08
    void *m_data;               // +0x0c
    char *m_fontName;           // +0x10
    ulong m_count;              // +0x14
    s_UniCfg m_cfg;             // +0x18
    s_UniMap() { m_name = 0; m_data = 0; }
};

struct s_UniHeader {
    int _00[8];
    int m_20;                   // +0x20
    int _24[4];
    int m_34;                   // +0x34
};

// STUB: LOGS 0x10125eb0 ini pointer and descriptor kept in other registers and slots
void LOG_10125eb0(unsigned short *chars, ulong n)
{
    s_UniMap map;
    char *ini = (char *)INI_read_file("ini\\unicode\\unicode.ini", "UNICODE", "siiif", &map.m_count, 0);
    if (!map.m_count) {
        char err[256];
        sprintf(err, "Error reading unicode properties from %s", "ini\\unicode\\unicode.ini");
        MessageBoxA(0, err, "Error", 0);
        return;
    }
    map.m_fontName = map.m_cfg.m_font;
    char *p = ini;
    strcpy(map.m_fontName, p);
    p += 0x40;
    map.m_cfg.m_size = *(int *)p;
    p += 4;
    map.m_cfg.m_weight = *(int *)p * 100;
    p += 4;
    map.m_cfg.m_quality = *(int *)p;
    map.m_cfg.m_scale = *(float *)(p + 4);
    if (map.m_cfg.m_weight < 400)
        map.m_cfg.m_weight = 400;
    if (map.m_cfg.m_quality < 1)
        map.m_cfg.m_quality = 1;
    else if (map.m_cfg.m_quality > 12)
        map.m_cfg.m_quality = 12;
    if (map.m_cfg.m_size < 8)
        map.m_cfg.m_size = 8;
    else if (map.m_cfg.m_size > 30)
        map.m_cfg.m_size = 30;
    if (map.m_cfg.m_scale < 1.0f)
        map.m_cfg.m_scale = 1.0f;
    else if (map.m_cfg.m_scale > 4.0f)
        map.m_cfg.m_scale = 4.0f;
    INI_release(ini);
    map.m_cfg.m_nchars = n;
    if (BF_FileExist("ini\\unicode\\def.dta")) {
        s_UniHeader h;
        void *f = BF_FileOpen("ini\\unicode\\def.dta", 0);
        BF_FileRead(f, &h, sizeof(h));
        map.m_n = h.m_34;
        map.m_4 = h.m_20;
        map.m_name = "ini\\unicode\\unicode.bmp";
        map.m_data = HeapAlloc(g_110cb9f0, 0, map.m_n * 8);
        BF_FileRead(f, map.m_data, map.m_n * 8);
        BF_FileClose(f);
        g_1036f8a0->SetUnicodeFont(&map);
        if (map.m_data)
            HeapFree(g_110cb9f0, 0, map.m_data);
    }
}
