// Swarm 49: the tree view object (constructor, destructor, help file loading).
#include <windows.h>

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};

class c_GAM_mpMenu {
public:
    void Free();                                    // 0x100ee5a0
};

struct s_GAM_rec5 {
    void ReleaseAll();                              // 0x101052b0
};

template <class T>
struct s_GAM_vecN {
    s_GAM_vecN()
    {
        m_cap = 0;
        m_count = 0;
        m_data = 0;
    }
    ~s_GAM_vecN() { delete m_data; }
    void Reserve(int n)
    {
        if (m_cap == n)
            m_count = 0;
        else {
            T *p = new T[n + 1];
            if (p) {
                m_count = 0;
                delete m_data;
                m_cap = n;
                m_data = p;
            }
        }
    }

    T *m_data;
    int m_cap;
    int m_count;
};

struct s_GAM_item20 {
    int _00[5];
};

struct c_GAM_ptrVec {
    c_GAM_ptrVec()
    {
        m_00 = 0;
        m_04 = 0;
        m_08.Reserve(0x40);
    }

    int m_00, m_04;
    s_GAM_vecN<void *> m_08;
};

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
extern int g_1071bb30;
extern int g_1071bac4;

struct s_GAM_data {
    int m_type;
    void *m_ptr;
};

class c_GAM_e6cTree {
public:
    c_GAM_e6cTree(int a, int b);
    ~c_GAM_e6cTree();
    int FreeTree(c_GAM_ptrVec *v);                  // 0x100e6cb0
    void GetData(s_GAM_data *d)
    {
        if (d) {
            d->m_type = m_94;
            d->m_ptr = m_98;
        }
    }

    int m_00, m_04;
    int m_08, m_0c;
    c_GAM_ref8 *m_10;
    c_GAM_ref8 *m_14;
    int m_18[8];
    int _38[8];
    int m_58;
    c_GAM_ptrVec *m_5c;
    int m_60;
    int m_64;
    int _68[6];
    int m_80, m_84;
    s_GAM_vecN<s_GAM_item20> m_88;  // +0x88
    int m_94;
    void *m_98;
    int m_9c, m_a0, m_a4, m_a8, m_ac, m_b0, m_b4, m_b8, m_bc;
    int _c0;
    int m_c4, m_c8;
    int _cc[2];
    int m_d4, m_d8;
};

// FUNCTION: GAME 0x100e6a40
c_GAM_e6cTree::c_GAM_e6cTree(int a, int b)
{
    m_08 = 0;
    m_0c = 0;
    m_5c = 0;
    m_60 = 0;
    m_58 = 0;
    m_d4 = 0;
    GAM_ZeroMem(m_18, 0x20);
    m_9c = 0x28;
    m_a0 = 0x28;
    m_c8 = 0;
    m_d8 = 0;
    m_00 = a;
    m_04 = b;
    m_94 = 0;
    m_98 = 0;
    m_64 = 0;
    m_a4 = g_1071bb30;
    m_a8 = g_1071bac4;
    m_ac = 0x28;
    m_b0 = 0x46;
    m_b8 = 0;
    m_b4 = m_bc = 5;
    m_c4 = 0x7d0;
    m_14 = 0;
    m_10 = 0;
    m_80 = 0;
    m_84 = 0;
    m_88.Reserve(0x40);
}

// FUNCTION: GAME 0x100e6b90
c_GAM_e6cTree::~c_GAM_e6cTree()
{
    FreeTree(m_5c);
    if (m_5c) {
        delete m_5c;
        m_5c = 0;
    }
    if (m_10)
        m_10->Release();
    if (m_14)
        m_14->Release();
    s_GAM_data d;
    GetData(&d);
    if (d.m_ptr) {
        switch (d.m_type) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            ((c_GAM_refObj *)d.m_ptr)->Release();
            break;
        case 2:
            ((s_GAM_rec5 *)d.m_ptr)->ReleaseAll();
            operator delete(d.m_ptr);
            break;
        case 1:
            ((c_GAM_mpMenu *)d.m_ptr)->Free();
            operator delete(d.m_ptr);
            break;
        default:
            operator delete(d.m_ptr);
            m_94 = 0;
            m_98 = 0;
            break;
        }
    }
}

struct s_GAM_helpLn {
    unsigned short *m_0;
    char *m_4;
    char *m_8;
    unsigned short *m_c;
    int m_10;
    int m_14;
};

class c_GAM_helpFile;

class c_GAM_helpVec {
public:
    void *Add(int id, c_GAM_helpFile *f, s_GAM_helpLn *o, int b); // 0x100ea390
};

class c_GAM_helpFile {
public:
    void *Load(char *name, int a, int b);
    int ParseHead(char *s, s_GAM_helpLn *o);        // 0x100e9170

    int _00[23];
    c_GAM_ptrVec *m_5c;             // +0x5c
    void *m_60;                     // +0x60
};

// FUNCTION: GAME 0x100e9320
void *c_GAM_helpFile::Load(char *name, int a, int b)
{
    void *v;
    s_GAM_helpLn h;
    unsigned short w0[260];
    unsigned short wc[260];
    char b4[260];
    char b8[260];
    h.m_0 = w0;
    h.m_4 = b4;
    h.m_8 = b8;
    h.m_c = wc;
    h.m_14 = a;
    int id = ParseHead(name, &h);
    if (id == (int)0xffff8000)
        return 0;
    v = m_60;
    if (!v) {
        int w = b;
        m_5c = new c_GAM_ptrVec;
        v = m_5c;
        if (!v)
            return 0;
        return m_60 = ((c_GAM_helpVec *)v)->Add(id, this, &h, b);
    }
    return m_60 = ((c_GAM_helpVec *)v)->Add(id, this, &h, b);
}
