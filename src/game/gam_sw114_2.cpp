// Look-up of the performance counter functions, behind the debugger hooks.
#include <windows.h>
#include <stdlib.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
int GAM_GetExport(char *base, char *name, void **out, int undec);              // 0x1001f2a0
int GAM_1001f930(HANDLE process, DWORD pid, char *name, void ***images, unsigned int *num); // 0x1001f930
int GAM_1001fed0(void *p);                          // 0x1001fed0

// FUNCTION: GAME 0x101297e0
void *GAM_101297e0()
{
    void *out;
    HMODULE h;
    int num;
    void **images;
    char dll[64];
    char name[64];

    name[4] = 'e';
    name[8] = 'e';
    name[17] = 'e';
    name[19] = 'o';
    name[23] = 'e';
    name[11] = 'o';
    name[5] = 'r';
    name[9] = 'r';
    name[12] = 'r';
    name[3] = 'u';
    name[24] = 'r';
    name[20] = 'u';
    name[16] = 'c';
    name[1] = 't';
    name[22] = 't';
    name[25] = 0;
    name[14] = 'a';
    name[6] = 'y';
    name[0] = 'N';
    name[7] = 'P';
    name[10] = 'f';
    name[13] = 'm';
    name[15] = 'n';
    name[21] = 'n';
    name[18] = 'C';
    name[2] = 'Q';

    if (!GAM_1001f930(GetCurrentProcess(), GetCurrentProcessId(), name, &images,
                      (unsigned int *)&num)) {
        GAM_1001fed0(images);
        if (num > 1)
            return 0;
    }
    dll[3] = 'l';
    dll[7] = 'l';
    dll[4] = 'l';
    dll[8] = 'l';
    dll[0] = 'n';
    dll[9] = 0;
    dll[5] = '.';
    dll[1] = 't';
    dll[2] = 'd';
    dll[6] = 'd';
    h = GetModuleHandleA(dll);
    if (!h)
        return 0;
    try {
        if (!GAM_GetExport((char *)h, name, &out, 1))
            return out;
    } catch (...) {
    }
    return GetProcAddress(h, name);
}

// STUB: GAME 0x10139500 EH frame layout, logic complete
void *GAM_10139500()
{
    void **images;
    int num;
    void *out;
    HMODULE h;

    if (!GAM_1001f930(GetCurrentProcess(), GetCurrentProcessId(), "QueryPerformanceCounter",
                      &images, (unsigned int *)&num)) {
        GAM_1001fed0(images);
        if (num != 1) {
            COM_EXCP_SetProc(0, 0x2c84b855);
            return 0;
        }
    }
    try {
        if (!GAM_GetExport((char *)0x7c4e0000, "QueryPerformanceCounter", &out, 1))
            goto done;
    } catch (...) {
    }
    h = GetModuleHandleA("kernel32.dll");
    try {
        if (!GAM_GetExport((char *)h, "QueryPerformanceCounter", &out, 1))
            goto done;
    } catch (...) {
    }
    out = GetProcAddress(h, "QueryPerformanceCounter");
    COM_EXCP_SetProc(0, 0x2c84b857);
done:
    return out;
}
