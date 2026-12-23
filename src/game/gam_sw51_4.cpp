// Swarm 51: table row editing and the control preset dialog.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void *BF_FileCreate(char *name, int a);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
extern "C" int sprintf(char *buf, const char *fmt, ...);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
extern char g_1021e8fc[];
extern int g_1071c11c;
extern int g_1071d010;

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    ~c_GAM_flag01();                                // 0x10102610
    char *Get();                                    // 0x10003df0
    int Len();                                      // 0x10003e00

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_vecI {
    s_GAM_vecI()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vecI() { delete m_00; }

    int *m_00;
    int m_04, m_08;
};

struct s_GAM_cell {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
    s_GAM_vecI m_14;                // +0x14
};

class c_GAM_table {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cell *in);  // 0x10017b30
    int GetCellRect(unsigned int row, unsigned int col, RECT *r);     // 0x100182a0
};

class c_GAM_tabCtl {
public:
    int Select(int key);                            // 0x10015e10
    int Deselect(int key);                          // 0x10015e80
};

class c_GAM_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};

class c_GAM_edit {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void SetSize(int w, int h);             // +0x14
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetFlagBits(unsigned int f);               // 0x100018f0
    int SetTextA(const char *s);                    // 0x1000c2e0
};

struct s_GAM_owner {
    int _00[8];
    int m_20;                       // +0x20
    int _24[5];
    unsigned char m_38;             // +0x38
};

struct s_GAM_entry {
    int _00[9];
    char *m_24;                     // +0x24
    s_GAM_owner *m_28;              // +0x28
};

class c_GAM_optDlg {
public:
    void SelectEntry(s_GAM_entry *e, int row);
    void GetCur(s_GAM_cell *c) { m_404->GetCell(m_568, m_4fc, c); }
    void SetCur(s_GAM_cell *c) { m_404->SetCell(m_568, m_4fc, c); }

    int _00[62];
    c_GAM_hnode *m_f8;              // +0xf8
    int _fc;
    c_GAM_hnode *m_100;             // +0x100
    int _104[5];
    c_GAM_tabCtl *m_118;            // +0x118
    int _11c[186];
    c_GAM_table *m_404;             // +0x404
    c_GAM_edit *m_408;              // +0x408
    int _40c[60];
    int m_4fc;                      // +0x4fc
    int _500[7];
    int m_51c, m_520;               // +0x51c
    int _524[16];
    s_GAM_entry *m_564;             // +0x564
    int m_568;                      // +0x568
};

// FUNCTION: GAME 0x100f5c40
void c_GAM_optDlg::SelectEntry(s_GAM_entry *e, int row)
{
    s_GAM_cell cell;
    if (m_564 && m_564->m_24) {
        char buf[128];
        int len = GAM_StrLen(m_564->m_24);
        if ((unsigned int)len > 0)
            memset(buf, '*', len);
        buf[len] = 0;
        m_404->GetCell(m_568, m_4fc, &cell);
        cell.m_08 = buf;
        m_404->SetCell(m_568, m_4fc, &cell);
    }
    m_564 = e;
    m_568 = row;
    if (!e) {
        m_568 = -1;
        m_100->SetHidden(0);
        m_f8->SetHidden(0);
        if (m_51c != -1)
            m_118->Deselect(m_51c);
        if (m_520 != -1)
            m_118->Deselect(m_520);
        m_408->ClrFlagBits(0x20);
        return;
    }
    {
        m_100->SetHidden(1);
        if (e->m_28) {
            if (m_51c != -1)
                m_118->Select(m_51c);
            if (m_520 != -1)
                m_118->Select(m_520);
        }
        RECT r;
        m_404->GetCellRect(row, m_4fc, &r);
        m_408->Move(r.left, r.top);
        m_408->SetSize(r.right + 1, r.bottom + 1);
        m_408->SetFlagBits(0x20);
        if (e->m_24)
            m_408->SetTextA(e->m_24);
        else
            m_408->SetTextA(g_1021e8fc);
        GetCur(&cell);
        cell.m_08 = g_1021e8fc;
        SetCur(&cell);
        int len = e->m_24 ? GAM_StrLen(e->m_24) : 0;
        s_GAM_owner *o = e->m_28;
        int on = 1;
        if (o) {
            if ((o->m_38 & 1) && !len)
                on = 0;
            if (o->m_20 != g_1071c11c)
                on = 0;
        } else
            on = 0;
        m_f8->SetHidden(on);
    }
}

class c_GAM_textNode {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450
};

class c_GAM_combo {
public:
    unsigned int AddItemA(const char *a);           // 0x1000b260
    int Func_1000b3a0(int a, const char *b);        // 0x1000b3a0
    int Func_1000b3c0(int a, c_GAM_flag01 *b);      // 0x1000b3c0
    int Get108();                                   // 0x1000b430
    void Pick(unsigned int i, int f);               // 0x1000b440
};

inline int GAM_Join3(char *dst, const char *a, const char *b, const char *c)
{
    int n = 0;
    GAM_ZeroMem(dst, 0x104);
    if (a)
        n += GAM_StrCpy(dst, a);
    if (b)
        n += GAM_StrCpy(dst + n, b);
    if (c)
        n += GAM_StrCpy(dst + n, c);
    return n;
}

inline int GAM_FileExists(const char *path)
{
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    CloseHandle(h);
    return 1;
}

class c_GAM_10109950 {
public:
    int Func_10109950(int a);
    int Func_10109c20(const char *name);            // 0x10109c20

    int _00[184];
    c_GAM_combo *m_2e0;             // +0x2e0
    int _2e4[5];
    c_GAM_textNode *m_2f8;          // +0x2f8
};

// FUNCTION: GAME 0x10109950
int c_GAM_10109950::Func_10109950(int a)
{
    c_GAM_flag01 s1;
    c_GAM_flag01 s2;
    char name[260];
    int idx;
    if (a) {
        m_2f8->GetText(name, 0x104);
        char path[260];
        GAM_Join3(path, "cfg\\", name, ".ctr");
        int exists = GAM_FileExists(path);
        idx = Func_10109c20(name);
        if (idx == -1)
            return -1;
        int item;
        if (!exists)
            item = m_2e0->AddItemA(name);
        else
            item = m_2e0->Func_1000b3a0(0, name);
        m_2e0->Pick(item, 1);
        g_1071d010 = item;
    } else {
        m_2e0->Func_1000b3c0(m_2e0->Get108(), &s2);
        GAM_WcsToStr(name, (const unsigned short *)s2.Get());
        if (!GAM_StrLen(name)) {
            idx = Func_10109c20("Preset00");
            int item = m_2e0->AddItemA("Preset00");
            m_2e0->Pick(item, 1);
            g_1071d010 = item;
        } else
            idx = Func_10109c20(name);
    }
    sprintf(name, "%s%s", "cfg\\", "pten_last.ctl");
    void *f = BF_FileCreate(name, 1);
    if (f) {
        m_2e0->Func_1000b3c0(m_2e0->Get108(), &s2);
        if (s2.Len()) {
            GAM_WcsToStr(name, (const unsigned short *)s2.Get());
            BF_FileWrite(f, name, GAM_StrLen(name));
        }
        BF_FileClose(f);
    }
    return idx;
}
