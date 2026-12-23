// Swarm 55: general options page constructor (vtable 101e8e74).
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void GetRange(int *a, int *b);                  // 0x10006500

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    void *m_18;                     // +0x18
    void *m_1c;
    void *m_20;
    void *m_24;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    virtual void SetCaption(const unsigned short *s);
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void SetId(int id);                             // 0x100019c0
    int Id();                                       // 0x100019e0
    void Set30(int v);                              // 0x100019f0
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    void SetHidden(int on);                         // 0x10002940
    void MarkDirty();                               // 0x10003170
    void Func_100028c0();                           // 0x100028c0
    int AddPair(int a, int b);                      // 0x10002750
    int SetSlot3(unsigned int i, int v);            // 0x10002b70

    int _04[5];
    int _18;
    c_GAM_ref8 *m_1c;               // +0x1c
    void *m_20;
    int _24;
    int m_28;                       // +0x28
    int _2c[9];
    int m_50;                       // +0x50
    int _54[6];
    int m_6c;                       // +0x6c
    int _70[32];
};

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);                   // 0x10015760
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170

    int _f0[9];
};

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0

    int _f0[22];
};

class c_GAM_w8198 : public c_GAM_wnd {
public:
    c_GAM_w8198(s_GAM_rcInit *p);                   // 0x1000c0b0
    int Resize(unsigned int n);                     // 0x1000c240
    int SetTextA(const char *s);                    // 0x1000c2e0
    void SetChar(char c);                           // 0x1000c4a0

    int _f0[15];
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SwapF0(int v);                              // 0x1000dc60
    int Select(unsigned int i, int on);             // 0x1000dca0
    unsigned int AddW(const unsigned short *a);     // 0x1000e610
    int Func_1000edb0(int i, int v);                // 0x1000edb0
    void Func_1000ee70(int a);                      // 0x1000ee70

    int _f0[16];
};

class c_GAM_w8140 : public c_GAM_wnd {
public:
    c_GAM_w8140(s_GAM_rcInit *p);                   // 0x1000aa10
    unsigned int AddItemB(int a);                   // 0x1000b300
    int Func_1000b3e0(int a, int b);                // 0x1000b3e0

    int _f0[8];
};

struct s_GAM_selSt {
    int m_0;
    int m_4;
    int *m_8;
};

struct s_GUI_gcell {
    void *m_0;
    int m_4;
};

class c_GAM_w816c : public c_GAM_wnd {
public:
    c_GAM_w816c(s_GAM_rcInit *p);                   // 0x1000b7d0
    int Init(int *cnt, s_GAM_selSt *s);             // 0x1000b940
    int AddRow(int *src);                           // 0x1000b9d0
    int SetCell(int row, unsigned int col, s_GUI_gcell *c);   // 0x1000bad0

    int _f0[10];
};

struct s_GAM_optItem {
    int m_text;
    unsigned int m_count;
    int m_first;
    int _0c[3];
};
extern s_GAM_optItem g_10208aa4[11];
extern int g_10208a20[];
extern HANDLE g_1077774c;
int GAM_OptDlgCb(void *ctl, void *d, int code, int v);   // 0x1010efe0

class c_GAM_w8e74 : public c_GAM_wnd {
public:
    c_GAM_w8e74(s_GAM_rcInit *p);
    virtual ~c_GAM_w8e74();
    void Layout();                                  // 0x1010f920
    void Reset(int def);                            // 0x1010f7d0

    int m_f0;                       // +0xf0
    void *m_f4;                     // +0xf4
    c_GAM_w80ac *m_f8;              // +0xf8
    c_GAM_w8360 *m_fc;              // +0xfc
    c_GAM_w8360 *m_100;             // +0x100
    c_GAM_w816c *m_104;             // +0x104
    int _108[2];
    c_GAM_w80e8 *m_110;             // +0x110
    c_GAM_w8360 **m_114;            // +0x114
    c_GAM_w8140 **m_118;            // +0x118
    s_GAM_box m_11c;                // +0x11c
    s_GAM_box m_12c;                // +0x12c
    s_GAM_box m_13c;                // +0x13c
    s_GAM_box m_14c;                // +0x14c
    int _15c[8];
    s_GAM_box m_17c;                // +0x17c
};

