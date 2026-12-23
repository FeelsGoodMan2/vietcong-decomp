// Swarm 54: audio options page.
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

class c_GAM_font2 : public c_GAM_ref8 {
public:
    int CalcRect(const unsigned short *s, RECT *r, int f); // 0x10007680
};

struct s_SNDS_PlayerInit {
    int m_00;
    unsigned long m_04;
    void *m_08;                     // callback
    void *m_0c;
};
struct s_SNDS_InitData {
    int _000[269];
    int m_434;                      // +0x434
};
struct s_SNDS_OptionsParams {
    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18;
};
__declspec(dllimport) int SNDS_Player_Create(s_SNDS_PlayerInit *p, int a, unsigned long *out);
__declspec(dllimport) int SNDS_GetInitData(s_SNDS_InitData **out);
__declspec(dllimport) int SNDS_GetOptionsParams(s_SNDS_OptionsParams *p);
__declspec(dllimport) int SNDS_GetEnvironment(unsigned long *a, unsigned long *b, float *c);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float c);

struct s_GAM_sndOpt {
    int m_00, m_04, m_08, m_0c;
    int m_10, m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28, m_2c, m_30, m_34;
};
extern s_GAM_sndOpt g_1071cbe8;
extern int g_1071cbe0[];
extern int g_1071d018;
extern int g_1071d01c;
extern int g_1071d020;
extern int g_102089b0[5];
extern int g_1071bac0;
extern int g_1071bafc;
extern int g_1071bb50;
int GAM_VoiceCb(unsigned int fl, unsigned int id, void *dlg, void *o); // 0x1010b7f0
int GAM_1010bab0(int id, void *ctl, int msg, int a, int b); // 0x1010bab0

class c_GAM_w8e44 : public c_GAM_wnd {
public:
    c_GAM_w8e44(s_GAM_rcInit *p);
    virtual ~c_GAM_w8e44();                         // 0x1010ccd0
    void Layout();                                  // 0x1010db10
    void Refresh();                                 // 0x1010e5d0
    void Fill(s_GAM_sndOpt *o);                     // 0x1010e6f0

    int m_f0;                       // +0xf0
    unsigned long m_f4, m_f8;       // +0xf4
    int m_fc, m_100;                // +0xfc
    int _104[2];
    unsigned long m_10c, m_110;     // +0x10c
    float m_114;                    // +0x114
    int m_118;                      // +0x118
    int m_11c, m_120, m_124;        // +0x11c
    c_GAM_bitmap *m_128[3];         // +0x128
    c_GAM_bitmap *m_134;            // +0x134
    int m_138, m_13c, m_140;        // +0x138
    int _144;
    c_GAM_w80ac *m_148, *m_14c, *m_150, *m_154, *m_158; // +0x148
    c_GAM_w8360 *m_15c, *m_160;     // +0x15c
    int _164[3];
    c_GAM_w8360 *m_170[5];          // +0x170
    c_GAM_w8360 *m_184[3];          // +0x184
    c_GAM_w8140 *m_190, *m_194;     // +0x190
    c_GAM_w8304 *m_198, *m_19c, *m_1a0, *m_1a4, *m_1a8, *m_1ac; // +0x198
    c_GAM_w8114 *m_1b0, *m_1b4, *m_1b8, *m_1bc, *m_1c0, *m_1c4; // +0x1b0
    c_GAM_w80e8 *m_1c8, *m_1cc;     // +0x1c8
    c_GAM_w80ac *m_1d0;             // +0x1d0
    c_GAM_w80e8 *m_1d4, *m_1d8;     // +0x1d4
    s_GAM_box m_1dc, m_1ec, m_1fc, m_20c, m_21c, m_22c, m_23c, m_24c; // +0x1dc
    s_GAM_box m_25c, m_26c, m_27c, m_28c, m_29c, m_2ac, m_2bc, m_2cc; // +0x25c
    s_GAM_box m_2dc, m_2ec, m_2fc, m_30c, m_31c, m_32c, m_33c, m_34c; // +0x2dc
    s_GAM_box m_35c, m_36c, m_37c, m_38c, m_39c, m_3ac, m_3bc; // +0x35c
};

