// Swarm 54: server list window: messages and page switching.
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

struct s_NET_gsInit {
    int m_00;                       // size
    char m_04[60];
    char m_40[60];
    char m_7c[20];
};
struct s_NET_connInit {
    int m_00;                       // size
    GUID m_04;
    int m_14;
    char m_18[260];
    int m_11c;
    s_NET_gsInit *m_120;
};
struct s_VER_Settings {
    int _00[7];
    int m_1c;
    int _20[6];
};
struct s_NetStatistics {
    int m_00;
    int m_04;
    char *m_08;
    int m_0c;
};
__declspec(dllimport) unsigned int NET_InitConnection(unsigned long type, unsigned long flags, void *init, int (*fn)(unsigned long, void *, void *, void *, void *), void **out, void *arg);
__declspec(dllimport) unsigned int NET_SendUsageStatistics(void *c, s_NetStatistics *s);
__declspec(dllimport) int VER_GetVersionInfo(s_VER_Settings *p);
__declspec(dllimport) int SNDS_PlaySound(unsigned long pl, unsigned long id, void *pos, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long pl);
void GAM_GetKeys(char *a, char *b);                 // 0x1016db90
int GAM_100ee9e0(unsigned long a, void *b, void *c, void *d, void *e); // 0x100ee9e0
void *GAM_MsgBox(c_GAM_wnd *w, unsigned short *text, unsigned short *cap, unsigned int buttons, int d); // 0x10012c70
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_WcsLen(const unsigned short *s);            // 0x10023990
int GAM_GetTime();                                  // 0x10023a30
extern const GUID g_101e8858;
extern unsigned long g_1071bb64;
extern int g_1071c11c;
extern char g_1021e8fc[];

