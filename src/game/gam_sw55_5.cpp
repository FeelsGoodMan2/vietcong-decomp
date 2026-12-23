// Swarm 55: key binding dialog, conflict marking.
#include <windows.h>
#include <stdio.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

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

struct s_GAM_keyDef {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};
extern s_GAM_keyDef g_101e8a30[];
extern char g_1021e8fc[];

class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
};

class c_GAM_table {
public:
    int Get118();                                   // 0x10017ed0
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cell *in);  // 0x10017b30
};

struct s_GAM_bind {
    int m_id;
    int m_k1a, m_k1b;
    int m_k2a, m_k2b;
    int m_14;
};

class c_GAM_dlgCtl {
public:
    int Func_101094f0(unsigned int a, int b);

    int Find(unsigned int id)
    {
        for (unsigned int i = 0; i < 0x3c; i++)
            if (m_2b8[i].m_id == id)
                return i;
        return -1;
    }

    int _00[0xae];
    s_GAM_bind *m_2b8;              // +0x2b8
    int _2bc[8];
    c_GAM_wndText *m_2dc;           // +0x2dc
    int _2e0;
    c_GAM_table *m_2e4;             // +0x2e4
};

static inline int GAM_KeyLocked(int id)
{
    for (s_GAM_keyDef *k = g_101e8a30; k->m_00; k++)
        if (k->m_00 == id && (k->m_04 & 0x1000))
            return 1;
    return 0;
}

static inline int GAM_KeyIndex(int id)
{
    for (int k = 0; g_101e8a30[k].m_00; k++)
        if (g_101e8a30[k].m_00 == id)
            return k;
    return -1;
}

#define GAM_MARK_CONFLICT()                                         \
    {                                                               \
        for (unsigned int r = 0; r < (unsigned int)m_2e4->Get118(); r++) { \
            m_2e4->GetCell(r, 0, &cell);                            \
            if (cell.m_04 == m_2b8[i].m_id) {                       \
                cell.m_10 = 0x99ee1122;                             \
                m_2e4->SetCell(r, 0, &cell);                        \
                count++;                                            \
                break;                                              \
            }                                                       \
        }                                                           \
        if (!found)                                                 \
            found = m_2b8[i].m_id;                                  \
    }

// STUB: GAME 0x101094f0 three bytes, one constant/register
int c_GAM_dlgCtl::Func_101094f0(unsigned int a, int b)
{
    s_GAM_cell cell;
    int found = 0;
    int idx = Find(a);
    if (idx == -1)
        return 0;
    int count = 0;
    for (unsigned int i = 0; i < 0x3c; i++) {
        if (m_2b8[i].m_id == a)
            continue;
        if (GAM_KeyLocked(m_2b8[i].m_id))
            continue;
        if (m_2b8[i].m_k1a == m_2b8[idx].m_k1a && m_2b8[i].m_k1b == m_2b8[idx].m_k1b && m_2b8[idx].m_k1a)
            GAM_MARK_CONFLICT()
        if (m_2b8[i].m_k2a == m_2b8[idx].m_k1a && m_2b8[i].m_k2b == m_2b8[idx].m_k1b && m_2b8[idx].m_k1a)
            GAM_MARK_CONFLICT()
        if (m_2b8[i].m_k1a == m_2b8[idx].m_k2a && m_2b8[i].m_k1b == m_2b8[idx].m_k2b && m_2b8[idx].m_k2a)
            GAM_MARK_CONFLICT()
        if (m_2b8[i].m_k2a == m_2b8[idx].m_k2a && m_2b8[i].m_k2b == m_2b8[idx].m_k2b && m_2b8[idx].m_k2a)
            GAM_MARK_CONFLICT()
    }
    if (b && b == a) {
        if (!found) {
            m_2dc->SetTextA(g_1021e8fc);
        } else {
            unsigned short text[260];
            swprintf(text, L"%s %s", WTXT_Get(0x1fb7), WTXT_Get(g_101e8a30[GAM_KeyIndex(found)].m_08));
            m_2dc->SetTextW(text);
        }
    }
    return count;
}
