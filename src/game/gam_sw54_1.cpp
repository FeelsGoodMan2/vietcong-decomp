// Swarm 54: menu frame and start of the menu, server page refresh.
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

    unsigned short *m_00;
    int m_04;
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void Resize(int w, int h);                      // 0x10005870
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
    void MarkDirty();                               // 0x10003170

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
    int _70[8];
    int m_90;                       // +0x90
    int _94[23];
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
struct s_SNDS_PlayerInit { int m_0; unsigned int m_4; void *m_8; int m_c; };
__declspec(dllimport) int SNDS_Player_Create(s_SNDS_PlayerInit *p, int a, unsigned long *out);
__declspec(dllimport) int SNDS_Player_Destroy(unsigned long a);
__declspec(dllimport) int SNDS_GetEnvironment(unsigned long *a, unsigned long *b, float *f);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float f);
__declspec(dllimport) int SNDS_GetHearableRatio(float *f);
__declspec(dllimport) int SNDS_SetHearableRatio(float f);
__declspec(dllimport) int SNDS_Music_PauseAll(unsigned long t);
__declspec(dllimport) int SNDS_Music_StopFade(unsigned long a, unsigned long t);

struct s_GAM_view5 {
    int m_x, m_y, m_w, m_h;
    int m_10;
};

class c_GAM_drv7 {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual HWND GetWindow();                                         // +0x60
    virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual void Vp28(); virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *a, float *b, float *c, float *d);   // +0x84
    virtual void Vp34(); virtual void Vp35(); virtual void Vp36(); virtual void Vp37();
    virtual void Vp38(); virtual void Vp39(); virtual void Vp40(); virtual void Vp41();
    virtual void Vp42(); virtual void Vp43(); virtual void Vp44(); virtual void Vp45();
    virtual void Vp46(); virtual void Vp47(); virtual void Vp48(); virtual void Vp49();
    virtual void Vp50(); virtual void Vp51(); virtual void Vp52(); virtual void Vp53();
    virtual void Vp54(); virtual void Vp55();
    virtual void GrabScreen(s_GAM_view5 *v);                          // +0xe0
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_w8804 : public c_GAM_wnd {
public:
    c_GAM_w8804(s_GAM_rcInit *p) : c_GAM_wnd(p) {}
    virtual ~c_GAM_w8804();
};

class c_GAM_w81f8 : public c_GAM_wnd {
public:
    c_GAM_w81f8(s_GAM_rcInit *p);                   // 0x1000fda0
    int SetMode(int mode, HWND w);                  // 0x100100d0

    int _f0[17];
};

class c_GAM_w89cc : public c_GAM_wnd {
public:
    c_GAM_w89cc(s_GAM_rcInit *p, int a);            // 0x101039b0

    int _f0[32];
};

extern c_GAM_styleR *g_1071babc;
extern c_GAM_w81f8 *g_1071bad4;
extern c_GAM_w8804 *g_1071bab8;
extern c_GAM_w80ac *g_1071bb04, *g_1071baec, *g_1071bb28;
extern c_GAM_w8360 *g_1071baa4, *g_1071bb60;
extern int g_1071bb30, g_1071bac4;
extern float g_1071bbb0;
extern unsigned short *g_1071bbcc;
extern int g_1071bafc;
extern int g_1071bb58, g_1071bae8, g_1071bad8, g_1071baa0, g_1071bb54, g_1071bb90;

