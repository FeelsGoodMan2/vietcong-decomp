// Swarm 55: server creation dialog constructor (vtable 101e891c).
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

    int _04[4];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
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

int GAM_100fd350(int a, void *b, int msg);          // 0x100fd350
int GAM_10023b80(int a, int b, int c, int d);       // 0x10023b80
int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_MutexRead(void *m, int *out);               // 0x10023be0
void *GAM_LoadTx3Dir(char *dir);                    // 0x100ed120
extern void *g_1071cba4;

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01(const unsigned short *s);          // 0x10003d00
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70

    unsigned short *m_00;
    int m_04;
};

struct s_GUI_colS {
    int m_0;
    int m_4;
    c_GAM_flag01 m_8;
    int m_10;
};

class c_GAM_w83b8 : public c_GAM_wnd {
public:
    c_GAM_w83b8(s_GAM_rcInit *p);                   // 0x100164b0
    int AddCol(s_GUI_colS *c);                      // 0x10017910
    int SwapA(unsigned int i, int v);               // 0x10017a70
    int SetColName(unsigned int col, const c_GAM_flag01 &s);  // 0x10017aa0
    int Get118();                                   // 0x10017ed0

    int _f0[25];
};

class c_GAM_w8334 : public c_GAM_wnd {
public:
    c_GAM_w8334(s_GAM_rcInit *p);                   // 0x10014ed0

    int _f0[16];
};

class c_GAM_w891c : public c_GAM_wnd {
public:
    c_GAM_w891c(s_GAM_rcInit *p);
    virtual ~c_GAM_w891c();
    void Layout();                                  // 0x100fe590
    void Load();                                    // 0x100ff700

    c_GAM_w80e8 *m_f0;              // +0xf0
    c_GAM_w80e8 *m_f4;
    c_GAM_w80e8 *m_f8;
    c_GAM_w83b8 *m_fc;              // +0xfc
    c_GAM_w80ac *m_100;             // +0x100
    s_GAM_box m_104, m_114, m_124, m_134, m_144;    // +0x104
    int m_154;                      // +0x154
    int m_158[3];                   // +0x158
    int m_164;                      // +0x164
    void *m_168;                    // +0x168
    c_GAM_w8140 *m_16c;             // +0x16c
    c_GAM_w8140 *m_170;
    c_GAM_w8140 *m_174;
    c_GAM_w8334 *m_178;
    c_GAM_w8360 *m_17c;             // +0x17c
    unsigned int m_180;             // +0x180
    int m_184;
    int m_188;
};

// STUB: GAME 0x100fd370 frame layout
c_GAM_w891c::c_GAM_w891c(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    s_GUI_colS col;
    m_28 |= 0x800;
    m_184 = 1;
    m_188 = 0;
    m_164 = 0;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = p->m_1c;
    s.m_rc = m_134;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_20 = (void *)GAM_100fd350;
    s.m_24 = this;
    m_fc = new c_GAM_w83b8(&s);
    c_GAM_flag01 *name = new c_GAM_flag01(WTXT_Get(0x17e8));
    m_fc->SwapA(0, m_154);
    m_fc->SetColName(0, *name);
    if (name)
        delete name;
    int i;
    for (i = 1; i < 4; i++) {
        col.m_8 = WTXT_Get(0x17e8 + i);
        col.m_0 = m_158[i - 1];
        m_fc->AddCol(&col);
    }
    s.m_rc = m_144;
    m_100 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet t;
    GAM_ZeroMem(&t, sizeof t);
    t.m_00 = m_50;
    m_100->SetBitmap(&t);
    s.m_rc = m_104;
    m_f0 = new c_GAM_w80e8(&s);
    m_f0->SetTextW(WTXT_Get(0x17f2));
    m_f0->SetCaption(WTXT_Get(0x17fc));
    s.m_rc = m_114;
    m_f4 = new c_GAM_w80e8(&s);
    m_f4->SetTextW(WTXT_Get(0x17f3));
    m_f4->SetCaption(WTXT_Get(0x17fd));
    s.m_rc = m_124;
    m_f8 = new c_GAM_w80e8(&s);
    m_f8->SetTextW(WTXT_Get(0x17f4));
    m_f8->SetCaption(WTXT_Get(0x17fe));
    m_164 = 0;
    if (!g_1071cba4)
        m_168 = g_1071cba4 = GAM_LoadTx3Dir("Ini\\Multiplayer\\Maps");
    else
        m_168 = g_1071cba4;
    s.m_rc.x = m_14;
    s.m_rc.y = m_18;
    s.m_rc.w = 0x1e;
    s.m_rc.h = 10;
    s.m_18 = m_fc;
    m_16c = new c_GAM_w8140(&s);
    m_16c->SetVisRows(m_180);
    int f = m_16c->GetMode()->GetF0() | 0x10000;
    m_16c->GetMode()->SwapF0(f);
    m_170 = new c_GAM_w8140(&s);
    f = m_170->GetMode()->GetF0() | 0x10000;
    m_170->GetMode()->SwapF0(f);
    m_174 = new c_GAM_w8140(&s);
    m_17c = new c_GAM_w8360(&s);
    m_17c->SetSlot2(1, *(int *)((char *)this + 0x54));
    m_178 = new c_GAM_w8334(&s);
    int cnt;
    if (!GAM_MutexRead(m_168, &cnt) && cnt) {
        for (unsigned int j = 0; j < (unsigned int)cnt; j++) {
            int key;
            char **val;
            if (!GAM_10023b80((int)m_168, j, (int)&key, (int)&val)) {
                int idx = m_16c->AddItemA((int)*val);
                m_16c->Func_1000b3e0(idx, key);
                GAM_10023ba0((int)m_168, key);
            }
        }
    }
    Load();
    if ((unsigned int)m_fc->Get118() < 2) {
        m_f4->SetFlagBits(0x40);
        m_f8->SetFlagBits(0x40);
    }
}
