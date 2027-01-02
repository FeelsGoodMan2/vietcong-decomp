// Swarm 54: table drawing, server settings messages and page switching.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_FtoI(float f);                              // 0x10023d80
extern HANDLE g_1077774c;

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0

    int _00[4];
};

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01(const unsigned short *s);          // 0x10003d00
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70

    unsigned short *m_00;
    int m_04;
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(char *name);                       // 0x100055c0
    c_GAM_bitmap(c_GAM_bitmap *src);                // 0x10005630
    void Blend(int c);                              // 0x100059c0
    void Fill(int x0, int y0, int x1, int y1, unsigned int c); // 0x10005ce0
    void Resize(int w, int h);                      // 0x10005870
    void SetAlpha(int x0, int y0, int x1, int y1, unsigned char al); // 0x10005dc0
    void GetRange(int *a, int *b);                  // 0x10006500
    unsigned int GetPixel(int x, int y);            // 0x10006850
    int Get10();                                    // 0x10006890

    int _10[4];
};

struct s_GUI_bmpSet {
    int m_00;                       // +0x00
    c_GAM_bitmap *m_04;             // +0x04
    int m_08;                       // +0x08
    int m_0c, m_10;
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;                       // +0x10
    int m_14;                       // +0x14 flags
    class c_GAM_wnd *m_18;          // +0x18 parent
    c_GAM_styleR *m_1c;             // +0x1c
    void *m_20;                     // +0x20 message function
    void *m_24;                     // +0x24 its argument
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    virtual void SetHint(const unsigned short *s);  // +0x04
    virtual void V2();
    virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Size(int w, int h);                // +0x14
    void Release();                                 // 0x100018a0
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetId(int id);                             // 0x100019c0
    int Id();                                       // 0x100019e0
    void Set30(int v);                              // 0x100019f0
    int AddPair(void *a, void *b);                  // 0x10002750
    void SetHidden(int on);                         // 0x10002940
    void SetFlag20(int on);                         // 0x10002a00
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70
    void SetTextA(const char *s);                   // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void GetClientSize(int *a, int *b);             // 0x10002fa0
    int GetRes(unsigned int i, c_GAM_ref8 **out);   // 0x10002fa0
    unsigned long GetFlags();                       // 0x100019b0
    void MarkDirty();                               // 0x10003170

    int m_04, m_08, m_0c, m_10;
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    int _2c[5];
    int m_40;                       // +0x40
    int _44[2];
    int m_4c;                       // +0x4c
    int m_50;                       // +0x50
    int m_54;                       // +0x54
    int _58[5];
    int m_6c;                       // +0x6c
    int _70[7];
    int m_8c;                       // +0x8c
    int m_90;                       // +0x90
    int _94[23];
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170

    int _f0[9];
};

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);                   // 0x10015760
};

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0

    int _f0[22];
};

int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
extern char g_1021e8fc[];
int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
int GAM_HashFind(void *h, int key, void *out);      // 0x10023b60
int GAM_HashAt(void *h, unsigned int i, int *key, void *out); // 0x10023b80
int GAM_HashUnlock(void *h, int key);               // 0x10023ba0
int GAM_HashCount(void *h, unsigned int *out);      // 0x10023be0

class c_GAM_pic : public c_GAM_ref8 {
public:
    c_GAM_pic(c_GAM_pic *src);                      // 0x10005630
    void Blit(c_GAM_pic *dst, int x, int y, int sx, int sy, int w, int h); // 0x100057c0
    void FillRect(int x0, int y0, int x1, int y1);  // 0x10005b00
    void Fill(int x0, int y0, int x1, int y1, unsigned int c); // 0x10005ce0
    void SetColor(int c);                           // 0x100060f0
    void DrawLine(int x0, int y0, int x1, int y1);  // 0x10006400
    void GetRange(int *a, int *b);                  // 0x10006500

    int _10[4];
};

class c_GAM_font : public c_GAM_ref8 {
public:
    int Measure(const unsigned short *s, RECT *r, int c); // 0x10007680
    void Draw(c_GAM_pic *b, int c, const unsigned short *s, RECT *r); // 0x10008400
};

