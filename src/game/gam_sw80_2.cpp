// Level info: level.ini settings and the level.tga bitmap (rain, visibility and AI grid layers).
#include <windows.h>
#include <string.h>

class c_COM_ColMat {
public:
    int _00[0x395];
    int m_fogUse;                   // +0xe54
    int m_fogColor;                 // +0xe58
    float m_e5c;
    float m_e60;
    float m_e64;
    float m_e68;
    float m_fogFar;                 // +0xe6c
    int m_waterSound;               // +0xe70
};
struct st_img_imageinfo {
    int _00;
    int m_w;
    int m_h;
    int _0c[2];
    int m_bpp;                      // +0x14
    int _18[2];
    unsigned char *m_data;          // +0x20
};

__declspec(dllimport) void *INI_read_file(const char *file, char *sec, char *fmt, unsigned long *n, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) c_COM_ColMat *COM_COLMAT_GetFromName(unsigned long name, int a);
__declspec(dllimport) int IMG_LoadImage(char *name, st_img_imageinfo *i);
__declspec(dllimport) void IMG_Free(void *p);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
void GAM_LevelDir(char *out);                       // 0x10139370
extern float g_10204bac;
extern HANDLE g_1077774c;

class c_GAM_levInfo {
public:
    void Load(int flags);                           // 0x100d8d50
    int m_0;                        // +0x00, loaded layers
    int m_w;                        // +0x04
    int m_h;                        // +0x08
    int m_zeroX;                    // +0x0c
    int m_zeroY;                    // +0x10
    int _14;
    int m_18;                       // +0x18
    int m_1c;                       // +0x1c
    int m_20;                       // +0x20
    int m_24;                       // +0x24
    int m_28;                       // +0x28
    unsigned char *m_rain;          // +0x2c
    unsigned char *m_vis;           // +0x30
    unsigned char *m_ai;            // +0x34
};

