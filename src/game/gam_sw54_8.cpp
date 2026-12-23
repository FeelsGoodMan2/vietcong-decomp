// Swarm 54: debriefing page of the quick mission.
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

int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
int GAM_100e0ee0(int id, void *ctl, int msg);       // 0x100e0ee0
extern unsigned short g_101fa248[];
extern float g_1071bbb0;

struct s_GAM_pair {
    int m_00, m_04;
};

struct s_GAM_killRow {
    int m_00;
    int m_04;                       // text
    int m_08;                       // count
};
struct s_GAM_debrief {
    int m_00;                       // mission done
    int _04[9];
    unsigned int m_28;              // shots
    unsigned int m_2c;              // hits
    int m_30;
    unsigned int m_34;              // number of rows
    s_GAM_killRow m_38[7];          // +0x38
    int m_8c;                       // +0x8c side
    int m_90, m_94;
    int m_98;                       // +0x98 difficulty
    int _9c[3];
    unsigned int m_a8;              // +0xa8 rank picture
    int _ac[160];
};
void GAM_GetDebrief(s_GAM_debrief *out);            // 0x100d1dd0

struct s_GAM_rowDef {
    int m_00;                       // text
    int m_04;                       // width of the value
    int m_08;                       // flags
};
extern s_GAM_rowDef g_102054c8[10];
extern s_GAM_rowDef g_10205540[7];
extern char *g_10205594[4];
extern char *g_102055a4[4];

class c_GAM_slotWnd8 {
public:
    void Highlight(int on);                         // 0x100ea0f0
};
extern c_GAM_slotWnd8 *g_1071bbe8;

class c_GAM_w8774 : public c_GAM_wnd {
public:
    c_GAM_w8774(s_GAM_rcInit *p, s_GAM_pair *q);
    virtual ~c_GAM_w8774();
    void Layout();                                  // 0x100e20b0
    void GetText(unsigned short *out, int kind, unsigned int col); // 0x100e2460
    void Fill(int cls);                             // 0x100e2910
    int Grade(int a, int b, unsigned int c);        // 0x100e2b60

    c_GAM_w8360 *m_f0;              // +0xf0
    c_GAM_w80ac *m_f4;              // +0xf4
    c_GAM_w8360 *m_f8, *m_fc, *m_100; // +0xf8
    c_GAM_w80ac *m_104, *m_108;     // +0x104
    c_GAM_w80e8 *m_10c, *m_110;     // +0x10c
    c_GAM_w8360 *m_114;             // +0x114
    c_GAM_w80ac *m_118;             // +0x118
    s_GAM_box m_11c, m_12c, m_13c, m_14c, m_15c, m_16c; // +0x11c
    s_GAM_box m_17c, m_18c, m_19c, m_1ac, m_1bc; // +0x17c
    int m_1cc, m_1d0, m_1d4, m_1d8, m_1dc; // +0x1cc widths
    s_GAM_debrief *m_1e0;           // +0x1e0
    s_GAM_pair m_1e4;               // +0x1e4
    void *m_1ec;                    // +0x1ec
    int m_1f0;
    void *m_1f4;                    // +0x1f4
    int m_1f8;
    void *m_1fc;                    // +0x1fc
    int m_200;
    void *m_204;                    // +0x204
    int m_208;
    void *m_20c;                    // +0x20c
    int m_210;
    void *m_214;                    // +0x214
    int m_218;
    c_GAM_bitmap *m_21c, *m_220, *m_224, *m_228, *m_22c; // +0x21c
};

