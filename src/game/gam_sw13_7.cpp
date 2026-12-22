// GUI desktop window (create, messages), sound player saving, spline point removal.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE0(p) if (p) HeapFree(g_1077774c, 0, p);
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GUI_StrLenA(const char *s);                     // 0x10023340
int GUI_Sprintf(char *out, const char *f, ...);     // 0x10023370
int GUI_StrLenW(const unsigned short *s);           // 0x10023990
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
int GAM_10023a30();                                 // 0x10023a30
LRESULT CALLBACK GAM_WndProc(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x10010200

struct s_GUI_deskDesc {
    DWORD m_style;
    DWORD m_exStyle;
    char *m_class;
    char *m_c;
    unsigned short *m_10;
    LPARAM m_14;
};
class c_GUI_node7 {
public:
    int OnEvent(int a, int b, int c, int flags);    // 0x100022f0
};
class c_GUI_desk7 {
public:
    int Broadcast(int a, int b, int c, int flags);  // 0x10002550
    int OnMouse(int type, int x, int y, int d);     // 0x10010ac0
    int IsTextKey(unsigned int vk);                 // 0x10011710
    unsigned int MapKey(unsigned int vk, long lp);  // 0x10011890
    int AddMods(unsigned int k);                    // 0x10011d40
    LRESULT OnWndMsg(HWND w, UINT msg, WPARAM wp, LPARAM lp);
    int Create(s_GUI_deskDesc *d, int a, int b, int cx, int cy);
    int MouseMsg(int type, LPARAM lp)
    {
        return OnMouse(type, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
    }
    int _00[60];
    HWND m_f0;
    WNDPROC m_f4;
    int m_f8;
    int _fc[2];
    int m_104;
    int m_108;
    int _10c[3];
    c_GUI_node7 *m_118;
    int _11c[2];
    int m_124;
    int _128;
    int m_12c;
    char *m_130;
};

// FUNCTION: GAME 0x10010730
LRESULT c_GUI_desk7::OnWndMsg(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    int res;
    if (m_124)
        return 0;
    switch (msg) {
    case WM_KEYDOWN:
        if (!IsTextKey(wp)) {
            if (m_12c) {
                Broadcast(0x2b, 0, 0, 2);
                m_12c = 0;
            }
            int k = AddMods(MapKey(wp, lp));
            if (m_118)
                m_118->OnEvent(0x10, k, 0, 0x13);
        }
        break;
    case WM_CLOSE:
        goto call;
    case WM_SIZE:
        m_104 = 0;
        m_108 = 0;
        switch (m_f8) {
        case 2:
            RECT r;
            GetWindowRect(m_f0, &r);
            if (r.left == 0) {
                POINT p;
                p.x = 0;
                p.y = 0;
                ScreenToClient(m_f0, &p);
                if (p.x == 0)
                    m_108 = -p.y;
            }
        }
        break;
    case WM_KEYUP: {
        int k = AddMods(MapKey(wp, lp));
        if (m_118)
            m_118->OnEvent(0x11, k, 0, 0x10);
        break;
    }
    case WM_LBUTTONDOWN:
        res = OnMouse(1, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_MOUSEMOVE:
        res = OnMouse(0, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_CHAR:
        if (wp > 0x1f && wp < 0x7f) {
            if (m_12c) {
                Broadcast(0x2b, 0, 0, 2);
                m_12c = 0;
            }
            if (m_118)
                m_118->OnEvent(0x10, LOWORD(wp) | 0x10000, 0, 0x13);
        }
        break;
    case WM_LBUTTONUP:
        res = OnMouse(3, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_LBUTTONDBLCLK:
        res = OnMouse(2, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_MBUTTONDOWN:
        res = OnMouse(6, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_MBUTTONUP:
        res = OnMouse(7, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_RBUTTONDOWN:
        res = OnMouse(4, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case WM_RBUTTONUP:
        res = OnMouse(5, m_104 + (short)LOWORD(lp), m_108 + (short)HIWORD(lp), 0);
        goto mouse;
    case 0x20a: {
        POINT p;
        p.x = (short)LOWORD(lp);
        p.y = (short)HIWORD(lp);
        ScreenToClient(w, &p);
        res = OnMouse(8, m_104 + p.x, m_108 + p.y, (short)HIWORD(wp) / 120);
        goto mouse;
    }
    }
call:
    return CallWindowProcA(m_f4, w, msg, wp, lp);
mouse:
    if (!res)
        goto call;
    return 1;
}

// STUB: GAME 0x10010d20 descriptor pointer in ebx instead of edi, one extra stack slot
int c_GUI_desk7::Create(s_GUI_deskDesc *d, int a, int b, int cx, int cy)
{
    WNDCLASSA wc;
    RECT r;
    DWORD style, ex;
    HINSTANCE inst = GetModuleHandleA(0);
    if (m_130) {
        UnregisterClassA(m_130, inst);
        GFREE(m_130);
        m_130 = 0;
    }
    if (d->m_class) {
        m_130 = (char *)HeapAlloc(g_1077774c, 0, GUI_StrLenA(d->m_class) + 1);
        GAM_StrCpy(m_130, d->m_class);
    } else {
        m_130 = (char *)HeapAlloc(g_1077774c, 0, 0x20);
        GUI_Sprintf(m_130, "Class_%x", GAM_10023a30());
    }
    int sx = GetSystemMetrics(SM_CXSCREEN);
    int sy = GetSystemMetrics(SM_CYSCREEN);
    if (d) {
        ex = d->m_exStyle;
        style = d->m_style;
    } else {
        style = 0xca0000;
        ex = 0;
    }
    wc.style = 0xb;
    wc.lpszClassName = m_130;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.lpszMenuName = 0;
    wc.hCursor = LoadCursorA(0, IDC_ARROW);
    wc.hIcon = 0;
    wc.hInstance = inst;
    wc.hbrBackground = 0;
    wc.lpfnWndProc = GAM_WndProc;
    if (!RegisterClassA(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return 4;
    m_f0 = CreateWindowExA(ex, m_130, 0, style, (sx - cx) / 2, (sy - cy) / 2, cx, cy, 0, 0, inst, 0);
    if (!m_f0) {
        UnregisterClassA(m_130, inst);
        return 4;
    }
    if (d) {
        if (d->m_10) {
            if (!SetWindowTextW(m_f0, d->m_10)) {
                char *s = (char *)HeapAlloc(g_1077774c, 0, GUI_StrLenW(d->m_10) + 1);
                GAM_WcsToStr(s, d->m_10);
                SetWindowTextA(m_f0, d->m_c);
                GFREE0(s);
            }
        } else {
            unsigned short *s = (unsigned short *)HeapAlloc(g_1077774c, 0, GUI_StrLenA(d->m_c) * 2 + 2);
            GAM_StrToWcs(s, d->m_c);
            if (!SetWindowTextW(m_f0, s))
                SetWindowTextA(m_f0, d->m_c);
            GFREE0(s);
        }
    } else if (!SetWindowTextW(m_f0, L"ZBL's GUI desktop"))
        SetWindowTextA(m_f0, "ZBL's GUI desktop");
    GetClientRect(m_f0, &r);
    int w = r.right - r.left;
    int h = r.bottom - r.top;
    if (w != cx || h != cy) {
        h = cy * 2 - h;
        w = cx * 2 - w;
        SetWindowPos(m_f0, 0, (sx - w) / 2, (sy - h) / 2, w, h, 0);
    }
    SetWindowLongA(m_f0, GWL_USERDATA, (LONG)this);
    EnableWindow(m_f0, 1);
    ShowWindow(m_f0, SW_SHOWNA);
    if (d && d->m_14) {
        SendMessageA(m_f0, WM_SETICON, 0, d->m_14);
        SendMessageA(m_f0, WM_SETICON, 1, d->m_14);
    }
    return 0;
}

struct s_NOD {
    s_NOD *m_0;
    int _04[19];
    int m_50, m_54;
    unsigned int m_58;
    int _5c[15];
    int m_98;
};
struct s_SPO_node { void *m_0; s_SPO_node *m_4; };
struct s_SPO_owner { int _00[15]; s_SPO_node *m_3c; };
struct s_ED_pair { int a, b; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) s_NOD *COM_SPO_GetSPOSectorNOD(void *p);
int ED_NodIndex(s_NOD *p);                          // 0x1004a260
extern char *g_1022fc68;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
inline void WBufAppendI(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}
inline void WBufBeginI(int t)
{
    int tag = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    WBufAppendI(&tag, 4);
    GAM_WBuf_Append(&tag, 4);
}
inline void WBufEndI(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}
inline int ED_NodId(s_NOD *n)
{
    if (n->m_58 & 8)
        return n->m_98;
    if (n->m_0)
        return ED_NodIndex(n->m_0);
    return -1;
}

// FUNCTION: GAME 0x1007c770
void ED_SCN2_SaveSectors(s_SPO_owner *s, FILE *f)
{
    s_SPO_node *p;
    WBufBeginI(0xe);
    int n = 0;
    for (p = s->m_3c; p; p = p->m_4)
        n++;
    WBufAppendI(&n, 4);
    for (p = s->m_3c; p; p = p->m_4) {
        s_NOD *e = COM_SPO_GetSPOSectorNOD(p->m_0);
        int id = ED_NodId(e);
        WBufAppendI(&id, 4);
        WBufAppendI(&e->m_50, 8);
    }
    WBufEndI(f);
}

struct c_Vector3 {
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_OpDelete(void *p);                         // 0x101d5272
class c_SPL_seg {
public:
    void Clear();                                   // 0x10020480
    c_Vector3 m_p0;
    c_Vector3 m_t0;
    c_Vector3 m_p1;
    c_Vector3 m_t1;
    int m_30;
    int m_34;
    void *m_38;
    float m_3c;
    void ClearI()
    {
        m_p0 = c_Vector3(0, 0, 0);
        m_t0 = c_Vector3(0, 0, 0);
        m_p1 = c_Vector3(0, 0, 0);
        m_t1 = c_Vector3(0, 0, 0);
        m_30 = 0;
        m_34 = 0;
        if (m_38) {
            operator delete(m_38);
            m_38 = 0;
        }
        m_3c = 1.0f;
    }
};
class c_SPL_segArr {
public:
    c_SPL_seg **m_0;
    int _4;
    unsigned int m_n;
    void DelAt(unsigned int i)
    {
        if (i < m_n) {
            GAM_CopyMem(&m_0[i], &m_0[i + 1], (m_n - i) * 4);
            m_n--;
            GAM_ZeroMem(&m_0[m_n], 4);
        }
    }
};
class c_SPL_path7 {
public:
    unsigned int m_num;
    c_SPL_segArr m_seg;
    int Remove(unsigned int i);
};

#define SPL_DROP(k, F) { c_SPL_seg *s = m_seg.m_0[k]; if (s) { s->F(); operator delete(s); } m_seg.DelAt(k); }
// FUNCTION: GAME 0x100217e0
int c_SPL_path7::Remove(unsigned int i)
{
    if (i >= m_num)
        return 0;
    switch (m_num) {
    case 1:
        SPL_DROP(0, Clear)
        break;
    case 2:
        if (i == 0) {
            m_seg.m_0[0]->m_p0 = m_seg.m_0[0]->m_p1;
            m_seg.m_0[0]->m_t0 = m_seg.m_0[0]->m_t1;
            m_seg.m_0[0]->m_30 = 0;
        }
        break;
    default:
        if (i == 1) {
            m_seg.m_0[0]->m_p1 = m_seg.m_0[1]->m_p1;
            m_seg.m_0[0]->m_t1 = m_seg.m_0[1]->m_t1;
            m_seg.m_0[0]->m_30 = 0;
            SPL_DROP(1, Clear)
        } else if (i == 0) {
            SPL_DROP(0, Clear)
        } else if (i == m_num - 1) {
            SPL_DROP(i - 1, Clear)
        } else {
            m_seg.m_0[i]->m_p0 = m_seg.m_0[i - 1]->m_p0;
            m_seg.m_0[i]->m_t0 = m_seg.m_0[i - 1]->m_t0;
            m_seg.m_0[i]->m_30 = 0;
            m_seg.m_0[i - 2]->m_p1 = m_seg.m_0[i]->m_p0;
            m_seg.m_0[i - 2]->m_t1 = m_seg.m_0[i]->m_t0;
            m_seg.m_0[i - 2]->m_30 = 0;
            SPL_DROP(i - 1, ClearI)
        }
        break;
    }
    m_num--;
    return 1;
}
