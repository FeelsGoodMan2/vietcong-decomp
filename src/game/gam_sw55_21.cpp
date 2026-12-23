// Swarm 55: mod selection dialog constructor (vtable 101e88c4).
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_100f6cb0(int a, void *b, int msg, int v);   // 0x100f6cb0
int GAM_10023c90(int a, int b);                     // 0x10023c90
extern char g_1071c228[];
extern unsigned short g_1071c240[], g_1071c0f0[];
extern char g_1071c270[], g_1071c890[];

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

    int _f0[15];
};

struct s_GAM_modIn {
    int m_0;
    int m_4;
    char *m_8;
    void *m_0c;
    char *m_10;
};

class c_GAM_w8898 : public c_GAM_wnd {
public:
    c_GAM_w8898(s_GAM_rcInit *p) : c_GAM_wnd(p)
    {
        m_28 |= 0x800;
        if (m_1c) {
            m_1c->Release();
            m_1c = 0;
        }
        m_1b0 = GAM_10023c90(0, 0);
        m_1b4 = GAM_10023c90(0, 0);
        m_1a8 = 0;
        m_1ac = 0;
        m_190 = 1;
        m_1a0 = 0;
    }
    virtual ~c_GAM_w8898();
    void Init(s_GAM_modIn *in);                     // 0x100f7720

    int _f0[0x28];
    int m_190;                      // +0x190
    int _194[3];
    int m_1a0;                      // +0x1a0
    int _1a4;
    int m_1a8, m_1ac, m_1b0, m_1b4; // +0x1a8
};

class c_GAM_w88c4 : public c_GAM_wnd {
public:
    c_GAM_w88c4(s_GAM_rcInit *p);
    virtual ~c_GAM_w88c4();
    void Layout();                                  // 0x100f7250

    s_GAM_box m_f0;                 // +0xf0
    s_GAM_box m_100;                // +0x100
    s_GAM_box m_110;                // +0x110
    s_GAM_box m_120;                // +0x120
    s_GAM_box m_130;                // +0x130
    s_GAM_box m_140;                // +0x140
    s_GAM_box m_150;                // +0x150
    c_GAM_w8360 *m_160;             // +0x160
    c_GAM_w8198 *m_164;             // +0x164
    c_GAM_w80ac *m_168;             // +0x168
    c_GAM_w80e8 *m_16c;             // +0x16c
    c_GAM_w80e8 *m_170;             // +0x170
    c_GAM_w8898 *m_174;             // +0x174
    c_GAM_w8898 *m_178;             // +0x178
};

// FUNCTION: GAME 0x100f6cd0
c_GAM_w88c4::c_GAM_w88c4(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = p->m_1c;
    s.m_10 = 0;
    s.m_18 = this;
    Layout();
    s.m_rc = m_110;
    m_168 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet t;
    GAM_ZeroMem(&t, sizeof t);
    t.m_00 = m_50;
    m_168->SetBitmap(&t);
    s.m_rc = m_100;
    m_164 = new c_GAM_w8198(&s);
    m_164->SetTextA(g_1071c228);
    m_164->SetCaption(WTXT_Get(0x17b2));
    m_164->AddPair((int)GAM_100f6cb0, (int)this);
    m_164->Resize(0x15);
    s.m_rc = m_f0;
    m_160 = new c_GAM_w8360(&s);
    m_160->SetTextW(WTXT_Get(0x17b1));
    m_160->SetSlot3(0, m_6c);
    s.m_rc = m_140;
    m_174 = new c_GAM_w8898(&s);
    m_174->AddPair((int)GAM_100f6cb0, (int)this);
    s_GAM_modIn in;
    GAM_ZeroMem(&in, sizeof in);
    in.m_4 = 0;
    in.m_8 = "G\\Textures\\GUI\\US_Flag.tga";
    in.m_0 = 0;
    in.m_0c = g_1071c240;
    in.m_10 = g_1071c270;
    m_174->Init(&in);
    s.m_rc = m_150;
    m_178 = new c_GAM_w8898(&s);
    m_178->AddPair((int)GAM_100f6cb0, (int)this);
    in.m_4 = 1;
    in.m_8 = "G\\Textures\\GUI\\VC_Flag.tga";
    in.m_0 = 1;
    in.m_0c = g_1071c0f0;
    in.m_10 = g_1071c890;
    m_178->Init(&in);
    s.m_18 = m_168;
    s.m_rc = m_120;
    m_16c = new c_GAM_w80e8(&s);
    m_16c->SetTextW(WTXT_Get(0x17af));
    m_16c->SetCaption(WTXT_Get(0x17b0));
    m_16c->AddPair((int)GAM_100f6cb0, (int)this);
    s.m_rc = m_130;
    m_170 = new c_GAM_w80e8(&s);
    m_170->SetTextW(WTXT_Get(0x17ad));
    m_170->SetCaption(WTXT_Get(0x17ae));
    m_170->AddPair((int)GAM_100f6cb0, (int)this);
}
