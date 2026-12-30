// logs.dll: unpacking the light map layers of an image and bleeding its colours.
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
};

struct s_lig_light {
    float m_r, m_g, m_b;        // +0x00
    int _0c[5];
    unsigned long m_20;         // +0x20
};

class c_RenDev {
public:
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define V100(p) V10(p##a) V10(p##b) V10(p##c) V10(p##d) V10(p##e) V10(p##f) V10(p##g) V10(p##h) V10(p##i) V10(p##j)
    V100(a)
    V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i)
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4();
    virtual s_lig_light *GetLight(int id); // +0x2e4
};

extern c_RenDev *g_1036f8a0;
extern s_IMG_desc *g_10372918;
extern unsigned char *g_10372910;
extern HANDLE g_110cb9f0;

void LG(unsigned long lvl, char *fmt, ...);
void LOG_10083950(unsigned char *alpha, int alphaPitch, int n, unsigned char **pp, unsigned char *src,
                  unsigned char *dst, int len, int pitch); // 0x10083950
void LOG_10083bc0(int n, s_lig_light **lights, unsigned char **pp, unsigned char *dst, int len, int val, int pitch); // 0x10083bc0

struct s_IMG_layer {
    int _00[7];
    unsigned char *m_data;      // +0x1c
    int _20;
};

struct s_IMG_layers {
    int _00[4];
    char m_10;                  // +0x10
    int _14;
    int m_w;                    // +0x18
    int m_h;                    // +0x1c
    int m_id;                   // +0x20
    unsigned int m_n;           // +0x24
    s_IMG_layer *m_layers;      // +0x28

    void M_10084490(unsigned char *buf, int pitch, int k, int val); // 0x10084490
    void M_100846a0(unsigned char *alpha, int alphaPitch, unsigned char *buf, int pitch, unsigned char *tmp, int rowBytes, int k); // 0x100846a0
};

static __forceinline void LOG_Unpack(unsigned char **pp, unsigned int total)
{
    unsigned char *d = *pp;
    unsigned char *buf = g_10372910;
    for (unsigned int i = 0; i < total;) {
        int c = (signed char)*d++;
        if (c < 0) {
            c = -c;
            memcpy(buf, d, c);
            buf += c;
            d += c;
        }
        else {
            memset(buf, *d, c);
            buf += c;
            d++;
        }
        i += c;
    }
    *pp = d;
}

#define ADD3(o) if (a[o]) { r += c[o]; g += c[(o) + 1]; b += c[(o) + 2]; cnt++; }

// STUB: LOGS 0x10083950 register allocation
void LOG_10083950(unsigned char *alpha, int alphaPitch, int n, unsigned char **pp, unsigned char *src,
                  unsigned char *dst, int len, int pitch)
{
    LOG_Unpack(pp, n * len);
    unsigned char *p = alpha;
    for (unsigned int j = len + 1; j; j--, src += 4, dst += 4, p += 4) {
        if (!*p)
            continue;
        unsigned char *a = p - alphaPitch - 4;
        unsigned char *c = src - pitch - 4;
        unsigned int r = 0, g = 0, b = 0, cnt = 0;
        if (a[0]) {
            r = c[0];
            g = c[1];
            b = c[2];
            cnt = 1;
        }
        a += 4;
        c += 4;
        ADD3(0)
        a += 4;
        c += 4;
        ADD3(0)
        c += pitch;
        a += alphaPitch;
        ADD3(0)
        a -= 4;
        c -= 4;
        ADD3(0)
        a -= 4;
        c -= 4;
        ADD3(0)
        c += pitch;
        a += alphaPitch;
        ADD3(0)
        a += 4;
        c += 4;
        ADD3(0)
        a += 4;
        c += 4;
        ADD3(0)
        dst[3] = 0xff;
        dst[0] = (unsigned char)(r / cnt);
        dst[1] = (unsigned char)(g / cnt);
        dst[2] = (unsigned char)(b / cnt);
    }
}

