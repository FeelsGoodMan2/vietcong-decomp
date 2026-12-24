// logs.dll: composing a layered image into a locked buffer and bleeding the colours.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_IMG_desc {
    c_Vector3 m_0;              // +0x00
    int _0c[3];
    c_Vector3 m_18;             // +0x18

    void Set(c_Vector3 a, c_Vector3 b) { m_0 = a; m_18 = b; }
};

class c_RenDev {
public:
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define V100(p) V10(p##a) V10(p##b) V10(p##c) V10(p##d) V10(p##e) V10(p##f) V10(p##g) V10(p##h) V10(p##i) V10(p##j)
    V100(a)
    V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i) V10(j)
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5();
    virtual void GetDesc(int id, s_IMG_desc *d); // +0x310
};

extern c_RenDev *g_1036f8a0;
extern s_IMG_desc *g_10372918;
extern HANDLE g_110cb9f0;

void LOG_10083e10(unsigned char *dst, int dstPitch, unsigned char *alpha, int alphaPitch, int pitch, int w, int h, int passes); // 0x10083e10

struct s_IMG_layers {
    int _00[6];
    int m_w;                    // +0x18
    int m_h;                    // +0x1c
    int m_id;                   // +0x20
    unsigned int m_n;           // +0x24

    void M_10084040(unsigned char *buf, int pitch, int flags);
    void M_10084490(unsigned char *buf, int pitch, int k, int val); // 0x10084490
    void M_100846a0(unsigned char *alpha, int alphaPitch, unsigned char *buf, int pitch, unsigned char *tmp, int rowBytes, int k); // 0x100846a0
};

#define COPY3(o) { a[0] = 0xf0; c[0] = c[(o)]; c[1] = c[(o) + 1]; c[2] = c[(o) + 2]; }
#define SET(v) ((v) && (v) != 0xf0)

// STUB: LOGS 0x10084040 by-value vector temporaries not reproduced (frame 0x44 vs 0x5c), loop slots differ
void s_IMG_layers::M_10084040(unsigned char *buf, int pitch, int flags)
{
    s_IMG_desc *g = g_10372918;
    s_IMG_desc d;
    g_1036f8a0->GetDesc(m_id, &d);
    g->Set(d.m_0, d.m_18);

    unsigned char *tmp;
    int rowBytes;
    int copy = flags & 1;
    if (copy) {
        rowBytes = m_w * 4;
        tmp = (unsigned char *)HeapAlloc(g_110cb9f0, 0, m_h * rowBytes);
    }
    unsigned char *p = buf;
    for (int y = 0; y < m_h; y++, p += pitch)
        memset(p, 0, pitch);
    for (unsigned int k = 0; k < m_n; k++)
        if (k & 1)
            M_10084490(buf, pitch, k, 0xff);
        else
            M_10084490(buf, pitch, k, 0xfe);
    unsigned char *alpha = buf + 3;
    if (copy) {
        unsigned char *t = tmp;
        unsigned char *s = buf;
        for (int i = 0; i < m_h; i++, s += pitch) {
            memcpy(t, s, rowBytes);
            t += rowBytes;
        }
        for (unsigned int j = 0; j < m_n; j++)
            M_100846a0(alpha, pitch, buf, pitch, tmp, rowBytes, j);
        t = tmp;
        unsigned char *o = buf;
        for (int m = 0; m < m_h; m++, o += pitch) {
            memcpy(o, t, rowBytes);
            t += rowBytes;
        }
        if (tmp)
            HeapFree(g_110cb9f0, 0, tmp);
    }
    int h1 = m_h - 1;
    int w1 = m_w - 1;
    if (flags & 2) {
        LOG_10083e10(buf, pitch, alpha, pitch, pitch, w1, h1, 6);
        return;
    }
    unsigned char *crow = buf + pitch + 4;
    unsigned char *arow = alpha + pitch + 4;
    for (int yy = 1; yy < h1; yy++, crow += pitch, arow += pitch) {
        unsigned char *c = crow;
        unsigned char *a = arow;
        for (int x = 1; x < w1; x++, c += 4, a += 4) {
            if (a[0])
                continue;
            if (SET(a[4]))
                COPY3(4)
            else if (SET(a[-4]))
                COPY3(-4)
            else if (SET(a[pitch]))
                COPY3(pitch)
            else if (SET(a[-pitch]))
                COPY3(-pitch)
            else {
                unsigned char br = a[pitch + 4];
                if (SET(br))
                    COPY3(pitch + 4)
                else {
                    unsigned char ul = a[-pitch - 4];
                    if (SET(ul))
                        COPY3(-pitch - 4)
                    else if (SET(a[pitch - 4]))
                        COPY3(pitch - 4)
                    else if (SET(a[-pitch + 4]))
                        COPY3(-pitch + 4)
                    else if (br == 0xff)
                        COPY3(pitch + 4)
                    else if (ul == 0xfe)
                        COPY3(-pitch - 4)
                }
            }
        }
    }
}
