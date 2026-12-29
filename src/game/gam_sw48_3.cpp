// Swarm 48: font, table, spline path, list item, button row, GUI start and combo box message.
#include <windows.h>

__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long access);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
extern HANDLE g_1077774c;
void GAM_Free(void *p);                             // 0x10023140
void GAM_10003180(int a, int b, const char *s);     // 0x10003180
void GUI_10003190();                                // 0x10003190
int GAM_10023c90(void *a, int b);                   // 0x10023c90
int GAM_10023b10(int a, void *b, void *c, int d, int e); // 0x10023b10
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210

class c_GAM_guib {
public:
    c_GAM_guib()
    {
        m_04 = 0;
        m_0c = 0;
        m_08 = 1;
    }
    virtual ~c_GAM_guib()
    {
        if (m_0c)
            GAM_Free(m_0c);
        if (m_08)
            GAM_10003180(0x12341234, 0, "c_GUIB_BasicObject error: Reference count is not 0!");
    }
    void Release();                                 // 0x100054f0

    void *m_04;                     // +0x04
    int m_08;                       // +0x08
    void *m_0c;                     // +0x0c
};

class c_GAM_font : public c_GAM_guib {
public:
    c_GAM_font(char *name);
    virtual ~c_GAM_font();                          // 0x10009540

    void *m_10;                     // +0x10
    unsigned int m_14, m_18;        // +0x14
    int m_1c;                       // +0x1c
    int m_20, m_24, m_28;           // +0x20
};

// FUNCTION: GAME 0x10009430
c_GAM_font::c_GAM_font(char *name)
{
    m_20 = 0;
    m_14 = 0;
    m_18 = 0;
    m_24 = 0;
    m_28 = 0;
    m_1c = GAM_10023c90(GUI_10003190, 0);
    void *f = BF_FileOpen(name, GENERIC_READ);
    if (f) {
        unsigned int size = (unsigned int)BF_FileSize(f);
        m_10 = VirtualAlloc(0, (size / 0x1000000 + 1) * 0x1000000, MEM_RESERVE, PAGE_READWRITE);
        if (!m_10) {
            BF_FileClose(f);
        } else {
            unsigned int c = (size / 0x1000 + 1) * 0x1000;
            void *q = VirtualAlloc(m_10, c, MEM_COMMIT, PAGE_READWRITE);
            if (q != m_10) {
                BF_FileClose(f);
            } else {
                m_18 = c;
                unsigned int n = BF_FileRead(f, m_10, size);
                BF_FileClose(f);
                if (n == size)
                    m_14 = size;
            }
        }
    }
}

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01(const c_GAM_flag01 &o);            // 0x10003da0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0
    char *Get();                                    // 0x10003df0

    unsigned short *m_00;
    int m_04;
};

class c_GAM_flagPair {
public:
    c_GAM_flagPair();                               // 0x10019950
    ~c_GAM_flagPair();                              // 0x1000e110
    c_GAM_flagPair &operator=(const c_GAM_flagPair &o)
    {
        m_00 = o.m_00;
        m_04 = o.m_04;
        m_08 = o.m_08;
        return *this;
    }

    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
};

class c_GAM_arr16 {
public:
    int Grow(unsigned int n, int keep);