// STUB: LOGS 0x10083bc0 x87 scheduling and stack slots
void LOG_10083bc0(int n, s_lig_light **lights, unsigned char **pp, unsigned char *dst, int len, int val, int pitch)
{
    LOG_Unpack(pp, n * len);
    unsigned char *p = g_10372910;
    float r, g, b;
    for (unsigned int j = len; j; j--) {
        unsigned char *s = p;
        for (unsigned int i = 0; i < (unsigned int)n; i++, s += len) {
            float f = (float)*s * 0.00392156886f;
            if (i == 0) {
                r = f * g_10372918->m_18.x + g_10372918->m_0.x;
                g = f * g_10372918->m_18.y + g_10372918->m_0.y;
                b = f * g_10372918->m_18.z + g_10372918->m_0.z;
            }
            else {
                s_lig_light *l = lights[i - 1];
                if (!(l->m_20 & 0x80000000)) {
                    r = f * l->m_r + r;
                    g = f * l->m_g + g;
                    b = f * l->m_b + b;
                }
            }
        }
        p++;
        if (r > 1.0f)
            r = 1.0f;
        if (g > 1.0f)
            g = 1.0f;
        if (b > 1.0f)
            b = 1.0f;
        if (r < 0.0f)
            r = 0.0f;
        if (g < 0.0f)
            g = 0.0f;
        if (b < 0.0f)
            b = 0.0f;
        *dst++ = (unsigned char)(int)(r * 255.0f);
        *dst++ = (unsigned char)(int)(g * 255.0f);
        *dst++ = (unsigned char)(int)(b * 255.0f);
        *dst++ = (unsigned char)val;
    }
}

struct s_IMG_edge {
    int x;
    int y;
    unsigned char *p;
};

// STUB: LOGS 0x10083e10 register allocation
void LOG_10083e10(unsigned char *dst, int dstPitch, unsigned char *alpha, int alphaPitch, int pitch, int w, int h, int passes)
{
    s_IMG_edge *mem = (s_IMG_edge *)operator new(w * h * sizeof(s_IMG_edge) * 2);
    int count = 0;
    s_IMG_edge *out = mem + w * h;
    s_IMG_edge *list = mem;
    int xmax = w - 1;
    int ymax = h - 1;
    {
        unsigned char *arow = alpha + alphaPitch + 8;
        unsigned char *crow = dst + pitch + 8;
        s_IMG_edge *e = mem;
        for (int y = 1; y < ymax; y++, crow += dstPitch, arow += alphaPitch) {
            unsigned char *a = arow;
            for (int x = 1; x < xmax; x++, a += 4) {
                if (a[0] && (!a[4] || !a[-4] || !a[alphaPitch] || !a[-alphaPitch])) {
                    e->x = x;
                    e->y = y;
                    e->p = a + (crow - arow);
                    count++;
                    e++;
                }
            }
        }
    }
    if (count) {
        int pass = passes;
        do {
            s_IMG_edge *o = out;
            int num = 0;
            s_IMG_edge *e = list;
            for (int i = count; i; i--, e++) {
                unsigned char *a = e->p + 3;
                if (e->x < xmax && !a[4]) {
                    unsigned char *q = e->p + 4;
                    o->p = q;
                    *(unsigned long *)q = *(unsigned long *)e->p;
                    o->x = e->x + 1;
                    o->y = e->y;
                    o++;
                    num++;
                }
                if (e->x > 0 && !a[-4]) {
                    unsigned char *q = e->p - 4;
                    o->p = q;
                    *(unsigned long *)q = *(unsigned long *)e->p;
                    o->x = e->x - 1;
                    o->y = e->y;
                    o++;
                    num++;
                }
                if (e->y < ymax && !a[alphaPitch]) {
                    unsigned char *q = e->p + dstPitch;
                    o->p = q;
                    *(unsigned long *)q = *(unsigned long *)e->p;
                    o->x = e->x;
                    o->y = e->y + 1;
                    o++;
                    num++;
                }
                if (e->y > 0 && !a[-alphaPitch]) {
                    unsigned char *q = e->p - dstPitch;
                    o->p = q;
                    *(unsigned long *)q = *(unsigned long *)e->p;
                    o->x = e->x;
                    o->y = e->y - 1;
                    o++;
                    num++;
                }
            }
            s_IMG_edge *t = list;
            list = out;
            out = t;
            pass--;
            count = num;
            if (!num)
                break;
        } while (pass);
    }
    operator delete(mem);
}

