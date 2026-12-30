// Swarm 51: server list row filling and the map list editing keys.
#include <windows.h>
#include <string.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void VER_UnPackTime(unsigned long t, unsigned long *a, unsigned long *b, unsigned long *c);
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrToWcs(unsigned short *dst, const char *src);         // 0x100239b0
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
extern unsigned short g_10208004[];
extern unsigned short g_10205964[];
extern unsigned short g_10207fe4[];
extern char g_1021e8fc[];
extern int g_1071c11c;

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70
    ~c_GAM_flag01();                                // 0x10102610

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
    void *m_04;                     // +0x04
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
    s_GAM_vecI m_14;                // +0x14
};

class c_GAM_table {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cell *in);  // 0x10017b30
    int SetIcon(unsigned int row, unsigned int col, int i, void *f);  // 0x10017df0
};

class c_GAM_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};

struct s_GAM_favIn {
    int _00[8];
    int m_20;                       // +0x20
    int _24[5];
    unsigned int m_38;              // +0x38
};

struct s_GAM_favSrc {
    int m_00;
    char m_04[16];
    int m_14;                       // +0x14
    unsigned long m_18;             // +0x18
    unsigned long m_1c;             // +0x1c
    unsigned short *m_20;           // +0x20
    char *m_24;                     // +0x24
    s_GAM_favIn *m_28;              // +0x28
};

class c_GAM_mpWnd {
public:
    void Func_100f5860(int row, s_GAM_favSrc *p, s_GAM_favIn *a);

    int _00[62];
    c_GAM_hnode *m_f8;              // +0xf8
    int _fc[194];
    c_GAM_table *m_404;             // +0x404
    int _408[59];
    int m_4f4, m_4f8, m_4fc, m_500, m_504; // +0x4f4
    int _508[12];
    void *m_538;                    // +0x538
    void *m_53c;                    // +0x53c
    int _540;
    void *m_544;                    // +0x544
    int _548[7];
    s_GAM_favSrc *m_564;            // +0x564
};

// FUNCTION: GAME 0x100f5860
void c_GAM_mpWnd::Func_100f5860(int row, s_GAM_favSrc *p, s_GAM_favIn *a)
{
    s_GAM_cell cell;
    p->m_28 = a;
    if (a)
        p->m_00 = (a->m_38 >> 3) & 1;
    if (!m_404 || row == -1)
        return;
    if (m_404->GetCell(row, 0, &cell) == -1)
        return;
    cell.m_04 = p;
    if (a && a->m_20 == g_1071c11c)
        cell.m_00 &= ~2;
    else
        cell.m_00 |= 2;
    m_404->SetCell(row, 0, &cell);
    if (a) {
        m_404->SetIcon(row, 0, 0, m_53c);
        if (a->m_38 & 1)
            m_404->SetIcon(row, 0, 1, m_538);
        else
            m_404->SetIcon(row, 0, 1, m_544);
    } else {
        m_404->SetIcon(row, 0, 0, m_544);
        m_404->SetIcon(row, 0, 1, m_544);
    }
    cell.m_08 = p->m_20;
    m_404->SetCell(row, m_4f4, &cell);
    unsigned short buf[260];
    if (p->m_00)
        GAM_WSprintf(buf, g_10208004, WTXT_Get(0x193b), p->m_14);
    else {
        unsigned short name[260];
        GAM_StrToWcs(name, p->m_04);
        GAM_WSprintf(buf, g_10208004, name, p->m_14);
    }
    cell.m_08 = buf;
    m_404->SetCell(row, m_4f8, &cell);
    char pass[260];
    int len;
    if (p->m_24) {
        len = GAM_StrLen(p->m_24);
        if ((unsigned int)len > 0)
            memset(pass, '*', len);
        pass[len] = 0;
        cell.m_08 = pass;
    } else {
        len = 0;
        cell.m_08 = g_1021e8fc;
    }
    m_404->SetCell(row, m_4fc, &cell);
    if (p->m_1c) {
        unsigned long y, mo, d;
        VER_UnPackTime(p->m_1c, &y, &mo, &d);
        GAM_WSprintf(buf, g_10205964, y, mo, d);
        cell.m_08 = buf;
    } else
        cell.m_08 = "----.--.--";
    m_404->SetCell(row, m_500, &cell);
    if (p->m_18) {
        GAM_WSprintf(buf, g_10207fe4, p->m_18 / 60, p->m_18 % 60);
        cell.m_08 = buf;
    } else
        cell.m_08 = "--:--";
    m_404->SetCell(row, m_504, &cell);
    if (m_564 == p) {
        s_GAM_favIn *o = p->m_28;
        int on = 1;
        if (o) {
            if ((o->m_38 & 1) && !len)
                on = 0;
            if (o->m_20 != g_1071c11c)
                on = 0;
        } else
            on = 0;
        m_f8->SetHidden(on);
    } else
        m_f8->SetHidden(0);
}

