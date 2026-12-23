// Swarm 47: C++ frame functions, destructors and constructors of the window classes.
#include <windows.h>
#include <string.h>

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_refObj2 {
public:
    void Release();                                 // 0x100018a0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    c_GAM_refObj2 *GetWindowPointer(int key);       // 0x100032c0
};

class c_GAM_wnd {
public:
    c_GAM_wnd(struct s_GAM_rcInit *p);              // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void MarkDirty();                               // 0x10003170

    int _04[4];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    int _2c[5];
    int m_40;                       // +0x40
    int _44[3];
    int m_50;                       // +0x50
    int _54[39];
};

int GAM_10023c90(void *a, int b);                   // 0x10023c90
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
int GAM_10023a30();                                 // 0x10023a30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10015980();                                 // 0x10015980
int GAM_FreeHeapObj(int unused, void *p);           // 0x1000b790
extern HANDLE g_1077774c;
extern class c_GAM_w81f8 *g_1021e900;

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);
    virtual ~c_GAM_w8360();
};

// FUNCTION: GAME 0x10015760
c_GAM_w8360::c_GAM_w8360(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    MarkDirty();
}

class c_GAM_w8114 : public c_GAM_wnd {
public:
    c_GAM_w8114(s_GAM_rcInit *p);
    virtual ~c_GAM_w8114();

    int m_f0;                       // +0xf0
    int m_f4;                       // +0xf4
    int m_f8;                       // +0xf8
    int _fc[8];
    c_GAM_ref8 *m_11c;              // +0x11c
};

// FUNCTION: GAME 0x1000a4b0
c_GAM_w8114::c_GAM_w8114(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_20->GetMetric(0x1f, &m_40);
    m_20->GetMetric(0x11, &m_11c);
    m_50 = 0;
    m_f4 = 0x21;
    m_f8 = 0;
    m_f0 = 0;
    MarkDirty();
}

// FUNCTION: GAME 0x1000a560
c_GAM_w8114::~c_GAM_w8114()
{
    m_11c->Release();
}

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);
    virtual ~c_GAM_w80ac();

    int m_f0, m_f4, m_f8, m_fc;     // +0xf0
    int *m_100;                     // +0x100
    int m_104;                      // +0x104
    c_GAM_ref8 *m_108;              // +0x108
    int m_10c, m_110;               // +0x10c
};

// FUNCTION: GAME 0x10003fb0
c_GAM_w80ac::c_GAM_w80ac(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_10c = 1;
    m_110 = 1;
    m_100 = &m_50;
    m_28 &= ~0x80;
    m_f8 = 0;
    m_fc = 0;
    m_f0 = 0;
    m_f4 = 0;
    m_108 = 0;
    m_104 = 0;
    MarkDirty();
}

// FUNCTION: GAME 0x10004070
c_GAM_w80ac::~c_GAM_w80ac()
{
    if (m_108)
        m_108->Release();
}

class c_GAM_w838c : public c_GAM_wnd {
public:
    c_GAM_w838c(s_GAM_rcInit *p);
    virtual ~c_GAM_w838c();

    int m_f0;                       // +0xf0
    int _f4[2];
    int m_fc;                       // +0xfc
    int m_100;                      // +0x100
};

// FUNCTION: GAME 0x10015a80
c_GAM_w838c::~c_GAM_w838c()
{
    GAM_10023cb0(m_100, 1, 0);
}

// STUB: GAME 0x100159c0 original keeps the first store of 4 to m_f0
c_GAM_w838c::c_GAM_w838c(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_100 = GAM_10023c90(GAM_10015980, 0);
    m_f0 = 4;
    m_fc = -1;
    m_f0 = (m_14 <= m_18 * 3) + 5;
    m_20->GetMetric(0x20, &m_40);
    MarkDirty();
}

class c_GAM_w8334 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8334();

    c_GAM_ref8 *m_f0[4];            // +0xf0
};

// FUNCTION: GAME 0x10015020
c_GAM_w8334::~c_GAM_w8334()
{
    for (int i = 0; i < 4; i++)
        if (m_f0[i])
            m_f0[i]->Release();
}

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);
    virtual ~c_GAM_w80e8();

    c_GAM_ref8 *m_f0[9];            // +0xf0
    c_GAM_ref8 *m_114[9];           // +0x114
    c_GAM_ref8 *m_138;              // +0x138
    int m_13c;                      // +0x13c
    int m_140;                      // +0x140
    int m_144;                      // +0x144
};

// FUNCTION: GAME 0x10009bc0
c_GAM_w80e8::c_GAM_w80e8(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 &= ~0x80;
    m_13c = 0;
    m_140 = 0;
    int i;
    for (i = 0; i < 9; i++)
        m_f0[i] = 0;
    for (i = 0; i < 9; i++)
        m_114[i] = 0;
    m_138 = 0;
    m_144 = 1;
    MarkDirty();
}

// FUNCTION: GAME 0x10009c80
c_GAM_w80e8::~c_GAM_w80e8()
{
    int i;
    for (i = 0; i < 9; i++)
        if (m_f0[i])
            m_f0[i]->Release();
    for (i = 0; i < 9; i++)
        if (m_114[i])
            m_114[i]->Release();
    if (m_138)
        m_138->Release();
}

