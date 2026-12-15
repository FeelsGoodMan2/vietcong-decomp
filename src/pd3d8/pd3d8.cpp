// pd3d8.dll - exported driver factory.

#include "driver.h"

// GLOBAL: PD3D8 0x10062964
I3D_Driver *g_driver;

// FUNCTION: PD3D8 0x100068e0
extern "C" I3D_Driver *I3D_CreateDriver(const void *init)
{
    if (!g_driver)
        g_driver = new I3D_Driver;
    return g_driver;
}

// FUNCTION: PD3D8 0x10006920
extern "C" void I3D_DeleteDriver(I3D_Driver **pdrv)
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
