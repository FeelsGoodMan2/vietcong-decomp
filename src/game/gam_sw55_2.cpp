// Swarm 55: list box item insert.
#include <windows.h>

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0

    unsigned short *m_00;
    int m_04;
};

class c_GUI_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GUI_scroll {
public:
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
};

class c_GAM_sl6 {
public:
    void Get(int *o);                               // 0x10014830
};

void GAM_MoveMemBack(void *dst, const void *src, unsigned int n);  // 0x100231e0

class c_GAM_ptrArr {
public:
    int Resize(unsigned int n, int keep);           // 0x10019990
    int Add(int v)
    {
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return 0;
        m_00[m_08++] = v;
        return m_08;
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

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_cells : public c_GAM_ptrArr {
    s_GAM_cells(unsigned int n)
    {
        m_00 = (int *)operator new(n * 4);
        m_04 = m_00 ? n : 0;
        m_08 = 0;
    }
};

struct s_GAM_cellIn {
    int m_00, m_04;
    c_GAM_flag01 m_08;
    int m_10;
    POINT m_14_;
    int m_1c;
};

struct s_GAM_rgb {
    int m_0, m_4, m_8;
};

struct s_GAM_cell {
    s_GAM_cell()
    {
        m_18 = 0;
        m_1c = 0;
        m_14.m_0 = 0;
    }
    int m_00, m_04;
    c_GAM_flag01 m_08;
    int m_10;
    union {
        s_GAM_rgb m_14;
        struct {
            int m_14x, m_18, m_1c;
        };
    };
};

class c_GAM_misc {
public:
    int Func_10016880(unsigned int i, const s_GAM_cell *src);
    unsigned int Func_100184a0();                   // 0x100184a0
    void MarkDirty();                               // 0x10003170

    int _00[6];
    int m_18;                       // +0x18
    int _1c;
    c_GUI_styleR *m_20;             // +0x20
    int _24[54];
    int m_fc;                       // +0xfc
    int m_100;                      // +0x100
    int _104;
    int m_108;                      // +0x108
    int _10c;
    c_GAM_ptrArr m_110;             // +0x110
    int _11c[2];
    unsigned int m_124;             // +0x124
    c_GAM_ptrArr m_128;             // +0x128
    c_GUI_scroll *m_134;            // +0x134
};

// STUB: GAME 0x10016880 row pointer kept in another register
int c_GAM_misc::Func_10016880(unsigned int i, const s_GAM_cell *src)
{
    unsigned int count = m_110.m_08;
    if (i > count || !src)
        return -1;
    s_GAM_cells *row = new s_GAM_cells(m_124);
    if (!row)
        return -1;
    for (unsigned int j = 0; j < m_124; j++)
        row->m_00[j] = 0;
    s_GAM_cell *cell = new s_GAM_cell;
    if (!cell)
        return -1;
    cell->m_00 = src->m_00;
    cell->m_04 = src->m_04;
    cell->m_08 = src->m_08;
    cell->m_10 = src->m_10;
    cell->m_14 = src->m_14;
    row->Add((int)cell);

    int h;
    m_20->GetMetric(0x16, &h);
    h--;
    m_128.Insert(i, h);
    int n = m_110.Insert(i, (int)row);
    if (!n) {
        unsigned int size = m_110.m_08 + 0x400;
        m_128.Resize(size, 1);
        if (!m_110.Resize(size, 1)) {
            operator delete(row->m_00);
            operator delete(row);
            return -1;
        }
        n = m_110.Insert(i, (int)row);
        m_128.Insert(i, h);
    }

    unsigned int total = count + 1;
    s_GUI_scrollInfo info;
    if ((int)(total - (unsigned int)(m_18 - m_fc) / (m_100 + 2)) >= 0) {
        ((c_GAM_sl6 *)m_134)->Get((int *)&info);
        info.m_page = (float)(int)Func_100184a0();
        info.m_max = (float)total;
    } else {
        info.m_min = 0;
        info.m_page = 0;
        info.m_max = 0;
        info.m_pos = 0;
        info.m_flags = 2;
        info.m_step = 1.0f;
    }
    m_134->SetInfo(&info);
    m_108 = i ? i - 1 : 0;
    MarkDirty();
    return n - 1;
}
