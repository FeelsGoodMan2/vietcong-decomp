// GUI controls: page ranges, scroll bar, spin control, edit box and window procedure.
#include <windows.h>
#include <stdlib.h>

struct s_GUI_tri { int a, b; unsigned int c; };
class c_GUI_triArr {
public:
    int Resize(unsigned int n, int keep);           // 0x1001ef80
    int ResizeI(unsigned int n, int keep)
    {
        s_GUI_tri *p;
        if (n == m_cap) {
            if (!keep)
                m_num = 0;
            return 1;
        }
        if (n) {
            p = (s_GUI_tri *)operator new((n + 1) * sizeof(s_GUI_tri));
            if (!p)
                return 0;
            if (keep) {
                int c = n < m_cap ? n : m_cap;
                for (int i = 0; i < c; i++)
                    p[i] = m_data[i];
                if (m_num > n)
                    m_num = n;
            } else
                m_num = 0;
        } else
            p = 0;
        delete m_data;
        m_cap = n;
        m_data = p;
        return 1;
    }
    int Push(const s_GUI_tri &t)
    {
        if (m_num >= m_cap && !Resize(m_cap + 0x40, 1))
            return 0;
        m_data[m_num] = t;
        m_num++;
        return 1;
    }
    int PushI(const s_GUI_tri &t)
    {
        if (m_num >= m_cap && !ResizeI(m_cap + 0x40, 1))
            return 0;
        m_data[m_num] = t;
        m_num++;
        return 1;
    }
    s_GUI_tri *m_data;
    unsigned int m_cap;
    unsigned int m_num;
};
struct s_GUI_rcEl { int m_00, m_04, m_08, m_0c; };
class c_GUI_upView {
public:
    unsigned int CountPages();                      // 0x1001d100
    void ClearRanges();                             // 0x1001cd50
    int Layout(s_GUI_tri *a, s_GUI_tri *b, RECT *r); // 0x1001cdc0
    int SetPage(float page, int force);
    int _00[0x40];
    c_GUI_triArr m_100;
    float m_10c;
    int _110[0xa];
    s_GUI_rcEl **m_138;
    int _13c;
    unsigned int m_140;
};

// FUNCTION: GAME 0x1001c9e0
int c_GUI_upView::SetPage(float page, int force)
{
    if (page == m_10c && !force) {
        float v;
        v = page;
        float w = v;
        float wb = w;
        float vb = v;
        return 1;
    }
    s_GUI_tri a, b;
    a.a = 0;
    s_GUI_rcEl e;
    a.b = 0;
    a.c = 0;
    b = a;
    if (CountPages() <= page)
        return 0;
    ClearRanges();
    m_100.m_num = 0;
    for (int i = 0; i < ((unsigned int)page) + 1; i++) {
        for (unsigned int k = 0; k < m_140; k++) {
            b.c = k;
            a = b;
            if (i == ((unsigned int)page))
                m_100.Push(a);
            if (k < m_140) {
                int q = force;
                e = *m_138[k];
            }
            RECT r;
            r.left = e.m_00;
            r.top = e.m_04;
            r.right = e.m_00 + e.m_08;
            r.bottom = e.m_0c + e.m_04;
            Layout(&a, &b, &r);
            if (b.b == -1)
                break;
        }
        if (i == ((unsigned int)page))
            m_100.PushI(b);
        a = b;
    }
    m_10c = page;
    return 1;
}

struct s_GUI_pt { int x, y; };
int GAM_DecodeSigned7(unsigned long v);             // 0x100012b0
int GAM_FtoI(float f);                              // 0x10023d80
int GAM_10023a30();                                 // 0x10023a30

class c_GUI_res {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};
class c_GUI_ctl {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual int IsInside(int x, int y); // +0x28
    int Send(int msg, int a, int b);                // 0x100027c0
    void Redraw();                                  // 0x10003170
    void Press();                                   // 0x10002650
    void Unpress();                                 // 0x10002680
    void SetImg(int i);                             // 0x10002620
    void Func_100028c0();                           // 0x100028c0
    int m_4, m_8, m_c, m_10, m_14, m_18, m_1c;
    c_GUI_res *m_20;
    int _24;
    unsigned int m_28, m_2c;
    int _30[2];
    int m_38, _3c, m_40;
    int _44[0x2c];
};

class c_GUI_scrollBar : public c_GUI_ctl {
public:
    int SetPos(int p);                              // 0x10013aa0
    void OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d);
    void Notify(int a, int b)
    {
        switch (m_12c) {
        case 2:
            Send(b, (int)m_104, 0);
            break;
        case 1:
            Send(a, (int)m_104, 0);
            break;
        }
    }
    void UpdateThumb()
    {
        float r = m_100 - m_fc - m_10c;
        if (r == 0.0f)
            m_124 = 0;
        else {
            float t = (m_104 - m_fc) / r;
            m_124 = GAM_FtoI((m_11c - m_120) * t);
        }
    }
    int _f4[2];
    float m_fc, m_100, m_104, m_108, m_10c, m_110;
    int _114, m_118, m_11c, m_120, m_124, m_128, m_12c, m_130, m_134, m_138;
};

