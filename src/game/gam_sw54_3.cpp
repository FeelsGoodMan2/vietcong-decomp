// Swarm 54: controls page messages and the graphics page.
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

struct s_GAM_vecT {
    s_GAM_vecT()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vecT() { delete m_00; }

    int *m_00;
    int m_04, m_08;
};

struct s_GAM_cellT {
    int m_00;
    int m_04;                       // user data
    c_GAM_flag01 m_08;              // +0x08
    int m_10;
    s_GAM_vecT m_14;                // +0x14
};

class c_GAM_str {
public:
    unsigned short *Get();                          // 0x10003df0
};

int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
extern "C" int swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x101d70cd
extern char g_1021e8fc[];

class c_GAM_curGrid : public c_GAM_ref8 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual int GetSel();                           // +0x2c
    void MarkDirty();                               // 0x10003170
    int GetCell(unsigned int row, unsigned int col, s_GAM_cellT *out); // 0x10017ad0
    void SetColor(int firstOnly);                   // 0x10018520
};

class c_GAM_textNode {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450
};

class c_GAM_w8198 : public c_GAM_wnd {
public:
    int SetTextA(const char *s);                    // 0x1000c2e0
};

class c_GAM_combo : public c_GAM_wnd {
public:
    int GetItemText(unsigned int i, c_GAM_flag01 *out); // 0x1000b3c0
    int Pick(unsigned int i, int f);                // 0x1000b440
    c_GAM_textNode *GetF4();                        // 0x10017ee0
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    int GetF4();                                    // 0x10017ee0
    int GetData(int i);                             // 0x1000ede0
};

struct s_GAM_binding {
    int m_00;
    int m_04, m_08, m_0c, m_10;
    int m_14;
};

struct s_GAM_keyMsg {
    int m_00, m_04, m_08;
    int m_0c;                       // key definition
    int m_10;                       // row
    int m_14;                       // column
};

struct s_GAM_keyDef {
    int m_00;
    int m_04, m_08;
    int m_0c;                       // text of the hint
};
extern s_GAM_keyDef g_101e8a30[];
extern unsigned int g_102088a0[60];
extern int g_1071d008, g_1071d00c, g_1071d010;

int GAM_101061e0(int id, void *ctl, int msg, int a, int b); // 0x101061e0

struct s_GAM_idList {
    int _00[4];
};

class c_GAM_w8de0 : public c_GAM_wnd {
public:
    c_GAM_w8de0(s_GAM_rcInit *p, s_GAM_idList *ids); // 0x101056e0
    int _f0[72];
};

class c_GAM_w86b : public c_GAM_wnd {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, unsigned int b);
    void Refresh(int a);                            // 0x101081d0
    int Capture(int row, int col);                  // 0x10109140
    int Assign(s_GAM_keyMsg *m, int b);             // 0x10109270
    void ShowKey(unsigned int a, int b);            // 0x101094f0
    int Upload(int a);                              // 0x10109950
    int SaveProfile(const char *name);              // 0x10109c20
    int LoadCfg(char *name, int f);                 // 0x10109e40
    int LoadFile(char *name, int def);              // 0x1010a290
    int SetDefault(int f);                          // 0x1010a660
    int Find(int id)
    {
        for (unsigned int i = 0; i < 60; i++)
            if (m_2b8[i].m_00 == id)
                return i;
        return -1;
    }
    void ShowKeys(const s_GAM_cellT &c)
    {
        for (unsigned int i = 0; i < 60; i++)
            ShowKey(g_102088a0[i], c.m_04);
    }

    int _f0[114];
    s_GAM_binding *m_2b8;           // +0x2b8
    int _2bc;
    s_GAM_idList m_2c0;             // +0x2c0
    int m_2d0;                      // +0x2d0
    c_GAM_wnd *m_2d4, *m_2d8, *m_2dc; // +0x2d4
    c_GAM_combo *m_2e0;             // +0x2e0
    c_GAM_curGrid *m_2e4;           // +0x2e4
    void *m_2e8, *m_2ec, *m_2f0, *m_2f4; // +0x2e8
    c_GAM_w8198 *m_2f8;             // +0x2f8
    void *m_2fc;
    c_GAM_w81c4 *m_300;             // +0x300
    c_GAM_wnd *m_304;               // +0x304
    void *m_308, *m_30c;            // +0x308
    int _310[12];
    c_GAM_w8de0 *m_340;             // +0x340
};