// FUNCTION: GAME 0x1010bad0
c_GAM_w8e44::c_GAM_w8e44(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    Layout();
    unsigned int i;
    int col = m_90;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_20 = GAM_1010bab0;
    s.m_24 = this;
    s.m_rc = m_1ec;
    m_148 = new c_GAM_w80ac(&s);
    s.m_rc = m_39c;
    m_154 = new c_GAM_w80ac(&s);
    s.m_rc = m_20c;
    m_15c = new c_GAM_w8360(&s);
    m_15c->SetTextW(WTXT_Get(0x1c38));
    m_15c->SetSlot3(0, -1);
    s.m_rc = m_22c;
    for (i = 0; i < 5; i++) {
        m_170[i] = new c_GAM_w8360(&s);
        m_170[i]->SetTextW(WTXT_Get(g_102089b0[i]));
        m_170[i]->SetSlot3(0, col);
        s.m_rc.y = s.m_rc.y + s.m_rc.h - 1;
    }
    s.m_rc = m_27c;
    m_190 = new c_GAM_w8140(&s);
    m_190->SetHint(WTXT_Get(0x1c4d));
    int k;
    k = m_190->AddItem(WTXT_Get(0x1c20));
    m_190->SetData(k, 2);
    k = m_190->AddItem(WTXT_Get(0x1c21));
    m_190->SetData(k, 3);
    k = m_190->AddItem(WTXT_Get(0x1c22));
    m_190->SetData(k, 4);
    k = m_190->AddItem(WTXT_Get(0x1c23));
    m_190->SetData(k, 1);
    s.m_rc = m_29c;
    m_198 = new c_GAM_w8304(&s);
    m_198->SetHint(WTXT_Get(0x1c52));
    s.m_rc = m_2ac;
    m_19c = new c_GAM_w8304(&s);
    m_19c->SetHint(WTXT_Get(0x1c53));
    s.m_rc = m_2bc;
    m_1a0 = new c_GAM_w8304(&s);
    m_1a0->SetHint(WTXT_Get(0x1c54));
    s.m_rc = m_2cc;
    m_1a4 = new c_GAM_w8304(&s);
    m_1a4->SetHint(WTXT_Get(0x1c5b));
    s.m_rc = m_21c;
    m_160 = new c_GAM_w8360(&s);
    m_160->SetTextW(WTXT_Get(0x1c3e));
    m_160->SetSlot3(0, -1);
    s.m_rc = m_1fc;
    s.m_14 |= 0x800;
    m_14c = new c_GAM_w80ac(&s);
    s.m_14 &= ~0x800;
    m_150 = new c_GAM_w80ac(&s);
    s.m_18 = m_148;
    s.m_rc = m_36c;
    m_1c8 = new c_GAM_w80e8(&s);
    m_1c8->SetTextW(WTXT_Get(0x1c25));
    m_1c8->SetHint(WTXT_Get(0x1c26));
    s.m_rc = m_31c;
    m_1b4 = new c_GAM_w8114(&s);
    m_1b4->SetMode(0);
    m_1b4->SetText(WTXT_Get(0x1c39));
    m_1b4->SetHint(WTXT_Get(0x1c57));
    m_1b4->SetSlot3(0, col);
    s.m_rc = m_32c;
    m_1b8 = new c_GAM_w8114(&s);
    m_1b8->SetMode(0);
    m_1b8->SetText(WTXT_Get(0x1c3a));
    m_1b8->SetHint(WTXT_Get(0x1c58));
    m_1b8->SetSlot3(0, col);
    s.m_rc = m_33c;
    m_1bc = new c_GAM_w8114(&s);
    m_1bc->SetMode(0);
    m_1bc->SetText(WTXT_Get(0x1c3b));
    m_1bc->SetHint(WTXT_Get(0x1c59));
    m_1bc->SetSlot3(0, col);
    s.m_rc = m_34c;
    m_1c0 = new c_GAM_w8114(&s);
    m_1c0->SetMode(0);
    m_1c0->SetText(WTXT_Get(0x1c3c));
    m_1c0->SetHint(WTXT_Get(0x1c5a));
    m_1c0->SetSlot3(0, col);
    s.m_18 = m_154;
    s.m_rc = m_3ac;
    m_1d4 = new c_GAM_w80e8(&s);
    m_1d4->SetTextW(WTXT_Get(0x1c2e));
    m_1d4->SetHint(WTXT_Get(0x1c2f));
    s.m_rc = m_3bc;
    m_1d8 = new c_GAM_w80e8(&s);
    m_1d8->SetTextW(WTXT_Get(0x1b70));
    m_1d8->SetHint(WTXT_Get(0x1b71));
    s.m_18 = m_14c;
    s.m_rc = m_23c;
    for (i = 0; i < 3; i++) {
        m_184[i] = new c_GAM_w8360(&s);
        m_184[i]->SetTextW(WTXT_Get(i + 0x1c3f));
        m_184[i]->SetSlot3(0, col);
        s.m_rc.y = s.m_rc.y + s.m_rc.h - 1;
    }
    s.m_rc = m_28c;
    m_194 = new c_GAM_w8140(&s);
    m_194->SetHint(WTXT_Get(0x1c5d));
    k = m_194->AddItem(WTXT_Get(0x1c48));
    m_194->SetData(k, 1);
    k = m_194->AddItem(WTXT_Get(0x1c49));
    m_194->SetData(k, 2);
    s.m_rc = m_2ec;
    m_1a8 = new c_GAM_w8304(&s);
    m_1a8->SetHint(WTXT_Get(0x1c5e));
    s.m_rc = m_2fc;
    m_1ac = new c_GAM_w8304(&s);
    m_1ac->SetHint(WTXT_Get(0x1c5f));
    s.m_rc = m_30c;
    m_158 = new c_GAM_w80ac(&s);
    s.m_18 = m_158;
    s.m_rc = m_37c;
    m_1cc = new c_GAM_w80e8(&s);
    m_1cc->SetTextW(WTXT_Get(0x1c44));
    m_1cc->SetHint(WTXT_Get(0x1c62));
    s.m_rc = m_35c;
    m_1c4 = new c_GAM_w8114(&s);
    m_1c4->SetText(WTXT_Get(0x1c42));
    m_1c4->SetHint(WTXT_Get(0x1c60));
    m_1c4->SetSlot3(0, col);
    s.m_rc = m_38c;
    m_1d0 = new c_GAM_w80ac(&s);
    m_1d0->SetId(0);
    s_GUI_bmpSet set;
    GAM_ZeroMem(&set, sizeof set);
    set.m_00 = 0;
    m_1d0->SetBitmap(&set);
    char name[260];
    for (i = 0; i < 3; i++) {
        GAM_sprintf(name, "G\\Textures\\gui\\AudioOptions\\mic_%d.tga", i + 1);
        m_128[i] = new c_GAM_bitmap(name);
        m_128[i]->Fill(0, 0, 100, 100, m_54);
    }
    s.m_18 = m_160;
    s.m_rc = m_2dc;
    m_1b0 = new c_GAM_w8114(&s);
    m_1b0->SetFlags(0x22);
    m_1b0->SetText(WTXT_Get(0x1c43));
    m_1b0->SetHint(WTXT_Get(0x1c61));
    m_1b0->SetSlot3(0, col);
    s_SNDS_PlayerInit in;
    GAM_ZeroMem(&s, sizeof in);
    in.m_08 = GAM_VoiceCb;
    in.m_00 = 2;
    in.m_04 = 0x80000000;
    g_1071d018 = SNDS_Player_Create(&in, 0, &m_f4);
    in.m_04 = 0x20000000;
    SNDS_Player_Create(&in, 0, &m_f8);
    s_SNDS_InitData *d;
    SNDS_GetInitData(&d);
    m_f0 = d->m_434;
    m_fc = 0;
    m_100 = 0;
    m_118 = 0;
    GAM_ZeroMem(g_1071cbe0, 8);
    g_1071d020 = 0;
    g_1071d01c = 0;
    m_138 = 0;
    m_13c = 0;
    m_140 = 0;
    SNDS_GetEnvironment(&m_10c, &m_110, &m_114);
    SNDS_SetEnvironment(0, 0, 0.0f);
    s_SNDS_OptionsParams op;
    SNDS_GetOptionsParams(&op);
    g_1071cbe8.m_00 = op.m_08;
    g_1071cbe8.m_04 = op.m_04;
    g_1071cbe8.m_10 = op.m_14;
    g_1071cbe8.m_28 = op.m_10;
    Fill(&g_1071cbe8);
    m_11c = g_1071cbe8.m_0c;
    m_120 = g_1071cbe8.m_34;
    m_124 = (m_1b8->GetFlags() & 0x40) ? 1 : m_1b8->GetMode() == 1;
    Refresh();
}

