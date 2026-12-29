// Swarm 51: list insertion, the window base constructor and the message box.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0
int GAM_10023b10(int a, int b, void *c, int d, int e); // 0x10023b10
int GAM_10023b60(int a, int b, int c);              // 0x10023b60
int GAM_10023c90(void *a, int b);                   // 0x10023c90
void GUI_10003190();                                // 0x10003190
int GAM_HeapFree(int a, void *p);                   // 0x100012d0
extern HANDLE g_1077774c;

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_innerItem {
    int m_00, m_04;
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
    int m_14;                       // +0x14
};

struct s_GAM_itemList {
    s_GAM_innerItem **m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep);           // 0x10019990
    unsigned int Insert(s_GAM_innerItem *e, unsigned int i)
    {
        if (i > m_08)
            return 0;
        if (m_08 >= m_04 && !Resize(m_04 + 0x40, 1))
            return 0;
        GAM_MoveMemBack(m_00 + i + 1, m_00 + i, (m_08 - i) * 4);
        m_00[i] = e;
        m_08++;
        return m_08;
    }
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_scroll {
public:
    void Get(s_GUI_scrollInfo *s);                  // 0x10014830
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
    void SetFlagBits(unsigned int f);               // 0x100018f0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

class c_GAM_listInner {
public:
    unsigned int Add(const c_GAM_flag01 &s);        // 0x1000e270
    int Insert(int pos, const c_GAM_flag01 &s);     // 0x1000e670
    int Select(unsigned int i, int on);             // 0x1000dca0
    void MarkDirty();                               // 0x10003170
    int Str_Len(const c_GAM_flag01 &s);
    int RowHeight()
    {
        int h;
        m_20->GetMetric(0x16, &h);
        return h;
    }
    unsigned int VisRows()
    {
        if (m_f0 & 0x80000)
            return (m_18 - m_110) / (unsigned int)(RowHeight() - 1);
        return m_18 / (unsigned int)(RowHeight() - 1);
    }
    void UpdateScroll(unsigned int count)
    {
        s_GUI_scrollInfo si;
        m_12c->Get(&si);
        si.m_page = (float)VisRows();
        si.m_max = (float)count;
        m_12c->SetInfo(&si);
        if (m_12c) {
            m_12c->SetFlagBits(0x20);
            m_104 = 1;
        }
    }

    int _00[6];
    unsigned int m_18;              // +0x18
    int _1c;
    c_GAM_styleR *m_20;             // +0x20
    int _24[12];
    int m_54;                       // +0x54
    int _58[38];
    unsigned int m_f0;              // +0xf0
    unsigned int m_f4;              // +0xf4
    int _f8[3];
    int m_104;                      // +0x104
    int _108[2];
    unsigned int m_110;             // +0x110
    int _114[3];
    s_GAM_itemList m_120;           // +0x120
    c_GAM_scroll *m_12c;            // +0x12c
};

class c_GAM_str {
public:
    int Func_10003e00();                            // 0x10003e00
    char *Get();                                    // 0x10003df0

    unsigned short *m_00;
    int m_04;
};

int GAM_WcsCmp(const char *a, const char *b);       // 0x100232e0

// STUB: GAME 0x1000e270 early return tail and register choice differ
unsigned int c_GAM_listInner::Add(const c_GAM_flag01 &s)
{
    if (!&s)
        return -1;
    s_GAM_innerItem *e = new s_GAM_innerItem;
    if (!e)
        return -1;
    e->m_00 = 0;
    e->m_04 = 0;
    e->m_10 = RowHeight() - 1;
    e->m_08 = s;
    e->m_14 = m_54;
    unsigned int num = m_120.m_08;
    unsigned int pos = num;
    if (m_f0 & 0x10000) {
        for (unsigned int i = 1; i < num; i++) {
            switch (GAM_WcsCmp(((c_GAM_str *)&m_120.m_00[i - 1]->m_08)->Get(),
                               ((c_GAM_str *)&e->m_08)->Get())) {
            case 0:
                break;
            case 1:
                pos = i - 1;
                goto found;
            case 2:
                break;
            }
        }
    }
found:
    if (!m_120.Insert(e, pos)) {
        if (!m_120.Resize(m_120.m_04 + 0x1000, 1))
            return -1;
        m_120.Insert(e, pos);
    }
    num++;
    if (m_120.m_08 > 0 && m_120.m_00[0]->m_10 != -1) {
        if (VisRows() < num)
            UpdateScroll(num);
    }
    unsigned int sel = m_f4;
    if (sel != 0xeeeeeeee && pos <= sel) {
        Select(sel, 0);
        Select(sel + 1, 1);
    }
    MarkDirty();
    return pos;
}

// FUNCTION: GAME 0x1000e670
int c_GAM_listInner::Insert(int pos, const c_GAM_flag01 &s)
{
    if (!((c_GAM_str *)&s)->Func_10003e00())
        return -1;
    s_GAM_innerItem *e = new s_GAM_innerItem;
    if (!e)
        return -1;
    e->m_00 = 0;
    e->m_04 = 0;
    e->m_10 = RowHeight() - 1;
    e->m_08 = s;
    if ((unsigned int)pos > m_120.m_08)
        pos = m_120.m_08;
    if (!m_120.Insert(e, pos)) {
        unsigned int cap = m_120.m_04;
        if (!m_120.Resize(cap + 0x1000, 1))
            return -1;
        m_120.Insert(e, pos);
    }
    unsigned int cnt = m_120.m_08;
    if (cnt > 0 && m_120.m_00[0]->m_10 != -1) {
        if (VisRows() < cnt)
            UpdateScroll(cnt);
    }
    unsigned int sel = m_f4;
    if (sel != 0xeeeeeeee && (unsigned int)pos <= sel) {
        Select(sel, 0);
        Select(sel + 1, 1);
    }
    MarkDirty();
    return pos;
}

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    void *m_18;                     // +0x18
    c_GAM_styleR *m_1c;
    int m_20, m_24;
};

