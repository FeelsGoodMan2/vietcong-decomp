// game.dll - c_GAM_node users that must not see MarkDirty or the ref8 bodies inline.
#include <windows.h>
#include <logs.h>
#include "gam_obj.h"

class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

class c_GAM_resNode : public c_GAM_node {
public:
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000

    unsigned char _e4[0x30];
    c_GAM_ref8 *m_res2[9];          // +0x114
};

// FUNCTION: GAME 0x1000a000
int c_GAM_resNode::SetRes(c_GAM_ref8 *r, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (m_res2[i])
        m_res2[i]->Release();
    if (r)
        r->Acquire();
    m_res2[i] = r;
    MarkDirty();
    return 0;
}

class c_GAM_styleNode : public c_GAM_node {
public:
    void SetStyle(unsigned char f);                 // 0x10015c20

    unsigned char _e4[0xc];
    unsigned int m_style;           // +0xf0
};

// FUNCTION: GAME 0x10015c20
void c_GAM_styleNode::SetStyle(unsigned char f)
{
    unsigned int old = m_style;
    unsigned int v = old;
    if (f & 1)
        v = (v & ~2) | 1;
    if (f & 2)
        v = (v & ~1) | 2;
    if (f & 4)
        v = (v & ~8) | 4;
    if (f & 8)
        v = (v & ~4) | 8;
    if (f & 0x10)
        v |= 0x10;
    if (v != old) {
        m_style = v;
        MarkDirty();
    }
}

struct s_GAM_cell {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
};

struct s_GAM_cellRow {
    s_GAM_cell **m_cells;           // +0x00
};

class c_GAM_grid {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int GetMetric(int which);                       // 0x100184c0

    unsigned char _00[0x110];
    s_GAM_cellRow **m_rows;         // +0x110
    unsigned char _114[0x4];
    unsigned int m_numRows;         // +0x118
    unsigned char _11c[0x8];
    unsigned int m_numCols;         // +0x124
    unsigned char _128[0x10];
    int m_138;                      // +0x138
    int m_13c;                      // +0x13c
    int m_140;                      // +0x140
    int m_144;                      // +0x144
    int m_148;                      // +0x148
};

// FUNCTION: GAME 0x10017ad0
int c_GAM_grid::GetCell(unsigned int row, unsigned int col, s_GAM_cell *out)
{
    if (row < m_numRows && col < m_numCols) {
        s_GAM_cell *c = m_rows[row]->m_cells[col];
        if (c) {
            out->m_00 = c->m_00;
            out->m_10 = c->m_10;
            out->m_04 = c->m_04;
            out->m_08 = c->m_08;
            return 0;
        }
    }
    return -1;
}

// FUNCTION: GAME 0x100184c0
int c_GAM_grid::GetMetric(int which)
{
    switch (which) {
    case 1:
        return m_13c;
    case 2:
        return m_138;
    case 3:
        return m_140;
    case 4:
        return m_148;
    case 5:
        return m_144;
    }
    return -1;
}