// STUB: GAME 0x1010f070 argument load order
c_GAM_w8e74::c_GAM_w8e74(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_f0 = 0xb;
    m_f4 = HeapAlloc(g_1077774c, 0, 0x2c);
    Layout();
    int font = *(int *)((char *)this + 0x90);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_20 = (void *)GAM_OptDlgCb;
    s.m_24 = this;
    s.m_rc = m_11c;
    m_f8 = new c_GAM_w80ac(&s);
    s.m_rc = m_12c;
    m_fc = new c_GAM_w8360(&s);
    m_fc->SetSlot3(0, -1);
    m_fc->SetTextW(WTXT_Get(0x1c88));
    s.m_rc = m_13c;
    m_100 = new c_GAM_w8360(&s);
    m_100->SetSlot3(0, font);
    int cnt;
    GAM_ZeroMem(&cnt, sizeof cnt);
    s_GAM_selSt sel;
    GAM_ZeroMem(&sel, sizeof sel);
    s.m_rc = m_14c;
    m_104 = new c_GAM_w816c(&s);
    int width[2];
    width[0] = m_14c.w / 2;
    width[1] = m_14c.w - width[0] + 1;
    sel.m_8 = width;
    cnt = 2;
    sel.m_0 = -1;
    sel.m_4 = -1;
    m_104->Init(&cnt, &sel);
    m_114 = (c_GAM_w8360 **)HeapAlloc(g_1077774c, 0, 0x2c);
    m_118 = (c_GAM_w8140 **)HeapAlloc(g_1077774c, 0, 0x2c);
    s.m_rc.x = 2000;
    s.m_rc.y = 2000;
    s.m_rc.w = width[0];
    ((c_GAM_styleR *)m_20)->GetMetric(0x16, &s.m_rc.h);
    s.m_18 = m_104;
    int row[3];
    GAM_ZeroMem(row, sizeof row);
    s_GUI_gcell cell;
    GAM_ZeroMem(&cell, sizeof cell);
    row[1] = s.m_rc.h;
    int i;
    int r = 0;
    for (i = 0; i < 11; i++) {
        if (!g_10208aa4[i].m_count)
            continue;
        row[0] = i;
        r = m_104->AddRow(row);
        m_114[i] = new c_GAM_w8360(&s);
        m_114[i]->SetTextW(WTXT_Get(g_10208aa4[i].m_text));
        m_114[i]->SetCaption(WTXT_Get(g_10208aa4[i].m_text + 1));
        m_114[i]->SetSlot2(1, *(int *)((char *)this + 0x54));
        cell.m_0 = m_114[i];
        cell.m_4 = i;
        m_104->SetCell(r, 0, &cell);
    }
    s.m_rc.w = width[1];
    int n = 0;
    for (i = 0; i < 11; i++) {
        if (!g_10208aa4[i].m_count) {
            m_118[i] = 0;
            continue;
        }
        c_GAM_w8140 *c = new c_GAM_w8140(&s);
        m_118[i] = c;
        c->SetCaption(WTXT_Get(g_10208aa4[i].m_text + 1));
        for (unsigned int k = 0; k < g_10208aa4[i].m_count; k++) {
            int idx = c->AddItemB((int)WTXT_Get(g_10208a20[g_10208aa4[i].m_first + k]));
            c->Func_1000b3e0(idx, k);
        }
        cell.m_0 = m_118[i];
        cell.m_4 = i;
        m_104->SetCell(n, 1, &cell);
        n++;
    }
    s.m_18 = m_f8;
    s.m_rc = m_17c;
    m_110 = new c_GAM_w80e8(&s);
    m_110->SetTextW(WTXT_Get(0x1c89));
    m_110->SetCaption(WTXT_Get(0x1c8a));
    Reset(0);
}