inline int GAM_FindKeyDef(int id)
{
    int i = 0;
    for (; g_101e8a30[i].m_00; i++)
        if (g_101e8a30[i].m_00 == id)
            return i;
    i = -1;
    return i;
}

// STUB: GAME 0x10108960 index operand order in the clear loop and one unmerged default block
int c_GAM_w86b::HandleMsg(void *ctl, unsigned int msg, int a, unsigned int b)
{
    int r = 1;
    s_GAM_cellT cell;
    s_GAM_cellT cell2;
    c_GAM_flag01 str;
    unsigned short buf[256];
    char name[260];
    s_GAM_rcInit s;
    s_GAM_keyMsg k;
    switch (msg) {
    case 0x501:
        if (ctl == m_300) {
            int i = m_300->GetData(a);
            if (i != -1) {
                m_2d8->SetTextA(g_1021e8fc);
                m_2dc->SetTextA(g_1021e8fc);
                m_304->SetTextW(WTXT_Get(0x1fba));
                SetDefault(i);
                m_2e4->GetCell(m_2e4->GetSel(), 0, &cell);
                ShowKeys(cell);
            }
        }
        break;
    case 0x301:
        switch (a) {
        case 0:
            Refresh(1);
            m_2e4->GetCell(m_2e4->GetSel(), 0, &cell);
            ShowKeys(cell);
            break;
        case 1:
            Refresh(2);
            m_2e4->GetCell(m_2e4->GetSel(), 0, &cell);
            ShowKeys(cell);
            break;
        case 2:
            Refresh(3);
            break;
        }
        break;
    case 0x101:
        if (ctl == m_30c) {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = m_14;
            s.m_rc.h = m_18;
            s.m_18 = this;
            s.m_1c = m_20;
            s.m_20 = GAM_101061e0;
            s.m_24 = this;
            m_340 = new c_GAM_w8de0(&s, &m_2c0);
        } else if (ctl == m_2ec) {
            LoadFile("Ini\\Options\\pten_default.ctr", 0);
            m_2f8->SetTextA(g_1021e8fc);
            m_2e0->Pick(0xeeeeeeee, 0);
            g_1071d010 = 0xeeeeeeee;
            switch (m_2d0) {
            case 1:
                SetDefault(1);
                break;
            case 2: {
                int i = m_300->GetData(m_300->GetF4());
                if (i != -1)
                    SetDefault(i);
                break;
            }
            }
        } else if (ctl == m_2f0) {
            Upload(1);
        } else if (ctl == m_308) {
            m_2e4->GetCell(m_2e4->GetSel(), 0, &cell);
            if (Find(cell.m_04) != -1) {
                k.m_00 = 1;
                k.m_0c = cell.m_04;
                k.m_10 = m_2e4->GetSel();
                k.m_14 = 1;
                k.m_04 = 0;
                k.m_08 = 0;
                Assign(&k, 1);
                k.m_14 = 2;
                Assign(&k, 1);
            }
        } else if (ctl == m_2f4) {
            for (unsigned int i = 0; i < 60; i++) {
                m_2b8[i].m_04 = 0;
                m_2b8[i].m_08 = 0;
                m_2b8[i].m_0c = 0;
                m_2b8[i].m_10 = 0;
            }
            m_2e4->SetColor(1);
            switch (m_2d0) {
            case 1:
                SetDefault(1);
                break;
            case 2:
                r = m_300->GetF4();
                SetDefault(m_300->GetData(r));
                break;
            }
            m_2e4->MarkDirty();
        }
        break;
    case 0x601:
        if (ctl == m_2e4) {
            g_1071d00c = a;
            m_2e4->GetCell(a, 0, &cell);
            ShowKeys(cell);
            const unsigned short *w = WTXT_Get(0x1fba);
            swprintf(buf, (const unsigned short *)L"%s %s", w, ((c_GAM_str *)&cell.m_08)->Get());
            m_304->SetTextW(buf);
            int t = g_101e8a30[GAM_FindKeyDef(cell.m_04)].m_0c;
            if (t)
                m_2d8->SetTextW(WTXT_Get(t));
            else
                m_2d8->SetTextA(g_1021e8fc);
        }
        break;
    case 0x602:
        if (b > 0)
            Capture(a, b);
        break;
    case 0x605:
        if (g_1071d008)
            return 1;
        return 0;
    case 0x701: {
        if (g_1071d010 != 0xeeeeeeee) {
            m_2e0->GetItemText(g_1071d010, &str);
            GAM_WcsToStr(name, ((c_GAM_str *)&str)->Get());
            SaveProfile(name);
        }
        g_1071d010 = a;
        m_2e0->GetF4()->GetText(name, sizeof name);
        LoadCfg(name, 0);
        switch (m_2d0) {
        case 1:
            SetDefault(1);
            break;
        case 2: {
            int i = m_300->GetData(m_300->GetF4());
            if (i != -1)
                SetDefault(i);
            break;
        }
        }
        break;
    }
    default:
        return 0;
    }
    return r;
}

