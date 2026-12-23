// Swarm 48: constructors and destructors of window classes (page, item list, memo, arrow set).
#include <windows.h>
#include <string.h>

__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float t);
void GAM_ZeroMem(void *p, unsigned int n);                              // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n);           // 0x100231b0
int GAM_ValNodeMsg(int id, class c_GAM_valNode *n, unsigned int msg, int v); // 0x1000f4f0

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
    void Set14(int v);                              // 0x100060f0
    int Func_10005b00(int a, int b, int c, int d);  // 0x10005b00
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    int Get(int key, void *out);                    // 0x10003ca0
};

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    void *m_18;                     // +0x18
    int m_1c;
    int m_20, m_24;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void MarkDirty();                               // 0x10003170
    void Func_100028c0();                           // 0x100028c0
    int AddPair(int a, int b);                      // 0x10002750
    void ClrFlagBits(unsigned int f);               // 0x10001950

    int _04[2];
    RECT m_0c;                      // +0x0c (left, top, right, bottom)
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    int _2c[9];
    int m_50;                       // +0x50
    int _54[39];
};

class c_GAM_w8334 : public c_GAM_wnd {
public:
    c_GAM_w8334(s_GAM_rcInit *p);
    virtual ~c_GAM_w8334();

    c_GAM_ref8 *m_f0[4];            // +0xf0
    int m_100;                      // +0x100
    int m_104, m_108;               // +0x104
    int m_10c, m_110, m_114, m_118; // +0x10c
};

// FUNCTION: GAME 0x10014ed0
c_GAM_w8334::c_GAM_w8334(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 &= ~0x80;
    m_10c = 0;
    m_118 = 0;
    m_100 = 1;
    m_110 = 1;
    m_108 = 0x64;
    m_104 = -100;
    m_114 = 1;
    memset(m_f0, 0, sizeof m_f0);
    if (m_100 == 1) {
        m_20->Get(0x14, &m_f0[0]);
        m_20->Get(0x15, &m_f0[1]);
        m_20->Get(0x16, &m_f0[2]);
        m_20->Get(0x17, &m_f0[3]);
    } else {
        m_20->Get(0x10, &m_f0[0]);
        m_20->Get(0x11, &m_f0[1]);
        m_20->Get(0x12, &m_f0[2]);
        m_20->Get(0x13, &m_f0[3]);
    }
    MarkDirty();
}

struct s_GAM_area {
    int x, y, w, h;
};

struct s_GAM_vec12 {
    s_GAM_vec12()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vec12() { delete m_00; }
    void Resize(unsigned int n)
    {
        if (n == m_04) {
            m_08 = 0;
        } else {
            int *d = (int *)operator new(n * 4 + 4);
            if (d) {
                m_08 = 0;
                operator delete(m_00);
                m_04 = n;
                m_00 = d;
            }
        }
    }
    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

class c_GAM_ptrArr {
public:
    c_GAM_ptrArr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~c_GAM_ptrArr() { delete m_00; }
    int Resize(unsigned int n, int keep);           // 0x10019990
    unsigned int RemoveAt(unsigned int i);          // 0x1001ef20

    void **m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_areaArr : public c_GAM_ptrArr {
    void Add(const s_GAM_area *r)
    {
        if (r) {
            s_GAM_area *a = new s_GAM_area;
            *a = *r;
            if (m_08 >= m_04)
                if (!Resize(m_04 + 0x40, 1))
                    return;
            m_00[m_08++] = a;
        }
    }
    void Set(unsigned int i, const s_GAM_area *r)
    {
        if (i >= m_08)
            Add(r);
        else if (i < m_08)
            *(s_GAM_area *)m_00[i] = *r;
    }
};

class c_GAM_w8420 : public c_GAM_wnd {
public:
    c_GAM_w8420(s_GAM_rcInit *p, class c_GAM_w83ec *owner);
    virtual ~c_GAM_w8420();
    void RemoveByMask(int mask);                    // 0x1001b530
    int RemoveAt(unsigned int i);                   // 0x1001b5c0
    int RemoveEl(unsigned int i, int shift);        // 0x1001b320
    void Hide()
    {
        m_50 = 0;
        MarkDirty();
    }
    void Set(unsigned int i, const s_GAM_area *r)
    {
        if (!m_138.m_08)
            m_138.Add(r);
        else if (i < m_138.m_08)
            *(s_GAM_area *)m_138.m_00[i] = *r;
    }
    void SetArea(const RECT *r)
    {
        if (r) {
            s_GAM_area a;
            a.x = r->left;
            a.y = r->top;
            a.w = r->right - r->left;
            a.h = r->bottom - r->top;
            Set(0, &a);
        }
    }

