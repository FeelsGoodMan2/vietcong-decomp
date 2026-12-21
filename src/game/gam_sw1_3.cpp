// GUI windows, part 4: list box, table, spinner, edit box layout, notifications, record file.
#include <windows.h>
#include <string.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_FreeDbg(void *p);                          // 0x10023140
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLen(const char *s);                      // 0x10023340
extern HANDLE g_1077774c;
extern char g_1021e8fc[];

struct s_GUI_row { int (*m_00)(void *w, int a, int msg, int b, int c); int m_04; };
int GUI_HashFind(void *h, int *out);                // 0x10023be0
int GUI_HashList(void *h, void ***list, unsigned int *n); // 0x10023c40
int GUI_HashGet(void *h, void *k, s_GUI_row **out); // 0x10023b60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
void GUI_HashListFree(void *list);                  // 0x10023c60
int GUI_HashSeek(void *h, void *from, int a, int b, int c); // 0x10023b10

class c_GUI_canvasQ {
public:
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void Clear(RECT *r);                            // 0x10005a60
    void Frame(RECT *r, int c);                     // 0x10005ba0
};
class c_GUI_fontQ {
public:
    int Draw(c_GUI_canvasQ *c, int col, int x, int y, char *s); // 0x10007470
    int Measure(char *s, RECT *r, int f);           // 0x10007680
    int _00[6];
    unsigned int m_18;
};
class c_GUI_bmpQ {
public:
    void GetRange(int *a, int *b);                  // 0x10006500
    void Blit(c_GUI_canvasQ *src, int x, int y, int sx, int sy, int w, int h); // 0x100057c0
};
class c_GUI_styleQ {
public:
    int GetMetric(int id, void *out);               // 0x10003320
};
struct s_GUI_barInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GUI_wndQ {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void SetPos(int x, int y);              // +0x10
    virtual void SetSize(int w, int h);             // +0x14
    virtual void V6();                              // +0x18
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void SelRow(int row, int on, int f);    // +0x30
    int Send(int msg, int a, int b);                // 0x100027c0
    int DefMsg(int msg, int a, int b);              // 0x10001b70
    void Show(unsigned int f);                      // 0x100018f0
    void Hide(unsigned int f);                      // 0x10001950
    void Flush(RECT *r);                            // 0x10001a20
    void GetSize(int *w, int *h);                   // 0x10003010
    void BaseSize(int w, int h);                    // 0x100030a0
    void Redraw();                                  // 0x10003170
    void MapPoint(POINT *p);                        // 0x100026d0
    int SetInfo(s_GUI_barInfo *s);                  // 0x10014760
    void GetInfo(s_GUI_barInfo *s);                 // 0x10014830
    int SetText(const char *s);                     // 0x1000c2e0
    int ListClear();                                // 0x1000e020
    unsigned int ListNum();                         // 0x1000dc90
    int ListStep();                                 // 0x1000e250

    int m_04;
    int m_08;
    RECT m_rc;                      // +0x0c
    c_GUI_canvasQ *m_1c;
    c_GUI_styleQ *m_20;
    int m_24;
    int m_28;
    unsigned int m_2c;
    int _30[7];
    int m_4c, m_50, m_54, m_58, m_5c;
    int m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c, m_80, m_84, m_88, m_8c;
    int _90[10];
    char *m_b8;
    int _bc[10];
    void *m_e4;
    int _e8[2];
};

class c_GUI_wndSend : public c_GUI_wndQ {
public:
    int SendQ(int msg, int a, int b);
};
// FUNCTION: GAME 0x100027c0
int c_GUI_wndSend::SendQ(int msg, int a, int b)
{
    unsigned int n;
    void **list;
    s_GUI_row *row;
    int r = 0;
    if (GUI_HashFind(m_e4, (int *)&n) || !n)
        return 0;
    if (GUI_HashList(m_e4, &list, &n))
        return 0;
    for (unsigned int i = 0; i < n && !r; i++) {
        if (!GUI_HashGet(m_e4, list[i], &row)) {
            r = row->m_00(this, row->m_04, msg, a, b);
            if (r && msg == 0x2a)
                r = 0;
            GUI_HashDel(m_e4, list[i]);
        }
    }
    GUI_HashListFree(list);
    return r;
}