struct s_GAM_selCnt {
    int m_00;
};

struct s_GAM_selSt {
    int m_00;
    int m_04;
    int *m_08;                      // column widths
};

struct s_GUI_growIn {
    int m_00;
    int m_04;                       // height
    int m_08;
};

struct s_GUI_gcell {
    c_GAM_wnd *m_00;
    int m_04;
};

struct s_GUI_slideInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_w816c : public c_GAM_wnd {
public:
    c_GAM_w816c(s_GAM_rcInit *p);                   // 0x1000b7d0
    int Init(s_GAM_selCnt *cnt, s_GAM_selSt *s);    // 0x1000b940
    int AddRow(s_GUI_growIn *src);                  // 0x1000b9d0
    int SetCell(int row, unsigned int col, s_GUI_gcell *c); // 0x1000bad0

    int _f0[10];
};

class c_GAM_w8304 : public c_GAM_wnd {
public:
    c_GAM_w8304(s_GAM_rcInit *p);                   // 0x100149d0
    int SetSlide(s_GUI_slideInfo *s);               // 0x10014b60

    int _f0[29];
};

class c_GAM_w8114 : public c_GAM_wnd {
public:
    c_GAM_w8114(s_GAM_rcInit *p);                   // 0x1000a4b0
    void SetText(const unsigned short *s);          // 0x1000a720

    int _f0[12];
};

int GAM_1010fb90(int id, void *ctl, int msg, int a, int b); // 0x1010fb90
extern int g_10208ba8[4];

class c_GAM_w8ea0 : public c_GAM_wnd {
public:
    c_GAM_w8ea0(s_GAM_rcInit *p);
    virtual ~c_GAM_w8ea0();
    void Layout();                                  // 0x10110940
    void SetValues(int def);                        // 0x101104e0

    int _f0[5];
    int m_104;                      // +0x104
    c_GAM_w80ac *m_108;             // +0x108
    c_GAM_w8360 *m_10c, *m_110;     // +0x10c
    c_GAM_w816c *m_114;             // +0x114
    c_GAM_w80e8 *m_118;             // +0x118
    c_GAM_w8360 **m_11c;            // +0x11c
    c_GAM_w8304 *m_120, *m_124, *m_128, *m_12c; // +0x120
    c_GAM_w8114 *m_130;             // +0x130
    s_GAM_box m_134, m_144, m_154, m_164, m_174, m_184; // +0x134
};