    c_GAM_flagPair *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

// FUNCTION: GAME 0x10019800
int c_GAM_arr16::Grow(unsigned int n, int keep)
{
    if (n == m_04) {
        if (!keep)
            m_08 = 0;
        return 1;
    }
    c_GAM_flagPair *p;
    if (n) {
        p = new c_GAM_flagPair[n + 1];
        if (!p)
            return 0;
        if (keep) {
            int c = n < m_04 ? n : m_04;
            for (int i = 0; i < c; i++)
                p[i] = m_00[i];
            if (m_08 > n)
                m_08 = n;
        } else {
            m_08 = 0;
        }
    } else {
        p = 0;
    }
    delete[] m_00;
    m_04 = n;
    m_00 = p;
    return 1;
}

struct s_GAM_vec12 {
    s_GAM_vec12()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vec12() { delete m_00; }
    int *m_00;
    int m_04, m_08;
};

struct s_GAM_cellIn {
    int m_00;
    int m_04;
    c_GAM_flag01 m_08;
    int m_10;
};

struct s_GAM_cellObj {
    int m_00;
    int m_04;
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
    s_GAM_vec12 m_14;               // +0x14
};

struct s_GAM_row {
    s_GAM_cellObj **m_cells;
};

class c_GAM_wnd {
public:
    void MarkDirty();                               // 0x10003170
    void Func_100028c0();                           // 0x100028c0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void Release();                                 // 0x100018a0
    int SendQ(int msg, int a, int b);               // 0x100027c0
};

class c_GAM_table : public c_GAM_wnd {
public:
    int SetCell(unsigned int row, unsigned int col, s_GAM_cellIn *in);
    unsigned int Rows() const { return m_118; }
    unsigned int Cols() const { return m_124; }

    char _00[0x104];
    unsigned int m_104;             // +0x104
    unsigned int m_108;             // +0x108
    int _10c;
    s_GAM_row **m_110;              // +0x110
    int _114;
    unsigned int m_118;             // +0x118
    int _11c[2];
    unsigned int m_124;             // +0x124
};

// FUNCTION: GAME 0x10017b30
int c_GAM_table::SetCell(unsigned int row, unsigned int col, s_GAM_cellIn *in)
{
    if (row < Rows() && col < Cols() && in) {
        if (m_104 == col && row < m_108)
            m_108 = row;
        if (!m_110[row]->m_cells[col]) {
            s_GAM_cellObj *c = new s_GAM_cellObj;
            if (!c)
                return -1;
            c->m_00 = in->m_00;
            c->m_10 = in->m_10;
            c->m_04 = in->m_04;
            c->m_08 = in->m_08;
            m_110[row]->m_cells[col] = c;
            MarkDirty();
            return 0;
        } else {
            m_110[row]->m_cells[col]->m_00 = in->m_00;
            m_110[row]->m_cells[col]->m_10 = in->m_10;
            m_110[row]->m_cells[col]->m_04 = in->m_04;
            m_110[row]->m_cells[col]->m_08 = in->m_08;
        }
        MarkDirty();
        return 0;
    }
    return -1;
}

class c_Vec3S {
public:
    c_Vec3S() {}
    c_Vec3S(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};

struct s_SPL_seg {
    void Clear()
    {
        m_00 = c_Vec3S(0, 0, 0);
        m_0c = c_Vec3S(0, 0, 0);
        m_18 = c_Vec3S(0, 0, 0);
        m_24 = c_Vec3S(0, 0, 0);
        m_30 = 0;
        m_34 = 0;
        if (m_38) {
            delete m_38;
            m_38 = 0;
        }
        m_3c = 1.0f;
    }
    ~s_SPL_seg() { Clear(); }

    c_Vec3S m_00, m_0c, m_18, m_24;
    int m_30;
    unsigned int m_34;
    int *m_38;
    float m_3c;
};

struct s_GAM_segArr {
    ~s_GAM_segArr() { delete m_00; }
    void Free()
    {
        if (!m_04) {
            m_08 = 0;
        } else {
            delete m_00;
            m_04 = 0;
            m_00 = 0;
        }
    }
    s_SPL_seg **m_00;
    unsigned int m_04;
    unsigned int m_08;
};

class c_GAM_quad {
public:
    ~c_GAM_quad();

    int m_00;
    s_GAM_segArr m_04;              // +0x04
};

// FUNCTION: GAME 0x10020590
c_GAM_quad::~c_GAM_quad()
{
    for (unsigned int i = 0; i < m_04.m_08; i++)
        delete m_04.m_00[i];
    m_04.Free();
}

class c_GAM_font2 : public c_GAM_guib {
public:
    int Func_10007680(const char *s, RECT *r, int c);   // 0x10007680
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_entry {
    c_GAM_flag01 *m_00;
    int m_04;
    int m_08;
};

class c_GAM_listWnd {
public:
    int AddEntry(int pos, const s_GAM_entry *src);

