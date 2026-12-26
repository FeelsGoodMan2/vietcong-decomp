// logs.dll: collects the archives of a folder and hashes the files in them.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <io.h>

extern HANDLE g_110cb9f0;
extern int g_1036d878;
extern void *g_1036d87c;
extern int g_1036d880;

void COM_DesktopWrite(char *txt); // 0x1013d670
unsigned long BF_LoadBF(char *name, unsigned long a); // 0x1001c3a0
unsigned long BF_UnloadBF(char *name); // 0x1001c700

struct s_LogHashItem;

class c_LogHashList {
public:
    int m_count;                // +0x00
    int m_cap;                  // +0x04
    int m_hashSize;             // +0x08
    s_LogHashItem *m_items;     // +0x0c

    __forceinline void Init(int hashSize)
    {
        m_hashSize = hashSize;
        m_count = 0;
        m_cap = 0;
        m_items = 0;
    }
};

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_LogHashFinder {
public:
    int m_count;                // +0x000
    int m_cap;                  // +0x004
    c_LogHashList *m_lists;     // +0x008
    int m_sub;                  // +0x00c
    char **m_skipExt;           // +0x010
    char *m_ring[100];          // +0x014 folders to search
    int m_head;                 // +0x1a4
    int m_tail;                 // +0x1a8
    char *m_stack[100];         // +0x1ac archives found
    int m_top;                  // +0x33c
    int m_340;                  // +0x340
    char *m_title;              // +0x344

    int SearchBF(int list); // 0x10045890
    int M_10044cf0(char *dir, int sub, char **skip); // 0x10044cf0

    __forceinline void FreeRing()
    {
        while (m_head != m_tail) {
            FREE(m_ring[m_head]);
            m_head = (m_head + 1) % 100;
        }
    }
    __forceinline void FreeStack()
    {
        while (m_top > 0) {
            BF_UnloadBF(m_stack[m_top - 1]);
            FREE(m_stack[m_top - 1]);
            m_top--;
        }
    }
};

// STUB: LOGS 0x10044cf0 registers
int c_LogHashFinder::M_10044cf0(char *dir, int sub, char **skip)
{
    char path[1024];
    char buf[260];
    struct _finddata_t fd;
    long h;
    m_sub = sub;
    m_skipExt = skip;
    m_340 = 0;
    if (m_head == (m_tail + 1) % 100)
        return -7;
    g_1036d878 = strlen(dir) + 1;
    m_ring[m_tail] = (char *)HeapAlloc(g_110cb9f0, 0, g_1036d878);
    if (!m_ring[m_tail])
        return -1;
    memcpy(m_ring[m_tail], dir, g_1036d878);
    m_tail = (m_tail + 1) % 100;
    while (m_head != m_tail) {
        sprintf(path, "%s\\*.*", m_ring[m_head]);
        h = _findfirst(path, &fd);
        if (h != -1) {
            do {
                if (fd.name[0] == '.')
                    continue;
                if (0 != (fd.attrib & _A_SUBDIR)) {
                    if (m_sub != 1)
                        continue;
                    sprintf(path, "%s\\%s", dir, fd.name);
                    if (m_head == (m_tail + 1) % 100) {
                        _findclose(h);
                        FreeRing();
                        FreeStack();
                        return -6;
                    }
                    g_1036d878 = strlen(path) + 1;
                    m_ring[m_tail] = (char *)HeapAlloc(g_110cb9f0, 0, g_1036d878);
                    if (!m_ring[m_tail]) {
                        _findclose(h);
                        FreeRing();
                        FreeStack();
                        return -1;
                    }
                    memcpy(m_ring[m_tail], path, g_1036d878);
                    m_tail = (m_tail + 1) % 100;
                } else {
                    g_1036d878 = strlen(fd.name) - 1;
                    g_1036d880 = strlen("*.cbf") - 1;
                    while (g_1036d878 >= 0 && g_1036d880 >= 0 && fd.name[g_1036d878] != '.' && "*.cbf"[g_1036d880] != '.') {
                        if (tolower(fd.name[g_1036d878]) != tolower("*.cbf"[g_1036d880]))
                            break;
                        g_1036d878--;
                        g_1036d880--;
                    }
                    if (tolower(fd.name[g_1036d878]) == tolower("*.cbf"[g_1036d880])) {
                        if (m_top == 100) {
                            _findclose(h);
                            FreeRing();
                            FreeStack();
                            return -6;
                        }
                        sprintf(path, "%s\\%s", m_ring[m_head], fd.name);
                        g_1036d878 = strlen(path) + 1;
                        m_stack[m_top] = (char *)HeapAlloc(g_110cb9f0, 0, g_1036d878);
                        if (!m_stack[m_top]) {
                            _findclose(h);
                            FreeRing();
                            FreeStack();
                            return -1;
                        }
                        memcpy(m_stack[m_top], path, g_1036d878);
                        m_top++;
                    }
                }
            } while (_findnext(h, &fd) != -1);
            _findclose(h);
        }
        if (m_top > 0) {
            for (g_1036d878 = 0; g_1036d878 < m_top; g_1036d878++) {
                sprintf(buf, "%d - %s - Searching                                         ", ++m_340, m_title = m_stack[g_1036d878]);
                COM_DesktopWrite(buf);
                if (BF_LoadBF(m_stack[g_1036d878], 2)) {
                    FreeRing();
                    for (g_1036d878--; g_1036d878 >= 0; g_1036d878--)
                        BF_UnloadBF(m_stack[g_1036d878]);
                    while (m_top > 0) {
                        FREE(m_stack[m_top - 1]);
                        m_top--;
                    }
                    return -2;
                }
            }
            if (m_count == m_cap) {
                g_1036d87c = HeapAlloc(g_110cb9f0, 0, (m_cap + 10) * sizeof(c_LogHashList));
                if (!g_1036d87c) {
                    FreeRing();
                    FreeStack();
                    return -1;
                }
                if (m_count > 0)
                    memcpy(g_1036d87c, m_lists, m_count * sizeof(c_LogHashList));
                if (m_cap > 0)
                    FREE(m_lists);
                m_lists = (c_LogHashList *)g_1036d87c;
                m_cap += 10;
            }
            m_lists[m_count].Init(20);
            g_1036d878 = 0;
            m_count++;
            g_1036d878 = SearchBF(m_count - 1);
            if (g_1036d878) {
                FreeRing();
                FreeStack();
                return g_1036d878;
            }
            while (m_top > 0) {
                if (BF_UnloadBF(m_stack[m_top - 1])) {
                    FreeRing();
                    while (m_top > 0) {
                        BF_UnloadBF(m_stack[m_top - 1]);
                        m_top--;
                    }
                    return -3;
                }
                FREE(m_stack[m_top - 1]);
                m_top--;
            }
        }
        FREE(m_ring[m_head]);
        m_head = (m_head + 1) % 100;
    }
    return 0;
}
