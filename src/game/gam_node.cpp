// game.dll - c_GAM_node helpers kept out of line.
#include <windows.h>
#include <logs.h>
#include "gam_obj.h"

// FUNCTION: GAME 0x10003170
void c_GAM_node::MarkDirty() { m_flags |= 0x10; }

// FUNCTION: GAME 0x1000dc60
int c_GAM_inner::SwapF0(int v)
{
    int old = m_f0;
    m_f0 = v;
    return old;
}

// FUNCTION: GAME 0x1000dc80
int c_GAM_inner::GetF0() { return m_f0; }

// FUNCTION: GAME 0x1000dc90
unsigned int c_GAM_inner::Func_1000dc90() { return m_numItems; }

// FUNCTION: GAME 0x1000dff0
int c_GAM_inner::Func_1000dff0(unsigned int i)
{
    if (i >= m_numItems)
        return 0;
    return (~m_items[i]->m_flags >> 1) & 1;
}

// FUNCTION: GAME 0x1000e110
void c_GAM_inner::Func_1000e110() { m_08.Func_10102610(); }

// FUNCTION: GAME 0x1000e120
int c_GAM_inner::Get11c() { return m_11c; }

// FUNCTION: GAME 0x1000ede0
int c_GAM_inner::Func_1000ede0(int i)
{
    if ((unsigned int)i >= m_numItems)
        return -1;
    return m_items[i]->m_04;
}

// FUNCTION: GAME 0x1000ee40
void c_GAM_inner::Set110(int v) { m_110 = v; }

// FUNCTION: GAME 0x1000ee50
void c_GAM_inner::Func_1000ee50(int a) { m_114.Func_10003e10(a); }

// FUNCTION: GAME 0x1000ee70
void c_GAM_inner::Func_1000ee70(int a) { m_114.Func_10003e70(a); }


class c_GAM_flagPair {
public:
    c_GAM_flagPair();                               // 0x10019950
    c_GAM_flagPair(const c_GAM_flagPair &o);        // 0x10019960

    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
};

// FUNCTION: GAME 0x10019950
c_GAM_flagPair::c_GAM_flagPair() {}

// STUB: GAME 0x10019960 copy constructor; compare.py cannot tell overloaded constructors apart
c_GAM_flagPair::c_GAM_flagPair(const c_GAM_flagPair &o) : m_00(o.m_00), m_04(o.m_04), m_08(o.m_08) {}


// FUNCTION: GAME 0x1000df00
int c_GAM_inner::CountFlagged()
{
    int n = 0;
    if ((short)m_f0 == 1)
        return 0;
    for (unsigned int i = 0; i < m_numItems; i++)
        if (m_items[i]->m_flags & 1)
            n++;
    return n;
}

// FUNCTION: GAME 0x1000edb0
int c_GAM_inner::Func_1000edb0(int i, int v)
{
    if ((unsigned int)i >= m_numItems)
        return -1;
    s_GAM_innerItem *p = m_items[i];
    int old = p->m_04;
    p->m_04 = v;
    return old;
}

// FUNCTION: GAME 0x1000ee10
int c_GAM_inner::SetItem14(unsigned int i, int v)
{
    if (i >= m_numItems)
        return 0;
    m_items[i]->m_14 = v;
    return 1;
}

class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

// FUNCTION: GAME 0x100018f0
void c_GAM_node::SetFlagBits(unsigned int f)
{
    f &= 0x31e1;
    unsigned long old = m_flags;
    if (f) {
        m_flags = old | f;
        if (m_flags != old && f != 0x2000) {
            m_flags |= 0x10;
            if (f & 0x20) {
                Func_100022f0(0x22, 0, 0, 0xc);
                Func_100022f0(0xc2, 1, 0, 8);
            }
        }
    }
}

// STUB: GAME 0x10001950 uses edi for the new flags value
void c_GAM_node::ClrFlagBits(unsigned int f)
{
    f &= 0x31e1;
    unsigned long old = m_flags;
    if (f) {
        unsigned long n = old & ~f;
        m_flags = n;
        if (n != old && f != 0x2000) {
            m_flags = n | 0x10;
            if (f & 0x20) {
                Func_100022f0(0x22, 0, 0, 0xc);
                Func_100022f0(0xc2, 0, 0, 8);
            }
        }
    }
}