// STUB: GAME 0x100e0f40 place of the shared n = 6 tail and imul operand order
c_GAM_w8774::c_GAM_w8774(s_GAM_rcInit *p, s_GAM_pair *q) : c_GAM_wnd(p)
{
    if (!(m_28 & 0x800)) {
        m_28 |= 0x800;
        if (m_1c)
            m_1c->Release();
        m_1c = 0;
    }
    g_1071bbe8->Highlight(0);
    m_1e4 = *q;
    s_GAM_debrief *r = (s_GAM_debrief *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_debrief));
    m_1e0 = r;
    GAM_GetDebrief(r);
    m_1ec = 0;
    m_1f4 = 0;
    m_214 = 0;
    m_1fc = 0;
    m_204 = 0;
    m_20c = 0;
    Fill(r->m_8c);
    if (r->m_a8 > 4)
        r->m_a8 = 0;
    if (r->m_8c == 0) {
        m_21c = new c_GAM_bitmap("G\\TEXTURES\\GUI\\US_Flag.tga");
        m_224 = r->m_00 ? new c_GAM_bitmap("G\\TEXTURES\\GUI\\QUICKFIGHT\\win_us.tga")
                        : new c_GAM_bitmap("G\\TEXTURES\\GUI\\QUICKFIGHT\\death_us.tga");
        m_228 = new c_GAM_bitmap(g_10205594[r->m_a8]);
    } else {
        m_21c = new c_GAM_bitmap("G\\TEXTURES\\GUI\\VC_Flag.tga");
        m_224 = r->m_00 ? new c_GAM_bitmap("G\\TEXTURES\\GUI\\QUICKFIGHT\\win_vc.tga")
                        : new c_GAM_bitmap("G\\TEXTURES\\GUI\\QUICKFIGHT\\death_vc.tga");
        m_228 = new c_GAM_bitmap(g_102055a4[r->m_a8]);
    }
    m_22c = new c_GAM_bitmap(m_228);
    m_22c->Blend(m_4c);
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_20 = GAM_100e0ee0;
    s.m_24 = this;
    s.m_10 = 0;
    s.m_rc = m_11c;
    m_f0 = new c_GAM_w8360(&s);
    m_f0->SetSlot3(0, m_90);
    m_f0->SetTextW(WTXT_Get(0x1fd6));
    s.m_rc = m_12c;
    m_f4 = new c_GAM_w80ac(&s);
    s.m_rc = m_13c;
    m_f8 = new c_GAM_w8360(&s);
    m_f8->SetSlot3(0, m_8c);
    m_f8->SetTextW(WTXT_Get(0x1fd7));
    if (r->m_34) {
        s.m_rc = m_14c;
        m_fc = new c_GAM_w8360(&s);
        m_fc->SetSlot3(0, m_8c);
        m_fc->SetTextW(WTXT_Get(0x1fd8));
    }
    s.m_rc = m_15c;
    m_100 = new c_GAM_w8360(&s);
    m_100->SetSlot3(0, m_8c);
    m_100->SetTextW(WTXT_Get(0x1fd9));
    s.m_rc = m_16c;
    m_104 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet set;
    GAM_ZeroMem(&set, sizeof set);
    set.m_00 = 0;
    set.m_08 = 4;
    set.m_04 = m_220;
    m_104->SetBitmap(&set);
    s.m_rc = m_17c;
    m_108 = new c_GAM_w80ac(&s);
    s.m_18 = m_108;
    s.m_rc = m_19c;
    m_110 = new c_GAM_w80e8(&s);
    m_110->SetTextW(WTXT_Get(0x1fdc));
    s.m_rc = m_18c;
    m_10c = new c_GAM_w80e8(&s);
    m_10c->SetTextW(WTXT_Get(0x1fdb));
    s.m_rc = m_1ac;
    m_114 = new c_GAM_w8360(&s);
    m_114->SetTextW(WTXT_Get(0x1fda));
    m_114->SetSlot3(0, m_90);
    GAM_ZeroMem(&set, sizeof set);
    set.m_00 = 0;
    set.m_04 = m_21c;
    set.m_08 = 4;
    s.m_rc = m_1bc;
    m_118 = new c_GAM_w80ac(&s);
    m_118->SetBitmap(&set);

    unsigned short buf[200];
    c_GAM_wnd *w;
    unsigned int i;
    int cw;
    s.m_18 = this;
    s.m_rc = m_13c;
    for (i = 0; i < 10; i++) {
        s.m_rc.y = s.m_rc.y + m_13c.h - 1;
        switch (g_102054c8[i].m_04) {
        case 1:
            cw = m_1d0;
            break;
        case 2:
            cw = m_1cc;
            break;
        default:
            cw = m_1d4;
            break;
        }
        s.m_rc.x = m_13c.x;
        s.m_rc.w = m_13c.w - cw + 1;
        w = new c_GAM_w8360(&s);
        if (g_102054c8[i].m_08 & 1) {
            s_GAM_rcInit s2 = s;
            s2.m_rc.x = s.m_rc.h - 1;
            s2.m_rc.y = 1;
            s2.m_rc.h -= 2;
            s2.m_rc.w -= s2.m_rc.x;
            s2.m_18 = w;
            w = new c_GAM_w8360(&s2);
            w->SetSlot2(1, 0);
            w->SetId(0);
        }
        w->SetSlot3(0, m_90);
        w->SetTextW(WTXT_Get(g_102054c8[i].m_00));
        s.m_rc.x = s.m_rc.x + s.m_rc.w - 1;
        s.m_rc.w = cw;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_90);
        GetText(buf, 0, i);
        w->SetTextW(buf);
        w->Set30(2);
    }
    s.m_rc = m_14c;
    for (i = 0; i < r->m_34; i++) {
        s.m_rc.y = s.m_rc.y + m_14c.h - 1;
        s.m_rc.x = m_14c.x;
        s.m_rc.w = m_14c.w - m_1d8 + 1;
        w = new c_GAM_w8360(&s);
        w->SetTextW(WTXT_Get(r->m_38[i].m_04));
        w->SetSlot3(0, m_90);
        s.m_rc.x = s.m_rc.x + s.m_rc.w - 1;
        s.m_rc.w = m_1d8;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_90);
        GAM_WSprintf(buf, g_101fa248, r->m_38[i].m_08);
        w->SetTextW(buf);
        w->Set30(2);
    }
    s.m_rc.x = m_14c.x;
    s.m_rc.y = s.m_rc.y + m_14c.h - 1;
    s.m_rc.h = m_18 - s.m_rc.y;
    s.m_rc.w = m_14c.w;
    new c_GAM_w80ac(&s);
    s.m_rc = m_15c;
    for (i = 0; i < 7; i++) {
        s.m_rc.y = s.m_rc.y + m_15c.h - 1;
        s.m_rc.x = m_15c.x;
        s.m_rc.w = m_15c.w - m_1dc + 1;
        w = new c_GAM_w8360(&s);
        w->SetTextW(WTXT_Get(g_10205540[i].m_00));
        w->SetSlot3(0, m_90);
        s.m_rc.x = s.m_rc.x + s.m_rc.w - 1;
        s.m_rc.w = m_1dc;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_90);
        GetText(buf, 2, i);
        w->SetTextW(buf);
        w->Set30(2);
    }

    s.m_18 = m_f4;
    s.m_rc.x = 0;
    s.m_rc.y = 0;
    s.m_rc.h = m_12c.h;
    cw = s.m_rc.w = GAM_FtoI(s.m_rc.h * g_1071bbb0);
    w = new c_GAM_w80ac(&s);
    GAM_ZeroMem(&set, sizeof set);
    set.m_00 = 0;
    set.m_04 = m_224;
    set.m_08 = 4;
    ((c_GAM_w80ac *)w)->SetBitmap(&set);
    unsigned int pct = 0;
    if (r->m_28)
        pct = r->m_2c * 100 / r->m_28;
    int got;
    unsigned int n;
    if (r->m_00) {
        got = Grade(r->m_98, r->m_34, pct);
        n = got;
        if (got <= 6)
            n = 6;
    } else {
        got = 0;
        n = 6;
    }
    int h = m_12c.h - 4;
    int pw = GAM_FtoI(h * g_1071bbb0);
    int most = (m_12c.w - cw) / n;
    if (pw > most) {
        h = most * h / pw;
        pw = most;
    }
    s.m_rc.y = (m_12c.h - h) / 2;
    s.m_rc.x = (m_12c.w - pw * n - cw) / 2 + cw;
    s.m_rc.w = pw;
    s.m_rc.h = h;
    m_228->Resize(pw, h);
    m_22c->Resize(pw, h);
    set.m_08 = 0;
    for (i = 0; i < n; i++) {
        c_GAM_w80ac *b = new c_GAM_w80ac(&s);
        b->SetId(0);
        set.m_04 = i < (unsigned int)got ? m_228 : m_22c;
        b->SetBitmap(&set);
        s.m_rc.x += pw;
    }
}
