// Swarm 54: menu commands: opening and closing the pages.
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

struct s_GAM_pair {
    int *m_00;
    struct s_GAM_keyMsg **m_04;
};

struct s_GAM_keyMsg {
    int m_00;
};

class c_GAM_wDd1b0 : public c_GAM_wnd {
public:
    c_GAM_wDd1b0(s_GAM_rcInit *p, s_GAM_pair *q);   // 0x100dd1b0
    int _f0[45];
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

class c_GAM_wPage : public c_GAM_wnd {
public:
    virtual void Back();                            // +0x18
};

class c_GAM_font2 : public c_GAM_ref8 {
public:
    int CalcRect(const unsigned short *s, RECT *r, int f); // 0x10007680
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
    unsigned int Get34();                           // 0x100ee9d0
    int _00[16];
};

class c_GAM_dlgCtl {
public:
    int Assign(s_GAM_keyMsg *m, int b);             // 0x10109270
};

class c_GAM_menuTop {
public:
    c_GAM_menuTop(s_GAM_dlgDef *d);                 // 0x10105260
    ~c_GAM_menuTop();                               // 0x101052b0
    int Open(int id);                               // 0x10105300
    int Func_101056c0();                            // 0x101056c0

    int m_00;                       // open page
    int _04[8];
    c_GAM_dlgCtl *m_24;             // +0x24
    int _28[4];
};

struct s_GAM_page {
    int m_00;                       // kind
    void *m_04;
};

struct s_GAM_snd5 {
    int m_00;                       // event
    int m_04, m_08, m_0c;
    int m_10;                       // sound
};

struct s_GAM_col {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
};

struct s_GAM_tree;

struct s_GAM_treeItem {
    int m_00;                       // id
    int _04;
    c_GAM_wnd *m_08;                // +0x08
    s_GAM_tree *m_0c;               // +0x0c submenu
};

struct s_GAM_tree {
    void Place(int i, int x, int y, void *font, void *col, int f); // 0x100ea6e0
    int MoveAll(int x, int y, int gap, int rel);    // 0x100ea8a0
    int Select(unsigned int idx, int on);           // 0x100ea9b0
    s_GAM_treeItem *GetItem(unsigned int i);        // 0x100eaa30

    s_GAM_treeItem *Get(unsigned int i)
    {
        if (i >= m_10)
            return 0;
        return m_08[i];
    }
    c_GAM_wnd *GetWnd(unsigned int i)
    {
        if (i >= m_10)
            return 0;
        return Get(i)->m_08;
    }
    int GetRect(unsigned int i, int *w, int *h, int *x, int *y)
    {
        if (i >= m_10)
            return 0;
        m_08[i]->m_08->GetSize(w, h);
        m_08[i]->m_08->GetPos(x, y);
        return 1;
    }
    int FindId(int id)
    {
        for (unsigned int i = 0; i < m_10; i++)
            if (m_08[i]->m_00 == id)
                return i;
        return -1;
    }
    int FindWnd(c_GAM_wnd *w)
    {
        for (unsigned int i = 0; i < m_10; i++)
            if (Get(i)->m_08 == w)
                return i;
        return -1;
    }
    void GetSel(int *i)
    {
        if (i)
            *i = m_04;
    }
    s_GAM_treeItem *Up()
    {
        if (!m_00)
            return 0;
        return m_00->Get(m_04);
    }
    void ShowItem(unsigned int i)
    {
        if (i < m_10) {
            Get(i)->m_08->SetFlagBits(0x20);
            Get(i)->m_08->ClrFlagBits(0x400);
        }
    }

    s_GAM_tree *m_00;               // the menu above
    int m_04;                       // its item that opens this one
    s_GAM_treeItem **m_08;
    int _0c;
    unsigned int m_10;
};

struct s_GAM_pageMan {
    void Func_100e6e10(float dt);
    int Layout(s_GAM_tree *l, int rec);             // 0x100e8f40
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
    void SetExit(int code) { *m_00.m_00 = code; }
    void GoTo(s_GAM_tree *t, int how)
    {
        m_c8 = 1;
        m_d8 = t;
        m_d0 = how;
        m_d4 = 0;
    }
    void GetSnd(int ev, s_GAM_snd5 *out)
    {
        if (out) {
            for (unsigned int i = 0; i < m_90; i++) {
                if (m_88[i].m_00 == ev) {
                    *out = m_88[i];
                    break;
                }
            }
        }
    }
    __forceinline void PlaceItem(s_GAM_tree *t, int i)
    {
        s_GAM_col c;
        c.m_00 = c.m_10 = c.m_0c = c.m_14 = c.m_08 = m_38;
        t->Place(i, m_9c, m_a0, m_14, &c, 7);
    }

