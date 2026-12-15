// pdcs.dll - DLL entry point and exported driver factory.

#include "driver.h"

// GLOBAL: PDCS 0x1000df00
HANDLE g_hHeap;

// GLOBAL: PDCS 0x1001f390
PDCS_driver *g_driver;

// GLOBAL: PDCS 0x1001e348
unsigned long g_initValue;

// FUNCTION: PDCS 0x10001000
BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
    g_hHeap = GetProcessHeap();
    if (reason == DLL_PROCESS_DETACH)
        OutputDebugStringA("Pdcs.dll: Leaks check\n");
    return TRUE;
}

// FUNCTION: PDCS 0x10001030
extern "C" PDCS_driver *I3D_CreateDriver(const void *init)
{
    if (!g_driver)
        g_driver = new PDCS_driver;
    return g_driver;
}

// FUNCTION: PDCS 0x10001070
extern "C" void I3D_DeleteDriver(PDCS_driver **pdrv)
{
    if (g_driver == *pdrv)
        g_driver = NULL;
    else
        LG(0, "I3D_DeleteDriver");

    if (*pdrv) {
        delete *pdrv;
        *pdrv = NULL;
    }
    *pdrv = NULL;
}
