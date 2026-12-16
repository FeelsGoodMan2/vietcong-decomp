// Script API (SC_*) functions implemented in game.dll.
#include <math.h>
#include <string.h>
#include <logs.h>
#include "gam_player.h"

#define SC_GLOBALS 0x1000

// GLOBAL: GAME 0x1080d5e0
float g_scFloats[SC_GLOBALS];

// GLOBAL: GAME 0x108115e0
char g_scFloatWatch[SC_GLOBALS];

void SC_101627f0(unsigned int id);                  // 0x101627f0

// FUNCTION: GAME 0x101b8c30
void SC_sgf(unsigned int id, float v)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return;
    }
    g_scFloats[id] = v;
    if (g_scFloatWatch[id])
        SC_101627f0(id);
}

// FUNCTION: GAME 0x101b8c80
float SC_ggf(unsigned int id)
{
    if (id >= SC_GLOBALS) {
        COM_message("SC_sgi id out of range: %d", id);
        return 0.0f;
    }
    return g_scFloats[id];
}

// FUNCTION: GAME 0x101b8c70
void SC_WatchGlobalFloat(unsigned int id) { g_scFloatWatch[id] = 1; }

// FUNCTION: GAME 0x101b8cb0
void SC_ZeroMem(void *p, unsigned int size) { memset(p, 0, size); }

// FUNCTION: GAME 0x101b8ff0
float SC_sqrt(float x) { return (float)sqrt(x); }

// FUNCTION: GAME 0x101b9000
float SC_fmod(float a, float b) { return (float)fmod(a, b); }

// FUNCTION: GAME 0x101b9010
float SC_sin(float x) { return (float)sin(x); }

// FUNCTION: GAME 0x101b9020
float SC_cos(float x) { return (float)cos(x); }

// FUNCTION: GAME 0x101b9030
float SC_atan2(float y, float x) { return (float)atan2(y, x); }

// FUNCTION: GAME 0x101b9080
s_GAM_PL_10c *SC_GetCurPl10c()
{
    if (!g_curPlayer)
        return NULL;
    return g_curPlayer->m_10c;
}

// FUNCTION: GAME 0x101b90a0
void SC_Set1077812c(int v) { g_10778120.m_0c = v; }

// FUNCTION: GAME 0x101b9270
int SC_101b9270(int a) { return g_10803618.Func_101ad300(a, 0, 0, 0); }

// FUNCTION: GAME 0x101b92b0
int SC_101b92b0(int a) { return g_10803618.Func_101ad490(a); }

// FUNCTION: GAME 0x101b9370
int SC_KeyJustPressed(unsigned long key) { return INP_GetKeyJustPressed(key); }

// FUNCTION: GAME 0x101b9380
int SC_Key(unsigned long key) { return INP_GetKey(key); }

// FUNCTION: GAME 0x101b9390
int SC_101b9390() { return g_10777d28.Func_10136670(0); }

// FUNCTION: GAME 0x101b93a0
int SC_101b93a0() { return g_10777d28.Func_101366e0(0); }

// FUNCTION: GAME 0x101b93e0
int SC_101b93e0() { return g_10777d28.Func_10136800(); }

// FUNCTION: GAME 0x101b93f0
int SC_101b93f0() { return g_10777d28.Func_101366b0(); }

void GAM_1011a8b0();                                // 0x1011a8b0
void GAM_1011a8f0();                                // 0x1011a8f0
void GAM_1011a960();                                // 0x1011a960
void GAM_1011a9a0();                                // 0x1011a9a0
void GAM_1011aa00(int a);                            // 0x1011aa00
void GAM_1011aa20(int a);                            // 0x1011aa20
int GAM_101d0ae0(int a);                            // 0x101d0ae0
int SC_101b9400(int a, int b, int c, int d, int e); // 0x101b9400

class c_GAM_1083010c {
public:
    int Func_101c5790(int a);                       // 0x101c5790
};

// GLOBAL: GAME 0x10777350
int g_10777350;
// GLOBAL: GAME 0x10777354
int g_10777354;
// GLOBAL: GAME 0x10777358
int g_10777358;
// GLOBAL: GAME 0x106b451c
int g_106b451c;
// GLOBAL: GAME 0x106ae198
int g_106ae198;
// GLOBAL: GAME 0x1083010c
c_GAM_1083010c *g_1083010c;
// GLOBAL: GAME 0x10213994
char g_10213994[1];

// FUNCTION: GAME 0x101b96f0
void SC_101b96f0() { GAM_1011a8b0(); }

// FUNCTION: GAME 0x101b9700
void SC_101b9700() { GAM_1011a8f0(); }

// FUNCTION: GAME 0x101b9710
void SC_101b9710() { GAM_1011a960(); }

// FUNCTION: GAME 0x101b9720
void SC_101b9720() { GAM_1011a9a0(); }

// FUNCTION: GAME 0x101b9730
void SC_Set10777350(int v) { g_10777350 = v; }

// FUNCTION: GAME 0x101b9740
void SC_Set10777358(int v) { g_10777358 = v; }

// FUNCTION: GAME 0x101b9750
void SC_Set10777354(int v) { g_10777354 = v; }

// FUNCTION: GAME 0x101b9760
void SC_101b9760(int a) { GAM_1011aa00(a); }

// FUNCTION: GAME 0x101b9770
void SC_101b9770(int a) { GAM_1011aa20(a); }

// FUNCTION: GAME 0x101b9780
void SC_Set106b451c(int v) { g_106b451c = v; }

// FUNCTION: GAME 0x101b9820
void SC_Set106ae198(int v) { g_106ae198 = v; }

// FUNCTION: GAME 0x101b9850
int SC_101b9850(int a) { return g_1083010c->Func_101c5790(a); }

// FUNCTION: GAME 0x101b9870
int SC_101b9870(int a) { return GAM_101d0ae0(a); }

// FUNCTION: GAME 0x101b9c40
char *SC_101b9c40() { return g_10213994; }

// FUNCTION: GAME 0x101b9c50
unsigned short *SC_Txt(unsigned long id) { return WTXT_Get(id); }

struct s_SC_9fd0 {
    unsigned char _00[0x28];
    int m_28;                       // +0x28
};

// FUNCTION: GAME 0x101b9fd0
int *SC_101b9fd0(s_SC_9fd0 *p)
{
    if (!p)
        return NULL;
    return &p->m_28;
}

// FUNCTION: GAME 0x101b9290
int SC_101b9290(int a, int b, int c, int d) { return g_10803618.Func_101ad300(a, b, c, d); }

// FUNCTION: GAME 0x101b9500
int SC_101b9500(int a, int b, int c, int d) { return SC_101b9400(a, b, c, d, 0); }
