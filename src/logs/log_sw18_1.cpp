// logs.dll: DllMain, safe file wrappers, COM_TXT / COM_UNI string helpers, window positions.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220
unsigned int fwrite_safe(void *buffer, unsigned int size, unsigned int count, FILE *stream);
unsigned long STR_Len(char *s); // 0x10068370
int BF_FileExist(char *n); // 0x1001c750
void *BF_FileOpen(char *n, unsigned long f); // 0x1001a0f0
unsigned long BF_FileRead(void *f, void *b, unsigned long n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
void MEM_Release(); // 0x1008d8a0
int LOG_100a20f0(HINSTANCE h, int a, void **data, int *n); // 0x100a20f0
void LOG_100a24a0(void *p); // 0x100a24a0

extern HINSTANCE g_110cb8ec;
extern HINSTANCE g_110c9cb4;
extern HANDLE g_110cb9f0;
extern CRITICAL_SECTION g_110ce590;
extern int g_110cbaf8;
extern void *g_110cbafc;
extern unsigned long g_110ce6e8;
extern char *g_110cb8e8;
extern unsigned long g_110cb9f4;
extern unsigned long g_110cbd88;
extern unsigned long g_110cba84;
extern float g_110cb8e4;
extern unsigned long g_110ce7f0;
extern int g_110cbb00;
extern int g_110ce5a8;
extern char g_110cbb94[];
extern char *g_1018519c[];
extern unsigned long g_110cb8e0;
extern char g_110cbb04[];

class c_LogOSI {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual HWND GetHwnd();         // +0x60
    virtual HINSTANCE GetInstance(); // +0x64
};
extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_LogOSI **)&g_1036f8a0)

struct s_COM_WPOS {
    RECT m_rc[7];               // +0x00
    unsigned long m_vis[7];     // +0x70
};
extern s_COM_WPOS g_110cb9f8;

// FUNCTION: LOGS 0x10137a70
BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID res)
{
    g_110c9cb4 = g_110cb8ec = h;
    g_110cb9f0 = GetProcessHeap();
    switch (reason) {
    case DLL_PROCESS_ATTACH: {
        void *data;
        int n;
        InitializeCriticalSection(&g_110ce590);
        if (LOG_100a20f0(g_110cb8ec, 0, &data, &n) == 0) {
            g_110cbaf8 = n * 4;
            g_110cbafc = malloc(g_110cbaf8);
            memcpy(g_110cbafc, data, g_110cbaf8);
            LOG_100a24a0(data);
        }
        break;
    }
    case DLL_PROCESS_DETACH:
        if (g_110cbafc) {
            free(g_110cbafc);
            g_110cbafc = 0;
        }
        g_110cbaf8 = 0;
        MEM_Release();
        DeleteCriticalSection(&g_110ce590);
        OutputDebugStringA("Logs.dll: Leaks check\n");
        break;
    }
    return 1;
}

static inline FILE *F_Open(const char *name, const char *mode)
{
    if (!name) {
        LG(1, "fopen_safe: filename==NULL");
        return 0;
    }
    if (!mode) {
        LG(1, "fopen_safe: mode==NULL");
        return 0;
    }
    SetFileAttributesA(name, 0x80);
    return fopen(name, mode);
}

static inline unsigned int F_Write(void *buffer, unsigned int size, unsigned int count, FILE *stream)
{
    if (!buffer) {
        LG(0, "fwrite_safe: buffer==NULL");
        return 0;
    }
    if (!stream) {
        LG(0, "fwrite_safe: stream==NULL");
        return 0;
    }
    if (size * count == 0) {
        LG(2, "fwrite_safe: (size*count)==0");
        return 0;
    }
    return fwrite(buffer, size, count, stream);
}

static inline int F_Close(FILE *stream)
{
    if (!stream) {
        LG(1, "fclose_safe: stream==NULL");
        return -1;
    }
    return fclose(stream);
}

static inline void F_Flush()
{
    if (g_110ce6e8 == 0) {
        if (g_110cb8e8) {
            SetFileAttributesA("c:\\pten_log.txt", 0x80);
            FILE *f = F_Open("c:\\pten_log.txt", "wb");
            F_Write(g_110cb8e8, 1, g_110cb9f4, f);
            F_Close(f);
            if (g_110cb8e8) {
                HeapFree(g_110cb9f0, 0, g_110cb8e8);
                g_110cb8e8 = 0;
            }
        }
        g_110cb9f4 = 0;
        g_110cbd88 = 0;
    }
}