class c_GUI_combo2 : public c_GUI_wndQ {
public:
    int Reset();
    void SetSize2(int w, int h);
    int m_f0;
    c_GUI_wndQ *m_f4;
    c_GUI_wndQ *m_f8;
    c_GUI_wndQ *m_fc;
    int m_100;
    unsigned int m_104;
};
// FUNCTION: GAME 0x1000b4f0
int c_GUI_combo2::Reset()
{
    int w, h;
    m_f4->SetText(g_1021e8fc);
    int r = m_f8->ListClear();
    c_GUI_wndQ *l = m_f8;
    unsigned int n = l->ListNum();
    if (n > m_104)
        n = m_104;
    if (!n)
        n = 1;
    l->GetSize(&w, &h);
    h = l->ListStep() * n + 1;
    l->SetSize(w, h);
    return r;
}
// FUNCTION: GAME 0x1000b6b0
void c_GUI_combo2::SetSize2(int w, int h)
{
    if (m_rc.right == w && m_rc.bottom == h)
        return;
    BaseSize(w, h);
    int a, b;
    m_fc->GetSize(&a, &b);
    m_fc->SetSize(a, h);
    m_fc->SetPos(w - a, 0);
    m_f4->SetSize(w - a + 1, h);
    m_f8->GetSize(&a, &b);
    m_f8->SetSize(w, b);
    POINT p;
    p.x = 0;
    p.y = h;
    MapPoint(&p);
    m_f8->SetPos(p.x, p.y - 1);
}

struct s_GUI_li {
    void Mark(int on)
    {
        int f = m_00;
        if (on)
            f |= 1;
        else
            f &= ~1;
        m_00 = f;
    }
    int m_00; int _04[3]; int m_h;
};
class c_GUI_list2 : public c_GUI_wndQ {
public:
    int HitTest(POINT *p);
    int Select(unsigned int i, int on);
    void SetSize2(int w, int h);
    unsigned int m_f0;
    int m_f4;
    int _f8[2];
    unsigned int m_100;
    int m_104;
    int _108[2];
    int m_110;
    int _114[3];
    s_GUI_li **m_120;
    int _124;
    unsigned int m_128;
    c_GUI_wndQ *m_12c;
};
// FUNCTION: GAME 0x1000ee90
int c_GUI_list2::HitTest(POINT *p)
{
    int y = m_f0 & 0x80000 ? m_110 : 1;
    if (p->y > (m_f0 & 0x80000 ? m_110 : 0)) {
        for (unsigned int i = 0; i < m_128; i++) {
            if (p->y >= y && p->y <= m_120[i]->m_h + y)
                return m_100 + i;
            y += m_120[i]->m_h;
            if (y >= m_rc.bottom)
                break;
        }
    }
    return 0xeeeeeeee;
}
// STUB: GAME 0x1000dca0 constant and flag registers swapped (ebx/edx)
int c_GUI_list2::Select(unsigned int i, int on)
{
    int old;
    if (i == 0xeeeeeeee) {
        for (unsigned int k = 0; k < m_128; k++)
            m_120[k]->m_00 &= ~1;
        old = m_f4;
        m_f4 = 0xeeeeeeee;
        Redraw();
        return old;
    }
    if (i >= m_128)
        return -1;
    if (*(unsigned short *)&m_f0 != 1)
        m_120[i]->Mark(on);
    old = m_f4;
    if (on)
        m_f4 = i;
    else
        m_f4 = 0xeeeeeeee;
    s_GUI_barInfo s;
    m_12c->GetInfo(&s);
    unsigned int top = m_100;
    unsigned int page = (unsigned int)s.m_page;
    if (page + top <= i) {
        if (page) {
            m_100 = i - page + 1;
            s.m_pos = (float)m_100;
        }
        m_12c->SetInfo(&s);
    } else if (top > i) {
        m_100 = i;
        s.m_pos = (float)m_100;
        m_12c->SetInfo(&s);
    }
    Redraw();
    return old;
}
inline unsigned int GUI_ListPage(c_GUI_list2 *l)
{
    int d, e;
    if (l->m_f0 & 0x80000) {
        l->m_20->GetMetric(0x16, &d);
        return (unsigned int)(l->m_rc.bottom - l->m_110) / (d - 1);
    }
    l->m_20->GetMetric(0x16, &e);
    return (unsigned int)l->m_rc.bottom / (e - 1);
}
// FUNCTION: GAME 0x1000f8f0
void c_GUI_list2::SetSize2(int w, int h)
{
    s_GUI_barInfo s;
    BaseSize(w, h);
    unsigned int n = m_128;
    m_12c->GetInfo(&s);
    s.m_page = (float)GUI_ListPage(this);
    s.m_max = (float)n;
    m_12c->SetInfo(&s);
    if (GUI_ListPage(this) < n) {
        if (m_12c) {
            m_12c->Show(0x20);
            m_104 = 1;
        }
    } else {
        m_100 = 0;
        if (m_12c) {
            m_12c->Hide(0x20);
            m_104 = 0;
        }
    }
    int a, b;
    m_12c->GetSize(&a, &b);
    m_12c->SetSize(a, h);
    m_12c->SetPos(w - a, 0);
}

