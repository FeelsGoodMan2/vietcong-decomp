// Group 5 (TODO_2): 15 tiny exported functions (6 B - 37 B).
#include <windows.h>

__declspec(dllimport) int COM_REG_GetDword(char *name, unsigned long *out, unsigned long def);

class c_ED_undo {
public:
    void Undo();                                    // 0x10062d70
    void Redo();                                    // 0x10064320
    unsigned int m_flags;
    unsigned int _04;
    unsigned __int64 m_saveSum;
};

class c_ED_ent_list {
public:
    void HideSelected();                            // 0x10046a20
};

struct s_CAM_pos3 {
    int x, y, z;
};

extern unsigned int g_1022fc98;
extern HWND g_106a1e84;
extern c_ED_undo g_1054eee8;
extern c_ED_ent_list g_1022fc70;
extern int g_106aa318;
extern int g_1022cbd0;
extern int g_1022cbd4;
extern int g_1022cbd8;
extern int g_107774bc;
extern unsigned long g_10778fa4;
extern s_CAM_pos3 g_10778178;
extern int g_107781bc;
extern int g_10777648;
extern HWND g_106ab764;
extern int g_101fc3d4;
extern unsigned int g_106ab768;

unsigned __int64 ED_LightSum();                     // 0x10059360
void ED_ChangeMode(unsigned long mode, int update); // 0x1004e910

// FUNCTION: GAME 0x10080f10
unsigned long GAM_ED_GetNumEntities()
{
    return g_1022fc98;
}

// FUNCTION: GAME 0x1005fe10
HWND ED_GetDialogHwnd()
{
    return g_106a1e84;
}

// FUNCTION: GAME 0x10066460
void ED_Undo()
{
    g_1054eee8.Undo();
}

// FUNCTION: GAME 0x10066470
void ED_Redo()
{
    g_1054eee8.Redo();
}

// FUNCTION: GAME 0x1007b3f0
void ED_HideSelected()
{
    g_1022fc70.HideSelected();
}

// FUNCTION: GAME 0x100896a0
void ED_SceneProps_SetShmOnGrow(int v)
{
    g_106aa318 = v;
}

// FUNCTION: GAME 0x10067e60
void ED_HIDEWIN_CreateNextTime()
{
    g_1022cbd4 = 1;
}

// FUNCTION: GAME 0x10139ad0
void GAM_ProfileSounds()
{
    g_107774bc = !g_107774bc;
}

// FUNCTION: GAME 0x10066c10
void ED_LISTWIN_CreateNextTime(int v)
{
    g_1022cbd0 = 1;
    g_1022cbd8 = v;
}

// FUNCTION: GAME 0x100a0b00
void GAM_ED_ReadProps()
{
    COM_REG_GetDword("PTE_ED_PROP_BKCOLOR", &g_10778fa4, 0);
}

// FUNCTION: GAME 0x100a0c10
unsigned long GAM_ED_GetSaveLoadOptions()
{
    unsigned long v;
    COM_REG_GetDword("PTE_ED_PROP_SAVELOAD_OPT", &v, 0);
    return v;
}

// FUNCTION: GAME 0x10138400
void GAM_ResetCamera()
{
    g_10778178.x = 0;
    g_10778178.y = 0;
    g_10778178.z = 0;
    g_107781bc = 0;
    g_10777648 = 0;
}

// FUNCTION: GAME 0x100935f0
void GAM_ED_UpdateClientRectChangeMessage(unsigned int msg, unsigned int wp, long lp)
{
    if (g_106ab764)
        SendMessageA(g_106ab764, msg, wp, lp);
}

// FUNCTION: GAME 0x10066be0
int ED_SCN_ChangedFromSave()
{
    if (ED_LightSum() != g_1054eee8.m_saveSum)
        return 1;
    return g_1054eee8.m_flags & 2;
}

// FUNCTION: GAME 0x1009c1c0
void ED_SHOWHIDE_NiceCursors(unsigned long a)
{
    g_101fc3d4 = g_101fc3d4 != 1;
    ED_ChangeMode(g_106ab768, 0);
}
