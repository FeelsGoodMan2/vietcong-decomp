// GUI library, part 3: scroll bars, table columns, tab switching, spinners, key state mask, stock texts.
#include <windows.h>
#include <math.h>
#include <string.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_100896b0(unsigned long magic, char *name);  // 0x100896b0
void GUI_SetStockText(int id, const char *s);       // 0x10013020
int GUI_Sprintf(char *out, const char *f, ...);     // 0x10023370
extern char g_1021e8fc[];
// GLOBAL: GAME 0x1021e908
char g_1021e908[0x2eec];

// FUNCTION: GAME 0x100130d0
int GUI_InitTexts()
{
    GAM_100896b0(0x88447374, "GUI_MultiLanguage");
    GAM_ZeroMem(g_1021e908, 0x2eec);
    GUI_SetStockText(1000, g_1021e8fc);
    GUI_SetStockText(1, "Ok");
    GUI_SetStockText(2, "Cancel");
    GUI_SetStockText(3, "Retry");
    GUI_SetStockText(4, "Yes");
    GUI_SetStockText(5, "No");
    GUI_SetStockText(6, "Back");
    GUI_SetStockText(7, "Previous");
    GUI_SetStockText(8, "Next");
    GUI_SetStockText(9, "I agree");
    GUI_SetStockText(0x100, "free");
    GUI_SetStockText(0x101, "unknown");
    GUI_SetStockText(0x102, "removable");
    GUI_SetStockText(0x103, "fixed");
    GUI_SetStockText(0x104, "network");
    GUI_SetStockText(0x105, "CD_ROM");
    GUI_SetStockText(0x106, "RAM drive");
    return 0;
}

// FUNCTION: GAME 0x10012340
unsigned int GUI_GetKeyMask()
{
    unsigned int f = 0;
    if (GetKeyState(VK_LSHIFT) & 0x8000)
        f = 0x80000000;
    if (GetKeyState(VK_RSHIFT) & 0x8000)
        f |= 0x40000000;
    if (GetKeyState(VK_LCONTROL) & 0x8000)
        f |= 0x20000000;
    if (GetKeyState(VK_RCONTROL) & 0x8000)
        f |= 0x10000000;
    if (GetKeyState(VK_LMENU) & 0x8000)
        f |= VK_LMENU;
    if (GetKeyState(VK_RMENU) & 0x8000)
        f |= VK_RMENU;
    if (GetKeyState(VK_CAPITAL) & 1)
        f |= 0x800000;
    if (GetKeyState(VK_NUMLOCK) & 1)
        f |= 0x400000;
    if (GetKeyState(VK_SCROLL) & 1)
        f |= 0x200000;
    if (f & 0xc0000000)
        f |= 0x80000;
    if (f & 0x30000000)
        f |= 0x40000;
    if (f & 0xc000000)
        f |= 0x20000;
    return f;
}

class c_GUI_style {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

struct s_GUI_slideInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_step;
    unsigned int m_flags;
};

class c_GUI_wnd {
public:
    void Show(unsigned int f);                      // 0x100018f0
    void Redraw();                                  // 0x10003170
    int Send(int msg, int a, int b);                // 0x100027c0
    void SetText(const char *s);                    // 0x10002ba0

    int _00[3];
    RECT m_rc;                      // +0x0c
    int _1c;
    c_GUI_style *m_style;           // +0x20
    int _24[2];
    unsigned int m_flags;           // +0x2c
    unsigned char _30[0xc0];
};

class c_GUI_scroll : public c_GUI_wnd {
public:
    void Recalc();                                  // 0x10013c10
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
    int SetSlide(s_GUI_slideInfo *s);               // 0x10014b60
    void GetInfo(s_GUI_scrollInfo *s);              // 0x10014830

    int _f0[3];
    float m_min;                    // +0xfc
    float m_max;
    float m_pos;
    float m_step;
    float m_page;
    float m_110;
    int _114[7];
    unsigned int m_130;
    int _134[2];
    int m_13c;
};

