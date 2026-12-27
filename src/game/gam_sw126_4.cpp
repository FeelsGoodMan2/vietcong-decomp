// Swarm 126: GUI root mouse input, frame refresh, grid clear and list keys.
#include <windows.h>

extern HANDLE g_1077774c;

int GAM_10023c40(int list, void ***items, unsigned int *n); // 0x10023c40
int GAM_Delete(void *p);                            // 0x10023c60
int GAM_10023bc0(int a, int b, int c);              // 0x10023bc0
int GAM_10023a30();                                 // 0x10023a30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
unsigned long GAM_EncodeSigned7(unsigned long v, int n); // 0x10001260

struct s_GAM_ptM {
    int x, y;
};

class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};

class c_GAM_node;

class c_GAM_nodeOwner {
public:
    void Notify24(c_GAM_node *n);                   // 0x100026d0
};

class c_GAM_node {
public:
    int Mouse(int msg, s_GAM_ptM *pt, int a, const RECT *clip); // 0x10002060
    c_GAM_nodeOwner *GetOwner();                    // 0x100026f0
    void MarkDirty();                               // 0x10003170
};

class c_GUI_node {
public:
    int OnEvent(int a, int b, int c, int flags);    // 0x100022f0
    int Broadcast(int a, int b, int c, int flags);  // 0x10002550
};

struct s_GUI_dirty {
    int x, y, r, b;
    s_GUI_dirty *m_next;            // +0x10
};

struct s_GUI_blit {
    int m_00;
    int *m_04;
    int *m_08;
};

class c_GUI_bitmapR {
public:
    void ToDC(HDC dc, int x, int y, int *rc);       // 0x10005f90
};

class c_GAM_fwd {
public:
    void GetRange(int *a, int *b);                  // 0x10006500
    int Get10();                                    // 0x10006890
};

class c_GUI_winQ {
public:
    void MergeDirty();                              // 0x1000ff90
};

struct s_GAM_sysWnd;
class c_GUI_SystemMaster {
public:
    s_GAM_sysWnd *GetWindowPointer(int key);        // 0x100032c0
};

class c_GUI_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GUI_surfInfo {
    int m_fmt, m_w, m_h, m_x, m_y;
};

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54();
    virtual void Present(s_GUI_surfInfo *s);        // +0xdc
};
extern c_GAM_drv7 *g_1077748c;

class c_GUI_root {
public:
    int OnMouse(int type, int x, int y, int d);     // 0x10010ac0

    int _00;
    int m_x;                        // +0x04
    int m_y;                        // +0x08
    RECT m_rc;                      // +0x0c
    int _1c[(0xf0 - 0x1c) / 4];
    HWND m_hwnd;                    // +0xf0
    int _f4;
    int m_mode;                     // +0xf8
    int m_mx;                       // +0xfc
    int m_my;                       // +0x100
    int _104[3];
    unsigned long m_buttons;        // +0x110
    c_GAM_node *m_capture;          // +0x114
};

// FUNCTION: GAME 0x10010ac0
int c_GUI_root::OnMouse(int type, int x, int y, int d)
{
    if (m_mode == 1 || m_mode == 2) {
        if (type == 1 || type == 4 || type == 6 || type == 2)
            SetCapture(m_hwnd);
        if (type == 3 || type == 5 || type == 7)
            ReleaseCapture();
    }
    switch (type) {
    case 0:
        if (m_mx == x && m_my == y)
            return 1;
        m_mx = x;
        m_my = y;
        break;
    case 1:
    case 2:
        m_buttons |= 1;
        break;
    case 3:
        m_buttons &= ~1;
        break;
    case 4:
        m_buttons |= 2;
        break;
    case 5:
        m_buttons &= ~2;
        break;
    case 6:
        m_buttons |= 4;
        break;
    case 7:
        m_buttons &= ~4;
        break;
    case 8:
        m_buttons = GAM_EncodeSigned7(m_buttons, d);
        break;
    }
    s_GAM_ptM pt;
    pt.x = x;
    pt.y = y;
    RECT rc;
    if (!m_capture) {
        rc.left = m_x + m_rc.left;
        rc.top = m_y + m_rc.top;
        rc.right = m_rc.right + m_x;
        rc.bottom = m_rc.bottom + m_y;
        return ((c_GAM_node *)this)->Mouse(type, &pt, m_buttons, &rc);
    }
    c_GAM_nodeOwner *o = m_capture->GetOwner();
    if (o) {
        s_GAM_ptM ofs;
        ofs.x = 0;
        ofs.y = 0;
        o->Notify24((c_GAM_node *)&ofs);
        ((c_GAM_refObj *)o)->Release();
        pt.x -= m_x + ofs.x;
        pt.y -= m_y + ofs.y;
        rc.left = m_rc.left - ofs.x;
        rc.right = m_rc.right - ofs.x;
        rc.top = m_rc.top - ofs.y;
        rc.bottom = m_rc.bottom - ofs.y;
    } else
        rc = m_rc;
    return m_capture->Mouse(type, &pt, m_buttons, &rc);
}