// FUNCTION: GAME 0x1010fbb0
c_GAM_w8ea0::c_GAM_w8ea0(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_104 = 4;
    Layout();
    int col = m_90;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_20 = GAM_1010fb90;
    s.m_24 = this;
    s.m_rc = m_134;
    m_108 = new c_GAM_w80ac(&s);
    s.m_rc = m_144;
    m_10c = new c_GAM_w8360(&s);
    m_10c->SetSlot3(0, -1);
    m_10c->SetTextW(WTXT_Get(0x1ce8));
    s.m_rc = m_154;
    m_110 = new c_GAM_w8360(&s);
    m_110->SetSlot3(0, col);
    s_GAM_selCnt cnt;
    s_GAM_selSt st;
    int cols[2];
    GAM_ZeroMem(&cnt, sizeof cnt);
    GAM_ZeroMem(&st, sizeof st);
    s.m_rc = m_164;
    m_114 = new c_GAM_w816c(&s);
    cnt.m_00 = 2;
    cols[0] = m_164.w / 2;
    cols[1] = m_164.w - cols[0] + 1;
    st.m_00 = -1;
    st.m_04 = -1;
    st.m_08 = cols;
    cnt.m_00 = 2;
    m_114->Init(&cnt, &st);
    m_11c = (c_GAM_w8360 **)HeapAlloc(g_1077774c, 0, 16);
    s.m_rc.x = 2000;
    s.m_rc.y = 2000;
    s.m_rc.w = cols[0];
    m_20->GetMetric(0x16, &s.m_rc.h);
    s.m_18 = m_114;
    s_GUI_growIn row;
    s_GUI_gcell cell;
    GAM_ZeroMem(&row, sizeof row);
    GAM_ZeroMem(&cell, sizeof cell);
    row.m_04 = s.m_rc.h;
    for (unsigned int i = 0; i < 4; i++) {
        row.m_00 = i;
        int n = m_114->AddRow(&row);
        m_11c[i] = new c_GAM_w8360(&s);
        m_11c[i]->SetTextW(WTXT_Get(g_10208ba8[i]));
        m_11c[i]->SetHint(WTXT_Get(g_10208ba8[i] + 1));
        m_11c[i]->SetSlot2(1, m_54);
        cell.m_04 = i;
        cell.m_00 = m_11c[i];
        m_114->SetCell(n, 0, &cell);
    }
    s.m_rc.w = cols[1];
    s_GUI_slideInfo sl;
    GAM_ZeroMem(&sl, 0x18);         // the original clears 4 bytes too many (s.m_rc.x)
    sl.m_flags = 1;
    sl.m_max = 1.0f;
    sl.m_min = 0;
    sl.m_pos = 0;
    sl.m_step = 0.01f;
    cell.m_04 = 0;
    m_120 = new c_GAM_w8304(&s);
    m_120->SetSlide(&sl);
    m_120->SetHint(WTXT_Get(g_10208ba8[cell.m_04] + 1));
    cell.m_00 = m_120;
    m_114->SetCell(cell.m_04, 1, &cell);
    cell.m_04 = 1;
    m_124 = new c_GAM_w8304(&s);
    m_124->SetSlide(&sl);
    m_124->SetHint(WTXT_Get(g_10208ba8[cell.m_04] + 1));
    cell.m_00 = m_124;
    m_114->SetCell(cell.m_04, 1, &cell);
    cell.m_04 = 2;
    sl.m_step = 0.5f;
    m_128 = new c_GAM_w8304(&s);
    m_128->SetSlide(&sl);
    m_128->SetHint(WTXT_Get(g_10208ba8[cell.m_04] + 1));
    cell.m_00 = m_128;
    m_114->SetCell(cell.m_04, 1, &cell);
    cell.m_04 = 3;
    sl.m_step = 0.01f;
    m_12c = new c_GAM_w8304(&s);
    m_12c->SetSlide(&sl);
    m_12c->SetHint(WTXT_Get(g_10208ba8[cell.m_04] + 1));
    cell.m_00 = m_12c;
    m_114->SetCell(cell.m_04, 1, &cell);
    s.m_18 = m_114;
    s.m_rc = m_184;
    m_130 = new c_GAM_w8114(&s);
    m_130->SetText(WTXT_Get(0x1cfa));
    m_130->SetHint(WTXT_Get(0x1cfb));
    m_130->SetSlot3(0, m_90);
    m_130->SetSlot2(1, 0);
    s.m_18 = m_108;
    s.m_rc = m_174;
    m_118 = new c_GAM_w80e8(&s);
    m_118->SetTextW(WTXT_Get(0x1ce9));
    m_118->SetHint(WTXT_Get(0x1cea));
    SetValues(0);
}
