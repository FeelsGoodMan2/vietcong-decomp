// logs.dll: DDS texture with mipmaps.
#include <stddef.h>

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
    void Release(); // 0x10048860
    int SetDxt(unsigned int w, unsigned int h, void *data, unsigned int fourcc);
    int GetDxt(unsigned int *w, unsigned int *h, void *buf, unsigned int *size, unsigned int *fourcc);
    int DeCompress();
    int Load(char *name, int headerOnly, unsigned int skip);
    int Compress(unsigned int fourcc);
};

// FUNCTION: LOGS 0x10048860
inline void c_LogDds::Release()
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

// FUNCTION: LOGS 0x100488c0
int c_LogDds::SetDxt(unsigned int w, unsigned int h, void *data, unsigned int fourcc)
{
    Release();
    if (fourcc == DXT1 || fourcc == DXT2 || fourcc == DXT3 || fourcc == DXT4 || fourcc == DXT5) {
        if (!(w & 3) && !(h & 3)) {
            unsigned int size = BlockBytes(fourcc) * (w >> 2) * (h >> 2);
            m_dxt = (unsigned char *)LOG_1012f5b0(size);
            if (m_dxt) {
                m_dxtSize = size;
                m_w = w;
                m_h = h;
                m_fourcc = fourcc;
                LOG_1012ef80(m_dxt, data, size);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x100489c0
int c_LogDds::GetDxt(unsigned int *w, unsigned int *h, void *buf, unsigned int *size, unsigned int *fourcc)
{
    if (m_dxt) {
        if (!size)
            return 0;
        if (w)
            *w = m_w;
        if (h)
            *h = m_h;
        if (fourcc)
            *fourcc = m_fourcc;
        unsigned int n = BlockBytes(m_fourcc) * (m_h >> 2) * (m_w >> 2);
        if (buf && *size >= n) {
            LOG_1012ef80(buf, m_dxt, n);
            *size = n;
            return 1;
        }
        *size = n;
        return 0;
    }
    if (size)
        *size = 0;
    return 0;
}

// FUNCTION: LOGS 0x10048a70
int c_LogDds::DeCompress()
{
    s_LogColor px[16];
    unsigned int x, y, i;
    unsigned int pos = 0;
    if (!m_dxt)
        return 0;
    if (m_rgba)
        LOG_1012f5d0(m_rgba);
    m_rgba = (s_LogColor *)LOG_1012f5b0(m_w * m_h * 4);
    for (y = 0; y < m_h >> 2; y++) {
        for (x = 0; x < m_w >> 2; x++) {
            switch (m_fourcc) {
            case DXT1:
                pos += LOG_100481a0(px, m_dxt + pos);
                break;
            case DXT2:
                pos += LOG_100483d0(px, m_dxt + pos);
                break;
            case DXT3:
                pos += LOG_100483d0(px, m_dxt + pos);
                break;
            case DXT4:
                pos += LOG_100485c0(px, m_dxt + pos);
                break;
            case DXT5:
                pos += LOG_100485c0(px, m_dxt + pos);
                break;
            }
            for (i = 0; i < 16; i++)
                m_rgba[(i & 3) + (x * 4 + (y * 4 + (i >> 2)) * m_w)] = px[i];
        }
    }
    return 1;
}

// STUB: LOGS 0x10048c70 complete logic; ebx/edi swapped, header fields reloaded
int c_LogDds::Load(char *name, int headerOnly, unsigned int skip)
{
    void *f;
    s_LogDdsHeader hdr;
    unsigned long t;
    unsigned int n, size, y, pos, i;
    int alpha;
    c_LogDds *p;
    f = BF_FileOpen(name, 0);
    if (!f)
        return 0;
    if ((unsigned long)BF_FileSize(f) < 0x80) {
        BF_FileClose(f);
        return 0;
    }
    LOG_101306a0(m_name, name);
    BF_FileRead(f, &t, 4);
    if (t != 0x20534444) {
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &hdr, sizeof(hdr));
    Release();
    m_w = hdr.m_width;
    m_h = hdr.m_height;
    m_fourcc = hdr.m_fourcc;
    unsigned int flags = hdr.m_flags;
    if (flags & 0x20000) {
        m_mips = hdr.m_mips;
        n = hdr.m_mips;
    } else {
        m_mips = 0;
        n = 1;
    }
    if (flags & 8) {
        size = hdr.m_pitch * m_h;
    } else {
        switch (m_fourcc) {
        case DXT1:
            size = (m_h >> 2) * (m_w >> 2) * 8;
            break;
        case DXT2:
        case DXT3:
        case DXT4:
        case DXT5:
            size = (m_h >> 2) * (m_w >> 2) * 16;
            break;
        default:
            size = hdr.m_pitch;
            break;
        }
    }
    if (skip) {
        if (skip >= n) {
            BF_FileClose(f);
            return 0;
        }
        pos = 0x80;
        for (i = 0; i < skip; i++) {
            if (hdr.m_fourcc == 0) {
                size = m_h * m_w * 4;
            } else {
                unsigned int b = BlockBytes(hdr.m_fourcc);
                if (size < b)
                    size = b;
            }
            pos += size;
            m_w >>= 1;
            m_h >>= 1;
            size >>= 2;
            n--;
        }
        BF_FileSeek(f, pos);
    }
    if (headerOnly) {
        BF_FileClose(f);
        return 1;
    }
    alpha = hdr.m_pfFlags & 1;
    p = this;
    while (n--) {
        if (m_fourcc == 0) {
            size = p->m_w * p->m_h * 4;
            unsigned int step = hdr.m_bits >> 3;
            p->m_rgba = (s_LogColor *)LOG_1012f5b0(size);
            unsigned char *tmp = new unsigned char[size * 4 + 16];
            unsigned char *s = tmp;
            BF_FileRead(f, tmp, size);
            for (y = 0; y < p->m_h; y++) {
                for (t = 0; t < p->m_w; t++) {
                    unsigned int c = *(unsigned int *)s;
                    s_LogColor *d = &p->m_rgba[p->m_w * y + t];
                    s += step;
                    d->b = c >> 16;
                    d->g = c >> 8;
                    d->r = c;
                    d->a = c >> 24;
                    if (!alpha)
                        p->m_rgba[p->m_w * y + t].a = 0xff;
                }
            }
            delete[] tmp;
        } else {
            unsigned int b = BlockBytes(m_fourcc);
            if (size < b)
                size = b;
            p->m_dxtSize = size;
            p->m_dxt = (unsigned char *)LOG_1012f5b0(size);
            t = BF_FileRead(f, p->m_dxt, p->m_dxtSize);
            if (t != p->m_dxtSize)
                return 1;
        }
        if (n) {
            p->m_next = new c_LogDds;
            p->m_next->m_w = p->m_w >> 1;
            p->m_next->m_h = p->m_h >> 1;
            p->m_next->m_mips = n - 1;
            p->m_next->m_fourcc = m_fourcc;
            p = p->m_next;
            size >>= 2;
        }
    }
    BF_FileClose(f);
    return 1;
}

// FUNCTION: LOGS 0x100490e0
int c_LogDds::Compress(unsigned int fourcc)
{
    s_LogColor px[16];
    unsigned int x, y, i, w, h, pos;
    c_LogDds *p = this;
    c_LogDds *prev = this;
    if (!fourcc)
        return 0;
    while (p) {
        p->m_fourcc = fourcc;
        if (p->m_w >= 4 && p->m_h >= 4) {
            pos = 0;
            w = p->m_w >> 2;
            h = p->m_h >> 2;
            p->m_dxtSize = BlockBytes(fourcc) * h * w;
            if (p->m_dxt)
                LOG_1012f5d0(p->m_dxt);
            p->m_dxt = (unsigned char *)LOG_1012f5b0(p->m_dxtSize);
            if (!p->m_dxt)
                return 0;
            for (y = 0; y < h; y++) {
                for (x = 0; x < w; x++) {
                    for (i = 0; i < 16; i++)
                        px[i] = p->m_rgba[(i & 3) + (x * 4 + (y * 4 + (i >> 2)) * p->m_w)];
                    switch (fourcc) {
                    case DXT1:
                        pos += LOG_100475a0(px, p->m_dxt + pos);
                        break;
                    case DXT2:
                        pos += LOG_10047980(px, p->m_dxt + pos, 1);
                        break;
                    case DXT3:
                        pos += LOG_10047980(px, p->m_dxt + pos, 0);
                        break;
                    case DXT4:
                        pos += LOG_10047d00(px, p->m_dxt + pos, 1);
                        break;
                    case DXT5:
                        pos += LOG_10047d00(px, p->m_dxt + pos, 0);
                        break;
                    }
                }
            }
            prev = p;
        } else {
            p->m_dxtSize = prev->m_dxtSize;
            if (p->m_dxt)
                LOG_1012f5d0(p->m_dxt);
            p->m_dxt = (unsigned char *)LOG_1012f5b0(prev->m_dxtSize);
            if (prev->m_dxt)
                LOG_1012ef80(p->m_dxt, prev->m_dxt, prev->m_dxtSize);
        }
        p = p->m_next;
    }
    return 1;
}