class c_GAM_str : public c_GAM_flag01 {
public:
    __forceinline c_GAM_str() {}
    __forceinline ~c_GAM_str() {}
    unsigned short *Get();                          // 0x10003df0
    int Len();                                      // 0x10003e00
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0
};

struct s_GAM_picVec {
    __forceinline s_GAM_picVec()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    __forceinline ~s_GAM_picVec() { delete m_00; }

    c_GAM_pic **m_00;
    int m_04;
    int m_08;                       // number of pictures
};

struct s_GAM_cellT {
    int m_00;                       // flags: 1 own background, 2 highlighted text
    int m_04;                       // user data
    c_GAM_str m_08;                 // +0x08
    int m_10;                       // background colour
    s_GAM_picVec m_14;              // +0x14
};

class c_GAM_styleX : public c_GAM_styleR {
public:
    int GetPic(int key, c_GAM_pic **out);           // 0x10003ca0
};

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_scroll {
public:
    void GetSize(int *a, int *b);                   // 0x10003010
    void Get(s_GUI_scrollInfo *s);                  // 0x10014830
};

struct s_GAM_column {
    int m_00;                       // width
    int m_04;                       // sort direction
    c_GAM_str m_08;                 // title
};

struct s_GAM_row {
    s_GAM_cellT **m_cells;
};

class c_GAM_w83b8 : public c_GAM_wnd {
public:
    void Paint();
    int Invalidate(const RECT *r);                  // 0x10001a20
    __forceinline int SortDir(unsigned int i)
    {
        if (i >= m_124)
            return -1;
        return m_11c[i].m_04;
    }
    __forceinline int CopyCell(unsigned int row, unsigned int col, s_GAM_cellT *c)
    {
        if (row < m_118 && col < m_124) {
            s_GAM_cellT *p = m_110[row]->m_cells[col];
            if (p) {
                c->m_00 = p->m_00;
                c->m_10 = p->m_10;
                c->m_04 = p->m_04;
                c->m_08 = (const c_GAM_flag01 &)p->m_08; // deep copy, 0x10003ed0
                return 1;
            }
        }
        return 0;
    }
    __forceinline int NumPics(unsigned int row, unsigned int col)
    {
        if (row < m_118 && col < m_124)
            return m_110[row]->m_cells[col]->m_14.m_08;
        return -1;
    }
    __forceinline c_GAM_pic *CellPic(unsigned int row, unsigned int col, unsigned int i)
    {
        if (row < m_118 && col < m_124)
            return m_110[row]->m_cells[col]->m_14.m_00[i];
        return 0;
    }
    __forceinline int ColX(unsigned int col)
    {
        int x = 3;
        for (unsigned int i = 0; i < col; i++)
            x += m_11c[i].m_00;
        return x;
    }

    int m_f0;                       // +0xf0
    int m_f4;                       // +0xf4 selected row
    unsigned int m_f8;              // +0xf8 first visible row
    unsigned int m_fc;              // +0xfc height of the title row
    int _100;
    int m_104;                      // +0x104 sorted column
    int _108;
    int m_10c;                      // +0x10c
    s_GAM_row **m_110;              // +0x110
    int _114;
    unsigned int m_118;             // +0x118 number of rows
    s_GAM_column *m_11c;            // +0x11c
    int _120;
    unsigned int m_124;             // +0x124 number of columns
    int *m_128;                     // +0x128 row heights
    int _12c[2];
    c_GAM_scroll *m_134;            // +0x134
    int m_138, m_13c, m_140, m_144, m_148, m_14c, m_150; // +0x138 colours
};