// STUB: GAME 0x100e48e0 constant 2 kept in another register, block order at the end
int GAM_100e48e0(int frame, int grab)
{
    s_GAM_rcInit s;
    s_GUI_bmpSet set;
    int y;
    int w, h;
    c_GAM_bitmap *b;
    GAM_ZeroMem(&s, sizeof s);
    s.m_10 = 0;
    s.m_18 = g_1071bad4;
    s.m_1c = g_1071babc;
    g_1071bab8 = new c_GAM_w8804(&s);
    w = g_1071bb30;
    g_1071bbb0 = 1.3333334f / ((float)g_1071bb30 / g_1071bac4);
    if (frame) {
        char buf[260];
        int iw, ih;
        GAM_sprintf(buf, "%s.tga", "G\\Textures\\GUI\\menu_top", w, g_1071bac4);
        b = new c_GAM_bitmap(buf);
        b->GetRange(&iw, &ih);
        b->GetPixel(0x6a, 0x6d);
        float sc = (float)g_1071bb30 / iw;
        b->Resize(g_1071bb30, GAM_FtoI(ih * g_1071bbb0 * sc));
        b->GetRange(&s.m_rc.w, &s.m_rc.h);
        g_1071bb04 = new c_GAM_w80ac(&s);
        g_1071bb04->SetId(g_1071bb04->Id() & 0x7fffffff);
        set.m_00 = 0xff000000;
        set.m_08 = 2;
        set.m_04 = b;
        g_1071bb04->SetBitmap(&set);
        y = s.m_rc.h;
        b->Release();
        s_GAM_rcInit s2 = s;
        unsigned int m;
        g_1071babc->GetMetric(0x16, &m);
        s.m_rc.x = s2.m_rc.w * 3 / 4;
        s.m_rc.w = s2.m_rc.w - m / 3 - s.m_rc.x;
        s.m_rc.h = s2.m_rc.h - m;
        s.m_rc.y = m / 2;
        s.m_18 = g_1071bb04;
        g_1071baa4 = new c_GAM_w8360(&s);
        g_1071baa4->SetId(0);
        g_1071baa4->SetSlot3(0, 0xaa707000);
        g_1071baa4->SetSlot2(1, 0);
        g_1071baa4->Set30(10);
        if (g_1071bbcc)
            g_1071baa4->SetTextW(g_1071bbcc);
        s = s2;
        GAM_sprintf(buf, "%s.tga", "G\\Textures\\GUI\\menu_bottom", g_1071bb30, g_1071bac4);
        c_GAM_bitmap *b2 = new c_GAM_bitmap(buf);
        b2->GetRange(&iw, &ih);
        sc = (float)g_1071bb30 / iw;
        b2->Resize(g_1071bb30, GAM_FtoI(ih * g_1071bbb0 * sc));
        b2->GetRange(&s.m_rc.w, &s.m_rc.h);
        s.m_rc.y = g_1071bac4 - s.m_rc.h;
        g_1071baec = new c_GAM_w80ac(&s);
        g_1071baec->SetId(g_1071baec->Id() & 0x7fffffff);
        set.m_04 = b2;
        g_1071baec->SetBitmap(&set);
        h = g_1071bac4 - s.m_rc.h - y;
        b2->Release();
        s.m_rc.y = 10;
        s.m_rc.h = g_1071bafc;
        g_1071babc->GetMetric(0x16, &s.m_rc.h);
        s.m_18 = g_1071baec;
        g_1071bb60 = new c_GAM_w8360(&s);
        g_1071bb60->SetId(0);
        g_1071bb60->Set30(0x18);
        g_1071bb60->SetSlot3(0, 0xfff0f0a6);
        g_1071bb60->SetSlot3(4, 0xfff0f0a6);
        g_1071bb60->SetSlot2(1, 0);
        s.m_18 = g_1071bad4;
    } else {
        y = 0;
        h = g_1071bac4;
    }
    c_GAM_bitmap *shot;
    if (grab) {
        float vx, vy, vw, vh;
        s_GAM_view5 v;
        g_1077748c->GetScreen(&vx, &vy, &vw, &vh);
        v.m_x = (int)vx;
        v.m_y = (int)vy;
        v.m_w = (int)vw;
        v.m_h = (int)vh;
        shot = new c_GAM_bitmap(v.m_w, v.m_h);
        v.m_10 = shot->Get10();
        g_1077748c->GrabScreen(&v);
    } else
        shot = 0;
    s.m_rc.x = 0;
    s.m_rc.y = y;
    s.m_rc.w = w;
    s.m_rc.h = h;
    g_1071bb28 = new c_GAM_w80ac(&s);
    g_1071bb28->SetId(g_1071bb28->Id() & 0x7fffffff);
    if (shot) {
        shot->SetAlpha(0, 0, w, h, 0xff);
        set.m_04 = shot;
        g_1071bb28->SetBitmap(&set);
        shot->Release();
    }
    g_1071bb58 = w;
    g_1071bae8 = h;
    g_1071bad8 = w * 13 / 1000;
    g_1071baa0 = h - g_1071bad8 * 2;
    g_1071bb54 = w - w * 40 / 100 - g_1071bad8;
    g_1071bb90 = w * 40 / 100;
    return 0;
}

