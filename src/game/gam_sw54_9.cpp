// Swarm 54: server list window: constructor and layout.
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
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10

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
    int ClearRc(int x0, int y0, int x1, int y1);    // 0x10005b00
    void Set14(int v);                              // 0x100060f0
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
    c_GAM_wnd *GetOwnerRef();                       // 0x10002710
    int SendQ(int msg, int a, int b);               // 0x100027c0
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
    void GetSize(int *w, int *h);                   // 0x10003010
    void GetPos(int *x, int *y);                    // 0x10003030
    int GetTextW(unsigned short *out, unsigned int *size); // 0x10002ce0
    int SetRes(void *r, unsigned int i);            // 0x10002f50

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
    int m_70;                       // +0x70
    int _74[6];
    int m_8c;                       // +0x8c
    int m_90;                       // +0x90
    class c_GAM_font2 *m_94;        // +0x94
    int _98[22];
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

__declspec(dllimport) unsigned int NET_GetHostInfo_Int(void *list, void *host, char *key, int def, int *v);
__declspec(dllimport) unsigned int NET_GetHostInfo_String(void *list, void *host, char *key, char *def, char *out, unsigned long *len);
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
void *GAM_HashNew(void *freeFn, int a);               // 0x10023c90
int GAM_HashFree(void *h, int a, int b);            // 0x10023cb0
int GAM_HashAdd(void *h, void *key, void *r, int t); // 0x10023af0
int GAM_HashFind(void *h, void *key, void *out);    // 0x10023b60
unsigned int GAM_HashAt(void *h, unsigned int i, void **key, void *out); // 0x10023b80
int GAM_HashUnlock(void *h, void *key);             // 0x10023ba0
unsigned int GAM_HashCount(void *h, unsigned int *out);      // 0x10023be0

struct s_GAM_hostRec {
    void *m_00;                     // host id
    char m_04[16];                  // address
    int m_14;                       // port
    int m_18;
    int m_1c;                       // ping
    int m_20;                       // game version
    int m_24;                       // hradba version
    int m_28;                       // voice
    int m_2c;                       // update version
    int m_30;                       // max. players
    int m_34;                       // players
    unsigned int m_38;              // 1 password, 2 vietnam, 4 dedicated, 8 hidden IP, 0x10 favourite
    unsigned short *m_3c;           // game type
    unsigned short *m_40;           // the same in upper case
    unsigned short *m_44;           // host name
    unsigned short *m_48;
    unsigned short *m_4c;           // map name
    unsigned short *m_50;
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
    int GetText(char *buf, unsigned int n);         // 0x1000c450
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
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual int GetSel();                           // +0x2c
    virtual int SelRow(int row, int on, int show);  // +0x30
    int SetStyle(int v);                            // 0x1000dc60
    int AddRow(s_GAM_cellT *c);                     // 0x10016c90
    int DelRow(unsigned int r);                     // 0x10016cb0
    int Sort(void *fn, void *arg, unsigned int col, int dir); // 0x10016fe0
    int GetCell(unsigned int row, unsigned int col, s_GAM_cellT *out); // 0x10017ad0
    int AddIcon(unsigned int row, unsigned int col, c_GAM_bitmap *b); // 0x10017c90
    unsigned int Rows();                            // 0x10017ed0
    void Clear();                                   // 0x10018090
    int GetCellRect(unsigned int row, unsigned int col, s_GAM_box *r); // 0x100182a0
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
    int CalcRectA(const char *s, RECT *r, int f);   // 0x10007660
    int CalcRect(const unsigned short *s, RECT *r, int f); // 0x10007680
    int Draw(c_GAM_bitmap *b, int color, const unsigned short *s, RECT *r); // 0x100083e0
    int TextHeight(const unsigned short *s, int w); // 0x10008420
};

struct s_GAM_fav {
    int m_00;
    char m_04[16];                  // address
    int m_14;                       // port
    int m_18, m_1c, m_20;
    char *m_24;                     // password
    s_GAM_hostRec *m_28;            // server when it is on
};

