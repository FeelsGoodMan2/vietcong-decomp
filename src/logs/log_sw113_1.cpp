// logs.dll: BF archive directory readers (versions 'ZBL\0' and 'ZBL\1').
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned __int64 u64;

#pragma pack(push, 4)
struct s_BFhead {               // 0x34 bytes
    ulong m_sig;                // +0x00  'BIGF'
    ulong m_ver;                // +0x04
    u64 m_total;                // +0x08
    ulong m_count;              // +0x10
    u64 m_dirPos;               // +0x14
    ulong m_dirSize;            // +0x1c
    ulong _20[3];
    FILETIME m_time;            // +0x2c
};
#pragma pack(pop)

struct s_BFdirItem {
    HANDLE m_f;                 // +0x00
    ulong _04;
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_10;                 // +0x10
    ulong m_14;                 // +0x14
    ulong m_18;                 // +0x18
    ulong _1c;
    ulong m_20;                 // +0x20
    ulong m_24;                 // +0x24
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_flag;               // +0x30
};

struct s_BFdir;

struct s_BFrec {                // version 0 record, name follows
    ulong m_d[10];
};

#pragma pack(push, 1)
struct s_BFrec1 {               // version 1 record, name follows
    unsigned short m_len;       // +0x00  bytes after this field
    ulong m_d[10];              // +0x02
};
#pragma pack(pop)

extern HANDLE g_110cb9f0;
extern unsigned char g_10173eec[16];

int LOG_100195a0(s_BFdir *dir, char *name, s_BFdirItem **out); // 0x100195a0
ulong FIO_Read(HANDLE f, void *buf, ulong n); // 0x1012f290
u64 FIO_SeekSet(HANDLE f, u64 pos); // 0x1012f2f0

// STUB: LOGS 0x1001b960 one lea operand order
int LOG_1001b960(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p)
{
    if (FIO_SeekSet(f, h->m_dirPos) != h->m_dirPos)
        return 0x10000006;
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, h->m_dirSize);
    if (!buf)
        return 0x10000001;
    if (FIO_Read(f, buf, h->m_dirSize) != h->m_dirSize) {
        HeapFree(g_110cb9f0, 0, buf);
        return 0x10000006;
    }
    unsigned int off = 0;
    for (unsigned int i = 0; i < h->m_count; i++) {
        s_BFrec *r = (s_BFrec *)(buf + off);
        char *name = buf + off + sizeof(s_BFrec);
        s_BFdirItem *item;
        if (!LOG_100195a0(dir, name, &item)) {
            HeapFree(g_110cb9f0, 0, buf);
            return 0x10000003;
        }
        if (item) {
            item->m_08 = r->m_d[0];
            item->m_0c = r->m_d[1];
            item->m_10 = r->m_d[2];
            item->m_14 = r->m_d[3];
            item->m_18 = r->m_d[4];
            item->m_20 = r->m_d[5];
            item->m_24 = r->m_d[6];
            item->m_28 = r->m_d[7];
            item->m_2c = r->m_d[8];
            item->m_flag = r->m_d[9] | (ulong)p;
            item->m_f = f;
        }
        off += strlen(name) + sizeof(s_BFrec) + 1;
    }
    HeapFree(g_110cb9f0, 0, buf);
    return 0;
}

// STUB: LOGS 0x1001baf0 logic complete, decrypt loop registers and one stack slot differ
int LOG_1001baf0(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p)
{
    if (FIO_SeekSet(f, h->m_dirPos) != h->m_dirPos)
        return 0x10000006;
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, h->m_dirSize);
    if (!buf)
        return 0x10000001;
    if (FIO_Read(f, buf, h->m_dirSize) != h->m_dirSize) {
        HeapFree(g_110cb9f0, 0, buf);
        return 0x10000006;
    }
    unsigned int off = 0;
    for (unsigned int i = 0; i < h->m_count; i++) {
        s_BFrec1 *r = (s_BFrec1 *)(buf + off);
        unsigned char *q = (unsigned char *)r + 2;
        unsigned int key = (unsigned char)r->m_len & 0xf;
        for (unsigned int n = r->m_len; n > 0; n--) {
            unsigned char c = *q;
            *q = g_10173eec[key] ^ c;
            key = c & 0xf;
            q++;
        }
        if (!r->m_d[8])
            r->m_d[8] = 2;
        s_BFdirItem *item;
        if (!LOG_100195a0(dir, (char *)r + sizeof(s_BFrec1), &item)) {
            HeapFree(g_110cb9f0, 0, buf);
            return 0x10000003;
        }
        if (item) {
            item->m_08 = r->m_d[0];
            item->m_0c = r->m_d[1];
            item->m_10 = r->m_d[2];
            item->m_14 = r->m_d[3];
            item->m_18 = r->m_d[4];
            item->m_20 = r->m_d[5];
            item->m_24 = r->m_d[6];
            item->m_28 = r->m_d[7];
            item->m_2c = r->m_d[8];
            item->m_flag = r->m_d[9] | (ulong)p;
            item->m_f = f;
        }
        off += r->m_len + 2;
    }
    HeapFree(g_110cb9f0, 0, buf);
    return 0;
}
