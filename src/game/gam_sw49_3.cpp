// Swarm 49: dialog methods working on the grid with temporary cell objects.
#include <windows.h>
#include <string.h>

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70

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

struct s_GAM_efArgs {
    class c_GAM_mpWnd *m_00;
    class c_GAM_grid *m_04;
    int m_08;
};

class c_GAM_font;

class c_GAM_grid {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void SetSel(unsigned int row, int a, int b); // +0x30

    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cell *in);  // 0x10017b30
    int SetIcon(unsigned int row, unsigned int col, int i, c_GAM_font *f); // 0x10017df0
    int AddIcon(unsigned int row, unsigned int col, c_GAM_font *f);   // 0x10017c90
    int Get118();                                   // 0x10017ed0
    int Add(s_GAM_cell *c);                         // 0x10016c90
    void Clear();                                   // 0x10018090
    int SwapF8(int v);                              // 0x10018280
    int GetMetric(int which);                       // 0x100184c0
    void SetColor(int firstOnly);                   // 0x10018520
    int GetCellRect(unsigned int row, unsigned int col, RECT *r); // 0x100182a0
    int EnsureVisible(unsigned int row, int mode, int on); // 0x100183f0
    void SetCallback(void (*f)(int, int, s_GAM_efArgs *), s_GAM_efArgs *p); // 0x10017440
};

void GAM_100eeb10(int a, int b, s_GAM_efArgs *p);   // 0x100eeb10
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_MutexRead(void *m, int *out);               // 0x10023be0
int GAM_10023b80(void *h, int i, int *key, void *out); // 0x10023b80
int GAM_10023ba0(void *h, int key);                 // 0x10023ba0
int GAM_10023af0(void *h, void *key, void *val, int d); // 0x10023af0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x10023390
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
extern HANDLE g_1077774c;
extern char g_1021e8fc[];

struct s_GAM_slotVal {
    int _00[10];
    int m_28;
};

class c_GAM_wnd404 {
public:
    void Clear404();

    int _00[0x101];
    c_GAM_grid *m_404;              // +0x404
    int _408[79];
    c_GAM_font *m_544;              // +0x544
    int _548[13];
    void *m_57c;                    // +0x57c
};

// FUNCTION: GAME 0x100f5540
void c_GAM_wnd404::Clear404()
{
    s_GAM_cell cell;
    if (!m_404)
        return;
    int n = m_404->Get118();
    for (unsigned int i = 0; i < (unsigned int)n; i++) {
        m_404->SetIcon(i, 0, 0, m_544);
        m_404->SetIcon(i, 0, 1, m_544);
        m_404->GetCell(i, 0, &cell);
        cell.m_00 |= 2;
        m_404->SetCell(i, 0, &cell);
    }
    int r = GAM_MutexRead(m_57c, &n);
    if (r || !n)
        return;
    for (unsigned int j = 0; j < (unsigned int)n; j++) {
        int key;
        s_GAM_slotVal *v;
        r = GAM_10023b80(m_57c, j, &key, &v);
        if (!r) {
            v->m_28 = 0;
            GAM_10023ba0(m_57c, key);
        }
    }
}

struct s_GAM_fav {
    int _00[5];
    int m_14;
    int _18[8];
    unsigned int m_38;              // +0x38
    int _3c[2];
    unsigned short *m_44;           // +0x44
};

struct s_GAM_favSrc {
    int m_00;
    char m_04[0x10];
    int m_14;                       // +0x14
    int _18[2];
    unsigned short *m_20;           // +0x20
    int _24;
    void *m_28;                     // +0x28
};

struct s_GAM_favIn {
    int m_00;
    char m_04[0x10];
    int m_14;                       // +0x14
    int _18[8];
    unsigned int m_38;              // +0x38
    int _3c[2];
    unsigned short *m_44;           // +0x44
};

