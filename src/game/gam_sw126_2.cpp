// Swarm 126: GUI node events and window destructor.
#include <windows.h>

extern HANDLE g_1077774c;

int GAM_10023c40(int list, void ***items, unsigned int *n); // 0x10023c40
int GAM_Delete(void *p);                            // 0x10023c60
int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
void GAM_Free(void *p);                             // 0x10023140

struct s_GUI_rc {
    int l, t, r, b;
};

struct s_GUI_blit {
    int m_00;
    int *m_04;
    int *m_08;
};

struct s_GUI_evPt {
    int x, y;
};

class c_GUI_node {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8();                                              // +0x20
    virtual int V9(int code, int a, int b);                         // +0x24
    int OnEvent(int a, int b, int c, int flags);                    // 0x100022f0
    int Broadcast(int a, int b, int c, int flags);                  // 0x10002550
};

class c_GUI_drawNode {
public:
    int Draw(s_GUI_blit *b, int *rc, s_GUI_rc *out, int paint);     // 0x10001a80
};

class c_GAM_node;

class c_GAM_nodeOwner {
public:
    int Notify(int code, c_GAM_node *n, int a, int b);              // 0x10001dd0
};

struct s_GUI_nodeData {
    int _00;
    int m_x;                        // +0x04
    int m_y;                        // +0x08
    s_GUI_rc m_rc;                  // +0x0c
    int _1c[2];
    c_GAM_nodeOwner *m_parent;      // +0x24
    unsigned int m_flags;           // +0x28
    int _2c[2];
    int m_list;                     // +0x34
};

// STUB: GAME 0x100022f0 rect and blit locals
int c_GUI_node::OnEvent(int code, int a, int b, int flags)
{
    s_GUI_nodeData *d = (s_GUI_nodeData *)this;
    if ((flags & 1) && (d->m_flags & 0x40))
        return 0;
    if ((flags & 2) && !(d->m_flags & 0x20))
        return 0;
    if (code == 0x26) {
        if (d->m_flags & 0x10) {
            unsigned int f = d->m_flags & ~0x10;
            d->m_flags = f;
            if (f & 0x800) {
                s_GUI_rc rc;
                rc.l = d->m_x + d->m_rc.l;
                rc.t = d->m_y + d->m_rc.t;
                rc.r = d->m_rc.r + d->m_x;
                rc.b = d->m_rc.b + d->m_y;
                if (d->m_parent)
                    d->m_parent->Notify(0x21, 0, (int)&rc, 4);
            } else
                V8();
        }
    } else if (code == 0x20 || code == 0x28) {
        if (!(d->m_flags & 0x20))
            return 0;
        s_GUI_blit *src = (s_GUI_blit *)a;
        s_GUI_rc clip = *(s_GUI_rc *)src->m_08;
        s_GUI_blit blit;
        blit.m_08 = (int *)&clip;
        blit.m_04 = src->m_04;
        blit.m_00 = src->m_00;
        s_GUI_evPt *pt = (s_GUI_evPt *)b;
        s_GUI_rc rc;
        rc.l = d->m_x + pt->x;
        rc.r = d->m_rc.r + rc.l;
        rc.t = pt->y + d->m_y;
        rc.b = d->m_rc.b + rc.t;
        s_GUI_rc out;
        if (code == 0x20)
            V9(0x20, (int)&blit, (int)&rc);
        else if (((c_GUI_drawNode *)this)->Draw(&blit, (int *)&rc, &out, 0))
            ((c_GAM_nodeOwner *)this)->Notify(0x29, 0, (int)&out, 0);
        void **list;
        unsigned int n;
        if (!GAM_10023c40(d->m_list, &list, &n) && n) {
            do {
                n--;
                ((c_GUI_node *)list[n])->OnEvent(code, (int)&blit, (int)&rc, flags);
            } while (n);
            GAM_Delete(list);
        }
        return 0;
    } else if (code == 0x22) {
        s_GUI_rc rc;
        rc.l = d->m_x + d->m_rc.l;
        rc.t = d->m_y + d->m_rc.t;
        rc.r = d->m_rc.r + d->m_x;
        rc.b = d->m_rc.b + d->m_y;
        if (d->m_parent)
            d->m_parent->Notify(0x21, 0, (int)&rc, 4);
    }
    if (!(flags & 0x10))
        Broadcast(code, a, b, flags);
    return V9(code, a, b);
}

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

