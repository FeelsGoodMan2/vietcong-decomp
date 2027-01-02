// logs.dll: BF_* file system: opening a file (disk or archive), scanning a directory, packing a file.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned __int64 u64;

struct s_BF_BF {                // 0x48 bytes, one open file
    HANDLE m_f;                 // +0x00
    ulong m_04;
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_attr;               // +0x10
    FILETIME m_time;            // +0x14
    ulong m_1c;
    u64 m_size;                 // +0x20
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34;
    ulong m_38[4];              // +0x38
};

struct s_BFdirItem {
    ulong m_id;                 // +0x00  archive
    ulong m_04;
    ulong m_08;                 // +0x08
    ulong m_0c;                 // +0x0c
    ulong m_attr;               // +0x10
    FILETIME m_time;            // +0x14
    ulong m_1c;
    u64 m_size;                 // +0x20
    ulong m_28;                 // +0x28
    ulong m_2c;                 // +0x2c
    ulong m_30;                 // +0x30
    ulong m_34[4];
    char m_name[4];             // +0x44
};

struct s_BFdir {
    unsigned int m_n;           // +0x00
    s_BFdirItem **m_item;       // +0x04
    unsigned int m_maxBytes;    // +0x08
    char *m_buf;                // +0x0c
    unsigned int m_commit;      // +0x10
    unsigned int m_used;        // +0x14
};

struct s_BFitem {
    HANDLE m_f;                 // +0x00
    ulong m_flag;               // +0x04
    ulong m_mode;               // +0x08
    unsigned short *m_name;     // +0x0c
};

struct s_WTab;

struct s_LZW {
    int _00[4];
    char *m_out;                // +0x10
    ulong m_outMax;             // +0x14
    ulong m_outPos;             // +0x18
    char *m_in;                 // +0x1c
    ulong m_inLen;              // +0x20
    ulong m_inPos;              // +0x24
    int _28[3];
    ulong m_srcSize;            // +0x34
    ulong m_packSize;           // +0x38
};

extern HANDLE g_110cb9f0;
extern s_BFdir g_10241040;
extern u64 g_10241068;          // bytes in all files
extern int g_10241034;
extern int g_10241070;
extern int g_10241074;
extern int g_10241078;
extern int g_10241084;
extern s_WTab *g_10241090;
extern int g_10241094;
extern char g_10241098[];

