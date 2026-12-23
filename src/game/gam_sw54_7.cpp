// Swarm 54: multiplayer server settings page.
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

class c_GAM_w81c4 : public c_GAM_wnd {              // list
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SetStyle(int v);                            // 0x1000dc60
    int Select(unsigned int i, int on);             // 0x1000dca0
    unsigned int AddItem(const unsigned short *s);  // 0x1000e610
    int SetData(int i, int v);                      // 0x1000edb0
    void SetTitle(const unsigned short *s);         // 0x1000ee70

    int _f0[16];
};

class c_GAM_w8140 : public c_GAM_wnd {              // combo box
public:
    c_GAM_w8140(s_GAM_rcInit *p);                   // 0x1000aa10
    unsigned int AddItem(const unsigned short *s);  // 0x1000b300
    int SetData(int i, int v);                      // 0x1000b3e0
    int GetData(int i);                             // 0x1000b400
    unsigned int Count();                           // 0x1000b420
    int GetSel();                                   // 0x1000b430
    int Pick(unsigned int i, int f);                // 0x1000b440

    int _f0[8];
};

class c_GAM_w8198 : public c_GAM_wnd {              // edit box
public:
    c_GAM_w8198(s_GAM_rcInit *p);                   // 0x1000c0b0
    int SetMaxLen(unsigned int n);                  // 0x1000c240
    int SetTextA(const char *s);                    // 0x1000c2e0
    void SetPassChar(char c);                       // 0x1000c4a0

    int _f0[15];
};

class c_GAM_w8114 : public c_GAM_wnd {              // check box
public:
    c_GAM_w8114(s_GAM_rcInit *p);                   // 0x1000a4b0
    void SetFlags(unsigned int a);                  // 0x1000a6c0
    void SetMode(unsigned int v);                   // 0x1000a700
    unsigned int GetMode();                         // 0x1000a740
    void SetText(const unsigned short *s);          // 0x1000a720

    int _f0[12];
};

struct s_GUI_slideInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_step;
    unsigned int m_flags;
};

class c_GAM_w8304 : public c_GAM_wnd {              // slider
public:
    c_GAM_w8304(s_GAM_rcInit *p);                   // 0x100149d0
    int SetSlide(s_GUI_slideInfo *s);               // 0x10014b60

    int _f0[29];
};

struct s_GAM_entry {
    c_GAM_flag01 *m_00;
    int m_04;
    int m_08;
};

class c_GAM_w838c : public c_GAM_wnd {              // tab buttons
public:
    c_GAM_w838c(s_GAM_rcInit *p);                   // 0x100159c0
    void SetStyle(unsigned char f);                 // 0x10015c20
    int AddEntry(int pos, const s_GAM_entry *src);  // 0x10015c80
    int Press(int a);                               // 0x100160d0

    int _f0[5];
};

struct s_GUI_colS {
    int m_00;                       // width
    int m_04;
    c_GAM_flag01 m_08;              // title
};

class c_GAM_w83b8 : public c_GAM_wnd {              // table
public:
    c_GAM_w83b8(s_GAM_rcInit *p);                   // 0x100164b0
    int AddCol(s_GUI_colS *c);                      // 0x10017910
    int SetColWidth(unsigned int i, int v);         // 0x10017a70
    int SetColName(unsigned int col, const c_GAM_flag01 &s); // 0x10017aa0
    void Set10c(int v)
    {
        m_10c = v;
        MarkDirty();
    }

    int _f0[7];
    int m_10c;                      // +0x10c
    int _110[17];
};

struct s_GAM_rangeCfg {
    int m_type, m_min, m_max, m_val, m_10, m_14;
};

class c_GAM_w8334 : public c_GAM_wnd {              // number with a range
public:
    c_GAM_w8334(s_GAM_rcInit *p);                   // 0x10014ed0
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090

    int _f0[16];
};

class c_GAM_w827c : public c_GAM_wnd {
public:
    c_GAM_w827c(s_GAM_rcInit *p);                   // 0x10013230

    int _f0[9];
};

struct s_GAM_setDef {
    int m_00;                       // text
    int m_04;                       // hint
    int m_08;                       // kind of control
    int _0c[3];
};
extern s_GAM_setDef g_102069c8[8];
extern int g_10206960[11];
int GAM_100f9e80(int id, void *ctl, int msg, int a, int b); // 0x100f9e80

class c_GAM_w88f0 : public c_GAM_wnd {
public:
    c_GAM_w88f0(s_GAM_rcInit *p, int b, int c);
    virtual ~c_GAM_w88f0();
    void Layout();                                  // 0x100fc640
    void InitPass();                                // 0x100fbff0