int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_10023b10(int a, int b, int c, int d, int e); // 0x10023b10

// FUNCTION: GAME 0x10001d80
c_GAM_nodeOwner *c_GAM_node::SetOwner(c_GAM_nodeOwner *o)
{
    c_GAM_nodeOwner *old = m_owner;
    if (old != o) {
        if (old)
            GAM_10023ba0(old->m_34, (int)this);
        if (o)
            GAM_10023b10(o->m_34, (int)this, 0, -1, 0);
        m_owner = o;
    }
    return old;
}

// FUNCTION: GAME 0x100028c0
void c_GAM_node::Func_100028c0()
{
    if (!(m_flags & 4) && (m_flags & 0x80)) {
        if (m_owner)
            m_owner->Notify(0x12, this, 0, 0);
        m_flags |= 4;
        V9(0xc0, 1, 0);
        m_flags |= 0x10;
    }
}

// FUNCTION: GAME 0x10002f50
int c_GAM_node::SetRes(c_GAM_ref8 *r, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (r)
        r->Acquire();
    if (m_res[i])
        m_res[i]->Release();
    m_res[i] = r;
    return 0;
}

// FUNCTION: GAME 0x10003050
void c_GAM_node::SetPos(int x, int y)
{
    if (x != m_04 || y != m_08) {
        Func_100022f0(0x22, 0, 0, 0xc);
        m_04 = x;
        m_08 = y;
        Func_100022f0(0x22, 0, 0, 0xc);
    }
}

// STUB: GAME 0x10001260 value and count registers swapped
unsigned long GAM_EncodeSigned7(unsigned long v, int n)
{
    v &= 0xffffff;
    if (n > 127)
        n = 127;
    else if (n < -127)
        n = -127;
    if (n < 0)
        n = -n | 0xffffff80;
    return v | (n << 24);
}

// FUNCTION: GAME 0x10001d00
void c_GAM_node::Func_10001d00()
{
    if (m_flags & 0x400) {
        if (m_c8) {
            if (m_owner)
                m_owner->Notify(0x2b, NULL, 0, 0);
            m_c8 = 0;
        }
        m_flags &= ~0x400;
        V7(10, 0, 0, 0);
        Func_100027c0(10, 0, 0);
    }
}

// FUNCTION: GAME 0x10002a80
void c_GAM_node::Func_10002a80()
{
    if ((m_flags & 0x100) && !(m_flags & 8)) {
        if (m_owner)
            m_owner->Notify(0x16, this, 0, 0);
        m_flags |= 8;
        if (m_e0)
            m_e0->Func_10002a80();
        if (m_owner)
            m_owner->Notify(0x27, this, 0, 0);
        V9(0x16, 1, 0);
        m_flags |= 0x10;
    }
}

extern HANDLE g_heap;

struct s_GAM_rcbuf {
    ~s_GAM_rcbuf()
    {
        if (m_data) {
            HeapFree(g_heap, 0, m_data);
            m_data = NULL;
        }
    }
    void Release()
    {
        if (--m_refs == 0)
            delete this;
    }

    void *m_data;                   // +0x00
    int m_refs;                     // +0x04
};

// FUNCTION: GAME 0x10002ef0
void c_GAM_node::SetBuf(s_GAM_rcbuf *b)
{
    if (m_bc) {
        m_bc->Release();
        m_bc = NULL;
    }
    if (b) {
        m_bc = b;
        b->m_refs++;
    }
}

// FUNCTION: GAME 0x10002fa0
int c_GAM_node::GetRes(unsigned int i, c_GAM_ref8 **out)
{
    if (i >= 9)
        return 7;
    if (m_res[i]) {
        m_res[i]->Acquire();
        *out = m_res[i];
        return 0;
    }
    *out = NULL;
    return 12;
}
