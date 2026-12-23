// Swarm 54: single game page and controls page.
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

__declspec(dllimport) void SNDS_DoTick();
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
int GAM_RegQuery(HKEY k, const char *name, void *data, DWORD len); // 0x100238a0
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940

struct s_GAM_eqOut {
    int m_00;                       // id
    int m_04;                       // locked
    const unsigned short *m_08;     // name
};

struct s_GAM_gameEnum {
    int m_00;
    const unsigned short *m_04;     // name
    int m_08;                       // text id of the description
    char *m_0c;                     // picture
};

int GAM_PLAY_EnumSingleGames(s_GAM_gameEnum *out, unsigned int *count); // 0x100ceda0
int GAM_ListEquip(int cls, int kind, s_GAM_eqOut *out, unsigned int *num); // 0x100d1d10
int GAM_100df550(int id, void *ctl, int msg, int a, int b); // 0x100df550

struct s_GAM_pair {
    int m_00, m_04;
};

class c_GAM_w871c : public c_GAM_wnd {
public:
    c_GAM_w871c(s_GAM_rcInit *p, s_GAM_pair *q);
    virtual ~c_GAM_w871c();
    void Layout();                                  // 0x100df2f0

    s_GAM_box m_f0, m_100, m_110, m_120, m_130, m_140, m_150, m_160, m_170, m_180; // +0xf0
    c_GAM_w81c4 *m_190;             // +0x190 levels
    c_GAM_w80ac *m_194, *m_198;     // +0x194
    c_GAM_w8360 *m_19c;             // +0x19c
    c_GAM_w81c4 *m_1a0;             // +0x1a0 difficulty
    c_GAM_w80e8 *m_1a4;             // +0x1a4 start
    c_GAM_w8360 *m_1a8, *m_1ac;     // +0x1a8
    c_GAM_w8140 *m_1b0, *m_1b4;     // +0x1b0 weapons
    s_GAM_pair m_1b8;               // +0x1b8
    s_GAM_gameEnum *m_1c0;          // +0x1c0
    int m_1c4;                      // +0x1c4
};

