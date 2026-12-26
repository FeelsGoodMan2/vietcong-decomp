// logs.dll: UTXT_* (texts), VER_* (version info) and AVI_PlayAVI.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

struct s_VER_Settings {
    char *m_mainName;           // +0x00
    ulong m_main;               // +0x04
    ulong m_mainTime;           // +0x08
    char *m_patchName;          // +0x0c
    ulong m_patch;              // +0x10
    ulong m_patchTime;          // +0x14
    ulong m_market;             // +0x18
    ulong m_distribution;       // +0x1c
    ulong m_language;           // +0x20
};

struct s_UTXTlang {
    char m_name[10];
};

extern HANDLE g_110cb9f0;
extern struct s_UTXT_init_languages g_10ff94b0;
#define g_10ff94b8 ((s_UTXTlang *)((char *)&g_10ff94b0 + 0x8))
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034184[60000];
extern ulong g_1106eb04;
extern ulong g_1106eb10;
extern int g_1106eb14;
extern unsigned short *g_1106eb18;
extern int g_1106eb20;
extern char g_1106eb24[260];
extern int g_1106ec28;
extern s_VER_Settings g_1106ec30;
extern int g_1106ec54;

void UTXT_Init(ulong lang); // 0x10127850
int COM_UNI_strings_same_len(unsigned short *a, unsigned short *b, unsigned long len); // 0x101386c0
unsigned short *UNI_AnsiToUniBuf(char *a, unsigned long i); // 0x1013cc50
void LOG_10125eb0(unsigned short *chars, ulong n); // 0x10125eb0

int LOG_1012efe0(char *s); // 0x1012efe0
void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int LOG_10130ac0(void *f, char *name, ulong *size); // 0x10130ac0
void LOG_10130b00(void *f, char *name, char *s); // 0x10130b00
void LOG_10130b70(void *f, char *name, ulong v); // 0x10130b70
void LOG_10130bb0(void *f, char *name, void *p, ulong size); // 0x10130bb0
void *LOG_10130bf0(char *path); // 0x10130bf0
void *LOG_10130c20(char *path); // 0x10130c20
void LOG_10130c50(void *f); // 0x10130c50

// FUNCTION: LOGS 0x101281b0
char *UTXT_GetFolder()
{
    return g_10ff94b8[g_1106eb04].m_name;
}

