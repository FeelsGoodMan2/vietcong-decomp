// logs.dll: BF_* file layer (table of open files, BIGF chunks) and BES_ReadInfo.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0


struct s_BFbuf {
    int _00[4];
    void *m_10;                 // +0x10
};

struct s_BF_BF {
    void *m_f;                  // +0x00
    int _04[3];
    unsigned long m_attr;       // +0x10
    FILETIME m_time;            // +0x14
    int _1c;
    unsigned __int64 m_size;    // +0x20
    int _28;
    int m_2c;                   // +0x2c
    int _30[2];
    unsigned __int64 m_pos;     // +0x38
    s_BFbuf *m_buf;             // +0x40
    int _44;
};

struct s_BFopen {
    void *m_f;                  // +0x00
    s_BF_BF *m_p;               // +0x04
};

struct s_BFdirItem {
    int _00[17];
    char m_name[4];             // +0x44
};

extern s_BFopen *g_10241058;
extern unsigned int g_1024105c;
extern unsigned int g_10241060;
extern struct s_BFdir g_10241040;
#define g_10241040 (*(unsigned int *)&g_10241040)
#define g_10241044 (*(s_BFdirItem ***)((char *)&g_10241040 + 0x4))
extern int g_10241094;
extern int (__cdecl *g_10241088)(int,char *,int);
#define g_10241088 (*(int (**)(int, void *, int))&g_10241088)

int COM_fclose(void *f); // 0x10130570
void LOG_10130670(void *p, unsigned long n); // 0x10130670
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
void *LOG_1012f190(char *name, unsigned long mode); // 0x1012f190
void *LOG_1012f1d0(unsigned short *name, unsigned long mode); // 0x1012f1d0
void *LOG_1012f210(char *name, int mode); // 0x1012f210
unsigned long LOG_1012f290(void *f, void *buf, unsigned long n); // 0x1012f290
unsigned __int64 LOG_1012f350(void *f, unsigned __int64 pos, unsigned long mode); // 0x1012f350
unsigned __int64 LOG_1012f390(void *f); // 0x1012f390
unsigned long LOG_1012f0a0(char *s); // 0x1012f0a0
void LOG_1012f0e0(char *d, char *s); // 0x1012f0e0
int LOG_1012f010(char *a, char *b); // 0x1012f010
void *LOG_10019ce0(char *name, unsigned long mode, int flag); // 0x10019ce0

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0

inline s_BF_BF *BFfind(void *f)
{
    for (unsigned int i = 0; i < g_10241060; i++)
        if (g_10241058[i].m_f == f)
            return g_10241058[i].m_p;
    return 0;
}

// FUNCTION: LOGS 0x10018f40
int LOG_10018f40(int a, void **p)
{
    BES_FREE(p[3]);
    COM_fclose(p[0]);
    if (p)
        HeapFree(g_110cb9f0, 0, p);
    return 1;
}

struct s_BFunpack {
    int _00;
    int *m_4;                   // +0x04
    int m_8;                    // +0x08
    void *m_c;                  // +0x0c
    int _10[2];
    void *m_18;                 // +0x18
    int m_1c;                   // +0x1c
    int _20[4];
    int m_30;                   // +0x30
    int _34[7];
};

// FUNCTION: LOGS 0x10018f90
int LOG_10018f90(s_BFunpack *p)
{
    LOG_10130670(p, sizeof(s_BFunpack));
    p->m_c = VirtualAlloc(0, 0x4000000, MEM_RESERVE, PAGE_READWRITE);
    if (!p->m_c)
        return 0;
    p->m_4 = (int *)HeapAlloc(g_110cb9f0, 0, 0x10000);
    if (!p->m_4) {
        VirtualFree(p->m_c, 0, MEM_RELEASE);
        return 0;
    }
    p->m_18 = HeapAlloc(g_110cb9f0, 0, 0x1000);
    if (!p->m_18) {
        VirtualFree(p->m_c, 0, MEM_RELEASE);
        BES_FREE(p->m_4);
        return 0;
    }
    LOG_10130670(p->m_18, 0x1000);
    p->m_4[0] = 0;
    p->m_8 = 0x10000;
    p->m_1c = 0x200;
    p->m_30 = 0x2708010;
    return 1;
}

// FUNCTION: LOGS 0x10019070
unsigned long LOG_10019070(unsigned short *name, unsigned long n, unsigned short *buf, unsigned short **part)
{
    if (g_10241094)
        return GetFullPathNameW(name, n, buf, part);
    char *p;
    char a[260];
    char b[260];
    int r = WideCharToMultiByte(CP_OEMCP, 0, name, LOG_10130ca0(name), a, 260, 0, 0);
    if (!r)
        return 0;
    a[r] = 0;
    r = GetFullPathNameA(a, 260, b, &p);
    if (!r)
        return 0;
    r = MultiByteToWideChar(CP_OEMCP, 0, b, r, buf, n);
    buf[r] = 0;
    if (!r)
        return 0;
    *part = buf + (p - b);
    return r;
}