// FUNCTION: GAME 0x10014760
int c_GUI_scroll::SetInfo(s_GUI_scrollInfo *s)
{
    if (s->m_min > s->m_max)
        return 5;
    if (s->m_pos < s->m_min)
        s->m_pos = s->m_min;
    if (s->m_max - s->m_page < s->m_pos)
        s->m_pos = s->m_max - s->m_page;
    m_min = s->m_min;
    m_max = s->m_max;
    m_page = s->m_page;
    m_pos = s->m_pos;
    m_step = s->m_step;
    int fl = s->m_flags;
    if ((m_130 ^ fl) & 3)
        m_13c = 1;
    if (s->m_flags & 1)
        m_130 = m_130 & ~2 | 1;
    if (s->m_flags & 2)
        m_130 = m_130 & ~1 | 2;
    Recalc();
    Redraw();
    return 0;
}

// FUNCTION: GAME 0x10014b60
int c_GUI_scroll::SetSlide(s_GUI_slideInfo *s)
{
    if (s->m_min > s->m_max)
        return 5;
    if (s->m_pos < s->m_min)
        s->m_pos = s->m_min;
    if (s->m_pos > s->m_max)
        s->m_pos = s->m_max;
    if (s->m_max - s->m_min < s->m_step)
        s->m_step = s->m_max - s->m_min;
    m_min = s->m_min;
    m_max = s->m_max;
    m_pos = s->m_pos;
    float st = s->m_step;
    m_110 = st;
    if (st == 0.0f)
        st = (m_max - m_min) * 0.01f;
    m_step = st;
    if (s->m_flags & 1)
        m_130 = m_130 & ~2 | 1;
    if (s->m_flags & 2)
        m_130 = m_130 & ~1 | 2;
    if (s->m_flags & 4)
        m_130 |= 4;
    Recalc();
    Redraw();
    return 0;
}

class c_GUI_spin : public c_GUI_wnd {
public:
    int OnNotify(int from, int msg, int val, int unused); // 0x10013580

    c_GUI_wnd *m_edit;              // +0xf0
    int m_child;
    int _f8[4];
    int m_val;                      // +0x108
};

// FUNCTION: GAME 0x10013580
int c_GUI_spin::OnNotify(int from, int msg, int val, int unused)
{
    char s[20];
    int r = 0;
    switch (msg) {
    case 0xa02:
        if (from == m_child) {
            m_val = val;
            Send(0xd01, val, 0);
            if (m_edit) {
                GUI_Sprintf(s, "%d", m_val);
                m_edit->SetText(s);
            }
            r = 1;
        }
        break;
    case 0xa01:
        if (from == m_child) {
            m_val = val;
            Send(0xd01, val, 0);
            if (m_edit) {
                GUI_Sprintf(s, "%d", m_val);
                m_edit->SetText(s);
            }
            r = 1;
        }
        break;
    }
    return r;
}

class c_GUI_combo : public c_GUI_wnd {
public:
    void Layout(RECT *a, RECT *b);                  // 0x10013660

    int _f0[3];
    int m_dir;                      // +0xfc
};

// FUNCTION: GAME 0x10013660
void c_GUI_combo::Layout(RECT *a, RECT *b)
{
    int w;
    m_style->GetMetric(0x16, &w);
    int border = m_flags >> 31;
    switch (m_dir) {
    case 1:
        a->left = w - border;
        a->top = 0;
        a->right = m_rc.right - a->left;
        a->bottom = m_rc.bottom;
        b->left = 0;
        b->top = 0;
        b->right = w;
        b->bottom = m_rc.bottom;
        break;
    case 2:
        a->left = 0;
        a->top = 0;
        a->right = border - w + m_rc.right;
        a->bottom = m_rc.bottom;
        b->left = m_rc.right - w;
        b->top = 0;
        b->right = w;
        b->bottom = m_rc.bottom;
        break;
    case 3:
    case 4:
        break;
    default:
        *a = m_rc;
        b->left = 0;
        b->top = 0;
        b->right = 0;
        b->bottom = 0;
        break;
    }
}