// FUNCTION: GAME 0x10014150
void c_GUI_scrollBar::OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d)
{
    if (msg == 9)
        return;
    if (msg == 8) {
        float old = m_104;
        m_104 = m_104 - GAM_DecodeSigned7(w) * m_108;
        float mx = m_100 - m_10c;
        if (m_104 > mx)
            m_104 = mx;
        if (m_104 < m_fc)
            m_104 = m_fc;
        if (m_104 != old) {
            UpdateThumb();
            Redraw();
            Notify(0x901, 0x401);
        }
        return;
    }
    if (msg == 0xa) {
        if (m_134) {
            m_134 = 0;
            Redraw();
        }
        return;
    }
    if (!m_120)
        return;
    int v;
    if (m_130 & 1)
        v = p->x;
    else
        v = p->y;
    v -= m_118;
    if (msg == 0) {
        if (m_138) {
            if (SetPos(v - m_128)) {
                Redraw();
                Notify(0x902, 0x402);
            }
        } else {
            int old = m_134;
            if (v >= m_124 && v < m_124 + m_120)
                m_134 = 1;
            else
                m_134 = 0;
            if (old != m_134)
                Redraw();
        }
    }
    if (msg == 1 || msg == 2) {
        if (v >= m_124 && v < m_124 + m_120) {
            Press();
            m_138 = 1;
            m_128 = v - m_124;
        } else if (SetPos(v - m_120 / 2)) {
            Redraw();
            Notify(0x901, 0x401);
        }
    }
    if (msg == 3 && m_138) {
        Unpress();
        m_138 = 0;
        SetPos(v - m_128);
        Redraw();
        Notify(0x901, 0x401);
    }
}

class c_GUI_spin : public c_GUI_ctl {
public:
    void OnDrag(s_GUI_pt *p);                       // 0x10015570
    void OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d);
    void SetVal(int v)
    {
        int old = m_10c;
        m_10c = v;
        if (m_10c > m_108)
            m_10c = m_108;
        if (m_10c < m_104)
            m_10c = m_104;
        if (old != m_10c)
            Send(0xa01, m_10c, 0);
    }
    int IsUp(s_GUI_pt *p)
    {
        int r;
        if (m_100 == 1)
            r = p->y <= (m_18 - m_10) / 2;
        if (m_100 == 2 && p->x > (m_14 - m_c) / 2)
            r = 1;
        return r;
    }
    int _f4[3];
    int m_100, m_104, m_108, m_10c, m_110, m_114, m_118, m_11c, m_120, m_124, m_128, m_12c;
};

// STUB: GAME 0x10015120 wheel case operand order, default epilogue placement
void c_GUI_spin::OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d)
{
    switch (msg) {
    case 8:
        SetVal(m_10c + m_110 * GAM_DecodeSigned7(w));
        m_11c = m_10c;
        break;
    case 1:
    case 2: {
        Press();
        m_118 = 1;
        int up = IsUp(p);
        m_120 = up;
        m_128 = up;
        if (up) {
            SetVal(m_10c + m_110);
            m_11c = m_10c;
        } else {
            SetVal(m_10c - m_110);
            m_11c = m_10c;
        }
        SetImg(m_40);
        int t;
        m_20->GetMetric(0x24, &t);
        m_12c = GAM_10023a30() + t;
    }
    case 0xa:
        Redraw();
        break;
    case 3:
        Unpress();
        m_118 = 0;
        Redraw();
        break;
    case 0: {
        if (m_118 == 2) {
            OnDrag(p);
            break;
        }
        if (m_118 == 1 && !IsInside(p->x, p->y)) {
            m_118 = 2;
            OnDrag(p);
            Redraw();
            break;
        }
        int up = IsUp(p);
        m_120 = up;
        if (m_124 || up != m_128) {
            m_128 = up;
            m_124 = 0;
            Redraw();
        }
        break;
    }
    case 9:
        if (!m_118)
            SetImg(m_38);
        m_124 = 1;
        break;
    }
}

class c_GUI_edit : public c_GUI_ctl {
public:
    int SetSel(unsigned int a, unsigned int b);     // 0x1000c510
    int MeasureTo(unsigned int idx, RECT *out);     // 0x1000d4d0
    void OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d);
    int HitTest(int x)
    {
        unsigned int n = m_104;
        int best = x;
        if (x < 0)
            return 0;
        for (unsigned int i = 0; i <= n; i++) {
            RECT r;
            if (!MeasureTo(i, &r))
                break;
            int e = abs(r.left - r.right + x);
            if (e > best)
                return i - 1;
            best = e;
        }
        return n;
    }
    void SetCaret(int i)
    {
        if (i <= m_104 && i >= 0) {
            m_108 = i;
            m_120 = GAM_10023a30();
            m_11c = m_118 != 2;
        }
    }
    int _f4[4];
    int m_104, m_108, m_10c, m_110, m_114, m_118, m_11c, m_120, m_124, m_128;
};

