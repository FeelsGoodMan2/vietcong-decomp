// Swarm 47: scroll bar like classes on top of c_GAM_node2a8.
#include <windows.h>
#include <string.h>
#include <stdio.h>

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    int Get(int key, void *out);                    // 0x10003ca0
};

class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
};

class c_GAM_wnd {
public:
    c_GAM_wnd(struct s_GAM_rcInit *p);              // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void MarkDirty();                               // 0x10003170

    int _04[6];
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    int _2c[49];
};

int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370

class c_GAM_w82a8 : public c_GAM_wnd {
public:
    c_GAM_w82a8(s_GAM_rcInit *p);                   // 0x10013950
    virtual ~c_GAM_w82a8()
    {
        if (m_f0)
            m_f0->Release();
    }
    void Recalc();                                  // 0x10013c10

    c_GAM_ref8 *m_f0;               // +0xf0
    int _f4[6];
    float m_10c;                    // +0x10c
    int _110[4];
    int m_120;                      // +0x120
    int _124[2];
    int m_12c;                      // +0x12c
    unsigned int m_130;             // +0x130
    int _134[3];
};

class c_GAM_w82d8 : public c_GAM_w82a8 {
public:
    c_GAM_w82d8(s_GAM_rcInit *p);
    virtual ~c_GAM_w82d8();
};

// FUNCTION: GAME 0x10014660
c_GAM_w82d8::c_GAM_w82d8(s_GAM_rcInit *p) : c_GAM_w82a8(p)
{
    m_12c = 2;
    m_10c = 10.0f;
    m_130 &= ~4;
    Recalc();
    MarkDirty();
}

class c_GAM_w8304 : public c_GAM_w82a8 {
public:
    c_GAM_w8304(s_GAM_rcInit *p);
    virtual ~c_GAM_w8304();

    c_GAM_ref8 *m_140[9];           // +0x140
};

// FUNCTION: GAME 0x100149d0
c_GAM_w8304::c_GAM_w8304(s_GAM_rcInit *p) : c_GAM_w82a8(p)
{
    m_12c = 1;
    m_130 &= ~4;
    m_20->GetMetric(0x16, &m_120);
    Recalc();
    memset(m_140, 0, sizeof m_140);
    m_20->Get(0xb, &m_140[0]);
    m_20->Get(0xb, &m_140[6]);
    m_20->Get(0xc, &m_140[7]);
    m_20->Get(0xc, &m_140[4]);
    MarkDirty();
}

// FUNCTION: GAME 0x10014ad0
c_GAM_w8304::~c_GAM_w8304()
{
    for (int i = 0; i < 9; i++)
        if (m_140[i])
            m_140[i]->Release();
}

class c_GAM_w827c : public c_GAM_wnd {
public:
    c_GAM_w827c(s_GAM_rcInit *p);
    virtual ~c_GAM_w827c();
    void Layout(RECT *a, RECT *b);                  // 0x10013660
    void Place(RECT *a, RECT *b);                   // 0x10013750

    c_GAM_wndText *m_f0;            // +0xf0
    int m_f4, m_f8, m_fc;           // +0xf4
    int m_100, m_104, m_108, m_10c, m_110; // +0x100
};

// FUNCTION: GAME 0x10013230
c_GAM_w827c::c_GAM_w827c(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_f4 = 0;
    m_f0 = 0;
    m_10c = 1;
    m_104 = 0x64;
    m_100 = 0;
    m_f8 = 0;
    m_110 = 1;
    m_fc = 2;
    m_108 = 0;
    RECT a, b;
    Layout(&a, &b);
    Place(&a, &b);
    if (m_f0) {
        char buf[0x14];
        GAM_sprintf(buf, "%d", m_108);
        m_f0->SetTextA(buf);
    }
}