static inline void F_FlushInit()
{
    if (g_110ce6e8 == 0) {
        if (g_110cb8e8) {
            SetFileAttributesA("c:\\pten_log.txt", 0x80);
            FILE *f = F_Open("c:\\pten_log.txt", "wb");
            fwrite_safe(g_110cb8e8, 1, g_110cb9f4, f);
            F_Close(f);
            if (g_110cb8e8) {
                HeapFree(g_110cb9f0, 0, g_110cb8e8);
                g_110cb8e8 = 0;
            }
        }
        g_110cb9f4 = 0;
        g_110cbd88 = 0;
    }
}

static inline void F_Grow()
{
    char *p = (char *)HeapAlloc(g_110cb9f0, 0, g_110cbd88 + 500000);
    memset(p, 0, g_110cbd88 + 500000);
    if (g_110cb8e8) {
        memcpy(p, g_110cb8e8, g_110cb9f4);
        if (g_110cb8e8)
            HeapFree(g_110cb9f0, 0, g_110cb8e8);
    }
    g_110cb8e8 = p;
    g_110cbd88 += 500000;
}

// FUNCTION: LOGS 0x10137b60
int LOG_F_Init(HINSTANCE h, unsigned long mode)
{
    F_FlushInit();
    g_110cba84 = 3;
    g_110ce6e8 = mode;
    g_110cb8e4 = 0;
    g_110ce7f0 = timeGetTime();
    switch (g_110ce6e8) {
    case 1:
        F_Close(F_Open("c:\\pten_log.txt", "wt"));
        break;
    case 0:
        F_Grow();
        break;
    }
    LG(3, "%s : Log", "Ptero-Engine-II");
    FILE *f = fopen("ods", "rb");
    if (f) {
        g_110cbb00 = 1;
        fclose(f);
    } else
        g_110cbb00 = 0;
    return 1;
}

// FUNCTION: LOGS 0x10137e00
int LOG_F_Release()
{
    F_Flush();
    return 1;
}

// FUNCTION: LOGS 0x10137f50
void LOG_F_UpdateTime()
{
    g_110cb8e4 = (timeGetTime() - g_110ce7f0) * 0.001f;
}

// FUNCTION: LOGS 0x10137f90
void LOG_F_Log(unsigned long lvl, char *txt)
{
    if (lvl > g_110cba84)
        return;
    if (lvl > 3)
        lvl = 3;
    g_110ce5a8 = 1;
    sprintf(g_110cbb94, "%5.2f: ", g_110cb8e4);
    int len = strlen(g_110cbb94);
    strcat(g_110cbb94, "                : ");
    memcpy(g_110cbb94 + len, g_1018519c[lvl], strlen(g_1018519c[lvl]));
    strcat(g_110cbb94, txt);
    switch (g_110ce6e8) {
    case 1: {
        FILE *f = F_Open("c:\\pten_log.txt", "r+t");
        if (f) {
            fseek(f, 0, SEEK_END);
            fprintf(f, "%s\n", g_110cbb94);
            fclose(f);
        }
        break;
    }
    case 0: {
        unsigned long n = strlen(g_110cbb94) + 2;
        if (g_110cb9f4 + n >= g_110cbd88)
            F_Grow();
        memcpy(g_110cb8e8 + g_110cb9f4, g_110cbb94, n - 2);
        g_110cb8e8[g_110cb9f4 + n - 2] = '\r';
        g_110cb8e8[g_110cb9f4 + n - 1] = '\n';
        g_110cb8e8[g_110cb9f4 + n] = 0;
        g_110cb9f4 += n;
        break;
    }
    }
}

// FUNCTION: LOGS 0x10138230
FILE *fopen_safe(const char *name, const char *mode)
{
    if (!name) {
        LG(1, "fopen_safe: filename==NULL");
        return 0;
    }
    if (!mode) {
        LG(1, "fopen_safe: mode==NULL");
        return 0;
    }
    SetFileAttributesA(name, 0x80);
    return fopen(name, mode);
}

