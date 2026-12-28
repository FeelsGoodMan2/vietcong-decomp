// logs.dll: UTXT_* text loading.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

struct s_UTXT_init_languages {
    char *m_path;               // +0x000
    ulong m_n;                  // +0x004
    char m_name[20][10];        // +0x008
    char m_title[20][32];       // +0x0d0
};

struct s_BF_FindFile {
    unsigned int m_size;        // +0x00
    unsigned int m_pos;         // +0x04
    unsigned char *m_buf;       // +0x08
    int m_0c;                   // +0x0c
};

void LG(ulong lvl, char *fmt, ...);
int BF_FileExist(char *name);
void *BF_FileOpen(char *name, ulong mode);
void BF_FileClose(void *f);
ulong BF_FileRead(void *f, void *buf, ulong n);
unsigned __int64 BF_FileSize(void *f);
unsigned __int64 BF_FileSize(char *name);
char *BF_FindFirstFile(char *path, int sub, s_BF_FindFile *ff);
char *BF_FindNextFile(s_BF_FindFile *ff);
void *INI_read_file(const char *file, char *sect, char *fmt, ulong *n, int a);
void INI_release(void *p);
void COM_TXT_ConvertToSmallCaseString(char *s);
void UTXT_Init(ulong lang);
void UTXT_GetLanguages(s_UTXT_init_languages *p);
void LOG_10126f60(char *name, char *lang, unsigned char *load, unsigned char *mark); // 0x10126f60
void LOG_101273f0(char *name, char *lang, unsigned char *load, unsigned char *mark); // 0x101273f0
void LOG_10128400(); // 0x10128400
extern "C" int __cdecl _stricmp(const char *a, const char *b); // 0x10151360

extern HANDLE g_110cb9f0;
extern s_UTXT_init_languages g_10ff94b0;
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034180;
extern unsigned short *g_11034184[60000];
extern ulong g_1106eb04;
extern int g_1106eb08;
extern ulong g_1106eb10;
extern int g_1106eb14;
extern unsigned short *g_1106eb18;

static __forceinline void UTXT_ReleaseInl()
{
    LG(0xd, "UTXT_Release");
    memset(g_11034184, 0, sizeof g_11034184);
    memset(g_10ff9800, 0, sizeof g_10ff9800);
    if (g_11034180) {
        HeapFree(g_110cb9f0, 0, g_11034180);
        g_11034180 = 0;
    }
    if (g_1106eb18) {
        HeapFree(g_110cb9f0, 0, g_1106eb18);
        g_1106eb18 = 0;
    }
    g_1106eb10 = 0;
    g_1106eb14 = 0;
    LG(0xd, "UTXT_Release end");
}

static __forceinline void UTXT_ReadFile(char *f, char *tag, unsigned char *load, unsigned char *mark, unsigned short *bom)
{
    void *h = BF_FileOpen(f, 0);
    BF_FileRead(h, bom, 2);
    BF_FileClose(h);
    if (*bom == 0xfeff)
        LOG_101273f0(f, tag, load, mark);
    else
        LOG_10126f60(f, tag, load, mark);
}

