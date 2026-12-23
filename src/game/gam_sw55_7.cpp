// Swarm 55: add-on selection dialog (vtable 101e87d8).
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void SNDS_DoTick();
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
extern HANDLE g_1077774c;

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

struct s_GAM_drillInfo {
    int m_id;
    unsigned short *m_name;
    int m_text;
    char *m_thumb;
};

int GAM_GetProfiles(s_GAM_drillInfo *out, unsigned int *count, int *cur);  // 0x100cef90
int GAM_100e3c40(int a, void *w, int msg, int v);   // 0x100e3c40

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
    void MarkDirty();                               // 0x10003170
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void SetTextA(const char *s);                   // 0x10002ba0
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void SetId(int id);                             // 0x100019c0
    int Id();                                       // 0x100019e0
    void Set30(int v);                              // 0x100019f0
    int AddPair(int a, int b);                      // 0x10002750
    int SetSlot3(unsigned int i, int v);            // 0x10002b70

    int _04[5];
    int _18;
    c_GAM_ref8 *m_1c;               // +0x1c
    void *m_20;                     // +0x20
    int _24;
    int m_28;                       // +0x28
    int _2c[8];
    int m_4c;                       // +0x4c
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

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SwapF0(int v);                              // 0x1000dc60
    int Select(unsigned int i, int on);             // 0x1000dca0
    unsigned int AddW(const unsigned short *a);     // 0x1000e610
    int Func_1000edb0(int i, int v);                // 0x1000edb0
    void Func_1000ee50(const char *a);              // 0x1000ee50

    int _f0[16];
};

struct s_GAM_pairI {
    int m_00, m_04;
};

class c_GAM_w87d8 : public c_GAM_wnd {
public:
    c_GAM_w87d8(s_GAM_rcInit *p, s_GAM_pairI *a);
    virtual ~c_GAM_w87d8();
    void Func_100e3380();                           // 0x100e3380

    s_GAM_box m_f0;                 // +0xf0
    s_GAM_box m_100;                // +0x100
    s_GAM_box m_110;                // +0x110
    s_GAM_box m_120;                // +0x120
    s_GAM_box m_130;                // +0x130
    s_GAM_box m_140;                // +0x140
    c_GAM_w81c4 *m_150;             // +0x150
    c_GAM_w80ac *m_154;             // +0x154
    c_GAM_w80ac *m_158;             // +0x158
    c_GAM_w8360 *m_15c;             // +0x15c
    int m_160;
    c_GAM_w80e8 *m_164;             // +0x164
    int m_168;                      // +0x168
    int m_16c;
    int m_170;                      // +0x170
    s_GAM_drillInfo *m_174;         // +0x174
};

// STUB: GAME 0x100e3570 register choice
c_GAM_w87d8::c_GAM_w87d8(s_GAM_rcInit *p, s_GAM_pairI *a) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    unsigned int count = 0;
    int sel = 0;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_168 = a->m_00;
    m_16c = a->m_04;
    Func_100e3380();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_rc = m_110;
    s.m_10 = 0;
    s.m_18 = this;
    m_15c = new c_GAM_w8360(&s);
    m_15c->SetSlot3(0, m_6c);
    m_15c->Set30(0x80000000);
    s.m_rc = m_100;
    m_154 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet t;
    t.m_00 = m_50;
    t.m_04 = 0;
    t.m_08 = 4;
    m_154->SetBitmap(&t);
    s.m_rc = m_f0;
    m_150 = new c_GAM_w81c4(&s);
    m_150->SwapF0(0x80002);
    m_150->Func_1000ee50("Add-ons");
    m_150->SetId(m_150->Id() | 0x40000000);
    m_150->AddPair((int)GAM_100e3c40, (int)this);
    SNDS_DoTick();
    count = 0;
    GAM_GetProfiles(0, &count, &m_170);
    m_174 = (s_GAM_drillInfo *)HeapAlloc(g_1077774c, 0, count * 16);
    GAM_ZeroMem(m_174, count * 16);
    GAM_GetProfiles(m_174, &count, &m_170);
    for (unsigned int i = 0; i < count; i++) {
        if (m_174[i].m_id == m_170)
            sel = i;
        int n = m_150->AddW(m_174[i].m_name);
        m_150->Func_1000edb0(n, i);
    }
    if (count) {
        m_150->Select(sel, 1);
        m_15c->SetTextW(WTXT_Get(m_174[sel].m_text));
        c_GAM_bitmap *bmp = new c_GAM_bitmap(m_174[sel].m_thumb);
        if (bmp) {
            s_GUI_bmpSet t2;
            t2.m_00 = m_4c;
            t2.m_04 = bmp;
            t2.m_08 = 4;
            m_154->SetBitmap(&t2);
            bmp->Release();
        }
    }
    s.m_rc = m_120;
    m_158 = new c_GAM_w80ac(&s);
    s.m_rc = m_140;
    m_164 = new c_GAM_w80e8(&s);
    m_164->SetTextA("Activate");
    m_164->AddPair((int)GAM_100e3c40, (int)this);
    m_164->SetFlagBits(0x40);
    MarkDirty();
}
