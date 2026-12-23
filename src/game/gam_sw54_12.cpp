// Swarm 54: menu sliding and the escape key.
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

    void SelectAll(int on)
    {
        for (unsigned int i = 0; i < m_10; i++)
            Select(i, on);
    }
    void HideAll()
    {
        for (unsigned int i = 0; i < m_10; i++) {
            if (i < m_10) {
                GetItem(i)->m_08->ClrFlagBits(0x20);
                GetItem(i)->m_08->ClrFlagBits(0x400);
            }
        }
    }
    void ShowAll()
    {
        for (unsigned int i = 0; i < m_10; i++) {
            if (i < m_10) {
                GetItem(i)->m_08->SetFlagBits(0x20);
                GetItem(i)->m_08->ClrFlagBits(0x400);
            }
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
int GAM_NewsProc(c_GAM_wnd *w, s_GAM_pageMan *m, int msg, int a, int b); // 0x100e80c0


struct s_GAM_ptrArrB {
    s_GAM_ptrArrB(unsigned int n)
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
        Resize(n, 0);
    }
    ~s_GAM_ptrArrB() { operator delete(m_00); }
    int Resize(unsigned int n, int keep);           // 0x10019990

    int *m_00;
    unsigned int m_04, m_08;
};

__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long k);
__declspec(dllimport) int SNDS_PlaySound(unsigned long pl, unsigned long id, void *pos, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
extern int g_1071d008;
extern unsigned long g_1071bb64;

// STUB: GAME 0x100e6e10 block order and register choice in the slide phases
void s_GAM_pageMan::Func_100e6e10(float dt)
{
    unsigned short name[260];
    s_GAM_ptrArrB arr(0x40);             // not used
    s_GAM_page pg;
    RECT r;
    int i;
    unsigned int k;
    s_GAM_treeItem *it;
    int step = (int)(m_c4 * dt);
    if (m_c8) {
        switch (m_d0) {
        case 2:                     // back
            switch (m_d4) {
            case 0:
                m_d4 = 1;
                m_6c = 0;
                m_78 = 0;
                m_7c = 0;
                break;
            case 1:
                m_60->GetSel(&i);
                it = m_60->Up();
                if (it && !m_78) {
                    m_60->m_00->GetRect(i, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                    it->m_08->Move(r.left - step, r.top);
                    it->m_08->MarkDirty();
                    if (r.left < -r.right)
                        m_78 = 1;
                }
                k = m_60->FindId(0x20010);
                it = m_60->Get(k);
                if (it) {
                    if (!m_7c) {
                        m_60->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                        it->m_08->Move(r.left + step, r.top);
                        it->m_08->MarkDirty();
                        if (r.left > m_a4)
                            m_7c = 1;
                    }
                } else
                    m_7c = 1;
                if (m_78 && m_7c)
                    m_d4 = 2;
                break;
            case 2:
                if (!m_6c) {
                    m_60->MoveAll(-0x8000, -step, m_b4, 1);
                    if (!m_60->GetRect(m_60->m_10 - 1, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top) || r.top < 0)
                        m_6c = 1;
                } else {
                    m_d8->GetSel(&i);
                    if (m_d8->Up())
                        PlaceItem(m_d8->m_00, i);
                    m_60->HideAll();
                    m_d8->ShowAll();
                    m_d8->GetSel(&i);
                    if (m_d8->Up())
                        m_d8->m_00->ShowItem(i);
                    Layout(m_d8, 0);
                    m_d8->MoveAll(0, m_a8 - m_a0, m_b4, 1);
                    m_d4 = 3;
                    m_74 = 0;
                    m_7c = 1;
                    it = m_d8->Get(m_d8->FindId(0x20010));
                    if (it)
                        it->m_08->Move(m_a4, m_c0);
                }
                break;
            case 3:
                if (!m_74) {
                    if (!m_d8->GetRect(0, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top) || r.top - step <= m_b0) {
                        m_d8->MoveAll(m_ac, m_b0, m_b4, 0);
                        m_74 = 1;
                        break;
                    }
                    m_d8->MoveAll(-0x8000, -step, m_b4, 1);
                }
                if (m_7c) {
                    k = m_d8->FindId(0x20010);
                    it = m_d8->Get(k);
                    if (it) {
                        m_d8->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                        r.left -= step;
                        if (r.left < m_ac) {
                            it->m_08->Move(m_ac, m_c0);
                            m_7c = 0;
                            break;
                        }
                        it->m_08->Move(r.left, m_c0);
                        it->m_08->MarkDirty();
                    } else
                        m_7c = 0;
                }
                if (m_74 && !m_7c) {
                    m_60 = m_d8;
                    m_c8 = 0;
                }
                break;
            }
            break;
        case 1:                     // into a submenu
            switch (m_d4) {
            case 0:
                m_d4 = 1;
                m_68 = 1;
                m_6c = 0;
                m_70 = 0;
                m_78 = 0;
                m_7c = 0;
                break;
            case 1:
                m_60->GetSel(&i);
                it = m_60->Up();
                if (it) {
                    m_60->m_00->GetRect(i, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                    if (r.left >= -r.right) {
                        it->m_08->Move(r.left - step, r.top);
                        it->m_08->MarkDirty();
                    } else
                        m_78 = 1;
                } else
                    m_78 = 1;
                k = m_60->FindId(0x20010);
                it = m_60->Get(k);
                if (it) {
                    m_60->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                    if (r.left <= m_a4) {
                        it->m_08->Move(r.left + step, r.top);
                        it->m_08->MarkDirty();
                    } else
                        m_7c = 1;
                } else
                    m_7c = 1;
                if (m_78 && m_7c)
                    m_d4 = 2;
                break;
            case 2:
                m_d8->GetSel(&i);
                if (m_d8->Up()) {
                    s_GAM_tree *p = m_d8->m_00;
                    if (!m_6c) {
                        r.bottom = 0;
                        r.top = 0;
                        for (k = 0; k < i; k++) {
                            p->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                            it = p->Get(k);
                            it->m_08->Move(r.left, r.top - step);
                            it->m_08->MarkDirty();
                        }
                        if (r.bottom + r.top <= 0)
                            m_6c = 1;
                    }
                    p->GetRect(i, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                    r.top -= step;
                    if (r.top >= m_a0 && m_68) {
                        it = p->Get(i);
                        it->m_08->Move(r.left, r.top);
                        it->m_08->MarkDirty();
                    } else if (m_68) {
                        PlaceItem(m_60, i);
                        m_68 = 0;
                    }
                    if (!m_70) {
                        k = i + 1;
                        if (k == p->m_10)
                            m_70 = 1;
                        else {
                            for (; k < p->m_10; k++) {
                                p->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                                it = p->Get(k);
                                it->m_08->Move(r.left, r.top + step);
                                it->m_08->MarkDirty();
                                if (k == i + 1 && r.top > m_a8)
                                    m_70 = 1;
                            }
                        }
                    }
                    if (!m_68 && m_6c && m_70) {
                        m_d4 = 3;
                        m_60->SelectAll(0);
                        m_d8->SelectAll(1);
                        m_d8->GetSel(&i);
                        if (m_d8->Up()) {
                            PlaceItem(m_d8->m_00, i);
                            m_d8->m_00->ShowItem(i);
                        }
                        Layout(m_d8, 0);
                        m_d8->MoveAll(m_ac, m_a8, m_b4, 0);
                        m_74 = 0;
                        m_7c = 1;
                        it = m_d8->Get(m_d8->FindId(0x20010));
                        if (it)
                            it->m_08->Move(m_a4, m_c0);
                    }
                }
                break;
            case 3:
                if (!m_74) {
                    if (!m_d8->GetRect(0, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top))
                        m_74 = 1;
                    if (r.top - step > m_b0)
                        m_d8->MoveAll(-0x8000, -step, m_b4, 1);
                    else {
                        m_d8->MoveAll(m_ac, m_b0, m_b4, 0);
                        m_74 = 1;
                    }
                }
                if (m_7c) {
                    k = m_d8->FindId(0x20010);
                    it = m_d8->Get(k);
                    if (it) {
                        m_d8->GetRect(k, (int *)&r.right, (int *)&r.bottom, (int *)&r.left, (int *)&r.top);
                        r.left -= step;
                        if (r.left < m_ac) {
                            it->m_08->Move(m_ac, m_c0);
                            m_7c = 0;
                            break;
                        }
                        it->m_08->Move(r.left, m_c0);
                        it->m_08->MarkDirty();
                    } else
                        m_7c = 0;
                }
                if (m_74 && !m_7c) {
                    m_d8->MoveAll(m_ac, m_b0, m_b4, 0);
                    m_60 = m_d8;
                    m_c8 = 0;
                }
                break;
            }
            break;
        case 0:                     // at once
            if (m_60) {
                m_60->SelectAll(0);
                m_60->GetSel(&i);
                it = m_60->Up();
                if (it) {
                    unsigned int n = 260;
                    it->m_08->GetTextW(name, &n);
                    r.left = 0;
                    r.top = 0;
                    m_10->CalcRect(name, &r, 0);
                    it->m_08->Size(r.right, r.bottom);
                    it->m_08->SetRes(m_10, 0);
                    it->m_08->SetRes(m_10, 4);
                    it->m_08->SetRes(m_10, 6);
                    it->m_08->SetRes(m_10, 7);
                    it->m_08->Move(m_ac, m_60->m_04 * (m_b4 + r.bottom) + m_b0);
                    it->m_08->ClrFlagBits(0x20);
                }
            }
            m_60 = m_d8;
            m_60->SelectAll(1);
            m_60->GetSel(&i);
            if (m_60->Up()) {
                PlaceItem(m_60->m_00, i);
                m_60->m_00->ShowItem(i);
            }
            Layout(m_60, 0);
            m_c8 = 0;
            break;
        }
    } else {
        GetPage(&pg);
        if (g_1071d008) {
            if (pg.m_00 == 2 && ((c_GAM_menuTop *)pg.m_04)->m_00 == 4 && (*m_00.m_04)->m_00) {
                ((c_GAM_menuTop *)pg.m_04)->m_24->Assign(*m_00.m_04, 1);
                (*m_00.m_04)->m_00 = 0;
                g_1071d008 = 0;
            }
        } else if (INP_GetKeyJustPressed(1)) {
            GetPage(&pg);
            switch (pg.m_00) {
            case 1: {
                unsigned int w = ((c_GAM_mpMenu *)pg.m_04)->Get34();
                if (w > 0 && w <= 2) {
                    ((c_GAM_mpMenu *)pg.m_04)->ActiveWindow(0);
                    return;
                }
                break;
            }
            case 7:
                ((c_GAM_wPage *)pg.m_04)->Back();
                return;
            }
            for (k = 0; k < m_60->m_10; k++) {
                int id = m_60->Get(k)->m_00;
                if (id == 0x20010 || id == 0x21f00) {
                    c_GAM_wnd *w = m_60->GetWnd(k);
                    if (w) {
                        GAM_NewsProc(w, this, 0x101, 0, 0);
                        s_GAM_snd5 snd;
                        snd.m_10 = snd.m_00 = snd.m_04 = snd.m_08 = snd.m_0c = 0;
                        GetSnd(2, &snd);
                        if (g_1071bb64 != -1)
                            SNDS_PlaySound(g_1071bb64, snd.m_10, 0, 0, 1, 0xffff, 0, 0);
                    }
                }
            }
        }
    }
}
