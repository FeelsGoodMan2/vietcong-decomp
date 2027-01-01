// logs.dll: s_COM_CBFH_DiferencesTable, table of files that differ between hash lists.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_110cb9f0;

void *BF_FileOpen(char *name, unsigned long mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void COM_DesktopWrite(char *txt); // 0x1013d670
void LOG_10130630(void *p); // 0x10130630

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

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
    char *Name(int i) { return i >= 0 && i < m_count ? m_items[i].m_name : 0; }
    unsigned char *Hash(int i) { return i >= 0 && i < m_count ? m_items[i].m_hash : 0; }
    int Find(char *name)
    {
        for (int i = 0; i < m_count; i++)
            if (!_stricmp(name, m_items[i].m_name))
                return i;
        return -5;
    }
};

class c_LogHashDb {
public:
    int m_count;                // +0x000
    int m_cap;                  // +0x004
    c_LogHashList *m_lists;     // +0x008
    c_LogHashList *List(int i) { return i >= 0 && i < m_count ? &m_lists[i] : 0; }
};

struct s_LogDiffItem {
    int m_n;                    // +0x00
    char *m_name;               // +0x04
    unsigned char *m_hash;      // +0x08
};

class s_COM_CBFH_DiferencesTable {
public:
    int m_count;                // +0x00
    int m_cap;                  // +0x04
    int m_hashSize;             // +0x08
    s_LogDiffItem *m_items;     // +0x0c
    s_COM_CBFH_DiferencesTable();
    void Init();
    int Build(c_LogHashDb *db);
    int Clear();
    int Count(int i);
    int Find(char *name);
    unsigned char *Hash(int i, int k);
    unsigned char *HashI(int i, int k)
    {
        if (i >= 0 && i < m_count && k >= 0 && k < m_hashSize)
            return m_items[i].m_hash + k * m_hashSize;
        return 0;
    }
    int Save(char *name);
    int Load(char *name);
    int LogToFile(char *name);
};

// FUNCTION: LOGS 0x10045a90
void s_COM_CBFH_DiferencesTable::Init()
{
    m_count = 0;
    m_cap = 0;
    m_hashSize = 0;
    m_items = 0;
}

