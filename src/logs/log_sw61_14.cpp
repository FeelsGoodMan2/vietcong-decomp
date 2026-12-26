// logs.dll: BF_Init, directories and tables of the file layer.
#include <windows.h>

typedef unsigned long ulong;

struct s_BF_InitData {
    int _00;
    char *m_dir1;               // +0x04
    char *m_dir2;               // +0x08
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    int _14;
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    int (*m_20)(int, char *, int); // +0x20
};

struct s_BFunpack;
struct s_WTab;
struct s_W_Init {
    int m_0[3];
};

extern char g_10240f30[];
extern char g_10241098[];
extern int g_10241034;
extern int g_10241038;
extern struct s_BFdir g_10241040;
#define g_10241040 (*(unsigned int *)&g_10241040)
extern int g_10241074;
extern int g_10241078;
extern unsigned long g_10241080;
#define g_10241080 (*(int *)&g_10241080)
extern int g_10241084;
extern int (*g_10241088)(int, char *, int);
extern struct s_WTab *g_10241090;
#define g_10241090 (*(void **)&g_10241090)
extern int g_10241094;
extern int g_1024119c;

void LOG_10130670(void *p, ulong n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
ulong LOG_1012f0a0(char *s); // 0x1012f0a0
int LOG_10130ca0(unsigned short *s); // 0x10130ca0
ulong W_Init(s_W_Init *p); // 0x101310d0
void W_Exit(); // 0x10131120
int LOG_1008cd70(int *flags); // 0x1008cd70
void LOG_1008ce20(); // 0x1008ce20
int LOG_10018f90(s_BFunpack *p); // 0x10018f90
int LOG_10018f40(int a, void **p); // 0x10018f40
s_WTab *LOG_10130f00(void *f, int a); // 0x10130f00
void LOG_10130f40_a(int id, char *name); // 0x10130f40

// FUNCTION: LOGS 0x1001d530
int BF_Init(s_BF_InitData *data)
{
    OSVERSIONINFOA vi;
    int ok = 1;
    vi.dwOSVersionInfoSize = sizeof(vi);
    GetVersionExA(&vi);
    g_10241094 = vi.dwPlatformId >= 2;
    unsigned short wdir[260];
    char adir[260];
    int n;
    if (g_10241094) {
        n = GetCurrentDirectoryW(260, wdir);
    } else {
        n = GetCurrentDirectoryA(260, adir);
        if (n) {
            n = MultiByteToWideChar(CP_OEMCP, 0, adir, n, wdir, 260);
            wdir[n] = 0;
        }
    }
    if (!n)
        return 0;
    s_W_Init wi;
    LOG_10130670(&wi, sizeof(wi));
    if (W_Init(&wi))
        return 0;
    int flags;
    LOG_10130670(&flags, 4);
    if (LOG_1008cd70(&flags)) {
        W_Exit();
        return 0;
    }
    if (!data->m_dir1) {
        g_10241034 = 0;
        g_10241098[0] = 0;
    } else {
        g_10241034 = LOG_101306a0(g_10241098, data->m_dir1);
        LOG_1012f0a0(g_10241098);
        ok = SetCurrentDirectoryA(g_10241098);
        if (g_10241098[g_10241034 - 1] != '\\') {
            g_10241098[g_10241034++] = '\\';
            g_10241098[g_10241034] = 0;
        }
    }
    if (!data->m_dir2) {
        g_10241038 = 0;
        g_10240f30[0] = 0;
    } else {
        g_10241038 = LOG_101306a0(g_10240f30, data->m_dir2);
        LOG_1012f0a0(g_10240f30);
        if (ok)
            ok = SetCurrentDirectoryA(g_10240f30);
        if (g_10240f30[g_10241038 - 1] != '\\') {
            g_10240f30[g_10241038++] = '\\';
            g_10240f30[g_10241038] = 0;
        }
    }
    if (g_10241094) {
        SetCurrentDirectoryW(wdir);
    } else {
        int r = WideCharToMultiByte(CP_OEMCP, 0, wdir, LOG_10130ca0(wdir), adir, 260, 0, 0);
        if (r) {
            adir[r] = 0;
            SetCurrentDirectoryA(adir);
        }
    }
    if (!ok) {
        LOG_1008ce20();
        W_Exit();
        return 0;
    }
    if (!LOG_10018f90((s_BFunpack *)&g_10241040)) {
        LOG_1008ce20();
        W_Exit();
        return 0;
    }
    g_10241074 = data->m_10;
    g_10241078 = data->m_0c == 0;
    g_10241080 = data->m_1c;
    g_10241084 = data->m_18;
    g_10241088 = data->m_20;
    LOG_10130f40_a(0x33224422, "BigFile");
    g_10241090 = LOG_10130f00(LOG_10018f40, 0);
    g_1024119c = 1;
    return 1;
}
