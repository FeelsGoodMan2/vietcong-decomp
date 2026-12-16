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