class c_GAM_w816c : public c_GAM_wnd {
public:
    c_GAM_w816c(s_GAM_rcInit *p);
    virtual ~c_GAM_w816c();

    int m_f0;                       // +0xf0
    int m_f4, m_f8, m_fc;           // +0xf4
    int m_100, m_104, m_108;        // +0x100
    void *m_10c;                    // +0x10c
    void *m_110;                    // +0x110
    int m_114;                      // +0x114
};

// FUNCTION: GAME 0x1000b7d0
c_GAM_w816c::c_GAM_w816c(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_f0 = GAM_10023c90(GAM_FreeHeapObj, 0);
    m_f8 = 0;
    m_f4 = 0;
    m_fc = 0;
    m_100 = 0;
    m_104 = 0;
    m_108 = 0;
    m_10c = 0;
    m_110 = 0;
    m_114 = 0;
    MarkDirty();
}

// FUNCTION: GAME 0x1000b890
c_GAM_w816c::~c_GAM_w816c()
{
    if (m_10c) {
        HeapFree(g_1077774c, 0, m_10c);
        m_10c = 0;
    }
    if (m_110) {
        HeapFree(g_1077774c, 0, m_110);
        m_110 = 0;
    }
    GAM_10023cb0(m_f0, 1, 0);
}

class c_GAM_w8140 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8140();

    int _f0;
    c_GAM_refObj2 *m_f4;            // +0xf4
    int _f8;
    c_GAM_refObj2 *m_fc;            // +0xfc
    int _100[3];
    int m_10c;                      // +0x10c
};

// FUNCTION: GAME 0x1000adc0
c_GAM_w8140::~c_GAM_w8140()
{
    c_GAM_refObj2 *w = m_20->GetWindowPointer(m_10c);
    if (w) {
        w->Release();
        w->Release();
    }
    m_f4->Release();
    m_fc->Release();
}

class c_GAM_w8198 : public c_GAM_wnd {
public:
    c_GAM_w8198(s_GAM_rcInit *p);
    virtual ~c_GAM_w8198();

    char *m_f0;                     // +0xf0
    int m_f4;                       // +0xf4
    unsigned short m_f8;            // +0xf8
    int m_fc;                       // +0xfc
    int _100;
    int m_104, m_108, m_10c, m_110; // +0x104
    int _114;
    int m_118, m_11c, m_120, m_124, m_128; // +0x118
};

// FUNCTION: GAME 0x1000c0b0
c_GAM_w8198::c_GAM_w8198(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_f0 = (char *)HeapAlloc(g_1077774c, 0, 0x800);
    if (m_f0) {
        m_f4 = 0x400;
        GAM_ZeroMem(m_f0, 0x800);
    } else {
        m_f4 = 0;
    }
    m_fc = 0;
    m_f8 = 0;
    MarkDirty();
    m_108 = 0;
    m_104 = 0;
    m_10c = 0;
    m_110 = 0;
    m_128 = 0;
    m_118 = 1;
    m_11c = 0;
    m_120 = GAM_10023a30();
    m_124 = 0;
    MarkDirty();
}

struct s_GAM_tnode {
    int _00[4];
    s_GAM_tnode *m_10;              // +0x10
};

class c_GAM_w81f8 : public c_GAM_wnd {
public:
    c_GAM_w81f8(s_GAM_rcInit *p);
    virtual ~c_GAM_w81f8();

    HWND m_f0;                      // +0xf0
    LONG m_f4;                      // +0xf4
    int m_f8;                       // +0xf8
    int m_fc, m_100, m_104, m_108;  // +0xfc
    int m_10c, m_110, m_114, m_118, m_11c; // +0x10c
    s_GAM_tnode *m_120;             // +0x120
    int m_124;                      // +0x124
    int m_128;                      // +0x128
    int m_12c;                      // +0x12c
    char *m_130;                    // +0x130
};

// FUNCTION: GAME 0x1000fda0
c_GAM_w81f8::c_GAM_w81f8(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x100;
    m_f8 = 0;
    m_124 = 0;
    m_118 = 0;
    m_114 = 0;
    m_11c = 0;
    m_10c = GAM_10023a30();
    m_110 = 0;
    m_fc = -1;
    m_100 = -1;
    m_104 = 0;
    m_108 = 0;
    m_12c = 0;
    m_120 = 0;
    m_128 = GAM_10023c90(0, 0);
    m_130 = 0;
    g_1021e900 = this;
}

// FUNCTION: GAME 0x1000fe90
c_GAM_w81f8::~c_GAM_w81f8()
{
    GAM_10023cb0(m_128, 1, 0);
    s_GAM_tnode *n = m_120;
    while (n) {
        s_GAM_tnode *next = n->m_10;
        if (n)
            HeapFree(g_1077774c, 0, n);
        n = next;
    }
    m_120 = 0;
    switch (m_f8) {
    case 1: {
        HINSTANCE h = GetModuleHandleA(0);
        DestroyWindow(m_f0);
        UnregisterClassA(m_130, h);
        break;
    }
    case 2:
        SetWindowLongA(m_f0, -4, m_f4);
        break;
    }
    m_f8 = 0;
    if (m_130) {
        HeapFree(g_1077774c, 0, m_130);
        m_130 = 0;
    }
}