// STUB: GAME 0x100d8d50 instruction order in three loops
void c_GAM_levInfo::Load(int flags)
{
    char path[256];
    unsigned long n;

    m_0 = 0;
    m_20 = 0;
    m_18 = 0;
    m_1c = 0;
    m_24 = 0;
    m_28 = 0;
    GAM_LevelDir(path);
    strcat(path, "\\level.ini");
    if (!BF_FileExist(path))
        return;
    if (flags & 1) {
        float *p = (float *)INI_read_file(path, "RAIN_visibility", "f", &n, 0);
        if (n < 1 || p[n - 1] < 0.1f)
            flags &= ~1;
        INI_release(p);
    }
    if (flags & 2) {
        int *p = (int *)INI_read_file(path, "VIS_use", "i", &n, 0);
        if (n < 1 || !p[n - 1])
            flags &= ~2;
        INI_release(p);
        if (flags & 2) {
            int *q = (int *)INI_read_file(path, "VIS_ext", "iff", &n, 0);
            int *r = q;
            for (int i = 0; i < (int)n; i++) {
                m_20 = *r++;
                m_18 = *r++;
                m_1c = *r++;
            }
            INI_release(q);
        }
    }
    if (flags & 4) {
        int *p = (int *)INI_read_file(path, "AI_use", "i", &n, 0);
        if (n < 1 || !p[n - 1])
            flags &= ~4;
        INI_release(p);
    }
    g_10204bac = 5.0f;
    {
        int *p = (int *)INI_read_file(path, "WATER_fog", "siiifffff", &n, 0);
        int *q = p;
        for (unsigned int i = 0; i < n; i++) {
            unsigned long name = *q & 0xffff;
            q += 0x10;
            c_COM_ColMat *m = COM_COLMAT_GetFromName(name, 1);
            if (m) {
                m->m_fogUse = 1;
                int r = *q++;
                int g = *q++;
                int b = *q++;
                m->m_fogColor = (((r << 8) + g) << 8) + b;
                m->m_e5c = *(float *)q++;
                m->m_e60 = *(float *)q++;
                m->m_e64 = *(float *)q++;
                m->m_e68 = *(float *)q++;
                m->m_fogFar = *(float *)q++;
                if (m->m_fogFar > g_10204bac)
                    g_10204bac = m->m_fogFar;
            } else {
                COM_message("WATER_fog: material %s is not found", &name);
                q += 5;
            }
        }
        INI_release(p);
    }
    {
        int *p = (int *)INI_read_file(path, "WATER_sound", "si", &n, 0);
        int *q = p;
        for (unsigned int i = 0; i < n; i++) {
            unsigned long name = *q & 0xffff;
            q += 0x10;
            c_COM_ColMat *m = COM_COLMAT_GetFromName(name, 1);
            if (m) {
                m->m_waterSound = *q++;
            } else {
                COM_message("WATER_sound: material is not found");
                q++;
            }
        }
        INI_release(p);
    }
    {
        int *p = (int *)INI_read_file(path, "KNIFEMARK_forever", "i", &n, 0);
        for (unsigned int i = 0; i < n; i++)
            m_24 = p[i];
        INI_release(p);
    }
    {
        int *p = (int *)INI_read_file(path, "AIGRID_everywhere", "i", &n, 0);
        for (unsigned int i = 0; i < n; i++)
            m_28 = p[i];
        INI_release(p);
    }
    if (!flags)
        return;
    GAM_LevelDir(path);
    strcat(path, "\\level.tga");
    if (!BF_FileExist(path))
        return;
    st_img_imageinfo info;
    memset(&info, 0, sizeof(info));
    if (!IMG_LoadImage(path, &info))
        return;
    LG(3, "Loading level info bitmap: %s", path);
    unsigned char *s = info.m_data;
    m_w = info.m_w;
    m_h = info.m_h;
    m_zeroX = -1;
    for (int y = 0; y < m_h; y++) {
        for (int x = 0; x < m_w; x++) {
            if (s[0] == 0xff && s[1] == 0xff && s[2] == 0xff) {
                if (m_zeroX != -1)
                    LG(1, "Next zeromark found at [%d,%d]", x, y);
                else {
                    LG(3, "Zeromark found at [%d,%d]", x, y);
                    m_zeroX = x;
                    m_zeroY = y;
                }
                s[0] = s[info.m_bpp];
                s[1] = s[info.m_bpp + 1];
                s[2] = s[info.m_bpp + 2];
            }
            s += info.m_bpp;
        }
    }
    if (m_zeroX == -1)
        LG(1, "No zeromark found");
    if (flags & 1) {
        unsigned char *d = (unsigned char *)HeapAlloc(g_1077774c, 0, m_h * m_w);
        m_rain = d;
        int hist[256];
        memset(hist, 0, sizeof(hist));
        unsigned char *src = info.m_data;
        for (int y = 0; y < m_h; y++) {
            for (int x = 0; x < m_w; x++) {
                *d = src[2];
                hist[src[2]]++;
                src += info.m_bpp;
                d++;
            }
        }
        for (int i = 0; i < 256; i++) {
            if (hist[i])
                LG(3, "Rain type %d : points count %d", i, hist[i]);
        }
        m_0 |= 1;
    }
    if (flags & 2) {
        unsigned char *d = (unsigned char *)HeapAlloc(g_1077774c, 0, m_h * m_w);
        m_vis = d;
        unsigned char *src = info.m_data;
        for (int y = 0; y < m_h; y++) {
            for (int x = 0; x < m_w; x++) {
                unsigned char c = src[1];
                *d = c;
                if (c == 0xff)
                    COM_message("255!");
                src += info.m_bpp;
                d++;
            }
        }
        m_0 |= 2;
    }
    if (flags & 4) {
        unsigned char *d = (unsigned char *)HeapAlloc(g_1077774c, 0, m_h * m_w);
        m_ai = d;
        unsigned char *src = info.m_data;
        for (int y = 0; y < m_h; y++) {
            for (int x = 0; x < m_w; x++) {
                unsigned char c = src[0];
                *d = c;
                if (c == 0xff)
                    COM_message("255!");
                src += info.m_bpp;
                d++;
            }
        }
        m_0 |= 4;
    }
    IMG_Free(info.m_data);
}