// STUB: GAME 0x10018e20 register choice for the zero constant and slot order
void c_GAM_w83b8::Paint()
{
    int selY = 0;
    int y = 1;
    s_GAM_cellT c;
    c_GAM_flag01 t;
    int bw = 0, bh = 0;
    s_GUI_scrollInfo si;
    int sw, sh;
    c_GAM_font *font;
    RECT r, d;
    unsigned int i;
    m_134->Get(&si);
    m_134->GetSize(&sw, &sh);
    sw--;
    ((c_GAM_pic *)m_1c)->SetColor(m_138);
    ((c_GAM_pic *)m_1c)->FillRect(0, 0, m_14 - sw, m_18);
    ((c_GAM_pic *)m_1c)->SetColor(0);
    ((c_GAM_pic *)m_1c)->FillRect(m_14 - sw, 0, m_14, m_18);
    ((c_GAM_pic *)m_1c)->SetColor(m_148);
    ((c_GAM_pic *)m_1c)->DrawLine(0, 0, m_14, 0);
    ((c_GAM_pic *)m_1c)->DrawLine(0, 0, 0, m_18);
    ((c_GAM_pic *)m_1c)->DrawLine(m_14 - 1, 0, m_14 - 1, m_18);
    ((c_GAM_pic *)m_1c)->DrawLine(0, m_18 - 1, m_14, m_18 - 1);
    if (!m_20->GetMetric(0x11, &font)) {
        unsigned int first = m_f8;
        unsigned int last = m_118;
        unsigned int page = (int)si.m_page;
        if (page && last - first > page)
            last = first + page;
        int x = 1;
        ((c_GAM_pic *)m_1c)->SetColor(m_144);
        ((c_GAM_pic *)m_1c)->FillRect(1, 1, m_14 - sw, m_fc + 1);
        if (m_fc) {
            for (i = 0; i < m_124; i++) {
                const unsigned short *s = m_11c[i].m_08.Get();
                int x2 = x;
                r.left = r.top = 0;
                font->Measure(s, &r, 0);
                x2 += r.left;
                int dy = (int)(m_fc - r.bottom) / 2;
                d.left = x2 + 2;
                d.top = dy;
                d.right = m_11c[i].m_00 + x2;
                d.bottom = m_fc + dy + 1;
                font->Draw((c_GAM_pic *)m_1c, m_14c, s, &d);
                if (m_104 != -1 && m_104 == i) {
                    c_GAM_pic *img;
                    if (!((c_GAM_styleX *)m_20)->GetPic(SortDir(i) == 1 ? 2 : 4, &img)) {
                        c_GAM_pic *b = new c_GAM_pic(img);
                        b->GetRange(&bw, &bh);
                        b->Fill(0, 0, bw, bh, m_14c);
                        x2 += r.right + 5;
                        b->Blit((c_GAM_pic *)m_1c, x2, (int)(m_fc - bh) / 2 + 1, 0, 0, bw, bh);
                        img->Release();
                        b->Release();
                    }
                }
                x += m_11c[i].m_00;
            }
            y = m_fc + 1;
            ((c_GAM_pic *)m_1c)->SetColor(m_148);
            ((c_GAM_pic *)m_1c)->DrawLine(0, y, m_14 - 0x11, y);
        }
        unsigned int row;
        for (row = first; row < last; row++) {
            if (!CopyCell(row, 0, &c))
                continue;
            int white = 0;
            if (!c.m_00) {
                if (m_10c) {
                    ((c_GAM_pic *)m_1c)->SetColor(c.m_10);
                    ((c_GAM_pic *)m_1c)->FillRect(r.left + 1, y, m_14 - sw, m_128[row] + y);
                }
            } else {
                if (c.m_00 & 1) {
                    ((c_GAM_pic *)m_1c)->SetColor(m_140);
                    ((c_GAM_pic *)m_1c)->FillRect(r.left + 1, y, m_14 - sw, m_128[row] + y);
                }
                if (c.m_00 & 2)
                    white = 1;
            }
            for (unsigned int col = 0; col < m_124; col++) {
                int px = ColX(col);
                if (CopyCell(row, col, &c)) {
                    unsigned int n = NumPics(row, col);
                    for (unsigned int j = 0; j < n; j++) {
                        c_GAM_pic *pic = CellPic(row, col, j);
                        if (pic) {
                            pic->GetRange(&bw, &bh);
                            int h = m_128[row];
                            int py = (h - bh) / 2 + y + 1;
                            unsigned int ph = h - 1;
                            if ((unsigned int)bh < ph)
                                ph = bh;
                            pic->Blit((c_GAM_pic *)m_1c, px, py, 0, 0, bw, ph);
                        }
                        px += bw + 2;
                    }
                    c.m_08.Get();
                    r.left = r.top = 0;
                    font->Measure(c.m_08.Get(), &r, 0);
                    px += r.left;
                    d.left = px;
                    d.top = (m_128[row] - r.bottom) / 2 + y;
                    d.right = m_11c[col].m_00 + px;
                    d.bottom = m_128[row] + d.top;
                    if (!white)
                        font->Draw((c_GAM_pic *)m_1c, m_13c, c.m_08.Get(), &d);
                    else
                        font->Draw((c_GAM_pic *)m_1c, m_150, c.m_08.Get(), &d);
                }
            }
            if (row == m_f4)
                selY = y;
            y += m_128[row];
            if (y >= m_18)
                break;
        }
        y = m_fc + 1;
        for (row = first; row <= last; row++) {
            ((c_GAM_pic *)m_1c)->SetColor(m_148);
            ((c_GAM_pic *)m_1c)->DrawLine(0, y, m_14 - sw, y);
            y += m_128[row];
            if (y >= m_18)
                break;
        }
        if (m_f4 != -1) {
            ((c_GAM_pic *)m_1c)->SetColor(m_148);
            ((c_GAM_pic *)m_1c)->DrawLine(r.left + 1, selY, m_14 - sw, selY);
            ((c_GAM_pic *)m_1c)->DrawLine(r.left + 1, m_128[m_f4] + selY, m_14 - sw, m_128[m_f4] + selY);
        }
        font->Release();
    }
    ((c_GAM_pic *)m_1c)->SetColor(m_148);
    int lx = 0;
    for (i = 0; i < m_124; i++) {
        lx += m_11c[i].m_00;
        ((c_GAM_pic *)m_1c)->DrawLine(lx, 0, lx, m_fc);
    }
    r.left = 0;
    r.top = 0;
    r.right = m_14;
    r.bottom = m_18;
    Invalidate(&r);
}