class c_GAM_list {
public:
    unsigned int Add(const c_GAM_flag01 &s);        // 0x1000e270
    int Insert(int pos, const c_GAM_flag01 &s);     // 0x1000e670
    int Delete(unsigned int i);                     // 0x1000e9b0
    int GetItemText(unsigned int i, c_GAM_flag01 *out); // 0x1000ed70
    int Func_1000edb0(int i, int v);                // 0x1000edb0
    int Func_1000ede0(int i);                       // 0x1000ede0
    unsigned int Count();                           // 0x1000dc90
    int Select(unsigned int i, int on);             // 0x1000dca0
    int Select2(unsigned int i, int on);            // 0x1000dde0
    int GetSel();                                   // 0x10017ee0
};

class c_GAM_srvDlg {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Close();                           // +0x18
    void Store();                                   // 0x10106b10
    void Fill();                                    // 0x101068e0
    void SetDefault();                              // 0x10106730
    int FindPos(unsigned int second, int id);       // 0x101065f0
    int OnKey(int id, int msg, int a, int b);

    int _04[116];
    c_GAM_list *m_1d4;              // +0x1d4
    c_GAM_list *m_1d8;              // +0x1d8
    int m_1dc, m_1e0, m_1e4, m_1e8, m_1ec, m_1f0, m_1f4, m_1f8;
};

// FUNCTION: GAME 0x10106200
int c_GAM_srvDlg::OnKey(int id, int msg, int a, int b)
{
    switch (msg) {
    default:
        return 0;
    case 0x101:
        if (id == m_1ec) {
            Store();
            Close();
        } else if (id == m_1f0) {
            Close();
        } else if (id == m_1f4) {
            Fill();
        } else if (id == m_1f8) {
            SetDefault();
        } else if (id == m_1e8) {
            c_GAM_flag01 s;
            int i = m_1d8->GetSel();
            if (i != 0xeeeeeeee && i + 1 != m_1d8->Count()) {
                m_1d8->GetItemText(i, &s);
                int v = m_1d8->Func_1000ede0(i);
                m_1d8->Delete(i);
                int n = m_1d8->Insert(i + 1, s);
                m_1d8->Func_1000edb0(n, v);
                m_1d8->Select(n, 1);
            }
        } else if (id == m_1e4) {
            c_GAM_flag01 s;
            int i = m_1d8->GetSel();
            if (i != 0xeeeeeeee && i != 0) {
                m_1d8->GetItemText(i, &s);
                int v = m_1d8->Func_1000ede0(i);
                m_1d8->Delete(i);
                int n = m_1d8->Insert(i - 1, s);
                m_1d8->Func_1000edb0(n, v);
                m_1d8->Select(n, 1);
            }
        } else if (id == m_1e0) {
            c_GAM_flag01 s;
            int i = m_1d8->GetSel();
            if (i == 0xeeeeeeee)
                break;
            m_1d8->GetItemText(i, &s);
            int v = m_1d8->Func_1000ede0(i);
            unsigned int num = m_1d8->Count();
            m_1d8->Delete(i);
            if (num > 1)
                m_1d8->Select(i + (i + 1 == num ? -1 : 0), 1);
            int n = FindPos(1, v);
            if (n != -1)
                n = m_1d4->Insert(n, s);
            else
                n = m_1d4->Add(s);
            m_1d4->Func_1000edb0(n, v);
            m_1d4->Select2(-1, 0);
            m_1d4->Select(n, 1);
        } else if (id == m_1dc) {
            c_GAM_flag01 s;
            int i = m_1d4->GetSel();
            if (i != 0xeeeeeeee) {
                m_1d4->GetItemText(i, &s);
                int v = m_1d4->Func_1000ede0(i);
                unsigned int num = m_1d4->Count();
                m_1d4->Delete(i);
                if (num > 1)
                    m_1d4->Select(i + (i + 1 == num ? -1 : 0), 1);
                int n = m_1d8->Add(s);
                m_1d8->Func_1000edb0(n, v);
                m_1d8->Select2(-1, 0);
                m_1d8->Select(n, 1);
            }
        }
        break;
    }
    return 1;
}
