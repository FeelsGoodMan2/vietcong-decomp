// Swarm 48: scroll bars of a picture window, caption layout and the row control ctor.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_TwoValMsg(int id, class c_GAM_twoVal *n, unsigned int msg, int v); // 0x10003f50
int GAM_Btn4Msg(int id, class c_GAM_btn4 *n, int msg); // 0x100126b0
int GAM_10013210(int id, void *n, int msg);         // 0x10013210

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    class c_GAM_wnd *m_18;          // +0x18
    void *m_1c;
    void *m_20;                     // +0x20
    void *m_24;
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

struct s_GAM_rangeCfg {
    int m_0, m_4, m_8, m_c, m_10, m_14;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void Release();                                 // 0x100018a0
    void MarkDirty();                               // 0x10003170
    void Func_100028c0();                           // 0x100028c0
    int Get20();                                    // 0x10002740
    void Set30(int v);                              // 0x100019f0
    void SetId(int id);                             // 0x100019c0
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70

    int _04[4];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    unsigned int m_2c;              // +0x2c
    int m_30;                       // +0x30
    int _34[8];
    int m_54;                       // +0x54
    int _58[38];
};

class c_GAM_w82d8 : public c_GAM_wnd {
public:
    c_GAM_w82d8(s_GAM_rcInit *p);                   // 0x10014660
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760

    int _f0[20];
};

class c_GUI_picS : public c_GAM_wnd {
public:
    void Tile(int w, int h, int fl);

    c_GAM_w82d8 *m_f0;              // +0xf0
    c_GAM_w82d8 *m_f4;              // +0xf4
    int m_f8, m_fc;                 // +0xf8
    int _100[3];
    int m_10c, m_110;               // +0x10c
};

// FUNCTION: GAME 0x100043c0
void c_GUI_picS::Tile(int w, int h, int fl)
{
    if (m_f0) {
        m_f0->Release();
        m_f0 = 0;
    }
    if (m_f4) {
        m_f4->Release();
        m_f4 = 0;
    }
    if (fl & 0x10) {
        int sz;
        m_20->GetMetric(0x16, &sz);
        int vw = m_14;
        int vh = m_18;
        if (w > vw)
            vh -= sz;
        if (h > vh)
            vw -= sz;
        if (w > vw && vh == m_18)
            vh -= sz;
        if (vw != m_14 || vh != m_18) {
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof s);
            s.m_18 = this;
            s.m_1c = m_20;
            s.m_10 = 0;
            s.m_20 = GAM_TwoValMsg;
            s.m_24 = this;
            s_GUI_scrollInfo si;
            GAM_ZeroMem(&si, sizeof si);
            si.m_min = 0;
            int page;
            if (vw != m_14) {
                s.m_00 = vw;
                s.m_04 = 0;
                s.m_08 = sz;
                s.m_0c = vh;
                if (m_2c & 0x80000000) {
                    if (vh != m_18)
                        page = vh - 1;
                    else
                        page = vh - 2;
                } else {
                    page = vh;
                }
                m_f4 = new c_GAM_w82d8(&s);
                si.m_max = (float)h;
                si.m_flags = 2;
                si.m_page = (float)page;
                si.m_pos = (float)m_fc;
                si.m_step = (float)m_110;
                m_f4->SetInfo(&si);
            }
            if (vh != m_18) {
                s.m_0c = sz;
                s.m_00 = 0;
                s.m_04 = vh;
                s.m_08 = vw;
                if (m_2c & 0x80000000) {
                    if (vw != m_14)
                        page = vw - 1;
                    else
                        page = vw - 2;
                } else {
                    page = vw;
                }
                m_f0 = new c_GAM_w82d8(&s);
                si.m_max = (float)w;
                si.m_flags = 1;
                si.m_page = (float)page;
                si.m_pos = (float)m_f8;
                si.m_step = (float)m_10c;
                m_f0->SetInfo(&si);
            }
        }
    }
}

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);                   // 0x10015760
};

class c_GAM_w8334 : public c_GAM_wnd {
public:
    c_GAM_w8334(s_GAM_rcInit *p);                   // 0x10014ed0
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090

    int _f0[16];
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0

    int _f0[9];
};