// FUNCTION: LOGS 0x10138290
unsigned int fread_safe(void *buffer, unsigned int size, unsigned int count, FILE *stream)
{
    if (!buffer) {
        LG(0, "fread_safe: buffer==NULL");
        return 0;
    }
    if (!stream) {
        LG(0, "fread_safe: stream==NULL");
        return 0;
    }
    if (size * count == 0) {
        LG(2, "fread_safe: (size*count)==0");
        return 0;
    }
    return fread(buffer, size, count, stream);
}

// FUNCTION: LOGS 0x10138300
unsigned int fwrite_safe(void *buffer, unsigned int size, unsigned int count, FILE *stream)
{
    if (!buffer) {
        LG(0, "fwrite_safe: buffer==NULL");
        return 0;
    }
    if (!stream) {
        LG(0, "fwrite_safe: stream==NULL");
        return 0;
    }
    if (size * count == 0) {
        LG(2, "fwrite_safe: (size*count)==0");
        return 0;
    }
    return fwrite(buffer, size, count, stream);
}

// FUNCTION: LOGS 0x10138370
int fclose_safe(FILE *stream)
{
    if (!stream) {
        LG(1, "fclose_safe: stream==NULL");
        return -1;
    }
    return fclose(stream);
}

// FUNCTION: LOGS 0x101384a0
int COM_is_pow2(unsigned long v)
{
    int n = 0;
    while (v) {
        n += v & 1;
        v >>= 1;
    }
    return n == 1;
}

// FUNCTION: LOGS 0x101384c0
void COM_TXT_CutFilenameExtension(char *s)
{
    int i;
    for (i = strlen(s); i; i--) {
        if (s[i] == '.') {
            s[i] = 0;
            return;
        }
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

// FUNCTION: LOGS 0x101384f0
void COM_TXT_CutFilename(char *s)
{
    TXT_CutFilename(s);
}

// FUNCTION: LOGS 0x10138520
void COM_TXT_leave_filename(char *s)
{
    int len = STR_Len(s);
    int i;
    for (i = len; i > 0; i--) {
        if (s[i] == '\\')
            break;
    }
    if (s[i] == '\\')
        memcpy(s, s + i + 1, len - i);
}

static inline void TXT_Small(char *s)
{
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 0x20;
    }
}

// FUNCTION: LOGS 0x10138560
void COM_TXT_ConvertToSmallCaseString(char *s)
{
    TXT_Small(s);
}

// FUNCTION: LOGS 0x10138580
void COM_TXT_ConvertToBigCaseString(char *s)
{
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 0x20;
    }
}

// FUNCTION: LOGS 0x101385a0
void COM_TXT_CutSpacesOnBegining(char *s)
{
    unsigned int i = 0;
    while (s[i] == ' ')
        i++;
    if (i > 0) {
        int j = 0;
        while (s[i]) {
            s[j] = s[i];
            i++;
            j++;
        }
        s[j] = 0;
    }
}

// FUNCTION: LOGS 0x101385e0
void COM_TXT_CutSpacesAtEnd(char *s)
{
    int i;
    for (i = strlen(s) - 1; i >= 0; i--) {
        if (s[i] != ' ')
            return;
        s[i] = 0;
    }
}

// FUNCTION: LOGS 0x101386c0
int COM_UNI_strings_same_len(unsigned short *a, unsigned short *b, unsigned long len)
{
    unsigned long i;
    for (i = 0; i < len; i++) {
        if (a[i] != b[i] || !a[i] || !b[i])
            break;
    }
    return i == len;
}