    class c_GAM_w83ec *m_f0;        // +0xf0
    int m_f4;                       // +0xf4
    int m_f8, m_fc;                 // +0xf8
    s_GAM_vec12 m_100;              // +0x100
    int m_10c;                      // +0x10c
    int _110[4];
    s_GAM_vec12 m_120;              // +0x120
    s_GAM_vec12 m_12c;              // +0x12c
    s_GAM_areaArr m_138;            // +0x138
};

// STUB: GAME 0x1001b060 order of the last member stores
c_GAM_w8420::c_GAM_w8420(s_GAM_rcInit *p, c_GAM_w83ec *owner) : c_GAM_wnd(p)
{
    m_50 = 0;
    m_1c->Set14(0);
    m_1c->Func_10005b00(0, 0, m_0c.right, m_0c.bottom);
    SetArea(&m_0c);
    m_f8 = 0;
    m_fc = 0;
    m_100.m_08 = 0;
    m_10c = 0;
    m_f0 = owner;
    MarkDirty();
}

// FUNCTION: GAME 0x1001b200
c_GAM_w8420::~c_GAM_w8420()
{
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    int i;
    if (m_12c.m_08)
        for (i = m_12c.m_08 - 1; i >= 0; i--)
            RemoveEl(i, 1);
    if (m_120.m_08)
        for (i = m_120.m_08 - 1; i >= 0; i--)
            RemoveAt(i);
    if (m_138.m_08)
        for (i = m_138.m_08 - 1; i >= 0; i--)
            if ((unsigned int)i < m_138.m_08) {
                if (m_138.m_00[i])
                    operator delete(m_138.m_00[i]);
                m_138.RemoveAt(i);
            }
}

class c_GAM_child {
public:
    virtual ~c_GAM_child();
};

class c_GAM_w83ec : public c_GAM_wnd {
public:
    c_GAM_w83ec(s_GAM_rcInit *r, int type);
    virtual ~c_GAM_w83ec();

    int _f0[2];
    c_GAM_w8420 *m_f8;              // +0xf8
    c_GAM_child *m_fc;              // +0xfc
};

// FUNCTION: GAME 0x10019a30
c_GAM_w83ec::c_GAM_w83ec(s_GAM_rcInit *r, int type) : c_GAM_wnd(r)
{
    m_1c->Set14(0);
    m_1c->Func_10005b00(0, 0, m_0c.right, m_0c.bottom);
    m_fc = 0;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_04 = 0;
    s.m_00 = 0;
    s.m_08 = r->m_08;
    s.m_0c = r->m_0c;
    s.m_1c = r->m_1c;
    s.m_18 = this;
    m_f8 = new c_GAM_w8420(&s, this);
    m_f8->Hide();
    if (m_fc) {
        delete m_fc;
        m_fc = 0;
    }
    MarkDirty();
    m_f8->m_f4 = type;
    MarkDirty();
    Func_100028c0();
}

static inline void GAM_RemovePtr(c_GAM_ptrArr &a, unsigned int i)
{
    if (i < a.m_08) {
        GAM_CopyMem(&a.m_00[i], &a.m_00[i + 1], (a.m_08 - i) * 4);
        a.m_08--;
        GAM_ZeroMem(&a.m_00[a.m_08], 4);
    }
}

// FUNCTION: GAME 0x10019b70
c_GAM_w83ec::~c_GAM_w83ec()
{
    c_GAM_w8420 *l = m_f8;
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    l->RemoveByMask(-1);
    int i;
    if (l->m_120.m_08)
        for (i = l->m_120.m_08 - 1; i >= 0; i--)
            l->RemoveAt(i);
    if (l->m_138.m_08)
        for (i = l->m_138.m_08 - 1; i >= 0; i--)
            if ((unsigned int)i < l->m_138.m_08) {
                if (l->m_138.m_00[i])
                    operator delete(l->m_138.m_00[i]);
                GAM_RemovePtr(l->m_138, i);
            }
}

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_w82d8 : public c_GAM_wnd {
public:
    c_GAM_w82d8(s_GAM_rcInit *p);                   // 0x10014660
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760

    int _f0[20];
};

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);
    virtual ~c_GAM_w81c4();
    int SetFont(int f);                             // 0x1000e130

    int m_f0, m_f4, m_f8, m_fc;     // +0xf0
    int m_100, m_104, m_108, m_10c; // +0x100
    int m_110;                      // +0x110
    c_GAM_flag01 m_114;             // +0x114
    int m_11c;                      // +0x11c
    s_GAM_vec12 m_120;              // +0x120
    c_GAM_w82d8 *m_12c;             // +0x12c

};

// STUB: GAME 0x1000d950 register and slot choice in the record stores
c_GAM_w81c4::c_GAM_w81c4(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_120.Resize(0x1000);
    for (unsigned int i = 0; i < m_120.m_04; i++)
        m_120.m_00[i] = 0;
    m_108 = 0;
    MarkDirty();
    m_f4 = 0xeeeeeeee;
    m_f8 = 0;
    m_100 = 0;
    m_fc = 1;
    m_20->GetMetric(0x16, &m_110);
    m_110--;
    int font;
    m_20->GetMetric(0x11, &font);
    SetFont(font);
    m_f0 = 0;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    m_20->GetMetric(0x16, &s.m_08);
    s.m_04 = 0;
    s.m_00 = p->m_08 - s.m_08;
    s.m_0c = p->m_0c;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_1c = p->m_1c;
    m_12c = new c_GAM_w82d8(&s);
    s_GUI_scrollInfo si;
    si.m_min = 0;
    si.m_page = 0;
    si.m_max = 0;
    si.m_pos = 0;
    si.m_flags = 2;
    si.m_step = 1.0f;
    m_12c->SetInfo(&si);
    m_12c->AddPair((int)GAM_ValNodeMsg, (int)this);
    if (m_12c) {
        m_12c->ClrFlagBits(0x20);
        m_104 = 0;
    }
    MarkDirty();
}