// STUB: GAME 0x100f07c0 register choice, zero constant kept in a register
int c_GAM_mpWnd::HandleMsg(void *ctl, unsigned int msg, int a, int b)
{
    char buf[100];
    int r = 0;
    switch (msg) {
    case 0x601:
        if (ctl == m_25c) {
            s_GAM_cellT c;
            m_25c->GetCell(a, 0, &c);
            Select((s_GAM_hostRec *)c.m_04);
            r = 1;
        }
        if (ctl == m_404) {
            s_GAM_cellT c;
            m_404->GetCell(a, 0, &c);
            SelectFav((s_GAM_fav *)c.m_04, a);
            r = 1;
        }
        break;
    case 0x602:
        if (ctl == m_25c) {
            if (!(m_f8->GetFlags() & 0x40))
                Join(m_560, 0);
            r = 1;
        }
        if (ctl == m_404) {
            if (!(m_f8->GetFlags() & 0x40))
                Join(m_564->m_28, m_564);
            r = 1;
        }
        break;
    case 0x606:
        if (ctl == m_25c) {
            if (a == 0) {
                m_490 = !m_490;
                ShowFilter();
                m_260->SetFlag20(m_490);
                Select(m_560);
                m_25c->Size(m_490 ? m_2b4.w : m_2c4.w + m_2b4.w - 2, m_2b4.h);
                m_4e8[0] = 0;
                for (unsigned int i = 0; i < m_4f0; i++)
                    m_25c->SetColWidth(i, ColWidth(i));
                r = 0;
            } else {
                s_GAM_sortArg arg;
                arg.m_00 = this;
                arg.m_04 = m_25c;
                arg.m_08 = a;
                if (m_4d4 == a) {
                    switch (m_4d8) {
                    case 0:
                        m_4d8 = 1;
                        break;
                    case 1:
                        m_4d8 = 2;
                        break;
                    default:
                        m_4d8 = 0;
                        break;
                    }
                } else {
                    m_4d4 = a;
                    m_4d8 = 1;
                }
                m_25c->Sort(GAM_100eeb10, &arg, m_4d4, m_4d8);
                r = 1;
            }
        }
        if (ctl == m_404) {
            if (a && a != m_4f8 && a != m_4fc) {
                s_GAM_sortArg arg;
                arg.m_00 = this;
                arg.m_04 = m_404;
                arg.m_08 = a;
                m_508 = a;
                m_50c = b;
                m_404->Sort(GAM_100eeb10, &arg, a, b);
                int row = m_404->GetSel();
                if (row != -1) {
                    if (m_404->Rows() == 0) {
                        s_GAM_box q;
                        m_404->GetCellRect(row, m_4fc, &q);
                        m_404->GetCellRect(row, m_4fc, &q);
                        GAM_sprintf(buf, "Index: %d,  Left: %d,  Top: %d,  Width: %d,  Height %d", row, q.x, q.y, q.w, q.h);
                        MessageBoxA(0, buf, "GUI_Table - Selection error", 0);
                    } else {
                        s_GAM_cellT c;
                        s_GAM_box rc;
                        if (m_404->GetCellRect(row, m_4fc, &rc))
                            m_408->ClrFlagBits(0x20);
                        else {
                            m_408->SetFlagBits(0x20);
                            m_408->Move(rc.x, rc.y);
                            m_408->Size(rc.w + 1, rc.h + 1);
                        }
                    }
                }
                r = 1;
            }
        }
        break;
    case 0x604:
        if (ctl == m_404) {
            int row = FindRow(m_564);
            if (row != -1) {
                s_GAM_cellT c;
                s_GAM_box rc;
                if (m_404->GetCellRect(row, m_4fc, &rc))
                    m_408->ClrFlagBits(0x20);
                else {
                    m_408->SetFlagBits(0x20);
                    m_408->Move(rc.x, rc.y);
                    m_408->Size(rc.w + 1, rc.h + 1);
                }
            }
        }
        break;
    case 0x101:
        if (ctl == m_104) {
            SendQ(0x6604, 0, 0);
            r = 1;
        }
        if (ctl == m_f4) {
            SendQ(0x6602, 0, m_550);
            r = 1;
        }
        if (ctl == m_fc) {
            if (m_54c == m_51c || m_54c == m_520)
                SetPage(m_518);
            Select(0);
            Clear404();
            SNDS_PlaySound(g_1071bb64, 0x2a7, 0, 0, 0, 0, 0, 0);
            SNDS_Player_RenderFrame(g_1071bb64);
            unsigned int e = StartSearch();
            if (e != 0 && e != 0x10b && e != 10) {
                SNDS_PlaySound(g_1071bb64, 0x1f6, 0, 0, 0, 0, 0, 0);
                SNDS_Player_RenderFrame(g_1071bb64);
            } else {
                SNDS_PlaySound(g_1071bb64, 0x3a7, 0, 0, 0, 0, 0, 0);
                SNDS_Player_RenderFrame(g_1071bb64);
            }
            r = 1;
        }
        if (ctl == m_100) {
            if (m_54c == m_518) {
                AddFav(m_560);
                m_100->SetHidden(0);
            }
            if (m_54c == m_524) {
                int row = FindRow(m_564);
                if (row != -1) {
                    m_404->DelRow(row);
                    s_GAM_hostRec *v = m_564->m_28;
                    if (v)
                        v->m_38 &= ~0x10;
                    GAM_HashUnlock(m_57c, m_564);
                    m_564 = 0;
                    SelectFav(0, -1);
                }
            }
            r = 1;
        }
        if (ctl == m_f8) {
            if (m_54c == m_518)
                Join(m_560, 0);
            if (m_54c == m_524)
                Join(m_564->m_28, m_564);
            r = 1;
        }
        break;
    case 0x201:
        if (ctl == m_264) {
            m_48c = a == 1;
            ShowFilter();
            Refresh();
            r = 1;
        }
        if (ctl == m_29c) {
            m_4a0 = a == 1;
            Refresh();
            r = 1;
        }
        if (ctl == m_2a0) {
            m_4a4 = a == 1;
            Refresh();
            r = 1;
        }
        if (ctl == m_2a4) {
            m_4a8 = a == 1;
            Refresh();
            r = 1;
        }
        if (ctl == m_2a8) {
            m_4ac = a == 1;
            Refresh();
            r = 1;
        }
        if (ctl == m_2ac) {
            m_4b0 = a == 1;
            Refresh();
            r = 1;
        }
        if (ctl == m_2b0) {
            m_4b4 = a == 1;
            Refresh();
            r = 1;
        }
        break;
    case 0x301:
        if (ctl == m_118) {
            SetPage(a);
            r = 1;
        }
        break;
    case 0x701:
        if (ctl == m_28c) {
            m_49c = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WcsLen((unsigned short *)m_28c->GetData(a)) * 2 + 2);
            GAM_WcsCpy(m_49c, (unsigned short *)m_28c->GetData(a));
            Refresh();
            r = 1;
        }
        if (ctl == m_290) {
            m_4b8 = m_290->GetData(a);
            Refresh();
            r = 1;
        }
        if (ctl == m_294) {
            m_4bc = m_290->GetData(a);
            Refresh();
            r = 1;
        }
        break;
    case 0x802:
        if (ctl == m_274) {
            Select(m_560);
            r = 1;
        }
        if (ctl == m_408) {
            if (m_564) {
                if (m_564->m_24) {
                    HeapFree(g_1077774c, 0, m_564->m_24);
                    m_564->m_24 = 0;
                }
                m_564->m_24 = (char *)HeapAlloc(g_1077774c, 0, b + 1);
                m_408->GetText(m_564->m_24, b + 1);
                s_GAM_hostRec *v = m_564->m_28;
                int on = 1;
                if (!v)
                    on = 0;
                else {
                    if ((v->m_38 & 1) && !b)
                        on = 0;
                    if (v->m_20 != g_1071c11c)
                        on = 0;
                }
                m_f8->SetHidden(on);
            }
        }
        break;
    case 0xa01:
    case 0xa02:
        if (ctl == m_280) {
            m_494 = a;
            GAM_sprintf(buf, "%d", a);
            m_27c->SetTextA(buf);
            m_4dc = GAM_GetTime() + 250;
            r = 1;
        }
        if (ctl == m_288) {
            m_498 = a;
            GAM_sprintf(buf, "%d", a);
            m_284->SetTextA(buf);
            m_4dc = GAM_GetTime() + 250;
            r = 1;
        }
        break;
    }
    return r;
}

