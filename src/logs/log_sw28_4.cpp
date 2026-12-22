// logs.dll: file hash lists.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern HANDLE g_110cb9f0;

void *BF_FileOpen(char *name, unsigned long mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
int CRPT_GetHash(unsigned char *data, unsigned long n, unsigned char *hash); // 0x10043190

class c_LogKeyBase {
public:
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual int v0c(int a, int b);
    int M_10044460(unsigned short a, unsigned short b);
};

// FUNCTION: LOGS 0x10044460
int c_LogKeyBase::M_10044460(unsigned short a, unsigned short b)
{
    return v0c(a, b);
}

struct s_LogDigits {
    int m_n;                    // +0x00
    unsigned short *m_d;        // +0x04
    s_LogDigits(int n);
};

// FUNCTION: LOGS 0x10044920
s_LogDigits::s_LogDigits(int n)
{
    m_n = n;
    m_d = new unsigned short[n];
}

struct s_LogHashItem {
    char *m_name;               // +0x00
    unsigned char *m_hash;      // +0x04
};

class c_LogHashList {
public:
    int m_count;                // +0x00
    int m_cap;                  // +0x04
    int m_hashSize;             // +0x08
    s_LogHashItem *m_items;     // +0x0c
    int Clear();
    int Add(char *name);
};

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// FUNCTION: LOGS 0x10044940
int c_LogHashList::Clear()
{
    for (m_count--; m_count >= 0; m_count--)
        FREE(m_items[m_count].m_name);
    if (m_cap > 0) {
        FREE(m_items);
        m_cap = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x100449b0
int c_LogHashList::Add(char *name)
{
    if (m_count == m_cap) {
        s_LogHashItem *p = (s_LogHashItem *)HeapAlloc(g_110cb9f0, 0, (m_cap + 100) * sizeof(s_LogHashItem));
        if (!p)
            return -1;
        if (m_count > 0)
            memcpy(p, m_items, m_count * sizeof(s_LogHashItem));
        if (m_cap > 0)
            FREE(m_items);
        m_items = p;
        m_cap += 100;
    }
    void *f = BF_FileOpen(name, 0x80000000, 0);
    if (!f)
        return -2;
    unsigned char *buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, (unsigned long)BF_FileSize(f));
    if (!buf) {
        BF_FileClose(f);
        return -1;
    }
    if ((unsigned long)BF_FileSize(f) != BF_FileRead(f, buf, (unsigned long)BF_FileSize(f))) {
        HeapFree(g_110cb9f0, 0, buf);
        BF_FileClose(f);
        return -3;
    }
    int l = strlen(name);
    l++;
    m_items[m_count].m_name = (char *)HeapAlloc(g_110cb9f0, 0, m_hashSize + l);
    if (!m_items[m_count].m_name) {
        HeapFree(g_110cb9f0, 0, buf);
        BF_FileClose(f);
        return -1;
    }
    m_items[m_count].m_hash = (unsigned char *)m_items[m_count].m_name + l;
    if (!CRPT_GetHash(buf, (unsigned long)BF_FileSize(f), m_items[m_count].m_hash)) {
        HeapFree(g_110cb9f0, 0, buf);
        FREE(m_items[m_count].m_name);
        BF_FileClose(f);
        return -4;
    }
    memcpy(m_items[m_count].m_name, name, l);
    m_count++;
    HeapFree(g_110cb9f0, 0, buf);
    BF_FileClose(f);
    return 0;
}

class c_LogHashDb {
public:
    int m_count;                // +0x000
    int m_cap;                  // +0x004
    c_LogHashList *m_lists;     // +0x008
    int m_c;                    // +0x00c
    int m_10;                   // +0x010
    char *m_ring[100];          // +0x014
    int m_head;                 // +0x1a4
    int m_tail;                 // +0x1a8
    char *m_stack[100];         // +0x1ac
    int m_top;                  // +0x33c
    void Init();
    int Clear();
};

// FUNCTION: LOGS 0x10044bf0
void c_LogHashDb::Init()
{
    m_count = 0;
    m_cap = 0;
    m_lists = 0;
    m_c = 0;
    m_head = 0;
    m_tail = 0;
    m_top = 0;
}

// FUNCTION: LOGS 0x10044c10
int c_LogHashDb::Clear()
{
    for (m_count--; m_count >= 0; m_count--)
        m_lists[m_count].Clear();
    if (m_cap > 0) {
        FREE(m_lists);
        m_cap = 0;
    }
    while (m_head != m_tail) {
        FREE(m_ring[m_head]);
        m_head = (m_head + 1) % 100;
    }
    while (m_top > 0) {
        FREE(m_stack[m_top - 1]);
        m_top--;
    }
    return 0;
}

struct s_BF_FindFile {
    int _00[4];
};

void COM_DesktopWrite(char *txt); // 0x1013d670
char *BF_FindFirstFileBF(char *mask, int sub, s_BF_FindFile *ff); // 0x1001d3e0
char *BF_FindNextFile(s_BF_FindFile *ff); // 0x1001d4b0

class c_LogHashFinder {
public:
    int m_count;                // +0x000
    int m_cap;                  // +0x004
    c_LogHashList *m_lists;     // +0x008
    int m_c;                    // +0x00c
    char **m_skipExt;           // +0x010
    char *m_ring[100];          // +0x014
    int m_head;                 // +0x1a4
    int m_tail;                 // +0x1a8
    char *m_stack[100];         // +0x1ac
    int m_top;                  // +0x33c
    int m_340;                  // +0x340
    char *m_title;              // +0x344
    c_LogHashFinder();
    int SearchBF(int list);
};

// FUNCTION: LOGS 0x10045890
int c_LogHashFinder::SearchBF(int list)
{
    char buf[260];
    s_BF_FindFile ff;
    char *s;
    int i, a, b;
    sprintf(buf, "%d - %s - Searching                                         ", m_340, m_title);
    COM_DesktopWrite(buf);
    s = BF_FindFirstFileBF("*.*", 1, &ff);
    while (s) {
        if (m_skipExt && m_skipExt[0]) {
            for (i = 0; m_skipExt[i]; i++) {
                a = strlen(s) - 1;
                b = strlen(m_skipExt[i]) - 1;
                while (a >= 0 && b >= 0 && s[a] != '.' && m_skipExt[i][b] != '.') {
                    if (tolower(s[a]) != tolower(m_skipExt[i][b]))
                        break;
                    a--;
                    b--;
                }
                if (tolower(s[a]) == tolower(m_skipExt[i][b]))
                    goto next;
            }
        }
        sprintf(buf, "%d - %s - %s                                                  ", m_340, m_title, s);
        COM_DesktopWrite(buf);
        if (m_lists[list].Add(s))
            return -5;
next:
        s = BF_FindNextFile(&ff);
    }
    return 0;
}

// FUNCTION: LOGS 0x10045a50
c_LogHashFinder::c_LogHashFinder()
{
    m_count = 0;
    m_cap = 0;
    m_lists = 0;
    m_c = 0;
    m_head = 0;
    m_tail = 0;
    m_top = 0;
}