int LOG_100193d0(void *f, s_BF_BF *p); // 0x100193d0
int LOG_100194d0(char *name, unsigned int *idx); // 0x100194d0
int LOG_100195a0(s_BFdir *dir, char *name, s_BFdirItem **out); // 0x100195a0
s_LZW *LOG_1008c730(char *src, ulong len, char *dst, ulong max); // 0x1008c730
void LOG_1008c7a0(s_LZW *s); // 0x1008c7a0
unsigned char LOG_1008c810(s_LZW *s); // 0x1008c810
void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
HANDLE FIO_OpenRead(char *name, ulong mode); // 0x1012f190
HANDLE FIO_OpenReadW(unsigned short *name, ulong mode); // 0x1012f1d0
ulong FIO_Read(HANDLE f, void *buf, ulong n); // 0x1012f290
ulong FIO_Write(HANDLE f, void *buf, ulong n); // 0x1012f2c0
u64 FIO_Size(HANDLE f); // 0x1012f390
int LOG_10130570(HANDLE f); // 0x10130570
void LOG_10130670(void *p, ulong n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
int LOG_10130dd0(s_WTab *t, ulong id, s_BFitem **item); // 0x10130dd0
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
unsigned long LOG_1001b650(char *path, char *mask, unsigned int n, unsigned long a, unsigned long b); // 0x1001b650

// STUB: LOGS 0x10019ce0 register allocation and block layout of the two search paths
void *LOG_10019ce0(char *name, unsigned long mode, int flag)
{
    char *fname = 0;
    if (!name)
        return 0;
    ulong direct = mode & 0x40000000;
    for (;;) {
        char full[260];
        LOG_101306a0(full, name);
        HANDLE f = 0;
        char search = 1;
        LOG_1012f0a0(full);
        if (full[1] == ':' || (full[0] == '\\' && full[1] == '\\'))
            search = 0;
        if (direct == 0x40000000)
            search = 0;
        unsigned int idx;
        int type = 0;
        if (!g_10241074 && search) {
            idx = 2;
            if (LOG_100194d0(full, &idx))
                type = 2;
            else {
                if (!g_10241078) {
                    f = FIO_OpenRead(name, mode);
                    fname = name;
                    if (f)
                        type = 1;
                }
                if (!type) {
                    LOG_101306a0(g_10241098 + g_10241034, name);
                    f = FIO_OpenRead(g_10241098, mode);
                    fname = g_10241098;
                    if (f)
                        type = 1;
                }
            }
        } else {
            if (g_10241078) {
                if (!search) {
                    f = FIO_OpenRead(name, mode);
                    fname = name;
                }
            } else {
                f = FIO_OpenRead(name, mode);
                fname = name;
                if (!f) {
                    LOG_101306a0(g_10241098 + g_10241034, name);
                    f = FIO_OpenRead(g_10241098, mode);
                    fname = g_10241098;
                }
            }
            if (f)
                type = 1;
            else if (search) {
                idx = 2;
                if (LOG_100194d0(full, &idx))
                    type = 2;
            }
        }
        if (type) {
            s_BF_BF *p = new s_BF_BF;
            if (!p)
                return 0;
            LOG_10130670(p, sizeof(s_BF_BF));
            switch (type) {
            case 2: {
                s_BFdirItem *it = g_10241040.m_item[idx];
                HANDLE h;
                if (mode & 2) {
                    s_BFitem *item;
                    if (LOG_10130dd0(g_10241090, it->m_id, &item))
                        return 0;
                    unsigned short *w = item->m_name;
                    HANDLE g = 0;
                    if (g_10241094)
                        g = FIO_OpenReadW(w, 2);
                    else {
                        char a[260];
                        int r = WideCharToMultiByte(CP_OEMCP, 0, w, LOG_10130ca0(w), a, 260, 0, 0);
                        if (r) {
                            a[r] = 0;
                            g = FIO_OpenRead(a, 2);
                        }
                    }
                    f = g;
                    LOG_10130e30(g_10241090, it->m_id);
                    if (!g)
                        return 0;
                    h = g;
                } else {
                    f = (HANDLE)g_10241070++;
                    h = (HANDLE)it->m_id;
                }
                if (!LOG_100193d0(f, p)) {
                    delete p;
                    return 0;
                }
                p->m_08 = it->m_08;
                p->m_0c = it->m_0c;
                p->m_size = it->m_size;
                p->m_28 = it->m_28;
                p->m_2c = it->m_2c;
                p->m_attr = it->m_attr;
                p->m_30 = it->m_30;
                p->m_f = h;
                p->m_time = it->m_time;
                break;
            }
            case 1: {
                if (!LOG_100193d0(f, p)) {
                    delete p;
                    LOG_10130570(f);
                    return 0;
                }
                p->m_size = FIO_Size(f);
                p->m_2c = 0;
                p->m_attr = 0x20;
                p->m_f = f;
                WIN32_FILE_ATTRIBUTE_DATA d;
                if (GetFileAttributesExA(fname, GetFileExInfoStandard, &d)) {
                    p->m_attr = d.dwFileAttributes;
                    p->m_time = d.ftLastWriteTime;
                }
                break;
            }
            }
            return f;
        }
        if (!flag)
            return 0;
        int r;
        if (g_10241084 && MessageBoxA(0, name, "File not found!", 0x2005) == IDRETRY)
            r = 0x20000000;
        else
            r = 0x20000001;
        idx = r;
        if (r != 0x20000000)
            return 0;
    }
}

// FUNCTION: LOGS 0x1001a9f0
int LOG_1001a9f0(HANDLE f, char *name, u64 *size)
{
    u64 total = 0;
    HANDLE h = FIO_OpenRead(name, 0);
    if (!h)
        return 0;
    u64 rem = FIO_Size(h);
    u64 srcSize = rem;
    u64 left = rem;
    ulong n;
    if (rem > 0x90000)
        n = 0x90000;
    else
        n = (ulong)rem;
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, n * 3 + 0xc);
    if (!buf) {
        LOG_10130570(h);
        return 0;
    }
    char *out = buf + n;
    s_LZW *l = LOG_1008c730(buf, n, out, n * 2 + 0xc);
    if (!l) {
        LOG_10130570(h);
        return 0;
    }
    int more = 1;
    int ok = 1;
    l->m_inPos = l->m_inLen;
    int first = 1;
    u64 next = 0x20000;
    while (more) {
        if (!left)
            break;
        if ((l->m_inPos > 0x10000 && rem) || first) {
            first = 0;
            ulong keep = l->m_inLen - l->m_inPos;
            LOG_1012ef80(l->m_in, l->m_in + l->m_inPos, keep);
            ulong get;
            if (rem > l->m_inPos)
                get = l->m_inPos;
            else {
                get = (ulong)rem;
                l->m_inLen = get + keep;
            }
            FIO_Read(h, l->m_in + keep, get);
            l->m_inPos = 0;
            rem -= get;
        }
        ulong pos = l->m_outPos;
        l->m_outPos = pos + 0xc;
        more = LOG_1008c810(l);
        *(ulong *)(out + pos) = 0x5d2e2e5b;
        *(ulong *)(out + pos + 4) = l->m_packSize;
        *(ulong *)(out + pos + 8) = l->m_srcSize;
        left -= l->m_srcSize;
        total += l->m_packSize + 0xc;
        if (l->m_outPos > l->m_outMax >> 1 || !left) {
            FIO_Write(f, l->m_out, l->m_outPos);
            l->m_outPos = 0;
        }
        if (total > next) {
            u64 done = srcSize - left;
            if (total * 100 / done > 110) {
                ok = 0;
                break;
            }
            if (total >= srcSize) {
                ok = 0;
                break;
            }
            next += 0x10000;
        }
    }
    if (!ok)
        OutputDebugStringA("110% optimimalization\n");
    LOG_1008c7a0(l);
    HeapFree(g_110cb9f0, 0, buf);
    LOG_10130570(h);
    *size = ok ? total : 0xffffffff;
    return more;
}

