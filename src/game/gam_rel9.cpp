// Mixed functions, part 9: radio script message, colour picking, list tick, tree node selection.
#include <windows.h>
#include <string.h>

extern HANDLE g_heap;
extern int g_1020da7c;
extern int g_106ad4b8;
// GLOBAL: GAME 0x106ad4bc
float g_106ad4bc;
// GLOBAL: GAME 0x106ad4c0
float g_106ad4c0;
// GLOBAL: GAME 0x106ab774
int g_106ab774;

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int s, ...);
__declspec(dllimport) char *SCR_GetExecError(int s);
__declspec(dllimport) void COM_message(char *fmt, ...);
void GAM_1011a850();                                // 0x1011a850

class c_GAM_radioDst {
public:
    void Func_101a38c0();                           // 0x101a38c0
};
struct s_GAM_radioPl {
    int _00[0x19e];
    c_GAM_radioDst *m_678;
};
struct s_GAM_levMsg {
    int m_00;
    int m_04;
    int _08[2];
    float m_10;
    float m_14;
    int _18[3];
};
class c_GAM_LevelScript {
public:
    void RadioUsed();                               // 0x100cdde0
    int m_00;
    s_GAM_radioPl *m_04;
    int _08;
    int m_0c;
    int m_10;
};

// FUNCTION: GAME 0x100cdde0
void c_GAM_LevelScript::RadioUsed()
{
    if (g_1020da7c != 2)
        return;
    if (m_0c == -1) {
        m_0c = 0;
        GAM_1011a850();
        return;
    }
    m_10 = 1;
    if (g_106ad4b8) {
        s_GAM_levMsg m;
        m.m_10 = g_106ad4c0 - g_106ad4bc;
        m.m_00 = 1;
        m.m_04 = m_0c;
        m.m_14 = g_106ad4c0;
        COM_EXCP_SetProc(0, 0x9fbe0);
        COM_EXCP_SetProc(7, 0x9fbe0);
        void *r = SCR_ExecScript(g_106ad4b8, &m);
        COM_EXCP_SetProc(0, 0x9fbe1);
        COM_EXCP_SetProc(7, 0x9fbe1);
        if (!r)
            COM_message("c_GAM_LevelScript::RadioUsed: %s", SCR_GetExecError(g_106ad4b8));
        g_106ad4bc = g_106ad4c0 = m.m_14;
    }
    if (m_00 == 1 && m_04->m_678)
        m_04->m_678->Func_101a38c0();
}

extern "C" BOOL __stdcall GAM_ChooseColor(CHOOSECOLORA *c); // 0x101d526c

// FUNCTION: GAME 0x100741e0
void GAM_DlgPickColor(HWND h, int idR, int idG, int idB)
{
    BOOL ok;
    CHOOSECOLORA cc;
    COLORREF cust[16];
    for (int i = 0; i < 16; i++)
        cust[i] = 0xffffff;
    int r = GetDlgItemInt(h, idR, &ok, FALSE) & 0xff;
    int g = GetDlgItemInt(h, idG, &ok, FALSE) & 0xff;
    int b = GetDlgItemInt(h, idB, &ok, FALSE) & 0xff;
    unsigned int col = (((b << 8) + g) << 8) + r;
    memset(&cc, 0, sizeof(cc));
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = h;
    cc.rgbResult = col;
    cc.lpCustColors = cust;
    cc.Flags = CC_RGBINIT | CC_FULLOPEN;
    if (GAM_ChooseColor(&cc) && col != cc.rgbResult) {
        r = cc.rgbResult & 0xff;
        g = (cc.rgbResult >> 8) & 0xff;
        b = (cc.rgbResult >> 16) & 0xff;
        SetDlgItemInt(h, idR, r, TRUE);
        SetDlgItemInt(h, idG, g, TRUE);
        SetDlgItemInt(h, idB, b, TRUE);
    }
}

__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float t);
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

