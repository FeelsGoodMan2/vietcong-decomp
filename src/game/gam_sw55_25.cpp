// Swarm 55: splash screen start.
#include <windows.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_SndExt_StopPlayers();

struct s_SNDS_PlayerInit {
    int m_0;
    int m_4;
    void *m_8;
    int m_0c;
};
__declspec(dllimport) int SNDS_Player_Create(s_SNDS_PlayerInit *p, int a, unsigned long *h);

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_10023a30();                                 // 0x10023a30
unsigned int GAM_Random(unsigned int n);            // 0x10023ce0
int GAM_Round(float x);                             // 0x10023d80
int GAM_10001000(int *a, void **out);               // 0x10001000
int GAM_100e4250(unsigned char flags, int a, int b, void *out);   // 0x100e4250
int GAM_100e43e0(void *st, int w, unsigned int h, unsigned int flags);  // 0x100e43e0
int GAM_100e4fc0(int key, int b, int msg);          // 0x100e4fc0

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

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    c_GAM_bitmap(c_GAM_bitmap *src);                // 0x10005630
    void Resize(int w, int h);                      // 0x10005870
    void GetRange(int *a, int *b);                  // 0x10006500

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    void AddRef();                                  // 0x10001890
    void SetId(int id);                             // 0x100019c0
    int SetSlot2(unsigned int i, int v);            // 0x10002b40

    int _04[0x3b];
};

class c_GAM_w81f8 : public c_GAM_wnd {
public:
    c_GAM_w81f8(s_GAM_rcInit *p);                   // 0x1000fda0
    int SetMode(int mode, void *w);                 // 0x100100d0

    int _f0[17];
};

class c_GAM_w8804 : public c_GAM_wnd {
public:
    c_GAM_w8804(s_GAM_rcInit *p) : c_GAM_wnd(p) {}
    virtual ~c_GAM_w8804();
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
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000
    int SetBitmapA(c_GAM_bitmap *src);              // 0x1000a050

    int _f0[22];
};

class c_GAM_drv7 {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual void *GetHwnd();                                          // +0x60
    virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual void Vp28(); virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *a, float *b, float *c, float *d);   // +0x84
};
extern c_GAM_drv7 *g_1077748c;

extern int g_1071bab0;
extern char *g_1071bb08;
extern int g_1071bbd8, g_1071badc, g_1071bb24, g_1071baf0, g_1071bb30, g_1071bac4;
extern void *g_1071babc;
extern unsigned long g_1071bb64;
extern c_GAM_w81f8 *g_1071bad4;
extern c_GAM_w8804 *g_1071bab8;
extern int g_1071bb0c[6];
extern int g_1071bb94[6];
extern c_GAM_bitmap *g_1071bb38[6];
extern c_GAM_w80e8 *g_1071bb70[6];
extern char *g_10205998[];
extern int g_102059c8[];
extern int g_102059e0[];

// FUNCTION: GAME 0x100e5010
int GG_SPLASH_Init(unsigned long mode, char *result)
{
    g_1071bab0 = mode;
    result[0] = 0;
    g_1071bb08 = result;
    g_1071badc = 1;
    if (!g_1071bbd8)
        return 0;
    int cfg;
    GAM_ZeroMem(&cfg, 4);
    cfg = 1;
    int r = GAM_10001000(&cfg, &g_1071babc);
    if (r == 1) {
        g_1071bb24 = 0;
    } else {
        if (r)
            return 0;
        s_SNDS_PlayerInit pi;
        GAM_ZeroMem(&pi, sizeof pi);
        pi.m_0 = 4;
        pi.m_8 = (void *)GAM_100e4250;
        pi.m_4 = 0x80000000;
        int ok = SNDS_Player_Create(&pi, 0, &g_1071bb64);
        if (!ok)
            g_1071bb64 = (unsigned long)-1;
        g_1071bb24 = 1;
    }
    g_1071baf0 = 4;
    float x, y, w, h;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_rc.x = GAM_Round(x);
    s.m_rc.y = GAM_Round(y);
    s.m_rc.w = g_1071bb30 = GAM_Round(w);
    s.m_rc.h = g_1071bac4 = GAM_Round(h);
    s.m_10 = 0;
    s.m_1c = g_1071babc;
    if (r == 1) {
        g_1071bad4->AddRef();
    } else {
        g_1071bad4 = new c_GAM_w81f8(&s);
        g_1071bad4->SetMode(2, g_1077748c->GetHwnd());
        s.m_rc.x = 0;
        s.m_rc.y = 0;
        s.m_rc.w = 0;
        s.m_rc.h = 0;
        s.m_18 = g_1071bad4;
        g_1071bab8 = new c_GAM_w8804(&s);
        s.m_rc.w = g_1071bb30;
        s.m_rc.h = g_1071bac4;
        GAM_100e43e0(g_1071babc, g_1071bb30, g_1071bac4, 2);
    }
    s.m_rc.x = 0;
    s.m_rc.y = 0;
    s.m_18 = g_1071bad4;
    c_GAM_w80ac *pic = new c_GAM_w80ac(&s);
    c_GAM_bitmap *back = new c_GAM_bitmap("DEV\\VERSION\\fampdemo.jpg");
    s_GUI_bmpSet t;
    GAM_ZeroMem(&t, sizeof t);
    t.m_00 = -1;
    t.m_08 = 4;
    t.m_04 = back;
    pic->SetBitmap(&t);
    back->Release();
    s.m_18 = pic;
    s.m_20 = (void *)GAM_100e4fc0;
    if (mode == 1) {
        int v = 0;
        for (unsigned int i = 0; i < 6; i++) {
            g_1071bb0c[i] = v;
            unsigned int rnd = GAM_Random(1000);
            rnd += GAM_10023a30();
            g_1071bb94[i] = rnd;
            char name[260];
            GAM_sprintf(name, "%s.%s", g_10205998[i], "tga");
            c_GAM_bitmap *bmp = new c_GAM_bitmap(name);
            bmp->GetRange(&s.m_rc.w, &s.m_rc.h);
            s.m_rc.x = g_102059c8[i] * g_1071bb30 / 1024;
            s.m_rc.y = g_102059e0[i] * g_1071bac4 / 768;
            s.m_rc.w = g_1071bb30 * s.m_rc.w / 1024;
            s.m_rc.h = g_1071bac4 * s.m_rc.h / 768;
            bmp->Resize(s.m_rc.w, s.m_rc.h);
            g_1071bb70[i] = new c_GAM_w80e8(&s);
            g_1071bb70[i]->SetId(0);
            g_1071bb70[i]->SetSlot2(0, 0);
            g_1071bb70[i]->SetSlot2(4, 0);
            g_1071bb70[i]->SetSlot2(7, 0);
            g_1071bb70[i]->SetRes(bmp, 7);
            g_1071bb70[i]->SetRes(bmp, 4);
            g_1071bb38[i] = new c_GAM_bitmap(bmp);
            bmp->Release();
            GAM_sprintf(name, "%s_b.%s", g_10205998[i], "tga");
            if (BF_FileExist(name)) {
                c_GAM_bitmap *hi = new c_GAM_bitmap(name);
                hi->Resize(s.m_rc.w, s.m_rc.h);
                g_1071bb70[i]->SetBitmapA(hi);
                hi->Release();
            }
            v -= 10;
        }
    }
    COM_SndExt_StopPlayers();
    return 1;
}