static inline int SameHash(unsigned char *a, unsigned char *b, int n)
{
    for (int i = 0; i < n; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

static __forceinline int *AllocPairs(int listCount)
{
    return (int *)HeapAlloc(g_110cb9f0, 0, (listCount - 1) * 2 * sizeof(int));
}

static __forceinline s_LogDiffItem *AllocDiffItems(int n)
{
    return (s_LogDiffItem *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_LogDiffItem));
}

// FUNCTION: LOGS 0x10045aa0
int s_COM_CBFH_DiferencesTable::Build(c_LogHashDb *db)
{
    char buf[256];
    int *pairs;
    int i, j, k, n, f, last;
    m_count = 0;
    m_cap = 0;
    m_items = 0;
    if (db->m_count < 2)
        return 0;
    m_hashSize = db->List(0)->m_hashSize;
    pairs = AllocPairs(db->m_count);
    if (!pairs)
        return -1;
    last = 0;
    for (i = 0; i < db->List(0)->m_count; i++) {
        if (last != i / 100) {
            last = i / 100;
            sprintf(buf, "%d / %d                                                       ", i, db->List(0)->m_count);
            COM_DesktopWrite(buf);
        }
        n = 0;
        for (j = 1; j < db->m_count; j++) {
            f = db->List(j)->Find(db->List(0)->Name(i));
            if (f != -5) {
                if (!SameHash(db->List(0)->Hash(i), db->List(j)->Hash(f), m_hashSize)) {
                    for (k = 0; k < n; k += 2)
                        if (SameHash(db->List(pairs[k])->Hash(pairs[k + 1]), db->List(j)->Hash(f), m_hashSize))
                            break;
                    if (k == n) {
                        pairs[n] = j;
                        pairs[n + 1] = f;
                        n += 2;
                    }
                }
            }
        }
        if (n > 0) {
            if (m_count == m_cap) {
                s_LogDiffItem *p = AllocDiffItems(m_cap + 20);
                if (!p) {
                    HeapFree(g_110cb9f0, 0, pairs);
                    return -1;
                }
                if (m_count > 0)
                    memcpy(p, m_items, m_count * sizeof(s_LogDiffItem));
                if (m_cap > 0)
                    FREE(m_items);
                m_items = p;
                m_cap += 20;
            }
            m_items[m_count].m_n = n / 2 + 1;
            int l = strlen(db->List(0)->Name(i)) + 1;
            m_items[m_count].m_name = (char *)HeapAlloc(g_110cb9f0, 0, m_items[m_count].m_n * m_hashSize + l);
            if (!m_items[m_count].m_name) {
                HeapFree(g_110cb9f0, 0, pairs);
                return -1;
            }
            memcpy(m_items[m_count].m_name, db->List(0)->Name(i), l);
            m_items[m_count].m_hash = (unsigned char *)m_items[m_count].m_name + l;
            memcpy(m_items[m_count].m_hash, db->List(0)->Hash(i), m_hashSize);
            for (k = 0; k < m_items[m_count].m_n - 1; k++)
                memcpy(m_items[m_count].m_hash + (k + 1) * m_hashSize, db->List(pairs[k * 2])->Hash(pairs[k * 2 + 1]), m_hashSize);
            m_count++;
        }
    }
    HeapFree(g_110cb9f0, 0, pairs);
    return 0;
}

// FUNCTION: LOGS 0x10046070
int s_COM_CBFH_DiferencesTable::Clear()
{
    for (m_count--; m_count >= 0; m_count--)
        FREE(m_items[m_count].m_name);
    if (m_cap > 0) {
        FREE(m_items);
        m_cap = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x100460f0
int s_COM_CBFH_DiferencesTable::Count(int i)
{
    if (i >= 0 && i < m_count)
        return m_items[i].m_n;
    return -3;
}

// FUNCTION: LOGS 0x10046110
int s_COM_CBFH_DiferencesTable::Find(char *name)
{
    for (int i = 0; i < m_count; i++)
        if (!_stricmp(name, m_items[i].m_name))
            return i;
    return -2;
}

// FUNCTION: LOGS 0x10046160
unsigned char *s_COM_CBFH_DiferencesTable::Hash(int i, int k)
{
    return HashI(i, k);
}

// FUNCTION: LOGS 0x100461a0
int s_COM_CBFH_DiferencesTable::Save(char *name)
{
    FILE *f;
    int i, l;
    f = fopen(name, "wb");
    if (!f)
        return -4;
    i = 0xeeaaffee;
    if (fwrite(&i, 1, 4, f) < 4) {
        fclose(f);
        return -5;
    }
    if (fwrite(&m_count, 1, 4, f) < 4) {
        fclose(f);
        return -5;
    }
    if (fwrite(&m_hashSize, 1, 4, f) < 4) {
        fclose(f);
        return -5;
    }
    for (i = 0; i < m_count; i++) {
        if (fwrite(&m_items[i].m_n, 1, 4, f) < 4) {
            fclose(f);
            return -5;
        }
        l = strlen(m_items[i].m_name) + m_items[i].m_n * m_hashSize + 1;
        if (fwrite(&l, 1, 4, f) < 4) {
            fclose(f);
            return -5;
        }
        if (l > (int)fwrite(m_items[i].m_name, 1, l, f)) {
            fclose(f);
            return -5;
        }
    }
    fclose(f);
    return 0;
}

// FUNCTION: LOGS 0x10046320
int s_COM_CBFH_DiferencesTable::Load(char *name)
{
    void *f;
    int i, l;
    f = BF_FileOpen(name, 0x80000000, 0);
    if (!f)
        return -4;
    if (BF_FileRead(f, &i, 4) != 4) {
        BF_FileClose(f);
        return -6;
    }
    if (i != 0xeeaaffee) {
        BF_FileClose(f);
        return -7;
    }
    if (BF_FileRead(f, &m_count, 4) != 4) {
        BF_FileClose(f);
        return -6;
    }
    if (BF_FileRead(f, &m_hashSize, 4) != 4) {
        BF_FileClose(f);
        return -6;
    }
    m_cap = m_count;
    m_items = (s_LogDiffItem *)HeapAlloc(g_110cb9f0, 0, m_count * sizeof(s_LogDiffItem));
    if (!m_items) {
        m_count = 0;
        BF_FileClose(f);
        return -1;
    }
    for (i = 0; i < m_count; i++) {
        if (BF_FileRead(f, &m_items[i].m_n, 4) != 4) {
            m_count = i;
            BF_FileClose(f);
            return -6;
        }
        if (BF_FileRead(f, &l, 4) != 4) {
            m_count = i;
            BF_FileClose(f);
            return -6;
        }
        m_items[i].m_name = (char *)HeapAlloc(g_110cb9f0, 0, l);
        if (!m_items[i].m_name) {
            m_count = i;
            BF_FileClose(f);
            return -1;
        }
        if (l != (int)BF_FileRead(f, m_items[i].m_name, l)) {
            FREE(m_items[i].m_name);
            m_count = i;
            BF_FileClose(f);
            return -6;
        }
        m_items[i].m_hash = (unsigned char *)m_items[i].m_name + strlen(m_items[i].m_name) + 1;
    }
    BF_FileClose(f);
    return 0;
}

// FUNCTION: LOGS 0x10046580
int s_COM_CBFH_DiferencesTable::LogToFile(char *name)
{
    FILE *f;
    int i, k;
    unsigned int j;
    f = fopen(name, "wt");
    if (!f)
        return -4;
    if (fprintf(f, "s_COM_CBFH_DiferencesTable::LogToFile() result:\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\nNumber of items:  %d\nHash bytes count: %d\n\nItem list log:\n", m_count, m_hashSize) < 0) {
        fclose(f);
        return -5;
    }
    for (i = 0; i < m_count; i++) {
        if (fprintf(f, "[%d]-----------------------------------------------------------------------\n    Number of hahses: %d\n    Path: '%s'\n", i, m_items[i].m_n, m_items[i].m_name) < 0) {
            fclose(f);
            return -5;
        }
        for (k = 0; k < m_items[i].m_n; k++) {
            fprintf(f, "      %d) ", k);
            unsigned char *h = HashI(i, k);
            for (j = 0; j < 20; j++)
                fprintf(f, "%02x", h[j]);
            fprintf(f, "\n");
        }
    }
    fclose(f);
    return 0;
}

// FUNCTION: LOGS 0x100466d0
s_COM_CBFH_DiferencesTable::s_COM_CBFH_DiferencesTable()
{
    m_count = 0;
    m_cap = 0;
    m_hashSize = 0;
    m_items = 0;
}

// FUNCTION: LOGS 0x100466f0
int LOG_100466f0(int, HANDLE *h)
{
    CloseHandle(*h);
    LOG_10130630(h);
    return 1;
}

struct s_LogThreeBufs {
    void *m_0;                  // +0x00
    void *m_4;                  // +0x04
    void *m_8;                  // +0x08
};

// FUNCTION: LOGS 0x10046710
int LOG_10046710(int, s_LogThreeBufs *p)
{
    if (p->m_8)
        LOG_10130630(p->m_8);
    if (p->m_0)
        LOG_10130630(p->m_0);
    if (p->m_4)
        LOG_10130630(p->m_4);
    LOG_10130630(p);
    return 1;
}
