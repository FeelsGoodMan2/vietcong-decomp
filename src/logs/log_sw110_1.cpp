// logs.dll: BF_* start-up and shutdown, loading .cbf archives, directory search.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned __int64 u64;

#pragma pack(push, 4)
struct s_BFhead {               // 0x34 bytes
    ulong m_sig;                // +0x00  'BIGF'
    ulong m_ver;                // +0x04
    u64 m_total;                // +0x08  size of the archive
    ulong _10[7];
    FILETIME m_time;            // +0x2c
};

struct s_BFitem {               // 0x44 bytes
    HANDLE m_f;                 // +0x00
    ulong m_flag;               // +0x04
    ulong m_mode;               // +0x08
    unsigned short *m_name;     // +0x0c
    s_BFhead m_head;            // +0x10
};
#pragma pack(pop)

struct s_BF_BF;

struct s_BFopen {
    void *m_f;                  // +0x00
    s_BF_BF *m_p;               // +0x04
};

struct s_BFdirItem {
    int _00[17];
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

struct s_BF_FindFile {
    unsigned int m_size;        // +0x00
    unsigned int m_pos;         // +0x04
    unsigned char *m_buf;       // +0x08
    int m_0c;                   // +0x0c
};

struct s_BF_InitData {
    char *m_mask;               // +0x00
    char *m_dir1;               // +0x04
    char *m_dir2;               // +0x08
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
};

struct s_WTab;
struct s_StrObj;
struct s_StrTab;

extern HANDLE g_110cb9f0;
extern s_BFdir g_10241040;
extern s_BFopen *g_10241058;
extern unsigned int g_10241060;
extern int g_10241034;
extern int g_10241038;
extern int g_10241074;
extern int g_10241078;
extern ulong g_10241080;
extern s_WTab *g_10241090;
extern int g_10241094;
extern int g_1024119c;
extern char g_10241098[];
extern char g_10240f30[];
extern char g_102411a0[];

int LOG_10019300(char *name); // 0x10019300
ulong LOG_10019070(unsigned short *name, ulong n, unsigned short *buf, unsigned short **part); // 0x10019070
int LOG_1001b960(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001b960
int LOG_1001baf0(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001baf0
void LOG_1001c820(s_StrObj *o, char *name, s_StrTab *t); // 0x1001c820
int LOG_1012f010(char *a, char *b); // 0x1012f010
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
unsigned int LOG_1012f0e0(char *d, char *s); // 0x1012f0e0
void LOG_1012f140(char *d, char *s); // 0x1012f140
int LOG_1012efe0(char *s); // 0x1012efe0
HANDLE FIO_OpenRead(char *name, ulong mode); // 0x1012f190
HANDLE FIO_OpenReadW(unsigned short *name, ulong mode); // 0x1012f1d0
ulong FIO_Read(HANDLE f, void *buf, ulong n); // 0x1012f290
u64 FIO_SeekSet(HANDLE f, u64 pos); // 0x1012f2f0
u64 FIO_Size(HANDLE f); // 0x1012f390
int LOG_1012f5e0(char *name, char *mask); // 0x1012f5e0
int LOG_10130570(HANDLE f); // 0x10130570
void LOG_10130670(void *p, ulong n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_10130920(unsigned short *d, unsigned short *s); // 0x10130920
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
int LOG_10130d50(s_WTab *t, HANDLE id, void *obj, ulong index); // 0x10130d50
int LOG_10130dd0(s_WTab *t, ulong id, s_BFitem **item); // 0x10130dd0
int LOG_10130e10(s_WTab *t, int i, ulong *id, s_BFitem **item); // 0x10130e10
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
ulong LOG_10130e70(s_WTab *t, ulong *n); // 0x10130e70
ulong LOG_10130f20(s_WTab *t, int all, int wait); // 0x10130f20
unsigned int LOG_10130f40(int id, ...); // 0x10130f40
void LOG_1008ce20(); // 0x1008ce20
void W_Exit(); // 0x10131120
void BF_FileClose(void *f);
int BF_Init(s_BF_InitData *data);
void BF_Exit();
char *BF_FindNextFile(s_BF_FindFile *ff);

ulong LOG_1001bce0(unsigned short *name, ulong flag, ulong mode, ulong index);
void LOG_1001ca40(char *mask, int sub, char *path, int len, s_BF_FindFile *ff);
int LOG_1001c8f0(s_BFdir *dir, char *mask, int sub, s_BF_FindFile *ff);

static __forceinline int BF_ReadDir(HANDLE f, ulong flag, s_BFhead *out)
{
    s_BFhead h;
    int r;
    if (FIO_Read(f, &h, sizeof(h)) != sizeof(h))
        return 0x10000007;
    if (h.m_sig != 0x46474942 || FIO_Size(f) != h.m_total)
        return 0x10000007;
    if (g_10241080 && g_10241080 != h.m_ver)
        return 0x10000007;
    switch (h.m_ver) {
    case 0x4c425a00:
        r = LOG_1001b960(&g_10241040, f, &h, (void *)flag);
        break;
    case 0x4c425a01:
        r = LOG_1001baf0(&g_10241040, f, &h, (void *)flag);
        break;
    default:
        r = 0x10000007;
        break;
    }
    if (!r && out)
        *out = h;
    return r;
}

// FUNCTION: LOGS 0x1001bce0
ulong LOG_1001bce0(unsigned short *name, ulong flag, ulong mode, ulong index)
{
    HANDLE f;
    if (g_10241094) {
        f = FIO_OpenReadW(name, 0x80000000);
    } else {
        char a[260];
        int r = WideCharToMultiByte(CP_OEMCP, 0, name, LOG_10130ca0(name), a, 260, 0, 0);
        if (r) {
            a[r] = 0;
            f = FIO_OpenRead(a, 0x80000000);
        } else
            f = 0;
    }
    if (!f)
        return 0xffffffff;
    s_BFhead head;
    int res = BF_ReadDir(f, flag, &head);
    if (res) {
        LOG_10130570(f);
        return res;
    }
    s_BFitem *it = (s_BFitem *)HeapAlloc(g_110cb9f0, 0, sizeof(s_BFitem));
    LOG_10130670(it, sizeof(s_BFitem));
    unsigned short full[260];
    unsigned short *part;
    LOG_10019070(name, 260, full, &part);
    it->m_name = (unsigned short *)HeapAlloc(g_110cb9f0, 0, LOG_10130ca0(full) * 2 + 2);
    LOG_10130920(it->m_name, full);
    it->m_head = head;
    it->m_flag = flag;
    it->m_f = f;
    it->m_mode = mode;
    LOG_10130d50(g_10241090, f, it, index);
    return 0;
}

static __forceinline HANDLE BF_OpenArchive(unsigned short *name)
{
    if (g_10241094)
        return FIO_OpenReadW(name, 0x80000000);
    char a[260];
    int r = WideCharToMultiByte(CP_OEMCP, 0, name, LOG_10130ca0(name), a, 260, 0, 0);
    if (!r)
        return 0;
    a[r] = 0;
    return FIO_OpenRead(a, 0x80000000);
}

static __forceinline ulong BF_GetArchiveTime(unsigned short *name, FILETIME *time)
{
    HANDLE f = BF_OpenArchive(name);
    if (!f)
        return 0xffffffff;
    s_BFhead head;
    if (FIO_Read(f, &head, sizeof(head)) == sizeof(head) && head.m_sig == 0x46474942
        && FIO_Size(f) == head.m_total && !(head.m_ver < 0x4c425a00 && head.m_ver > 0x4c425a01)) {
        LOG_10130570(f);
        *time = head.m_time;
        return 0;
    }
    LOG_10130570(f);
    return 0x10000007;
}

static __forceinline int BF_RereadDir(HANDLE f, ulong flag, s_BFhead *out)
{
    s_BFhead h;
    int r;
    if (FIO_Read(f, &h, sizeof(h)) != sizeof(h))
        return 0x10000007;
    if (h.m_sig != 0x46474942 || FIO_Size(f) != h.m_total || (g_10241080 && g_10241080 != h.m_ver))
        return 0x10000007;
    switch (h.m_ver) {
    case 0x4c425a00:
        r = LOG_1001b960(&g_10241040, f, &h, (void *)flag);
        break;
    case 0x4c425a01:
        r = LOG_1001baf0(&g_10241040, f, &h, (void *)flag);
        break;
    default:
        r = 0x10000007;
        break;
    }
    if (!r && out)
        *out = h;
    return r;
}

// FUNCTION: LOGS 0x1001bf10
ulong BF_LoadBF(unsigned short *name, ulong mode)
{
    int newer = 0;
    if (!g_1024119c)
        return 0x1000000d;
    if (mode == 3)
        return LOG_1001bce0(name, 0, 3, (ulong)-2);
    ulong n;
    LOG_10130e70(g_10241090, &n);
    if (!n)
        return LOG_1001bce0(name, 0, mode, (ulong)-1);
    LOG_10130670(g_10241040.m_item, g_10241040.m_n * 4);
    g_10241040.m_n = 0;
    g_10241040.m_used = 0;
    ulong *ids = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
    for (ulong i = 0; i < n; i++) {
        if (LOG_10130e10(g_10241090, i, &ids[i], 0)) {
            if (ids)
                HeapFree(g_110cb9f0, 0, ids);
            return 0x1000000b;
        }
    }
    ulong res;
    FILETIME time;
    if (mode == 1) {
        newer = 1;
        res = LOG_1001bce0(name, 0, mode, (ulong)-1);
    } else if (mode == 2) {
        res = BF_GetArchiveTime(name, &time);
        if (res)
            newer = 1;
    }
    for (ulong j = 0; j < n; j++) {
        s_BFitem *it;
        if (LOG_10130dd0(g_10241090, ids[j], &it)) {
            if (ids)
                HeapFree(g_110cb9f0, 0, ids);
            return 0x1000000b;
        }
        if (mode == 2 && !newer) {
            if (it->m_mode == 3)
                newer = 1;
            if (it->m_mode == 2 && *(u64 *)&time >= *(u64 *)&it->m_head.m_time)
                newer = 1;
            if (newer)
                res = LOG_1001bce0(name, 0, 2, j);
        }
        FIO_SeekSet(it->m_f, 0);
        int r = BF_RereadDir(it->m_f, it->m_flag, &it->m_head);
        LOG_10130e30(g_10241090, ids[j]);
        if (r) {
            if (ids)
                HeapFree(g_110cb9f0, 0, ids);
            return r;
        }
    }
    if (!newer)
        res = LOG_1001bce0(name, 0, mode, (ulong)-2);
    if (ids)
        HeapFree(g_110cb9f0, 0, ids);
    return res;
}

struct s_BFlist {
    u64 m_key;                  // +0x00
    int m_first;                // +0x08
    char *m_name;               // +0x0c
};

// STUB: LOGS 0x1001d800 written from the disassembly
int BF_Game_Init(s_BF_InitData *data, char **names, ulong n)
{
    ulong count = 0;
    if (!BF_Init(data))
        return 0;
    char *str = (char *)HeapAlloc(g_110cb9f0, 0, 0x20800);
    char **list = (char **)HeapAlloc(g_110cb9f0, 0, (n + 3) * 4);
    str[0] = 0;
    ulong i;
    for (i = 0; i < n; i++)
        list[i] = names[i];
    list[n] = data->m_dir2;
    list[n + 1] = data->m_dir1;
    list[n + 2] = g_102411a0;
    s_BFlist ent[512];
    char *s = str;
    for (i = 0; i < n + 3; i++) {
        if (!list[i])
            continue;
        int first = i == n;
        char path[260];
        unsigned int len = LOG_101306a0(path, list[i]);
        if (len && path[len - 1] != '\\')
            path[len++] = '\\';
        char *end = path + len;
        LOG_101306a0(end, data->m_mask);
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(path, &fd);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        s_BFlist *e = &ent[count];
        do {
            if ((fd.dwFileAttributes & 0x10) == 0x10)
                continue;
            LOG_101306a0(end, fd.cFileName);
            unsigned short w[260];
            int r = MultiByteToWideChar(CP_OEMCP, 0, path, LOG_1012efe0(path), w, 260);
            w[r] = 0;
            HANDLE f;
            if (g_10241094) {
                f = FIO_OpenReadW(w, 0x80000000);
            } else {
                char a[260];
                r = WideCharToMultiByte(CP_OEMCP, 0, w, LOG_10130ca0(w), a, 260, 0, 0);
                if (!r)
                    continue;
                a[r] = 0;
                f = FIO_OpenRead(a, 0x80000000);
            }
            if (!f)
                continue;
            s_BFhead head;
            if (FIO_Read(f, &head, sizeof(head)) != sizeof(head) || head.m_sig != 0x46474942
                || FIO_Size(f) != head.m_total || (head.m_ver < 0x4c425a00 && head.m_ver > 0x4c425a01)) {
                LOG_10130570(f);
                continue;
            }
            LOG_10130570(f);
            u64 time = *(u64 *)&head.m_time;
            e->m_key = time;
            if (!data->m_14 && !LOG_10019300(path))
                continue;
            e->m_key = time + i;
            e->m_first = first;
            e->m_name = s;
            s += LOG_101306a0(s, path) + 1;
            count++;
            e++;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    for (ulong left = count; left > 0; left--) {
        u64 best = 0;
        ulong at = 0;
        for (ulong k = 0; k < count; k++) {
            u64 t = ent[k].m_key;
            if (t != (u64)-1 && t >= best) {
                best = t;
                at = k;
            }
        }
        unsigned short w[260];
        char *name = ent[at].m_name;
        int r = MultiByteToWideChar(CP_OEMCP, 0, name, LOG_1012efe0(name), w, 260);
        w[r] = 0;
        if (LOG_1001bce0(w, ent[at].m_first, 2, (ulong)-2)) {
            BF_Exit();
            if (str)
                HeapFree(g_110cb9f0, 0, str);
            if (list)
                HeapFree(g_110cb9f0, 0, list);
            return 0;
        }
        ent[at].m_key = (u64)-1;
    }
    if (str)
        HeapFree(g_110cb9f0, 0, str);
    if (list)
        HeapFree(g_110cb9f0, 0, list);
    return 1;
}

// STUB: LOGS 0x1001dc70 written from the disassembly
void BF_Exit()
{
    if (g_1024119c) {
        __try {
            for (unsigned int i = 0; i < g_10241060; i++) {
                if (!g_10241058[i].m_p)
                    LOG_10130570((HANDLE)g_10241058[i].m_f);
                else
                    BF_FileClose(g_10241058[i].m_f);
            }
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
        } __except (1) {
        }
        LOG_10130f20(g_10241090, 1, 0);
        g_1024119c = 0;
        LOG_1008ce20();
        LOG_10130f40(0x33224422);
        W_Exit();
    }
}

// FUNCTION: LOGS 0x1001c8f0
int LOG_1001c8f0(s_BFdir *tab, char *mask, int sub, s_BF_FindFile *ff)
{
    char dir[260];
    int len = LOG_1012f0e0(dir, mask);
    if (!LOG_1012f010(mask, "*.*") && sub) {
        unsigned int i = 0;
        unsigned int n = tab->m_n;
        while (i < n) {
            LOG_1001c820((s_StrObj *)tab, tab->m_item[i]->m_name, (s_StrTab *)ff);
            i++;
            n = tab->m_n;
        }
        return n;
    }
    unsigned int i = 0;
    unsigned int n = tab->m_n;
    while (i < n) {
        char name[260];
        char *src = tab->m_item[i]->m_name;
        LOG_1012f0e0(name, src);
        name[len] = 0;
        if (!LOG_1012f010(name, dir)) {
            if (sub) {
                char m[260];
                LOG_1012f140(name, src);
                LOG_1012f140(m, mask);
                if (LOG_1012f5e0(name, m))
                    LOG_1001c820((s_StrObj *)tab, src, (s_StrTab *)ff);
            } else if (LOG_1012f5e0(src, mask)) {
                LOG_1001c820((s_StrObj *)tab, src, (s_StrTab *)ff);
            }
        }
        i++;
        n = tab->m_n;
    }
    return n;
}

// FUNCTION: LOGS 0x1001ca40
void LOG_1001ca40(char *mask, int sub, char *path, int len4, s_BF_FindFile *ff)
{
    WIN32_FIND_DATAA fd;
    int len = LOG_1012efe0(path);
    if (sub) {
        char *d = path + len;
        LOG_101306a0(d, "*.*");
        HANDLE h = FindFirstFileA(path, &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do {
                if ((fd.dwFileAttributes & 0x10) && fd.cFileName[0] != '.') {
                    int n = LOG_101306a0(d, fd.cFileName);
                    int at = n + len;
                    path[at] = '\\';
                    path[at + 1] = 0;
                    LOG_1001ca40(mask, sub, path, len4, ff);
                }
            } while (FindNextFileA(h, &fd));
            FindClose(h);
        }
    }
    LOG_101306a0(path + len, mask);
    HANDLE h = FindFirstFileA(path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & 0x10)) {
                LOG_101306a0(path + len, fd.cFileName);
                LOG_1012f0a0(path);
                LOG_1001c820((s_StrObj *)&g_10241040, path, (s_StrTab *)ff);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

static __forceinline char *BFfindNext(s_BF_FindFile *ff)
{
    if (ff && ff->m_buf) {
        if (ff->m_pos < ff->m_size) {
            unsigned int p = ff->m_pos;
            unsigned int len = ff->m_buf[p];
            char *s = (char *)ff->m_buf + p + 1;
            ff->m_pos = p + len + 2;
            return s;
        }
        VirtualFree(ff->m_buf, 0, MEM_RELEASE);
        ff->m_buf = 0;
    }
    return 0;
}

// search on the disk in the current directory
static __forceinline void BF_DiskSearch(char *cwd, char *name, char *mask, int sub, s_BF_FindFile *ff)
{
    int len = LOG_1012f0e0(cwd, mask);
    LOG_1012f140(name, mask);
    if (len && cwd[len - 1] != '\\')
        cwd[len++] = '\\';
    LOG_1001ca40(name, sub, cwd, len, ff);
}

static __forceinline void BF_DiskSearchAll(char *cwd, char *name, char *mask, int sub, s_BF_FindFile *ff)
{
    BF_DiskSearch(cwd, name, mask, sub, ff);
    if (g_10241034) {
        g_10241098[g_10241034 - 1] = 0;
        SetCurrentDirectoryA(g_10241098);
        BF_DiskSearch(cwd, name, mask, sub, ff);
        g_10241098[g_10241034 - 1] = '\\';
    }
    if (g_10241038) {
        g_10240f30[g_10241038 - 1] = 0;
        SetCurrentDirectoryA(g_10240f30);
        BF_DiskSearch(cwd, name, mask, sub, ff);
        g_10240f30[g_10241038 - 1] = '\\';
    }
}

// STUB: LOGS 0x1001cb70 written from the disassembly
char *BF_FindFirstFile(char *path, int sub, s_BF_FindFile *ff)
{
    if (!g_1024119c || !path)
        return 0;
    char mask[260];
    LOG_101306a0(mask, path);
    LOG_1012f0a0(mask);
    LOG_10130670(ff, sizeof(s_BF_FindFile));
    ff->m_buf = (unsigned char *)VirtualAlloc(0, 0x4000000, MEM_RESERVE, PAGE_READWRITE);
    if (!ff->m_buf)
        return 0;
    if (g_10241078) {
        LOG_1001c8f0(&g_10241040, mask, sub, ff);
        return BFfindNext(ff);
    }
    unsigned short wcwd[260];
    char cwd[260];
    char name[260];
    if (g_10241094) {
        GetCurrentDirectoryW(260, wcwd);
    } else {
        int n = GetCurrentDirectoryA(260, cwd);
        if (n) {
            n = MultiByteToWideChar(CP_OEMCP, 0, cwd, n, wcwd, 260);
            wcwd[n] = 0;
        }
    }
    if (g_10241074) {
        BF_DiskSearchAll(cwd, name, mask, sub, ff);
        LOG_1001c8f0(&g_10241040, mask, sub, ff);
    } else {
        LOG_1001c8f0(&g_10241040, mask, sub, ff);
        BF_DiskSearchAll(cwd, name, mask, sub, ff);
    }
    if (g_10241094) {
        SetCurrentDirectoryW(wcwd);
    } else {
        int r = WideCharToMultiByte(CP_OEMCP, 0, wcwd, LOG_10130ca0(wcwd), cwd, 260, 0, 0);
        if (r) {
            cwd[r] = 0;
            SetCurrentDirectoryA(cwd);
        }
    }
    return BF_FindNextFile(ff);
}
