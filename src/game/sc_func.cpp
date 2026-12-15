// Script API (SC_*) functions implemented in game.dll.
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
