#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out); // 0x10023710
LONG GAM_RegClose(HKEY h);                          // 0x10023940
extern char g_1071c788[];

struct s_GAM_profKey {
    char *m_name;
    int m_04;
    int m_min;
    int m_max;
    int m_def;
    int m_off;
};
extern s_GAM_profKey g_102065d0[38];

// STUB: GAME 0x100f8ac0 register allocation
int GAM_MMProfile(void *p)
{
    char *b = (char *)p;
    GAM_ZeroMem(p, 0x1c8);
    unsigned int i;
    for (i = 0; i < 38; i++)
        *(int *)(b + g_102065d0[i].m_off) = g_102065d0[i].m_def;
    *(int *)(b + 0x15c) = -1;
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY h = GAM_RegOpen(g_1071c788);
    if (h) {
        for (i = 0; i < 38; i++) {
            int v;
            if (!GAM_RegQuery(h, g_102065d0[i].m_name, (BYTE *)&v, 4)) {
                if (v != 0 && v != -1) {
                    if (v < g_102065d0[i].m_min)
                        v = g_102065d0[i].m_min;
                    if (v > g_102065d0[i].m_max)
                        v = g_102065d0[i].m_max;
                }
                *(int *)(b + g_102065d0[i].m_off) = v;
            }
        }
        DWORD size;
        if (!GAM_RegQuerySize(h, "Password", &size) && size && size <= 0x14) {
            GAM_RegQuery(h, "Password", (BYTE *)(b + 0x30), size);
            b[size + 0x31] = 0;
            for (unsigned int k = 0; k < size; k++)
                b[0x30 + k] ^= 0x1f;
        }
        if (!GAM_RegQuerySize(h, "Admin password", &size) && size && size <= 0x14) {
            GAM_RegQuery(h, "Admin password", (BYTE *)(b + 0x45), size);
            b[size + 0x31] = 0;
            for (unsigned int k = 0; k < size; k++)
                b[0x45 + k] ^= 0x1f;
        }
        if (!GAM_RegQuerySize(h, "Server join message", &size)) {
            if (size > 0xff)
                size = 0xff;
            GAM_RegQuery(h, "Server join message", (BYTE *)(b + 0x5a), size);
            b[size + 0x5a] = 0;
        }
        GAM_RegClose(h);
        *(int *)(b + 0x15c) = -1;
    }
    return 1;
}

__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
int GAM_10023b60(int a, int b, void *c);            // 0x10023b60
int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_StrLen(const char *s);                      // 0x10023340
extern HANDLE g_1077774c;

struct s_GAM_grRow { int m_0; int m_4; int m_8; unsigned int m_c; };
struct s_GAM_mapEnt { char *m_0; int _04; int m_8; };

class c_GAM_gridOwner {
public:
    void GetRows(s_GAM_grRow **out, unsigned int *cnt); // 0x100ff0c0
};

class c_GAM_maps14 {
public:
    void SaveFile(void *f);                         // 0x100ff520

    int _00[0x5a];
    int m_168;
};

// FUNCTION: GAME 0x100ff520
void c_GAM_maps14::SaveFile(void *f)
{
    s_GAM_grRow *rows;
    unsigned int n;
    ((c_GAM_gridOwner *)this)->GetRows(&rows, &n);
    if (!n)
        return;
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_mapEnt *a;
        if (!GAM_10023b60(m_168, rows[i].m_0, &a)) {
            s_GAM_mapEnt *b;
            if (!GAM_10023b60(a->m_8, rows[i].m_4, &b)) {
                char tmp[0x10];
                char *kind;
                switch (rows[i].m_8) {
                case 1:
                    kind = "time";
                    GAM_sprintf(tmp, "%d:%02d", rows[i].m_c / 60, rows[i].m_c % 60);
                    break;
                case 2:
                    kind = "frags";
                    GAM_sprintf(tmp, "%d", rows[i].m_c);
                    break;
                case 4:
                    kind = "points";
                    GAM_sprintf(tmp, "%d", rows[i].m_c);
                    break;
                default:
                    kind = "error";
                    GAM_StrCpy(tmp, "0");
                    break;
                }
                char line[0x400];
                GAM_sprintf(line, "%s = %s, %s, %s, %s\n", "Mission", a->m_0, b->m_0, kind, tmp);
                BF_FileWrite(f, line, GAM_StrLen(line));
                GAM_10023ba0(a->m_8, rows[i].m_4);
            }
            GAM_10023ba0(m_168, rows[i].m_0);
        }
    }
    if (rows)
        HeapFree(g_1077774c, 0, rows);
}
