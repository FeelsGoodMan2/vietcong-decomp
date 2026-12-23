// Swarm 51: message box, the multiplayer join dialog and a slider list constructor.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrToWcs(unsigned short *dst, const char *src);         // 0x100239b0
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
int GAM_SliderCb(int a, void *w, int msg, int v);   // 0x100196d0
void GAM_10103990();                                // 0x10103990
extern char g_1071c680[];
extern int g_1071c0d0;
extern unsigned short g_10208800[];

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_font : public c_GAM_ref8 {
public:
    int Func_10007680(const unsigned short *s, void *rc, int f);  // 0x10007680
    int Func_10008440(const unsigned short *s, int w);            // 0x10008440
};

class c_GAM_bitmap;

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    void *m_18;                     // +0x18
    c_GAM_styleR *m_1c;
    void *m_20;
    void *m_24;
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void MarkDirty();                               // 0x10003170
    void GetSize(int *a, int *b);                   // 0x10003010
    c_GAM_styleR *Get20();                          // 0x10002740
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetId(int id);                             // 0x100019c0
    void Set30(int v);                              // 0x100019f0
    int AddPair(int a, int b);                      // 0x10002750
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70
    int GetSlot2(unsigned int i, int *out);         // 0x10002ff0

    int _04[5];
    int m_18;                       // +0x18
    int _1c;
    c_GAM_styleR *m_20;             // +0x20
    int _24[11];
    int m_50;                       // +0x50
    int _54;
    int m_58;                       // +0x58
    int _5c[2];
    int m_64;                       // +0x64
    int _68;
    int m_6c, m_70;                 // +0x6c
    int _74[6];
    int m_8c;                       // +0x8c
    int _90[24];
};

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0

    int _f0[22];
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170

    int _f0[9];
};

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);                   // 0x10015760
};

class c_GAM_w8250 : public c_GAM_wnd {
public:
    c_GAM_w8250(s_GAM_rcInit *p);                   // 0x10012710
    void SetButtons(unsigned int mask);             // 0x10012ad0

    int _f0;
    c_GAM_wnd *m_f4;                // +0xf4
    c_GAM_wnd *m_f8;                // +0xf8
    int _fc[9];
};

// STUB: GAME 0x10012c70 message box layout; register allocation not matched
c_GAM_w8250 *GAM_MsgBox(c_GAM_wnd *w, unsigned short *text, unsigned short *cap, unsigned int buttons, int d)
{
    int num = 0;                    // number of buttons, later the height of the caption
    c_GAM_font *font = 0;
    int sw, sh;
    w->GetSize(&sw, &sh);
    if (buttons & 1)
        num = 1;
    if (buttons & 2)
        num++;
    if (buttons & 4)
        num++;
    if (buttons & 8)
        num++;
    int gap, m19;
    int bw;
    if (!w) {
        gap = 6;
        m19 = 0xe;
    } else {
        c_GAM_styleR *st = w->Get20();
        st->GetMetric(0x18, &bw);
        st->GetMetric(0x19, &m19);
        gap = m19 - 2;
    }
    int rowh;
    w->Get20()->GetMetric(0x16, &rowh);
    int width = (bw + gap) * num;
    int margin = gap * 2;
    width -= gap;
    int tw;
    if (!w->Get20()->GetMetric(0x11, &font)) {
        s_GAM_box rc;
        if (text) {
            GAM_ZeroMem(&rc, sizeof rc);
            font->Func_10007680(text, &rc, 5);
            tw = rc.w;
            if (tw + margin > sw)
                tw = sw - margin;
        } else
            tw = 0;
        if (tw + margin > sw)
            tw = sw - margin;
        int cw;
        if (cap) {
            GAM_ZeroMem(&rc, sizeof rc);
            font->Func_10007680(cap, &rc, 5);
            cw = rc.w;
            if (margin + cw > sw) {
                cw = sw - margin;
                num = font->Func_10008440(cap, cw);
            } else
                num = rc.h;
        } else {
            cw = 0;
            num = 0;
        }
        if (cw > width)
            width = cw;
        if (tw > width)
            width = tw;
    }
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    width += margin;
    s.m_rc.x = (sw - width) / 2;
    s.m_rc.w = width;
    int height = margin + num + rowh + m19 - 1;
    s.m_rc.h = height;
    s.m_rc.y = (sh - height) / 2;
    s.m_18 = w;
    s.m_1c = w->Get20();
    s.m_14 = 0x200;
    c_GAM_w8250 *box = new c_GAM_w8250(&s);
    if (d)
        box->AddPair(d, (int)box);
    box->m_f8->SetTextW(text);
    box->SetTextW(cap);
    box->m_f4->SetTextW(cap);
    box->SetButtons(buttons);
    if (font)
        font->Release();
    return box;
}

class c_GAM_w89cc : public c_GAM_wnd {
public:
    c_GAM_w89cc(s_GAM_rcInit *p, int a);
    virtual ~c_GAM_w89cc();
    void Layout();                                  // 0x101044a0

    c_GAM_w80e8 *m_f0;              // +0xf0
    int m_f4;                       // +0xf4
    c_GAM_w80ac *m_f8;              // +0xf8
    c_GAM_w8360 *m_fc;              // +0xfc
    int m_100;                      // +0x100
    s_GAM_box m_104;                // +0x104
    s_GAM_box m_114;                // +0x114
    s_GAM_box m_124;                // +0x124
    s_GAM_box m_134;                // +0x134
    s_GAM_box m_144;                // +0x144
    c_GAM_bitmap *m_154;            // +0x154
    int m_158, m_15c, m_160, m_164;
    int m_168;                      // +0x168
    int m_16c;
};

