// Swarm 55: load game dialog constructor (vtable 101e86f0).
#include <windows.h>

__declspec(dllimport) void SNDS_DoTick();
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

int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len);  // 0x100238a0
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
int GAM_100de1a0(int a, void *b, int c, int d, int e);   // 0x100de1a0
struct s_GAM_saveRec {
    int _00[10];
};
int GAM_PLAY_EnumSavedGames(s_GAM_saveRec *l, unsigned int *cnt, int ok);  // 0x100ce7c0
extern HANDLE g_1077774c;

struct s_GAM_pairI {
    int m_00, m_04;
};

class c_GAM_w86f0 : public c_GAM_wnd {
public:
    c_GAM_w86f0(s_GAM_rcInit *p, s_GAM_pairI *a);
    virtual ~c_GAM_w86f0();
    void Layout();                                  // 0x100ddfa0
    int FillSaves(int type, s_GAM_saveRec *r, unsigned int n);   // 0x100dd800
    int Select(unsigned int i);                     // 0x100dd920

    s_GAM_box m_f0, m_100, m_110, m_120, m_130, m_140, m_150, m_160;
    c_GAM_w81c4 *m_170;
    c_GAM_w81c4 *m_174;
    c_GAM_w80ac *m_178;
    c_GAM_w80ac *m_17c;
    c_GAM_w8360 *m_180;
    c_GAM_w80e8 *m_184;
    int m_188;
    c_GAM_w80e8 *m_18c;
    int m_190;
    int m_194;
    s_GAM_saveRec *m_198;
    unsigned int m_19c;
    int m_1a0;
};

// STUB: GAME 0x100dd1b0 register choice
c_GAM_w86f0::c_GAM_w86f0(s_GAM_rcInit *p, s_GAM_pairI *a) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    m_190 = a->m_00;
    m_194 = a->m_04;
    m_1a0 = 0;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_rc = m_110;
    s.m_10 = 0;
    s.m_18 = this;
    m_180 = new c_GAM_w8360(&s);
    m_180->SetSlot3(0, m_6c);
    m_180->Set30(0x80000000);
    s.m_rc = m_f0;
    m_170 = new c_GAM_w81c4(&s);
    m_170->SwapF0(0x180003);
    m_170->Func_1000ee70((int)WTXT_Get(0x20d3));
    m_170->SetId(m_170->Id() | 0x40000000);
    m_170->AddPair((int)GAM_100de1a0, (int)this);
    s.m_rc = m_120;
    m_17c = new c_GAM_w80ac(&s);
    s.m_rc = m_130;
    m_184 = new c_GAM_w80e8(&s);
    m_184->SetTextW(WTXT_Get(0x20d1));
    m_184->AddPair((int)GAM_100de1a0, (int)this);
    s.m_rc = m_160;
    m_174 = new c_GAM_w81c4(&s);
    m_174->SwapF0(0x80002);
    m_174->Func_1000ee70((int)WTXT_Get(0x20d5));
    m_174->SetId(m_174->Id() | 0x40000000);
    m_174->AddPair((int)GAM_100de1a0, (int)this);
    int n = m_174->AddW(WTXT_Get(0x20d6));
    m_174->Func_1000edb0(n, 0);
    n = m_174->AddW(WTXT_Get(0x20d7));
    m_174->Func_1000edb0(n, 1);
    DWORD type = 0;
    char path[260];
    GAM_GetRegistryPath(path, "SingleGame");
    HKEY k = GAM_RegOpen(path);
    if (k) {
        GAM_RegQuery(k, "SaveType", (BYTE *)&type, 4);
        if (type > 1)
            type = 0;
        GAM_RegClose(k);
    }
    m_174->Select(type, 1);
    s.m_rc = m_150;
    m_18c = new c_GAM_w80e8(&s);
    m_18c->SetTextW(WTXT_Get(0x20d2));
    m_18c->AddPair((int)GAM_100de1a0, (int)this);
    s.m_rc = m_100;
    m_178 = new c_GAM_w80ac(&s);
    s_GUI_bmpSet t;
    t.m_00 = m_50;
    t.m_04 = 0;
    t.m_08 = 4;
    m_178->SetBitmap(&t);
    SNDS_DoTick();
    unsigned int cnt = 0;
    GAM_PLAY_EnumSavedGames(0, &cnt, 0);
    m_198 = (s_GAM_saveRec *)HeapAlloc(g_1077774c, 0, cnt * sizeof(s_GAM_saveRec));
    GAM_PLAY_EnumSavedGames(m_198, &cnt, 0);
    m_19c = cnt;
    if (FillSaves(type == 0, m_198, cnt)) {
        Select(0);
    } else {
        m_18c->SetFlagBits(0x40);
        m_184->SetFlagBits(0x40);
    }
    MarkDirty();
}
