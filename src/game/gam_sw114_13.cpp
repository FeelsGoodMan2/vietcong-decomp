// Message handler of the GUI root.
#include <windows.h>

struct s_GUI_hover {
    RECT m_0;
    s_GUI_hover *m_10;
};
class c_GAM_node {
public:
    void Func_10001cd0();                           // 0x10001cd0
    void Func_10001d00();                           // 0x10001d00
    void Func_10002900();                           // 0x10002900
};
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
int GAM_10023af0(int a, int b, int c, int d);       // 0x10023af0
int GAM_PtInRect(const int *r, int x, int y);       // 0x10004a60
int GAM_ClipRect(RECT *d, const RECT *c);           // 0x10004a90
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
unsigned int GUI_GetKeyMask();                      // 0x10012340
unsigned int __stdcall GUI_TranslateKey(unsigned int k, int lp); // 0x10011890
extern HANDLE g_1077774c;

struct s_GUI_paint {
    int m_0;
    RECT *m_4, *m_8;
};
class c_GUI_root {
public:
    int Broadcast(int a, int b, int c, int flags);  // 0x10002550
    void OnMouse(int type, int x, int y, int d);    // 0x10010ac0
    unsigned int MapKey(unsigned int vk, long lp);  // 0x10011890
    int Message(int msg, int p2, int p3);

    int _00[3];
    RECT m_c;                       // +0xc
    int m_1c;
    int _20[0x37];
    int m_fc;
    int m_100;
    int _104[4];
    int m_114;                      // mouse capture
    c_GAM_node *m_118;
    c_GAM_node *m_11c;              // mouse over
    s_GUI_hover *m_120;
    int _124;
    int m_128;
    int m_12c;
};

// STUB: GAME 0x10011300 switch block layout and registers, logic complete
int c_GUI_root::Message(int msg, int p2, int p3)
{
    int res = 0;
    switch (msg) {
    case 35:
        GAM_10023af0(m_128, p2, 0, -1);
        break;
    case 33: {
        RECT a = *(RECT *)p3;
        RECT b = m_c;
        if (!GAM_ClipRect(&a, &b))
            return 0;
        s_GUI_paint s;
        s.m_0 = m_1c;
        s.m_4 = &a;
        s.m_8 = &a;
        Broadcast(0x28, (int)&s, (int)&b, 6);
        break;
    }
    case 32:
        return 0;
    case 41: {
        s_GUI_hover *e = m_120;
        s_GUI_hover *prev = 0;
        int *r = (int *)p3;
        p2 = 1;
        while (e) {
            if (!p2)
                return res;
            if (GAM_PtInRect((const int *)e, r[0], r[1]) &&
                GAM_PtInRect((const int *)e, r[2] - 1, r[3] - 1))
                p2 = 0;
            prev = e;
            e = e->m_10;
        }
        if (!p2)
            return res;
        s_GUI_hover *n = (s_GUI_hover *)HeapAlloc(g_1077774c, 0, sizeof(s_GUI_hover));
        GAM_ZeroMem(n, sizeof(s_GUI_hover));
        n->m_0 = *(RECT *)r;
        if (prev)
            prev->m_10 = n;
        else
            m_120 = n;
        break;
    }
    case 12:
        m_114 = p2;
        break;
    case 13:
        if (m_114 != p2) {
            LG(3, "GUI_M_RELEASEMOUSECAPTURE: mouse was not captured");
        } else {
            int x = m_fc - 1;
            m_114 = 0;
            m_fc = x;
            OnMouse(0, x + 1, m_100, 0);
        }
        break;
    case 18:
        if (m_118)
            m_118->Func_10002900();
        m_118 = (c_GAM_node *)p2;
        break;
    case 19:
        if (m_118 == (c_GAM_node *)p2)
            m_118 = 0;
        break;
    case 9:
        if (m_11c)
            m_11c->Func_10001d00();
        m_11c = (c_GAM_node *)p2;
        m_11c->Func_10001cd0();
        break;
    case 10:
        if (m_11c != (c_GAM_node *)p2)
            LG(3, "GUI_M_MOUSE_LEAVE error: other componnent has MOUSEOVER");
        else
            m_11c->Func_10001d00();
        m_11c = 0;
        break;
    case 44:
        return Broadcast(0x2c, p2, p3, 1);
    case 20:
        *(unsigned int *)p2 = MapKey(GUI_GetKeyMask(), 0);
        break;
    case 42: {
        int x = Broadcast(0x2a, p2, p3, 2);
        m_12c = 1;
        return x;
    }
    case 43:
        if (m_12c) {
            Broadcast(0x2b, 0, 0, 2);
            m_12c = 0;
        }
        break;
    case 45:
        *(c_GUI_root **)p2 = this;
        break;
    }
    return res;
}
