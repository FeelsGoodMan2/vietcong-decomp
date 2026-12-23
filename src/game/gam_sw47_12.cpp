// Swarm 47: main menu creation.
#include <windows.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
void GAM_100e6980(char *name);                      // 0x100e6980

extern int g_1071babc;
extern class c_GUI_wnd14 *g_1071bb28;

class c_GAM_1071bbe8 {
public:
    c_GAM_1071bbe8(int *action, int a);             // 0x100e6a40
    int LoadFile(char *name);                       // 0x100e6d50
    void SetParents(int a, class c_GUI_wnd14 *b)
    {
        m_08 = a;
        m_0c = b;
    }

    int m_00, m_04, m_08;
    class c_GUI_wnd14 *m_0c;        // +0x0c
    int _10[51];
};

extern c_GAM_1071bbe8 *g_1071bbe8;

// FUNCTION: GAME 0x100eabc0
void GAM_100eabc0(int *action, int a)
{
    GAM_100e6980("G\\Textures\\GUI\\menu_middle.tga");
    c_GAM_1071bbe8 *m = new c_GAM_1071bbe8(action, a);
    g_1071bbe8 = m;
    m->SetParents(g_1071babc, g_1071bb28);
    switch (*action) {
    case 1:
        g_1071bbe8->LoadFile("INI\\Menu\\menu.txt");
        break;
    case 2:
        g_1071bbe8->LoadFile("INI\\Menu\\menug.txt");
        *action = 1;
        break;
    default:
        COM_message("COM_GUI_Init(): unknown action!");
        *action = 1;
        break;
    }
}