// FUNCTION: LOGS 0x101281c0
void UTXT_LogCharacters(char *name)
{
    int cnt[256];
    memset(cnt, 0, sizeof(cnt));
    for (ulong k = 0; k < 60000; k++) {
        unsigned short *p = g_11034184[k];
        if (p) {
            for (int j = 0; p[j]; j++)
                cnt[(unsigned char)p[j]]++;
        }
    }
    SetFileAttributes(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(name, "wt");
    fprintf(f, "Used characters:\n");
    for (ulong i = 1; i < 256; i++) {
        if (cnt[i])
            fprintf(f, "%d [%02x] ) %c  [ %d ]\n", i, i, (char)i, cnt[i]);
    }
    fclose(f);
}

// FUNCTION: LOGS 0x10128290
void UTXT_LogSpaces(char *name, ulong min)
{
    FILE *f = fopen(name, "wt");
    fprintf(f, "\nFree spaces in text files\n\nLanguage: %s\n\n", g_10ff94b8[g_1106eb04].m_name);
    ulong n = 0;
    for (ulong i = 0; i < 60000; i++) {
        if (!g_11034184[i] || COM_UNI_strings_same_len(UNI_AnsiToUniBuf("#wrong", 0), g_11034184[i], 5)) {
            n++;
        } else {
            if (n > min) {
                if (n > 1)
                    fprintf(f, "%d - %d \t(%d)\n", i - n, i - 1, n);
                else
                    fprintf(f, "%d\n", i - 1);
            }
            n = 0;
        }
    }
    if (n >= min) {
        if (n > 1)
            fprintf(f, "%d - %d \t(%d)\n", i - n, i - 1, n);
        else
            fprintf(f, "%d\n", i - 1);
    }
    fclose(f);
}

// FUNCTION: LOGS 0x10128390
void UTXT_ReInit()
{
    UTXT_Init(g_1106eb04);
}

// FUNCTION: LOGS 0x101283a0
int UTXT_GetSayTo(ulong id, ulong *a, ulong *b, ulong *c)
{
    if (id >= 60000)
        return 0;
    ulong v = g_10ff9800[id];
    if (!v)
        return 0;
    *a = (v >> 16) & 0xff;
    *b = (g_10ff9800[id] >> 8) & 0xff;
    *c = g_10ff9800[id] & 0xff;
    return 1;
}

// FUNCTION: LOGS 0x10128400
void LOG_10128400()
{
    char used[0xffff];
    unsigned short list[0x10000];
    ulong i;
    g_1106eb14 = 0;
    memset(used, 0, sizeof(used));
    for (i = 0; i < 60000; i++) {
        unsigned short *p = g_11034184[i];
        if (p) {
            for (int k = 0; p[k]; k++) {
                unsigned short c = p[k];
                used[c] = 1;
                if (c > 0xff)
                    g_1106eb14 = 1;
            }
        }
    }
    memset(used + 0x20, 1, 0x60);
    g_1106eb10 = 0;
    for (i = 0x20; i < 0xffff; i++) {
        if (used[i])
            list[g_1106eb10++] = (unsigned short)i;
    }
    g_1106eb18 = (unsigned short *)HeapAlloc(g_110cb9f0, 0, g_1106eb10 * 2);
    memcpy(g_1106eb18, list, g_1106eb10 * 2);
}

// FUNCTION: LOGS 0x10128500
void UTXT_InitUnicodeFont()
{
    if (g_1106eb14)
        LOG_10125eb0(g_1106eb18, g_1106eb10);
}

// FUNCTION: LOGS 0x10128520
unsigned short *WTXT_GetCharactersList(ulong *n)
{
    *n = g_1106eb10;
    return g_1106eb18;
}

// FUNCTION: LOGS 0x10128540
int LOG_10128540()
{
    ulong size;
    void *f = LOG_10130c20(g_1106eb24);
    if (!f)
        return 0;
    if (!LOG_10130ac0(f, "Main version name", &size)) {
        g_1106ec30.m_mainName = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
        LOG_10130bb0(f, "Main version name", g_1106ec30.m_mainName, size);
    }
    LOG_10130bb0(f, "Main version", &g_1106ec30.m_main, 4);
    LOG_10130bb0(f, "Main version time", &g_1106ec30.m_mainTime, 4);
    if (!LOG_10130ac0(f, "Patch version name", &size)) {
        g_1106ec30.m_patchName = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
        LOG_10130bb0(f, "Patch version name", g_1106ec30.m_patchName, size);
    }
    LOG_10130bb0(f, "Patch version", &g_1106ec30.m_patch, 4);
    LOG_10130bb0(f, "Patch version time", &g_1106ec30.m_patchTime, 4);
    LOG_10130bb0(f, "Marketing line", &g_1106ec30.m_market, 4);
    LOG_10130bb0(f, "Distribution", &g_1106ec30.m_distribution, 4);
    LOG_10130bb0(f, "Language", &g_1106ec30.m_language, 4);
    LOG_10130c50(f);
    return 1;
}

// FUNCTION: LOGS 0x10128680
int LOG_10128680()
{
    void *f = LOG_10130bf0(g_1106eb24);
    if (!f)
        return 0;
    if (g_1106ec30.m_mainName)
        LOG_10130b00(f, "Main version name", g_1106ec30.m_mainName);
    LOG_10130b70(f, "Main version", g_1106ec30.m_main);
    LOG_10130b70(f, "Main version time", g_1106ec30.m_mainTime);
    if (g_1106ec30.m_patchName)
        LOG_10130b00(f, "Patch version name", g_1106ec30.m_patchName);
    LOG_10130b70(f, "Patch version", g_1106ec30.m_patch);
    LOG_10130b70(f, "Patch version time", g_1106ec30.m_patchTime);
    LOG_10130b70(f, "Marketing line", g_1106ec30.m_market);
    LOG_10130b70(f, "Distribution", g_1106ec30.m_distribution);
    LOG_10130b70(f, "Language", g_1106ec30.m_language);
    LOG_10130c50(f);
    return 1;
}

// FUNCTION: LOGS 0x10128760
int VER_Init(char *path)
{
    int l = LOG_1012efe0(path);
    if (!l)
        return 0;
    if (path[l - 1] != '\\')
        LOG_101307d0(g_1106eb24, "%s\\%s", path, "Version Info");
    else
        LOG_101307d0(g_1106eb24, "%s%s", path, "Version Info");
    LOG_10130670(&g_1106ec30, sizeof(g_1106ec30));
    g_1106ec28 = 0;
    g_1106eb20 = 0;
    g_1106ec54 = 1;
    return 1;
}

// FUNCTION: LOGS 0x101287d0
void VER_Exit()
{
    if (!g_1106ec54)
        return;
    if (g_1106eb20)
        LOG_10128680();
    if (g_1106ec30.m_mainName) {
        HeapFree(g_110cb9f0, 0, g_1106ec30.m_mainName);
        g_1106ec30.m_mainName = 0;
    }
    if (g_1106ec30.m_patchName) {
        HeapFree(g_110cb9f0, 0, g_1106ec30.m_patchName);
        g_1106ec30.m_patchName = 0;
    }
    g_1106ec54 = 0;
}

// FUNCTION: LOGS 0x10128840
int VER_GetVersionInfo(s_VER_Settings *v)
{
    if (!g_1106ec54)
        return 0;
    if (!g_1106ec28) {
        if (!LOG_10128540())
            return 0;
        g_1106ec28 = 1;
    }
    *v = g_1106ec30;
    return 1;
}

// FUNCTION: LOGS 0x10128890
int VER_SetVersionInfo(s_VER_Settings *v)
{
    if (!g_1106ec54)
        return 0;
    s_VER_Settings old = g_1106ec30;
    g_1106ec30 = *v;
    if (v->m_mainName) {
        g_1106ec30.m_mainName = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(v->m_mainName) + 1);
        LOG_101306a0(g_1106ec30.m_mainName, v->m_mainName);
    }
    if (v->m_patchName) {
        g_1106ec30.m_patchName = (char *)HeapAlloc(g_110cb9f0, 0, LOG_1012efe0(v->m_patchName) + 1);
        LOG_101306a0(g_1106ec30.m_patchName, v->m_patchName);
    }
    if (old.m_mainName)
        HeapFree(g_110cb9f0, 0, old.m_mainName);
    if (old.m_patchName)
        HeapFree(g_110cb9f0, 0, old.m_patchName);
    g_1106ec28 = 1;
    g_1106eb20 = 1;
    return 1;
}

