// Swarm 69, part 6: command (comco) HUD menus.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
__declspec(dllimport) void COM_message(char *fmt, ...);
extern HANDLE g_1077774c;

class c_GAM_player {
public:
    void GetGroupMembers(c_GAM_player **out, unsigned int *count, int excludeSelf); // 0x1017b720
    unsigned short *GetName();                      // 0x101814f0
    int _00[2];
    unsigned int m_8;
    int m_c;
    int m_10;
};
struct s_GAM_ent920 {
    int _00[16];
    unsigned int m_40;
    int _44[0x1c2];
    int m_74c;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
};
extern float g_106adef0[10][10];
class c_HUD_MenuS {
public:
    int Open(int id, unsigned int cap);             // 0x10117360
    int AddItem(int a, unsigned short *t, int b, int c, int d); // 0x10117420
    void Close()
    {
        if (m_14) {
            HeapFree(g_1077774c, 0, m_14);
            m_14 = 0;
        }
        m_10 = 0;
        m_4 = 0;
        m_0 = 0;
    }
    __forceinline void SetTitle(unsigned short *t)
    {
        m_20 = 0;
        m_a8 = 0;
        m_a4 = 0;
        if (wcslen(t) < 0x3f)
            wcscpy(m_24, t);
        else
            wcscpy(m_24, UNI_AnsiToUniBuf("Title too long...", 0));
    }
    int m_0, m_4, m_8, m_c, m_10;
    void *m_14;
    int m_18, m_1c, m_20;
    unsigned short m_24[0x40];
    int m_a4, m_a8;
    int _ac;
    int m_b0, m_b4;
};
extern c_HUD_MenuS g_1071dad0;
struct s_GAM_quick12 { int m_id, m_4, m_8, m_c, m_10; };
extern s_GAM_quick12 g_107969d8[2][7][7];
extern int g_107942f8[2][7];
extern c_GAM_player *g_1080d458;
extern c_GAM_player *g_10723420;
extern int g_10777330;

// FUNCTION: GAME 0x10117b30
void GAM_10117b30(int type, int v)
{
    int side, group;
    c_GAM_player *p;
    s_GAM_ent920 *grp;
    if (v) {
        side = g_1080d458->m_8;
        group = g_1080d458->m_c;
    }
    else {
        side = 0;
        group = 0;
    }
    if (!g_1071dad0.Open(type, 10))
        return;
    g_1071dad0.m_b0 = side;
    g_1071dad0.m_b4 = group;
    switch (type) {
    default:
        if ((unsigned int)type >= 11 && (unsigned int)type <= 17) {
            unsigned int s = ((c_GAM_player *)v)->m_8;
            if (1 < s) {
                COM_message("GAM_HUD_Menu_Init:pl->GetSide() >1");
                return;
            }
            g_1071dad0.SetTitle(WTXT_Get(g_107942f8[s][type - 11]));
            for (unsigned int i = 0; i < 7; i++) {
                if (g_107969d8[s][type - 11][i].m_id)
                    g_1071dad0.AddItem(type * 10 + i, WTXT_Get(g_107969d8[s][type - 11][i].m_id), i + 2, 0, 0);
            }
        }
        break;
    case 10:
        {
            if (g_10777330) {
                g_1071dad0.Close();
                return;
            }
            unsigned int s = ((c_GAM_player *)v)->m_8;
            if (s > 1) {
                COM_message("GAM_HUD_Menu_Init:pl->GetSide() >1");
                return;
            }
            g_1071dad0.SetTitle(WTXT_Get(0x7d0));
            for (unsigned int i = 0; i < 7; i++) {
                if (g_107942f8[s][i])
                    g_1071dad0.AddItem(0x64 + i, WTXT_Get(g_107942f8[s][i]), i + 2, 0, 0);
            }
            break;
        }
    case 5:
        {
            if (g_10777330) {
                g_1071dad0.Close();
                break;
            }
            g_1071dad0.SetTitle(WTXT_Get(0x7d0));
            grp = ((c_GAM_teamTab *)&g_106adef0)->Func_100c5e00();
            if (!grp)
                break;
            if (grp->m_40 > 0) {
                g_1071dad0.AddItem(0x34, WTXT_Get(0x7d1), 2, 0, 0);
                g_1071dad0.AddItem(0x32, WTXT_Get(0x7d2), 3, 0, 0);
                g_1071dad0.AddItem(0x35, WTXT_Get(0x7d3), 4, 0, 0);
                g_1071dad0.AddItem(0x33, WTXT_Get(0x7d4), 5, 0, 0);
            }
            else
                g_1071dad0.AddItem(0x35, WTXT_Get(0x7d3), 4, 0, 0);
            g_1071dad0.AddItem(0x36, WTXT_Get(0x7d5), 6, 0, 0);
            g_1071dad0.AddItem(0x37, WTXT_Get(0x7d6), 7, 0, 0);
            if (g_1080d458) {
                if (grp->m_74c)
                    g_1071dad0.AddItem(0x38, WTXT_Get(0x7d8), 8, 0, 0);
                else
                    g_1071dad0.AddItem(0x38, WTXT_Get(0x7d7), 8, 0, 0);
            }
            break;
        }
    case 4:
        g_1071dad0.SetTitle(WTXT_Get(0x7d0));
        g_1071dad0.AddItem(0, WTXT_Get(0x7d1), 0xb, 0, 0);
        c_GAM_player *list[32];
        unsigned int count = 32;
        ((c_GAM_player *)v)->GetGroupMembers(list, &count, 1);
        for (unsigned int i = 0; i < count; i++) {
            p = list[i];
            unsigned short text[256];
            int w = p->m_10 + 0xa8c;
            swprintf(text, UNI_AnsiToUniBuf("%s [ %s ]", 0), p->GetName(), WTXT_Get(w));
            int col = 1;
            if (g_10723420 == p)
                col = 3;
            g_1071dad0.AddItem(i + 1, text, p->m_10 + 1, col, (int)p);
        }
        break;
    }
}
