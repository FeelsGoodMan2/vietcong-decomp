// pdcs.dll - texture database.

#include <windows.h>
#include <string.h>
#include <ctype.h>
#include "driver.h"
#include "texdb.h"

// FUNCTION: PDCS 0x10002e30
void TEXdir::Read(void *file)
{
    BF_FileRead(file, &m_nameLen, 4);
    m_name = (char *)HeapAlloc(g_hHeap, 0, m_nameLen + 1);
    BF_FileRead(file, m_name, m_nameLen + 1);
    BF_FileRead(file, &m_numEntries, 4);
    m_entries = (TEXentry *)HeapAlloc(g_hHeap, 0, m_numEntries * sizeof(TEXentry));
    for (unsigned int i = 0; i < m_numEntries; i++) {
        int len;
        BF_FileRead(file, &len, 4);
        m_entries[i].name = (char *)HeapAlloc(g_hHeap, 0, len + 1);
        BF_FileRead(file, m_entries[i].name, len + 1);
        BF_FileRead(file, &m_entries[i].m_04, 4);
        BF_FileRead(file, &m_entries[i].m_08, 4);
        BF_FileRead(file, &m_entries[i].m_0c, 4);
    }
}

// Names are ordered by length, then case-insensitively from the last character.
static inline int CompareNames(const char *a, int la, const char *b, int lb)
{
    if (la < lb)
        return -1;
    if (la > lb)
        return 1;
    for (la--, lb--; la >= 0 && lb >= 0; la--, lb--) {
        if (tolower(a[la]) < tolower(b[lb]))
            return -1;
        if (tolower(a[la]) > tolower(b[lb]))
            return 1;
    }
    return 0;
}

// FUNCTION: PDCS 0x10002f20
int TEXdb::AddName(const char *name, int insert)
{
    int len = strlen(name);
    int lo = 0;
    if (m_numNames) {
        int hi = m_numNames - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int c = CompareNames(name, len, m_names[mid], m_nameLens[mid]);
            if (c < 0)
                hi = mid - 1;
            else if (c > 0)
                lo = mid + 1;
            else
                return mid;
        }
    }
    if (insert) {
        for (unsigned int d = 0; d < m_numDirs; d++) {
            for (unsigned int e = 0; e < m_dirs[d].m_numEntries; e++) {
                if (m_dirs[d].m_entries[e].m_04 != -1 && (unsigned int)m_dirs[d].m_entries[e].m_04 >= (unsigned int)lo)
                    m_dirs[d].m_entries[e].m_04++;
                if (m_dirs[d].m_entries[e].m_08 != -1 && (unsigned int)m_dirs[d].m_entries[e].m_08 >= (unsigned int)lo)
                    m_dirs[d].m_entries[e].m_08++;
            }
        }
        for (int k = m_numNames; k > lo; k--) {
            m_names[k] = m_names[k - 1];
            m_nameLens[k] = m_nameLens[k - 1];
        }
        m_numNames++;
        m_names[lo] = (char *)HeapAlloc(g_hHeap, 0, len + 1);
        strcpy(m_names[lo], name);
        m_nameLens[lo] = len;
        return lo;
    }
    return -1;
}

// FUNCTION: PDCS 0x10003140
TEXdir *TEXdb::FindDir(const char *name, int *pos)
{
    if (!m_numDirs) {
        if (pos)
            *pos = 0;
        return NULL;
    }
    int len = strlen(name);
    int lo = 0;
    int hi = m_numDirs - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = CompareNames(name, len, m_dirs[mid].m_name, m_dirs[mid].m_nameLen);
        if (c < 0)
            hi = mid - 1;
        else if (c > 0)
            lo = mid + 1;
        else
            return &m_dirs[mid];
    }
    if (pos)
        *pos = lo;
    return NULL;
}

// FUNCTION: PDCS 0x10003280
void TEXdb::Close()
{
    unsigned int i;
    for (i = 0; i < m_numNames; i++) {
        if (m_names[i]) {
            HeapFree(g_hHeap, 0, m_names[i]);
            m_names[i] = NULL;
        }
    }
    m_numNames = 0;
    for (i = 0; i < m_numDirs; i++) {
        TEXdir *dir = &m_dirs[i];
        for (unsigned int e = 0; e < dir->m_numEntries; e++) {
            if (dir->m_entries[e].name)
                HeapFree(g_hHeap, 0, dir->m_entries[e].name);
        }
        if (dir->m_entries) {
            HeapFree(g_hHeap, 0, dir->m_entries);
            dir->m_entries = NULL;
        }
        dir->m_numEntries = 0;
        if (dir->m_name) {
            HeapFree(g_hHeap, 0, dir->m_name);
            dir->m_name = NULL;
        }
    }
    if (m_dirs) {
        HeapFree(g_hHeap, 0, m_dirs);
        m_dirs = NULL;
    }
    m_numDirs = 0;
    m_maxDirs = 0;
}

// FUNCTION: PDCS 0x10003380
int TEXdb::Load(const char *name)
{
    if (!BF_FileExist((char *)name))
        return 0;
    void *file = BF_FileOpen((char *)name, 0);
    unsigned int i;
    BF_FileRead(file, &i, 4);   // version
    if (i != 1) {
        LG(3, "s_TEXdb::Load() - obsolete format");
        BF_FileClose(file);
        return 0;
    }
    BF_FileRead(file, &m_numNames, 4);
    for (i = 0; i < m_numNames; i++) {
        BF_FileRead(file, &m_nameLens[i], 4);
        m_names[i] = (char *)HeapAlloc(g_hHeap, 0, m_nameLens[i] + 1);
        BF_FileRead(file, m_names[i], m_nameLens[i] + 1);
    }
    BF_FileRead(file, &m_numDirs, 4);
    m_maxDirs = m_numDirs;
    m_dirs = (TEXdir *)HeapAlloc(g_hHeap, 0, m_numDirs * sizeof(TEXdir));
    for (i = 0; i < m_numDirs; i++)
        m_dirs[i].Read(file);
    BF_FileClose(file);
    return 1;
}
