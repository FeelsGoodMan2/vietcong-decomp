// logs.dll: writing the files collected by BF_AddFile into .cbf archives.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned __int64 u64;

// one file of the archive being made
struct s_BFdirItem {
    int _00[2];
    u64 m_pos;                  // +0x08  in the archive
    unsigned long m_10;         // +0x10
    FILETIME m_time;            // +0x14
    unsigned long _1c;
    u64 m_size;                 // +0x20
    unsigned long m_packed;     // +0x28
    unsigned long m_method;     // +0x2c  0 stored, 1 lzw
    unsigned long m_path;       // +0x30  length of the part of the name that is not stored
    int _34[4];
    char m_name[4];             // +0x44

    char *Stored() { return m_name + m_path; } // the part of the name that is stored
};

#pragma pack(push, 4)
// start of a .cbf file, 0x40 bytes with padding
struct s_BFhead {
    unsigned long m_sig;        // +0x00  'BIGF'
    unsigned long m_ver;        // +0x04  1 'ZBL'
    u64 m_total;                // +0x08  size of the archive
    unsigned long m_n;          // +0x10  files
    u64 m_dir;                  // +0x14  position of the file table
    u64 m_dirSize;              // +0x1c
    u64 m_start;                // +0x24  position of the first file
    FILETIME m_time;            // +0x2c
};
#pragma pack(pop)

#pragma pack(push, 1)
struct s_BFcomment {
    unsigned short m_type;      // +0x00
    unsigned long m_len;        // +0x02
};

// record of the file table
struct s_BFrecord {
    unsigned short m_len;       // +0x00  of what follows
    u64 m_pos;                  // +0x02
    unsigned long m_10;         // +0x0a
    FILETIME m_time;            // +0x0e
    u64 m_size;                 // +0x16
    unsigned long m_packed;     // +0x1e
    unsigned long m_method;     // +0x22
    unsigned long m_path;       // +0x26
    char m_name[1];             // +0x2a
};
#pragma pack(pop)

extern HANDLE g_110cb9f0;
extern struct s_BFdir g_10241040;
#define g_10241040 (*(unsigned int *)&g_10241040) // number of files
#define g_10241044 (*(s_BFdirItem ***)((char *)&g_10241040 + 0x4))
extern u64 g_10241068;          // bytes in all files
extern unsigned char g_10173eec[16];

int LOG_10130570(HANDLE f); // 0x10130570
void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
HANDLE FIO_Create(char *name, int force); // 0x1012f210
unsigned long FIO_Write(HANDLE f, void *buf, unsigned long n); // 0x1012f2c0
u64 FIO_SeekSet(HANDLE f, u64 pos); // 0x1012f2f0
u64 FIO_AppendFile(HANDLE out, char *name, char key, char add); // 0x1012f3d0
int LOG_1001a9f0(HANDLE f, char *name, u64 *size); // 0x1001a9f0

static inline void PartName(char *out, char *name, unsigned int part)
{
    char *p = name;
    while (*p != '.' && *p)
        p++;
    if (*p == '.') {
        *p = 0;
        sprintf(out, "%s_%02d", name, part);
        *p = '.';
        LOG_101306a0(out + LOG_1012efe0(out), p);
    } else
        sprintf(out, "%s_%02d", name, part);
}

static inline unsigned long WriteHead(HANDLE f, s_BFhead *h)
{
    char buf[64];
    if (FIO_SeekSet(f, 0))
        return 0;
    h->m_sig = 0x46474942;
    h->m_ver = 0x4c425a01;
    GetSystemTimeAsFileTime(&h->m_time);
    memset(buf, 0, sizeof(buf));
    LOG_1012ef80(buf, h, sizeof(s_BFhead));
    if (FIO_Write(f, buf, sizeof(buf)) != sizeof(buf))
        return 0;
    return sizeof(buf);
}

static inline void Crypt(unsigned char *p, unsigned int n, unsigned int key)
{
    key &= 15;
    for (unsigned int k = 0; k < n; k++) {
        *p ^= g_10173eec[key];
        key = *p & 15;
        p++;
    }
}