class c_GUI_font {
public:
    int Acquire();                                  // 0x100054e0
    int Release();                                  // 0x100054f0
};

template <class T> class c_GUI_arr {
public:
    int Resize(unsigned int n)
    {
        if (n == m_max)
            return 1;
        T *p;
        if (n) {
            p = (T *)operator new((n + 1) * sizeof(T));
            if (!p)
                return 0;
            int k = n < m_max ? n : m_max;
            for (int i = 0; i < k; i++)
                p[i] = m_data[i];
            if (m_num > n)
                m_num = n;
        } else
            p = 0;
        operator delete(m_data);
        m_max = n;
        m_data = p;
        return 1;
    }
    int Add(T v)
    {
        if (m_num >= m_max)
            if (!Resize(m_max + 0x40))
                return 0;
        m_data[m_num] = v;
        m_num++;
        return 1;
    }

    T *m_data;
    unsigned int m_max;
    unsigned int m_num;
};

struct s_GUI_cell {
    void Mark(int on)
    {
        unsigned int f = m_flags;
        if (on)
            f |= 1;
        else
            f &= ~1;
        m_flags = f;
    }

    unsigned int m_flags;
    int _04[4];
    c_GUI_arr<c_GUI_font *> m_icons; // +0x14
};
struct s_GUI_row {
    s_GUI_cell **m_cells;
};

class c_GUI_table : public c_GUI_wnd {
public:
    int AddIcon(unsigned int row, unsigned int col, c_GUI_font *f); // 0x10017c90
    int SetIcon(unsigned int row, unsigned int col, int i, c_GUI_font *f); // 0x10017df0
    int Select(int row, int on, int scroll);        // 0x10017ef0

    unsigned short m_mode;          // +0xf0
    short _f2;
    int m_sel;
    unsigned int m_top;             // +0xf8
    int _fc[5];
    s_GUI_row **m_rows;             // +0x110
    int _114;
    unsigned int m_numRows;         // +0x118
    int _11c[2];
    unsigned int m_numCols;         // +0x124
    int _128[3];
    c_GUI_scroll *m_bar;            // +0x134
};

// FUNCTION: GAME 0x10017c90
int c_GUI_table::AddIcon(unsigned int row, unsigned int col, c_GUI_font *f)
{
    if (row >= m_numRows || col >= m_numCols)
        return -1;
    f->Acquire();
    m_rows[row]->m_cells[col]->m_icons.Add(f);
    Redraw();
    return 0;
}

static __forceinline int GUI_SetIconCell(c_GUI_table *self, unsigned int row, unsigned int col, int i, c_GUI_font *f)
{
    if (!f) {
        if (self->m_rows[row]->m_cells[col]->m_icons.m_data[i])
            self->m_rows[row]->m_cells[col]->m_icons.m_data[i]->Release();
        self->m_rows[row]->m_cells[col]->m_icons.m_data[i] = 0;
        self->Redraw();
        return 1;
    }
    f->Acquire();
    if (self->m_rows[row]->m_cells[col]->m_icons.m_data[i])
        self->m_rows[row]->m_cells[col]->m_icons.m_data[i]->Release();
    self->m_rows[row]->m_cells[col]->m_icons.m_data[i] = f;
    self->Redraw();
    return 1;
}

// FUNCTION: GAME 0x10017df0
int c_GUI_table::SetIcon(unsigned int row, unsigned int col, int i, c_GUI_font *f)
{
    if (row < m_numRows && col < m_numCols)
        return GUI_SetIconCell(this, row, col, i, f);
    return 0;
}

