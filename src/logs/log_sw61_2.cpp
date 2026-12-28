// logs.dll: adding a name to the sorted file table and the debugger's variable name dialog.
#include <windows.h>
#include <string.h>

struct s_BFdirItem {
    int _00[14];
    int m_38;                   // +0x38
    int m_3c;                   // +0x3c
    int m_40;                   // +0x40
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

extern HANDLE g_110cb9f0;
extern struct s_BFdir g_10241040;
#define g_10241040 (*(unsigned int *)&g_10241040)
#define g_10241044 (*(s_BFdirItem ***)((char *)&g_10241040 + 0x4))
#define g_10241048 (*(unsigned int *)((char *)&g_10241040 + 0x8))

int LOG_100194d0(char *name, unsigned int *idx); // 0x100194d0
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
int LOG_1012f010(char *a, char *b); // 0x1012f010
unsigned long LOG_1012f0a0(char *s); // 0x1012f0a0
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0

// makes room for one pointer at pos
static __forceinline void OpenSlot(unsigned int pos)
{
    unsigned int n = g_10241040;
    s_BFdirItem **old = g_10241044;
    s_BFdirItem **t;
    s_BFdirItem **d;
    if (n * 4 + 8 > g_10241048) {
        g_10241048 += 0x10000;
        t = (s_BFdirItem **)HeapAlloc(g_110cb9f0, 0, g_10241048);
        d = t;
        if (pos)
            LOG_1012ef80(t, old, pos * 4);
    } else {
        t = 0;
        d = g_10241044;
    }
    __asm {
        mov ecx, n
        sub ecx, pos
        jbe done
        mov esi, old
        mov edi, n
        sub esi, 4
        shl edi, 2
        add esi, edi
        add edi, d
        pushf
        std
        rep movsd
        popf
    done:
    }
    if (t) {
        if (g_10241044)
            HeapFree(g_110cb9f0, 0, g_10241044);
        g_10241044 = t;
    }
}

// FUNCTION: LOGS 0x100195a0
int LOG_100195a0(s_BFdir *dir, char *name, s_BFdirItem **out)
{
    unsigned int len = LOG_1012f0a0(name);
    if (!len)
        return 0;
    unsigned int used = dir->m_used + len + 0x48;
    if (used > dir->m_commit) {
        if (used > 0x4000000)
            return 0;
        void *p = VirtualAlloc(dir->m_buf + dir->m_commit, 0x8000, MEM_COMMIT, PAGE_READWRITE);
        if (p != dir->m_buf + dir->m_commit)
            return 0;
        dir->m_commit += 0x8000;
    }
    s_BFdirItem *it = (s_BFdirItem *)(dir->m_buf + dir->m_used);
    it->m_38 = 0;
    it->m_3c = 0;
    it->m_40 = 0;
    LOG_101306a0(it->m_name, name);
    unsigned int pos = 1;
    LOG_100194d0(it->m_name, &pos);
    if (dir->m_item[pos]) {
        int r = LOG_1012f010(name, dir->m_item[pos]->m_name);
        if (r) {
            if (r != 1) {
                if (r == -1)
                    OpenSlot(pos);
            } else {
                pos++;
                OpenSlot(pos);
            }
        } else {
            *out = 0;
            return 1;
        }
    }
    dir->m_item[pos] = it;
    dir->m_used = used;
    dir->m_n++;
    *out = it;
    return 1;
}
