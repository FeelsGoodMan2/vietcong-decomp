// logs.dll: registry, debug watch, exception text, CRP file scrambling, unicode helpers, copy helpers.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <io.h>

#define PI2 6.2831855f

class c_Vector3 {
public:
    float x, y, z;
};
class c_Matrix {
public:
    float m[4][4];
};

struct s_bound {
    float m_x0, m_x1;
    float m_y0, m_y1;
    float m_z0, m_z1;
};

struct s_BF_BF {
    void *m_file;               // +0x00
    int _04[17];
};

struct s_VER_Settings {
    int m_0;
    unsigned long m_root;       // +0x04
    int _08[7];
};

struct c_COM_MainSystemInfo {
    unsigned long m_mem;        // +0x00
    unsigned long m_mhz;        // +0x04
    int _08[11];
};

struct s_LZW {
    int _00[6];
    int m_18;                   // +0x18
    int _1c[2];
    int m_24;                   // +0x24
    int _28[3];
    int m_34;                   // +0x34
    int m_38;                   // +0x38
};

extern "C" __declspec(dllimport) DWORD __stdcall SHGetValueA(HKEY k, const char *sub, const char *val, DWORD *type, void *data, DWORD *n);
extern "C" __declspec(dllimport) DWORD __stdcall SHSetValueA(HKEY k, const char *sub, const char *val, DWORD type, const void *data, DWORD n);

void COM_message(char *fmt, ...); // 0x101383a0
int LOG_1013a190(char *a, char *b); // 0x1013a190
long __stdcall LOG_1013b990(struct _EXCEPTION_POINTERS *p); // 0x1013b990
int BF_FileExist(char *n); // 0x1001c750
void *BF_FileOpen(char *n, unsigned long f); // 0x1001a0f0
unsigned long BF_FileRead(void *f, void *b, unsigned long n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
int BF_GetFileInfo(void *f, s_BF_BF *i); // 0x1001a530
unsigned long BF_LoadBF(char *n, unsigned long f); // 0x1001c3a0
unsigned long BF_UnloadBF(char *n); // 0x1001c700
int VER_GetVersionInfo(s_VER_Settings *v); // 0x10128840
char *VER_GetRegistryRoot(unsigned long i); // 0x10128af0
void COM_CopyFolder(char *a, char *b, int c, char **d, char **e); // 0x1013d250
__int64 LOG_1013ce70(void (*f)(unsigned long), unsigned long n); // 0x1013ce70
s_LZW *LOG_1008c730(char *src, unsigned long len, char *dst, unsigned long max); // 0x1008c730
unsigned char LOG_1008c810(s_LZW *s); // 0x1008c810
unsigned char LOG_1008cab0(s_LZW *s); // 0x1008cab0
void LOG_1008c7a0(s_LZW *s); // 0x1008c7a0
int LOG_100a1dd0(const char *n, char **p, int *l); // 0x100a1dd0

extern HANDLE g_110cb9f0;
extern char g_110ce5e4[256];
extern int g_110cbb00;
extern char g_110cb8f0[];
extern char *g_110ce7fc;
extern char *g_110ce800;
extern unsigned long g_110ce804;
extern char g_110ce6ec[260];
extern unsigned long g_110ce808;
extern unsigned long g_110cbb6c[10];
extern char g_110ce810[6][1024];
extern char *g_110cb8e8;
extern unsigned long g_110cb9f4;
extern int g_110ce5a8;
extern unsigned short g_110cbd8c[10][512];
extern c_COM_MainSystemInfo g_110ce5b0;
extern char g_102411a0[];

static inline void TXT_Small(char *s)
{
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 0x20;
    }
}

static inline void TXT_CutFilename(char *s)
{
    int i;
    for (i = strlen(s); i; i--) {
        if (s[i] == '\\') {
            s[i] = 0;
            return;
        }
    }
    s[0] = 0;
}

static inline void DIR_Create(char *path)
{
    char buf[256];
    int i = 0;
    while (1) {
        while (path[i] && path[i] != '\\') {
            buf[i] = path[i];
            i++;
        }
        buf[i] = 0;
        CreateDirectoryA(buf, 0);
        if (path[i] != '\\')
            break;
        buf[i] = '\\';
        i++;
    }
}