class c_GAM_1071bad4 {
public:
    int Func_100110c0();                            // 0x100110c0

    int _00;
    int m_x;                        // +0x04
    int m_y;                        // +0x08
    RECT m_rc;                      // +0x0c
    c_GUI_bitmapR *m_surf;          // +0x1c
    c_GUI_SystemMaster *m_20;       // +0x20
    int _24[(0xf0 - 0x24) / 4];
    HWND m_hwnd;                    // +0xf0
    int _f4;
    int m_mode;                     // +0xf8
    int _fc[4];
    unsigned int m_10c;             // +0x10c
    int _110[4];
    s_GUI_dirty *m_dirty;           // +0x120
    int m_busy;                     // +0x124
    int m_dead;                     // +0x128
};

// FUNCTION: GAME 0x100110c0
int c_GAM_1071bad4::Func_100110c0()
{
    if (m_busy)
        return 0;
    void **list;
    unsigned int n;
    if (!GAM_10023c40(m_dead, &list, &n) && n) {
        for (unsigned int i = 0; i < n; i++) {
            c_GAM_refObj *w = (c_GAM_refObj *)m_20->GetWindowPointer((int)list[i]);
            if (w) {
                w->Release();
                w->Release();
            }
            GAM_10023bc0(m_dead, (int)list[i], 0);
        }
        GAM_Delete(list);
    }
    unsigned int t = GAM_10023a30();
    unsigned int v;
    ((c_GUI_styleR *)m_20)->GetMetric(0x14, &v);
    if (m_10c + v < t)
        ((c_GUI_node *)this)->OnEvent(0x25, t, 0, 8);
    ((c_GUI_node *)this)->OnEvent(0x26, t, 0, 0);
    ((c_GUI_winQ *)this)->MergeDirty();
    {
        s_GUI_dirty *r = m_dirty;
        s_GUI_blit blit;
        blit.m_00 = (int)m_surf;
        while (r) {
            blit.m_04 = (int *)r;
            blit.m_08 = (int *)r;
            ((c_GUI_node *)this)->Broadcast(0x20, (int)&blit, (int)&m_rc, 6);
            switch (m_mode) {
            case 1: {
                HDC dc = GetDC(m_hwnd);
                m_surf->ToDC(dc, m_x + r->x, m_y + r->y, (int *)r);
                ReleaseDC(m_hwnd, dc);
                break;
            }
            }
            r = r->m_next;
        }
    }
    s_GUI_dirty *p = m_dirty;
    if (p) {
        do {
            s_GUI_dirty *next = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = next;
        } while (p);
    }
    m_dirty = 0;
    if (m_mode == 1) {
        MSG msg;
        while (PeekMessageA(&msg, m_hwnd, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    if (m_mode == 2) {
        s_GUI_surfInfo si;
        ((c_GAM_fwd *)m_surf)->GetRange(&si.m_w, &si.m_h);
        si.m_fmt = ((c_GAM_fwd *)m_surf)->Get10();
        si.m_x = m_x;
        si.m_y = m_y;
        g_1077748c->Present(&si);
    }
    return 1;
}

class c_GAM_bufOwner {
public:
    ~c_GAM_bufOwner();                              // 0x10016f80

    int _00[7];
    unsigned int m_num;             // +0x1c
};

struct s_GAM_gridRow {
    c_GAM_bufOwner **m_cells;
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GUI_scroll {
public:
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
};

class c_GAM_grid {
public:
    int ClearCell(unsigned int r, unsigned int c, unsigned int k); // 0x10017d60
};

class c_GAM_w83b8 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(int a, int b, int c);                          // +0x30
    int Func_10018090();                            // 0x10018090

    int _04[(0xf8 - 4) / 4];
    int m_sel;                      // +0xf8
    int _fc[3];
    int m_108;                      // +0x108
    int _10c;
    s_GAM_gridRow **m_rows;         // +0x110
    int _114;
    int m_numRows;                  // +0x118
    int _11c[2];
    unsigned int m_numCols;         // +0x124
    int _128[3];
    c_GUI_scroll *m_scroll;         // +0x134
};

// STUB: GAME 0x10018090 register use; full logic
int c_GAM_w83b8::Func_10018090()
{
    int nr = m_numRows;
    unsigned int nc = m_numCols;
    int r;
    for (r = 0; r < nr; r++) {
        for (unsigned int c = 0; c < nc; c++) {
            c_GAM_bufOwner *cell = m_rows[r]->m_cells[c];
            if (cell) {
                unsigned int num = cell->m_num;
                for (unsigned int k = 0; k < num; k++)
                    ((c_GAM_grid *)this)->ClearCell(r, c, k);
            }
            if (m_rows[r]->m_cells[c]) {
                cell = m_rows[r]->m_cells[c];
                if (cell)
                    delete cell;
                m_rows[r]->m_cells[c] = 0;
            }
            m_rows[r]->m_cells[c] = 0;
        }
        s_GAM_gridRow *row = m_rows[r];
        if (row) {
            operator delete(row->m_cells);
            operator delete(row);
            m_rows[r] = 0;
        }
    }
    for (int i = nr - 1; i >= 0; i--) {
        unsigned int cnt = m_numRows;
        if ((unsigned int)i < cnt) {
            GAM_CopyMem(&m_rows[i], &m_rows[i + 1], (cnt - i) * 4);
            m_numRows--;
            GAM_ZeroMem(&m_rows[m_numRows], 4);
        }
    }
    m_sel = 0;
    m_108 = 0;
    V12(-1, 0, 1);
    s_GUI_scrollInfo si;
    si.m_min = 0;
    si.m_max = 0;
    si.m_pos = 0;
    si.m_page = 0;
    si.m_step = 1.0f;
    si.m_flags = 2;
    m_scroll->SetInfo(&si);
    ((c_GAM_node *)this)->MarkDirty();
    return 0;
}

class c_GAM_sl6 {
public:
    void Get(int *o);                               // 0x10014830
};

class c_GUI_wndSend {
public:
    int SendQ(int msg, int a, int b);               // 0x100027c0
};

class c_GAM_hnode2 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual int GetSel();                                           // +0x2c
    virtual void SetSel(int i, int on, int c);                      // +0x30
    int Func_100185e0(unsigned int code, int a, int b); // 0x100185e0

    int _04[(0x118 - 4) / 4];
    int m_num;                      // +0x118
    int _11c[6];
    c_GAM_sl6 *m_scroll;            // +0x134
};

#define SENDQ(msg, x, y) (((c_GUI_wndSend *)this)->SendQ(msg, x, y))

// STUB: GAME 0x100185e0 case block layout; full logic
int c_GAM_hnode2::Func_100185e0(unsigned int code, int a, int b)
{
    int n = m_num;
    int sel = GetSel();
    if (code != 0x10)
        return 0;
    float info[6];
    int page;
    switch (a & 0xffff) {
    case 0x27:
    case 0x28:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        SetSel(sel, 0, 1);
        if ((unsigned int)(sel + 1) < (unsigned int)n)
            sel = sel + 1;
        break;
    case 0x25:
    case 0x26:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        SetSel(sel, 0, 1);
        if (sel - 1 >= 0)
            sel--;
        break;
    case 0x24:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        SetSel(sel, 0, 1);
        SetSel(0, 1, 1);
        if (GetSel() != -1)
            SENDQ(0x601, 0, 2);
        return 1;
    case 0x23:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        SetSel(sel, 0, 1);
        sel = n - 1;
        break;
    case 0x21:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        m_scroll->Get((int *)info);
        SetSel(sel, 0, 1);
        page = (int)info[3];
        if (page) {
            sel += 1 - page;
            if (sel >= 0)
                break;
        }
        sel = 0;
        break;
    case 0x22:
        if (SENDQ(0x605, GetSel(), 2))
            return 1;
        m_scroll->Get((int *)info);
        SetSel(sel, 0, 1);
        page = (int)info[3];
        sel = sel + page - 1;
        if (!page)
            sel = n - 1;
        if ((unsigned int)sel > (unsigned int)(n - 1))
            sel = n - 1;
        break;
    default:
        return 1;
    }
    SetSel(sel, 1, 1);
    if (GetSel() != -1)
        SENDQ(0x601, sel, 2);
    return 1;
}
