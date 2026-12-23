// Swarm 55: mod selection dialog setup.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_100f7650(int a, void *b, int msg);          // 0x100f7650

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

class c_GAM_styleP {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    void Set(int key, void *obj);                   // 0x10003640
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    virtual void SetCaption(const unsigned short *s);
    void SetTextW(const unsigned short *s);         // 0x10002c40

    int _04[5];
    int _18[2];
    c_GAM_styleP *m_20;             // +0x20
    int _24[10];
    int _4c;
    int m_50;                       // +0x50
    int _54[6];
    void *m_6c;                     // +0x6c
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

class c_GAM_w8140 : public c_GAM_wnd {
public:
    c_GAM_w8140(s_GAM_rcInit *p);                   // 0x1000aa10

    int _f0[8];
};

struct s_GAM_modIn {
    int m_0;
    int m_4;
    char *m_8;
    int m_0c;
    char *m_10;
};

class c_GAM_modDlg : public c_GAM_wnd {
public:
    void Init(s_GAM_modIn *in);
    void Func_100f7d60();                           // 0x100f7d60
    int Fill(char *sel);                            // 0x100f7c40
    void Func_100f7f30();                           // 0x100f7f30

    c_GAM_w8360 *m_f0;              // +0xf0
    c_GAM_w8360 *m_f4;              // +0xf4
    c_GAM_w80ac *m_f8;              // +0xf8
    c_GAM_w80ac *m_fc;              // +0xfc
    int m_100;
    c_GAM_w80ac *m_104;             // +0x104
    c_GAM_w8140 *m_108;             // +0x108
    c_GAM_w8140 *m_10c;             // +0x10c
    s_GAM_box m_110;                // +0x110
    s_GAM_box m_120;                // +0x120
    s_GAM_box m_130;                // +0x130
    s_GAM_box m_140;                // +0x140
    s_GAM_box m_150;                // +0x150
    s_GAM_box m_160;                // +0x160
    s_GAM_box m_170;                // +0x170
    s_GAM_box m_180;                // +0x180
    int m_190;
    int m_194;                      // +0x194
    int m_198;                      // +0x198
    float m_19c;                    // +0x19c
    int m_1a0;                      // +0x1a0
    int m_1a4;                      // +0x1a4
};

// STUB: GAME 0x100f7720 argument evaluation order around GetMetric/Set
void c_GAM_modDlg::Init(s_GAM_modIn *in)
{
    m_1a4 = in->m_0;
    if (!in->m_0)
        m_194 = 0;
    else
        m_194 = 1;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_10 = 0;
    s.m_18 = this;
    c_GAM_bitmap *bmp = new c_GAM_bitmap(in->m_8);
    int w, h;
    bmp->GetRange(&w, &h);
    if (w >= 1 && h >= 1)
        m_19c = (float)w / (float)h;
    else
        m_19c = 1.6f;
    m_198 = in->m_4;
    Func_100f7d60();
    int old0, old1;
    m_20->GetMetric(0, &old0);
    m_20->GetMetric(0x1b, &old1);
    m_20->Set(0, m_6c);
    m_20->Set(0x1b, (void *)5);
    s.m_rc = m_120;
    m_f0 = new c_GAM_w8360(&s);
    m_f0->SetTextW(WTXT_Get(0x17b3));
    s.m_rc = m_140;
    m_f4 = new c_GAM_w8360(&s);
    m_f4->SetTextW(WTXT_Get(0x17b7));
    m_20->Set(0, (void *)old0);
    m_20->Set(0x1b, (void *)old1);
    s_GUI_bmpSet t;
    GAM_ZeroMem(&t, sizeof t);
    t.m_00 = m_50;
    s.m_rc = m_110;
    t.m_04 = bmp;
    t.m_08 = 4;
    m_f8 = new c_GAM_w80ac(&s);
    m_f8->SetBitmap(&t);
    s.m_rc = m_160;
    m_fc = new c_GAM_w80ac(&s);
    s.m_rc = m_180;
    m_104 = new c_GAM_w80ac(&s);
    s.m_rc = m_130;
    s.m_24 = this;
    s.m_20 = (void *)GAM_100f7650;
    m_108 = new c_GAM_w8140(&s);
    m_108->SetCaption(WTXT_Get(0x17b4));
    s.m_rc = m_150;
    m_10c = new c_GAM_w8140(&s);
    m_10c->SetCaption(WTXT_Get(0x17b8));
    bmp->Release();
    Fill(in->m_10);
    m_1a0 = 1;
    Func_100f7f30();
}
