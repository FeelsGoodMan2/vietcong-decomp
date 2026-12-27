// Look-up of the performance counter functions, behind the debugger hooks.
#include <windows.h>
#include <stdlib.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
int GAM_GetExport(char *base, char *name, void **out, int undec);              // 0x1001f2a0
int GAM_1001f930(HANDLE process, DWORD pid, char *name, void ***images, unsigned int *num); // 0x1001f930
int GAM_1001fed0(void *p);                          // 0x1001fed0

// STUB: GAME 0x101297e0 stack string and EH frame layout, logic complete
void *GAM_101297e0()
{
    char name[] = { 'N', 't', 'Q', 'u', 'e', 'r', 'y', 'P', 'e', 'r', 'f', 'o', 'r', 'm', 'a', 'n',
                    'c', 'e', 'C', 'o', 'u', 'n', 't', 'e', 'r', 0 };
    void **images;
    int num;
    void *out;

    if (!GAM_1001f930(GetCurrentProcess(), GetCurrentProcessId(), name, &images,
                      (unsigned int *)&num)) {
        GAM_1001fed0(images);
        if (num > 1)
            return 0;
    }
    char dll[] = { 'n', 't', 'd', 'l', 'l', '.', 'd', 'l', 'l', 0 };
    HMODULE h = GetModuleHandleA(dll);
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