struct s_GAM_styleH {
    int m_00;
    int _04;
    int m_08;
};

class c_GAM_bitmap {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500

    int _00[8];
};

struct s_GAM_wndRef {
    int _00[13];
    int m_34;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660

    int m_04, m_08;
    int m_0c, m_10;
    int m_14, m_18;                 // +0x14
    c_GAM_bitmap *m_1c;             // +0x1c
    s_GAM_styleH *m_20;             // +0x20
    s_GAM_wndRef *m_24;             // +0x24
    int m_28;                       // +0x28
    int m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c;
    int _60;
    int m_64, m_68, m_6c, m_70, m_74, m_78;
    int _7c;
    int m_80;                       // +0x80
    int _84;
    int m_88, m_8c, m_90;
    int m_94[4];                    // +0x94
    int m_a4[3];                    // +0xa4
    int m_b0[2];                    // +0xb0
    int m_b8, m_bc, m_c0, m_c4, m_c8, m_cc;
    int _d0[2];
    int m_d8, m_dc, m_e0, m_e4;
    int _e8[2];

    c_GAM_styleR *Style() { return (c_GAM_styleR *)m_20; }
};

// STUB: GAME 0x100012f0 zero register choice and store order
c_GAM_wnd::c_GAM_wnd(s_GAM_rcInit *p)
{
    m_0c = 0;
    m_10 = 0;
    m_14 = p->m_08;
    m_18 = p->m_0c;
    m_04 = p->m_00;
    m_08 = p->m_04;
    m_cc = 1;
    m_c8 = 0;
    m_c4 = 0;
    m_e0 = 0;
    m_c0 = 1;
    m_28 = p->m_14 | 0xa0;
    m_24 = (s_GAM_wndRef *)p->m_18;
    m_20 = (s_GAM_styleH *)p->m_1c;
    m_1c = 0;
    m_d8 = 0;
    m_b8 = 0;
    m_bc = 0;
    if (!(m_28 & 0x800))
        m_1c = new c_GAM_bitmap(m_14, m_18);
    m_34 = GAM_10023c90(GUI_10003190, 0);
    m_e4 = GAM_10023c90(GAM_HeapFree, 0);
    int id = p->m_10;
    if (!id)
        id = m_20->m_08 = m_20->m_08 + 1;
    m_dc = id;
    s_GAM_styleH *st = m_20;
    if (!GAM_10023b60(st->m_00, id, 0))
        LG(3, "!Window ID is alredy used");
    else
        GAM_10023b10(st->m_00, id, this, -2, 0);
    if (m_24)
        GAM_10023b10(m_24->m_34, (int)this, 0, -1, 0);
    Style()->GetMetric(0x1a, &m_2c);
    Style()->GetMetric(0x1b, &m_30);
    Style()->GetMetric(0x1c, &m_38);
    Style()->GetMetric(0x1d, &m_3c);
    Style()->GetMetric(0x1e, &m_40);
    Style()->GetMetric(0x22, &m_44);
    Style()->GetMetric(0x23, &m_48);
    Style()->GetMetric(8, &m_4c);
    Style()->GetMetric(9, &m_50);
    Style()->GetMetric(0xa, &m_54);
    Style()->GetMetric(0xb, &m_5c);
    Style()->GetMetric(0xd, &m_64);
    Style()->GetMetric(0xe, &m_68);
    Style()->GetMetric(0xf, &m_58);
    Style()->GetMetric(0x10, &m_6c);
    Style()->GetMetric(0, &m_70);
    Style()->GetMetric(1, &m_80);
    Style()->GetMetric(3, &m_88);
    Style()->GetMetric(4, &m_8c);
    Style()->GetMetric(5, &m_90);
    Style()->GetMetric(6, &m_74);
    Style()->GetMetric(7, &m_78);
    memset(m_94, 0, 36);
    Style()->GetMetric(0x11, m_94);
    Style()->GetMetric(0x11, m_a4);
    Style()->GetMetric(0x11, m_b0);
    if (p->m_20) {
        int a = p->m_20;
        int b = p->m_24;
        int *x = (int *)HeapAlloc(g_1077774c, 0, 8);
        if (x) {
            x[0] = a;
            x[1] = b;
            if (GAM_10023b10(m_e4, a, x, -1, 0))
                HeapFree(g_1077774c, 0, x);
        }
    }
}