class c_GAM_mpWnd {
public:
    void AddFav(s_GAM_favIn *a);
    void Refresh();
    void Func_100f5860(int row, s_GAM_favSrc *p, s_GAM_favIn *a); // 0x100f5860
    void Func_100f6380(void *v);                    // 0x100f6380

    int _00[72];
    class c_GAM_wndText *m_120;     // +0x120
    class c_GAM_wndText *m_124;     // +0x124
    int _128[77];
    c_GAM_grid *m_25c;              // +0x25c
    int _260[105];
    c_GAM_grid *m_404;              // +0x404
    int _408[64];
    int m_508;                      // +0x508
    int _50c[14];
    c_GAM_font *m_544;              // +0x544
    int _548[6];
    int m_560;                      // +0x560
    int _564[2];
    void *m_56c;                    // +0x56c
    int _570;
    int m_574;                      // +0x574
    int m_578;                      // +0x578
    void *m_57c;                    // +0x57c
};

// FUNCTION: GAME 0x100f56c0
void c_GAM_mpWnd::AddFav(s_GAM_favIn *a)
{
    s_GAM_cell cell;
    s_GAM_favSrc *p = (s_GAM_favSrc *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_favSrc));
    GAM_ZeroMem(p, sizeof(s_GAM_favSrc));
    p->m_14 = a->m_14;
    p->m_28 = a;
    p->m_00 = (a->m_38 >> 3) & 1;
    GAM_StrCpy(p->m_04, a->m_04);
    p->m_20 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(a->m_44) * 2 + 2);
    GAM_WcsCpy(p->m_20, a->m_44);
    GAM_10023af0(m_57c, p, p, -2);
    a->m_38 |= 0x10;
    if (m_404) {
        GAM_ZeroMem(&cell, sizeof(cell));
        cell.m_04 = (int)p;
        cell.m_08 = g_1021e8fc;
        int row = m_404->Add(&cell);
        m_404->AddIcon(row, 0, m_544);
        m_404->AddIcon(row, 0, m_544);
        Func_100f5860(row, p, a);
        s_GAM_efArgs s;
        s.m_00 = this;
        s.m_08 = m_508;
        s.m_04 = m_404;
        m_404->SetCallback(GAM_100eeb10, &s);
    }
}

class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
};

// FUNCTION: GAME 0x100f41a0
void c_GAM_mpWnd::Refresh()
{
    s_GAM_cell cell;
    int n;
    int r = GAM_MutexRead(m_56c, &n);
    if (r || !n)
        return;
    unsigned short buf[200];
    m_574 = 0;
    m_578 = 0;
    GAM_swprintf(buf, (const unsigned short *)L"%s: %d", WTXT_Get(0x1906), m_578);
    m_124->SetTextW(buf);
    GAM_swprintf(buf, (const unsigned short *)L"%s: %d", WTXT_Get(0x1905), m_574);
    m_120->SetTextW(buf);
    m_25c->Clear();
    for (unsigned int i = 0; i < (unsigned int)n; i++) {
        int key;
        void *v;
        r = GAM_10023b80(m_56c, i, &key, &v);
        if (!r) {
            Func_100f6380(v);
            GAM_10023ba0(m_56c, key);
        }
    }
    n = m_25c->Get118();
    for (unsigned int j = 0; j < (unsigned int)n; j++) {
        m_25c->GetCell(j, 0, &cell);
        if (cell.m_04 == m_560) {
            m_25c->SetSel(j, 1, 1);
            break;
        }
    }
}

class c_GAM_outer {
public:
    int Func_1000b3c0(int a, c_GAM_flag01 *s);      // 0x1000b3c0
    int Func_1000b400(int a);                       // 0x1000b400
    int Get108();                                   // 0x1000b430
};

struct s_GAM_188 {
    int m_00, m_04;
    unsigned int m_08;
    int m_0c, m_10;
};

class c_GAM_ctl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Size(int w, int h);                // +0x14
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
};