static __forceinline int GUI_EditHasSel(c_GUI_edit *e)
{
    if (e->m_10c == e->m_110 && e->m_10c == 0)
        return 0;
    return 1;
}

// FUNCTION: GAME 0x1000c7c0
void c_GUI_edit::OnMouse(int msg, s_GUI_pt *p, unsigned long w, int d)
{
    switch (msg) {
    case 1:
        Func_100028c0();
        Press();
        SetSel(0, 0);
        if (m_2c & 0x80000000)
            SetCaret(HitTest(p->x - m_128 - 1));
        else
            SetCaret(HitTest(p->x - m_128));
        Redraw();
        Send(0x804, 1, 1);
        break;
    case 3:
        if (m_28 & 2)
            Unpress();
        Send(0x804, 1, 2);
        break;
    case 4:
        Send(0x804, 2, 1);
        break;
    case 5:
        Send(0x804, 2, 2);
        break;
    case 6:
        Send(0x804, 3, 1);
        break;
    case 7:
        Send(0x804, 3, 2);
        break;
    case 0:
        if ((w & 1) && (m_28 & 2)) {
            int old = m_108;
            int i = HitTest(p->x - m_128);
            if (old != i) {
                if (GUI_EditHasSel(this)) {
                    SetCaret(i);
                    SetSel(-1, i);
                } else {
                    SetCaret(i);
                    SetSel(old, i);
                }
                Redraw();
            }
        }
        break;
    }
}

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
class c_GUI_bitmapR {
public:
    void ToDC(HDC dc, int x, int y, RECT *rc);      // 0x10005f90
};
class c_GUI_disp {
public:
    int OnEvent(int a, int b, int c, int flags);    // 0x100022f0
};
class c_GUI_root {
public:
    int Broadcast(int a, int b, int c, int flags);  // 0x10002550
    int IsTextKey(unsigned int vk);                 // 0x10011710
    unsigned int MapKey(unsigned int vk, long lp);  // 0x10011890
    int AddMods(unsigned int k);                    // 0x10011d40
    void OnMouse(int type, int x, int y, int d);    // 0x10010ac0
    LRESULT WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    int m_0, m_4, m_8, _c[4];
    c_GUI_bitmapR *m_1c;
    int _20[0x34];
    HWND m_f0;
    int _f4;
    int m_f8;
    int _fc[2];
    int m_104, m_108;
    int _10c[3];
    c_GUI_disp *m_118;
    int _11c[2];
    int m_124;
    int _128;
    int m_12c;
};
#define GUI_X(l) ((short)LOWORD(l))
#define GUI_Y(l) ((short)HIWORD(l))

// FUNCTION: GAME 0x10010250
LRESULT c_GUI_root::WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (m_124)
        return 0;
    switch (msg) {
    case WM_DESTROY:
        break;
    case WM_PAINT: {
        RECT u;
        if (GetUpdateRect(h, &u, 0)) {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            RECT c;
            c.left = u.left - m_4;
            c.right = u.right - m_4;
            c.top = u.top - m_8;
            c.bottom = u.bottom - m_8;
            switch (m_f8) {
            case 1: {
                HDC dc = GetDC(m_f0);
                m_1c->ToDC(dc, m_4 + c.left, m_8 + c.top, &c);
                ReleaseDC(m_f0, dc);
                break;
            }
            }
            EndPaint(h, &ps);
            return 1;
        }
        LG(3, "Nic tu neeeniii!");
        return 1;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_CLOSE:
        SetWindowLongA(h, GWL_USERDATA, 0);
        m_124 = 1;
        return 0;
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
    case WM_MOUSEMOVE:
        OnMouse(0, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_CHAR:
        if (wp > 0x1f && wp < 0x7f) {
            if (m_12c) {
                Broadcast(0x2b, 0, 0, 2);
                m_12c = 0;
            }
            if (m_118)
                m_118->OnEvent(0x10, (wp & 0xffff) | 0x10000, 0, 0x13);
        }
        break;
    case WM_KEYUP: {
        int k = AddMods(MapKey(wp, lp));
        if (m_118)
            m_118->OnEvent(0x11, k, 0, 0x10);
        break;
    }
    case WM_LBUTTONDOWN:
        OnMouse(1, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_LBUTTONDBLCLK:
        OnMouse(2, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_LBUTTONUP:
        OnMouse(3, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_MBUTTONDOWN:
        OnMouse(6, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_MBUTTONUP:
        OnMouse(7, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_RBUTTONDOWN:
    case WM_RBUTTONDBLCLK:
        OnMouse(4, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case WM_RBUTTONUP:
        OnMouse(5, GUI_X(lp) + m_104, GUI_Y(lp) + m_108, 0);
        break;
    case 0x20a: {
        POINT pt;
        pt.x = GUI_X(lp);
        pt.y = GUI_Y(lp);
        ScreenToClient(h, &pt);
        OnMouse(8, m_104 + pt.x, m_108 + pt.y, GUI_Y(wp) / 120);
        break;
    }
    default:
        return 0;
    }
    return 0;
}
