// Swarm 55: table mouse handler.
#include <windows.h>

int GAM_DecodeSigned7(unsigned long v);             // 0x100012b0

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_intArr {
    s_GAM_intArr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_intArr() { operator delete(m_00); }
    int Resize(unsigned int n, int keep);           // 0x10019990

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_cell {
    int m_00, m_04;
    c_GAM_flag01 m_08;
    int m_10;
    s_GAM_intArr m_14;
};

struct s_GAM_row {
    s_GAM_cell **m_00;
};

struct s_GAM_col {
    int m_00, m_04, m_08, m_0c;
};

struct s_GAM_hit {
    int m_row;
    int m_col;
    RECT m_rc;
};

class c_GAM_table {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual int V11();                              // +0x2c
    virtual void V12(int a, int b, int c);          // +0x30

    void Notify(unsigned int msg, POINT *pt, unsigned long wp, int lp);
    void Func_100028c0();                           // 0x100028c0
    void Invalidate();                              // 0x10002650
    void Revalidate();                              // 0x10002680
    int SendQ(int msg, int a, int b);               // 0x100027c0
    int SetRowFlag(unsigned int row, int on);       // 0x10018020
    int GetCellRect(unsigned int row, unsigned int col, RECT *r);  // 0x100182a0

    int RowAt(int y)
    {
        int pos = m_fc + 1;
        if (y <= pos)
            return m_fc ? -0x34 : -1;
        for (unsigned int i = m_f8; i < m_118; i++) {
            if (y >= pos && y <= m_128[i] + pos)
                return i;
            pos += m_128[i];
            if (pos >= m_18)
                break;
        }
        return -1;
    }
    int ColAt(int x)
    {
        int acc = 0;
        unsigned int i;
        for (i = 0; i < m_124; i++) {
            acc += i < m_124 ? m_11c[i].m_00 : -1;
            if (x <= acc)
                return i;
        }
        return m_124 - 1;
    }

    int _04[5];
    int m_18;                       // +0x18
    int _1c[3];
    int m_28;                       // +0x28
    int _2c[0x33];
    unsigned int m_f8;              // +0xf8
    int m_fc;                       // +0xfc
    int _100[4];
    s_GAM_row **m_110;              // +0x110
    int _114;
    unsigned int m_118;             // +0x118
    s_GAM_col *m_11c;               // +0x11c
    int _120;
    unsigned int m_124;             // +0x124
    int *m_128;                     // +0x128
};

// STUB: GAME 0x10018840 local slot sharing
void c_GAM_table::Notify(unsigned int msg, POINT *pt, unsigned long wp, int lp)
{
    s_GAM_cell cell;
    c_GAM_flag01 str;
    s_GAM_hit hit;
    switch (msg) {
    case 1: {
        Func_100028c0();
        Invalidate();
        int row = RowAt(pt->y);
        if (row == -1)
            break;
        if (row == -0x34) {
            SendQ(0x606, ColAt(pt->x), 0);
            break;
        }
        if (SendQ(0x605, V11(), 1))
            break;
        SetRowFlag(V11(), 0);
        V12(row, 1, 1);
        if (V11() == -1)
            break;
        SendQ(0x601, row, 1);
        hit.m_row = row;
        hit.m_col = ColAt(pt->x);
        GetCellRect(row, hit.m_col, &hit.m_rc);
        SendQ(0x603, (int)&hit, 0);
        break;
    }
    case 2: {
        int row = RowAt(pt->y);
        if (row == -1)
            break;
        if (row == -0x34) {
            SendQ(0x606, ColAt(pt->x), 0);
            break;
        }
        if ((unsigned int)row >= m_118 || !m_124)
            break;
        s_GAM_cell *c = m_110[row]->m_00[0];
        if (!c)
            break;
        cell.m_00 = c->m_00;
        cell.m_10 = c->m_10;
        cell.m_04 = c->m_04;
        cell.m_08 = c->m_08;
        if (cell.m_00 & 2)
            break;
        int col = ColAt(pt->x);
        if (V11() == row)
            SendQ(0x602, row, col);
        break;
    }
    case 3:
        if (m_28 & 2)
            Revalidate();
        break;
    case 0: {
        if (!(wp & 1) || !(m_28 & 2))
            break;
        int row = RowAt(pt->y);
        if (row == -1 || row == -0x34 || row == V11())
            break;
        if (SendQ(0x605, V11(), 1))
            break;
        SetRowFlag(V11(), 0);
        V12(row, 1, 1);
        SendQ(0x601, row, 1);
        hit.m_row = row;
        hit.m_col = ColAt(pt->x);
        GetCellRect(row, hit.m_col, &hit.m_rc);
        SendQ(0x603, (int)&hit, 0);
        break;
    }
    case 8: {
        int d = GAM_DecodeSigned7(wp);
        int row = V11() - d;
        if (row < 0)
            row = 0;
        else if ((unsigned int)row >= m_118)
            row = m_118 - 1;
        if (SendQ(0x605, V11(), 1))
            break;
        V12(V11(), 0, 1);
        V12(row, 1, 1);
        if (V11() != -1)
            SendQ(0x601, row, 1);
        break;
    }
    }
}