class c_GAM_gridOwner {
public:
    void Commit(int a);
    void Layout(int row);
    void Add();
    void Select(int key, int b, void *c);           // 0x100feac0

    int _00[63];
    c_GAM_grid *m_fc;               // +0xfc
    int _100[25];
    int m_164;                      // +0x164
    int _168;
    c_GAM_outer *m_16c;             // +0x16c
    c_GAM_outer *m_170;
    c_GAM_outer *m_174;
    c_GAM_ctl *m_178;               // +0x178
    c_GAM_ctl *m_17c;
    int _180[2];
    s_GAM_188 *m_188;               // +0x188
};

// STUB: GAME 0x100fede0 eax/ecx swapped between the record pointer and the switch value
void c_GAM_gridOwner::Commit(int a)
{
    s_GAM_cell cell;
    GAM_ZeroMem(&cell, sizeof(cell));
    int sel = m_16c->Get108();
    cell.m_04 = m_16c->Func_1000b400(sel);
    m_16c->Func_1000b3c0(sel, &cell.m_08);
    m_fc->SetCell(a, 0, &cell);
    sel = m_170->Get108();
    cell.m_04 = m_170->Func_1000b400(sel);
    m_170->Func_1000b3c0(sel, &cell.m_08);
    m_fc->SetCell(a, 1, &cell);
    sel = m_174->Get108();
    cell.m_04 = m_174->Func_1000b400(sel);
    m_174->Func_1000b3c0(sel, &cell.m_08);
    m_fc->SetCell(a, 2, &cell);
    char buf[20];
    s_GAM_188 *p = m_188;
    switch (p->m_04) {
    case 1: {
        unsigned int m = p->m_08 / 60;
        GAM_sprintf(buf, "%02d:%02d", m, p->m_08 - m * 60);
        break;
    }
    case 2:
        GAM_sprintf(buf, "%d", p->m_0c);
        break;
    case 4:
        GAM_sprintf(buf, "%d", p->m_10);
        break;
    }
    cell.m_08 = buf;
    cell.m_04 = (int)m_188;
    m_fc->SetCell(a, 3, &cell);
}

// FUNCTION: GAME 0x100ff180
void c_GAM_gridOwner::Layout(int row)
{
    s_GAM_cell cell;
    RECT r;
    int res = m_fc->GetCellRect(row, 0, &r);
    if (res)
        ((c_GAM_ctl *)m_16c)->ClrFlagBits(0x20);
    else {
        ((c_GAM_ctl *)m_16c)->SetFlagBits(0x20);
        ((c_GAM_ctl *)m_16c)->Move(r.left, r.top);
        ((c_GAM_ctl *)m_16c)->Size(r.right + 1, r.bottom + 1);
    }
    res = m_fc->GetCellRect(row, 1, &r);
    if (res)
        ((c_GAM_ctl *)m_170)->ClrFlagBits(0x20);
    else {
        ((c_GAM_ctl *)m_170)->SetFlagBits(0x20);
        ((c_GAM_ctl *)m_170)->Move(r.left, r.top);
        ((c_GAM_ctl *)m_170)->Size(r.right + 1, r.bottom + 1);
    }
    res = m_fc->GetCellRect(row, 2, &r);
    if (res)
        ((c_GAM_ctl *)m_174)->ClrFlagBits(0x20);
    else {
        ((c_GAM_ctl *)m_174)->SetFlagBits(0x20);
        ((c_GAM_ctl *)m_174)->Move(r.left, r.top);
        ((c_GAM_ctl *)m_174)->Size(r.right + 1, r.bottom + 1);
    }
    res = m_fc->GetCellRect(row, 3, &r);
    if (res) {
        m_17c->ClrFlagBits(0x20);
        m_178->ClrFlagBits(0x20);
    } else {
        int h = r.bottom;
        m_17c->SetFlagBits(0x20);
        m_17c->Move(r.left, r.top);
        m_17c->Size(r.right - h + 1, r.bottom + 1);
        m_178->SetFlagBits(0x20);
        m_178->Move(r.right - h + r.left, r.top);
        m_178->Size(h + 1, r.bottom + 1);
    }
}