// FUNCTION: LOGS 0x1001b650
unsigned long LOG_1001b650(char *path, char *mask, unsigned int n, unsigned long a, unsigned long b)
{
    char buf[260];
    WIN32_FIND_DATAA fd;
    s_BFdirItem *it;
    HANDLE h;
    unsigned int len = LOG_101306a0(buf, path);
    if (b & 1) {
        LOG_101306a0(&buf[len], "*.*");
        h = FindFirstFileA(buf, &fd);
        if (h == INVALID_HANDLE_VALUE)
            return 0x10000009;
        do {
            if ((fd.dwFileAttributes & 0x10) == 0x10 && fd.cFileName[0] != '.') {
                unsigned int l = LOG_101306a0(&buf[len], fd.cFileName);
                buf[len + l] = '\\';
                buf[len + l + 1] = 0;
                LOG_1001b650(buf, mask, n, a, b);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    LOG_101306a0(&buf[len], mask);
    h = FindFirstFileA(buf, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if ((fd.dwFileAttributes & 0x10) == 0x10)
                continue;
            LOG_101306a0(&buf[len], fd.cFileName);
            if (LOG_100195a0(&g_10241040, buf, &it)) {
                if (it) {
                    it->m_attr = fd.dwFileAttributes;
                    it->m_size = (u64)fd.nFileSizeHigh * ((u64)1 << 32) + fd.nFileSizeLow;
                    it->m_time = fd.ftLastWriteTime;
                    it->m_28 = 0;
                    it->m_2c = a;
                    it->m_30 = n;
                    g_10241068 += it->m_size;
                }
            } else {
                return 0x10000003;
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    return 0;
}
