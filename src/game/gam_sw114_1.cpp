// Rain settings from the level's ini.
#include <windows.h>
#include <string.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void *INI_read(char *buf, unsigned long len, char *sec, char *fmt, unsigned long *n, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
void GAM_GetLevelSubDir(char *out);                 // 0x10139370

struct s_GAM_rainType {
    int m_0;                        // map value
    float m_4;
    float m_8;
    float m_c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;                     // intensity
    int m_20;
    int m_24;
    float m_28;
    float m_2c;
    unsigned int m_30;              // color
};
struct s_GAM_rainRec {
    int id;
    float f[9];
    int r, g, b, a;
};
extern unsigned int g_106c776c;
extern s_GAM_rainType *g_106c7770;
extern s_GAM_rainType g_106c7774;
extern float g_106c77a8;
extern float g_106c77ac;
extern float g_106c77b0;
extern HANDLE g_1077774c;

// STUB: GAME 0x100d8650 stack slot layout, logic complete
int GAM_100d8650()
{
    char path[260];
    unsigned long n;

    g_106c77ac = 10.0f;
    g_106c77b0 = 100.0f;
    g_106c77a8 = 1.0f;
    g_106c7774.m_4 = 10.0f;
    g_106c7774.m_8 = 0.1f;
    g_106c7774.m_30 = 0x64bebebe;
    g_106c7774.m_28 = 1.0f;
    g_106c7774.m_2c = 0.01f;
    g_106c7774.m_0 = 0;
    g_106c7774.m_1c = 1.0f;
    g_106c7774.m_20 = 80;
    g_106c7774.m_24 = 40;
    g_106c7774.m_18 = 20.0f;
    g_106c7774.m_14 = 0.03f;
    g_106c7774.m_c = 0;
    g_106c7774.m_10 = 0;
    GAM_GetLevelSubDir(path);
    strcat(path, "\\level.ini");
    if (!BF_FileExist(path))
        return 0;
    void *f = BF_FileOpen(path, 0);
    unsigned long size = (unsigned long)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);

    float *v = (float *)INI_read(buf, size, "RAIN_visibility", "f", &n, 0);
    unsigned int i;
    for (i = 0; i < n; i++) {
        g_106c77ac = v[i];
        g_106c77b0 = g_106c77ac * g_106c77ac;
    }
    INI_release(v);
    if (g_106c77ac == 0.0f) {
        if (buf)
            HeapFree(g_1077774c, 0, buf);
        return 0;
    }
    v = (float *)INI_read(buf, size, "RAIN_density", "f", &n, 0);
    for (i = 0; i < n; i++)
        g_106c77a8 = v[i];
    INI_release(v);

    s_GAM_rainRec *areas = (s_GAM_rainRec *)INI_read(buf, size, "RAIN_area", "ifffffffffiiii", &n, 0);
    s_GAM_rainType *tmp = (s_GAM_rainType *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_rainType));
    unsigned int num = 0;
    int *p = (int *)areas;
    for (i = 0; i < n; i++) {
        int id = *p++;
        unsigned int k;
        for (k = 0; k < num; k++)
            if (tmp[k].m_0 == id)
                break;
        s_GAM_rainType *t = &tmp[k];
        t->m_0 = id;
        t->m_4 = *(float *)p++;
        t->m_8 = *(float *)p++;
        t->m_c = *(float *)p++;
        t->m_10 = *(float *)p++;
        t->m_14 = *(float *)p++;
        t->m_18 = *(float *)p++;
        t->m_1c = *(float *)p++;
        if (id && t->m_1c < 0.5f) {
            LG(2, "RAIN_area id: %d  intensity is %2.2f, minimum is 0.5", id, t->m_1c);
            t->m_1c = 0.5f;
        }
        t->m_20 = (int)(1.0f / t->m_1c * 80.0f);
        t->m_24 = (int)(1.0f / t->m_1c * 40.0f);
        t->m_28 = *(float *)p++;
        t->m_2c = *(float *)p++;
        int r = *p++;
        int g = *p++;
        int b = *p++;
        int a = *p++;
        t->m_30 = (((((a << 8) + r) << 8) + g) << 8) + b;
        if (id && k + 1 > num)
            num = k + 1;
    }
    INI_release(areas);
    g_106c776c = num;
    if (num != n) {
        g_106c7770 = (s_GAM_rainType *)HeapAlloc(g_1077774c, 0, num * sizeof(s_GAM_rainType));
        memcpy(g_106c7770, tmp, num * sizeof(s_GAM_rainType));
        if (tmp)
            HeapFree(g_1077774c, 0, tmp);
    } else
        g_106c7770 = tmp;
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return 1;
}