struct s_GAM_row20 {
    int m_00[5];
};

// FUNCTION: GAME 0x100feb90
void c_GAM_gridOwner::Add()
{
    s_GAM_cell c1;
    s_GAM_cell c2;
    c1.m_00 = 0;
    c1.m_04 = 0;
    c1.m_08 = g_1021e8fc;
    int row = m_fc->Add(&c1);
    m_fc->EnsureVisible(row, 2, 1);
    {
        s_GAM_cell c3;
        for (unsigned int k = 0; k < 4; k++) {
            m_fc->GetCell(row, k, &c3);
            c3.m_08 = g_1021e8fc;
            m_fc->SetCell(row, k, &c3);
        }
    }
    s_GAM_row20 *p = (s_GAM_row20 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_row20));
    int a, b;
    if (m_fc->GetCell(m_164, 3, &c2) != -1 && c2.m_04) {
        *p = *(s_GAM_row20 *)c2.m_04;
        m_fc->GetCell(m_164, 0, &c2);
        a = c2.m_04;
        m_fc->GetCell(m_164, 1, &c2);
        b = c2.m_04;
    } else {
        GAM_ZeroMem(p, sizeof(s_GAM_row20));
        a = -1;
        b = -1;
    }
    c1.m_04 = (int)p;
    m_fc->SetCell(row, 3, &c1);
    m_188 = (s_GAM_188 *)p;
    Select(a, b, p);
    m_164 = row;
    Layout(row);
}

struct s_GAM_keyState {
    int m_00;
    int _04[2];
    int m_0c, m_10, m_14;
};

struct s_GAM_binding {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    int m_08;
    int m_0c;                       // +0x0c
    int m_10;
    int m_14;
};

struct s_INP_UniControl {
    char m_0, m_1, m_2, m_3;
};

__declspec(dllimport) int INP_UC_GetNameW(s_INP_UniControl *c, unsigned long a, unsigned short *name, unsigned long len);

struct s_GAM_keyDef {
    int m_code;
    unsigned int m_mask;
    int m_name;
    int m_0c;
};
extern s_GAM_keyDef g_101e8a30[];

struct s_GAM_keyMsg {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern int g_1071d008;
extern unsigned int g_102088a0[60];

class c_GAM_dlgCtl {
public:
    int Find(int code)
    {
        for (unsigned int i = 0; i < 0x3c; i++)
            if (m_2b8[i].m_00 == code)
                return i;
        return -1;
    }
    int Capture(int row, int col);
    int Assign(s_GAM_keyMsg *m, int b);
    int SetDefault(int f);
    void Func_101094f0(unsigned int a, int b);      // 0x101094f0

    int _00[168];
    s_GAM_keyState m_2a0;           // +0x2a0
    s_GAM_binding *m_2b8;           // +0x2b8
    int _2bc[3];
    int *m_2c8;                     // +0x2c8
    void **m_2cc;                   // +0x2cc
    int _2d0[5];
    c_GAM_grid *m_2e4;              // +0x2e4
};

class c_GAM_node {
public:
    void MarkDirty() { m_28 |= 0x10; }              // 0x10003170