struct s_GUI_rcbuf {
    ~s_GUI_rcbuf()
    {
        if (m_data) {
            HeapFree(g_1077774c, 0, m_data);
            m_data = 0;
        }
    }
    void Release()
    {
        if (--m_ref == 0)
            delete this;
    }
    void *m_data;
    int m_ref;
};

class c_GAM_wnd {
public:
    virtual ~c_GAM_wnd();                           // 0x10001660
    virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8();
    virtual int Func_10001b70(int code, int a, int b);              // 0x10001b70

    int m_x;                        // +0x04
    int m_y;                        // +0x08
    s_GUI_rc m_rc;                  // +0x0c
    c_GAM_ref8 *m_1c;               // +0x1c
    int *m_20;                      // +0x20
    c_GAM_nodeOwner *m_parent;      // +0x24
    unsigned int m_flags;           // +0x28
    int _2c[2];
    int m_list;                     // +0x34
    int _38[0x17];
    c_GAM_ref8 *m_res[9];           // +0x94
    void *m_b8;                     // +0xb8
    s_GUI_rcbuf *m_bc;              // +0xbc
    int m_c0;                       // +0xc0
    int _c4[6];
    int m_dc;                       // +0xdc
    int _e0;
    int m_e4;                       // +0xe4
};

struct s_GUI_parent {
    int _00[0xd];
    int m_list;                     // +0x34
};

// FUNCTION: GAME 0x10001660
c_GAM_wnd::~c_GAM_wnd()
{
    if ((m_flags & 0x100) && m_parent)
        m_parent->Notify(0x17, (c_GAM_node *)this, 0, 0);
    if (m_flags & 2) {
        m_flags &= ~2;
        if (m_parent)
            m_parent->Notify(0xd, (c_GAM_node *)this, 0, 0);
    }
    if (m_flags & 4) {
        if (m_parent)
            m_parent->Notify(0x13, (c_GAM_node *)this, 0, 0);
        m_flags &= ~4;
        c_GAM_wnd *self = this;
        self->Func_10001b70(0xc0, 0, 0);
        m_flags |= 0x10;
    }
    if ((m_flags & 0x400) && m_parent)
        m_parent->Notify(0xa, (c_GAM_node *)this, 0, 0);
    s_GUI_rc rc;
    rc.l = m_x + m_rc.l;
    rc.t = m_y + m_rc.t;
    rc.r = m_rc.r + m_x;
    rc.b = m_rc.b + m_y;
    if (m_parent)
        m_parent->Notify(0x21, 0, (int)&rc, 4);
    void **list;
    unsigned int n;
    if (!GAM_10023c40(m_list, &list, &n) && n) {
        for (unsigned int i = 0; i < n; i++) {
            c_GAM_wnd *w = (c_GAM_wnd *)list[i];
            if (--w->m_c0 == 0)
                delete w;
        }
        GAM_Delete(list);
    }
    if (m_flags & 2) {
        m_flags &= ~2;
        if (m_parent)
            m_parent->Notify(0xd, (c_GAM_node *)this, 0, 0);
    }
    for (int k = 0; k < 9; k++)
        if (m_res[k])
            m_res[k]->Release();
    if (m_parent)
        GAM_10023ba0(((s_GUI_parent *)m_parent)->m_list, (int)this);
    GAM_10023ba0(*m_20, m_dc);
    if (m_1c && !(m_flags & 0x800))
        m_1c->Release();
    if (m_b8) {
        HeapFree(g_1077774c, 0, m_b8);
        m_b8 = 0;
    }
    if (m_bc)
        m_bc->Release();
    GAM_10023cb0(m_e4, 1, 0);
    GAM_10023cb0(m_list, 1, 0);
}