class c_GUI_combo3 : public c_GUI_wndQ {
public:
    void Layout(RECT *a, RECT *b);                  // 0x10013660
    void SetSize2(int w, int h);
    c_GUI_wndQ *m_f0;
    c_GUI_wndQ *m_f4;
};
// FUNCTION: GAME 0x10013360
void c_GUI_combo3::SetSize2(int w, int h)
{
    RECT a, b;
    if (m_rc.right == w && m_rc.bottom == h)
        return;
    Layout(&a, &b);
    m_f0->SetPos(a.left, a.top);
    m_f0->SetSize(a.right, a.bottom);
    if (m_f4) {
        m_f4->SetPos(b.left, b.top);
        m_f4->SetSize(b.right, b.bottom);
    }
}

struct s_GUI_col { int m_00; int _04[3]; };
class c_GUI_table2 : public c_GUI_wndQ {
public:
    int GetCellRect(unsigned int row, unsigned int col, RECT *r);
    int EnsureVisible(unsigned int row, int mode, int on);
    int ColW(unsigned int i) { return i >= m_124 ? -1 : m_11c[i].m_00; }
    int RowH(unsigned int i) { return i >= m_118 ? -1 : m_128[i]; }
    unsigned short m_f0;
    int m_f4;
    unsigned int m_f8;
    int m_fc;
    int m_100;
    int _104[5];
    unsigned int m_118;
    s_GUI_col *m_11c;
    int _120;
    unsigned int m_124;
    int *m_128;
};
// FUNCTION: GAME 0x100182a0
int c_GUI_table2::GetCellRect(unsigned int row, unsigned int col, RECT *r)
{
    int x = 0;
    int y = m_fc + 1;
    unsigned int i;
    if (row < m_118 && col < m_124 && r) {
        if (row >= m_f8 && row <= (unsigned int)(m_rc.bottom - m_fc) / (m_100 + 2) + m_f8 - 1) {
            for (i = 0; i < col; i++)
                x += ColW(i);
            r->left = x;
            r->right = ColW(col);
            for (i = m_f8; i < row; i++)
                y += RowH(i);
            r->top = y;
            r->bottom = RowH(row);
            return 0;
        }
        return -2;
    }
    return -1;
}
// FUNCTION: GAME 0x100183f0
int c_GUI_table2::EnsureVisible(unsigned int row, int mode, int on)
{
    int top;
    if (row >= m_118)
        return -1;
    if (m_f0 == 1)
        return -1;
    switch (mode) {
    case 2:
        top = row - (unsigned int)(m_rc.bottom - m_fc) / (m_100 + 2);
        top = top > 0 ? top : 0;
        break;
    case 1:
        top = m_118 >= (unsigned int)(m_rc.bottom - m_fc) / (m_100 + 2) + row ? row : 0;
        break;
    }
    m_f8 = top;
    if (on)
        SelRow(row, on, 1);
    return 0;
}