    int _00[10];
    unsigned int m_28;
};

class c_GAM_dirty {
public:
    void MarkDirty();                               // 0x10003170
};

// FUNCTION: GAME 0x10109140
int c_GAM_dlgCtl::Capture(int row, int col)
{
    s_GAM_cell cell;
    m_2e4->GetCell(row, 0, &cell);
    int code = cell.m_04;
    Find(code);
    m_2e4->GetCell(row, col, &cell);
    cell.m_08 = WTXT_Get(0x1fbe);
    m_2e4->SetCell(row, col, &cell);
    ((c_GAM_dirty *)m_2e4)->MarkDirty();
    m_2a0.m_00 = 0;
    m_2a0.m_0c = code;
    m_2a0.m_10 = row;
    m_2a0.m_14 = col;
    *m_2cc = &m_2a0;
    *m_2c8 = 0x21;
    g_1071d008 = 1;
    return 0;
}

// FUNCTION: GAME 0x10109270
int c_GAM_dlgCtl::Assign(s_GAM_keyMsg *m, int b)
{
    s_GAM_cell cell;
    if (!m->m_00)
        return -1;
    int idx = Find(m->m_0c);
    if (idx == -1) {
        char path[260];
        sprintf(path, "%s%s", "cfg\\", "pten_last.ctl");
        if (BF_FileExist(path)) {
            void *f = BF_FileOpen(path, 0x80000000);
            GAM_ZeroMem(path, sizeof(path));
            BF_FileRead(f, path, (unsigned long)BF_FileSize(f));
            BF_FileClose(f);
            COM_message("You have an old version of .ctr file.\nGo to the Pten\\Data\\Cfg directory and delete these files:\n%s\n%s%s",
                        "pten_last.ctl", path, ".ctr");
        } else
            COM_message("Unknown key ID.\n");
        return -1;
    }
    switch (m->m_14) {
    case 2:
        m_2b8[idx].m_0c = m->m_04;
        m_2b8[idx].m_10 = m->m_08;
        break;
    case 1:
        m_2b8[idx].m_04 = m->m_04;
        m_2b8[idx].m_08 = m->m_08;
        break;
    }
    s_INP_UniControl uc;
    unsigned short name[260];
    uc.m_0 = (char)m->m_04;
    uc.m_2 = (char)m->m_08;
    INP_UC_GetNameW(&uc, 0, name, 0x104);
    m_2e4->GetCell(m->m_10, m->m_14, &cell);
    cell.m_08 = name;
    m_2e4->SetCell(m->m_10, m->m_14, &cell);
    ((c_GAM_dirty *)m_2e4)->MarkDirty();
    if (b) {
        m_2e4->SetColor(1);
        for (unsigned int i = 0; i < 60; i++)
            Func_101094f0(g_102088a0[i], m->m_0c);
    }
    return 0;
}

// FUNCTION: GAME 0x1010a660
int c_GAM_dlgCtl::SetDefault(int f)
{
    s_GAM_cell cell;
    m_2e4->Clear();
    m_2e4->SwapF8(0);
    int n = 0;
    for (; g_101e8a30[n].m_code; n++) {
        if (f & g_101e8a30[n].m_mask) {
            cell.m_00 = 0;
            cell.m_04 = g_101e8a30[n].m_code;
            cell.m_08 = WTXT_Get(g_101e8a30[n].m_name);
            cell.m_10 = m_2e4->GetMetric(2);
            int row = m_2e4->Add(&cell);
            int idx = Find(g_101e8a30[n].m_code);
            if (idx != -1) {
                s_INP_UniControl uc;
                unsigned short name[260];
                uc.m_0 = (char)m_2b8[idx].m_04;
                uc.m_2 = (char)m_2b8[idx].m_08;
                INP_UC_GetNameW(&uc, 0, name, 0x104);
                m_2e4->GetCell(row, 1, &cell);
                cell.m_08 = name;
                m_2e4->SetCell(row, 1, &cell);
                uc.m_0 = (char)m_2b8[idx].m_0c;
                uc.m_2 = (char)m_2b8[idx].m_10;
                INP_UC_GetNameW(&uc, 0, name, 0x104);
                m_2e4->GetCell(row, 2, &cell);
                cell.m_08 = name;
                m_2e4->SetCell(row, 2, &cell);
            }
        }
    }
    return n;
}