    c_GAM_w80ac *m_f0, *m_f4;       // +0xf0
    c_GAM_w8360 *m_f8;              // +0xf8
    c_GAM_w8114 *m_fc, *m_100, *m_104, *m_108, *m_10c, *m_110, *m_114, *m_118; // +0xfc
    c_GAM_w8114 *m_11c, *m_120, *m_124, *m_128, *m_12c; // +0x11c
    c_GAM_w8360 *m_130, *m_134, *m_138; // +0x130
    c_GAM_w8334 *m_13c, *m_140, *m_144, *m_148, *m_14c, *m_150; // +0x13c
    c_GAM_w8360 *m_154, *m_158, *m_15c, *m_160, *m_164, *m_168; // +0x154
    c_GAM_w8360 *m_16c, *m_170, *m_174, *m_178; // +0x16c
    c_GAM_w8198 *m_17c, *m_180, *m_184, *m_188; // +0x17c
    c_GAM_wnd **m_18c;              // +0x18c
    s_GAM_box m_190, m_1a0, m_1b0, m_1c0, m_1d0, m_1e0, m_1f0, m_200; // +0x190
    s_GAM_box m_210, m_220, m_230, m_240, m_250, m_260, m_270, m_280; // +0x210
    s_GAM_box m_290, m_2a0, m_2b0, m_2c0, m_2d0, m_2e0, m_2f0, m_300; // +0x290
    s_GAM_box m_310, m_320, m_330, m_340, m_350, m_360, m_370, m_380; // +0x310
    s_GAM_box m_390, m_3a0, m_3b0, m_3c0, m_3d0, m_3e0; // +0x390
    s_GAM_box *m_3f0;               // +0x3f0 rows
    s_GAM_box *m_3f4;               // +0x3f4 controls
    int m_3f8, m_3fc;               // +0x3f8
    unsigned int m_400;             // +0x400
    s_GAM_setDef *m_404;            // +0x404
    unsigned int m_408;             // +0x408
    int *m_40c;                     // +0x40c
};