    int _00[8];
    c_GAM_styleR *m_20;             // +0x20
    int _24[51];
    unsigned char m_f0;             // +0xf0
    int _f4[3];
    int m_100;                      // +0x100
};

// FUNCTION: GAME 0x10015c80
int c_GAM_listWnd::AddEntry(int pos, const s_GAM_entry *src)
{
    s_GAM_entry *p = (s_GAM_entry *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_entry));
    if (!p)
        return 0;
    *p = *src;
    p->m_00 = new c_GAM_flag01(*src->m_00);
    if (m_f0 & 0x10) {
        c_GAM_font2 *font;
        if (!m_20->GetMetric(0x11, &font)) {
            int h;
            m_20->GetMetric(0x15, &h);
            RECT r;
            GAM_ZeroMem(&r, sizeof r);
            font->Func_10007680(src->m_00->Get(), &r, 0);
            if (m_f0 & 1)
                p->m_04 = r.right += h * 2;
            else
                p->m_04 = r.bottom += h;
            font->Release();
        }
    }
    if (GAM_10023b10(m_100, p, p, -5, pos)) {
        delete p->m_00;
        HeapFree(g_1077774c, 0, p);
        return 0;
    }
    return 1;
}

class c_GAM_wndText : public c_GAM_wnd {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void GetSize(int *a, int *b);                   // 0x10003010
};

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    void *m_18;                     // +0x18
    void *m_1c;
    void *m_20;                     // +0x20
    void *m_24;
};

class c_GAM_w80e8 : public c_GAM_wndText {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0
    int _00[0x52];
};

int GAM_Btn4Msg(int id, class c_GAM_btn4 *n, int msg); // 0x100126b0
const unsigned short *GAM_10012ff0(unsigned int i); // 0x10012ff0
extern unsigned int g_101fa484[4];
extern unsigned int g_101fa494[4];

class c_GAM_btnRow {
public:
    void SetButtons(unsigned int mask);

    int _00[8];
    void *m_20;                     // +0x20
    int _24[51];
    c_GAM_wndText *m_f0;            // +0xf0
    int _f4[2];
    c_GAM_w80e8 *m_fc[4];           // +0xfc
    int m_10c;                      // +0x10c
    int m_110, m_114, m_118;        // +0x110
    unsigned int m_11c;             // +0x11c
};

// FUNCTION: GAME 0x10012ad0
void c_GAM_btnRow::SetButtons(unsigned int mask)
{
    if (!mask)
        mask = 1;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        if (m_fc[i]) {
            m_fc[i]->Release();
            m_fc[i] = 0;
        }
    }
    m_11c = mask;
    m_10c = 0;
    s_GAM_rcInit s;
    for (i = 0; i < 4; i++) {
        if (g_101fa484[i] & mask)
            m_10c++;
    }
    int w, h;
    m_f0->GetSize(&w, &h);
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = m_f0;
    s.m_08 = m_110;
    s.m_0c = m_114;
    s.m_04 = (h - ((unsigned int)m_118 >> 1) - m_114);
    s.m_20 = GAM_Btn4Msg;
    s.m_24 = this;
    s.m_00 = (unsigned int)(w - (m_10c - 1) * m_118 - m_110 * m_10c) >> 1;
    for (i = 0; i < 4; i++) {
        if (g_101fa484[i] & mask) {
            m_fc[i] = new c_GAM_w80e8(&s);
            m_fc[i]->SetTextW(GAM_10012ff0(g_101fa494[i]));
            s.m_00 += m_110 + m_118;
        }
    }
}

class c_GUI_styleP {
public:
    c_GUI_styleP();                                 // 0x100031b0
    void Set(int key, void *obj);                   // 0x10003640

    int _00[0x29];
};