int GAM_10001000(int *a, c_GAM_styleR **out);       // 0x10001000
void GAM_GuiShutdown();                             // 0x100011b0
int GAM_100e4250(unsigned char flags, int a, int b, void *out); // 0x100e4250
void GAM_100e43e0(c_GAM_styleR *st, int w, int h, int a); // 0x100e43e0
int GAM_LoadSscList();                              // 0x100e3fb0
void GAM_100eabc0(int *action, int *a);             // 0x100eabc0
int GAM_UniPage_Briefing(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001d4a0
int GAM_UniPage_Team(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001d6a0
int GAM_UniPage_Diary(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001d800
int GAM_UniPage_Traps(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001d960
int GAM_UniPage_Lessons(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001da90
int GAM_UniPage_Afia(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001dbb0
int GAM_UniPage_Weapons(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001dd10
int GAM_UniPage_Debrief(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001de70
int GAM_UniPage_Test(c_GAM_styleR *x, c_GAM_wnd *y, int arg, int *a4, int *a5); // 0x1001dfd0
extern int g_1071bbd8, g_1071baf0, g_1071bb68, g_1071bae0, g_1071bb34, g_1071bbb8, g_1071bbd0;
extern int g_1071bac8, g_1071bb5c;
extern int *g_1071bbb4, *g_1071bb8c;
extern unsigned long g_1071bb64, g_1071baf4, g_1071baf8, g_1071bbac;
extern float g_1071bacc, g_1071bad0;
extern unsigned int g_1071bbd4;
extern int g_1071bb88;

struct s_GAM_int1 {
    int m_00;
};

// FUNCTION: GAME 0x100e5dd0
int GAM_100e5dd0(unsigned int id, int b, int *c, int *d)
{
    int r = 0;
    int first = 1;
    int menu = 0;
    if (!g_1071bbd8)
        return 9;
    g_1071baf0 = 4;
    g_1071bbb4 = c;
    g_1071bb8c = d;
    g_1071bb68 = 0;
    g_1071bae0 = *c == 1;
    g_1071bb34 = 1;
    s_SNDS_PlayerInit pi;
    GAM_ZeroMem(&pi, sizeof pi);
    pi.m_0 = 4;
    pi.m_8 = GAM_100e4250;
    pi.m_4 = 0x80000000;
    if (!SNDS_Player_Create(&pi, 0, &g_1071bb64))
        g_1071bb64 = 0xffffffff;
    float fx, fy, fw, fh;
    g_1077748c->GetScreen(&fx, &fy, &fw, &fh);
    g_1071bb30 = GAM_FtoI(fw);
    g_1071bac4 = GAM_FtoI(fh);
    g_1071bac8 = 0;
    g_1071bb5c = 0;
    s_GAM_int1 st;
    GAM_ZeroMem(&st, sizeof st);
    st.m_00 = 1;
    int err = GAM_10001000(&st.m_00, &g_1071babc);
    if (err) {
        SNDS_Player_Destroy(g_1071bb64);
        return err;
    }
    GAM_100e43e0(g_1071babc, g_1071bb30, g_1071bac4, 7);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_rc.x = GAM_FtoI(fx);
    s.m_rc.y = GAM_FtoI(fy);
    s.m_rc.w = g_1071bb30;
    s.m_rc.h = g_1071bac4;
    s.m_10 = 0;
    s.m_1c = g_1071babc;
    g_1071bad4 = new c_GAM_w81f8(&s);
    g_1071bad4->SetMode(2, g_1077748c->GetWindow());
    s.m_rc.x = 0;
    s.m_rc.y = 0;
    switch (id) {
    case 2:
        if (g_1071bbb8) {
            err = GAM_100e48e0(1, 0);
            s.m_rc.x = g_1071bb58 / 10;
            s.m_rc.y = g_1071bae8 / 3;
            s.m_rc.w = g_1071bb58 - s.m_rc.x * 2;
            s.m_rc.h = g_1071bae8 - s.m_rc.y * 2;
            s.m_18 = g_1071bb28;
            new c_GAM_w89cc(&s, 1);
            g_1071bbb8 = 0;
            char buf[260];
            s_GUI_bmpSet set;
            GAM_sprintf(buf, "%s%s", "G\\Textures\\GUI\\menu_middle", ".tga");
            GAM_ZeroMem(&set, sizeof set);
            set.m_00 = 0;
            set.m_04 = new c_GAM_bitmap(buf);
            set.m_08 = 4;
            g_1071bb28->SetBitmap(&set);
            set.m_04->Release();
            first = 0;
        } else {
            err = GAM_100e48e0(1, 0);
            GAM_100eabc0(c, d);
            g_1071bb68 = 1;
        }
        menu = 1;
        break;
    case 0x13:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Briefing(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x14:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Team(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x15:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Diary(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x16:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Traps(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x17:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Lessons(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x1a:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Afia(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x18:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Weapons(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    case 0x1b:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Debrief(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb68 = 0;
        g_1071bb34 = 0;
        break;
    case 0xffff:
        err = GAM_100e48e0(0, 1);
        r = GAM_UniPage_Test(g_1071babc, g_1071bad4, b, c, d);
        g_1071bb34 = 0;
        break;
    default:
        return 0;
    }
    if (err) {
        *c = 0x18;
        return err;
    }
    if (r == -1) {
        g_1071bad4->Release();
        GAM_GuiShutdown();
        if (g_1071bb64)
            SNDS_Player_Destroy(g_1071bb64);
        g_1071bb88 = 0;
        return 4;
    }
    *g_1071bbb4 = 1;
    g_1071bb88 = id;
    g_1071bbd8 = 1;
    if (g_1071bb34) {
        SNDS_GetEnvironment(&g_1071baf4, &g_1071baf8, &g_1071bacc);
        SNDS_SetEnvironment(4, 4, 1.0f);
    }
    SNDS_GetHearableRatio(&g_1071bad0);
    SNDS_SetHearableRatio(1.0f);
    if (g_1071bb68)
        SNDS_Music_PauseAll(1000);
    if (menu) {
        GAM_LoadSscList();
        if (g_1071bbd0) {
            if (!first) {
                if (g_1071bbd4 & 0x40) {
                    if (g_1071bbd4 & 1)
                        SNDS_Music_StopFade(g_1071bbac, 2000);
                    g_1071bbd4 &= ~0x40;
                }
            } else if (!(g_1071bbd4 & 0x40))
                g_1071bbd4 |= 0x40;
        }
    }
    return 0;
}

class c_GAM_btnBar : public c_GAM_wnd {
public:
    int Press(int a);                               // 0x100160d0
    int Unpress(int a);                             // 0x100160f0
};

class c_GAM_lister : public c_GAM_wnd {
public:
    int SetColWidth(unsigned int i, int v);         // 0x10017a70
    int GetF4();                                    // 0x10017ee0
    int SwapF8(int v);                              // 0x10018280
    int GetData(int i);                             // 0x1000ede0
};

extern char g_1021e8fc[];

struct s_GAM_vecT {
    s_GAM_vecT()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vecT() { delete m_00; }

    int *m_00;
    int m_04, m_08;
};

struct s_GAM_cellT {
    int m_00, m_04;
    c_GAM_flag01 m_08;              // +0x08
    int m_10;
    s_GAM_vecT m_14;                // +0x14
};

class c_GAM_w86b : public c_GAM_wnd {
public:
    void Refresh(int a);
    int SetDefault(int f);                          // 0x1010a660

    int _f0[8];
    s_GAM_box m_110;                // +0x110
    int _120[38];
    int m_1b8;                      // +0x1b8
    int _1bc[69];
    int m_2d0;                      // +0x2d0
    c_GAM_btnBar *m_2d4;            // +0x2d4
    c_GAM_wnd *m_2d8, *m_2dc, *m_2e0; // +0x2d8
    c_GAM_lister *m_2e4;            // +0x2e4
    c_GAM_wnd *m_2e8, *m_2ec, *m_2f0, *m_2f4, *m_2f8, *m_2fc; // +0x2e8
    c_GAM_lister *m_300;            // +0x300
    c_GAM_wnd *m_304, *m_308, *m_30c, *m_310, *m_314, *m_318, *m_31c;
    c_GAM_wnd *m_320, *m_324, *m_328, *m_32c, *m_330, *m_334, *m_338, *m_33c;
};

// FUNCTION: GAME 0x101081d0
void c_GAM_w86b::Refresh(int a)
{
    s_GAM_cellT t;
    m_2d4->Unpress(0);
    m_2d4->Unpress(1);
    m_2d4->Unpress(2);
    switch (a) {
    case 0:
        m_2d4->ClrFlagBits(0x20);
        m_2d8->ClrFlagBits(0x20);
        m_2dc->ClrFlagBits(0x20);
        m_2e0->ClrFlagBits(0x20);
        m_2e4->ClrFlagBits(0x20);
        m_2ec->ClrFlagBits(0x20);
        m_2f0->ClrFlagBits(0x20);
        m_2f8->ClrFlagBits(0x20);
        m_2fc->ClrFlagBits(0x20);
        m_300->ClrFlagBits(0x20);
        m_304->ClrFlagBits(0x20);
        m_308->ClrFlagBits(0x20);
        m_330->ClrFlagBits(0x20);
        m_334->ClrFlagBits(0x20);
        m_338->ClrFlagBits(0x20);
        m_33c->ClrFlagBits(0x20);
        m_310->ClrFlagBits(0x20);
        m_314->ClrFlagBits(0x20);
        m_318->ClrFlagBits(0x20);
        m_31c->ClrFlagBits(0x20);
        m_320->ClrFlagBits(0x20);
        m_324->ClrFlagBits(0x20);
        m_328->ClrFlagBits(0x20);
        m_32c->ClrFlagBits(0x20);
        m_30c->ClrFlagBits(0x20);
        break;
    case 1:
        m_2d4->Press(0);
        m_2d4->SetFlagBits(0x20);
        m_2d8->SetFlagBits(0x20);
        m_2dc->SetFlagBits(0x20);
        m_2e0->SetFlagBits(0x20);
        m_2e4->SetFlagBits(0x20);
        m_2ec->SetFlagBits(0x20);
        m_2f0->SetFlagBits(0x20);
        m_2f8->SetFlagBits(0x20);
        m_2fc->SetFlagBits(0x20);
        m_304->SetFlagBits(0x20);
        m_308->SetFlagBits(0x20);
        m_300->ClrFlagBits(0x20);
        m_330->ClrFlagBits(0x20);
        m_338->ClrFlagBits(0x20);
        m_334->ClrFlagBits(0x20);
        m_33c->ClrFlagBits(0x20);
        m_310->ClrFlagBits(0x20);
        m_314->ClrFlagBits(0x20);
        m_318->ClrFlagBits(0x20);
        m_31c->ClrFlagBits(0x20);
        m_320->ClrFlagBits(0x20);
        m_324->ClrFlagBits(0x20);
        m_328->ClrFlagBits(0x20);
        m_32c->ClrFlagBits(0x20);
        m_30c->ClrFlagBits(0x20);
        m_2d8->SetTextA(g_1021e8fc);
        m_2dc->SetTextA(g_1021e8fc);
        m_304->SetTextW(WTXT_Get(0x1fba));
        m_2e4->Size(m_110.w, m_110.h);
        m_2e4->Move(m_110.x, m_110.y);
        m_2e4->SetColWidth(0, m_110.w / 2);
        m_2e4->SwapF8(0);
        SetDefault(1);
        break;
    case 2:
        m_2d4->Press(1);
        m_2d4->SetFlagBits(0x20);
        m_2d8->SetFlagBits(0x20);
        m_2dc->SetFlagBits(0x20);
        m_2e0->SetFlagBits(0x20);
        m_2e4->SetFlagBits(0x20);
        m_2ec->SetFlagBits(0x20);
        m_2f0->SetFlagBits(0x20);
        m_2f8->SetFlagBits(0x20);
        m_2fc->SetFlagBits(0x20);
        m_304->SetFlagBits(0x20);
        m_308->SetFlagBits(0x20);
        m_300->SetFlagBits(0x20);
        m_330->ClrFlagBits(0x20);
        m_338->ClrFlagBits(0x20);
        m_334->ClrFlagBits(0x20);
        m_33c->ClrFlagBits(0x20);
        m_310->ClrFlagBits(0x20);
        m_314->ClrFlagBits(0x20);
        m_318->ClrFlagBits(0x20);
        m_31c->ClrFlagBits(0x20);
        m_320->ClrFlagBits(0x20);
        m_324->ClrFlagBits(0x20);
        m_328->ClrFlagBits(0x20);
        m_32c->ClrFlagBits(0x20);
        m_30c->ClrFlagBits(0x20);
        m_2d8->SetTextA(g_1021e8fc);
        m_2dc->SetTextA(g_1021e8fc);
        m_304->SetTextW(WTXT_Get(0x1fba));
        m_2e4->Size(m_110.w - m_1b8 + 1, m_110.h);
        m_2e4->Move(m_1b8 - 1, m_110.y);
        m_2e4->SetColWidth(0, m_110.w / 2 - m_1b8 + 1);
        m_2e4->SwapF8(0);
        SetDefault(m_300->GetData(m_300->GetF4()));
        break;
    case 3:
        m_2d4->Press(2);
        m_2d4->SetFlagBits(0x20);
        m_2d8->ClrFlagBits(0x20);
        m_2e4->ClrFlagBits(0x20);
        m_2dc->SetFlagBits(0x20);
        m_2fc->SetFlagBits(0x20);
        m_2e0->SetFlagBits(0x20);
        m_2ec->SetFlagBits(0x20);
        m_2f0->SetFlagBits(0x20);
        m_2f8->SetFlagBits(0x20);
        m_304->ClrFlagBits(0x20);
        m_308->ClrFlagBits(0x20);
        m_300->ClrFlagBits(0x20);
        m_330->SetFlagBits(0x20);
        m_338->SetFlagBits(0x20);
        m_334->SetFlagBits(0x20);
        m_33c->SetFlagBits(0x20);
        m_310->SetFlagBits(0x20);
        m_314->SetFlagBits(0x20);
        m_318->ClrFlagBits(0x20);
        m_31c->ClrFlagBits(0x20);
        m_320->ClrFlagBits(0x20);
        m_324->ClrFlagBits(0x20);
        m_328->SetFlagBits(0x20);
        m_32c->SetFlagBits(0x20);
        m_30c->SetFlagBits(0x20);
        m_2dc->SetTextA(g_1021e8fc);
        break;
    default:
        Sleep(0);
        return;
    }
    m_2d0 = a;
}
