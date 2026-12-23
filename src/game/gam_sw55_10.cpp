// Swarm 55: sorting of rows appended to a list.
#include <windows.h>

void GAM_MoveMemBack(void *dst, const void *src, unsigned int n);  // 0x100231e0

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

typedef int (__stdcall *t_GAM_cmp)(s_GAM_cell *a, s_GAM_cell *b, int user);

struct s_GAM_ptrArr : public s_GAM_intArr {
    void Clear()
    {
        for (unsigned int i = 0; i < m_04; i++)
            m_00[i] = 0;
    }
    int Insert(unsigned int i, const int &v)
    {
        if (i > m_08)
            return 0;
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return 0;
        GAM_MoveMemBack(m_00 + i + 1, m_00 + i, (m_08 - i) * 4);
        m_00[i] = v;
        return ++m_08;
    }
};

struct s_GAM_row {
    s_GAM_cell **m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_col {
    int m_00, m_04, m_08, m_0c;
};

struct s_GAM_efArgs;

class c_GAM_grid {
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

    int SetCallback(void (*f)(int, int, s_GAM_efArgs *), s_GAM_efArgs *p);
    int SetRowFlag(unsigned int row, int on);       // 0x10018020
    void MarkDirty();                               // 0x10003170

    int _04[0x40];
    unsigned int m_104;             // +0x104
    int m_108;                      // +0x108
    int _10c;
    s_GAM_row **m_110;              // +0x110
    int _114;
    unsigned int m_118;             // +0x118
    s_GAM_col *m_11c;               // +0x11c
    int _120;
    unsigned int m_124;             // +0x124
};

// STUB: GAME 0x10017440 register allocation
int c_GAM_grid::SetCallback(void (*f)(int, int, s_GAM_efArgs *), s_GAM_efArgs *p)
{
    t_GAM_cmp cmp = (t_GAM_cmp)f;
    s_GAM_ptrArr arr;
    s_GAM_cell a;
    s_GAM_cell b;
    unsigned int col = m_104;
    int dir = col < m_124 ? m_11c[col].m_04 : -1;
    unsigned int start = m_108;
    unsigned int n = m_118;
    if (col >= m_124)
        return -1;
    if (start + 1 == n)
        return 0;
    if (start == arr.m_04) {
        arr.m_08 = 0;
    } else {
        int *q = 0;
        if (start) {
            q = (int *)operator new(start * 4);
            if (q)
                arr.m_08 = 0;
        }
        if (q || !start) {
            operator delete(arr.m_00);
            arr.m_04 = start;
            arr.m_00 = q;
        }
    }
    unsigned int i;
    for (i = 0; i < start; i++)
        arr.Insert(i, ((int *)m_110)[i]);
    for (; i < arr.m_04; i++)
        arr.m_00[i] = 0;
    int old = V11();
    SetRowFlag(old, 0);
    unsigned int count = start;
    unsigned int sel = old;
    for (unsigned int row = start; row < n; row++) {
        if (row < m_118 && col < m_124) {
            s_GAM_cell *c = m_110[row]->m_00[col];
            if (c) {
                a.m_00 = c->m_00;
                a.m_10 = c->m_10;
                a.m_04 = c->m_04;
                a.m_08 = c->m_08;
            }
        }
        unsigned int pos = count;
        for (unsigned int j = 0; j < count; j++) {
            s_GAM_cell *c = ((s_GAM_row *)arr.m_00[j])->m_00[col];
            b.m_00 = c->m_00;
            b.m_04 = c->m_04;
            b.m_08 = c->m_08;
            b.m_10 = c->m_10;
            b.m_14.m_00 = c->m_14.m_00;
            b.m_14.m_04 = c->m_14.m_04;
            b.m_14.m_08 = c->m_14.m_08;
            int r = cmp(&a, &b, (int)p);
            if ((r < 0 && dir == 1) || (r > 0 && dir == 2)) {
                pos = j;
                break;
            }
        }
        arr.Insert(pos, ((int *)m_110)[row]);
        count++;
        if (old != -1 && pos <= sel)
            sel++;
    }
    for (i = 0; i < n; i++)
        ((int *)m_110)[i] = arr.m_00[i];
    if (old != -1)
        V12(sel, 1, 0);
    m_108 = n - 1;
    MarkDirty();
    return 0;
}
