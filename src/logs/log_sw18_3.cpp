// logs.dll: window position loading, drive helpers.
#include <windows.h>
#include <string.h>

int BF_FileExist(char *n); // 0x1001c750
void *BF_FileOpen(char *n, unsigned long f); // 0x1001a0f0
unsigned long BF_FileRead(void *f, void *b, unsigned long n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
void LOG_10138ad0(); // 0x10138ad0
void COM_message(char *fmt, ...); // 0x101383a0

extern struct s_COM_WPOS g_110cb9f8;
#define g_110cb9f8 ((char *)&g_110cb9f8)
extern char g_110ce5e4[256];

extern "C" __declspec(dllimport) DWORD __stdcall SHGetValueA(HKEY k, const char *sub, const char *val, DWORD *type, void *data, DWORD *n);
extern "C" __declspec(dllimport) DWORD __stdcall SHSetValueA(HKEY k, const char *sub, const char *val, DWORD type, const void *data, DWORD n);

// FUNCTION: LOGS 0x10138bb0
void COM_WPOS_Load()
{
    LOG_10138ad0();
    if (BF_FileExist("cfg\\wpos.dat")) {
        void *f = BF_FileOpen("cfg\\wpos.dat", 0);
        BF_FileRead(f, g_110cb9f8, 0x8c);
        BF_FileClose(f);
    }
}

// FUNCTION: LOGS 0x10139300
void COM_REG_SetRoot(char *s)
{
    if (strlen(s) < 255)
        strcpy(g_110ce5e4, s);
    else
        COM_message("COM_REG_SetRoot() failed");
}

// FUNCTION: LOGS 0x10139350
int COM_REG_GetDword(char *name, unsigned long *v, unsigned long def)
{
    DWORD type;
    DWORD n = 4;
    if (SHGetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, &type, v, &n)) {
        SHSetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, REG_DWORD, &def, 4);
        *v = def;
    }
    return 1;
}

// FUNCTION: LOGS 0x101393b0
int COM_REG_SetFloat(char *name, float v)
{
    return SHSetValueA(HKEY_LOCAL_MACHINE, g_110ce5e4, name, REG_DWORD, &v, 4) == 0;
}
