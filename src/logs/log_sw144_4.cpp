// logs.dll: BF_FindFirstFileOffline: search inside an archive that is not loaded.
#include <windows.h>

typedef unsigned long ulong;
typedef unsigned __int64 u64;

#pragma pack(push, 4)
struct s_BFhead {               // 0x34 bytes
    ulong m_sig;                // +0x00  'BIGF'
    ulong m_ver;                // +0x04
    u64 m_total;                // +0x08  size of the archive
    ulong _10[9];
};
#pragma pack(pop)

struct s_BFdir {                // 0x50 bytes
    unsigned int m_n;           // +0x00
    void **m_item;              // +0x04
    unsigned int m_maxBytes;    // +0x08
    char *m_buf;                // +0x0c
    unsigned int m_commit;      // +0x10
    unsigned int m_used;        // +0x14
    int _18[8];
    int m_38;                   // +0x38
    int m_3c;                   // +0x3c
    ulong m_40;                 // +0x40
    int _44[3];
};

struct s_BFunpack;
struct s_BFopen;

struct s_BF_FindFile {
    unsigned int m_size;        // +0x00
    unsigned int m_pos;         // +0x04
    unsigned char *m_buf;       // +0x08
    int m_0c;                   // +0x0c
};

extern HANDLE g_110cb9f0;
extern s_BFdir g_10241040;
extern s_BFopen *g_10241058;
extern ulong g_10241080;
extern int g_1024119c;

int LOG_10018f90(s_BFunpack *p); // 0x10018f90
int LOG_1001b960(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001b960
int LOG_1001baf0(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001baf0
int LOG_1001c8f0(s_BFdir *dir, char *mask, int sub, s_BF_FindFile *ff); // 0x1001c8f0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
HANDLE FIO_OpenRead(char *name, ulong mode); // 0x1012f190
ulong FIO_Read(HANDLE f, void *buf, ulong n); // 0x1012f290
u64 FIO_Size(HANDLE f); // 0x1012f390
int LOG_10130570(HANDLE f); // 0x10130570
void LOG_10130670(void *p, ulong n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0

inline char *BF_NextName(s_BF_FindFile *ff)
{
    if (ff && ff->m_buf) {
        if (ff->m_pos < ff->m_size) {
            unsigned char n = ff->m_buf[ff->m_pos];
            char *r = (char *)ff->m_buf + ff->m_pos + 1;
            ff->m_pos += n + 2;
            return r;
        }
        VirtualFree(ff->m_buf, 0, MEM_RELEASE);
        ff->m_buf = 0;
    }
    return 0;
}

// frees the directory of the loaded archives
inline void BF_FreeDir()
{
    VirtualFree(g_10241040.m_buf, g_10241040.m_commit, MEM_DECOMMIT);
    VirtualFree(g_10241040.m_buf, 0, MEM_RELEASE);
    if (g_10241040.m_item) {
        HeapFree(g_110cb9f0, 0, g_10241040.m_item);
        g_10241040.m_item = 0;
    }
    if (g_10241058) {
        HeapFree(g_110cb9f0, 0, g_10241058);
        g_10241058 = 0;
    }
}

static __forceinline int BF_ReadDir(HANDLE f, s_BFdir *dir)
{
    s_BFhead h;
    if (FIO_Read(f, &h, sizeof(h)) != sizeof(h))
        return 0x10000007;
    if (h.m_sig != 0x46474942 || FIO_Size(f) != h.m_total || (g_10241080 && g_10241080 != h.m_ver))
        return 0x10000007;
    switch (h.m_ver) {
    case 0x4c425a00:
        return LOG_1001b960(dir, f, &h, 0);
    case 0x4c425a01:
        return LOG_1001baf0(dir, f, &h, 0);
    default:
        return 0x10000007;
    }
}

static __forceinline char *BF_TakeName(s_BF_FindFile *ff)
{
    if (ff && ff->m_buf) {
        if (ff->m_pos < ff->m_size) {
            unsigned char *p = ff->m_buf + ff->m_pos;
            unsigned char n = *p;
            ff->m_pos += n + 2;
            return (char *)p + 1;
        }
        VirtualFree(ff->m_buf, 0, MEM_RELEASE);
        ff->m_buf = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x1001d020
char *BF_FindFirstFileOffline(char *name, char *mask, int sub, s_BF_FindFile *ff)
{
    if (!g_1024119c)
        return 0;
    if (!mask)
        return 0;
    char m[260];
    LOG_101306a0(m, mask);
    LOG_1012f0a0(m);
    LOG_10130670(&ff, sizeof(s_BF_FindFile)); // sic: clears the pointer, not the structure
    s_BFdir dir;
    LOG_10018f90((s_BFunpack *)&dir);
    dir.m_3c = 1;
    dir.m_38 = 1;
    dir.m_40 = g_10241080;
    ff->m_buf = (unsigned char *)VirtualAlloc(0, 0x4000000, MEM_RESERVE, PAGE_READWRITE);
    if (!ff->m_buf) {
        BF_FreeDir();
        return 0;
    }
    HANDLE f = FIO_OpenRead(name, 0x80000000);
    if (!f) {
        VirtualFree(ff->m_buf, 0, MEM_DECOMMIT);
        BF_FreeDir();
        return 0;
    }
    if (BF_ReadDir(f, &dir)) {
        VirtualFree(ff->m_buf, 0, MEM_DECOMMIT);
        BF_FreeDir();
        LOG_10130570(f);
        return 0;
    }
    LOG_1001c8f0(&dir, m, sub, ff);
    LOG_10130570(f);
    BF_FreeDir();
    return BF_TakeName(ff);
}