// FUNCTION: GAME 0x100de1c0
c_GAM_w871c::c_GAM_w871c(s_GAM_rcInit *p, s_GAM_pair *q) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    int a = q->m_00;
    m_1b8.m_00 = a;
    int v = q->m_04;
    m_1b8.m_04 = v;
    m_1c4 = 0;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_rc = m_110;
    m_19c = new c_GAM_w8360(&s);
    m_19c->SetSlot3(0, m_6c);
    m_19c->Set30(0x80000000);
    s.m_rc = m_100;
    m_194 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet set;
    set.m_00 = m_50;
    set.m_04 = 0;
    set.m_08 = 4;
    m_194->SetBitmap(&set);
    s.m_rc = m_f0;
    m_190 = new c_GAM_w81c4(&s);
    m_190->SetStyle(0x80002);
    m_190->SetTitle(WTXT_Get(0x20db));
    m_190->SetId(m_190->Id() | 0x40000000);
    m_190->AddPair(GAM_100df550, this);
    s.m_rc = m_150;
    m_1a8 = new c_GAM_w8360(&s);
    m_1a8->SetSlot3(0, m_6c);
    m_1a8->SetTextW(WTXT_Get(0x1ff9));
    s.m_rc = m_170;
    m_1ac = new c_GAM_w8360(&s);
    m_1ac->SetSlot3(0, m_6c);
    m_1ac->SetTextW(WTXT_Get(0x1ffa));
    s.m_rc = m_160;
    m_1b0 = new c_GAM_w8140(&s);
    s.m_rc = m_180;
    m_1b4 = new c_GAM_w8140(&s);

    unsigned int n;
    int k;
    k = m_1b0->AddItem(WTXT_Get(0x1c2e));
    m_1b0->SetData(k, 0xabcdef00);
    {
        GAM_ListEquip(0, 0, 0, &n);
        s_GAM_eqOut *arr = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
        GAM_ListEquip(0, 0, arr, &n);
        for (unsigned int i = 0; i < n; i++)
            if (!arr[i].m_04) {
                int k = m_1b0->AddItem(arr[i].m_08);
                m_1b0->SetData(k, arr[i].m_00);
            }
        if (arr)
            HeapFree(g_1077774c, 0, arr);
    }
    {
        GAM_ListEquip(1, 0, 0, &n);
        s_GAM_eqOut *arr = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
        GAM_ListEquip(1, 0, arr, &n);
        for (unsigned int i = 0; i < n; i++)
            if (!arr[i].m_04) {
                int k = m_1b0->AddItem(arr[i].m_08);
                m_1b0->SetData(k, arr[i].m_00 + 1000);
            }
        if (arr)
            HeapFree(g_1077774c, 0, arr);
    }

    k = m_1b4->AddItem(WTXT_Get(0x1c2e));
    m_1b4->SetData(k, 0xabcdef00);
    {
        GAM_ListEquip(0, 1, 0, &n);
        s_GAM_eqOut *arr = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
        GAM_ListEquip(0, 1, arr, &n);
        for (unsigned int i = 0; i < n; i++)
            if (!arr[i].m_04) {
                int k = m_1b4->AddItem(arr[i].m_08);
                m_1b4->SetData(k, arr[i].m_00);
            }
        if (arr)
            HeapFree(g_1077774c, 0, arr);
    }
    {
        GAM_ListEquip(1, 1, 0, &n);
        s_GAM_eqOut *arr = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
        GAM_ListEquip(1, 1, arr, &n);
        for (unsigned int i = 0; i < n; i++)
            if (!arr[i].m_04) {
                int k = m_1b4->AddItem(arr[i].m_08);
                m_1b4->SetData(k, arr[i].m_00 + 1000);
            }
        if (arr)
            HeapFree(g_1077774c, 0, arr);
    }

    SNDS_DoTick();
    unsigned int cnt;
    GAM_PLAY_EnumSingleGames(0, &cnt);
    m_1c0 = (s_GAM_gameEnum *)HeapAlloc(g_1077774c, 0, cnt * sizeof(s_GAM_gameEnum));
    GAM_ZeroMem(m_1c0, cnt * sizeof(s_GAM_gameEnum));
    GAM_PLAY_EnumSingleGames(m_1c0, &cnt);
    unsigned int i;
    for (i = 0; i < cnt; i++) {
        s_GAM_gameEnum *&g = m_1c0;
        k = m_190->AddItem(g[i].m_04);
        m_190->SetData(k, i);
    }

    s.m_rc = m_120;
    m_198 = new c_GAM_w80ac(&s);
    s.m_rc = m_130;
    m_1a0 = new c_GAM_w81c4(&s);
    m_1a0->SetStyle(0x80002);
    m_1a0->SetTitle(WTXT_Get(0x20dc));
    m_1a0->SetId(m_190->Id() | 0x40000000);
    k = m_1a0->AddItem(WTXT_Get(0x20dd));
    m_1a0->SetData(k, 0);
    k = m_1a0->AddItem(WTXT_Get(0x20de));
    m_1a0->SetData(k, 1);
    k = m_1a0->AddItem(WTXT_Get(0x20df));
    m_1a0->SetData(k, 2);
    k = m_1a0->AddItem(WTXT_Get(0x20e0));
    m_1a0->SetData(k, 3);
    s.m_rc = m_140;
    m_1a4 = new c_GAM_w80e8(&s);
    m_1a4->SetTextW(WTXT_Get(0x20da));
    m_1a4->AddPair(GAM_100df550, this);

    char path[260];
    unsigned int dif = 1;
    unsigned int level = 0;
    int w1 = 0xabcdef00;
    int w2 = 0xabcdef00;
    GAM_GetRegistryPath(path, "SingleGame");
    HKEY key = GAM_RegOpen(path);
    if (key) {
        GAM_RegQuery(key, "Difficulty", &dif, 4);
        GAM_RegQuery(key, "LevelID", &level, 4);
        GAM_RegQuery(key, "Weapon1", &w1, 4);
        GAM_RegQuery(key, "Weapon2", &w2, 4);
    }
    GAM_RegClose(key);
    if (dif > 3)
        dif = 1;
    if (level >= cnt)
        level = 0;
    m_1a0->Select(dif, 1);
    if (cnt) {
        m_190->Select(level, 1);
        m_19c->SetTextW(WTXT_Get(m_1c0[level].m_08));
        c_GAM_bitmap *b = new c_GAM_bitmap(m_1c0[level].m_0c);
        if (b) {
            s_GUI_bmpSet set2;
            set2.m_00 = m_4c;
            set2.m_04 = b;
            set2.m_08 = 4;
            m_194->SetBitmap(&set2);
            b->Release();
        }
        m_1a4->ClrFlagBits(0x40);
    } else
        m_1a4->SetFlagBits(0x40);
    for (i = 0; i < m_1b0->Count(); i++)
        if (m_1b0->GetData(i) == w1) {
            m_1b0->Pick(i, 1);
            break;
        }
    for (i = 0; i < m_1b4->Count(); i++)
        if (m_1b4->GetData(i) == w2) {
            m_1b4->Pick(i, 1);
            break;
        }
    MarkDirty();
}

extern int g_1071bac0;
extern char g_1021e8fc[];
extern int g_102088a0[60];
extern int g_10208894[3];
extern int g_1071d010;
struct s_GAM_actDef {
    int m_00;                       // id
    int m_04;                       // text
};
extern s_GAM_actDef g_101e8a00[6];
int GAM_1010b1f0(int id, void *ctl, int msg, int a, int b); // 0x1010b1f0

