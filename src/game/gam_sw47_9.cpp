// Swarm 47: destructors of classes with members that need unwinding.
#include <windows.h>

void GAM_Delete(void *p);

class c_GAM_heapBuf {
public:
    ~c_GAM_heapBuf();                               // 0x10102610
    int m_00;
};

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_wnd {
public:
    virtual ~c_GAM_wnd();                           // 0x10001660

    int _04[59];
};

template<class T> struct s_GAM_ptr {
    ~s_GAM_ptr() { delete m_p; }
    T *m_p;
};

class c_GAM_bufOwner {
public:
    ~c_GAM_bufOwner();

    int _00[2];
    c_GAM_heapBuf m_08;             // +0x08
    int _0c[2];
    void *m_14;                     // +0x14
};

// FUNCTION: GAME 0x10016f80
c_GAM_bufOwner::~c_GAM_bufOwner()
{
    operator delete(m_14);
}

struct s_GAM_elem {
    int m_00, m_04;
    c_GAM_heapBuf m_08;             // +0x08
    int m_0c;
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w81c4();

    int _f0[9];
    c_GAM_heapBuf m_114;            // +0x114
    int _118;
    c_GAM_ref8 *m_11c;              // +0x11c
    s_GAM_ptr<s_GAM_elem *> m_120;  // +0x120
    int _124;
    unsigned int m_128;             // +0x128
};

// FUNCTION: GAME 0x1000dba0
c_GAM_w81c4::~c_GAM_w81c4()
{
    for (unsigned int i = 0; i < m_128; i++)
        delete m_120.m_p[i];
    m_11c->Release();
}

struct s_GAM_arr {
    ~s_GAM_arr() { delete[] m_p; }
    s_GAM_elem *m_p;
};

class c_GAM_w83b8 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w83b8();
    void Func_10018090();                           // 0x10018090

    int _f0[8];
    s_GAM_ptr<int> m_110;           // +0x110
    int _114[2];
    s_GAM_arr m_11c;                // +0x11c
    int _120[2];
    s_GAM_ptr<int> m_128;           // +0x128
};

// FUNCTION: GAME 0x100167d0
c_GAM_w83b8::~c_GAM_w83b8()
{
    Func_10018090();
}

struct s_GAM_ptrArr {
    ~s_GAM_ptrArr() { delete m_data; }
    unsigned int RemoveAt(unsigned int i);          // 0x1001ef20
    int **m_data;
    int m_04, m_08;
};

struct s_GAM_path7 {
    ~s_GAM_path7();                                 // 0x10020590
    int Remove(unsigned int i);                     // 0x100217e0
    int m_00[4];
};

class c_ED_tracks {
public:
    ~c_ED_tracks();
    int Remove(unsigned int idx, int type);         // 0x100273b0
    unsigned int Count(int type);                   // 0x10025d20
    int Kind() const { return m_1a4; }

    int _000[105];
    int m_1a4;                      // +0x1a4
    int _1a8[2];
    s_GAM_ptr<int> m_1b0;           // +0x1b0
    int _1b4;
    unsigned int m_1b8;             // +0x1b8
    s_GAM_ptrArr m_1bc;             // +0x1bc
    s_GAM_path7 m_1c8;              // +0x1c8
    s_GAM_path7 m_1d8;              // +0x1d8
};

// FUNCTION: GAME 0x10024590
c_ED_tracks::~c_ED_tracks()
{
    unsigned int n;
    for (n = m_1b8; n > 0; n--)
        Remove(0, 1);
    if (Kind() == 2) {
        for (unsigned int k = *(unsigned int *)((char *)this + 0x1c4); k > 0; k--) {
            if (Count(2) > 0) {
                m_1d8.Remove(0);
                delete m_1bc.m_data[0];
                m_1bc.RemoveAt(0);
            }
        }
    }
}

struct s_GAM_res4Buf {
    s_GAM_res4Buf()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_res4Buf() { operator delete(m_00); }
    void *m_00;
    int m_04;
    unsigned int m_08;
};

class c_GAM_res4Arr {
public:
    ~c_GAM_res4Arr();
    int RemoveAt(unsigned int i);                   // 0x10033800

    s_GAM_res4Buf m_buf;
};

// FUNCTION: GAME 0x10033580
c_GAM_res4Arr::~c_GAM_res4Arr()
{
    for (unsigned int n = m_buf.m_08; n > 0; n--)
        RemoveAt(0);
}
