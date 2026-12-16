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