static __forceinline int LOG_RowSkip(unsigned char *&d, s_IMG_layers *o)
{
    int skip = 0;
    int c;
    do {
        c = (signed char)*d++;
        skip += c;
    } while ((c == 0x7f || c == -0x80) && o->m_10);
    return skip;
}

// FUNCTION: LOGS 0x10084490
void s_IMG_layers::M_10084490(unsigned char *buf, int pitch, int k, int val)
{
    unsigned char *d = m_layers[k].m_data;
    unsigned int n = *d++;
    int x = *(unsigned short *)d;
    d += 2;
    int y = *(unsigned short *)d;
    d += 2;
    int rows = *(unsigned short *)d;
    d += 2;
    s_lig_light *lights[255];
    if (n) {
        d++;
        for (unsigned int i = 1; i < n; i++) {
            lights[i - 1] = g_1036f8a0->GetLight(*d);
            d++;
            if (!lights[i - 1]) {
                LG(1, "Missing light for LMaps");
                return;
            }
        }
    }
    unsigned char *p = buf + y * pitch + x * 4;
    g_10372910 = (unsigned char *)HeapAlloc(g_110cb9f0, 0, m_w * n);
    if (rows) {
        int len = *(unsigned short *)d;
        d += 2;
        rows--;
        LOG_10083bc0(n, lights, &d, p, len, val, pitch);
        if (rows) {
            p += LOG_RowSkip(d, this) * 4;
            len = *(unsigned short *)d;
            d += 2;
            while (1) {
                p += pitch;
                LOG_10083bc0(n, lights, &d, p, len, val, pitch);
                rows--;
                if (!rows)
                    break;
                int skip = LOG_RowSkip(d, this);
                len = *(unsigned short *)d;
                d += 2;
                p += skip * 4;
            }
        }
    }
    if (g_10372910) {
        HeapFree(g_110cb9f0, 0, g_10372910);
        g_10372910 = 0;
    }
}

// FUNCTION: LOGS 0x100846a0
void s_IMG_layers::M_100846a0(unsigned char *alpha, int alphaPitch, unsigned char *buf, int pitch, unsigned char *tmp, int rowBytes, int k)
{
    unsigned char *d = m_layers[k].m_data;
    unsigned int n = *d++;
    int x = *(unsigned short *)d;
    d += 2;
    int y = *(unsigned short *)d;
    d += 2;
    int rows = *(unsigned short *)d;
    d += 2;
    d += n;
    unsigned char *src = buf + y * pitch + x * 4;
    unsigned char *dst = tmp + y * rowBytes + x * 4;
    unsigned char *a = alpha + y * alphaPitch + x * 4;
    g_10372910 = (unsigned char *)HeapAlloc(g_110cb9f0, 0, m_w * n);
    if (rows) {
        int len = *(unsigned short *)d;
        d += 2;
        rows--;
        LOG_10083950(a, alphaPitch, n, &d, src, dst, len, pitch);
        if (rows) {
            int skip = LOG_RowSkip(d, this);
            src += skip * 4;
            dst += skip * 4;
            a += skip * 4;
            len = *(unsigned short *)d;
            d += 2;
            while (1) {
                src += pitch;
                dst += rowBytes;
                a += alphaPitch;
                LOG_10083950(a, alphaPitch, n, &d, src, dst, len, pitch);
                rows--;
                if (!rows)
                    break;
                skip = LOG_RowSkip(d, this);
                len = *(unsigned short *)d;
                d += 2;
                src += skip * 4;
                dst += skip * 4;
                a += skip * 4;
            }
        }
    }
    if (g_10372910) {
        HeapFree(g_110cb9f0, 0, g_10372910);
        g_10372910 = 0;
    }
}