class c_GAM_w8334 : public c_GAM_wnd {              // number with a range
public:
    c_GAM_w8334(s_GAM_rcInit *p);                   // 0x10014ed0

    int _f0[16];
};

int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
void GAM_MMLog(char *fmt, ...);                     // 0x100eb910
int GAM_FreeMeshB(int a, void *p);                  // 0x100eea00
int GAM_FreeTwoBufs(int a, void *p);                // 0x100eeab0
int GAM_100eeb10(int a, int b, void *p);            // 0x100eeb10
int GAM_100eeb30(int id, void *ctl, int msg, int a, int b); // 0x100eeb30
__declspec(dllimport) unsigned int NET_EnumGames(void *c);
extern int g_1071bac0;
extern int g_1071bafc;
extern int g_1071bb50;
extern unsigned short g_10207510[];

struct s_GAM_sortArg {
    class c_GAM_mpWnd *m_00;
    c_GAM_w83b8 *m_04;
    int m_08;
};

class c_GAM_mpWnd : public c_GAM_wnd {              // vtable 0x101e886c
public:
    c_GAM_mpWnd(s_GAM_rcInit *p, int mode);
    virtual ~c_GAM_mpWnd();                         // 0x100efc20
    int HandleMsg(void *ctl, unsigned int msg, int a, int b);
    void Layout();                                  // 0x100f15f0
    void SetPage(int n);                            // 0x100f2170
    int ColWidth(int i);                            // 0x100f3f10
    void Refresh();                                 // 0x100f41a0
    void Func_100f43b0();                           // 0x100f43b0
    void LoadFavs();                                // 0x100f4e70
    void Clear404();                                // 0x100f5540
    void AddFav(s_GAM_hostRec *a);                  // 0x100f56c0
    void SetFavRow(int row, s_GAM_fav *p, s_GAM_hostRec *a); // 0x100f5860
    void SelectFav(s_GAM_fav *e, int row);          // 0x100f5c40
    int LoadCfg();                                  // 0x100f5f30
    void Select(s_GAM_hostRec *e);                  // 0x100f6180
    int Match(s_GAM_hostRec *v);                    // 0x100f6380
    int Join(s_GAM_hostRec *srv, s_GAM_fav *pw);    // 0x100f6850

    s_GAM_fav *FindFav(const char *addr, int port)
    {
        s_GAM_fav *f;
        void *key;
        unsigned int n;
        if (!GAM_HashCount(m_57c, &n) && n) {
            for (unsigned int i = 0; i < n; i++) {
                if (!GAM_HashAt(m_57c, i, &key, &f)) {
                    if (port == f->m_14 && !GAM_StrCmpI(addr, f->m_04)) {
                        GAM_HashUnlock(m_57c, key);
                        return f;
                    }
                    GAM_HashUnlock(m_57c, key);
                }
            }
        }
        return 0;
    }
    int FindRow(s_GAM_fav *f)
    {
        s_GAM_cellT c;
        if (!m_404)
            return -1;
        unsigned int n = m_404->Rows();
        for (unsigned int i = 0; i < n; i++) {
            m_404->GetCell(i, 0, &c);
            if (c.m_04 == (int)f)
                return i;
        }
        return -1;
    }
    void ShowCounts()
    {
        unsigned short buf[200];
        GAM_WSprintf(buf, g_10207510, WTXT_Get(0x1906), m_578);
        m_124->SetTextW(buf);
        GAM_WSprintf(buf, g_10207510, WTXT_Get(0x1905), m_574);
        m_120->SetTextW(buf);
    }
    unsigned int StartSearch()
    {
        m_574 = 0;
        m_578 = 0;
        ShowCounts();
        m_25c->Clear();
        m_560 = 0;
        m_570 = 0;
        GAM_HashFree(m_56c, 1, 0);
        m_56c = GAM_HashNew(GAM_FreeMeshB, 0);
        m_f8->SetHidden(0);
        return NET_EnumGames(m_55c);
    }
    void ShowFilter()
    {
        int on = m_490;
        if (m_48c) {
            m_268->SetFlag20(on);
            m_26c->SetFlag20(0);
        } else {
            m_268->SetFlag20(0);
            m_26c->SetFlag20(on);
        }
    }