// FUNCTION: LOGS 0x10128970
int VER_SaveData()
{
    if (!g_1106eb20)
        return 1;
    if (LOG_10128680()) {
        g_1106eb20 = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x101289a0
void VER_UnPackTime(ulong t, ulong *year, ulong *month, ulong *day)
{
    *year = (t & 0xff) + 1950;
    *month = (t >> 8) & 0xf;
    *day = (t >> 12) & 0x1f;
}

// FUNCTION: LOGS 0x101289e0
ulong VER_PackTime(ulong year, ulong month, ulong day)
{
    return ((((day & 0x1f) << 4) | (month & 0xf)) << 8) | ((year - 1950) & 0xff);
}

// FUNCTION: LOGS 0x10128a10
char *VER_GetLanguageShortcut(ulong i)
{
    switch (i) {
    case 1: return "ENG";
    case 2: return "GER";
    case 3: return "ITA";
    case 4: return "RUS";
    case 5: return "AME";
    case 6: return "CZE";
    case 7: return "FRE";
    case 8: return "SPA";
    }
    return 0;
}

// FUNCTION: LOGS 0x10128a80
char *VER_GetLanguageName(ulong i)
{
    switch (i) {
    case 1: return "English mature";
    case 2: return "Deutch";
    case 3: return "Italiano";
    case 4: return "Russian";
    case 5: return "US teen";
    case 6: return "Czech";
    case 7: return "Fran\xe7" "ais";
    case 8: return "Espa\xf1ol";
    }
    return 0;
}

// FUNCTION: LOGS 0x10128af0
char *VER_GetRegistryRoot(ulong i)
{
    switch (i) {
    case 0: return "SOFTWARE\\Pterodon\\Vietcong";
    case 1: return "SOFTWARE\\Pterodon\\Vietcong FA MP Demo";
    case 2: return "SOFTWARE\\Pterodon\\Vietcong preview";
    case 4: return "SOFTWARE\\Pterodon\\Vietcong FA SP Demo";
    }
    return "SOFTWARE\\Pterodon\\Vietcong - unknown version";
}
