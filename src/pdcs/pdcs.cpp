// pdcs.dll - alternative I3D driver (exports I3D_CreateDriver / I3D_DeleteDriver).
//
// First decompiled functions of the pilot module. Not yet verified with
// reccmp: the VC6 toolchain is still missing (see docs/SETUP.md).

#include <windows.h>

// logs.dll
void LG(unsigned long level, char *fmt, ...);

class PDCS_driver {
public:
    PDCS_driver() : m_ref(0) {}
    virtual unsigned long AddRef();   // vtable at 0x10009118, layout TBD

private:
    unsigned long m_ref;   // +0x04
    unsigned long m_08;    // +0x08
    unsigned long m_0c;    // +0x0c
};

// GLOBAL: PDCS 0x1001df00
HANDLE g_hHeap;

// GLOBAL: PDCS 0x1001f390
PDCS_driver *g_driver;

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