class c_GAM_sprite : public c_GAM_guib {
public:
    c_GAM_sprite();                                 // 0x10006aa0
    int CreateRange(LOGFONTA *lf, int first, unsigned int n, void *d); // 0x10007210

    int _10[13];
};

struct s_GAM_range3 {
    int m_00, m_04, m_08;
};

int GUI_InitTexts();                                // 0x100130d0
int GAM_GuibInit();                                 // 0x10004a00
void GAM_100131e0();                                // 0x100131e0
int GAM_100896b0(unsigned long magic, const char *s); // 0x100896b0
extern c_GUI_styleP *g_1021e8f0;
extern int g_1021e8f4;

// FUNCTION: GAME 0x10001000
int GAM_10001000(int *a, c_GUI_styleP **out)
{
    if (g_1021e8f4) {
        *out = g_1021e8f0;
        return 1;
    }
    int r = GUI_InitTexts();
    if (r)
        return r;
    r = GAM_GuibInit();
    if (r) {
        GAM_100131e0();
        return r;
    }
    r = GAM_100896b0(0x88447373, "GUI");
    if (r)
        return r;
    g_1021e8f0 = new c_GUI_styleP;
    if (!a || *a) {
        c_GAM_sprite *f = new c_GAM_sprite;
        LOGFONTA lf;
        GAM_ZeroMem(&lf, sizeof lf);
        lf.lfHeight = -11;
        lf.lfWeight = 400;
        lf.lfOutPrecision = 3;
        lf.lfClipPrecision = 2;
        lf.lfQuality = 1;
        lf.lfPitchAndFamily = 0x22;
        GAM_StrCpy(lf.lfFaceName, "Tahoma");
        s_GAM_range3 g;
        GAM_ZeroMem(&g, sizeof g);
        g.m_04 = 1;
        f->CreateRange(&lf, 0x20, 0x60, &g);
        g_1021e8f0->Set(0x11, f);
        f->Release();
    }
    *out = g_1021e8f0;
    g_1021e8f4 = 1;
    return 0;
}

class c_GAM_inner : public c_GAM_wnd {
public:
    void Revalidate();                              // 0x10002680
    int Select(unsigned int i, int on);             // 0x1000dde0
    int Select2(unsigned int i, int on);            // 0x1000dca0
    int GetItemText(unsigned int i, c_GAM_flag01 *out); // 0x1000ed70
};

class c_GAM_editBox : public c_GAM_wnd {
public:
    int SetText(c_GAM_flag01 *s);                   // 0x1000c3a0
    int SetPos(int v);                              // 0x1000c4c0
};

class c_GAM_combo : public c_GAM_wnd {
public:
    int _00[60];
    int m_f0;                       // +0xf0
    c_GAM_editBox *m_f4;            // +0xf4
    c_GAM_inner *m_f8;              // +0xf8
    int _fc[3];
    int m_108;                      // +0x108
    void Close()
    {
        m_f0 = 0;
        m_f8->ClrFlagBits(0x20);
    }
};

// FUNCTION: GAME 0x1000b030
int GAM_ComboMsg(int id, c_GAM_combo *n, int msg, int a, int b)
{
    c_GAM_flag01 s;
    switch (msg) {
    case 0x502:
        return n->SendQ(0x702, a, b);
    case 0x501: {
        n->m_f8->Revalidate();
        {
            c_GAM_flag01 t;
            n->m_f8->Select(-1, 0);
            n->m_f8->Select2(a, 1);
            n->m_f8->GetItemText(a, &t);
            n->m_f4->SetText(&t);
            n->m_108 = a;
        }
        n->m_f8->ClrFlagBits(0x20);
        n->m_f0 = 0;
        n->m_f4->Func_100028c0();
        n->m_f4->SetPos(0);
        n->SendQ(0x701, a, b);
        return 1;
    }
    case 0xb:
        n->m_f0 = 0;
        {
            c_GAM_inner *p = n->m_f8;
            p->ClrFlagBits(0x20);
        }
        return 1;
    }
    return 0;
}