class c_GAM_w827c : public c_GAM_wnd {
public:
    void Place(RECT *a, RECT *b);

    c_GAM_w8360 *m_f0;              // +0xf0
    c_GAM_w8334 *m_f4;              // +0xf4
    int m_f8, m_fc;                 // +0xf8
    int m_100, m_104, m_108, m_10c, m_110; // +0x100
};

// STUB: GAME 0x10013750 store order of the range record
void c_GAM_w827c::Place(RECT *a, RECT *b)
{
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_10 = 0;
    s.m_24 = this;
    s.m_20 = GAM_10013210;
    s.m_18 = this;
    s.m_1c = m_20;
    if (!m_f0) {
        *(RECT *)&s = *a;
        m_f0 = new c_GAM_w8360(&s);
        m_f0->Set30(m_30);
        m_f0->SetSlot2(1, m_54);
    }
    if (!m_f4 && b->right > 0 && b->bottom > 0) {
        *(RECT *)&s = *b;
        m_f4 = new c_GAM_w8334(&s);
        s_GAM_rangeCfg c;
        GAM_ZeroMem(&c, sizeof c);
        c.m_8 = m_104;
        c.m_4 = m_100;
        c.m_10 = m_10c;
        c.m_c = m_108;
        c.m_14 = m_110;
        c.m_0 = 1;
        m_f4->SetCfg(&c);
    } else if (m_f4) {
        m_f4->Release();
        m_f4 = 0;
    }
}

struct s_GAM_zero4 {
    int m_00;
};

class c_GAM_w8224 : public c_GAM_wnd {
public:
    c_GAM_w8224(s_GAM_rcInit *p) : c_GAM_wnd(p)
    {
        m_100 = 0;
        m_110 = 0;
        GAM_ZeroMem(&m_114, 4);
        MarkDirty();
    }
    virtual ~c_GAM_w8224();

    int _f0[4];
    int m_100;                      // +0x100
    int _104[3];
    int m_110;                      // +0x110
    int m_114;                      // +0x114
};

class c_GAM_w8250 : public c_GAM_wnd {
public:
    c_GAM_w8250(s_GAM_rcInit *p);
    virtual ~c_GAM_w8250();

    c_GAM_w80ac *m_f0;              // +0xf0
    c_GAM_w8360 *m_f4;              // +0xf4
    c_GAM_w8224 *m_f8;              // +0xf8
    int m_fc[4];                    // +0xfc
    int _10c;
    int m_110;                      // +0x110
    int m_114;                      // +0x114
    int m_118;                      // +0x118
};

// STUB: GAME 0x10012710 slot and register order in the last record update
c_GAM_w8250::c_GAM_w8250(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
        m_28 |= 0x800;
    }
    m_28 |= 0x80;
    m_f0 = 0;
    m_f4 = 0;
    GAM_ZeroMem(m_fc, sizeof m_fc);
    int *hp = &m_114;
    if (!p->m_18) {
        m_118 = 6;
        *hp = 0xe;
    } else {
        c_GAM_styleR *st = (c_GAM_styleR *)p->m_18->Get20();
        st->GetMetric(0x18, &m_110);
        st->GetMetric(0x19, hp);
        m_118 = *hp - 2;
    }
    int w;
    m_20->GetMetric(0x16, &w);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_18 = this;
    s.m_1c = m_20;
    s.m_20 = GAM_Btn4Msg;
    s.m_24 = this;
    s.m_10 = 0;
    s.m_08 = m_14;
    s.m_0c = w;
    m_f8 = new c_GAM_w8224(&s);
    m_f8->SetSlot3(0, -1);
    s.m_04 = w - 1;
    s.m_0c = m_18 - s.m_04;
    m_f0 = new c_GAM_w80ac(&s);
    m_f0->SetSlot2(1, m_54);
    s.m_00 += m_118;
    s.m_04 += m_118;
    s.m_08 -= m_118 * 2;
    s.m_0c -= m_118 * 2 + *hp;
    m_f4 = new c_GAM_w8360(&s);
    m_f4->SetId(0);
    m_f4->SetSlot2(1, 0);
    m_f4->Set30(0x80000000);
    Func_100028c0();
}
