// Swarm 55: player list constructor (vtable 101e8748).
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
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
    int _70[7];
    int m_8c;                       // +0x8c
    int m_90;                       // +0x90
    int _94[23];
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
    void SetVisRows(unsigned int n);                // 0x1000b1f0
    unsigned int AddItemA(int a);                   // 0x1000b260
    int Func_1000b3e0(int a, int b);                // 0x1000b3e0
    class c_GAM_inner *GetMode();                   // 0x1000a740

    int _f0[8];
};

class c_GAM_inner {
public:
    int SwapF0(int v);                              // 0x1000dc60
    int GetF0();                                    // 0x1000dc80
};

int GAM_100df570(int a, void *b, int msg);          // 0x100df570

class c_GAM_w81c4x : public c_GAM_w81c4 {
public:
    c_GAM_w81c4x(s_GAM_rcInit *p);                  // 0x1000d950
    void Set110(int v);                             // 0x1000ee40
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_pairI {
    int m_00, m_04;
};

class c_GAM_w8748 : public c_GAM_wnd {
public:
    c_GAM_w8748(s_GAM_rcInit *p, s_GAM_pairI *a);
    virtual ~c_GAM_w8748();
    void Layout();                                  // 0x100dfe10
    void Func_100e0660();                           // 0x100e0660
    void Switch(int on);                            // 0x100e0c80

    c_GAM_w81c4x *m_f0;             // +0xf0
    c_GAM_w80ac *m_f4;
    c_GAM_w8360 *m_f8;
    c_GAM_w80ac *m_fc;
    c_GAM_w81c4x *m_100;
    c_GAM_w8360 *m_104;
    c_GAM_w80e8 *m_108;
    c_GAM_w80e8 *m_10c;
    c_GAM_w8140 *m_110[5];          // +0x110
    c_GAM_w8140 *m_124[5];          // +0x124
    c_GAM_w8360 *m_138[5];          // +0x138
    s_GAM_box m_14c, m_15c, m_16c, m_17c, m_18c, m_19c, m_1ac, m_1bc;   // +0x14c
    s_GAM_box m_1cc[5];             // +0x1cc
    s_GAM_box m_21c[5];             // +0x21c
    int m_26c;                      // +0x26c
    int _270;
    int m_274;                      // +0x274
    int m_278;
    int _27c[8];
    int m_29c, m_2a0, m_2a4, m_2a8; // +0x29c
};

// STUB: GAME 0x100df590 one store order
c_GAM_w8748::c_GAM_w8748(s_GAM_rcInit *p, s_GAM_pairI *a) : c_GAM_wnd(p)
{
    int line;
    ((c_GAM_styleR *)m_20)->GetMetric(0x16, &line);
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_274 = a->m_00;
    m_278 = a->m_04;
    m_29c = 0;
    m_2a0 = 0;
    m_2a4 = 0;
    m_2a8 = 0;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_18 = this;
    s.m_24 = this;
    s.m_20 = (void *)GAM_100df570;
    s.m_10 = 0;
    s.m_rc = m_14c;
    m_f0 = new c_GAM_w81c4x(&s);
    m_f0->SwapF0(0x80002);
    m_f0->Set110(line - 1);
    m_f0->Func_1000ee70((int)WTXT_Get(0x2102));
    m_f0->SetId(m_f0->Id() | 0x40000000);
    s.m_rc = m_15c;
    m_f4 = new c_GAM_w80ac(&s);
    s.m_rc = m_16c;
    m_f8 = new c_GAM_w8360(&s);
    m_f8->Set30(0x80000000);
    m_f8->SetSlot3(0, m_8c);
    unsigned int i;
    for (i = 0; i < 5; i++) {
        s.m_rc = m_21c[i];
        m_138[i] = new c_GAM_w8360(&s);
        m_138[i]->SetTextW(WTXT_Get(0x210c + i));
        m_138[i]->SetSlot3(0, m_90);
    }
    for (i = 0; i < 5; i++) {
        s.m_rc = m_1cc[i];
        m_110[i] = new c_GAM_w8140(&s);
        m_110[i]->SetCaption(WTXT_Get(0x210c + i));
        m_124[i] = new c_GAM_w8140(&s);
        m_124[i]->SetCaption(WTXT_Get(0x210c + i));
    }
    s.m_rc = m_17c;
    m_fc = new c_GAM_w80ac(&s);
    s.m_18 = m_fc;
    s.m_rc = m_18c;
    m_100 = new c_GAM_w81c4x(&s);
    m_100->SwapF0(0x80002);
    m_100->Set110(line - 1);
    m_100->Func_1000ee70((int)WTXT_Get(0x2103));
    m_100->SetId(m_100->Id() | 0x40000000);
    s.m_rc = m_19c;
    m_104 = new c_GAM_w8360(&s);
    m_104->SetTextW(WTXT_Get(0x2104));
    m_104->SetSlot3(0, m_90);
    s.m_rc = m_1ac;
    m_108 = new c_GAM_w80e8(&s);
    s.m_rc = m_1bc;
    m_10c = new c_GAM_w80e8(&s);
    m_10c->SetTextW(WTXT_Get(0x2105));
    Func_100e0660();
    Switch(m_26c);
}