// STUB: GAME 0x100f9ea0 epilogue copied into the last failed-new branch
c_GAM_w88f0::c_GAM_w88f0(s_GAM_rcInit *p, int b, int c) : c_GAM_wnd(p)
{
    unsigned int i, j;
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_3fc = c;
    m_3f8 = b;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_10 = 0;
    s.m_24 = this;
    s.m_20 = GAM_100f9e80;
    s.m_1c = m_20;
    s.m_18 = this;
    m_400 = 8;
    m_404 = g_102069c8;
    m_408 = 11;
    m_40c = g_10206960;
    m_3f0 = (s_GAM_box *)HeapAlloc(g_1077774c, 0, m_408 * sizeof(s_GAM_box));
    GAM_ZeroMem(m_3f0, m_408 * sizeof(s_GAM_box));
    m_3f4 = (s_GAM_box *)HeapAlloc(g_1077774c, 0, m_400 * sizeof(s_GAM_box));
    GAM_ZeroMem(m_3f4, m_400 * sizeof(s_GAM_box));
    m_18c = (c_GAM_wnd **)HeapAlloc(g_1077774c, 0, 0x98);
    GAM_ZeroMem(m_18c, 0x98);
    Layout();
    s.m_rc = m_1b0;
    m_f8 = new c_GAM_w8360(&s);
    m_f8->SetTextW(WTXT_Get(0x1838));
    m_f8->SetSlot3(0, -1);
    s.m_rc = m_330;
    m_13c = new c_GAM_w8334(&s);
    s_GAM_rangeCfg cfg;
    GAM_ZeroMem(&cfg, sizeof cfg);
    m_13c->SetCfg(&cfg);
    m_13c->SetHint(WTXT_Get(0x1853));
    s.m_rc = m_280;
    m_134 = new c_GAM_w8360(&s);
    m_134->SetSlot2(1, m_54);
    m_134->SetHint(WTXT_Get(0x1853));
    s.m_rc = m_290;
    m_168 = new c_GAM_w8360(&s);
    m_168->SetTextW(WTXT_Get(0x1849));
    m_168->SetHint(WTXT_Get(0x1853));
    m_168->SetSlot3(0, m_6c);
    s.m_rc = m_360;
    m_150 = new c_GAM_w8334(&s);
    GAM_ZeroMem(&cfg, sizeof cfg);
    m_150->SetHint(WTXT_Get(0x184e));
    s.m_rc = m_340;
    m_164 = new c_GAM_w8360(&s);
    m_164->SetSlot2(1, m_54);
    m_164->SetHint(WTXT_Get(0x184e));
    s.m_rc = m_350;
    m_168 = new c_GAM_w8360(&s);
    m_168->SetTextW(WTXT_Get(0x1844));
    m_168->SetHint(WTXT_Get(0x184e));
    m_168->SetSlot3(0, m_6c);
    if (m_3fc == 0 || m_3fc == 1) {
        s.m_rc = m_370;
        m_16c = new c_GAM_w8360(&s);
        m_16c->SetTextW(WTXT_Get(0x1846));
        m_16c->SetHint(WTXT_Get(0x1850));
        m_16c->SetSlot3(0, m_6c);
        s.m_rc = m_3c0;
        m_17c = new c_GAM_w8198(&s);
        m_17c->SetHint(WTXT_Get(0x1850));
        m_17c->SetMaxLen(20);
        m_17c->SetPassChar('*');
        s.m_rc = m_380;
        m_170 = new c_GAM_w8360(&s);
        m_170->SetTextW(WTXT_Get(0x185f));
        m_170->SetHint(WTXT_Get(0x1873));
        m_170->SetSlot3(0, m_6c);
        s.m_rc = m_3d0;
        m_180 = new c_GAM_w8198(&s);
        m_180->SetHint(WTXT_Get(0x1873));
        m_180->SetMaxLen(20);
        m_180->SetPassChar('*');
        s.m_rc = m_3a0;
        m_178 = new c_GAM_w8360(&s);
        m_178->SetTextW(WTXT_Get(0x189a));
        m_178->SetHint(WTXT_Get(0x189b));
        m_178->SetSlot3(0, m_6c);
        s.m_rc = m_3e0;
        m_188 = new c_GAM_w8198(&s);
        m_188->SetHint(WTXT_Get(0x189b));
        m_188->SetMaxLen(0xff);
    }
    s.m_rc = m_390;
    m_174 = new c_GAM_w8360(&s);
    m_174->SetTextW(WTXT_Get(0x1847));
    m_174->SetHint(WTXT_Get(0x1851));
    m_174->SetSlot3(0, m_6c);
    s.m_rc = m_3b0;
    m_184 = new c_GAM_w8198(&s);
    m_184->SetHint(WTXT_Get(0x1851));
    m_184->SetMaxLen(6);
    s.m_rc = m_240;
    new c_GAM_w8360(&s);
    s.m_rc.x += 4;
    m_120 = new c_GAM_w8114(&s);
    m_120->SetText(WTXT_Get(0x1860));
    m_120->SetHint(WTXT_Get(0x1874));
    m_120->SetSlot3(0, m_6c);
    s.m_rc = m_2f0;
    m_154 = new c_GAM_w8360(&s);
    m_154->SetSlot2(1, m_54);
    m_154->SetHint(WTXT_Get(0x1874));
    s.m_rc = m_2b0;
    m_140 = new c_GAM_w8334(&s);
    m_140->SetHint(WTXT_Get(0x1874));
    m_20->GetMetric(0x15, &i);
    s.m_rc = m_2a0;
    new c_GAM_w8360(&s);
    s.m_rc.x += i + 6;
    m_130 = new c_GAM_w8360(&s);
    m_130->SetTextW(WTXT_Get(0x1861));
    m_130->SetHint(WTXT_Get(0x1875));
    m_130->SetSlot3(0, m_6c);
    m_130->SetSlot2(1, 0);
    m_130->SetId(0);
    s.m_rc = m_300;
    m_158 = new c_GAM_w8360(&s);
    m_158->SetSlot2(1, m_54);
    m_158->SetHint(WTXT_Get(0x1875));
    s.m_rc = m_2c0;
    m_144 = new c_GAM_w8334(&s);
    m_144->SetHint(WTXT_Get(0x1875));
    s.m_rc = m_250;
    new c_GAM_w8360(&s);
    s.m_rc.x += 4;
    m_124 = new c_GAM_w8114(&s);
    m_124->SetText(WTXT_Get(0x1862));
    m_124->SetHint(WTXT_Get(0x1876));
    m_124->SetSlot3(0, m_6c);
    s.m_rc = m_310;
    m_15c = new c_GAM_w8360(&s);
    m_15c->SetSlot2(1, m_54);
    m_15c->SetHint(WTXT_Get(0x1876));
    s.m_rc = m_2d0;
    m_148 = new c_GAM_w8334(&s);
    m_148->SetHint(WTXT_Get(0x1876));
    s.m_rc = m_260;
    new c_GAM_w8360(&s);
    s.m_rc.x += 4;
    m_128 = new c_GAM_w8114(&s);
    m_128->SetText(WTXT_Get(0x1863));
    m_128->SetHint(WTXT_Get(0x1877));
    m_128->SetSlot3(0, m_6c);
    s.m_rc = m_320;
    m_160 = new c_GAM_w8360(&s);
    m_160->SetSlot2(1, m_54);
    m_160->SetHint(WTXT_Get(0x1877));
    s.m_rc = m_2e0;
    m_14c = new c_GAM_w8334(&s);
    m_14c->SetHint(WTXT_Get(0x1877));
    s.m_rc = m_190;
    m_f0 = new c_GAM_w80ac(&s);
    s.m_18 = m_f0;
    s.m_rc = m_1c0;
    m_fc = new c_GAM_w8114(&s);
    m_fc->SetText(WTXT_Get(0x1848));
    m_fc->SetHint(WTXT_Get(0x1852));
    m_fc->SetSlot3(0, m_6c);
    s.m_rc = m_1d0;
    m_100 = new c_GAM_w8114(&s);
    m_100->SetText(WTXT_Get(0x1896));
    m_100->SetHint(WTXT_Get(0x1897));
    m_100->SetSlot3(0, m_6c);
    s.m_rc = m_1e0;
    m_104 = new c_GAM_w8114(&s);
    m_104->SetText(WTXT_Get(0x183b));
    m_104->SetHint(WTXT_Get(0x183c));
    m_104->SetSlot3(0, m_6c);
    s.m_rc = m_1f0;
    m_108 = new c_GAM_w8114(&s);
    m_108->SetText(WTXT_Get(0x1842));
    m_108->SetHint(WTXT_Get(0x184c));
    m_108->SetSlot3(0, m_6c);
    s.m_rc = m_200;
    m_10c = new c_GAM_w8114(&s);
    m_10c->SetText(WTXT_Get(0x184a));
    m_10c->SetHint(WTXT_Get(0x1854));
    m_10c->SetSlot3(0, m_6c);
    s.m_rc = m_210;
    m_110 = new c_GAM_w8114(&s);
    m_110->SetText(WTXT_Get(0x1843));
    m_110->SetHint(WTXT_Get(0x184d));
    m_110->SetSlot3(0, m_6c);
    s.m_rc = m_270;
    m_12c = new c_GAM_w8114(&s);
    m_12c->SetText(WTXT_Get(0x1898));
    m_12c->SetHint(WTXT_Get(0x1899));
    m_12c->SetSlot3(0, m_6c);
    s.m_rc = m_220;
    if (m_3fc == 1) {
        m_118 = new c_GAM_w8114(&s);
        m_118->SetText(WTXT_Get(0x1869));
        m_118->SetHint(WTXT_Get(0x187d));
        m_118->SetSlot3(0, m_6c);
    } else {
        m_114 = new c_GAM_w8114(&s);
        m_114->SetText(WTXT_Get(0x1845));
        m_114->SetHint(WTXT_Get(0x184f));
        m_114->SetSlot3(0, m_6c);
    }
    s.m_rc = m_230;
    m_11c = new c_GAM_w8114(&s);
    m_11c->SetText(WTXT_Get(0x184b));
    m_11c->SetHint(WTXT_Get(0x1855));
    m_11c->SetSlot3(0, m_6c);
    s.m_18 = this;
    j = 0;
    for (i = 0; i < m_408; i++) {
        s.m_rc = m_3f0[i];
        c_GAM_w8360 *w = new c_GAM_w8360(&s);
        if (m_40c[i]) {
            w->SetSlot3(0, -1);
            w->SetTextW(WTXT_Get(m_40c[i]));
        } else {
            w->SetTextW(WTXT_Get(m_404[j].m_00));
            w->SetSlot3(0, m_6c);
            s.m_rc = m_3f4[j];
            switch (m_404[j].m_08) {
            case 1:
                m_18c[j] = new c_GAM_w8140(&s);
                break;
            case 2:
                m_18c[j] = new c_GAM_w827c(&s);
                break;
            case 5:
                m_18c[j] = new c_GAM_w80ac(&s);
                break;
            }
            if (m_404[j].m_04) {
                m_18c[j]->SetHint(WTXT_Get(m_404[j].m_04));
                w->SetHint(WTXT_Get(m_404[j].m_04));
            }
            j++;
        }
    }
    for (i = 0; i < m_400; i++)
        ;
    if (m_3fc == 0 || m_3fc == 1)
        InitPass();
    s.m_rc = m_1a0;
    m_f4 = new c_GAM_w80ac(&s);
}