#pragma pack(push, 1)
struct s_BIGFhead {
    unsigned long m_magic;      // +0x00
    unsigned long m_ver;        // +0x04
    unsigned __int64 m_size;    // +0x08
    int _10[5];
    unsigned __int64 m_24;      // +0x24
    int _2c[2];
};

struct s_BIGFchunk {
    unsigned short m_id;        // +0x00
    unsigned long m_size;       // +0x02
};
#pragma pack(pop)

// FUNCTION: LOGS 0x10019170
unsigned long BF_GetChunk(char *name, unsigned long id, unsigned long *size, void *buf)
{
    s_BIGFhead h;
    s_BIGFchunk c;
    void *f = LOG_1012f190(name, 0x80000000);
    if (!f)
        return 0xffffffff;
    if (LOG_1012f290(f, &h, sizeof(h)) != sizeof(h) || h.m_magic != 0x46474942 || LOG_1012f390(f) != h.m_size
        || (h.m_ver < 0x4c425a00 && h.m_ver > 0x4c425a01)) {
        COM_fclose(f);
        return 0x10000007;
    }
    unsigned __int64 ofs = 0x40;
    while (ofs < h.m_24) {
        if (LOG_1012f350(f, ofs, 0) != ofs)
            goto fail;
        if (LOG_1012f290(f, &c, sizeof(c)) != sizeof(c))
            goto fail;
        if (c.m_id == id) {
            if (buf && *size >= c.m_size) {
                if (LOG_1012f290(f, buf, c.m_size) != c.m_size) {
fail:
                    COM_fclose(f);
                    return 0x1000000b;
                }
                *size = c.m_size;
                COM_fclose(f);
                return 0;
            }
            COM_fclose(f);
            *size = c.m_size;
            return 0x1000000a;
        }
        ofs += c.m_size + 6;
    }
    COM_fclose(f);
    return 0x1000000c;
}

// FUNCTION: LOGS 0x10019300
int LOG_10019300(char *name)
{
    unsigned long n = 0x103;
    char dir[260];
    char full[260];
    unsigned long r = BF_GetChunk(name, 1, &n, dir);
    if (r) {
        if (r != 0x1000000c)
            return 0;
    } else if (n) {
        if (dir[n - 1] != '\\')
            dir[n++] = '\\';
        dir[n] = 0;
        unsigned long l1 = LOG_1012f0a0(dir);
        LOG_1012f0e0(full, name);
        unsigned long l2 = LOG_1012f0a0(full);
        if (l1 > l2)
            return 0;
        return !LOG_1012f010(dir, full + (l2 - l1));
    }
    return 1;
}

// FUNCTION: LOGS 0x100193d0
int LOG_100193d0(void *f, s_BF_BF *p)
{
    unsigned int i;
    for (i = 0; i < g_10241060; i++) {
        if (!g_10241058[i].m_f) {
            g_10241058[i].m_f = f;
            g_10241058[i].m_p = p;
            return 1;
        }
    }
    if (g_10241060 + 1 >= g_1024105c) {
        unsigned int size = g_1024105c * 8 + 0x1000;
        unsigned int old = g_1024105c * 8;
        char *t = (char *)HeapAlloc(g_110cb9f0, 0, size);
        if (!t)
            return 0;
        LOG_1012ef80(t, g_10241058, old);
        LOG_10130670(t + old, size - old);
        BES_FREE(g_10241058);
        g_1024105c += 0x200;
        g_10241058 = (s_BFopen *)i; // sic: the original stores the index here, not the new table
    }
    g_10241058[g_10241060].m_f = f;
    g_10241058[g_10241060].m_p = p;
    g_10241060++;
    return 1;
}