    c_GAM_bitmap *m_f0;             // +0xf0 logo
    c_GAM_w80e8 *m_f4, *m_f8, *m_fc, *m_100, *m_104; // +0xf4
    int _108;
    c_GAM_w80ac *m_10c, *m_110, *m_114; // +0x10c
    c_GAM_w838c *m_118;             // +0x118 page buttons
    c_GAM_w8360 *m_11c, *m_120, *m_124; // +0x11c
    s_GAM_box m_128, m_138, m_148, m_158, m_168; // +0x128
    s_GAM_box m_178, m_188, m_198, m_1a8, m_1b8; // +0x178
    s_GAM_box m_1c8, m_1d8, m_1e8; // +0x1c8
    c_GAM_w80ac *m_1f8, *m_1fc, *m_200, *m_204, *m_208; // +0x1f8 pages
    s_GAM_box m_20c, m_21c, m_22c, m_23c, m_24c; // +0x20c
    c_GAM_w83b8 *m_25c;             // +0x25c servers
    c_GAM_w8360 *m_260;             // +0x260
    c_GAM_w8114 *m_264;             // +0x264 filter
    c_GAM_w80ac *m_268, *m_26c;     // +0x268
    c_GAM_w8360 *m_270;             // +0x270
    c_GAM_w8198 *m_274;             // +0x274 password
    c_GAM_w8360 *m_278, *m_27c;     // +0x278
    c_GAM_w8334 *m_280;             // +0x280
    c_GAM_w8360 *m_284;             // +0x284
    c_GAM_w8334 *m_288;             // +0x288
    c_GAM_w8140 *m_28c, *m_290, *m_294; // +0x28c
    c_GAM_w80ac *m_298;             // +0x298
    c_GAM_w8114 *m_29c, *m_2a0, *m_2a4, *m_2a8, *m_2ac, *m_2b0; // +0x29c
    s_GAM_box m_2b4, m_2c4, m_2d4, m_2e4, m_2f4; // +0x2b4
    s_GAM_box m_304, m_314, m_324, m_334, m_344; // +0x304
    s_GAM_box m_354, m_364, m_374, m_384, m_394; // +0x354
    s_GAM_box m_3a4, m_3b4, m_3c4, m_3d4, m_3e4; // +0x3a4
    s_GAM_box m_3f4; // +0x3f4
    c_GAM_w83b8 *m_404;             // +0x404 favourites
    c_GAM_w8198 *m_408;             // +0x408
    s_GAM_box m_40c;                // +0x40c
    int _41c[9];
    s_GAM_box m_440;                // +0x440
    int _450[15];
    int m_48c, m_490;               // +0x48c
    int m_494, m_498;               // +0x494
    unsigned short *m_49c;          // +0x49c
    int m_4a0, m_4a4, m_4a8, m_4ac, m_4b0, m_4b4; // +0x4a0
    int m_4b8, m_4bc;               // +0x4b8
    int m_4c0, m_4c4, m_4c8, m_4cc, m_4d0; // +0x4c0
    int m_4d4, m_4d8;               // +0x4d4 sort column and direction
    int m_4dc, m_4e0;               // +0x4dc
    int *m_4e4, *m_4e8, *m_4ec;     // +0x4e4
    unsigned int m_4f0;             // +0x4f0 columns
    int m_4f4, m_4f8, m_4fc, m_500, m_504; // +0x4f4
    int m_508, m_50c;               // +0x508
    unsigned short *m_510;          // +0x510
    int m_514;                      // +0x514
    int m_518, m_51c, m_520, m_524, m_528, m_52c; // +0x518 page numbers
    c_GAM_bitmap *m_530, *m_534, *m_538, *m_53c, *m_540, *m_544; // +0x530
    int m_548;                      // +0x548
    int m_54c;                      // +0x54c current page
    int m_550;                      // +0x550 3 LAN, 4 internet
    int m_554, m_558;               // +0x554
    void *m_55c;                    // +0x55c connection
    s_GAM_hostRec *m_560;           // +0x560
    s_GAM_fav *m_564;               // +0x564
    int m_568;                      // +0x568
    void *m_56c;                    // +0x56c
    int m_570;                      // +0x570
    int m_574, m_578;               // +0x574
    void *m_57c;                    // +0x57c favourites
};

