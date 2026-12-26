// logs.dll: small functions. Empty initialisers of the startup table, empty atexit functions, one-line exports.
#include <windows.h>
#include <stdlib.h>

// entries of the startup table at 0x10173004
// FUNCTION: LOGS 0x10002480
void LOG_10002480()
{
}

// FUNCTION: LOGS 0x10008300
void LOG_10008300()
{
}

// FUNCTION: LOGS 0x10020830
void LOG_10020830()
{
}

// FUNCTION: LOGS 0x10020840
void LOG_10020840()
{
}

// FUNCTION: LOGS 0x10032d00
void LOG_10032d00()
{
}

// FUNCTION: LOGS 0x10032d10
void LOG_10032d10()
{
}

// FUNCTION: LOGS 0x10032d20
void LOG_10032d20()
{
}

// FUNCTION: LOGS 0x10032d30
void LOG_10032d30()
{
}

// FUNCTION: LOGS 0x10032d40
void LOG_10032d40()
{
}

// FUNCTION: LOGS 0x1003be80
void LOG_1003be80()
{
}

// FUNCTION: LOGS 0x10049b00
void LOG_10049b00()
{
}

// FUNCTION: LOGS 0x1006e390
void LOG_1006e390()
{
}

// FUNCTION: LOGS 0x10092310
void LOG_10092310()
{
}

// FUNCTION: LOGS 0x100aec10
void LOG_100aec10()
{
}

// FUNCTION: LOGS 0x100aec20
void LOG_100aec20()
{
}

// FUNCTION: LOGS 0x100dd570
void LOG_100dd570()
{
}

// FUNCTION: LOGS 0x100dd580
void LOG_100dd580()
{
}

// FUNCTION: LOGS 0x100e3c40
void LOG_100e3c40()
{
}

// FUNCTION: LOGS 0x100e3c50
void LOG_100e3c50()
{
}

// FUNCTION: LOGS 0x100e3c60
void LOG_100e3c60()
{
}

// FUNCTION: LOGS 0x100e3c70
void LOG_100e3c70()
{
}

// FUNCTION: LOGS 0x100e3c80
void LOG_100e3c80()
{
}

// FUNCTION: LOGS 0x100e3c90
void LOG_100e3c90()
{
}

// FUNCTION: LOGS 0x100e3ca0
void LOG_100e3ca0()
{
}

// FUNCTION: LOGS 0x100f9870
void LOG_100f9870()
{
}

// FUNCTION: LOGS 0x100f9880
void LOG_100f9880()
{
}

// FUNCTION: LOGS 0x1010a4f0
void LOG_1010a4f0()
{
}

// FUNCTION: LOGS 0x10131130
void LOG_10131130()
{
}

// empty functions registered with atexit
// FUNCTION: LOGS 0x10027170
void LOG_10027170()
{
}

// FUNCTION: LOGS 0x10033770
void LOG_10033770()
{
}

// FUNCTION: LOGS 0x100391d0
void LOG_100391d0()
{
}

// FUNCTION: LOGS 0x100391e0
void LOG_100391e0()
{
}

// FUNCTION: LOGS 0x100396a0
void LOG_100396a0()
{
}

// FUNCTION: LOGS 0x1003da20
void LOG_1003da20()
{
}

// FUNCTION: LOGS 0x1003e550
void LOG_1003e550()
{
}

// FUNCTION: LOGS 0x100abb00
void LOG_100abb00()
{
}

// FUNCTION: LOGS 0x100b3060
void LOG_100b3060()
{
}

// FUNCTION: LOGS 0x100b6980
void LOG_100b6980()
{
}

// FUNCTION: LOGS 0x100b94f0
void LOG_100b94f0()
{
}

// FUNCTION: LOGS 0x100d1dc0
void LOG_100d1dc0()
{
}

// FUNCTION: LOGS 0x100f96e0
void LOG_100f96e0()
{
}

// FUNCTION: LOGS 0x1010e650
void LOG_1010e650()
{
}

// empty constructor of c_Vector3, emitted out of line by the files that build arrays of vectors
// FUNCTION: LOGS 0x1002e430
#if 0
c_Vector3::c_Vector3() {}
#endif

// FUNCTION: LOGS 0x10138220
void LG(unsigned long level, char *fmt, ...)
{
}

// FUNCTION: LOGS 0x10130f40
int CALC_STAT_WriteInfo(unsigned long id, char *name)
{
    return 0;
}

// FUNCTION: LOGS 0x10130d40
unsigned long LOG_10130d40()
{
    return GetTickCount();
}

// FUNCTION: LOGS 0x1013c270
void COM_EXCP_Release()
{
    SetUnhandledExceptionFilter(0);
}

extern int g_110ce80c;
extern int g_110ce7f4;

// FUNCTION: LOGS 0x1013c3a0
void COM_EXPC_SetGnetVersion(unsigned long v)
{
    g_110ce80c = v;
}

// FUNCTION: LOGS 0x1013cb10
void COM_CSM_Set(int v)
{
    g_110ce7f4 = v;
}

extern short global_precision; // 0x1017f10c
extern int g_10ff34bc;

// FUNCTION: LOGS 0x100eadd0
void LOG_100eadd0()
{
    global_precision = 0x80;
    g_10ff34bc = 0;
}

struct SDB_LIST {
    void *m_0;
    void *m_4;
    void M_1012ee00(); // 0x1012ee00
};
extern SDB_LIST g_1106f940;

// FUNCTION: LOGS 0x1012ef70
void LOG_1012ef70()
{
    g_1106f940.M_1012ee00();
}

// FUNCTION: LOGS 0x1012ef50
void LOG_1012ef50()
{
    g_1106f940.m_0 = 0;
    g_1106f940.m_4 = 0;
    atexit(LOG_1012ef70);
}

// the vector constructor iterator the compiler emits
// FUNCTION: LOGS 0x100027e0
void __stdcall LOG_100027e0(char *p, unsigned int size, int count, void (__fastcall *ctor)(void *))
{
    while (--count >= 0) {
        ctor(p);
        p += size;
    }
}
