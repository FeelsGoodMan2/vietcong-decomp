// Swarm 55: multiplayer direct join page constructor (vtable 101e89a0).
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
    int _90[24];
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

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out);   // 0x10023710
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len);  // 0x100238a0
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
int GAM_10102e80(int a, void *b, int msg);          // 0x10102e80
extern char g_1071c788[];
extern HANDLE g_1077774c;

class c_GAM_w89a0 : public c_GAM_wnd {
public:
    c_GAM_w89a0(s_GAM_rcInit *p);
    virtual ~c_GAM_w89a0();
    void Layout();                                  // 0x101037f0

    s_GAM_box m_f0, m_100, m_110, m_120, m_130, m_140, m_150;
    c_GAM_w8360 *m_160;
    c_GAM_w8198 *m_164;
    c_GAM_w8360 *m_168;
    c_GAM_w8198 *m_16c;
    c_GAM_w80ac *m_170;
    c_GAM_w80ac *m_174;
    c_GAM_w80e8 *m_178;
    DWORD m_17c;
    char m_180[20];
};

// FUNCTION: GAME 0x10102ea0
c_GAM_w89a0::c_GAM_w89a0(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    if (m_1c) {
        m_1c->Release();
        int flags = m_28;
        flags |= 0x800;
        m_1c = 0;
        m_28 = flags;
    }
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_1c = m_20;
    s.m_24 = this;
    s.m_20 = (void *)GAM_10102e80;
    s.m_10 = 0;
    s.m_18 = this;
    s.m_rc = m_140;
    m_174 = new c_GAM_w80ac(&s);
    s.m_rc = m_130;
    m_170 = new c_GAM_w80ac(&s);
    s.m_rc = m_f0;
    m_160 = new c_GAM_w8360(&s);
    m_160->SetTextW(WTXT_Get(0x189d));
    m_160->SetSlot3(0, m_8c);
    m_160->SetSlot2(1, 0);
    m_160->SetId(0);
    s.m_rc = m_100;
    m_164 = new c_GAM_w8198(&s);
    m_164->SetCaption(WTXT_Get(0x18a7));
    m_164->Func_100028c0();
    m_164->Resize(0x1a);
    s.m_rc = m_110;
    m_168 = new c_GAM_w8360(&s);
    m_168->SetTextW(WTXT_Get(0x189e));
    m_168->SetSlot3(0, m_8c);
    m_168->SetSlot2(1, 0);
    m_168->SetId(0);
    s.m_rc = m_120;
    m_16c = new c_GAM_w8198(&s);
    m_16c->SetCaption(WTXT_Get(0x18a8));
    m_16c->Resize(0x14);
    m_16c->SetChar(0x2a);
    s.m_18 = m_170;
    s.m_rc = m_150;
    m_178 = new c_GAM_w80e8(&s);
    m_178->SetTextW(WTXT_Get(0x189c));
    m_178->SetCaption(WTXT_Get(0x18a6));
    int ok = 1;
    m_180[0] = 0;
    m_17c = 0;
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegOpen(g_1071c788);
    if (k) {
        if (GAM_RegQuery(k, "Direct port", (BYTE *)&m_17c, 4))
            ok = 0;
        DWORD size;
        if (!GAM_RegQuerySize(k, "Direct IP", &size) && size < 0x14)
            GAM_RegQuery(k, "Direct IP", (BYTE *)m_180, size);
        else
            ok = 0;
        if (!GAM_RegQuerySize(k, "Direct password", &size) && size < 0x14) {
            char *pw = (char *)HeapAlloc(g_1077774c, 0, size + 1);
            GAM_RegQuery(k, "Direct password", (BYTE *)pw, size);
            pw[size] = 0;
            unsigned int len = size;
            for (unsigned int i = 0; i < len; i++)
                pw[i] ^= 0x1f;
            m_16c->SetTextA(pw);
            if (pw)
                HeapFree(g_1077774c, 0, pw);
        }
        GAM_RegClose(k);
    }
    if ((!k || ok) && GAM_StrLen(m_180) && m_17c) {
        char buf[200];
        GAM_sprintf(buf, "%s:%d", m_180, m_17c);
        m_164->SetTextA(buf);
    } else {
        m_178->SetHidden(0);
    }
}
