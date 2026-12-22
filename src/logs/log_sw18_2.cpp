// logs.dll: window position defaults.
#include <windows.h>

struct s_COM_WPOS {
    RECT m_rc[7];               // +0x00
    unsigned long m_vis[7];     // +0x70
};
extern s_COM_WPOS g_110cb9f8;

// FUNCTION: LOGS 0x10138ad0
void LOG_10138ad0()
{
    GetSystemMetrics(0);
    unsigned int h = GetSystemMetrics(1);
    g_110cb9f8.m_rc[3].left = 1;
    g_110cb9f8.m_rc[3].right = 0xe9;
    g_110cb9f8.m_rc[3].top = 1;
    unsigned int max = 0x321;
    if (h < max)
        max = h;
    g_110cb9f8.m_rc[3].bottom = max;
    g_110cb9f8.m_rc[4].left = 0xeb;
    g_110cb9f8.m_rc[4].right = 0x14f;
    g_110cb9f8.m_rc[4].top = 1;
    g_110cb9f8.m_rc[4].bottom = 0x65;
    g_110cb9f8.m_rc[1].left = 0;
    g_110cb9f8.m_rc[1].top = 0;
}