struct c_GAM_ptrList9 {
    int RemoveAt(unsigned int i)
    {
        if (i >= m_num)
            return 0;
        if (m_arr[i])
            delete m_arr[i];
        if (i < m_num) {
            GAM_CopyMem(&m_arr[i], &m_arr[i + 1], (m_num - i) * 4);
            m_num--;
            GAM_ZeroMem(&m_arr[m_num], 4);
        }
        return 1;
    }
    int **m_arr;
    int m_max;
    unsigned int m_num;
};
class c_GAM_sndWnd9 {
public:
    void RemoveByMask(int mask);                    // 0x1001b530
    int RemoveAt(unsigned int i);                   // 0x1001b5c0
    int _00[0x4a];
    int m_128;
    int _12c[3];
    c_GAM_ptrList9 m_138;
};
struct s_GAM_sndWndData {
    int _00[0x3e];
    c_GAM_sndWnd9 *m_f8;
};

// FUNCTION: GAME 0x1001e380
void GAM_ListTick(s_GAM_sndWndData *d, int mask)
{
    int i;
    c_GAM_sndWnd9 *w = d->m_f8;
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    w->RemoveByMask(mask);
    if (mask & 0x100 && w->m_128)
        for (i = w->m_128 - 1; i >= 0; i--)
            w->RemoveAt(i);
    if (mask & 0x200 && w->m_138.m_num)
        for (i = w->m_138.m_num - 1; i >= 0; i--)
            w->m_138.RemoveAt(i);
}

class c_REN_Bbox;
class c_POS;
struct s_NOD {
    int _00;
    c_POS *m_04;
    int _08[20];
    unsigned int m_58;
    int _5c[8];
    int m_7c;
};
struct s_GAM_tnode;
__declspec(dllimport) s_NOD *COM_BES_GetLodDummyLOD(s_NOD *n);
__declspec(dllimport) int REN_Bbox_IsIn2DRect(c_REN_Bbox *b, c_POS *p, int x, int y, int x2, int y2);
int GAM_100430b0(s_GAM_tnode *n);                   // 0x100430b0

struct s_GAM_selEnt {
    s_NOD *m_node;
    int m_04;
};
struct s_GAM_selRect {
    int _00;
    int m_x, m_y, m_x2, m_y2;
};
struct s_GAM_selList {
    void Add(s_NOD *&n)
    {
        if (m_num == m_max) {
            s_GAM_selEnt *p = (s_GAM_selEnt *)HeapAlloc(g_heap, 0, (m_max + 50) * sizeof(s_GAM_selEnt));
            if (m_arr) {
                memcpy(p, m_arr, m_max * sizeof(s_GAM_selEnt));
                if (m_arr) {
                    HeapFree(g_heap, 0, m_arr);
                    m_arr = 0;
                }
            }
            m_arr = p;
            m_max += 50;
        }
        m_arr[m_num].m_node = n;
        m_arr[m_num].m_04 = 0;
        m_num++;
    }
    s_GAM_selRect *m_rect;
    unsigned int m_num;
    unsigned int m_max;
    s_GAM_selEnt *m_arr;
    s_NOD *m_10;
};
void GAM_10043330(s_NOD *n, s_GAM_selList *l);      // 0x10043330

class c_GAM_selObj {
public:
    void Visit(s_GAM_selList *l);                   // 0x100434a0
    int _00;
    c_REN_Bbox *m_04;
    s_NOD *m_08;
};

// FUNCTION: GAME 0x100434a0
void c_GAM_selObj::Visit(s_GAM_selList *l)
{
    if (m_08->m_58 & 0x200)
        return;
    if (!g_106ab774) {
        if (GAM_100430b0((s_GAM_tnode *)m_08))
            return;
        if (m_08->m_7c == 0x12 && !COM_BES_GetLodDummyLOD(m_08))
            return;
        if (!REN_Bbox_IsIn2DRect(m_04, m_08->m_04, l->m_rect->m_x, l->m_rect->m_y, l->m_rect->m_x2, l->m_rect->m_y2))
            return;
        l->Add(l->m_10);
    } else
        GAM_10043330(m_08, l);
}