struct s_GAM_binding {
    int m_00;
    int m_04, m_08, m_0c, m_10;
    int m_14;
};

class c_GAM_w8e14 : public c_GAM_wnd {
public:
    c_GAM_w8e14(s_GAM_rcInit *p, s_GAM_pair *q);
    virtual ~c_GAM_w8e14();
    void Layout();                                  // 0x10107bd0
    void Refresh(int a);                            // 0x101081d0
    int InitProfiles();                             // 0x1010a880

    s_GAM_box m_f0, m_100, m_110, m_120, m_130, m_140, m_150, m_160, m_170, m_180; // +0xf0
    s_GAM_box m_190, m_1a0, m_1b0, m_1c0, m_1d0, m_1e0, m_1f0, m_200, m_210, m_220; // +0x190
    s_GAM_box m_230, m_240, m_250, m_260, m_270, m_280, m_290; // +0x230
    int _2a0[6];
    s_GAM_binding *m_2b8, *m_2bc;   // +0x2b8
    int m_2c0, m_2c4;               // +0x2c0
    s_GAM_pair m_2c8;               // +0x2c8
    int m_2d0;                      // +0x2d0
    c_GAM_w838c *m_2d4;             // +0x2d4
    c_GAM_w8360 *m_2d8, *m_2dc;     // +0x2d8
    c_GAM_w8140 *m_2e0;             // +0x2e0 profiles
    c_GAM_w83b8 *m_2e4;             // +0x2e4 keys
    int _2e8;
    c_GAM_w80e8 *m_2ec, *m_2f0, *m_2f4; // +0x2ec
    c_GAM_w8198 *m_2f8;             // +0x2f8
    c_GAM_w80ac *m_2fc;             // +0x2fc
    c_GAM_w81c4 *m_300;             // +0x300
    c_GAM_w8360 *m_304;             // +0x304
    c_GAM_w80e8 *m_308, *m_30c;     // +0x308
    c_GAM_w80ac *m_310, *m_314;     // +0x310
    c_GAM_w8114 *m_318, *m_31c, *m_320, *m_324, *m_328, *m_32c; // +0x318
    c_GAM_w8360 *m_330, *m_334;     // +0x330
    c_GAM_w8304 *m_338, *m_33c;     // +0x338
    int m_340;                      // +0x340
};