// FUNCTION: GAME 0x101039b0
c_GAM_w89cc::c_GAM_w89cc(s_GAM_rcInit *p, int a) : c_GAM_wnd(p), m_168(a)
{
    m_154 = 0;
    m_15c = 0;
    m_158 = 0;
    m_164 = 0;
    m_16c = 0;
    m_f4 = 0;
    m_100 = 0;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_20 = (void *)GAM_10103990;
    s.m_24 = this;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_rc = m_104;
    m_f0 = new c_GAM_w80e8(&s);
    m_f0->SetTextW(WTXT_Get(0x181a));
    m_f0->ClrFlagBits(0x20);
    if (m_168) {
        s.m_rc = m_124;
        m_f8 = new c_GAM_w80ac(&s);
        m_f8->SetId(0);
        s_GUI_bmpSet t;
        GAM_ZeroMem(&t, sizeof t);
        t.m_04 = m_154;
        t.m_08 = 0;
        t.m_00 = 0;
        m_f8->SetBitmap(&t);
    }
    s.m_rc = m_134;
    m_fc = new c_GAM_w8360(&s);
    m_fc->SetId(0);
    m_fc->SetSlot2(1, 0);
    m_fc->SetSlot3(0, m_8c);
    m_fc->Set30(0x30);
    unsigned short host[260];
    unsigned short text[1024];
    GAM_StrToWcs(host, g_1071c680);
    GAM_WSprintf(text, g_10208800, WTXT_Get(0x1807), host, g_1071c0d0);
    m_fc->SetTextW(text);
    MarkDirty();
    m_15c = 1;
}

struct s_GAM_pairE {
    int m_00, m_04;
};

struct s_GAM_el16 {
    int m_00;
    int m_04;
    c_GAM_flag01 m_08;
    s_GAM_el16 &operator=(const s_GAM_el16 &o);     // 0x10019960
};

struct s_GAM_arr16 {
    s_GAM_el16 *m_00;
    unsigned int m_04;
    unsigned int m_08;

    s_GAM_arr16()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_arr16() { delete m_00; }
    int Grow(unsigned int n, int keep);             // 0x10019800
    unsigned int Insert(s_GAM_el16 *e, unsigned int i); // 0x10019770
    unsigned int InsertI(s_GAM_el16 *e, unsigned int i)
    {
        if (i > m_08)
            return 0;
        if (m_08 >= m_04 && !Grow(m_04 + 0x40, 1))
            return 0;
        GAM_MoveMemBack(m_00 + i + 1, m_00 + i, (m_08 - i) * 16);
        m_00[i] = *e;
        m_08++;
        return m_08;
    }
    void Add(s_GAM_el16 *e, unsigned int i)
    {
        if (!InsertI(e, i)) {
            if (Grow(m_04 + 0x10, 1))
                Insert(e, i);
        }
    }
    static void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0
};

struct s_GAM_ptrArrV {
    int *m_00;
    unsigned int m_04;
    unsigned int m_08;

    s_GAM_ptrArrV()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_ptrArrV() { delete m_00; }
    int Resize(unsigned int n, int keep);           // 0x10019990
};

class c_GAM_w82d8 : public c_GAM_wnd {
public:
    c_GAM_w82d8(s_GAM_rcInit *p);                   // 0x10014660
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
};

class c_GAM_w83b8 : public c_GAM_wnd {
public:
    c_GAM_w83b8(s_GAM_rcInit *p);
    virtual ~c_GAM_w83b8();

    int m_f0, m_f4, m_f8, m_fc;     // +0xf0
    int m_100, m_104, m_108, m_10c; // +0x100
    s_GAM_ptrArrV m_110;            // +0x110
    s_GAM_arr16 m_11c;              // +0x11c
    s_GAM_ptrArrV m_128;            // +0x128
    c_GAM_w82d8 *m_134;             // +0x134
    int m_138, m_13c, m_140, m_144, m_148, m_14c, m_150;
};

// STUB: GAME 0x100164b0 array insert register allocation
c_GAM_w83b8::c_GAM_w83b8(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_128.Resize(0x400, 1);
    m_110.Resize(0x400, 1);
    m_11c.Grow(0x10, 1);
    for (unsigned int i = 0; i < m_110.m_04; i++)
        m_110.m_00[i] = 0;
    s_GAM_el16 e;
    e.m_00 = p->m_rc.w;
    e.m_04 = 2;
    m_11c.Add(&e, m_11c.m_08);
    m_10c = 0;
    MarkDirty();
    GetSlot2(0, &m_138);
    GetSlot2(4, &m_140);
    m_13c = m_70;
    m_148 = m_58;
    m_144 = m_50;
    m_14c = m_6c;
    m_150 = m_64;
    m_108 = 0;
    m_104 = -1;
    m_f0 = 0;
    m_f4 = -1;
    m_f8 = 0;
    m_20->GetMetric(0x16, &m_fc);
    m_fc -= 2;
    m_100 = m_fc - 1;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    int h;
    m_20->GetMetric(0x16, &h);
    s.m_rc.x = p->m_rc.w - h;
    s.m_rc.h = p->m_rc.h;
    s.m_rc.y = 0;
    s.m_rc.w = h;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_1c = p->m_1c;
    m_134 = new c_GAM_w82d8(&s);
    s_GUI_scrollInfo si;
    si.m_min = 0;
    si.m_page = 0;
    si.m_max = 0;
    si.m_pos = 0;
    si.m_flags = 2;
    si.m_step = 1.0f;
    m_134->SetInfo(&si);
    m_134->AddPair((int)GAM_SliderCb, (int)this);
    MarkDirty();
}
