// logs.dll: BF_UnloadBF: taking a .cbf out and reading the others again.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned __int64 u64;

struct s_BFhead {               // 0x34 bytes
    ulong m_sig;                // +0x00  'BIGF'
    ulong m_ver;                // +0x04
    ulong m_total[2];           // +0x08
    ulong _10[9];
};

struct s_BFitem {
    HANDLE m_f;                 // +0x00
    void *m_4;                  // +0x04
    int _08;
    unsigned short *m_name;     // +0x0c
    s_BFhead m_head;            // +0x10
};

struct s_BF_BF {
    void *m_f;                  // +0x00
};

struct s_BFopen {
    void *m_f;                  // +0x00
    s_BF_BF *m_p;               // +0x04
};

struct s_BFdirItem;
struct s_WTab;

struct s_BFdir {
    unsigned int m_n;           // +0x00
    s_BFdirItem **m_item;       // +0x04
    unsigned int m_maxBytes;    // +0x08
    char *m_buf;                // +0x0c
    unsigned int m_commit;      // +0x10
    unsigned int m_used;        // +0x14
};

extern s_BFdir g_10241040;
extern s_BFopen *g_10241058;
extern unsigned int g_10241060;
extern ulong g_10241080;
extern int g_10241084;
extern s_WTab *g_10241090;
extern int g_1024119c;

ulong LOG_10019070(unsigned short *name, ulong n, unsigned short *buf, unsigned short **part); // 0x10019070
int LOG_10130920(unsigned short *d, unsigned short *s); // 0x10130920
ulong LOG_10130e70(s_WTab *t, ulong *n); // 0x10130e70
int LOG_10130e10(s_WTab *t, int i, ulong *id, s_BFitem **item); // 0x10130e10
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
int LOG_10130770(unsigned short *a, unsigned short *b); // 0x10130770
void BF_FileClose(void *f); // 0x1001a2c0
void LOG_10130670(void *p, ulong n); // 0x10130670
u64 FIO_SeekSet(HANDLE f, u64 pos); // 0x1012f2f0
ulong FIO_Read(HANDLE f, void *buf, ulong n); // 0x1012f290
u64 FIO_Size(HANDLE f); // 0x1012f390
int LOG_1001b960(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001b960
int LOG_1001baf0(s_BFdir *dir, HANDLE f, s_BFhead *h, void *p); // 0x1001baf0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0

// STUB: LOGS 0x1001c400 register choice and stack layout
ulong LOG_1001c400(unsigned short *name)
{
    if (!g_1024119c)
        return 0x1000000d;
    unsigned short full[260];
    unsigned short *part;
    LOG_10019070(name, 260, full, &part);
    LOG_10130920(full, full);
    ulong n;
    if (LOG_10130e70(g_10241090, &n))
        return 0x1000000b;
    if (!n)
        return 0xffffffff;
    ulong id;
    s_BFitem *it;
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (!LOG_10130e10(g_10241090, i, &id, &it)) {
            if (!LOG_10130770(full, it->m_name))
                break;
            LOG_10130e30(g_10241090, id);
        }
    }
    if (i == n)
        return 0xffffffff;
    for (i = 0; i < g_10241060; i++) {
        if (g_10241058[i].m_f && g_10241058[i].m_p && g_10241058[i].m_p->m_f == (void *)id)
            BF_FileClose(g_10241058[i].m_f);
    }
    LOG_10130e30(g_10241090, id);
    LOG_10130e30(g_10241090, id);
    n--;
    LOG_10130670(g_10241040.m_item, g_10241040.m_n * 4);
    g_10241040.m_used = 0;
    g_10241040.m_n = 0;
    ulong r;
    for (i = 0; i < n; i++) {
        if (!LOG_10130e10(g_10241090, i, &id, &it)) {
            FIO_SeekSet(it->m_f, 0);
            HANDLE f = it->m_f;
            void *p4 = it->m_4;
            s_BFhead *keep = &it->m_head;
            s_BFhead h;
            if (FIO_Read(f, &h, sizeof(h)) != sizeof(h) || h.m_sig != 0x46474942 || FIO_Size(f) != *(u64 *)h.m_total
                || (g_10241080 && g_10241080 != h.m_ver)) {
                r = 0x10000007;
                goto fail;
            }
            switch (h.m_ver) {
            case 0x4c425a00:
                r = LOG_1001b960(&g_10241040, f, &h, p4);
                break;
            case 0x4c425a01:
                r = LOG_1001baf0(&g_10241040, f, &h, p4);
                break;
            default:
                r = 0x10000007;
                break;
            }
            if (!r && keep)
                *keep = h;
            if (r)
                goto fail;
            LOG_10130e30(g_10241090, id);
        }
    }
    return 0;
fail:
    char msg[512];
    LOG_101307d0(msg, "Cannot reload BF file");
    if (g_10241084)
        MessageBoxA(0, msg, "UnloadBF Error", 0);
    return r;
}