static inline void DIR_CreateForFile(char *path)
{
    char buf[256];
    strcpy(buf, path);
    TXT_CutFilename(buf);
    DIR_Create(buf);
}

static inline void MemFree(void *p)
{
    if (p)
        HeapFree(g_110cb9f0, 0, p);
}

// FUNCTION: LOGS 0x101393e0
int COM_REG_GetString(char *name, char *out, unsigned long *len, char *def)
{
    DWORD type;
    if (SHGetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, &type, out, len) == 0)
        return 1;
    SHSetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, REG_SZ, def, strlen(def));
    strcpy(out, def);
    return 1;
}

// FUNCTION: LOGS 0x10139470
int COM_REG_SetString(char *name, char *v)
{
    return SHSetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, REG_SZ, v, strlen(v)) == 0;
}

// FUNCTION: LOGS 0x101394b0
int COM_REG_GetFloat(char *name, float *v, float def)
{
    DWORD type;
    DWORD n = 4;
    if (SHGetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, &type, v, &n)) {
        SHSetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, REG_BINARY, &def, 4);
        *v = def;
    }
    return 1;
}

// FUNCTION: LOGS 0x10139510
void COM_CalculateBound(s_bound *b, c_Vector3 *v, unsigned long n)
{
    b->m_x1 = b->m_y1 = b->m_z1 = -FLT_MAX;
    b->m_x0 = b->m_y0 = b->m_z0 = FLT_MAX;
    for (unsigned long i = 0; i < n; i++, v++) {
        if (b->m_x1 < v->x)
            b->m_x1 = v->x;
        if (b->m_y1 < v->y)
            b->m_y1 = v->y;
        if (b->m_z1 < v->z)
            b->m_z1 = v->z;
        if (b->m_x0 > v->x)
            b->m_x0 = v->x;
        if (b->m_y0 > v->y)
            b->m_y0 = v->y;
        if (b->m_z0 > v->z)
            b->m_z0 = v->z;
    }
}

// FUNCTION: LOGS 0x101395d0
float COM_hlp_SetZero2Pi(float a)
{
    float r = fmod(a, PI2);
    if (r < 0.0f)
        r += PI2;
    return r;
}

// FUNCTION: LOGS 0x10139600
float COM_hlp_GetAnglesDiff(float a, float b)
{
    if (a < b) {
        if (b - a < 3.1415927f)
            return b - a;
        return b - (a + PI2);
    }
    if (a - b < 3.1415927f)
        return b - a;
    return b + PI2 - a;
}

// FUNCTION: LOGS 0x10139b00
void COM_InfoFile(char *name, char *txt)
{
    SetFileAttributesA(name, 0x80);
    SetFileAttributesA(name, 0x80);
    FILE *f = fopen(name, "wb");
    fwrite(txt, 1, strlen(txt), f);
    fclose(f);
}

