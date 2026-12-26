// logs.dll: scalar deleting destructors of the light map page and of the generator, emitted with inline bodies.
#include <windows.h>

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_LM_page;
class s_LM_tex_fwd;

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    int _08[5];
    ~s_LM_tex(); // 0x100848b0
};

struct s_LMG_app;
extern s_LMG_app *g_10372924;

class c_LM_page {
public:
    int m_0;
    int m_refs;                 // +0x04
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    unsigned int m_n;           // +0x10
    void **m_arr;               // +0x14
    c_LM_page *m_prev;          // +0x18
    c_LM_page *m_next;          // +0x1c

    ~c_LM_page(); // 0x10071890
    inline void Unlink();
    void *ScalarDtor(unsigned int flags); // 0x10082e90
    void Release()
    {
        if (--m_refs == 0)
            delete this;
    }
};

class c_LM_70 {
public:
    unsigned int m_n;
    void *m_f;
    ~c_LM_70(); // 0x10072750
};

struct s_LM_cell {
    int _00[13];
    s_LM_cell *m_next;          // +0x34
    void Delete(); // 0x1006f9c0
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    int m_n;                    // +0x08

    ~s_LM_list()
    {
        while (m_first) {
            s_LM_cell *c = m_first;
            s_LM_cell *n = c->m_next;
            c->Delete();
            m_first = n;
        }
        m_n = 0;
        m_last = 0;
    }
};

struct s_LM_obj {
    int _00[3];
    unsigned int m_n;           // +0x0c
    void *m_p;                  // +0x10
    int _14[24];

    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04;
    c_LM_page *m_page;          // +0x08
    c_LM_page *m_pageLast;      // +0x0c
    s_LM_tex *m_tex;            // +0x10
    s_LM_tex *m_texLast;        // +0x14
    int _18[19];
    unsigned int m_nObj;        // +0x64
    s_LM_obj *m_obj;            // +0x68
    c_LM_70 *m_6c;              // +0x6c
    c_LM_70 *m_70;              // +0x70
    int _74[35];
    HWND m_dlg;                 // +0x100
    int _104[1035];
    s_LM_list *m_list;          // +0x1130

    void *ScalarDtor(unsigned int flags); // 0x10082f00
};

inline void c_LM_page::Unlink()
{
    BES_FREE(m_arr);
    if (m_next)
        m_next->m_prev = m_prev;
    else
        g_10372924->m_pageLast = m_prev;
    if (m_prev)
        m_prev->m_next = m_next;
    else
        g_10372924->m_page = m_next;
}

// FUNCTION: LOGS 0x10082e90
void *c_LM_page::ScalarDtor(unsigned int flags)
{
    Unlink();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: LOGS 0x10082f00
void *s_LMG_app::ScalarDtor(unsigned int flags)
{
    while (m_page)
        m_page->Release();
    while (m_tex)
        delete m_tex;
    delete m_list;
    if (m_dlg)
        DestroyWindow(m_dlg);
    if (m_obj) {
        for (unsigned int i = 0; i < m_nObj; i++)
            m_obj[i].Free();
        BES_FREE(m_obj);
    }
    m_nObj = 0;
    m_obj = 0;
    delete m_6c;
    delete m_70;
    if (flags & 1)
        operator delete(this);
    return this;
}
