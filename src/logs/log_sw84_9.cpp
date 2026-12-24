// logs.dll: BF archive, reading from a file packed in blocks (with a one block cache).
#include <windows.h>

typedef unsigned __int64 u64;

struct s_BFbuf {                // 0x20
    u64 m_pos;                  // +0x00
    u64 m_ofs;                  // +0x08
    char *m_data;               // +0x10
    unsigned long m_len;        // +0x14
    unsigned long m_max;        // +0x18
};

struct s_BF_BF {
    void *m_f;                  // +0x00
    int _04;
    u64 m_base;                 // +0x08
    unsigned long m_attr;       // +0x10
    int _14[3];
    u64 m_size;                 // +0x20
    int _28[4];
    u64 m_pos;                  // +0x38
    s_BFbuf *m_buf;             // +0x40
};

struct s_BFblock {
    unsigned long m_magic;      // +0x00
    unsigned long m_csize;      // +0x04
    unsigned long m_size;       // +0x08
};

struct s_LZW;

extern HANDLE g_110cb9f0;

s_LZW *LOG_1008c730(char *src, unsigned long len, char *dst, unsigned long max); // 0x1008c730
void LOG_1008c7a0(s_LZW *s); // 0x1008c7a0
unsigned char LOG_1008cab0(s_LZW *s); // 0x1008cab0
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
unsigned long LOG_1012f290(void *f, void *buf, unsigned long n); // 0x1012f290
u64 LOG_1012f2f0(void *f, u64 pos); // 0x1012f2f0

// STUB: LOGS 0x10019810 96 %, complete logic; store order at init and write back (autopermute candidate)
unsigned long LOG_10019810(s_BF_BF *p, void *buf, unsigned long n)
{
    s_BFbuf *b = p->m_buf;
    if (b && p->m_pos >= b->m_pos && p->m_pos + n <= b->m_pos + b->m_len) {
        LOG_1012ef80(buf, b->m_data + ((unsigned long)p->m_pos - (unsigned long)b->m_pos), n);
        return n;
    }
    unsigned long left = n;
    char *dst = (char *)buf;
    u64 pos = p->m_pos;
    char *tmp = 0;
    unsigned long tmpMax = 0;
    u64 bpos;
    u64 ofs;
    char *data;
    unsigned long max;
    s_BFblock hdr;
    if (b && b->m_pos <= pos) {
        bpos = b->m_pos;
        ofs = b->m_ofs;
        data = b->m_data;
        max = b->m_max;
    } else {
        bpos = 0;
        ofs = 0;
        data = 0;
        max = 0;
    }
    while (left && pos < p->m_size) {
        if (LOG_1012f2f0(p->m_f, p->m_base + ofs) != p->m_base + ofs)
            goto fail;
        if (LOG_1012f290(p->m_f, &hdr, 12) != 12)
            goto fail;
        if (hdr.m_magic != 0x5d2e2e5b)
            goto fail;
        if (pos >= bpos && pos < bpos + hdr.m_size) {
            unsigned long take;
            if (b && b->m_pos == bpos) {
                unsigned long o = (unsigned long)pos - (unsigned long)b->m_pos;
                take = b->m_len - o;
                if (take > left)
                    take = left;
                LOG_1012ef80(dst, b->m_data + o, take);
            } else {
                if (!tmp || tmpMax < hdr.m_csize + 0x10) {
                    if (tmp)
                        HeapFree(g_110cb9f0, 0, tmp);
                    tmpMax = hdr.m_csize + 0x10;
                    tmp = (char *)HeapAlloc(g_110cb9f0, 0, tmpMax);
                    if (!tmp)
                        goto fail2;
                }
                char *out;
                if (pos == bpos && hdr.m_size <= left) {
                    out = dst;
                } else {
                    if (!data || max < hdr.m_size + 0x10) {
                        if (data)
                            HeapFree(g_110cb9f0, 0, data);
                        max = hdr.m_size + 0x10;
                        data = (char *)HeapAlloc(g_110cb9f0, 0, max);
                        if (!data)
                            goto fail;
                    }
                    out = data;
                }
                if (LOG_1012f290(p->m_f, tmp, hdr.m_csize) != hdr.m_csize)
                    goto fail;
                s_LZW *z = LOG_1008c730(out, hdr.m_size, tmp, hdr.m_csize);
                if (!z)
                    goto fail;
                unsigned char ok = LOG_1008cab0(z);
                LOG_1008c7a0(z);
                if (!ok)
                    goto fail;
                if (out == data) {
                    unsigned long o = (unsigned long)pos - (unsigned long)bpos;
                    take = hdr.m_size - o;
                    if (take > left)
                        take = left;
                    LOG_1012ef80(dst, out + o, take);
                } else {
                    take = hdr.m_size;
                }
            }
            dst += take;
            pos += take;
            left -= take;
        }
        bpos += hdr.m_size;
        ofs += hdr.m_csize + 12;
    }
    if (tmp) {
        HeapFree(g_110cb9f0, 0, tmp);
        tmp = 0;
    }
    if (b) {
        if (b->m_pos == bpos - hdr.m_size)
            return n - left;
    } else {
        if (!data)
            return n - left;
        b = (s_BFbuf *)HeapAlloc(g_110cb9f0, 0, sizeof(s_BFbuf));
        if (!b)
            goto fail;
        p->m_buf = b;
    }
    b->m_pos = bpos - hdr.m_size;
    b->m_max = max;
    b->m_data = data;
    b->m_len = hdr.m_size;
    b->m_ofs = ofs - hdr.m_csize - 12;
    return n - left;
fail:
    if (tmp)
        HeapFree(g_110cb9f0, 0, tmp);
fail2:
    if (data && (!b || b->m_data != data))
        HeapFree(g_110cb9f0, 0, data);
    return n - left;
}