// FUNCTION: LOGS 0x100194d0
int LOG_100194d0(char *name, unsigned int *idx)
{
    unsigned int first = *idx;
    *idx = 0;
    if (!g_10241040)
        return 0;
    unsigned int lo = 0;
    unsigned int hi = g_10241040 - 1;
    while (lo != hi) {
        unsigned int mid = (lo + hi) >> 1;
        int r = LOG_1012f010(g_10241044[mid]->m_name, name);
        if (r == 0) {
            *idx = mid;
            return 1;
        }
        if (r != 1) {
            if (r == -1) {
                if (lo == mid)
                    lo = mid + 1;
                else
                    lo = mid;
            }
        } else
            hi = mid;
    }
    if (first == 1) {
        *idx = lo;
        return 1;
    }
    if (LOG_1012f010(g_10241044[lo]->m_name, name) == 0) {
        *idx = lo;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1001a120
void *BF_FileOpen(char *name, unsigned long mode, int flag)
{
    if (g_10241088)
        g_10241088(1, name, 0);
    return LOG_10019ce0(name, mode, flag);
}

int LOG_100193d0x(void *f, s_BF_BF *p); // 0x100193d0

// FUNCTION: LOGS 0x1001a150
void *BF_FileOpen(unsigned short *name, unsigned long mode)
{
    if (!name)
        return 0;
    if (g_10241088)
        g_10241088(0x1001, name, 0);
    void *f = LOG_1012f1d0(name, mode);
    if (!f)
        return 0;
    s_BF_BF *p = (s_BF_BF *)operator new(sizeof(s_BF_BF));
    if (!p)
        return 0;
    LOG_10130670(p, sizeof(s_BF_BF));
    if (!LOG_100193d0x(f, p)) {
        operator delete(p);
        COM_fclose(f);
        return 0;
    }
    p->m_size = LOG_1012f390(f);
    p->m_2c = 0;
    p->m_attr = 0x20;
    p->m_f = f;
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (GetFileAttributesExW(name, GetFileExInfoStandard, &d)) {
        p->m_attr = d.dwFileAttributes;
        p->m_time = d.ftLastWriteTime;
    }
    return f;
}

// FUNCTION: LOGS 0x1001a230
void *BF_FileCreate(char *name, int mode)
{
    if (!name)
        return 0;
    void *f = LOG_1012f210(name, mode);
    if (!f)
        return 0;
    s_BF_BF *p = (s_BF_BF *)operator new(sizeof(s_BF_BF));
    if (!p) {
        COM_fclose(f);
        return 0;
    }
    if (!LOG_100193d0x(f, p)) {
        operator delete(p);
        COM_fclose(f);
        return 0;
    }
    LOG_10130670(p, sizeof(s_BF_BF));
    p->m_size = LOG_1012f390(f);
    p->m_f = f;
    p->m_2c = 0;
    p->m_attr = 0x20;
    return f;
}

inline void BFremove(void *f)
{
    s_BFopen *t = g_10241058;
    for (int i = 0; i < g_10241060; i++) {
        if (t[i].m_f == f) {
            t[i].m_f = 0;
            if (i + 1 == g_10241060) {
                while (i >= 0 && !g_10241058[i].m_f)
                    i--;
                g_10241060 = i + 1;
            }
            break;
        }
    }
}

// FUNCTION: LOGS 0x1001a2c0
void BF_FileClose(void *f)
{
    s_BF_BF *p = BFfind(f);
    if (!p)
        return;
    if (f == p->m_f)
        COM_fclose(f);
    s_BFopen *t = g_10241058;
    unsigned int n = g_10241060;
    for (int i = 0; i < n; i++) {
        if (t[i].m_f == f) {
            t[i].m_f = 0;
            if (i + 1 == g_10241060) {
                while (i >= 0 && !g_10241058[i].m_f)
                    i--;
                g_10241060 = i + 1;
            }
            break;
        }
    }
    if (p->m_buf) {
        BES_FREE(p->m_buf->m_10);
        BES_FREE(p->m_buf);
    }
    operator delete(p);
}

// FUNCTION: LOGS 0x1001a3b0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, unsigned long mode)
{
    s_BF_BF *p = BFfind(f);
    if (!p)
        return (unsigned __int64)-1;
    switch (mode) {
    case 2:
        if (p->m_size < pos)
            return (unsigned __int64)-1;
        p->m_pos = p->m_size - pos;
        return p->m_pos;
    case 1:
        p->m_pos += pos;
        return p->m_pos;
    case 0:
        p->m_pos = pos;
        return pos;
    }
    return (unsigned __int64)-1;
}

// FUNCTION: LOGS 0x1001a480
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos)
{
    s_BF_BF *p = BFfind(f);
    if (!p)
        return (unsigned __int64)-1;
    p->m_pos = pos;
    return pos;
}

// FUNCTION: LOGS 0x1001a4e0
unsigned __int64 BF_FileSize(void *f)
{
    s_BF_BF *p = BFfind(f);
    if (!p)
        return (unsigned __int64)-1;
    return p->m_size;
}

// FUNCTION: LOGS 0x1001a530
int BF_GetFileInfo(void *f, s_BF_BF *out)
{
    s_BF_BF *p = BFfind(f);
    if (p) {
        *out = *p;
        return 1;
    }
    return 0;
}
