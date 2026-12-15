// pdcs.dll - PDCS_driver virtual methods (the "Faked driver").

#include "driver.h"

// GLOBAL: PDCS 0x1000dec8
PDCS_state g_state;

// GLOBAL: PDCS 0x1001e308
unsigned char g_1001e308[0x40];

// GLOBAL: PDCS 0x1001e348
unsigned long g_initValue;

// FUNCTION: PDCS 0x100010c0
int PDCS_driver::Vf000(int a, int b)
{
    COM_message("PDCS: DoEnumDevices");
    return 1;
}

// FUNCTION: PDCS 0x100010e0
int PDCS_driver::Vf001(const I3DINIT *init)
{
    g_initValue = init->m_088;
    return 1;
}

// FUNCTION: PDCS 0x10001100
int PDCS_driver::Vf003()
{
    Vf128();
    return 1;
}

// FUNCTION: PDCS 0x10001110
unsigned long PDCS_driver::Vf004()
{
    return m_004;
}

// FUNCTION: PDCS 0x10001120
int PDCS_driver::Vf006(int a, int b)
{
    COM_message("PDCS: Free_I3D_EnumDevices");
    return 1;
}

// FUNCTION: PDCS 0x10001140
int PDCS_driver::Vf009(int a, int b, int c, int d, int e, int f)
{
    return 1;
}

// FUNCTION: PDCS 0x10001150
int PDCS_driver::Vf010(int a, int b, int c, int d, int e, int f, int g)
{
    return 1;
}

// FUNCTION: PDCS 0x10001160
void PDCS_driver::Vf011(const PDCS_state *state)
{
    g_state = *state;
}

// FUNCTION: PDCS 0x10001180
void PDCS_driver::Vf012(PDCS_state *state)
{
    *state = g_state;
}

// FUNCTION: PDCS 0x100011a0
const char *PDCS_driver::Vf013()
{
    return "Faked driver";
}

// FUNCTION: PDCS 0x100011b0
int PDCS_driver::Vf015()
{
    return 640;
}

// FUNCTION: PDCS 0x100011c0
int PDCS_driver::Vf016()
{
    return 480;
}

// FUNCTION: PDCS 0x100011d0
void PDCS_driver::Vf019(int a)
{
}

// FUNCTION: PDCS 0x100011e0
int PDCS_driver::Vf021(int a)
{
    return 0;
}

// FUNCTION: PDCS 0x100011f0
int PDCS_driver::Vf005()
{
    return 1;
}

// FUNCTION: PDCS 0x10001200
void PDCS_driver::Vf020()
{
}

// FUNCTION: PDCS 0x10001210
int PDCS_driver::Vf002()
{
    return 0;
}

// FUNCTION: PDCS 0x10001220
unsigned long PDCS_driver::Vf025()
{
    return g_initValue;
}

// FUNCTION: PDCS 0x10001230
void PDCS_driver::Vf033(float *x, float *y, float *sx, float *sy)
{
    *x = 0.0f;
    *y = 0.0f;
    *sx = 640.0f;
    *sy = 480.0f;
}

// FUNCTION: PDCS 0x10001260
int PDCS_driver::Vf034(int a)
{
    return 1;
}

// FUNCTION: PDCS 0x10001270
void PDCS_driver::Vf041(int a, int b, int c)
{
}

// FUNCTION: PDCS 0x10001280
void PDCS_driver::Vf047(PDCS_counted *obj)
{
    obj->m_074++;
}

// FUNCTION: PDCS 0x100021d0
void *PDCS_driver::Vf028()
{
    return g_1001e308;
}

// FUNCTION: PDCS 0x100021e0
void PDCS_driver::Vf031(int a, int b, int c, int d, int e, int f, int g, int h)
{
}

// FUNCTION: PDCS 0x100021f0
PDCS_object *PDCS_driver::Vf090()
{
    return new PDCS_object;
}
