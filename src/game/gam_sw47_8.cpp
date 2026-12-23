// Swarm 47: destructors of window classes owning heap blocks.
#include <windows.h>

extern HANDLE g_1077774c;
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
void GAM_1013ac30(unsigned int i, int a);           // 0x1013ac30

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_wnd {
public:
    virtual ~c_GAM_wnd();                           // 0x10001660

    int _04[59];
};

class c_GAM_w86f0 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w86f0();

    int _f0[(0x198 - 0xf0) / 4];
    void *m_heap;                   // +0x198
    int _pad[(0x1a0 - 0x198 - 4) / 4 + 1];
};

// FUNCTION: GAME 0x100dd780
c_GAM_w86f0::~c_GAM_w86f0()
{
    if (m_heap)
        HeapFree(g_1077774c, 0, m_heap);
    if (*(void **)((char *)this + 0x1a0))
        operator delete(*(void **)((char *)this + 0x1a0));
}

class c_GAM_w871c : public c_GAM_wnd {
public:
    virtual ~c_GAM_w871c();

    int _f0[(0x1c0 - 0xf0) / 4];
    void *m_heap;                   // +0x1c0
    int _pad[(0x1c4 - 0x1c0 - 4) / 4 + 1];
};

// FUNCTION: GAME 0x100ded70
c_GAM_w871c::~c_GAM_w871c()
{
    if (m_heap)
        HeapFree(g_1077774c, 0, m_heap);
    if (*(void **)((char *)this + 0x1c4))
        operator delete(*(void **)((char *)this + 0x1c4));
}

class c_GAM_w87ac : public c_GAM_wnd {
public:
    virtual ~c_GAM_w87ac();

    int _f0[(0x170 - 0xf0) / 4];
    void *m_heap;                   // +0x170
    int _pad[(0x174 - 0x170 - 4) / 4 + 1];
};

// FUNCTION: GAME 0x100e30d0
c_GAM_w87ac::~c_GAM_w87ac()
{
    if (m_heap)
        HeapFree(g_1077774c, 0, m_heap);
    if (*(void **)((char *)this + 0x174))
        operator delete(*(void **)((char *)this + 0x174));
}

class c_GAM_w8e14 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8e14();

    int _f0[114];
    void *m_2b8;                    // +0x2b8
    void *m_2bc;                    // +0x2bc
    int _2c0;
    void *m_2c4;                    // +0x2c4
};

// FUNCTION: GAME 0x10107b40
c_GAM_w8e14::~c_GAM_w8e14()
{
    if (m_2b8)
        operator delete(m_2b8);
    if (m_2bc)
        operator delete(m_2bc);
    if (m_2c4)
        operator delete(m_2c4);
}

class c_GAM_w8898 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8898();

    int _f0[40];
    int m_190;                      // +0x190
    unsigned int m_194;             // +0x194
    int _198[6];
    int m_1b0;                      // +0x1b0
    int m_1b4;                      // +0x1b4
};

// FUNCTION: GAME 0x100f7690
c_GAM_w8898::~c_GAM_w8898()
{
    GAM_10023cb0(m_1b0, 1, 0);
    GAM_10023cb0(m_1b4, 1, 0);
    if (!m_190)
        GAM_1013ac30(m_194, 0);
}

struct s_GAM_89sub {
    int _00[3];
    void *m_0c;                     // +0x0c
};

class c_GAM_w89cc : public c_GAM_wnd {
public:
    virtual ~c_GAM_w89cc();

    int _f0[25];
    c_GAM_ref8 *m_154;              // +0x154
    int _158[5];
    s_GAM_89sub *m_16c;             // +0x16c
};

// FUNCTION: GAME 0x10103cb0
c_GAM_w89cc::~c_GAM_w89cc()
{
    if (m_16c) {
        if (m_16c->m_0c) {
            HeapFree(g_1077774c, 0, m_16c->m_0c);
            m_16c->m_0c = 0;
        }
        if (m_16c) {
            HeapFree(g_1077774c, 0, m_16c);
            m_16c = 0;
        }
    }
    m_154->Release();
}

class c_GAM_listData {
public:
    unsigned int GetCount();                        // 0x1000dc90
    void *GetData(int i);                           // 0x1000ede0
};

class c_GAM_w8748 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8748();

    c_GAM_listData *m_f0;           // +0xf0
    int _f4[106];
    c_GAM_ref8 *m_29c;              // +0x29c
    c_GAM_ref8 *m_2a0;              // +0x2a0
    c_GAM_ref8 *m_2a4;              // +0x2a4
    c_GAM_ref8 *m_2a8;              // +0x2a8
};

// FUNCTION: GAME 0x100dfbd0
c_GAM_w8748::~c_GAM_w8748()
{
    for (unsigned int i = 0; i < m_f0->GetCount(); i++) {
        void *p = m_f0->GetData(i);
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
    if (m_29c)
        m_29c->Release();
    if (m_2a0)
        m_2a0->Release();
    if (m_2a4)
        m_2a4->Release();
    if (m_2a8)
        m_2a8->Release();
}