class c_GAM_table : public c_GAM_ref8 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual int GetSel();                           // +0x2c
    virtual void SetSel(unsigned int row, int a, int b); // +0x30
    int DelRow(unsigned int r);                     // 0x10016cb0
    int GetCell(unsigned int row, unsigned int col, s_GAM_cellT *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cellT *in); // 0x10017b30
    unsigned int Rows();                            // 0x10017ed0
    void Clear();                                   // 0x10018090
};

class c_GAM_listInner {
public:
    int GetItemText(unsigned int i, c_GAM_flag01 *out); // 0x1000ed70
};

class c_GAM_combo : public c_GAM_wnd {
public:
    c_GAM_listInner *GetInner();                    // 0x1000a740
    int GetData(int i);                             // 0x1000b400
    int GetSel();                                   // 0x1000b430
};

struct s_GAM_vmDef {
    char *m_00;                     // name
    int _04[22];
};

struct s_GAM_vmRow {
    int m_00;
    int m_04;                       // kind of limit: 1 time, 2 frags, 4 points
    unsigned int m_08;
    int m_0c, m_10;
};

struct s_GAM_cfgDef {
    int _00[2];
    void *m_08;                     // game types of the map
};

class c_GAM_cfgDlg : public c_GAM_wnd {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b);
    int SendQ(int msg, int a, int b);               // 0x100027c0
    void ShowVal(s_GAM_vmDef *d, s_GAM_vmRow *r);   // 0x100fe720
    void Show(s_GAM_vmDef *d, s_GAM_vmRow *r);      // 0x100fe880
    void Fill(void *h, int sel, s_GAM_vmRow *c);    // 0x100fe9b0
    void Select(int key, int b, s_GAM_vmRow *c);    // 0x100feac0
    void Add();                                     // 0x100feb90
    void Commit(int a);                             // 0x100fede0
    void Layout(int row);                           // 0x100ff180
    __forceinline void ReadRow(int row, int *a, int *b)
    {
        s_GAM_cellT c;
        m_fc->GetCell(row, 0, &c);
        *a = c.m_04;
        m_fc->GetCell(row, 1, &c);
        *b = c.m_04;
        m_fc->GetCell(row, 2, &c);
        m_fc->GetCell(row, 3, &c);
        m_188 = (s_GAM_vmRow *)c.m_04;
    }
    __forceinline void ClearRow(int row)
    {
        s_GAM_cellT c;
        for (unsigned int i = 0; i < 4; i++) {
            m_fc->GetCell(row, i, &c);
            c.m_08 = g_1021e8fc;
            m_fc->SetCell(row, i, &c);
        }
    }
    __forceinline void SetLimit(int a)
    {
        switch (m_188->m_04) {
        case 1:
            m_188->m_08 = a;
            break;
        case 2:
            m_188->m_0c = a;
            break;
        case 4:
            m_188->m_10 = a;
            break;
        }
    }
    __forceinline void ShowLimit(char *buf)
    {
        switch (m_188->m_04) {
        case 1:
            GAM_sprintf(buf, "%02d:%02d", m_188->m_08 / 60, m_188->m_08 % 60);
            break;
        case 2:
            GAM_sprintf(buf, "%d", m_188->m_0c);
            break;
        case 4:
            GAM_sprintf(buf, "%d", m_188->m_10);
            break;
        default:
            buf[0] = 0;
            break;
        }
        m_17c->SetTextA(buf);
    }

    c_GAM_wnd *m_f0, *m_f4, *m_f8;  // +0xf0 add, delete, clear
    c_GAM_table *m_fc;              // +0xfc
    int _100[25];
    unsigned int m_164;             // +0x164 edited row
    void *m_168;                    // +0x168 maps
    c_GAM_combo *m_16c, *m_170, *m_174; // +0x16c
    void *m_178;                    // +0x178
    c_GAM_wnd *m_17c;               // +0x17c
    int _180[2];
    s_GAM_vmRow *m_188;             // +0x188
};

