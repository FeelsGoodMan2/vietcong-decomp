// Swarm 55: menu system start.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) int SNDS_Player_Destroy(unsigned long h);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
void GAM_MpMenuInit();                              // 0x100ee1f0
int GAM_100e58c0(int a, int b, int code, int v);    // 0x100e58c0
int GAM_100f8d30(char *file, char *buf, unsigned short **err);  // 0x100f8d30
int GAM_100e43e0(void *st, int w, unsigned int h, unsigned int flags); // 0x100e43e0

extern HANDLE g_1077774c;
extern int g_1071bbe4, g_1071bbe0;
extern char *g_1071bbdc;
extern int g_1071bb30, g_1071bb58, g_1071bb8c, g_1071bac4, g_1071bae8;
extern float g_1071bbb0;
extern int *g_1071bbb4;
extern unsigned long g_1071bb64;
extern void *g_1071babc;
extern unsigned int g_1071c784;
extern unsigned short g_10205f3c[];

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

struct s_GAM_winInit {
    int m_00;                       // window style
    int m_04;                       // extended style
    char *m_08;                     // class name
    char *m_0c;                     // ANSI title
    unsigned short *m_10;           // wide title
    HICON m_14;                     // icon
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

int GAM_10001000(int *a, c_GAM_styleR **out);       // 0x10001000

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70
    void Set30(int v);                              // 0x100019f0

    int _04[0x3b];
};

class c_GAM_w81f8 : public c_GAM_wnd {
public:
    c_GAM_w81f8(s_GAM_rcInit *p);                   // 0x1000fda0
    int SetMode(int mode, s_GAM_winInit *w);        // 0x100100d0

    int _f0[17];
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0

    int _f0[9];
};

class c_GAM_w8360 : public c_GAM_wnd {
public:
    c_GAM_w8360(s_GAM_rcInit *p);                   // 0x10015760
};

class c_GAM_w9800 {
public:
    c_GAM_w9800(s_GAM_rcInit *p, int a);            // 0x10100800

    int _00[0xe6];
};

class c_GAM_w8804 : public c_GAM_wnd {
public:
    c_GAM_w8804(s_GAM_rcInit *p) : c_GAM_wnd(p) {}
    virtual ~c_GAM_w8804();
};

extern c_GAM_w81f8 *g_1071bad4;
extern c_GAM_w80ac *g_1071bb28;
extern c_GAM_w9800 *g_1071bb2c;
extern c_GAM_w8360 *g_1071bb60;
extern c_GAM_w8804 *g_1071bab8;

// STUB: GAME 0x100e5900 early exits not shared
int GAM_100e5900(int *out, char **outBuf, char *file)
{
    g_1071bbdc = 0;
    if (g_1071bbe4)
        return 1;
    if (file && *file) {
        g_1071bbdc = (char *)HeapAlloc(g_1077774c, 0, 0x20);
        GAM_ZeroMem(g_1071bbdc, 0x20);
        unsigned short *err;
        if (GAM_100f8d30(file, g_1071bbdc, &err)) {
            *out = 5;
            *outBuf = g_1071bbdc;
            g_1071bbe4 = 1;
            g_1071bbe0 = 0;
            return 0;
        }
        if (g_1071bbdc)
            HeapFree(g_1077774c, 0, g_1071bbdc);
        g_1071bbdc = 0;
        MessageBoxA(0, (char *)err, "Error loading definition file", 0);
        return 4;
    }
    g_1071bb30 = 0x280;
    g_1071bb58 = 0x280;
    g_1071bb8c = (int)outBuf;
    g_1071bbb4 = out;
    g_1071bb64 = (unsigned long)-1;
    g_1071bac4 = 0x110;
    g_1071bae8 = 0x110;
    g_1071bbb0 = 1.0f;
    int cfg;
    GAM_ZeroMem(&cfg, 4);
    cfg = 0;
    int res = GAM_10001000(&cfg, (c_GAM_styleR **)&g_1071babc);
    if (res) {
        SNDS_Player_Destroy(g_1071bb64);
        return res;
    }
    GAM_100e43e0(g_1071babc, g_1071bb30, g_1071bac4, 4);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_rc.w = g_1071bb30;
    s.m_rc.h = g_1071bac4;
    s.m_1c = g_1071babc;
    s.m_10 = 0;
    s_GAM_winInit wi;
    GAM_ZeroMem(&wi, sizeof wi);
    unsigned short title[0x200];
    GAM_WSprintf(title, g_10205f3c, WTXT_Get(0x179d), g_1071c784 / 100, g_1071c784 % 100);
    wi.m_10 = title;
    wi.m_00 = 0xca0000;
    wi.m_04 = 0;
    wi.m_14 = LoadIconA(GetModuleHandleA(0), (LPCSTR)0xae);
    g_1071bad4 = new c_GAM_w81f8(&s);
    g_1071bad4->SetMode(1, &wi);
    s.m_18 = g_1071bad4;
    g_1071bb28 = new c_GAM_w80ac(&s);
    g_1071bb28->SetSlot2(1, 0xff000000);
    int m16;
    ((c_GAM_styleR *)g_1071babc)->GetMetric(0x16, &m16);
    g_1071bae8 += 1 - m16;
    s.m_rc.y = g_1071bae8 - 1;
    s.m_rc.h = m16;
    g_1071bb60 = new c_GAM_w8360(&s);
    int m5;
    ((c_GAM_styleR *)g_1071babc)->GetMetric(5, &m5);
    g_1071bb60->SetSlot3(0, m5);
    g_1071bb60->Set30(0x30);
    GAM_MpMenuInit();
    s.m_rc.h = g_1071bae8;
    s.m_rc.y = 0;
    s.m_20 = (void *)GAM_100e58c0;
    s.m_18 = g_1071bb28;
    g_1071bb2c = new c_GAM_w9800(&s, 0);
    s.m_rc.x = 0;
    s.m_rc.y = 0;
    s.m_rc.w = 0;
    s.m_rc.h = 0;
    s.m_18 = g_1071bad4;
    g_1071bab8 = new c_GAM_w8804(&s);
    g_1071bbe4 = 1;
    g_1071bbe0 = 1;
    return 0;
}