    s_GAM_pair m_00;                // +0x00 exit code and key message
    c_GAM_styleR *m_08;             // +0x08
    c_GAM_wnd *m_0c;                // +0x0c
    c_GAM_font2 *m_10, *m_14;       // +0x10
    int _18[8];
    int m_38;                       // +0x38 colour
    int _3c[8];
    s_GAM_tree *m_5c;               // +0x5c
    s_GAM_tree *m_60;               // +0x60 menu on screen
    unsigned int m_64;              // +0x64 id of the open page
    int m_68, m_6c, m_70, m_74, m_78, m_7c; // +0x68 parts of the slide that are done
    int m_80;                       // +0x80
    int _84;
    s_GAM_snd5 *m_88;               // +0x88
    int _8c;
    unsigned int m_90;              // +0x90
    s_GAM_page m_94;                // +0x94
    int m_9c, m_a0, m_a4, m_a8, m_ac, m_b0, m_b4; // +0x9c
    int _b8[2];
    int m_c0;                       // +0xc0
    int m_c4;                       // +0xc4 speed
    int m_c8;                       // +0xc8 slide is on
    int _cc;
    int m_d0, m_d4;                 // +0xd0 kind and phase of the slide
    s_GAM_tree *m_d8;               // +0xd8 next menu
};

extern int g_1071baa0, g_1071bad8, g_1071bb54, g_1071bb90, g_1071bb30, g_1071bac4;
int GAM_NewsProc(c_GAM_wnd *w, s_GAM_pageMan *m, int msg, int a, int b);

// STUB: GAME 0x100e80c0 compiler joins the page setup tails at another point
int GAM_NewsProc(c_GAM_wnd *w, s_GAM_pageMan *m, int msg, int a, int b)
{
    s_GAM_page pg;
    s_GAM_pair q;
    s_GAM_box rc;
    s_GAM_rcInit s;
    s_GAM_dlgDef d;
    c_GAM_styleR *style;
    c_GAM_wnd *parent;
    switch (msg) {
    case 0x101: {
        int k = m->m_60->FindWnd(w);
        if (k == -1)
            break;
        unsigned int id = m->m_60->Get(k)->m_00;
        switch (id) {
        case 0x20003:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 3:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 4:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            }
            break;
        case 0x20031:
            m->SetExit(0x28);
            break;
        case 0x20006:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 4:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 3:
                return 0;
            }
            m->GetWnds(&style, &parent);
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.w = g_1071bb54;
            s.m_rc.h = g_1071baa0;
            s.m_10 = 0;
            s.m_1c = style;
            s.m_18 = parent;
            q = m->m_00;
            pg.m_04 = new c_GAM_wDd1b0(&s, &q);
            pg.m_00 = 3;
            m->SetPage(&pg);
            m->m_64 = id;
            break;
        case 0x20005:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 3:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 4:
                return 0;
            }
            m->GetWnds(&style, &parent);
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.w = g_1071bb54;
            s.m_rc.h = g_1071baa0;
            s.m_10 = 0;
            s.m_1c = style;
            s.m_18 = parent;
            q = m->m_00;
            pg.m_04 = new c_GAM_wDe1c0(&s, &q);
            pg.m_00 = 4;
            m->SetPage(&pg);
            m->m_64 = id;
            break;
        case 0x20030:
            m->SetExit(0x29);
            break;
        case 0x2000b:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 3:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 4:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                return 1;
            }
            m->GetWnds(&style, &parent);
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.w = g_1071bb54;
            s.m_rc.h = g_1071baa0;
            s.m_10 = 0;
            s.m_1c = style;
            s.m_18 = parent;
            q = m->m_00;
            pg.m_04 = new c_GAM_wDf590(&s, &q);
            pg.m_00 = 6;
            m->SetPage(&pg);
            m->m_64 = id;
            break;
        case 0x2000c:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 3:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 4:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                return 1;
            }
            m->GetWnds(&style, &parent);
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.w = g_1071bb54;
            s.m_rc.h = g_1071baa0;
            s.m_10 = 0;
            s.m_1c = style;
            s.m_18 = parent;
            q = m->m_00;
            pg.m_04 = new c_GAM_wE0f40(&s, &q);
            pg.m_00 = 7;
            m->SetPage(&pg);
            m->m_64 = id;
            break;
        case 0x20004:
            m->GetPage(&pg);
            switch (pg.m_00) {
            case 3:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 4:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 6:
                ((c_GAM_wnd *)pg.m_04)->Release();
                m->SetPage(0);
                break;
            case 5:
                return 0;
            }
            m->GetWnds(&style, &parent);
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.w = g_1071bb54;
            s.m_rc.h = g_1071baa0;
            s.m_10 = 0;
            s.m_1c = style;
            s.m_18 = parent;
            q = m->m_00;
            pg.m_04 = new c_GAM_wE2c70(&s, &q);
            pg.m_00 = 5;
            m->SetPage(&pg);
            m->m_64 = id;
            break;
        case 0x20007: {
            m->GetPage(&pg);
            if (pg.m_00 == 1)
                Sleep(0);
            m->GetWnds(&style, &parent);
            rc.x = g_1071bb90;
            rc.y = g_1071bad8;
            rc.w = g_1071bb54;
            rc.h = g_1071baa0;
            d.m_00 = m->m_00;
            d.m_08 = style;
            d.m_0c = parent;
            d.m_14 = m->m_80;
            d.m_10 = &rc;
            d.m_18 = m;
            c_GAM_mpMenu *mp = new c_GAM_mpMenu(&d);
            if (!mp)
                Sleep(0);
            pg.m_00 = 1;
            pg.m_04 = mp;
            m->SetPage(&pg);
            m->m_64 = 0x20007;
            break;
        }
        case 0x20020:
            m->GetPage(&pg);
            if (pg.m_00 == 1)
                ((c_GAM_mpMenu *)pg.m_04)->ActiveWindow(1);
            break;
        case 0x20021:
            m->GetPage(&pg);
            if (pg.m_00 == 1)
                ((c_GAM_mpMenu *)pg.m_04)->ActiveWindow(2);
            break;
        case 0x20022:
            m->GetPage(&pg);
            if (pg.m_00 == 1)
                ((c_GAM_mpMenu *)pg.m_04)->ActiveWindow(4);
            break;
        case 0x20023:
            m->GetPage(&pg);
            if (pg.m_00 == 1)
                ((c_GAM_mpMenu *)pg.m_04)->ActiveWindow(3);
            break;
        case 0x20025:
            m->GetPage(&pg);
            if (pg.m_00 != 2) {
                m->GetWnds(&style, &parent);
                float sx = g_1071bb30 * 0.00125f;
                float sy = g_1071bac4 * 0.0016666667f;
                rc.x = (int)(sx * 330.0f);
                rc.y = (int)(sy * 15.0f);
                rc.w = (int)(sx * 790.0f);
                rc.h = (int)(sy * 300.0f);
                d.m_00 = m->m_00;
                d.m_14 = m->m_80;
                d.m_08 = style;
                d.m_0c = parent;
                d.m_10 = &rc;
                pg.m_04 = new c_GAM_menuTop(&d);
                pg.m_00 = 2;
                m->SetPage(&pg);
                m->m_64 = 0x20025;
            }
            break;
        case 0x20026:
            m->GetPage(&pg);
            ((c_GAM_menuTop *)pg.m_04)->Open(1);
            break;
        case 0x20027:
            m->GetPage(&pg);
            ((c_GAM_menuTop *)pg.m_04)->Open(2);
            break;
        case 0x20028:
            m->GetPage(&pg);
            ((c_GAM_menuTop *)pg.m_04)->Open(3);
            break;
        case 0x20029:
            m->GetPage(&pg);
            ((c_GAM_menuTop *)pg.m_04)->Open(4);
            break;
        case 0x20008:
            m->GetPage(&pg);
            ((c_GAM_menuTop *)pg.m_04)->Open(5);
            break;
        case 0x2000e:
            m->SetExit(0x18);
            break;
        case 0x2000f:
            if (m->m_60->m_00)
                m->GoTo(m->m_60->m_00, 2);
            break;
        case 0x20010:
            if (m->m_60->m_00) {
                switch (m->m_64) {
                case 0x20006:
                    m->GetPage(&pg);
                    if (pg.m_00 == 3)
                        ((c_GAM_wnd *)pg.m_04)->Release();
                    m->SetPage(0);
                    break;
                case 0x20005:
                    m->GetPage(&pg);
                    if (pg.m_00 == 4)
                        ((c_GAM_wnd *)pg.m_04)->Release();
                    m->SetPage(0);
                    break;
                case 0x20004:
                    m->GetPage(&pg);
                    if (pg.m_00 == 5)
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
                case 0xffff0001:
                    m->GetPage(&pg);
                    if (pg.m_00 == 0xffff0001)
                        delete (c_GAM_wnd *)pg.m_04;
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
                case 0x2000b:
                    m->GetPage(&pg);
                    if (pg.m_00 == 6)
                        ((c_GAM_wnd *)pg.m_04)->Release();
                    m->SetPage(0);
                    break;
                }
                m->m_64 = m->m_60->Up()->m_00;
                m->GoTo(m->m_60->m_00, 2);
            }
            break;
        case 0x21f00:
            m->SetExit(0x3);
            break;
        case 0x2ff00:
            m->SetExit(0x24);
            break;
        case 0x2ff01:
            m->SetExit(0x25);
            break;
        case 0x2ff02:
            m->SetExit(0x26);
            break;
        case 0x2ff03:
            m->SetExit(0x27);
            break;
        }
        s_GAM_tree *sub = m->m_60->Get(k)->m_0c;
        if (sub) {
            m->m_64 = id;
            m->GoTo(sub, 1);
        }
        break;
    }
    case 10:
        m->m_60->FindWnd(w);
        break;
    case 9:
        m->m_60->FindWnd(w);
        break;
    }
    return 0;
}