class c_GUI_editQ : public c_GUI_wndQ {
public:
    void Layout();
    void Draw();
    int m_f0;
    unsigned int m_f4a : 1;
    unsigned int m_f4b : 1;
    unsigned int m_f4c : 3;
    unsigned int m_f4d : 1;
    int m_f8;
    RECT m_fc;
    RECT m_10c;
    c_GUI_fontQ *m_11c;
};
// STUB: GAME 0x1000a750 register choice, flags re-read from memory in the original
void c_GUI_editQ::Layout()
{
    int m;
    m_20->GetMetric(0x15, &m);
    int d = m / 2 + m;
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = m_rc.right - d;
    r.bottom = m_rc.bottom;
    m_11c->Measure(m_b8, &r, 5);
    m_fc.bottom = m_rc.bottom;
    if (r.right > m_rc.right - d)
        m_fc.right = m_rc.right - d;
    else
        m_fc.right = r.right;
    if (m_f4b) {
        m_10c.left = m_rc.right - m;
        m_fc.left = m_rc.right - m_fc.right - d;
    } else {
        m_10c.left = 0;
        m_fc.left = d;
    }
    m_fc.top = 0;
    if (m_f4d)
        m_10c.top = (m_rc.bottom - m) / 2;
    else
        m_10c.top = (m_11c->m_18 - m + 1) >> 1;
    m_10c.right = m_10c.left + m;
    m_10c.bottom = m_10c.top + m;
    m_fc.right += m_fc.left;
    m_fc.bottom += m_fc.top;
}
// FUNCTION: GAME 0x1000a8f0
void c_GUI_editQ::Draw()
{
    int y = m_fc.top;
    int x = m_fc.left;
    int c1, c2;
    m_1c->SetColor(m_50);
    m_1c->Clear(&m_rc);
    if (m_28 & 0x40) {
        c1 = m_64;
        c2 = m_88;
    } else if (m_28 & 0x400) {
        c1 = m_5c;
        c2 = m_8c;
    } else {
        c1 = m_4c;
        c2 = m_70;
    }
    m_1c->SetColor(m_58);
    m_1c->Frame(&m_10c, c1);
    if (m_f8 == 1) {
        m_1c->Line(m_10c.right - 3, m_10c.top + 2, m_10c.left + 2, m_10c.bottom - 3);
        m_1c->Line(m_10c.left + 2, m_10c.top + 2, m_10c.right - 3, m_10c.bottom - 3);
    }
    if (m_fc.right - m_fc.left > 1)
        m_11c->Draw(m_1c, c2, x, y, m_b8);
    Flush(&m_rc);
}

long __stdcall GUI_1000fd60(HWND w, unsigned int m, unsigned int a, long b); // 0x1000fd60
struct s_GUI_dirty { int m_00, m_04, m_08, m_0c; s_GUI_dirty *m_10; };
class c_GUI_winQ : public c_GUI_wndQ {
public:
    int SetMode(int mode, HWND w);
    int Create(HWND w, int a, int b, int c, int d); // 0x10010d20
    void MergeDirty();
    HWND m_f0;
    long m_f4;
    int m_f8;
    int _fc[2];
    int m_104;
    int m_108;
    int _10c[5];
    s_GUI_dirty *m_120;
    int _124[3];
    char *m_130;
};
// FUNCTION: GAME 0x100100d0
int c_GUI_winQ::SetMode(int mode, HWND w)
{
    int r;
    if (m_f8) {
        switch (m_f8) {
        case 2:
            SetWindowLongA(m_f0, GWL_WNDPROC, m_f4);
            break;
        case 1: {
            HINSTANCE h = GetModuleHandleA(0);
            DestroyWindow(m_f0);
            UnregisterClassA(m_130, h);
            break;
            }
        }
        m_f8 = 0;
    }
    switch (mode) {
    case 2:
        m_f0 = w;
        m_f4 = SetWindowLongA(w, GWL_WNDPROC, (long)GUI_1000fd60);
        r = 0;
        break;
    case 1:
        r = Create(w, 0, 0, m_rc.right, m_rc.bottom);
        break;
    case 0:
        break;
    default:
        return 7;
    }
    if (r)
        return r;
    m_f8 = mode;
    m_104 = 0;
    m_108 = 0;
    switch (mode) {
    case 2:
        RECT rc;
        GetWindowRect(m_f0, &rc);
        if (rc.left == 0) {
            POINT p;
            p.x = 0;
            p.y = 0;
            ScreenToClient(m_f0, &p);
            if (p.x == 0)
                m_108 = -p.y;
        }
    }
    return 0;
}
// FUNCTION: GAME 0x1000ff90
void c_GUI_winQ::MergeDirty()
{
    int done;
    do {
        done = 1;
        s_GUI_dirty *prev = 0;
        for (s_GUI_dirty *a = m_120; a; prev = a, a = a->m_10) {
            for (s_GUI_dirty *b = a->m_10; b; b = b->m_10) {
                RECT u;
                u.left = a->m_00 < b->m_00 ? a->m_00 : b->m_00;
                u.top = a->m_04 < b->m_04 ? a->m_04 : b->m_04;
                u.right = a->m_08 > b->m_08 ? a->m_08 : b->m_08;
                u.bottom = a->m_0c > b->m_0c ? a->m_0c : b->m_0c;
                if ((unsigned int)((u.right - u.left) * (u.bottom - u.top)) <=
                    (unsigned int)((b->m_08 - b->m_00) * (b->m_0c - b->m_04) + (a->m_08 - a->m_00) * (a->m_0c - a->m_04))) {
                    *(RECT *)b = u;
                    if (prev)
                        prev->m_10 = a->m_10;
                    else
                        m_120 = a->m_10;
                    s_GUI_dirty *n = a->m_10;
                    if (a)
                        HeapFree(g_1077774c, 0, a);
                    done = 0;
                    a = n;
                }
            }
        }
    } while (!done);
}

