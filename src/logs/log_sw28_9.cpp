// logs.dll: DDS file loader and DXT helpers.
#include <stdlib.h>

#define DXT1 0x31545844
#define DXT2 0x32545844
#define DXT3 0x33545844
#define DXT4 0x34545844
#define DXT5 0x35545844

struct s_LogColor {
    unsigned char b, g, r, a;
};

struct s_LogDdsHeader {
    unsigned int m_size;        // +0x00
    unsigned int m_flags;       // +0x04
    unsigned int m_height;      // +0x08
    unsigned int m_width;       // +0x0c
    unsigned int m_pitch;       // +0x10
    unsigned int m_depth;       // +0x14
    unsigned int m_mips;        // +0x18
    int _1c[12];
    unsigned int m_pfFlags;     // +0x4c
    unsigned int m_fourcc;      // +0x50
    unsigned int m_bits;        // +0x54
    int _58[9];
};

extern unsigned int g_101763cc[5]; // bytes per block, DXT1..DXT5

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos); // 0x1001a480
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
void *LOG_1012f5b0(unsigned int n); // 0x1012f5b0
void LOG_1012f5d0(void *p); // 0x1012f5d0
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_100475a0(s_LogColor *px, void *out); // 0x100475a0
int LOG_10047980(s_LogColor *px, void *out, int premul); // 0x10047980
int LOG_10047d00(s_LogColor *px, void *out, int premul); // 0x10047d00
int LOG_100481a0(s_LogColor *out, void *in); // 0x100481a0
int LOG_100483d0(s_LogColor *out, void *in); // 0x100483d0
int LOG_100485c0(s_LogColor *out, void *in); // 0x100485c0

static inline unsigned int BlockBytes(unsigned int fourcc)
{
    return g_101763cc[((fourcc >> 24) & 7) - 1];
}

class c_LogDds {
public:
    unsigned int m_w;           // +0x000
    unsigned int m_h;           // +0x004
    c_LogDds *m_next;           // +0x008
    int m_c;                    // +0x00c
    int m_10;                   // +0x010
    int m_14;                   // +0x014
    char m_name[0x104];         // +0x018
    unsigned int m_fourcc;      // +0x11c
    unsigned int m_mips;        // +0x120
    s_LogColor *m_rgba;         // +0x124
    unsigned char *m_dxt;       // +0x128
    unsigned int m_dxtSize;     // +0x12c
    int m_130;                  // +0x130
    int m_134;                  // +0x134
    int m_138;                  // +0x138
    unsigned int m_13c;         // +0x13c
    unsigned int m_140;         // +0x140
    int m_144;                  // +0x144
    c_LogDds()
    {
        m_w = 0;
        m_h = 0;
        m_rgba = 0;
        m_dxt = 0;
        m_dxtSize = 0;
        m_fourcc = 0;
        m_next = 0;
        m_mips = 0;
        m_c = 0;
        m_10 = 0;
        m_14 = 0;
        m_134 = m_130 = -1;
        m_138 = 0;
        m_140 = m_13c = 0x80000000;
        m_name[0] = 0;
    }
    ~c_LogDds() { Release(); }
    void Release()
    {
        if (m_next) {
            delete m_next;
            m_next = 0;
        }
        if (m_rgba) {
            LOG_1012f5d0(m_rgba);
            m_rgba = 0;
        }
        if (m_dxt) {
            LOG_1012f5d0(m_dxt);
            m_dxt = 0;
        }
    }
    int SetRgba(unsigned int w, unsigned int h, void *data)
    {
        unsigned int n;
        Release();
        n = w * h * 4;
        m_rgba = (s_LogColor *)LOG_1012f5b0(n);
        if (!m_rgba)
            return 0;
        m_w = w;
        m_h = h;
        m_fourcc = 0;
        LOG_1012ef80(m_rgba, data, n);
        return 1;
    }
    int GetRgba(void *out, unsigned long *size)
    {
        if (m_rgba && size && out) {
            unsigned int n = m_h * m_w * 4;
            if (*size >= n) {
                LOG_1012ef80(out, m_rgba, n);
                *size = n;
                return 1;
            }
            *size = n;
        }
        return 0;
    }
    unsigned int Width() { return m_w; }
    unsigned int Height() { return m_h; }
    int HasAlpha()
    {
        unsigned int i, n;
        if (!m_rgba)
            return 1;
        n = Height() * Width();
        for (i = 0; i < n; i++)
            if (m_rgba[i].a != 0xff)
                return 1;
        return 0;
    }
    int SetDxt(unsigned int w, unsigned int h, void *data, unsigned int fourcc); // 0x100488c0
    int GetDxt(unsigned int *w, unsigned int *h, void *buf, unsigned int *size, unsigned int *fourcc); // 0x100489c0
    int DeCompress(); // 0x10048a70
    int Load(char *name, int headerOnly, unsigned int skip); // 0x10048c70
    int Compress(unsigned int fourcc); // 0x100490e0
};