void GAM_100ec120();                                // 0x100ec120
extern void *g_1071cbcc;
extern s_GAM_hostRec *g_1071cbd0;
extern int g_1071cbb4;
extern char g_1071cbb8[16];
extern int g_1071cbc8;
extern unsigned int g_1071c784;
extern unsigned short g_10207520[];
extern int g_10206584[4];
extern int g_10206594[5];
extern int g_102065a4[5];
extern int g_102065b8[6];

// STUB: GAME 0x100eeb50 stack slots of the hash loop variables, one compare with zero
c_GAM_mpWnd::c_GAM_mpWnd(s_GAM_rcInit *p, int mode) : c_GAM_wnd(p)
{
    unsigned int i;
    GAM_MMLog("c_MM_ServerList2::c_MM_ServerList2()");
    if (mode == 4)
        GAM_100ec120();
    if (m_1c) {
        m_28 |= 0x800;
        m_1c->Release();
        m_1c = 0;
    }
    m_550 = mode;
    m_f0 = 0;
    m_1f8 = 0;
    m_1fc = 0;
    m_200 = 0;
    m_204 = 0;
    m_208 = 0;
    m_100 = 0;
    m_530 = 0;
    m_534 = 0;
    m_544 = 0;
    m_538 = 0;
    m_53c = 0;
    m_540 = 0;
    m_4dc = -1;
    m_4e0 = 4;
    m_2a4 = 0;
    m_288 = 0;
    m_284 = 0;
    m_49c = 0;
    m_404 = 0;
    m_408 = 0;
    m_514 = 0;
    m_510 = 0;
    m_48c = 0;
    m_490 = 1;
    m_560 = 0;
    m_564 = 0;
    m_568 = -1;
    m_554 = 0;
    m_558 = 0;
    m_55c = 0;
    m_578 = 0;
    m_574 = 0;
    m_54c = -1;
    for (i = 0; i < 6; i++)
        (&m_518)[i] = -1;
    if (g_1071cbcc && m_550 == 4) {
        m_56c = g_1071cbcc;
        m_570 = 1;
        m_560 = g_1071cbd0;
    } else {
        m_56c = GAM_HashNew(GAM_FreeMeshB, 0);
        m_570 = 0;
    }
    m_57c = GAM_HashNew(GAM_FreeTwoBufs, 0);
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_24 = this;
    s.m_20 = GAM_100eeb30;
    s.m_10 = 0;
    s.m_rc = m_1b8;
    m_118 = new c_GAM_w838c(&s);
    m_118->SetStyle(0x15);
    s_GAM_entry e;
    GAM_ZeroMem(&e, sizeof e);
    e.m_00 = new c_GAM_flag01;
    e.m_04 = g_1071bac0;
    if (m_550 == 4) {
        m_4f0 = 6;
        m_4ec = g_102065a4;
        m_4e4 = g_102065b8;
        m_518 = 0;
        m_524 = 1;
        m_520 = -1;
        m_51c = -1;
        e.m_08 = 3;
        *e.m_00 = WTXT_Get(0x1900);
        m_118->AddEntry(m_518, &e);
        e.m_08 = 1;
        *e.m_00 = WTXT_Get(0x1903);
        m_118->AddEntry(m_524, &e);
    } else {
        m_4f0 = 5;
        m_4ec = g_10206584;
        m_4e4 = g_10206594;
        m_518 = 0;
        m_520 = -1;
        m_51c = -1;
        m_524 = -1;
        e.m_08 = 3;
        *e.m_00 = WTXT_Get(0x1900);
        m_118->AddEntry(m_518, &e);
    }
    if (e.m_00)
        delete e.m_00;
    m_4e8 = (int *)HeapAlloc(g_1077774c, 0, m_4f0 * sizeof(int));
    GAM_ZeroMem(m_4e8, m_4f0 * sizeof(int));
    s.m_rc = m_188;
    m_10c = new c_GAM_w80ac(&s);
    s.m_rc = m_198;
    m_110 = new c_GAM_w80ac(&s);
    s.m_18 = m_10c;
    s.m_rc = m_148;
    m_fc = new c_GAM_w80e8(&s);
    m_fc->SetTextW(WTXT_Get(0x190a));
    m_fc->SetHint(WTXT_Get(0x190f));
    if (m_550 == 4) {
        s.m_rc = m_158;
        m_100 = new c_GAM_w80e8(&s);
        m_100->SetTextW(WTXT_Get(0x190e));
        m_100->SetHint(WTXT_Get(0x1913));
    }
    s.m_rc = m_128;
    m_f4 = new c_GAM_w80e8(&s);
    m_f4->SetTextW(WTXT_Get(0x190b));
    m_f4->SetHint(WTXT_Get(0x1910));
    s.m_rc = m_138;
    m_f8 = new c_GAM_w80e8(&s);
    m_f8->SetTextW(WTXT_Get(0x190c));
    m_f8->SetHint(WTXT_Get(0x1911));
    s.m_rc = m_168;
    m_104 = new c_GAM_w80e8(&s);
    m_104->SetTextW(WTXT_Get(0x190d));
    m_104->SetHint(WTXT_Get(0x1912));
    s.m_18 = m_110;
    if (m_550 == 4) {
        s_GUI_bmpSet set;
        GAM_ZeroMem(&set, sizeof set);
        set.m_04 = m_f0;
        set.m_00 = 0;
        set.m_08 = 2;
        s.m_rc = m_1a8;
        m_114 = new c_GAM_w80ac(&s);
        m_114->SetId(0);
        m_114->SetBitmap(&set);
    }
    s.m_rc = m_1c8;
    m_11c = new c_GAM_w8360(&s);
    m_11c->SetId(0);
    m_11c->SetSlot2(1, 0);
    m_11c->SetSlot3(0, m_90);
    unsigned short ver[100];
    GAM_WSprintf(ver, g_10207520, WTXT_Get(0x1907), g_1071c784 / 100, g_1071c784 % 100);
    m_11c->SetTextW(ver);
    s.m_rc = m_1d8;
    m_120 = new c_GAM_w8360(&s);
    m_120->SetId(0);
    m_120->SetSlot2(1, 0);
    m_120->SetSlot3(0, m_90);
    s.m_rc = m_1e8;
    m_124 = new c_GAM_w8360(&s);
    m_124->SetId(0);
    m_124->SetSlot2(1, 0);
    m_124->SetSlot3(0, m_90);
    LoadFavs();
    LoadCfg();
    ShowCounts();
    SetPage(m_518);
    Func_100f43b0();
    Select(m_560);
    if (m_4d4) {
        s_GAM_sortArg arg;
        arg.m_00 = this;
        arg.m_04 = m_25c;
        arg.m_08 = m_4d4;
        m_25c->Sort(GAM_100eeb10, &arg, m_4d4, m_4d8);
    }
    if (!m_570) {
        StartSearch();
    } else {
        s_GAM_cellT c;
        s_GAM_hostRec *v;
        unsigned int n;
        void *key;
        if (GAM_HashCount(m_56c, &n) || !n)
            return;
        for (i = 0; i < n; i++) {
            if (!GAM_HashAt(m_56c, i, &key, &v)) {
                s_GAM_fav *f = FindFav(v->m_04, v->m_14);
                if (f)
                    v->m_38 |= 0x10;
                Match(v);
                if (v->m_38 & 0x10)
                    SetFavRow(FindRow(f), f, v);
                GAM_HashUnlock(m_56c, key);
            }
        }
        for (i = 0; i < m_25c->Rows(); i++) {
            m_25c->GetCell(i, 0, &c);
            if (c.m_04 == (int)m_560) {
                m_25c->SelRow(i, 1, 1);
                Select(m_560);
                break;
            }
        }
    }
    if (m_524 == g_1071cbb4) {
        m_118->Press(m_524);
        SetPage(m_524);
        s_GAM_fav *f = FindFav(g_1071cbb8, g_1071cbc8);
        if (f) {
            int row = FindRow(f);
            SelectFav(f, row);
            m_404->SelRow(row, 1, 1);
        }
    }
    g_1071cbb8[0] = 0;
    g_1071cbc8 = 0;
    g_1071cbb4 = 0;
    GAM_MMLog("c_MM_ServerList2::c_MM_ServerList2() ##");
}

