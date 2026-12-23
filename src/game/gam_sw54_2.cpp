// Swarm 54: server list messages, server creation window and key set window.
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

__declspec(dllimport) unsigned int NET_GetHostInfo_Int(void *list, void *host, char *key, int def, int *v);
__declspec(dllimport) unsigned int NET_GetHostInfo_String(void *list, void *host, char *key, char *def, char *out, unsigned long *len);
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_HashAdd(void *h, void *key, void *r, int t); // 0x10023af0
int GAM_HashFind(void *h, void *key, void *out);    // 0x10023b60
int GAM_HashAt(void *h, unsigned int i, void **key, void *out); // 0x10023b80
int GAM_HashUnlock(void *h, void *key);             // 0x10023ba0
int GAM_HashCount(void *h, unsigned int *out);      // 0x10023be0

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

class c_GAM_grid : public c_GAM_wnd {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cellT *out); // 0x10017ad0
    unsigned int Rows();                            // 0x10017ed0
};

class c_GAM_mpWnd {
public:
    int HostMsg(int msg, int b, int c, void *d);
    void Func_100f5860(int row, s_GAM_hostRec *p, s_GAM_hostRec *a); // 0x100f5860
    void Func_100f6380(s_GAM_hostRec *v);           // 0x100f6380
    s_GAM_hostRec *FindFav(const char *addr, int port)
    {
        unsigned int n;
        void *key;
        s_GAM_hostRec *f;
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
    int FindRow(s_GAM_hostRec *f)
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

    int _000[257];
    c_GAM_grid *m_404;              // +0x404
    int _408[49];
    unsigned int m_4cc;             // +0x4cc
    int _4d0[32];
    int m_550;                      // +0x550
    int _554[2];
    void *m_55c;                    // +0x55c
    int _560[3];
    void *m_56c;                    // +0x56c
    int _570[3];
    void *m_57c;                    // +0x57c
};

// STUB: GAME 0x100effd0 zero constant hoisted into edi in the row searches
int c_GAM_mpWnd::HostMsg(int msg, int b, int c, void *d)
{
    s_GAM_cellT t;
    s_GAM_hostRec *e;
    unsigned long len;
    int r;
    switch (msg) {
    case 1: {
        void *h = m_55c;
        char buf[200];
        len = 200;
        r = NET_GetHostInfo_String(h, d, "hostname", "??", buf, &len);
        if (r || !GAM_StrCmpI(buf, "??"))
            return 1;
        e = (s_GAM_hostRec *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_hostRec));
        GAM_ZeroMem(e, sizeof(s_GAM_hostRec));
        e->m_00 = d;
        e->m_44 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrToWcs(e->m_44, buf);
        e->m_48 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrUpr(buf);
        GAM_StrToWcs(e->m_48, buf);
        NET_GetHostInfo_Int(h, d, "hostport", 0x1531, &e->m_14);
        NET_GetHostInfo_Int(h, d, "gamever", 0, &e->m_20);
        NET_GetHostInfo_Int(h, d, "uver", 0x60, &e->m_2c);
        NET_GetHostInfo_Int(h, d, "hbver", 0, &e->m_24);
        NET_GetHostInfo_Int(h, d, "voice", 0, &e->m_28);
        len = 200;
        NET_GetHostInfo_String(h, d, "hideip", "0", buf, &len);
        if (buf[0] != '0')
            e->m_38 |= 8;
        len = 200;
        NET_GetHostInfo_String(h, d, "password", "0", buf, &len);
        if (buf[0] != '0')
            e->m_38 |= 1;
        len = 200;
        NET_GetHostInfo_String(h, d, "dedic", "0", buf, &len);
        if (buf[0] != '0')
            e->m_38 |= 4;
        len = 200;
        NET_GetHostInfo_String(h, d, "vietnam", "0", buf, &len);
        if (buf[0] != '0')
            e->m_38 |= 2;
        NET_GetHostInfo_Int(h, d, "numplayers", 0, &e->m_34);
        NET_GetHostInfo_Int(h, d, "maxplayers", 0, &e->m_30);
        len = 200;
        NET_GetHostInfo_String(h, d, "mapname", "??", buf, &len);
        e->m_4c = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrToWcs(e->m_4c, buf);
        e->m_50 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrUpr(buf);
        GAM_StrToWcs(e->m_50, buf);
        len = 200;
        NET_GetHostInfo_String(h, d, "gametype", "??", buf, &len);
        e->m_3c = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrToWcs(e->m_3c, buf);
        e->m_40 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(buf) * 2 + 2);
        GAM_StrUpr(buf);
        GAM_StrToWcs(e->m_40, buf);
        GAM_HashAdd(m_56c, d, e, -2);
        if (m_550 == 3)
            Func_100f6380(e);
        break;
    }
    case 10:
        r = GAM_HashFind(m_56c, d, &e);
        if (!r) {
            e->m_1c = c;
            GAM_HashUnlock(m_56c, d);
        }
        break;
    case 11:
        if (m_4cc <= 4) {
            r = GAM_HashFind(m_56c, d, &e);
            if (!r) {
                GAM_StrCpy(e->m_04, (char *)c);
                s_GAM_hostRec *fav = FindFav(e->m_04, e->m_14);
                if (fav)
                    e->m_38 |= 0x10;
                Func_100f6380(e);
                if (e->m_38 & 0x10)
                    Func_100f5860(FindRow(fav), fav, e);
                GAM_HashUnlock(m_56c, d);
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

struct s_GAM_entry {
    c_GAM_flag01 *m_00;
    int m_04;
    int m_08;
};

class c_GAM_w838c : public c_GAM_wnd {
public:
    c_GAM_w838c(s_GAM_rcInit *p);                   // 0x100159c0
    void SetStyle(unsigned char f);                 // 0x10015c20
    int AddEntry(int pos, const s_GAM_entry *src);  // 0x10015c80
    int Press(int a);                               // 0x100160d0

    int _f0[5];
};

class c_GAM_w8198 : public c_GAM_wnd {
public:
    c_GAM_w8198(s_GAM_rcInit *p);                   // 0x1000c0b0
    int SetMaxLen(unsigned int n);                  // 0x1000c240
    int SetTextA(const char *s);                    // 0x1000c2e0

    int _f0[15];
};

class c_GAM_w18c : public c_GAM_wnd {
public:
    c_GAM_w18c(s_GAM_rcInit *p);                    // 0x100fd370
    int _f0[39];
};

struct s_GAM_srvCfg {
    int _00[0x72];
};
extern s_GAM_srvCfg g_1071bd08;

class c_GAM_w410 : public c_GAM_wnd {
public:
    c_GAM_w410(s_GAM_rcInit *p, s_GAM_srvCfg *c, int lan); // 0x100f9ea0
    int _f0[200];
};

class c_GAM_w140 : public c_GAM_wnd {
public:
    c_GAM_w140(s_GAM_rcInit *p, s_GAM_srvCfg *c);   // 0x100ffc50
    int _f0[20];
};

int GAM_101007e0(int id, void *ctl, int msg, int a, int b); // 0x101007e0
extern int g_1071bac0;
extern char *g_1071cb9c;

class c_GAM_w8974 : public c_GAM_wnd {
public:
    c_GAM_w8974(s_GAM_rcInit *p, int kind);
    virtual ~c_GAM_w8974();
    void Layout();                                  // 0x10100fe0

    c_GAM_w838c *m_f0;              // +0xf0
    c_GAM_w8360 *m_f4;
    c_GAM_w80ac *m_f8;
    c_GAM_w8198 *m_fc;              // +0xfc
    c_GAM_w80ac *m_100, *m_104;     // +0x100
    c_GAM_w80e8 *m_108, *m_10c, *m_110; // +0x108
    s_GAM_box m_114, m_124, m_134, m_144, m_154, m_164, m_174, m_184, m_194, m_1a4; // +0x114
    c_GAM_w18c *m_1b4;              // +0x1b4
    int m_1b8;                      // +0x1b8
    int m_1bc;                      // +0x1bc
    c_GAM_w410 *m_1c0;              // +0x1c0
    c_GAM_w140 *m_1c4;              // +0x1c4
    int m_1c8, m_1cc;               // +0x1c8
    s_GAM_srvCfg m_1d0;             // +0x1d0
};

// FUNCTION: GAME 0x10100800
c_GAM_w8974::c_GAM_w8974(s_GAM_rcInit *p, int kind) : c_GAM_wnd(p)
{
    m_1b8 = kind;
    m_1c8 = 0;
    m_1bc = 0;
    m_1cc = 0;
    m_1d0 = g_1071bd08;
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = p->m_1c;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_20 = GAM_101007e0;
    s.m_24 = this;
    s.m_rc = m_114;
    m_f0 = new c_GAM_w838c(&s);
    m_f0->SetStyle(0x11);
    s_GAM_entry e;
    e.m_04 = g_1071bac0;
    e.m_08 = 1;
    e.m_00 = new c_GAM_flag01;
    unsigned int i;
    for (i = 0; i < 2; i++) {
        *e.m_00 = WTXT_Get(0x17d4 + i);
        m_f0->AddEntry(i, &e);
    }
    *e.m_00 = WTXT_Get(0x17d9);
    m_f0->AddEntry(i, &e);
    m_f0->Press(0);
    if (e.m_00)
        delete e.m_00;
    s.m_rc = m_124;
    m_f4 = new c_GAM_w8360(&s);
    m_f4->SetTextW(WTXT_Get(0x1791));
    m_f4->SetId(0x80000000);
    m_f4->SetSlot3(0, -1);
    s.m_rc = m_134;
    m_f8 = new c_GAM_w80ac(&s);
    m_f8->SetId(0x80000000);
    m_f8->Set30(0x80000000);
    m_f8->SetSlot3(0, -1);
    s_GUI_bmpSet set;
    set.m_00 = m_50;
    set.m_08 = 0;
    set.m_04 = 0;
    s.m_rc = m_164;
    m_104 = new c_GAM_w80ac(&s);
    m_104->SetBitmap(&set);
    s.m_rc = m_154;
    m_100 = new c_GAM_w80ac(&s);
    m_100->SetBitmap(&set);
    s.m_rc = m_144;
    m_fc = new c_GAM_w8198(&s);
    m_fc->SetMaxLen(0x21);
    m_fc->SetTextA(g_1071cb9c);
    m_fc->SetHint(WTXT_Get(0x17a5));
    s.m_18 = m_104;
    s.m_rc = m_174;
    m_108 = new c_GAM_w80e8(&s);
    m_108->SetTextW(WTXT_Get(0x178e));
    m_108->SetHint(WTXT_Get(0x17a2));
    if (!g_1071cb9c || !*g_1071cb9c)
        m_108->SetHidden(0);
    s.m_rc = m_194;
    m_10c = new c_GAM_w80e8(&s);
    if (kind == 0) {
        m_10c->SetTextW(WTXT_Get(0x1794));
        m_10c->SetHint(WTXT_Get(0x17a8));
        s.m_rc = m_184;
        m_110 = new c_GAM_w80e8(&s);
        m_110->SetTextW(WTXT_Get(0x1793));
        m_110->SetHint(WTXT_Get(0x17a7));
    } else {
        m_10c->SetTextW(WTXT_Get(0x178f));
        m_10c->SetHint(WTXT_Get(0x17a3));
        m_110 = 0;
    }
    s.m_18 = this;
    s.m_rc = m_1a4;
    s.m_14 = 0x800;
    s.m_24 = this;
    s.m_20 = GAM_101007e0;
    m_1b4 = new c_GAM_w18c(&s);
    s.m_24 = 0;
    s.m_20 = 0;
    m_1c0 = new c_GAM_w410(&s, &m_1d0, kind == 0);
    m_1c0->SetFlag20(0);
    m_1c4 = new c_GAM_w140(&s, &m_1d0);
    m_1c4->SetFlag20(0);
}

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SetStyle(int v);                            // 0x1000dc60
    void SetTitle(const unsigned short *s);         // 0x1000ee70

    int _f0[16];
};

int GAM_101061e0(int id, void *ctl, int msg, int a, int b); // 0x101061e0

class c_GAM_w8de0 : public c_GAM_wnd {
public:
    c_GAM_w8de0(s_GAM_rcInit *p, struct s_GAM_idList *ids);
    virtual ~c_GAM_w8de0();
    void Layout();                                  // 0x10105ed0
    void SetIds(s_GAM_idList *l);                   // 0x10106990

    s_GAM_idList *m_f0;             // +0xf0
    s_GAM_box m_f4, m_104, m_114, m_124, m_134, m_144; // +0xf4
    s_GAM_box m_154, m_164, m_174, m_184, m_194, m_1a4, m_1b4, m_1c4; // +0x154
    c_GAM_w81c4 *m_1d4, *m_1d8;     // +0x1d4
    c_GAM_w80e8 *m_1dc, *m_1e0, *m_1e4, *m_1e8, *m_1ec, *m_1f0, *m_1f4, *m_1f8; // +0x1dc
    c_GAM_w8360 *m_1fc;             // +0x1fc
    c_GAM_w80ac *m_200, *m_204, *m_208, *m_20c; // +0x200
};

// FUNCTION: GAME 0x101056e0
c_GAM_w8de0::c_GAM_w8de0(s_GAM_rcInit *p, s_GAM_idList *ids) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_f0 = ids;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_rc = *(s_GAM_box *)&m_0c;
    m_20c = new c_GAM_w80ac(&s);
    m_20c->SetSlot2(1, 0x7f000000);
    s.m_rc = m_f4;
    m_1fc = new c_GAM_w8360(&s);
    m_1fc->SetId(0x80000000);
    m_1fc->SetSlot3(0, -1);
    m_1fc->SetTextW(WTXT_Get(0x2120));
    s.m_rc = m_104;
    m_1d4 = new c_GAM_w81c4(&s);
    m_1d4->SetStyle(0x80002);
    m_1d4->SetId(m_1d4->Id() | 0x40000000);
    m_1d4->SetTitle(WTXT_Get(0x2121));
    m_1d4->AddPair(GAM_101061e0, this);
    s.m_rc = m_114;
    m_1d8 = new c_GAM_w81c4(&s);
    m_1d8->SetStyle(0x80002);
    m_1d8->SetId(m_1d8->Id() | 0x40000000);
    m_1d8->SetTitle(WTXT_Get(0x2122));
    m_1d8->AddPair(GAM_101061e0, this);
    s.m_rc = m_144;
    m_208 = new c_GAM_w80ac(&s);
    s.m_rc = m_134;
    m_204 = new c_GAM_w80ac(&s);
    s.m_rc = m_124;
    m_200 = new c_GAM_w80ac(&s);
    s.m_rc = m_154;
    m_1dc = new c_GAM_w80e8(&s);
    m_1dc->SetTextW(WTXT_Get(0x2123));
    m_1dc->AddPair(GAM_101061e0, this);
    s.m_rc = m_164;
    m_1e0 = new c_GAM_w80e8(&s);
    m_1e0->SetTextW(WTXT_Get(0x2124));
    m_1e0->AddPair(GAM_101061e0, this);
    s.m_rc = m_174;
    m_1e4 = new c_GAM_w80e8(&s);
    m_1e4->SetTextW(WTXT_Get(0x2125));
    m_1e4->AddPair(GAM_101061e0, this);
    s.m_rc = m_184;
    m_1e8 = new c_GAM_w80e8(&s);
    m_1e8->SetTextW(WTXT_Get(0x2126));
    m_1e8->AddPair(GAM_101061e0, this);
    s.m_rc = m_194;
    m_1ec = new c_GAM_w80e8(&s);
    m_1ec->SetTextW(WTXT_Get(0x2127));
    m_1ec->AddPair(GAM_101061e0, this);
    s.m_rc = m_1a4;
    m_1f0 = new c_GAM_w80e8(&s);
    m_1f0->SetTextW(WTXT_Get(0x2128));
    m_1f0->AddPair(GAM_101061e0, this);
    s.m_rc = m_1b4;
    m_1f4 = new c_GAM_w80e8(&s);
    m_1f4->SetTextW(WTXT_Get(0x2129));
    m_1f4->AddPair(GAM_101061e0, this);
    s.m_rc = m_1c4;
    m_1f8 = new c_GAM_w80e8(&s);
    m_1f8->SetTextW(WTXT_Get(0x212a));
    m_1f8->AddPair(GAM_101061e0, this);
    SetIds(m_f0);
}