class c_GUI_spinQ : public c_GUI_wndQ {
public:
    int OnMsg(int msg, unsigned int a, int b);
    int Set(int v)
    {
        int o = m_10c;
        m_10c = v;
        if (m_10c > m_108)
            m_10c = m_108;
        if (m_10c < m_104)
            m_10c = m_104;
        if (o != m_10c)
            Send(0xa01, m_10c, 0);
        return m_10c;
    }
    int _f0[5];
    int m_104;
    int m_108;
    int m_10c;
    int m_110;
    int _114;
    int m_118;
    int m_11c;
    int m_120;
    int _124[2];
    unsigned int m_12c;
};
// STUB: GAME 0x10015450 scratch register rotation after the inlined setter
int c_GUI_spinQ::OnMsg(int msg, unsigned int a, int b)
{
    if (msg == 0x25 && m_118 & 1 && m_12c < a) {
        int st = m_110;
        if (m_120)
            m_11c = Set(m_10c + st);
        else
            m_11c = Set(m_10c - st);
        int d;
        m_20->GetMetric(0x25, &d);
        m_12c = d + a;
        return 0;
    }
    return DefMsg(msg, a, b);
}

class c_GUI_btnQ : public c_GUI_wndQ {
public:
    void Draw();
    c_GUI_bmpQ *m_f0, *m_f4, *m_f8, *m_fc;
    int _100[6];
    int m_118;
    int _11c;
    int m_120;
};
// FUNCTION: GAME 0x10015650
void c_GUI_btnQ::Draw()
{
    int c;
    c_GUI_bmpQ *b;
    if (m_28 & 0x40)
        c = m_64;
    else if (m_118 == 1)
        c = m_68;
    else if (m_118 == 2)
        c = m_5c;
    else if (m_118 == 0) {
        if (m_28 & 0x400)
            c = m_5c;
        else
            c = m_54;
    }
    if (m_2c & 0x80000000) {
        m_1c->SetColor(m_58);
        m_1c->Frame(&m_rc, c);
    } else {
        m_1c->SetColor(c);
        m_1c->Clear(&m_rc);
    }
    if (m_28 & 0x40)
        b = m_f0;
    else if (m_118 == 2)
        b = m_fc;
    else if (m_28 & 0x400) {
        if (m_120)
            b = m_f8;
        else
            b = m_f4;
    } else
        b = m_f0;
    if (b) {
        int w, h;
        b->GetRange(&w, &h);
        b->Blit(m_1c, (m_rc.right - w) / 2, (m_rc.bottom - h) / 2, 0, 0, w, h);
    }
    Flush(&m_rc);
}