__forceinline int GAM_FindVm(void *h, const char *name)
{
    unsigned int n;
    int key;
    s_GAM_vmDef *e;
    int res = GAM_HashCount(h, &n);
    if (!res && n) {
        for (unsigned int i = 0; i < n; i++) {
            res = GAM_HashAt(h, i, &key, &e);
            if (!res) {
                if (!GAM_StrCmpI(e->m_00, name)) {
                    GAM_HashUnlock(h, key);
                    return key;
                }
                GAM_HashUnlock(h, key);
            }
        }
    }
    return -1;
}

// FUNCTION: GAME 0x100fdb20
int c_GAM_cfgDlg::HandleMsg(void *ctl, unsigned int msg, int a, int b)
{
    int r = 1;
    char buf[100];
    s_GAM_cfgDef *d;
    s_GAM_vmDef *e;
    int key, vm;
    switch (msg) {
    case 0x604:
        if (ctl == m_fc)
            Layout(m_164);
        break;
    case 0x601:
        if (ctl == m_fc && a != m_164) {
            Commit(m_164);
            m_164 = a;
            ReadRow(a, &key, &vm);
            Layout(m_164);
            ClearRow(m_164);
            Select(key, vm, m_188);
        }
        break;
    case 0x701:
        if (ctl == m_16c) {
            c_GAM_str s;
            key = m_16c->GetData(a);
            GAM_HashFind(m_168, key, &d);
            c_GAM_listInner *inner = m_170->GetInner();
            inner->GetItemText(m_170->GetSel(), &s);
            char *name = (char *)HeapAlloc(g_1077774c, 0, s.Len() + 1);
            GAM_WcsToStr(name, s.Get());
            Fill(d->m_08, GAM_FindVm(d->m_08, name), m_188);
            SendQ(0x6610, (int)d, 0);
            if (name)
                HeapFree(g_1077774c, 0, name);
            GAM_HashUnlock(m_168, key);
        }
        if (ctl == m_170) {
            key = m_16c->GetData(m_16c->GetSel());
            vm = m_170->GetData(a);
            GAM_HashFind(m_168, key, &d);
            r = GAM_HashFind(d->m_08, vm, &e);
            Show(e, m_188);
            SendQ(0x6611, (int)e, 0);
            GAM_HashUnlock(d->m_08, vm);
            GAM_HashUnlock(m_168, key);
        }
        if (ctl == m_174) {
            key = m_16c->GetData(m_16c->GetSel());
            vm = m_170->GetData(m_170->GetSel());
            GAM_HashFind(m_168, key, &d);
            r = GAM_HashFind(d->m_08, vm, &e);
            m_188->m_04 = m_174->GetData(a);
            ShowVal(e, m_188);
            GAM_HashUnlock(d->m_08, vm);
            GAM_HashUnlock(m_168, key);
        }
        break;
    case 0x101:
        if (ctl == m_f0) {
            unsigned int n = m_fc->Rows();
            if (n)
                Commit(m_164);
            Add();
            if (n) {
                m_f4->ClrFlagBits(0x40);
                m_f8->ClrFlagBits(0x40);
            }
        }
        if (ctl == m_f4) {
            unsigned int n = m_fc->Rows();
            if (n < 2)
                break;
            int row = m_fc->GetSel();
            ReadRow(row, &key, &vm);
            m_fc->DelRow(row);
            if (m_188) {
                HeapFree(g_1077774c, 0, m_188);
                m_188 = 0;
            }
            n--;
            if (n == 1) {
                m_f4->SetFlagBits(0x40);
                m_f8->SetFlagBits(0x40);
            }
            if (m_164 >= n)
                m_164 = n - 1;
            m_fc->SetSel(m_164, 1, 1);
            ReadRow(m_164, &key, &vm);
            Layout(m_164);
            ClearRow(m_164);
            Select(key, vm, m_188);
        }
        if (ctl == m_f8) {
            m_fc->Clear();
            Add();
            Layout(0);
            m_f4->SetFlagBits(0x40);
            m_f8->SetFlagBits(0x40);
        }
        break;
    case 0xa02:
        if (ctl == m_178) {
            SetLimit(a);
            ShowLimit(buf);
        }
        break;
    case 0xa01:
        if (ctl == m_178) {
            SetLimit(a);
            ShowLimit(buf);
        }
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

struct s_GAM_pair {
    int m_00, m_04;
};

class c_GAM_wDe1c0 : public c_GAM_wnd {
public:
    c_GAM_wDe1c0(s_GAM_rcInit *p, s_GAM_pair *q);   // 0x100de1c0
    int _f0[54];
};

class c_GAM_wDf590 : public c_GAM_wnd {
public:
    c_GAM_wDf590(s_GAM_rcInit *p, s_GAM_pair *q);   // 0x100df590
    int _f0[111];
};

class c_GAM_wE0f40 : public c_GAM_wnd {
public:
    c_GAM_wE0f40(s_GAM_rcInit *p, s_GAM_pair *q);   // 0x100e0f40
    int _f0[80];
};

class c_GAM_wE2c70 : public c_GAM_wnd {
public:
    c_GAM_wE2c70(s_GAM_rcInit *p, s_GAM_pair *q);   // 0x100e2c70
    int _f0[34];
};

struct s_GAM_dlgDef {
    s_GAM_pair m_00;
    c_GAM_styleR *m_08;
    c_GAM_wnd *m_0c;
    s_GAM_box *m_10;
    int m_14;
    struct s_GAM_pageMan *m_18;
};

class c_GAM_mpMenu {
public:
    c_GAM_mpMenu(s_GAM_dlgDef *d);                  // 0x100ee520
    ~c_GAM_mpMenu();                                // 0x100ee5a0
    void ActiveWindow(int id);                      // 0x100ee630
    int _00[16];
};

class c_GAM_menuTop {
public:
    ~c_GAM_menuTop();                               // 0x101052b0
    int Open(int id);                               // 0x10105300
    int Func_101056c0();                            // 0x101056c0
};

struct s_GAM_page {
    int m_00;                       // kind
    void *m_04;
};

struct s_GAM_tree {
    struct s_GAM_treeItem *Find(int id);

    int _00[2];
    s_GAM_treeItem **m_08;
    int _0c;
    unsigned int m_10;
};

struct s_GAM_treeItem {
    int m_00;
    int _04[2];
    s_GAM_tree *m_0c;
};

__forceinline s_GAM_treeItem *s_GAM_tree::Find(int id)
{
    for (unsigned int i = 0; i < m_10; i++)
        if (m_08[i]->m_00 == id)
            return m_08[i];
    return 0;
}

struct s_GAM_pageMan {
    void Func_100e6e10(int a);                      // 0x100e6e10
    __forceinline void GetWnds(c_GAM_styleR **st, c_GAM_wnd **w)
    {
        if (st)
            *st = m_08;
        if (w)
            *w = m_0c;
    }
    __forceinline void GetPage(s_GAM_page *p)
    {
        if (p)
            *p = m_94;
    }
    __forceinline void SetPage(s_GAM_page *p)
    {
        if (!p) {
            m_94.m_00 = 0;
            m_94.m_04 = 0;
        } else
            m_94 = *p;
    }
    __forceinline void SetHelp(int id)
    {
        s_GAM_tree *t = m_5c->Find(0x20001)->m_0c->Find(id)->m_0c;
        m_c8 = 1;
        m_d8 = t;
        m_d0 = 0;
        m_d4 = 0;
    }

    s_GAM_pair m_00;                // +0x00
    c_GAM_styleR *m_08;             // +0x08
    c_GAM_wnd *m_0c;                // +0x0c
    int _10[19];
    s_GAM_tree *m_5c;               // +0x5c
    int _60;
    unsigned int m_64;              // +0x64 id of the open page
    int _68[6];
    int m_80;                       // +0x80
    int _84[4];
    s_GAM_page m_94;                // +0x94
    int _9c[11];
    int m_c8;                       // +0xc8
    int _cc;
    int m_d0, m_d4;                 // +0xd0
    s_GAM_tree *m_d8;               // +0xd8
};

extern s_GAM_pageMan *g_1071bbe8;
extern int g_1071baa0, g_1071bad8, g_1071bb54, g_1071bb90, g_1071bb58, g_1071bae8;
int GAM_MsgBoxA(c_GAM_wnd *w, int text, int cap, int a, int b); // 0x10012f30

class c_GAM_wndOwner {
public:
    c_GAM_wnd *GetOwnerRef();                       // 0x10002710
};

// FUNCTION: GAME 0x100ead70
void GAM_100ead70(int id, int text, int cap)
{
    s_GAM_pageMan *m = g_1071bbe8;
    if (!m)
        return;
    c_GAM_styleR *style;
    c_GAM_wnd *parent;
    s_GAM_page pg;
    s_GAM_rcInit s;
    s_GAM_pair q, q2;
    s_GAM_box rc;
    s_GAM_dlgDef d;
    m->GetWnds(&style, &parent);
    if (text && cap) {
        c_GAM_wnd *w = ((c_GAM_wndOwner *)parent)->GetOwnerRef();
        GAM_MsgBoxA(w, text, cap, 1, 0);
        w->Release();
    }
    switch (m->m_64) {
    case 0x20005:
        m->GetPage(&pg);
        if (pg.m_00 == 4)
            ((c_GAM_wnd *)pg.m_04)->Release();
        m->SetPage(0);
        break;
    case 0x2000b:
        m->GetPage(&pg);
        if (pg.m_00 == 6)
            ((c_GAM_wnd *)pg.m_04)->Release();
        m->SetPage(0);
        break;
    case 0x2000c:
        m->GetPage(&pg);
        if (pg.m_00 == 6)           // the original tests 6 here, the page is opened as 7
            ((c_GAM_wnd *)pg.m_04)->Release();
        m->SetPage(0);
        break;
    case 0x20004:
        m->GetPage(&pg);
        if (pg.m_00 == 5)
            ((c_GAM_wnd *)pg.m_04)->Release();
        m->SetPage(0);
        break;
    case 0x20006:
        m->GetPage(&pg);
        if (pg.m_00 == 3)
            ((c_GAM_wnd *)pg.m_04)->Release();
        m->SetPage(0);
        break;
    case 0x20007:
        m->GetPage(&pg);
        if (pg.m_00 == 1) {
            c_GAM_mpMenu *mp = (c_GAM_mpMenu *)pg.m_04;
            mp->ActiveWindow(0);
            delete mp;
        }
        m->SetPage(0);
        break;
    case 0x20025:
        m->GetPage(&pg);
        if (pg.m_00 == 2) {
            c_GAM_menuTop *mt = (c_GAM_menuTop *)pg.m_04;
            mt->Func_101056c0();
            mt->Open(0);
            delete mt;
        }
        m->SetPage(0);
        break;
    case 0xffff0001:
        m->GetPage(&pg);
        if (pg.m_00 == 0xffff0001)
            delete (c_GAM_wnd *)pg.m_04;
        m->SetPage(0);
        break;
    }
    GAM_ZeroMem(&s, sizeof s);
    s.m_rc.x = g_1071bb90;
    s.m_rc.y = g_1071bad8;
    s.m_rc.w = g_1071bb54;
    s.m_rc.h = g_1071baa0;
    s.m_10 = 0;
    s.m_1c = style;
    s.m_18 = parent;
    switch (id) {
    case 1: {
        m->SetHelp(0x20002);
        g_1071bbe8->Func_100e6e10(0);
        q = m->m_00;
        pg.m_04 = new c_GAM_wDe1c0(&s, &q);
        pg.m_00 = 4;
        m->SetPage(&pg);
        m->m_64 = 0x20005;
        break;
    }
    case 2: {
        m->SetHelp(0x20002);
        g_1071bbe8->Func_100e6e10(0);
        q = m->m_00;
        pg.m_04 = new c_GAM_wDf590(&s, &q);
        pg.m_00 = 6;
        m->SetPage(&pg);
        m->m_64 = 0x2000b;
        break;
    }
    case 3: {
        m->SetHelp(0x20002);
        g_1071bbe8->Func_100e6e10(0);
        s.m_rc.x = g_1071bad8;
        s.m_rc.y = g_1071bad8;
        s.m_rc.w = g_1071bb58 - g_1071bad8 * 2;
        s.m_rc.h = g_1071bae8 - g_1071bad8 * 2;
        q = m->m_00;
        pg.m_04 = new c_GAM_wE0f40(&s, &q);
        pg.m_00 = 7;
        m->SetPage(&pg);
        m->m_64 = 0x2000c;
        break;
    }
    case 5: {
        m->SetHelp(0x20007);
        g_1071bbe8->Func_100e6e10(0);
        m->GetPage(&pg);
        if (pg.m_00 == 1)
            Sleep(0);
        rc.x = g_1071bb90;
        rc.y = g_1071bad8;
        rc.w = g_1071bb54;
        rc.h = g_1071baa0;
        d.m_00 = m->m_00;
        d.m_08 = style;
        d.m_0c = parent;
        int mode = m->m_80;
        d.m_14 = mode;
        d.m_10 = &rc;
        d.m_18 = m;
        c_GAM_mpMenu *mp = new c_GAM_mpMenu(&d);
        if (mp) {
            pg.m_00 = 1;
            pg.m_04 = mp;
            m->SetPage(&pg);
            m->m_64 = 0x20007;
            mp->ActiveWindow(2);
        }
        break;
    }
    case 4: {
        m->SetHelp(0x20007);
        g_1071bbe8->Func_100e6e10(0);
        m->GetPage(&pg);
        if (pg.m_00 == 1)
            Sleep(0);
        rc.x = g_1071bb90;
        rc.y = g_1071bad8;
        rc.w = g_1071bb54;
        rc.h = g_1071baa0;
        d.m_00 = m->m_00;
        d.m_08 = style;
        d.m_0c = parent;
        int mode = m->m_80;
        d.m_14 = mode;
        d.m_10 = &rc;
        d.m_18 = m;
        c_GAM_mpMenu *mp = new c_GAM_mpMenu(&d);
        if (mp) {
            pg.m_00 = 1;
            pg.m_04 = mp;
            m->SetPage(&pg);
            m->m_64 = 0x20007;
            mp->ActiveWindow(1);
        }
        break;
    }
    case 7: {
        m->SetHelp(0x20007);
        g_1071bbe8->Func_100e6e10(0);
        m->GetPage(&pg);
        if (pg.m_00 == 1)
            Sleep(0);
        rc.x = g_1071bb90;
        rc.y = g_1071bad8;
        rc.w = g_1071bb54;
        rc.h = g_1071baa0;
        d.m_00 = m->m_00;
        d.m_08 = style;
        d.m_0c = parent;
        int mode = m->m_80;
        d.m_14 = mode;
        d.m_10 = &rc;
        d.m_18 = m;
        c_GAM_mpMenu *mp = new c_GAM_mpMenu(&d);
        if (mp) {
            pg.m_00 = 1;
            pg.m_04 = mp;
            m->SetPage(&pg);
            m->m_64 = 0x20007;
            mp->ActiveWindow(4);
        }
        break;
    }
    case 6: {
        m->SetHelp(0x20002);
        g_1071bbe8->Func_100e6e10(0);
        q2 = m->m_00;
        pg.m_04 = new c_GAM_wE2c70(&s, &q2);
        pg.m_00 = 5;
        m->SetPage(&pg);
        m->m_64 = 0x20004;
        break;
    }
    }
}
