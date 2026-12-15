// Saving and loading games (GAM_SAV_*), player-list maintenance.
#include <logs.h>
#include "gam_player.h"

// GLOBAL: GAME 0x10777858
int g_gameMode;

// GLOBAL: GAME 0x106adef0
c_GAM_106adef0 g_106adef0;

int GAM_SAV_SelectLoadFile(char *name);             // 0x101b7180
int GAM_SAV_SelectSaveFile(char *name);             // 0x101b7260
int GAM_SAV_Save(char *name, int a);                // 0x101b7660
void GAM_SAV_Load(char *name);                      // 0x101b7e50

// FUNCTION: GAME 0x101b5e30
void GAM_RemovePlayerFromLists(int id)
{
    if (!id)
        return;
    LG(3, "GAM_RemovePlayerFromLists: GAM: %d", id);
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        if (g_plList.m_players[i]->m_678)
            g_plList.m_players[i]->AI_RemovePlayer(id);
    }
    g_106adef0.RemovePlayer(id);
}

// FUNCTION: GAME 0x101b6fd0
void GAM_PTE_EnablePlayersFlashLight()
{
    if (g_curPlayer)
        g_curPlayer->m_c8 |= 0x10000;
    else
        COM_message("Cannot enable FlashLight - player do not exist");
}

// FUNCTION: GAME 0x101b7340
void GAM_SAV_DoSave()
{
    char name[512];
    if (g_gameMode != 2) {
        COM_message("Available in game mode only");
        return;
    }
    name[0] = 0;
    if (GAM_SAV_SelectSaveFile(name)) {
        if (!GAM_SAV_Save(name, 0))
            COM_message("GAM_SAV_DoSave failed");
    }
}

// FUNCTION: GAME 0x101b73b0
void GAM_SAV_DoLoad()
{
    char name[512];
    name[0] = 0;
    if (GAM_SAV_SelectLoadFile(name)) {
        COM_SndExt_ResetPlayers();
        GAM_SAV_Load(name);
    }
}