extern int g_101fa484[];
class c_GUI_msgQ : public c_GUI_wndQ {
public:
    int OnMsg(int msg, int a, int b);
    int CurButton(int i);                           // 0x100129c0
    int NextButton(int i)
    {
        for (; (unsigned int)i < 4; i++)
            if (m_fc[i])
                return i;
        return CurButton(0);
    }
    int _f0[3];
    int m_fc[4];
    int m_10c;
    int _110[3];
    int m_11c;
};
// FUNCTION: GAME 0x100129e0
int c_GUI_msgQ::OnMsg(int msg, int a, int b)
{
    if (msg == 0x10) {
        switch (a & 0xffff) {
        case 0x1b:
            if (m_10c == 1) {
                Send(0x500000, g_101fa484[NextButton(0)], 0);
                V6();
            } else {
                if (m_11c & 8) {
                    Send(0x500000, 8, 0);
                    V6();
                }
                if (m_11c & 4) {
                    Send(0x500000, 4, 0);
                    V6();
                }
            }
            break;
        case 0xd:
        case 0x20:
            if (m_10c == 1) {
                Send(0x500000, g_101fa484[NextButton(0)], 0);
                V6();
            }
            break;
        }
        return 1;
    }
    return DefMsg(msg, a, b);
}

struct s_REC_hdr { unsigned int m_magic, m_04, m_08, m_size, m_pos, m_type; char m_name[4]; };
struct s_REC_key { int m_00, m_04; char *m_08; };
class c_REC_file {
public:
    int BeginRaw(int *id);
    int Begin(s_REC_key *k);
    char *Put(void *p, unsigned int n)
    {
        char *d;
        if (m_14 + n > m_18) {
            unsigned int g = (m_14 - m_18 + n) >> 12;
            g = (g + 1) * 0x1000;
            if (!VirtualAlloc(m_10 + m_18, g, MEM_COMMIT, PAGE_READWRITE))
                return 0;
            m_18 += g;
        }
        d = m_10 + m_14;
        GAM_CopyMem(d, p, n);
        m_14 += n;
        return d;
    }
    int End()
    {
        if (!m_24)
            return 9;
        if (m_20 & 0x10000000)
            m_24->m_pos = m_14 - m_24->m_size - m_24->m_pos;
        m_24 = 0;
        if (!m_28)
            m_20 &= ~0x10000000;
        return 0;
    }
    int _00[4];
    char *m_10;
    unsigned int m_14;
    unsigned int m_18;
    void *m_1c;
    unsigned int m_20;
    s_REC_hdr *m_24;
    s_REC_hdr *m_28;
};
// FUNCTION: GAME 0x10009870
int c_REC_file::BeginRaw(int *id)
{
    if (m_24 || m_28 && !(m_20 & 0x10000000))
        return 0x10;
    s_REC_hdr *h = (s_REC_hdr *)GAM_AllocDbg(0x1c, "tmp RecordHeader", 0x12341234);
    if (!h)
        return 6;
    h->m_size = 0x18;
    h->m_magic = 0x2e5c2f2e;
    h->m_pos = m_14;
    h->m_type = 2;
    h->m_04 = 0;
    h->m_08 = *id;
    m_24 = (s_REC_hdr *)Put(h, 0x18);
    GAM_FreeDbg(h);
    if (!m_24)
        return 6;
    m_20 |= 0x10000000;
    return 0;
}
// FUNCTION: GAME 0x100095f0
int c_REC_file::Begin(s_REC_key *k)
{
    unsigned int n;
    if (m_24 || m_28 && !(m_20 & 0x10000000))
        return 0x10;
    n = k->m_08 ? GAM_StrLen(k->m_08) : 0;
    s_REC_hdr *h = (s_REC_hdr *)GAM_AllocDbg(n + 0x1c, "tmp RecordHeader", 0x12341234);
    if (!h)
        return 6;
    if (n) {
        n += 0x19;
        GAM_StrCpy(h->m_name, k->m_08);
    } else {
        n = 0x19;
        *(int *)h->m_name = 0;
    }
    h->m_size = n;
    h->m_magic = 0x2e5c2f2e;
    h->m_pos = m_14;
    h->m_type = 1;
    h->m_04 = k->m_00;
    h->m_08 = k->m_04;
    s_REC_hdr *d = (s_REC_hdr *)Put(h, n);
    GAM_FreeDbg(h);
    if (!d)
        return 6;
    int r = GUI_HashSeek(m_1c, m_28, 0, -2, 0);
    if (r) {
        d->m_pos = 0;
        return r;
    }
    m_20 |= 0x10000000;
    m_28 = d;
    return 0;
}