// FUNCTION: LOGS 0x10139b50
int COM_GetEngineDate(SYSTEMTIME *st)
{
    char name[256];
    WIN32_FIND_DATAA fd;
    FILETIME best, lft;
    for (unsigned int i = 0; i < 4; i++) {
        switch (i) {
        case 0: strcpy(name, "logs.dll"); break;
        case 1: strcpy(name, "pten.exe"); break;
        case 2: strcpy(name, "game.dll"); break;
        case 3: strcpy(name, "pd3d8.dll"); break;
        }
        if (i) {
            WIN32_FIND_DATAA fd2;
            memset(&fd2, 0, sizeof(fd2));
            HANDLE h = FindFirstFileA(name, &fd2);
            if (h != INVALID_HANDLE_VALUE) {
                FindClose(h);
                if (*(__int64 *)&fd2.ftLastWriteTime > *(__int64 *)&best)
                    best = fd2.ftLastWriteTime;
            }
        } else {
            memset(&fd, 0, sizeof(fd));
            HANDLE h = FindFirstFileA(name, &fd);
            if (h != INVALID_HANDLE_VALUE) {
                FindClose(h);
                best = fd.ftLastWriteTime;
            } else
                COM_message("COM_GetEngineDate() failed");
        }
    }
    if (FileTimeToLocalFileTime(&best, &lft) && FileTimeToSystemTime(&lft, st))
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10139d20
void ODS_do(char *txt)
{
    if (g_110cbb00) {
        sprintf(g_110cb8f0, "%s\n", txt);
        OutputDebugStringA(g_110cb8f0);
    }
}

// FUNCTION: LOGS 0x10139d50
void LDB(char *txt)
{
    LOG_1013a190("db2", txt);
}

// FUNCTION: LOGS 0x10139d70
void COM_DBG_SetWatch(void *p, unsigned long size)
{
    COM_message("COM_DBG_SetWatch, datasize: %d", size);
    if (g_110ce7fc) {
        HeapFree(g_110cb9f0, 0, g_110ce7fc);
        g_110ce7fc = 0;
    }
    g_110ce800 = (char *)p;
    g_110ce804 = size;
    if (size) {
        g_110ce7fc = (char *)HeapAlloc(g_110cb9f0, 0, size);
        memcpy(g_110ce7fc, p, size);
    }
}

// FUNCTION: LOGS 0x10139df0
void COM_DBG_TestX(char *txt)
{
    for (unsigned long i = 0; i < g_110ce804; i++) {
        if (g_110ce7fc[i] != g_110ce800[i])
            COM_message("DBG: %s", txt);
    }
}

static inline char RdChar(HANDLE f, char *buf, unsigned long *pos, unsigned long *total, unsigned long max)
{
    if (*total >= max)
        return 0;
    if (*pos >= 1024) {
        DWORD rd;
        *pos = 0;
        rd = 0;
        ReadFile(f, buf, 1024, &rd, 0);
    }
    char c = buf[*pos];
    (*pos)++;
    (*total)++;
    return c;
}

// FUNCTION: LOGS 0x10139ff0
int LOG_10139ff0(HANDLE f, char *buf, unsigned long *pos, unsigned long *total, unsigned long max)
{
    char c;
    do {
        c = RdChar(f, buf, pos, total, max);
        if (!c)
            return 0;
    } while (c == ' ' || c == '\t' || c == '\n' || c == '\r');
    if (c && *pos) {
        (*pos)--;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1013c220
void COM_EXCP_Init()
{
    GetCurrentDirectoryA(260, g_110ce6ec);
    if (g_110ce6ec[strlen(g_110ce6ec) - 1] == '\\')
        g_110ce6ec[strlen(g_110ce6ec) - 1] = 0;
    SetUnhandledExceptionFilter(LOG_1013b990);
}

// FUNCTION: LOGS 0x1013c280
void COM_EXCP_SetProc(unsigned long i, unsigned long v)
{
    if (i >= 10) {
        if (i == 0xff) {
            g_110ce808 = v;
            return;
        }
        COM_message("COM_EXCP_Set() error");
        return;
    }
    g_110cbb6c[i] = v;
}

// FUNCTION: LOGS 0x1013c2c0
void COM_EXCP_SetTxtProc(unsigned long i, char *txt)
{
    if (i >= 6) {
        COM_message("COM_EXCP_SetTxt() error");
        return;
    }
    if (!txt) {
        strcpy(g_110ce810[i], "NULL");
        return;
    }
    strcpy(g_110ce810[i], "Copying COM_EXCP_SetTxt");
    if (strlen(txt) < 1024)
        strcpy(g_110ce810[i], txt);
    else {
        memcpy(g_110ce810[i], txt, 1023);
        g_110ce810[i][1023] = 0;
    }
}

static inline unsigned long PackARGB(unsigned long a, unsigned long r, unsigned long g, unsigned long b)
{
    return (((((a << 8) + r) << 8) + g) << 8) + b;
}

// STUB: LOGS 0x1013c3b0 shl/fmul scheduling order
unsigned long COM_InterpolateARGB(unsigned long a, unsigned long b, float fa, float fb)
{
    unsigned long r = (unsigned long)(((a >> 16) & 0xff) * fa + ((b >> 16) & 0xff) * fb);
    unsigned long al = (unsigned long)((a >> 24) * fa + (b >> 24) * fb);
    unsigned long g = (unsigned long)(((a >> 8) & 0xff) * fa + ((b >> 8) & 0xff) * fb);
    unsigned long bl = (unsigned long)((a & 0xff) * fa + (b & 0xff) * fb);
    return PackARGB(al, r, g, bl);
}

// FUNCTION: LOGS 0x1013c4c0
char *LOG_F_GetLogText(int onlyNew)
{
    if (!g_110cb8e8)
        return 0;
    if (onlyNew == 1 && !g_110ce5a8)
        return 0;
    g_110ce5a8 = 0;
    g_110cb8e8[g_110cb9f4] = 0;
    return g_110cb8e8;
}

static inline int CRP_Name(char *name, char *out, int f)
{
    char buf[256];
    strcpy(buf, name);
    TXT_Small(buf);
    unsigned __int64 h = 0;
    for (int i = 0; buf[i]; i++) {
        if (i & 1)
            h <<= 7;
        else
            h <<= 8;
        h += buf[i];
    }
    sprintf(out, "ini\\dat\\%x%x.dat", (int)(h >> 32), (int)h);
    return 1;
}

// FUNCTION: LOGS 0x1013c500
int CRP_GetFilename(char *name, char *out, int f)
{
    return CRP_Name(name, out, f);
}

// FUNCTION: LOGS 0x1013c5c0
unsigned long CRP_ReadFile(char *name, char *out, unsigned long max)
{
    char buf[256];
    unsigned long size;
    strcpy(buf, name);
    TXT_Small(buf);
    int i = 0;
    unsigned __int64 h = 0;
    while (buf[i]) {
        if (i & 1)
            h <<= 7;
        else
            h <<= 8;
        h += buf[i];
        i++;
    }
    sprintf(buf, "ini\\dat\\%x%x.dat", (int)(h >> 32), (int)h);
    void *f = BF_FileOpen(buf, 0);
    size = (unsigned long)BF_FileSize(f);
    if (size > max)
        return 0;
    BF_FileRead(f, out, size);
    BF_FileClose(f);
    unsigned char key = 0xea;
    for (unsigned long j = 0; j < size; j++) {
        out[j] -= key;
        switch (j % 3) {
        case 2: key -= (unsigned char)j; break;
        case 1: key += (unsigned char)size; break;
        case 0: key += 13; break;
        }
    }
    return size;
}

// FUNCTION: LOGS 0x1013c710
int CRP_ConvertFile(char *name)
{
    char buf[256];
    void *f = BF_FileOpen(name, 0);
    unsigned long size = (unsigned long)BF_FileSize(f);
    char *p = (char *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, p, size);
    BF_FileClose(f);
    unsigned char key = 0xea;
    for (unsigned long i = 0; i < size; i++) {
        p[i] += key;
        switch (i % 3) {
        case 2: key -= (unsigned char)i; break;
        case 1: key += (unsigned char)size; break;
        case 0: key += 13; break;
        }
    }
    CRP_Name(name, buf, 0);
    SetFileAttributesA(buf, 0x80);
    DIR_CreateForFile(buf);
    FILE *o = fopen(buf, "wb");
    fwrite(p, size, 1, o);
    fclose(o);
    MemFree(p);
    return 1;
}

// FUNCTION: LOGS 0x1013c940
c_Matrix *SetRotationMatrix(c_Vector3 *axis, float angle, c_Matrix *m)
{
    memset(m, 0, sizeof(c_Matrix));
    m->m[0][0] = m->m[1][1] = m->m[2][2] = m->m[3][3] = 1.0f;
    float c = (float)cos(-angle);
    float s = (float)sin(-angle);
    float t = 1.0f - c;
    float x = axis->x, y = axis->y, z = axis->z;
    m->m[0][0] = x * x * t + c;
    m->m[0][1] = x * y * t + z * s;
    m->m[0][2] = x * z * t - y * s;
    m->m[1][0] = x * y * t - z * s;
    m->m[1][1] = y * y * t + c;
    m->m[1][2] = y * z * t + x * s;
    m->m[2][0] = x * z * t + y * s;
    m->m[2][1] = y * z * t - x * s;
    m->m[2][2] = z * z * t + c;
    m->m[3][3] = 1.0f;
    return m;
}

// FUNCTION: LOGS 0x1013ca40
c_Matrix *SetFromBaseMatrix(c_Vector3 *x, c_Vector3 *y, c_Vector3 *z, c_Matrix *m)
{
    m->m[0][0] = x->x;
    m->m[0][1] = x->y;
    m->m[0][2] = x->z;
    m->m[0][3] = 0;
    m->m[1][0] = y->x;
    m->m[1][1] = y->y;
    m->m[1][2] = y->z;
    m->m[1][3] = 0;
    m->m[2][0] = z->x;
    m->m[2][1] = z->y;
    m->m[2][2] = z->z;
    m->m[2][3] = 0;
    m->m[3][0] = 0;
    m->m[3][1] = 0;
    m->m[3][2] = 0;
    m->m[3][3] = 1.0f;
    return m;
}

// FUNCTION: LOGS 0x1013caa0
c_Matrix *SetToBaseMatrix(c_Vector3 *x, c_Vector3 *y, c_Vector3 *z, c_Matrix *m)
{
    m->m[0][0] = x->x;
    m->m[0][1] = y->x;
    m->m[0][2] = z->x;
    m->m[0][3] = 0;
    m->m[1][0] = x->y;
    m->m[1][1] = y->y;
    m->m[1][2] = z->y;
    m->m[1][3] = 0;
    m->m[2][0] = x->z;
    m->m[2][1] = y->z;
    m->m[2][2] = z->z;
    m->m[2][3] = 0;
    m->m[3][0] = 0;
    m->m[3][1] = 0;
    m->m[3][2] = 0;
    m->m[3][3] = 1.0f;
    return m;
}

// FUNCTION: LOGS 0x1013cb20
char *LOG_GetRegistryRoot()
{
    s_VER_Settings v;
    if (!VER_GetVersionInfo(&v))
        v.m_root = 0;
    return VER_GetRegistryRoot(v.m_root);
}

static inline unsigned long UNI_Conv(char *a, unsigned short *u)
{
    unsigned long i = 0;
    while (a[i]) {
        u[i] = (unsigned char)a[i];
        i++;
    }
    u[i] = 0;
    return i;
}

// FUNCTION: LOGS 0x1013cb50
unsigned short *UNI_AnsiToUni(char *a, unsigned short *u)
{
    UNI_Conv(a, u);
    return u;
}

// FUNCTION: LOGS 0x1013cb90
char *UNI_UniToAnsi(unsigned short *u, char *a, int n)
{
    if (!n)
        return g_102411a0;
    if (n > 0) {
        if (WideCharToMultiByte(CP_OEMCP, 0, u, wcslen(u) + 1, a, n, 0, 0))
            return a;
    } else
        n = -n;
    int i = 0;
    while (u[i]) {
        if (i == n) {
            a[i - 1] = 0;
            return a;
        }
        a[i] = (char)u[i];
        i++;
    }
    a[i] = 0;
    return a;
}

// FUNCTION: LOGS 0x1013cc10
unsigned long UNI_AnsiToUniSize(char *a, unsigned short *u)
{
    return UNI_Conv(a, u);
}

// FUNCTION: LOGS 0x1013cc50
unsigned short *UNI_AnsiToUniBuf(char *a, unsigned long i)
{
    if (i >= 10) {
        COM_message("UNI_AnsiToUni() failed");
        return 0;
    }
    unsigned short *u = g_110cbd8c[i];
    UNI_Conv(a, u);
    return u;
}

static inline float MaxF(float a, float b)
{
    return a > b ? a : b;
}

// FUNCTION: LOGS 0x1013cca0
void COM_NormalcVec3toChar3(c_Vector3 *v, char *c)
{
    c[0] = (char)((1.0f < v->x ? 1.0f : MaxF(-1.0f, v->x)) * 127.0f);
    c[1] = (char)((v->y > 1.0f ? 1.0f : MaxF(-1.0f, v->y)) * 127.0f);
    c[2] = (char)((v->z > 1.0f ? 1.0f : MaxF(-1.0f, v->z)) * 127.0f);
}

// FUNCTION: LOGS 0x1013cd80
void COM_NormalChar3tocVec3(char *c, c_Vector3 *v)
{
    v->x = c[0] * (1.0f / 127.0f);
    v->y = c[1] * (1.0f / 127.0f);
    v->z = c[2] * (1.0f / 127.0f);
}

// FUNCTION: LOGS 0x1013cdd0
void COM_TXT_RemoveWrongCharsFromFilename(char *s)
{
    if (!s)
        return;
    for (int i = 0; s[i]; i++) {
        switch (s[i]) {
        case '*':
        case '/':
        case '=':
        case '`':
            s[i] = '_';
            break;
        default:
            if (s[i] < ' ')
                s[i] = ' ';
            break;
        }
    }
}

// FUNCTION: LOGS 0x1013cf20
void LOG_1013cf20(unsigned long ms)
{
    __int64 f, t0, t1;
    if (QueryPerformanceFrequency((LARGE_INTEGER *)&f)) {
        __int64 n = f / 1000 * ms;
        QueryPerformanceCounter((LARGE_INTEGER *)&t0);
        do {
            QueryPerformanceCounter((LARGE_INTEGER *)&t1);
        } while (t1 - t0 == n);
    }
}

// FUNCTION: LOGS 0x1013cfa0
void LOG_1013cfa0(unsigned long ms)
{
    __int64 f, t0, t1;
    if (QueryPerformanceFrequency((LARGE_INTEGER *)&f)) {
        __int64 n = f / 1000 * ms;
        QueryPerformanceCounter((LARGE_INTEGER *)&t0);
        do {
            QueryPerformanceCounter((LARGE_INTEGER *)&t1);
        } while (t1 - t0 < n);
    }
}

// FUNCTION: LOGS 0x1013d020
void COM_InitMainSystemInfo(c_COM_MainSystemInfo *p)
{
    MEMORYSTATUS ms;
    g_110ce5b0 = *p;
    GlobalMemoryStatus(&ms);
    g_110ce5b0.m_mem = ms.dwTotalPhys >> 20;
    __int64 t = LOG_1013ce70(LOG_1013cfa0, 50);
    t -= LOG_1013ce70(LOG_1013cf20, 50);
    g_110ce5b0.m_mhz = (unsigned long)(t / 50 / 1000);
}

// FUNCTION: LOGS 0x1013d0a0
int COM_CopyFile(char *src, char *dst, unsigned long bufsize)
{
    if (bufsize == 0 || bufsize > 0x1000000)
        bufsize = 0x100000;
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, bufsize);
    if (!BF_FileExist(src))
        return 0;
    void *f = BF_FileOpen(src, 0);
    DIR_CreateForFile(dst);
    SetFileAttributesA(dst, 0x80);
    FILE *o = fopen(dst, "wb");
    if (!o)
        return 0;
    unsigned long size = (unsigned long)BF_FileSize(f);
    while (size) {
        unsigned long n = size > bufsize ? bufsize : size;
        BF_FileRead(f, buf, n);
        fwrite(buf, n, 1, o);
        size -= n;
    }
    BF_FileClose(f);
    fclose(o);
    MemFree(buf);
    return 1;
}

// FUNCTION: LOGS 0x1013d4f0
void COM_GetNextNumberFilename(char *path, char *ext)
{
    char buf[256];
    FILE *f = 0;
    int i = 0;
    do {
        if (f)
            fclose(f);
        i++;
        sprintf(buf, "%s%d%s", path, i, ext);
        f = fopen(buf, "rb");
    } while (f);
    strcpy(path, buf);
}

// FUNCTION: LOGS 0x1013d570
int COM_FileIsNotFromBF(char *name)
{
    s_BF_BF bf;
    int r = 0;
    void *f = BF_FileOpen(name, 0);
    if (BF_GetFileInfo(f, &bf) && bf.m_file == f)
        r = 1;
    BF_FileClose(f);
    return r;
}

// FUNCTION: LOGS 0x1013d5c0
int LOG_CopyFromCbf(char *cbf, char **src, char **dst)
{
    if (!BF_LoadBF(cbf, 1))
        return 0;
    int r = 1;
    for (int i = 0; src[i]; i++) {
        if (!COM_CopyFile(src[i], dst[i], 0))
            r = 0;
    }
    BF_UnloadBF(cbf);
    return r;
}

// FUNCTION: LOGS 0x1013d630
int LOG_CopyFolderFromCbf(char *cbf, char *src, char *dst)
{
    if (BF_LoadBF(cbf, 1))
        return 0;
    COM_CopyFolder(src, dst, 1, 0, 0);
    BF_UnloadBF(cbf);
    return 1;
}

// FUNCTION: LOGS 0x1013d670
void COM_DesktopWrite(char *txt)
{
    HDC dc = GetDC(0);
    TextOutA(dc, 10, 10, txt, strlen(txt));
    ReleaseDC(0, dc);
}

// FUNCTION: LOGS 0x1013d6b0
int COM_LZW_Compress(char *src, unsigned long len, char *dst, unsigned long *dlen)
{
    s_LZW *s = LOG_1008c730(src, len, dst, *dlen);
    unsigned long total = 0;
    if (!s)
        return 0;
    int ok = 1;
    s->m_24 = 0;
    s->m_18 = 0;
    while (ok && len) {
        ok = LOG_1008c810(s);
        if (s->m_34 == 0)
            ok = 0;
        len -= s->m_34;
        total += s->m_38;
    }
    LOG_1008c7a0(s);
    if (ok)
        *dlen = total;
    return ok;
}

// FUNCTION: LOGS 0x1013d730
int COM_LZW_Decompress(char *src, unsigned long len, char *dst, unsigned long *dlen)
{
    s_LZW *s = LOG_1008c730(dst, *dlen, src, len);
    unsigned long total = 0;
    if (!s)
        return 0;
    int ok = 1;
    s->m_24 = 0;
    s->m_18 = 0;
    while (ok && len) {
        ok = LOG_1008cab0(s);
        if (s->m_34 == 0)
            ok = 0;
        len -= s->m_38;
        total += s->m_34;
    }
    LOG_1008c7a0(s);
    if (ok)
        *dlen = total;
    return ok;
}

// FUNCTION: LOGS 0x1013d8b0
void COM_AddToLogFile(char *name, char *txt)
{
    SYSTEMTIME st;
    DIR_CreateForFile(name);
    SetFileAttributesA(name, 0x80);
    FILE *f = fopen(name, "a+t");
    if (!f)
        f = fopen(name, "wt");
    if (f) {
        fseek(f, 0, SEEK_END);
        GetLocalTime(&st);
        fprintf(f, "%d-%02d-%02d %02d:%02d:%02d.%03d - %s\n", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, txt);
        fclose(f);
    }
}

int LOG_1013db80(char *dir, int top);

// FUNCTION: LOGS 0x1013db50
int COM_RemoveDirectory(char *dir)
{
    int r = LOG_1013db80(dir, 1);
    if (!RemoveDirectoryA(dir) && !r)
        r = -2;
    return r;
}

// FUNCTION: LOGS 0x1013db80
int LOG_1013db80(char *dir, int top)
{
    char buf[1024];
    struct _finddata_t fd;
    sprintf(buf, "%s\\*.*", dir);
    long h = _findfirst(buf, &fd);
    int r = 0;
    int e = -5;
    if (h != -1) {
        e = 0;
        do {
            if (fd.name[0] != '.') {
                if (0 != (fd.attrib & _A_SUBDIR)) {
                    sprintf(buf, "%s\\%s", dir, fd.name);
                    int q = LOG_1013db80(buf, 0);
                    if (q && !r)
                        r = q;
                    if (!RemoveDirectoryA(buf) && !r)
                        r = -2;
                } else {
                    sprintf(buf, "%s\\%s", dir, fd.name);
                    if (!SetFileAttributesA(buf, 0x80) && !r)
                        r = -4;
                    if (!DeleteFileA(buf) && !r)
                        r = -3;
                }
            }
        } while (_findnext(h, &fd) != -1);
        _findclose(h);
    }
    if (top == 1 && e == -5)
        return -5;
    return r;
}

// FUNCTION: LOGS 0x1013dfa0
int COM_PAR_PE_get_code_section_of_unloaded_image(const char *name, char **p, int *len)
{
    return LOG_100a1dd0(name, p, len);
}