struct s_LogTexData {
    int m_0;                    // +0x00
    unsigned int m_w;           // +0x04
    unsigned int m_h;           // +0x08
    unsigned int m_flags;       // +0x0c
    unsigned int m_size;        // +0x10
    unsigned int m_bpp;         // +0x14
    unsigned int m_fourcc;      // +0x18
    unsigned int m_mips;        // +0x1c
    unsigned char *m_data;      // +0x20
};

void LOG_1012efb0(void *p, int size, int n, int v); // 0x1012efb0

// FUNCTION: LOGS 0x10049350
int LOG_10049350(char *name, unsigned char caps, s_LogTexData *out, unsigned int mode)
{
    unsigned char w = caps;
    unsigned int headerOnly = mode & 0x10000000;
    unsigned int skip = mode & 0xffff;
    unsigned int i, n, total;
    int raw;
    c_LogDds *p;
    unsigned char *d;
    c_LogDds *dds = new c_LogDds;
    if (!dds->Load(name, headerOnly, skip)) {
        delete dds;
        return 0;
    }
    raw = 0;
    unsigned char v = w;
    switch (dds->m_fourcc) {
    case 0:
        raw = 1;
        break;
    case DXT1:
        if (!(v & 1)) {
            dds->DeCompress();
            raw = 1;
        }
        break;
    case DXT2:
        if (!(v & 2)) {
            dds->DeCompress();
            raw = 1;
        }
        break;
    case DXT3:
        if (!(v & 4)) {
            dds->DeCompress();
            raw = 1;
        }
        break;
    case DXT5:
        if (!(v & 0x10)) {
            dds->DeCompress();
            raw = 1;
        }
        break;
    case DXT4:
        if (!(v & 8)) {
            dds->DeCompress();
            raw = 1;
        }
        break;
    default:
        delete dds;
        return 0;
    }
    LOG_1012efb0(out, 1, sizeof(s_LogTexData), 0);
    out->m_w = dds->m_w;
    out->m_h = dds->m_h;
    if (raw) {
        if (dds->HasAlpha()) {
            out->m_flags |= 1;
            out->m_bpp = 4;
        }
        else
            out->m_bpp = 3;
        out->m_mips = 0;
        out->m_size = dds->Height() * out->m_bpp * dds->Width();
        if (!headerOnly) {
            d = (unsigned char *)malloc(out->m_size + 1);
            out->m_data = d;
            if (out->m_bpp == 4)
                LOG_1012ef80(d, dds->m_rgba, out->m_size);
            else {
                for (i = 0; i < dds->Height() * dds->Width();) {
                    d[0] = dds->m_rgba[i].b;
                    d[2] = dds->m_rgba[i].r;
                    d[1] = dds->m_rgba[i].g;
                    d += out->m_bpp;
                    i++;
                }
            }
        }
    }
    else {
        n = 0;
        total = 0;
        for (p = dds; p; p = p->m_next) {
            if (!p->m_dxtSize || (p->m_w & 3) || (p->m_h & 3))
                break;
            total += p->m_dxtSize;
            n++;
        }
        out->m_mips = n;
        out->m_size = dds->m_dxtSize;
        out->m_flags = out->m_flags | 2;
        out->m_fourcc = dds->m_fourcc;
        out->m_bpp = 8 * BlockBytes(dds->m_fourcc) / 16;
        if (!headerOnly) {
            out->m_data = (unsigned char *)malloc(total + 1);
            p = dds;
            d = out->m_data;
            for (i = 0; i < n; i++) {
                LOG_1012ef80(d, p->m_dxt, p->m_dxtSize);
                d += p->m_dxtSize;
                p = p->m_next;
            }
        }
    }
    if (headerOnly)
        out->m_mips = dds->m_mips;
    delete dds;
    return 1;
}

// FUNCTION: LOGS 0x10049710
int COM_DXTN_CompressData(void *data, unsigned long w, unsigned long h, void *out, unsigned long *size, unsigned long fourcc)
{
    c_LogDds *dds = new c_LogDds;
    if (!dds->SetRgba(w, h, data)) {
        delete dds;
        return 0;
    }
    dds->Compress(fourcc);
    if (!dds->GetDxt(0, 0, out, (unsigned int *)size, 0)) {
        delete dds;
        return 0;
    }
    delete dds;
    return 1;
}

// STUB: LOGS 0x10049930 w * h * 4 is computed after the first test
int COM_DXTN_DeCompressData(void *data, unsigned long w, unsigned long h, void *out, unsigned long fourcc)
{
    c_LogDds *dds = new c_LogDds;
    if (!dds->SetDxt(w, h, data, fourcc)) {
        delete dds;
        return 0;
    }
    dds->DeCompress();
    fourcc = w * h * 4;
    if (dds->GetRgba(out, &fourcc)) {
        delete dds;
        return 1;
    }
    delete dds;
    return 0;
}