#define NEXT(a, b) \
    a = b; \
    a.y += a.h - 1;

// STUB: GAME 0x100f15f0 store order of two rectangles
void c_GAM_mpWnd::Layout()
{
    unsigned int lh, bw;
    int bh, bx;
    GAM_MMLog("c_MM_ServerList2::~iRecalcCoordinates()");
    m_20->GetMetric(0x16, &lh);
    m_20->GetMetric(0x15, &bw);
    m_188.w = g_1071bb50 * 2 + g_1071bac0 + 2;
    m_188.x = m_14 - m_188.w;
    m_188.y = 0;
    m_188.h = m_18;
    if (m_550 == 4) {
        m_f0 = new c_GAM_bitmap("G\\Textures\\GUI\\gamespy_logo.tga");
        m_f0->GetRange(&m_1a8.w, &m_1a8.h);
    } else
        GAM_ZeroMem(&m_1a8, sizeof m_1a8);
    unsigned int foot = m_1a8.h + lh;
    if (lh * 3 + 2 > foot)
        foot = lh * 2 + 2;
    bh = (m_18 - foot - lh) / (lh - 1) * (lh - 1) + 1;
    m_1b8.x = 0;
    m_1b8.y = 0;
    m_1b8.w = m_188.x + 1;
    m_1b8.h = lh;
    m_440.x = m_1b8.x;
    m_440.w = m_1b8.w;
    m_440.y = m_1b8.y + m_1b8.h - 1;
    m_440.h = bh;
    m_198 = m_440;
    m_198.y += m_440.h - 1;
    m_198.h = m_18 - m_198.y;
    m_1a8.x = m_1a8.y = (m_198.h - m_1a8.h) / 2;
    m_1c8.w = lh * 5;
    m_1c8.x = m_198.w - m_1c8.w - g_1071bb50;
    m_1c8.h = lh;
    m_1c8.y = (m_198.h - m_1c8.h) / 2;
    if (m_1a8.w)
        m_1d8.x = m_1a8.w + m_1a8.x * 2;
    else
        m_1d8.x = m_1a8.x;
    m_1d8.y = (m_198.h - lh * 2) / 2;
    m_1d8.w = m_1c8.x - m_1d8.x - 2;
    m_1d8.h = lh;
    m_1e8 = m_1d8;
    m_1e8.y += lh;
    m_138.x = g_1071bb50 + 1;
    m_138.y = m_18 - g_1071bafc - g_1071bb50 - 1;
    m_138.w = g_1071bac0;
    m_138.h = g_1071bafc;
    m_168 = m_138;
    m_168.y += -1 - g_1071bafc - g_1071bb50;
    m_128 = m_168;
    m_128.y += -1 - g_1071bafc - g_1071bb50;
    m_148 = m_128;
    m_148.y = g_1071bb50 + 1;
    m_158 = m_148;
    m_158.y += m_158.h + g_1071bb50 + 1;

    m_20c = m_440;
    m_2b4.x = 0;
    m_2b4.y = 0;
    m_2b4.w = m_20c.w * 7 / 10;
    m_2b4.h = m_20c.h;
    m_2c4.x = m_2b4.x + m_2b4.w - 1;
    m_2c4.y = 0;
    m_2c4.w = m_20c.w - m_2c4.x;
    m_2c4.h = lh;
    m_2d4.w = m_2c4.w / 2;
    m_2d4.x = m_2c4.w - m_2d4.w - 3;
    m_2d4.y = 0;
    m_2d4.h = m_2c4.h;
    m_2e4.x = m_2c4.x;
    m_2e4.w = m_2c4.w;
    m_2e4.y = m_2c4.y + m_2c4.h - 1;
    m_2e4.h = m_20c.h - m_2e4.y - lh + 1;
    m_314 = m_2e4;
    m_314.y += m_314.h - 1;
    m_314.h = lh;
    RECT r;
    GAM_ZeroMem(&r, sizeof r);
    m_94->CalcRect(WTXT_Get(0x6f), &r, 1);
    m_2f4 = m_314;
    m_304.h = m_2f4.h;
    m_304.x = r.right + lh;
    m_304.w = m_2f4.w - m_304.x;
    m_304.y = 0;
    m_334.w = lh;
    m_334.x = m_2e4.w - lh;
    m_334.y = 0;
    m_334.h = lh;
    m_324.x = m_2e4.w * 3 / 4;
    m_324.y = 0;
    m_324.w = m_334.x - m_324.x + 1;
    m_324.h = lh;
    if (m_550 == 4) {
        NEXT(m_344, m_324)
        NEXT(m_354, m_334)
        m_364.w = m_2e4.w / 2;
        m_364.x = m_2e4.w - m_364.w;
        m_364.y = m_354.y + m_354.h - 1;
    } else {
        m_364.w = m_2e4.w / 2;
        m_364.x = m_2e4.w - m_364.w;
        m_364.y = m_334.y + m_334.h - 1;
    }
    m_364.h = lh;
    m_374 = m_364;
    m_374.y += m_364.h - 1;
    NEXT(m_384, m_374)
    m_394.x = 0;
    m_394.w = m_2e4.w;
    m_394.y = m_384.y + (m_384.h - 1);
    m_394.h = m_2e4.h - m_394.y;
    m_3a4.y = lh;
    m_3a4.w = m_394.w - 4;
    m_3a4.x = bw / 2;
    m_3a4.h = lh;
    NEXT(m_3b4, m_3a4)
    if (m_550 == 4) {
        NEXT(m_3c4, m_3b4)
        m_3d4 = m_3c4;
    } else
        m_3d4 = m_3b4;
    m_3d4.y += m_3d4.h - 1;
    NEXT(m_3e4, m_3d4)
    NEXT(m_3f4, m_3e4)

    m_22c = m_440;
    m_23c = m_440;
    m_40c = m_440;
    m_40c.x = m_40c.y = 0;
    m_24c = m_440;

    if (m_530)
        m_530->Release();
    if (m_534)
        m_534->Release();
    if (m_544)
        m_544->Release();
    if (m_538)
        m_538->Release();
    if (m_53c)
        m_53c->Release();
    if (m_540)
        m_540->Release();
    unsigned int sz = lh - 1;
    if (lh >= 15)
        sz = lh - 2;
    m_530 = new c_GAM_bitmap("G\\TEXTURES\\gui\\ServerList\\viet18.tga");
    m_534 = new c_GAM_bitmap("G\\TEXTURES\\gui\\ServerList\\ded18.tga");
    m_538 = new c_GAM_bitmap("G\\TEXTURES\\gui\\ServerList\\pass18.tga");
    m_53c = new c_GAM_bitmap("G\\TEXTURES\\gui\\ServerList\\online18.tga");
    m_540 = new c_GAM_bitmap("G\\TEXTURES\\gui\\ServerList\\hradba18.tga");
    if (sz < 18) {
        m_534->Resize(sz, sz);
        m_530->Resize(sz, sz);
        m_538->Resize(sz, sz);
        m_53c->Resize(sz, sz);
        m_540->Resize(sz, sz);
    }
    m_530->GetRange(&bx, &bh);
    m_544 = new c_GAM_bitmap(bx, bh);
    m_544->Set14(0);
    m_544->ClearRc(0, 0, bx, bh);
    m_548 = bx;
    GAM_MMLog("c_MM_ServerList2::~iRecalcCoordinates() ##");
}