// STUB: GAME 0x100f2170 stack slots, frame 0x18 bytes larger
void c_GAM_mpWnd::SetPage(int n)
{
    if (n == m_54c)
        return;
    unsigned int lh;
    s_GAM_rcInit s;
    unsigned int i;
    GAM_MMLog("c_MM_ServerList2::iSwitchPage()");
    m_20->GetMetric(0x16, &lh);
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_24 = this;
    s.m_20 = GAM_100eeb30;
    s.m_18 = this;
    s.m_10 = 0;
    if (m_54c == m_518 && m_1f8)
        m_1f8->ClrFlagBits(0x20);
    if (m_54c == m_51c && m_1fc)
        m_1fc->ClrFlagBits(0x20);
    if (m_54c == m_520 && m_200)
        m_200->ClrFlagBits(0x20);
    if (m_54c == m_524 && m_204)
        m_204->ClrFlagBits(0x20);
    if (m_54c == m_528 && m_208)
        m_208->ClrFlagBits(0x20);
    m_54c = n;
    if (n == m_518) {
        s_GUI_colS col;
        c_GAM_flag01 str;
        c_GAM_w8360 *w;
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *1");
        if (m_100) {
            m_100->SetFlag20(1);
            m_100->SetTextW(WTXT_Get(0x190e));
            m_100->SetHint(WTXT_Get(0x1913));
        }
        if (m_fc)
            m_fc->SetFlag20(1);
        if (m_1f8) {
            m_1f8->SetFlagBits(0x20);
            Select(m_560);
            return;
        }
        s.m_14 |= 0x800;
        s.m_rc = m_20c;
        m_1f8 = new c_GAM_w80ac(&s);
        s.m_18 = m_1f8;
        s.m_14 &= ~0x800;
        s.m_rc = m_2b4;
        m_25c = new c_GAM_w83b8(&s);
        m_25c->SetStyle(0);
        GAM_ZeroMem(&col, sizeof col);
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *2");
        m_25c->SetColWidth(0, ColWidth(0));
        for (i = 1; i < m_4f0; i++) {
            col.m_00 = ColWidth(i);
            col.m_08 = WTXT_Get(m_4ec[i - 1]);
            m_25c->AddCol(&col);
        }
        s_NET_gsInit gs;
        s_NET_connInit ci;
        switch (m_550) {
        case 4:
            m_4c0 = 1;
            m_4c4 = 2;
            m_4c8 = 3;
            m_4cc = 4;
            m_4d0 = 5;
            gs.m_00 = sizeof gs;
            GAM_GetKeys(gs.m_40, gs.m_7c);
            GAM_StrCpy(gs.m_04, gs.m_40);
            ci.m_00 = sizeof ci;
            ci.m_04 = g_101e8858;
            ci.m_14 = 0;
            ci.m_18[0] = 0;
            ci.m_120 = &gs;
            ci.m_11c = 0;
            break;
        case 3:
            m_4c0 = 1;
            m_4c4 = 2;
            m_4c8 = 3;
            m_4cc = 5;
            m_4d0 = 4;
            ci.m_00 = sizeof ci;
            ci.m_04 = g_101e8858;
            ci.m_14 = 0;
            ci.m_18[0] = 0;
            ci.m_120 = 0;
            ci.m_11c = 0;
            break;
        default:
            LG(3, "c_MM_ServerList2::iSwitchPage - Unknown NetworkType");
            return;
        }
        unsigned int e = NET_InitConnection(m_550, 3, &ci, GAM_100ee9e0, &m_55c, this);
        if (e != 0 && e != 0x10b && e != 10) {
            LG(3, "!c_MM_ServerList2::iSwitchPage - InitConnection() failed");
            m_55c = 0;
            c_GAM_wnd *o = GetOwnerRef();
            o->Release();
            GAM_MsgBox(o, WTXT_Get(0x193e), WTXT_Get(0x193f), 1, 0);
        }
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *3");
        s_VER_Settings ver;
        if (!VER_GetVersionInfo(&ver))
            ver.m_1c = 0;
        s_NetStatistics st;
        st.m_0c = ver.m_1c;
        st.m_04 = 0x2751;
        st.m_08 = "Maybe in other version, sorry :-)";
        st.m_00 = 0;
        NET_SendUsageStatistics(m_55c, &st);
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *4");
        m_554 = 1;
        s.m_rc = m_2c4;
        m_260 = new c_GAM_w8360(&s);
        m_260->SetSlot3(0, m_8c);
        m_260->SetTextW(WTXT_Get(0x1914));
        m_260->SetHint(WTXT_Get(0x1924));
        s.m_18 = m_260;
        s.m_rc = m_2d4;
        m_264 = new c_GAM_w8114(&s);
        m_264->SetId(0);
        m_264->SetSlot2(1, 0);
        m_264->SetSlot3(0, m_90);
        m_264->SetText(WTXT_Get(0x1915));
        m_264->SetHint(WTXT_Get(0x1924));
        m_264->SetFlags(2);
        GAM_MMLog("this->pcP1CheckFilter = 0x%08x", m_264);
        s.m_18 = m_1f8;
        s.m_14 |= 0x800;
        s.m_rc = m_2e4;
        m_268 = new c_GAM_w80ac(&s);
        s.m_14 &= ~0x800;
        m_26c = new c_GAM_w80ac(&s);
        s.m_rc = m_314;
        m_278 = new c_GAM_w8360(&s);
        m_278->SetSlot3(0, m_90);
        m_278->Set30(0x30);
        s.m_rc = m_2f4;
        m_270 = new c_GAM_w8360(&s);
        m_270->SetTextW(WTXT_Get(0x191f));
        m_270->SetHint(WTXT_Get(0x192e));
        m_270->SetSlot3(0, m_90);
        s.m_18 = m_270;
        s.m_rc = m_304;
        m_274 = new c_GAM_w8198(&s);
        m_274->SetPassChar('*');
        s.m_18 = m_268;
        s.m_rc = m_324;
        m_27c = new c_GAM_w8360(&s);
        m_27c->SetSlot2(1, m_54);
        m_27c->SetHint(WTXT_Get(0x1925));
        s.m_rc.w = s.m_rc.x + 1;
        s.m_rc.x = 0;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_8c);
        w->SetTextW(WTXT_Get(0x1916));
        w->SetHint(WTXT_Get(0x1925));
        s.m_rc = m_334;
        m_280 = new c_GAM_w8334(&s);
        m_280->SetHint(WTXT_Get(0x1925));
        if (m_550 == 4) {
            s.m_rc = m_344;
            m_284 = new c_GAM_w8360(&s);
            m_284->SetSlot2(1, m_54);
            m_284->SetHint(WTXT_Get(0x1926));
            s.m_rc.w = s.m_rc.x + 1;
            s.m_rc.x = 0;
            w = new c_GAM_w8360(&s);
            w->SetSlot3(0, m_8c);
            w->SetTextW(WTXT_Get(0x1917));
            w->SetHint(WTXT_Get(0x1926));
            s.m_rc = m_354;
            m_288 = new c_GAM_w8334(&s);
            m_288->SetHint(WTXT_Get(0x1926));
        }
        s.m_rc = m_364;
        m_28c = new c_GAM_w8140(&s);
        m_28c->SetHint(WTXT_Get(0x1927));
        s.m_rc.w = s.m_rc.x + 1;
        s.m_rc.x = 0;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_8c);
        w->SetTextW(WTXT_Get(0x1918));
        w->SetHint(WTXT_Get(0x1927));
        s.m_rc = m_374;
        m_290 = new c_GAM_w8140(&s);
        m_290->SetHint(WTXT_Get(0x1930));
        s.m_rc.w = s.m_rc.x + 1;
        s.m_rc.x = 0;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_8c);
        w->SetTextW(WTXT_Get(0x1922));
        w->SetHint(WTXT_Get(0x1930));
        s.m_rc = m_384;
        m_294 = new c_GAM_w8140(&s);
        m_294->SetHint(WTXT_Get(0x193a));
        s.m_rc.w = s.m_rc.x + 1;
        s.m_rc.x = 0;
        w = new c_GAM_w8360(&s);
        w->SetSlot3(0, m_8c);
        w->SetTextW(WTXT_Get(0x1939));
        w->SetHint(WTXT_Get(0x193a));
        s.m_rc = m_394;
        m_298 = new c_GAM_w80ac(&s);
        s.m_18 = m_298;
        s.m_rc = m_3a4;
        m_29c = new c_GAM_w8114(&s);
        m_29c->SetId(0);
        m_29c->SetSlot2(1, 0);
        m_29c->SetSlot3(0, m_90);
        m_29c->SetText(WTXT_Get(0x1919));
        m_29c->SetHint(WTXT_Get(0x1928));
        s.m_rc = m_3b4;
        m_2a0 = new c_GAM_w8114(&s);
        m_2a0->SetId(0);
        m_2a0->SetSlot2(1, 0);
        m_2a0->SetSlot3(0, m_90);
        m_2a0->SetText(WTXT_Get(0x191a));
        m_2a0->SetHint(WTXT_Get(0x1929));
        if (m_550 == 4) {
            s.m_rc = m_3c4;
            m_2a4 = new c_GAM_w8114(&s);
            m_2a4->SetId(0);
            m_2a4->SetSlot2(1, 0);
            m_2a4->SetSlot3(0, m_90);
            m_2a4->SetText(WTXT_Get(0x191b));
            m_2a4->SetHint(WTXT_Get(0x192a));
        }
        s.m_rc = m_3d4;
        m_2a8 = new c_GAM_w8114(&s);
        m_2a8->SetId(0);
        m_2a8->SetSlot2(1, 0);
        m_2a8->SetSlot3(0, m_90);
        m_2a8->SetText(WTXT_Get(0x191c));
        m_2a8->SetHint(WTXT_Get(0x192b));
        s.m_rc = m_3e4;
        m_2ac = new c_GAM_w8114(&s);
        m_2ac->SetId(0);
        m_2ac->SetSlot2(1, 0);
        m_2ac->SetSlot3(0, m_90);
        m_2ac->SetText(WTXT_Get(0x1921));
        m_2ac->SetHint(WTXT_Get(0x192f));
        s.m_rc = m_3f4;
        m_2b0 = new c_GAM_w8114(&s);
        m_2b0->SetId(0);
        m_2b0->SetSlot2(1, 0);
        m_2b0->SetSlot3(0, m_90);
        m_2b0->SetText(WTXT_Get(0x1923));
        m_2b0->SetHint(WTXT_Get(0x1931));
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *5");
    }
    if (n == m_520) {
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *100");
        if (m_100)
            m_100->ClrFlagBits(0x20);
        if (m_200) {
            m_200->SetFlagBits(0x20);
            GAM_MMLog("c_MM_ServerList2::iSwitchPage() *101");
            return;
        }
        s.m_rc = m_22c;
        s.m_14 |= 0x800;
        m_200 = new c_GAM_w80ac(&s);
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *102");
    }
    if (n == m_524) {
        s_GUI_colS col;
        RECT r;
        unsigned int cw[6];
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *200");
        if (m_100) {
            m_100->SetFlag20(1);
            m_100->SetTextW(WTXT_Get(0x1908));
            m_100->SetHint(WTXT_Get(0x1909));
        }
        if (m_fc)
            m_fc->SetFlag20(1);
        if (m_204) {
            m_204->SetFlagBits(0x20);
            SelectFav(m_564, m_568);
            GAM_MMLog("c_MM_ServerList2::iSwitchPage() *201");
            return;
        }
        s.m_14 |= 0x800;
        s.m_rc = m_23c;
        m_204 = new c_GAM_w80ac(&s);
        s.m_18 = m_204;
        s.m_14 &= ~0x800;
        s.m_rc = m_40c;
        m_404 = new c_GAM_w83b8(&s);
        m_404->SetStyle(0);
        cw[0] = m_548 * 2 + 6;
        GAM_ZeroMem(&r, sizeof r);
        m_94->CalcRectA("000.000.000.000:00000", &r, 1);
        cw[2] = r.right;
        m_94->CalcRect(WTXT_Get(0x1933), &r, 1);
        if (cw[2] < r.right + lh)
            cw[2] = r.right + lh;
        GAM_ZeroMem(&r, sizeof r);
        m_94->CalcRectA("00:00:0000", &r, 1);
        cw[4] = r.right + 4;
        m_94->CalcRect(WTXT_Get(0x1935), &r, 1);
        if (cw[4] < r.right + lh)
            cw[4] = r.right + lh;
        GAM_ZeroMem(&r, sizeof r);
        m_94->CalcRectA("000:00", &r, 1);
        cw[5] = r.right + 4;
        m_94->CalcRect(WTXT_Get(0x1936), &r, 1);
        if (cw[5] < r.right + lh)
            cw[5] = r.right + lh;
        unsigned int sum = cw[5] + cw[4] + cw[2] + cw[0];
        cw[3] = (m_40c.w - sum) / 3;
        m_94->CalcRect(WTXT_Get(0x1934), &r, 1);
        if (cw[3] < r.right + lh)
            cw[3] = r.right + lh;
        if (cw[3] > cw[4] * 3 / 2)
            cw[3] = cw[4] * 3 / 2;
        cw[1] = m_40c.w - cw[3] - sum - lh;
        GAM_ZeroMem(&col, sizeof col);
        m_404->SetColWidth(0, cw[0]);
        for (i = 1; i < 6; i++) {
            col.m_00 = cw[i];
            col.m_08 = WTXT_Get(i + 0x1931);
            m_404->AddCol(&col);
        }
        m_4f4 = 1;
        m_4f8 = 2;
        m_4fc = 3;
        m_500 = 4;
        m_504 = 5;
        s.m_rc.x = 0;
        s.m_rc.w = cw[3];
        s.m_rc.y = 0;
        s.m_rc.h = lh;
        s.m_18 = m_404;
        m_408 = new c_GAM_w8198(&s);
        m_408->SetPassChar('*');
        m_408->ClrFlagBits(0x20);
        s_GAM_cellT c;
        unsigned int num;
        void *key;
        s_GAM_fav *f;
        if (!GAM_HashCount(m_57c, &num) && num) {
            GAM_ZeroMem(&c, sizeof c);
            for (i = 0; i < num; i++) {
                if (!GAM_HashAt(m_57c, i, &key, &f)) {
                    c.m_04 = (int)f;
                    c.m_08 = g_1021e8fc;
                    int row = m_404->AddRow(&c);
                    m_404->AddIcon(row, 0, m_544);
                    m_404->AddIcon(row, 0, m_544);
                    SetFavRow(row, f, f->m_28);
                    GAM_HashUnlock(m_57c, key);
                }
            }
        }
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *202");
    }
    if (n == m_51c) {
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *300");
        if (m_1fc) {
            m_1fc->SetFlagBits(0x20);
            return;
        }
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *301");
    }
    if (n == m_528) {
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *400");
        if (m_100)
            m_100->SetFlag20(0);
        if (m_208) {
            m_208->SetFlagBits(0x20);
            GAM_MMLog("c_MM_ServerList2::iSwitchPage() *401");
            return;
        }
        c_GAM_font2 *font;
        s_GAM_box t;
        s.m_rc = m_24c;
        m_208 = new c_GAM_w80ac(&s);
        m_208->GetRes(0, (c_GAM_ref8 **)&font);
        GAM_ZeroMem(&t, sizeof t);
        t.w = m_24c.w;
        t.h = font->TextHeight(m_510, t.w - 6) + 4;
        if (t.h > m_24c.h) {
            t = m_24c;
            t.w -= lh;
            t.h = font->TextHeight(m_510, t.w - 6) + 4;
        }
        c_GAM_bitmap *b = new c_GAM_bitmap(t.w, t.h);
        b->Set14(m_54);
        b->ClearRc(0, 0, t.w, t.h);
        t.x = 3;
        t.y = 2;
        t.w -= 3;
        font->Draw(b, m_70, m_510, (RECT *)&t);
        s_GUI_bmpSet set;
        GAM_ZeroMem(&set, sizeof set);
        set.m_00 = m_54;
        set.m_08 = 0x10;
        set.m_04 = b;
        m_208->SetBitmap(&set);
        b->Release();
        font->Release();
        GAM_MMLog("c_MM_ServerList2::iSwitchPage() *401");
    }
    GAM_MMLog("c_MM_ServerList2::iSwitchPage() ##");
}