// FUNCTION: LOGS 0x10138700
int COM_UNI_strings_same(unsigned short *a, unsigned short *b)
{
    for (int i = 0; a[i] == b[i]; i++) {
        if (!a[i])
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10138730
int COM_UNI_strings_compare(unsigned short *a, unsigned short *b)
{
    unsigned short *p = a, *q = b;
    while (*p == *q && *p && *q) {
        p++;
        q++;
    }
    if (*p == *q)
        return 0;
    return *p > *q ? 1 : -1;
}

// FUNCTION: LOGS 0x10138780
int COM_TXT_strings_compare(char *a, char *b)
{
    char *p = a, *q = b;
    while (*p == *q && *p && *q) {
        p++;
        q++;
    }
    if (*p == *q)
        return 0;
    return *p > *q ? 1 : -1;
}

// FUNCTION: LOGS 0x101387c0
void COM_TXT_ReleativeToDir(char *s, char *dir)
{
    int i, j;
    TXT_Small(s);
    TXT_Small(dir);
    i = 0;
    while (s[i] == dir[i])
        i++;
    if (dir[i] == ':')
        i = 0;
    j = 0;
    while (s[i]) {
        s[j] = s[i];
        j++;
        i++;
    }
    s[j] = 0;
}

// FUNCTION: LOGS 0x10138970
BOOL CALLBACK LOG_10138970(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_INITDIALOG: {
        SetDlgItemInt(h, 0x3f8, g_110cb8e0, 0);
        HWND e = GetDlgItem(h, 0x3f8);
        SendMessageA(e, EM_SETSEL, 0, -1);
        SetFocus(e);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(w)) {
        case 1: {
            BOOL ok;
            g_110cb8e0 = GetDlgItemInt(h, 0x3f8, &ok, 0);
            EndDialog(h, ok);
            return 0;
        }
        case 2:
            EndDialog(h, 0);
            return 0;
        }
        break;
    }
    return 0;
}

// FUNCTION: LOGS 0x10138a20
void COM_WIN_ChangeDword(unsigned long *v)
{
    g_110cb8e0 = *v;
    if (DialogBoxParamA(g_1036f8a0->GetInstance(), "IDD_INPUTDWORD", g_1036f8a0->GetHwnd(), LOG_10138970, 0))
        *v = g_110cb8e0;
}

// FUNCTION: LOGS 0x10138a70
char *COM_Get_GUID_str(GUID *g)
{
    sprintf(g_110cbb04, "%08X-%04X-%04X-%02X%02X%02X%02X%02X%02X%02X%02X", g->Data1, g->Data2, g->Data3,
        g->Data4[0], g->Data4[1], g->Data4[2], g->Data4[3], g->Data4[4], g->Data4[5], g->Data4[6], g->Data4[7]);
    return g_110cbb04;
}

// FUNCTION: LOGS 0x10138b50
void COM_WPOS_Save()
{
    SetFileAttributesA("cfg\\wpos.dat", 0x80);
    FILE *f = fopen("cfg\\wpos.dat", "wb");
    if (!f) {
        LG(1, "COM_WPOS_Save");
        return;
    }
    fwrite(&g_110cb9f8, 1, sizeof(s_COM_WPOS), f);
    fclose(f);
}

// FUNCTION: LOGS 0x10138bf0
void COM_WPOS_Set(unsigned long i, RECT *rc, unsigned long vis)
{
    g_110cb9f8.m_rc[i] = *rc;
    g_110cb9f8.m_vis[i] = vis;
}

// FUNCTION: LOGS 0x10138c30
void COM_WPOS_Get(unsigned long i, RECT *rc, unsigned long *vis)
{
    if (rc)
        *rc = g_110cb9f8.m_rc[i];
    if (vis)
        *vis = g_110cb9f8.m_vis[i];
}

// FUNCTION: LOGS 0x10138df0
int COM_TXT_string_end_by(char *s, char *end)
{
    int i = strlen(s) - 1;
    int j = strlen(end) - 1;
    if (i < j)
        return 0;
    while (j >= 0) {
        if (s[i] != end[j])
            return 0;
        j--;
        i--;
    }
    return 1;
}

// FUNCTION: LOGS 0x10138e40
void COM_TXT_CopyWord(char *s, unsigned long &pos, char *out)
{
    while (s[pos] && s[pos] < '!')
        pos++;
    int n = 0;
    while (s[pos]) {
        if (s[pos] <= ' ')
            break;
        out[n++] = s[pos];
        pos++;
    }
    out[n] = 0;
}

// FUNCTION: LOGS 0x10138ea0
void COM_Rlog(char *s)
{
    FILE *f = fopen("rlog.txt", "wt");
    fprintf(f, s);
    fclose(f);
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

// FUNCTION: LOGS 0x10138ed0
void COM_CreateDirectory(char *path)
{
    DIR_Create(path);
}

// FUNCTION: LOGS 0x10138f40
void COM_CreateDirForFile(char *path)
{
    char buf[256];
    strcpy(buf, path);
    TXT_CutFilename(buf);
    DIR_Create(buf);
}

// FUNCTION: LOGS 0x10139000
void COM_CheckFilename(char *s)
{
    for (int i = 0; s[i]; i++) {
        if (s[i] < '!' || s[i] == '=' || s[i] == '*' || s[i] == '/')
            s[i] = '_';
    }
}
