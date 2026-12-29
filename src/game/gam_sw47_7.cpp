// Swarm 47: list classes working on temporary strings, and string setters.
#include <windows.h>

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_StrToWcs(unsigned short *dst, const char *src);          // 0x100239b0
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src);  // 0x10023950
extern HANDLE g_1077774c;

class c_GAM_heapBuf {
public:
    ~c_GAM_heapBuf();                               // 0x10102610
    int m_00, m_04;
};

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01(const unsigned short *s);          // 0x10003d00
    c_GAM_flag01(const char *s);                    // 0x10003d50
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

class c_GAM_str {
public:
    int operator==(const c_GAM_flag01 &o);          // 0x10003f30
    int m_00;
};

struct s_GAM_innerItem {
    int _00[2];
    c_GAM_str m_08;                 // +0x08
};

class c_GAM_listInner {
public:
    unsigned int AddA(const char *a);
    unsigned int AddW(const unsigned short *a);
    int InsertW(int pos, const unsigned short *a);
    int Find(unsigned int start, const char *a);
    unsigned int Num() const { return m_128; }
    int FindStr(unsigned int start, const c_GAM_flag01 &s)
    {
        for (unsigned int i = start; i < Num(); i++)
            if (m_120[i]->m_08 == s)
                return i;
        return -1;
    }
    unsigned int Add(const c_GAM_flag01 &s);               // 0x1000e270
    int Insert(int pos, const c_GAM_flag01 &s);           // 0x1000e670

    int _00[72];
    s_GAM_innerItem **m_120;        // +0x120
    int _124;
    unsigned int m_128;             // +0x128
};

// FUNCTION: GAME 0x1000e5b0
unsigned int c_GAM_listInner::AddA(const char *a)
{
    return Add(c_GAM_flag01(a));
}

// FUNCTION: GAME 0x1000e610
unsigned int c_GAM_listInner::AddW(const unsigned short *a)
{
    return Add(c_GAM_flag01(a));
}

// FUNCTION: GAME 0x1000e940
int c_GAM_listInner::InsertW(int pos, const unsigned short *a)
{
    return Insert(pos, c_GAM_flag01(a));
}

static __forceinline int FindLoop(c_GAM_listInner *self, unsigned int start, const c_GAM_flag01 &s)
{
    unsigned int n = self->Num();
    for (unsigned int i = start; i < n; i++) {
        if (self->m_120[i]->m_08 == s)
            return i;
        n = self->Num();
    }
    return -1;
}

// FUNCTION: GAME 0x1000ece0
int c_GAM_listInner::Find(unsigned int start, const char *a)
{
    return FindLoop(this, start, c_GAM_flag01(a));
}

class c_GAM_inner {
public:
    int Select(unsigned int i, int on);             // 0x1000dde0
    int Select2(unsigned int i, int on);            // 0x1000dca0
    int GetItemText(unsigned int i, c_GAM_flag01 *out); // 0x1000ed70
};

class c_GAM_editBox {
public:
    int SetText(c_GAM_flag01 *s);                   // 0x1000c3a0
};

class c_GAM_combo {
public:
    int Pick(unsigned int i, int f);

    int _00[61];
    c_GAM_editBox *m_f4;            // +0xf4
    c_GAM_inner *m_f8;              // +0xf8
    int _fc[3];
    int m_108;                      // +0x108
};

// FUNCTION: GAME 0x1000b440
int c_GAM_combo::Pick(unsigned int i, int f)
{
    c_GAM_flag01 s;
    m_f8->Select(-1, 0);
    int r = m_f8->Select2(i, f);
    m_f8->GetItemText(i, &s);
    m_f4->SetText(&s);
    m_108 = i;
    return r;
}

struct s_GAM_rcstr {
    s_GAM_rcstr(const char *s)
    {
        m_04 = 1;
        m_00 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(s) * 2 + 2);
        if (m_00)
            GAM_StrToWcs(m_00, s);
    }
    s_GAM_rcstr(const unsigned short *s)
    {
        m_04 = 1;
        m_00 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(s) * 2 + 2);
        if (m_00)
            GAM_WcsCpy(m_00, s);
    }
    ~s_GAM_rcstr()
    {
        if (m_00) {
            HeapFree(g_1077774c, 0, m_00);
            m_00 = 0;
        }
    }
    void Release()
    {
        if (--m_04 == 0)
            delete this;
    }

    unsigned short *m_00;           // +0x00
    int m_04;                       // +0x04
};

class c_GAM_textObj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void SetStr(s_GAM_rcstr *s);

    void SetA(const char *a);
    void SetW(const unsigned short *a);
};

// FUNCTION: GAME 0x10002d50
void c_GAM_textObj::SetA(const char *a)
{
    s_GAM_rcstr *s = !a ? 0 : new s_GAM_rcstr(a);
    SetStr(s);
    s->Release();
}

// FUNCTION: GAME 0x10002e20
void c_GAM_textObj::SetW(const unsigned short *a)
{
    s_GAM_rcstr *s = !a ? 0 : new s_GAM_rcstr(a);
    SetStr(s);
    s->Release();
}

struct s_GAM_gridRow {
    struct s_Vec {
        s_Vec()
        {
            m_04 = 0;
            m_08 = 0;
            m_00 = 0;
        }
        ~s_Vec() { delete m_00; }
        char m_alloc;
        int *m_00;
        int m_04, m_08;
    };

    c_GAM_flag01 m_str;
    s_Vec m_vec;
};

struct s_GAM_cell {
    int m_00;
    int m_04;
};

class c_GAM_grid {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
};

class c_GAM_gridOwner {
public:
    void GetRow(int i, int *a, int *b, int *c, int *d);

    int _00[63];
    c_GAM_grid *m_fc;               // +0xfc
};

// FUNCTION: GAME 0x100fefd0
void c_GAM_gridOwner::GetRow(int i, int *a, int *b, int *c, int *d)
{
    s_GAM_gridRow r;
    s_GAM_cell cell;
    m_fc->GetCell(i, 0, &cell);
    *a = cell.m_04;
    m_fc->GetCell(i, 1, &cell);
    *b = cell.m_04;
    m_fc->GetCell(i, 2, &cell);
    *c = cell.m_04;
    m_fc->GetCell(i, 3, &cell);
    *d = cell.m_04;
}
