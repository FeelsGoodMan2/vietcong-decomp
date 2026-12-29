// logs.dll: BF_* reading, writing, source name lookup, directory search.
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


struct s_BF_BF {
    void *m_f;                  // +0x00
    int _04;
    unsigned __int64 m_base;    // +0x08
    int _10[4];
    unsigned __int64 m_size;    // +0x20
    int _28;
    int m_mode;                 // +0x2c
    int _30[2];
    unsigned __int64 m_pos;     // +0x38
    void *m_buf;                // +0x40
    int _44;
};

struct s_BFopen {
    void *m_f;                  // +0x00
    s_BF_BF *m_p;               // +0x04
};

struct s_BFsource {
    int _00[3];
    unsigned short *m_name;     // +0x0c
};

extern s_BFopen *g_10241058;
extern unsigned int g_10241060;
extern int g_10241084;
extern int (__cdecl *g_10241088)(int,char *,int);
#define g_10241088 (*(int (**)(int, void *, int))&g_10241088)
extern struct s_WTab *g_10241090;
#define g_10241090 (*(void **)&g_10241090)
extern struct s_BFdir g_10241040;
#define g_10241040 ((int *)&g_10241040)
extern int g_1024119c;

unsigned __int64 LOG_1012f350(void *f, unsigned __int64 pos, unsigned long mode); // 0x1012f350
unsigned long LOG_1012f290(void *f, void *buf, unsigned long n); // 0x1012f290
unsigned long LOG_1012f2c0(void *f, void *buf, unsigned long n); // 0x1012f2c0
unsigned long LOG_10019810(s_BF_BF *p, void *buf, unsigned long n); // 0x10019810
int LOG_10130dd0(void *tab, void *f, s_BFsource **out); // 0x10130dd0
void LOG_10130e30(void *tab, void *f); // 0x10130e30
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
void LOG_10130c60(unsigned short *d, unsigned short *s); // 0x10130c60
void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
unsigned long LOG_1012f0a0(char *s); // 0x1012f0a0
unsigned int LOG_1012f0e0(char *d, char *s); // 0x1012f0e0
void LOG_1012f140(char *d, char *s); // 0x1012f140
int LOG_1012efe0(char *s); // 0x1012efe0
void *LOG_10019ce0(char *name, unsigned long mode, int flag); // 0x10019ce0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned long LOG_1001b650(char *path, char *full, unsigned int n, unsigned long a, unsigned long b); // 0x1001b650
unsigned long LOG_1001bf10(unsigned short *name, unsigned long a); // 0x1001bf10
unsigned long LOG_1001c400(unsigned short *name); // 0x1001c400

inline s_BF_BF *BFfind(void *f)
{
    for (unsigned int i = 0; i < g_10241060; i++)
        if (g_10241058[i].m_f == f)
            return g_10241058[i].m_p;
    return 0;
}

// FUNCTION: LOGS 0x1001a580
unsigned long BF_GetFileSourceBF(void *f, char *buf, unsigned long *len)
{
    s_BFsource *src;
    char tmp[4];
    int r;
    s_BF_BF *p = BFfind(f);
    if (!p)
        return 0xffffffff;
    if (LOG_10130dd0(g_10241090, p->m_f, &src))
        return 0x1000000c;
    if (!buf)
        r = WideCharToMultiByte(CP_OEMCP, 0, src->m_name, LOG_10130ca0(src->m_name) + 1, tmp, 0, 0, 0);
    else {
        r = WideCharToMultiByte(CP_OEMCP, 0, src->m_name, LOG_10130ca0(src->m_name) + 1, buf, *len, 0, 0);
        if (!r) {
            buf = 0;
            r = WideCharToMultiByte(CP_OEMCP, 0, src->m_name, LOG_10130ca0(src->m_name) + 1, tmp, 0, 0, 0);
        }
    }
    LOG_10130e30(g_10241090, p->m_f);
    if (!r)
        return 0x1000000b;
    if (buf && (unsigned long)r <= *len) {
        *len = r;
        return 0;
    }
    *len = r;
    return 0x1000000a;
}

// FUNCTION: LOGS 0x1001a6e0
unsigned long BF_GetFileSourceBF(void *f, unsigned short *buf, unsigned long *len)
{
    s_BFsource *src;
    s_BF_BF *p = BFfind(f);
    if (!p)
        return 0xffffffff;
    if (LOG_10130dd0(g_10241090, p->m_f, &src))
        return 0x1000000c;
    unsigned long n = LOG_10130ca0(src->m_name) + 1;
    if (buf && n <= *len) {
        LOG_10130c60(buf, src->m_name);
        LOG_10130e30(g_10241090, p->m_f);
        *len = n;
        return 0;
    }
    *len = n;
    return 0x1000000a;
}