// FUNCTION: GAME 0x10106bc0
c_GAM_w8e14::c_GAM_w8e14(s_GAM_rcInit *p, s_GAM_pair *q) : c_GAM_wnd(p)
{
    s_GUI_colS col;
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    int v = q->m_00;
    m_2c8.m_00 = v;
    v = q->m_04;
    m_2c8.m_04 = v;
    m_2c0 = 0;
    m_2c4 = 0;
    unsigned int i;
    m_2b8 = (s_GAM_binding *)operator new(60 * sizeof(s_GAM_binding));
    GAM_ZeroMem(m_2b8, 60 * sizeof(s_GAM_binding));
    for (i = 0; i < 60; i++)
        m_2b8[i].m_00 = g_102088a0[i];
    m_2bc = (s_GAM_binding *)operator new(60 * sizeof(s_GAM_binding));
    GAM_ZeroMem(m_2bc, 60 * sizeof(s_GAM_binding));
    for (i = 0; i < 60; i++)
        m_2bc[i].m_00 = g_102088a0[i];
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_rc = m_f0;
    m_2d4 = new c_GAM_w838c(&s);
    m_2d4->AddPair(GAM_1010b1f0, this);
    m_2d4->SetId(0x80000000);
    s_GAM_entry e;
    e.m_04 = g_1071bac0;
    e.m_08 = 1;
    e.m_00 = new c_GAM_flag01;
    for (i = 0; i < 3; i++) {
        *e.m_00 = WTXT_Get(g_10208894[i]);
        m_2d4->AddEntry(i, &e);
    }
    if (e.m_00) {
        delete e.m_00;
        e.m_00 = 0;
    }
    s.m_rc = m_110;
    m_2e4 = new c_GAM_w83b8(&s);
    m_2e4->Set10c(1);
    m_2e4->SetColWidth(0, s.m_rc.w / 2);
    m_2e4->SetColName(0, c_GAM_flag01(WTXT_Get(0x200a)));
    col.m_00 = s.m_rc.w / 4;
    col.m_08 = WTXT_Get(0x1faf);
    m_2e4->AddCol(&col);
    col.m_00 = s.m_rc.w / 4;
    col.m_08 = WTXT_Get(0x1fb0);
    m_2e4->AddCol(&col);
    m_2e4->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_120;
    m_2d8 = new c_GAM_w8360(&s);
    m_2d8->SetSlot3(0, m_6c);
    m_2d8->Set30(0x80000000);
    s.m_rc = m_130;
    m_2dc = new c_GAM_w8360(&s);
    m_2dc->SetSlot3(0, 0xffdddd44);
    m_2dc->SetTextA(g_1021e8fc);
    s.m_rc = m_140;
    m_2fc = new c_GAM_w80ac(&s);
    s.m_rc = m_150;
    m_2ec = new c_GAM_w80e8(&s);
    m_2ec->SetTextW(WTXT_Get(0x1fb1));
    m_2ec->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_290;
    m_2f4 = new c_GAM_w80e8(&s);
    m_2f4->SetTextW(WTXT_Get(0x1fbf));
    m_2f4->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_160;
    m_2f0 = new c_GAM_w80e8(&s);
    m_2f0->SetTextW(WTXT_Get(0x1fb2));
    m_2f0->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_170;
    m_2f8 = new c_GAM_w8198(&s);
    s.m_rc = m_180;
    m_2e0 = new c_GAM_w8140(&s);
    m_2e0->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_1b0;
    m_300 = new c_GAM_w81c4(&s);
    m_300->SetStyle(0x80002);
    m_300->SetId(m_300->Id() | 0x40000000);
    m_300->SetTitle(WTXT_Get(0x1fb8));
    m_300->AddPair(GAM_1010b1f0, this);
    for (i = 0; i < 6; i++)
        if (g_101e8a00[i].m_00 != 0x1000) {
            int k = m_300->AddItem(WTXT_Get(g_101e8a00[i].m_04));
            m_300->SetData(k, g_101e8a00[i].m_00);
        }
    m_300->Select(0, 1);
    s.m_rc = m_190;
    m_304 = new c_GAM_w8360(&s);
    m_304->SetSlot3(0, m_6c);
    m_304->Set30(0x20);
    m_304->SetTextW(WTXT_Get(0x1fba));
    s.m_rc = m_1a0;
    m_308 = new c_GAM_w80e8(&s);
    m_308->SetTextW(WTXT_Get(0x1fbc));
    m_308->AddPair(GAM_1010b1f0, this);
    s.m_rc = m_1c0;
    m_310 = new c_GAM_w80ac(&s);
    s.m_rc = m_1d0;
    m_318 = new c_GAM_w8114(&s);
    m_318->SetText(WTXT_Get(0x1fc2));
    s.m_rc = m_1e0;
    m_31c = new c_GAM_w8114(&s);
    m_31c->SetText(WTXT_Get(0x1fc3));
    s.m_rc = m_1f0;
    m_320 = new c_GAM_w8114(&s);
    m_320->SetText(WTXT_Get(0x1fc4));
    s.m_rc = m_200;
    m_324 = new c_GAM_w8114(&s);
    m_324->SetText(WTXT_Get(0x1fc5));
    s.m_rc = m_210;
    m_330 = new c_GAM_w8360(&s);
    m_330->SetSlot3(0, m_6c);
    m_330->SetTextW(WTXT_Get(0x1fc6));
    s_GUI_slideInfo sl;
    s.m_rc = m_220;
    m_338 = new c_GAM_w8304(&s);
    sl.m_min = 0.0f;
    sl.m_max = 1.0f;
    sl.m_pos = 0.0f;
    sl.m_flags = 0;
    sl.m_step = 0.001f;
    m_338->SetSlide(&sl);
    s.m_rc = m_230;
    m_334 = new c_GAM_w8360(&s);
    m_334->SetSlot3(0, m_6c);
    m_334->SetTextW(WTXT_Get(0x1fca));
    s.m_rc = m_240;
    m_33c = new c_GAM_w8304(&s);
    sl.m_min = 0.0f;
    sl.m_max = 1.0f;
    sl.m_pos = 0.0f;
    sl.m_flags = 0;
    sl.m_step = 0.001f;
    m_33c->SetSlide(&sl);
    s.m_rc = m_250;
    m_314 = new c_GAM_w80ac(&s);
    s.m_rc = m_260;
    m_328 = new c_GAM_w8114(&s);
    m_328->SetSlot3(0, m_6c);
    m_328->SetText(WTXT_Get(0x1fc7));
    s.m_rc = m_270;
    m_32c = new c_GAM_w8114(&s);
    m_32c->SetSlot3(0, m_6c);
    m_32c->SetText(WTXT_Get(0x1fc8));
    s.m_rc = m_280;
    m_30c = new c_GAM_w80e8(&s);
    m_30c->AddPair(GAM_1010b1f0, this);
    m_30c->SetTextW(WTXT_Get(0x1fcc));
    InitProfiles();
    g_1071d010 = m_2e0->GetSel();
    Refresh(0);
    m_2d4->Press(0);
    Refresh(1);
    MarkDirty();
}