// STUB: LOGS 0x10127850 register and store order around the two mark allocations
void UTXT_Init(ulong lang)
{
    UTXT_ReleaseInl();
    if (!g_10ff94b0.m_name[0][0]) {
        s_UTXT_init_languages l;
        l.m_path = "ini\\txt";
        UTXT_GetLanguages(&l);
    }
    g_1106eb04 = lang;
    char def[128];
    def[0] = 0;
    ulong i;
    if (BF_FileExist("ini\\txt\\txt.ini")) {
        char *s = (char *)INI_read_file("ini\\txt\\txt.ini", "TXT_default", "s", &i, 0);
        if (i)
            strcpy(def, s);
        INI_release(s);
    }
    char *name = g_10ff94b0.m_name[lang];
    if (!_stricmp(def, name))
        def[0] = 0;
    unsigned char *load;
    unsigned char *mark;
    char *f;
    unsigned short bom;
    unsigned short bom2;
    s_BF_FindFile ff;
    char path[252];
    char tag[12];
    if (def[0]) {
        load = (unsigned char *)HeapAlloc(g_110cb9f0, 0, 60000);
        mark = (unsigned char *)HeapAlloc(g_110cb9f0, 0, 60000);
        memset(load, 0, 60000);
        memset(mark, 0, 60000);
        sprintf(path, "ini\\txt\\%s\\*.txt", def);
        f = BF_FindFirstFile(path, 0, &ff);
        sprintf(tag, "#%s", def);
        while (f && *f) {
            UTXT_ReadFile(f, tag, 0, mark, &bom);
            f = BF_FindNextFile(&ff);
        }
        sprintf(path, "ini\\txt\\%s\\*.txt", name);
        f = BF_FindFirstFile(path, 0, &ff);
        sprintf(tag, "#%s", name);
        while (f && *f) {
            UTXT_ReadFile(f, tag, 0, load, &bom);
            f = BF_FindNextFile(&ff);
        }
        for (i = 0; i < 60000; i++) {
            if (load[i])
                mark[i] = 0;
        }
        int used = 0;
        for (i = 0; i < 60000; i++) {
            if (mark[i]) {
                LG(3, "Using from default lang: %d", i);
                used = 1;
            }
        }
        if (!used)
            def[0] = 0;
    } else {
        mark = 0;
        load = 0;
    }
    ulong size = 0;
    char path2[252];
    s_BF_FindFile ff2;
    if (def[0]) {
        sprintf(path2, "ini\\txt\\%s\\*.txt", def);
        f = BF_FindFirstFile(path2, 0, &ff2);
        while (f) {
            size += (ulong)BF_FileSize(f);
            f = BF_FindNextFile(&ff2);
        }
    }
    sprintf(path2, "ini\\txt\\%s\\*.txt", name);
    f = BF_FindFirstFile(path2, 0, &ff2);
    while (f) {
        size += (ulong)BF_FileSize(f);
        f = BF_FindNextFile(&ff2);
    }
    if (size || def[0]) {
        g_11034180 = (unsigned short *)HeapAlloc(g_110cb9f0, 0, size * 2);
        g_1106eb08 = 0;
        f = BF_FindFirstFile(path2, 0, &ff2);
        char tag2[12];
        sprintf(tag2, "#%s", name);
        while (f && *f) {
            UTXT_ReadFile(f, tag2, load, 0, &bom2);
            f = BF_FindNextFile(&ff2);
        }
        if (def[0]) {
            sprintf(path2, "ini\\txt\\%s\\*.txt", def);
            f = BF_FindFirstFile(path2, 0, &ff2);
            sprintf(tag2, "#%s", def);
            while (f && *f) {
                UTXT_ReadFile(f, tag2, mark, 0, &bom2);
                f = BF_FindNextFile(&ff2);
            }
        }
        unsigned short *p = (unsigned short *)HeapAlloc(g_110cb9f0, 0, g_1106eb08 * 2);
        memcpy(p, g_11034180, g_1106eb08 * 2);
        int d = ((char *)p - (char *)g_11034180) / 2;
        if (g_11034180)
            HeapFree(g_110cb9f0, 0, g_11034180);
        g_11034180 = p;
        for (i = 0; i < 60000; i++) {
            if (g_11034184[i])
                g_11034184[i] += d;
        }
        if (load)
            HeapFree(g_110cb9f0, 0, load);
        if (mark)
            HeapFree(g_110cb9f0, 0, mark);
        LOG_10128400();
        LG(0xd, "UTXT_Init end");
    }
}

// STUB: LOGS 0x10127f50 folder name copy loop uses other addressing
void UTXT_GetLanguages(s_UTXT_init_languages *p)
{
    s_BF_FindFile ff;
    char name[252];
    char path[252];
    char mask[252];
    p->m_n = 0;
    sprintf(mask, "%s\\lang.ini", p->m_path);
    int len = strlen(p->m_path) + 1;
    LG(3, "UTXT_GetLanguages : %s", p->m_path);
    char *f = BF_FindFirstFile(mask, 1, &ff);
    while (f) {
        strcpy(name, f);
        char *s = name + len;
        int j = 0;
        char c = s[0];
        for (; c && c != '\\'; c = s[j + 1], ++j)
            name[j] = c;
        name[j] = 0;
        COM_TXT_ConvertToSmallCaseString(name);
        ulong i;
        for (i = 0; i < p->m_n; i++) {
            if (!strcmp(p->m_name[i], name))
                break;
        }
        if (i == p->m_n) {
            strcpy(p->m_name[p->m_n], name);
            sprintf(path, "%s\\%s\\lang.ini", p->m_path, name);
            if (BF_FileExist(path)) {
                void *h = BF_FileOpen(path, 0);
                ulong l = (ulong)BF_FileSize(h);
                if (l > 31)
                    l = 31;
                BF_FileRead(h, p->m_title[p->m_n], l);
                BF_FileClose(h);
                p->m_title[p->m_n][l] = 0;
            } else {
                strcpy(p->m_title[p->m_n], name);
            }
            p->m_n++;
            LG(3, name);
        }
        f = BF_FindNextFile(&ff);
    }
    g_10ff94b0 = *p;
    LG(3, "UTXT_GetLanguages end");
}