// STUB: LOGS 0x1001a7a0 layout of the shared return 0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n)
{
    if (!buf || !n)
        return 0;
    s_BF_BF *p = BFfind(f);
    if (!p)
        return 0;
    if (p->m_pos > p->m_size)
        return 0;
    if (n > p->m_size - p->m_pos) {
        n = (unsigned long)(p->m_size - p->m_pos);
        if (!n)
            return 0;
    }
    unsigned long got;
retry:
        if (LOG_1012f350(p->m_f, p->m_base + p->m_pos, 0) == p->m_base + p->m_pos) {
            switch (p->m_mode) {
            case 2: {
                got = LOG_1012f290(p->m_f, buf, n);
                unsigned char size = (unsigned char)p->m_size;
                unsigned char key = 0x5a - size;
                unsigned char *c = (unsigned char *)buf;
                for (unsigned int i = 0; i < got; i++) {
                    *c = (*c - key) ^ size;
                    c++;
                }
                break;
            }
            case 1:
                got = LOG_10019810(p, buf, n);
                break;
            case 0:
                got = LOG_1012f290(p->m_f, buf, n);
                break;
            default:
                return 0;
            }
            p->m_pos += got;
            if (got)
                goto done;
        }
        if (!g_10241084)
            return 0;
        if (MessageBoxA(0, 0, "File not found!", 0x2005) == IDRETRY)
            goto retry;
        return 0;
done:
    return got;
}

// FUNCTION: LOGS 0x1001a900
unsigned long BF_FileWrite(void *f, void *buf, unsigned long n)
{
    if (!buf)
        return 0;
    s_BF_BF *p = BFfind(f);
    if (!p)
        return 0;
    if (p->m_f != f)
        return 0;
    if (LOG_1012f350(p->m_f, p->m_base + p->m_pos, 0) != p->m_base + p->m_pos)
        return 0;
    unsigned long r = LOG_1012f2c0(p->m_f, buf, n);
    if (p->m_pos + r > p->m_size)
        p->m_size = p->m_pos + r;
    p->m_pos += r;
    return r;
}

// FUNCTION: LOGS 0x1001b880
unsigned long BF_AddDIR(char *dir, unsigned long a, unsigned long b)
{
    char path[260];
    char full[260];
    unsigned int i = 0;
    LOG_1012f140(full, dir);
    unsigned int n = LOG_101306a0(path, dir);
    if (n < 5)
        return 0;
    for (; i < n; i++) {
        if (path[i] == '>') {
            if (i) {
                n = i + 1;
                path[i] = '\\';
                break;
            }
            LOG_101306a0(path, path + 1);
            n = 0;
            goto prefix;
        }
    }
    if (i == n)
        n = LOG_1012f0e0(path, path);
    else {
prefix:
        LOG_1012f0e0(path, path);
    }
    LOG_1012f0a0(path);
    return LOG_1001b650(path, full, n, a, b);
}

// FUNCTION: LOGS 0x1001c3a0
unsigned long BF_LoadBF(char *name, unsigned long a)
{
    unsigned short buf[260];
    int l = LOG_1012efe0(name);
    int n = MultiByteToWideChar(CP_OEMCP, 0, name, l, buf, 260);
    buf[n] = 0;
    return LOG_1001bf10(buf, a);
}

// FUNCTION: LOGS 0x1001c700
unsigned long BF_UnloadBF(char *name)
{
    unsigned short buf[260];
    int l = LOG_1012efe0(name);
    int n = MultiByteToWideChar(CP_OEMCP, 0, name, l, buf, 260);
    buf[n] = 0;
    return LOG_1001c400(buf);
}

inline unsigned __int64 BFsize(void *f)
{
    s_BF_BF *p = BFfind(f);
    if (!p)
        return (unsigned __int64)-1;
    return p->m_size;
}

// FUNCTION: LOGS 0x1001c780
unsigned __int64 BF_FileSize(char *name)
{
    if (g_10241088)
        g_10241088(1, name, 0);
    void *f = LOG_10019ce0(name, 0, 1);
    if (!f)
        return (unsigned __int64)-1;
    unsigned __int64 s = BFsize(f);
    BF_FileClose(f);
    return s;
}

struct s_BF_FindFile {
    unsigned int m_size;        // +0x00
    unsigned int m_pos;         // +0x04
    unsigned char *m_buf;       // +0x08
    int m_0c;                   // +0x0c
};

int LOG_1001c8f0(int *tab, char *mask, int sub, s_BF_FindFile *ff); // 0x1001c8f0

inline char *BFfindNext(s_BF_FindFile *ff)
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

// STUB: LOGS 0x1001d3e0 eax/ecx swap in the inlined FindNextFile
char *BF_FindFirstFileBF(char *mask, int sub, s_BF_FindFile *ff)
{
    char buf[260];
    if (!g_1024119c || !mask)
        return 0;
    LOG_101306a0(buf, mask);
    LOG_1012f0a0(buf);
    LOG_10130670(ff, sizeof(s_BF_FindFile));
    ff->m_buf = (unsigned char *)VirtualAlloc(0, 0x4000000, MEM_RESERVE, PAGE_READWRITE);
    if (!ff->m_buf)
        return 0;
    LOG_1001c8f0(g_10241040, buf, sub, ff);
    if (!ff)
        return 0;
    if (ff->m_buf) {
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

// FUNCTION: LOGS 0x1001d4b0
char *BF_FindNextFile(s_BF_FindFile *ff)
{
    if (ff && ff->m_buf) {
        if (ff->m_pos < ff->m_size) {
            unsigned int b = (unsigned int)ff->m_buf;
            unsigned int p = ff->m_pos;
            unsigned int len = *(unsigned char *)(p + b);
            ff->m_pos = p + len + 2;
            return (char *)(p + b + 1);
        }
        VirtualFree(ff->m_buf, 0, MEM_RELEASE);
        ff->m_buf = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x1001d500
void BF_FindFileStop(s_BF_FindFile *ff)
{
    if (ff && ff->m_buf) {
        VirtualFree(ff->m_buf, 0, MEM_RELEASE);
        ff->m_buf = 0;
    }
}