// STUB: GAME 0x1010db10 zero constant kept in a register over the text loops
void c_GAM_w8e44::Layout()
{
    unsigned int lh;
    unsigned int bw;
    c_GAM_font2 *font;
    RECT r;
    unsigned int i;
    m_20->GetMetric(0x16, &lh);
    m_20->GetMetric(0x15, &bw);
    int w = 0;
    m_39c.w = g_1071bb50 * 2 + g_1071bac0 + 2;
    m_39c.x = m_14 - m_39c.w;
    m_39c.y = 0;
    m_39c.h = m_18;
    m_1dc.x = 0;
    int cw = m_14 - m_39c.w + 1;
    m_1dc.w = cw;
    m_1dc.y = m_18;
    m_1dc.h = 0;
    m_3ac.x = g_1071bb50 + 1;
    m_3ac.y = g_1071bb50 + 1;
    m_3ac.w = g_1071bac0;
    m_3ac.h = g_1071bafc;
    m_3bc = m_3ac;
    m_3bc.y = m_18 - g_1071bafc - g_1071bb50 - 1;
    GetRes(0, (c_GAM_ref8 **)&font);
    for (i = 0; i < 5; i++) {
        r.left = r.top = 0;
        font->CalcRect(WTXT_Get(g_102089b0[i]), &r, 0);
        if (r.right > w)
            w = r.right;
    }
    for (i = 0; i < 3; i++) {
        r.left = r.top = 0;
        font->CalcRect(WTXT_Get(i + 0x1c3f), &r, 0);
        if (r.right > w)
            w = r.right;
    }
    m_20c.x = 0;
    m_20c.y = 0;
    m_20c.w = cw;
    m_20c.h = lh;
    m_22c.x = m_20c.x;
    m_22c.y = m_20c.y + m_20c.h - 1;
    w += lh;
    m_22c.w = w;
    m_22c.h = lh;
    int x2 = w - 1;
    m_29c.x = x2;
    m_29c.y = m_22c.y;
    cw -= x2;
    m_29c.w = cw;
    m_29c.h = lh;
    m_2ac = m_29c;
    m_2ac.y += m_22c.h - 1;
    m_2bc = m_2ac;
    m_2bc.y += m_22c.h - 1;
    m_2cc = m_2bc;
    m_2cc.y += m_22c.h - 1;
    m_27c = m_2cc;
    m_27c.y += m_22c.h - 1;
    m_1ec.x = m_20c.x;
    m_1ec.y = m_27c.y + m_27c.h - 1;
    m_1ec.w = m_20c.w;
    m_1ec.h = m_18 * 4 / 7 - m_1ec.y + 1;
    m_21c.x = m_20c.x;
    m_21c.y = m_1ec.y + m_1ec.h - 1;
    m_21c.w = m_20c.w;
    m_21c.h = lh;
    m_1fc.x = m_21c.x;
    m_1fc.y = m_21c.y + m_21c.h - 1;
    m_1fc.w = m_21c.w;
    m_1fc.h = m_1dc.y - m_1fc.y;
    m_23c.x = 0;
    m_23c.y = 0;
    m_23c.w = w;
    m_23c.h = lh;
    m_28c.x = x2;
    m_28c.y = m_23c.y;
    m_28c.w = cw;
    m_28c.h = lh;
    m_2ec = m_28c;
    m_2ec.y += m_23c.h - 1;
    m_2fc = m_2ec;
    m_2fc.y += m_23c.h - 1;
    m_30c.x = 0;
    m_30c.y = m_2fc.y + m_2fc.h - 1;
    m_30c.w = m_1fc.w;
    m_30c.h = m_1fc.h - m_2fc.h - m_2fc.y + 1;
    m_35c.x = g_1071bb50;
    m_35c.y = g_1071bb50;
    m_35c.w = m_30c.w / 2;
    m_35c.h = lh;
    m_37c.x = m_30c.w - g_1071bac0 - g_1071bb50 - 1;
    m_37c.y = m_30c.h - g_1071bafc - g_1071bb50 - 1;
    m_37c.w = g_1071bac0;
    m_37c.h = g_1071bafc;
    m_134 = new c_GAM_bitmap("G\\Textures\\gui\\AudioOptions\\mic_no.tga");
    m_134->GetRange(&m_38c.w, &m_38c.h);
    m_38c.x = m_37c.x - m_38c.w - lh;
    m_38c.y = m_37c.h - m_38c.h + m_37c.y;
    m_36c.x = m_1ec.w - g_1071bac0 - g_1071bb50 - 1;
    m_36c.y = m_1ec.h - g_1071bafc - g_1071bb50 - 1;
    m_36c.w = g_1071bac0;
    m_36c.h = g_1071bafc;
    m_31c.x = g_1071bb50;
    m_31c.y = g_1071bb50;
    m_31c.w = m_1ec.w / 2 - g_1071bb50 - 2;
    m_31c.h = lh;
    m_32c = m_31c;
    m_32c.y += lh;
    m_33c = m_32c;
    m_33c.y += lh;
    m_34c = m_31c;
    m_34c.x = m_1ec.w / 2;
    GAM_ZeroMem(&r, sizeof r);
    font->CalcRect(WTXT_Get(0x1c43), &r, 0);
    m_2dc.w = r.right + lh * 2;
    m_2dc.y = 0;
    m_2dc.h = m_21c.h;
    m_2dc.x = m_21c.w - (lh - bw) / 2 - m_2dc.w;
    m_24c.x = g_1071bb50;
    m_24c.y = 1;
    m_24c.w = m_1dc.w - 0x14;
    m_24c.h = lh;
    m_25c = m_24c;
    m_25c.y += lh;
    m_26c = m_25c;
    m_26c.y += lh;
    font->Release();
}