// FUNCTION: GAME 0x10017ef0
int c_GUI_table::Select(int row, int on, int scroll)
{
    int old;
    if (row == -1) {
        old = m_sel;
        m_sel = -1;
        Redraw();
        return old;
    }
    if ((unsigned int)row < m_numRows) {
        if (m_mode != 1) {
            unsigned int i = 0;
            for (; i < m_numCols; i++) {
                s_GUI_cell *c = m_rows[row]->m_cells[i];
                if (c) {
                    if (on)
                        c->m_flags |= 1;
                    else
                        c->m_flags &= ~1;
                }
            }
        }
        old = m_sel;
        m_sel = row;
        if (scroll) {
            s_GUI_scrollInfo s;
            m_bar->GetInfo(&s);
            unsigned int top = m_top;
            unsigned int page = (unsigned int)s.m_page;
            if (page + top <= (unsigned int)row) {
                if (page) {
                    m_top = row - page + 1;
                    s.m_pos = (float)m_top;
                }
                m_bar->SetInfo(&s);
            } else if (top > (unsigned int)row) {
                m_top = row;
                s.m_pos = (float)m_top;
                m_bar->SetInfo(&s);
            }
        }
        Redraw();
        return old;
    }
    return -1;
}

class c_GAM_curve2 {
public:
    float Eval(float a, float t);                   // 0x1001fff0
    void Build(float a);                            // 0x100200a0

    int _00[13];
    int m_num;                      // +0x34
    float *m_pts;
    float m_pow;
};

// FUNCTION: GAME 0x1001fff0
float c_GAM_curve2::Eval(float t, float a)
{
    Build(a);
    float x;
    if (m_pow < 0.0f)
        x = 1.0f - (float)pow(1.0f - t, -m_pow);
    else
        x = (float)pow(t, m_pow);
    x *= (unsigned int)(m_num - 1);
    int i = (int)x;
    if (i >= m_num - 1)
        return m_pts[m_num - 1];
    return (m_pts[i + 1] - m_pts[i]) * (x - i) + m_pts[i];
}

struct s_GUI_line {
    int _00[4];
    int m_h;
};
class c_GUI_text {
public:
    int GetHeight(int *out);                        // 0x10007640
};
class c_GUI_memo : public c_GUI_wnd {
public:
    int SetFont(c_GUI_text *f);                     // 0x1000e130

    unsigned int m_f0;
    int _f4[4];
    int m_104;
    int _108[2];
    int m_110;
    int _114[2];
    c_GUI_text *m_font;             // +0x11c
    s_GUI_line **m_lines;
    int _124;
    unsigned int m_num;             // +0x128
    c_GUI_scroll *m_bar;
};

// FUNCTION: GAME 0x1000e130
int c_GUI_memo::SetFont(c_GUI_text *f)
{
    int sz[2];
    s_GUI_scrollInfo s;
    if (!f)
        return -1;
    m_font = f;
    f->GetHeight(sz);
    int n = m_num;
    int total = n;
    for (int i = 0; i < n; i++)
        if ((unsigned int)i < m_num)
            m_lines[i]->m_h = sz[0];
    n -= (unsigned int)m_rc.bottom / (unsigned int)sz[0];
    if (n > 1) {
        m_bar->GetInfo(&s);
        unsigned int page;
        if (m_f0 & 0x80000) {
            m_style->GetMetric(0x16, (int *)&f);
            page = (unsigned int)(m_rc.bottom - m_110) / (unsigned int)((int)f - 1);
        } else {
            int w2;
            m_style->GetMetric(0x16, &w2);
            page = (unsigned int)m_rc.bottom / (unsigned int)(w2 - 1);
        }
        s.m_page = (float)page;
        s.m_max = (float)total;
        m_bar->SetInfo(&s);
        if (m_bar) {
            m_bar->Show(0x20);
            m_104 = 1;
        }
    }
    return 0;
}