// STUB: LOGS 0x1001ad10 one lea uses eax instead of ecx in the record copy
unsigned long BF_SaveBF(char *name, u64 limit, char *comment, void (*progress)(char *, unsigned long))
{
    char text[260];
    char file[260];
    s_BFhead h;
    u64 packed = 0;
    u64 done = 0;
    unsigned int first = 0;
    unsigned int part = 0;
    int ok = 1;
    unsigned int i;
    sprintf(text, "\n\nSaving CBF: %d files (step #1)\n-------------------------------------------\n", g_10241040);
    OutputDebugStringA(text);
    while (first < g_10241040) {
        HANDLE f;
        part++;
        if (part > 1) {
            PartName(file, name, part);
            f = FIO_Create(file, 1);
        } else {
            LOG_101306a0(file, name);
            f = FIO_Create(name, 1);
        }
        sprintf(text, "Creating big file: %s\n", file);
        OutputDebugStringA(text);
        if (!f) {
            OutputDebugStringA("Creating bigfile failed\n");
            return 0x10000004;
        }
        h.m_total = WriteHead(f, &h);
        if (!h.m_total) {
            OutputDebugStringA("Error while saving header\n");
            LOG_10130570(f);
            return 0x10000005;
        }
        h.m_n = 0;
        h.m_dirSize = 0;
        h.m_start = h.m_total;
        if (comment && LOG_1012efe0(comment)) {
            s_BFcomment c;
            LOG_10130670(&c, sizeof(c));
            c.m_type = 1;
            c.m_len = LOG_1012efe0(comment);
            FIO_Write(f, &c, sizeof(c));
            FIO_Write(f, comment, LOG_1012efe0(comment));
            h.m_start += c.m_len + sizeof(c);
            h.m_total += c.m_len + sizeof(c);
        }
        int full = 0;
        i = first;
        while (i < g_10241040 && !full) {
            u64 pos = h.m_total;
            g_10241044[i]->m_pos = h.m_total;
            if (g_10241044[i]->m_method) {
                switch (g_10241044[i]->m_method) {
                case 1:
                    ok = LOG_1001a9f0(f, g_10241044[i]->m_name, &packed);
                    break;
                default:
                    packed = (unsigned long)g_10241044[i]->m_size;
                    break;
                }
                if (packed >= g_10241044[i]->m_size) {
                    // packing does not help
                    g_10241044[i]->m_method = 0;
                    if (FIO_SeekSet(f, g_10241044[i]->m_pos) != g_10241044[i]->m_pos) {
                        OutputDebugStringA("V_FileAddXOR() failed\n");
                        ok = 0;
                    }
                    SetEndOfFile(f);
                } else {
                    sprintf(text, "LZW: %s (%d / %d)\n", g_10241044[i]->m_name, (unsigned long)packed, (unsigned long)g_10241044[i]->m_size);
                    OutputDebugStringA(text);
                    h.m_total += packed;
                    g_10241044[i]->m_packed = (unsigned long)packed;
                }
            }
            if (!g_10241044[i]->m_method) {
                sprintf(text, "STORE: %s (%d)\n", g_10241044[i]->m_name, (unsigned long)g_10241044[i]->m_size);
                OutputDebugStringA(text);
                unsigned char key = (unsigned char)g_10241044[i]->m_size;
                if (FIO_AppendFile(f, g_10241044[i]->m_name, key, 'Z' - key) != g_10241044[i]->m_size) {
                    OutputDebugStringA("V_FileAddXOR() failed\n");
                    ok = 0;
                }
                h.m_total += g_10241044[i]->m_size;
            }
            if (!ok) {
                LOG_10130570(f);
                return 0x10000005;
            }
            if (limit && h.m_total > limit && i != first) {
                // this file goes to the next part
                if (FIO_SeekSet(f, g_10241044[i]->m_pos) != g_10241044[i]->m_pos)
                    ok = 0;
                h.m_total = pos;
                SetEndOfFile(f);
                full = 1;
            } else
                i++;
            if (progress) {
                if (i >= g_10241040)
                    break;
                if (!full) {
                    progress(g_10241044[i]->m_name, (unsigned long)(done * 100 / g_10241068));
                    done += g_10241044[i]->m_size;
                }
            }
        }
        if (progress)
            progress(" headers...", 101);
        char *buf = (char *)HeapAlloc(g_110cb9f0, 0, 0x10000);
        if (!buf) {
            LOG_10130570(f);
            return 0x10000001;
        }
        sprintf(text, "Saving CBF: %s  (%d) files (step #2)\n-------------------------------------------\n", file, i - first);
        OutputDebugStringA(text);
        h.m_n = i - first;
        h.m_dir = h.m_total;
        unsigned int used = 0;
        for (unsigned int j = first; j < i; j++) {
            s_BFrecord *r = (s_BFrecord *)(buf + used);
            r->m_pos = g_10241044[j]->m_pos;
            r->m_10 = g_10241044[j]->m_10;
            r->m_time = g_10241044[j]->m_time;
            r->m_size = g_10241044[j]->m_size;
            r->m_packed = g_10241044[j]->m_packed;
            r->m_method = g_10241044[j]->m_method;
            r->m_path = g_10241044[j]->m_path;
            char *src = g_10241044[j]->Stored();
            unsigned int n = LOG_101306a0(r->m_name, src);
            r->m_len = n + 0x29;
            Crypt((unsigned char *)&r->m_pos, r->m_len, *(unsigned char *)r);
            n += 0x2b;
            used += n;
            h.m_dirSize += n;
            if (used + 0x12f > 0x10000 || j + 1 == i) {
                if (FIO_Write(f, buf, used) != used) {
                    LOG_10130570(f);
                    if (buf)
                        HeapFree(g_110cb9f0, 0, buf);
                    OutputDebugStringA("Error writing data to the disk!\n");
                    return 0x10000005;
                }
                used = 0;
            }
        }
        h.m_total += h.m_dirSize;
        WriteHead(f, &h);
        LOG_10130570(f);
        HeapFree(g_110cb9f0, 0, buf);
        first += h.m_n;
    }
    if (part > 1) {
        PartName(file, name, 1);
        MoveFileA(name, file);
    }
    if (progress)
        progress(" Done", 100);
    return 0;
}
