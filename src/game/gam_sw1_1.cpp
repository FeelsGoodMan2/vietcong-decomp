// UniPage starters, scaled page elements, small GUI helpers.
#include <windows.h>
#include <string.h>

__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_ifaceP {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual void Vp24(); virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual void Vp28(); virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *x, float *y, float *w, float *h);   // +0x84
};
extern c_GAM_ifaceP *g_1077748c;

struct s_GAM_pgRect {
    int m_00, m_04, m_08, m_0c;
    int _10[2];
    int m_18, m_1c;
    int _20[2];
};
class c_GAM_uniPage {
public:
    virtual ~c_GAM_uniPage();
    int _04[0x3b];
    int m_f0;
    int m_f4;
};
struct s_GAM_pgMsg {
    c_GAM_uniPage *m_00;
    int m_04;
    int m_08;
    int m_0c;
};
extern c_GAM_uniPage *g_1071bbc0;
extern c_GAM_uniPage *g_1071bbc4;
extern int g_1071bbc8;

void GAM_ZeroMem(void *p, unsigned int n);                      // 0x10023180
c_GAM_uniPage *GAM_UniPage_Create(s_GAM_pgRect *r, int type);   // 0x1001d2c0
void GAM_UniPage_Setup(int h);                                  // 0x1001e0e0

#define PAGE_RECT(W) \
    float d, c, w, h; \
    g_1077748c->GetScreen(&d, &c, &w, &h); \
    s_GAM_pgRect r; \
    GAM_ZeroMem(&r, sizeof(r)); \
    r.m_04 = 0; \
    r.m_00 = 0; \
    float sx = w * 0.0009765625f; \
    r.m_08 = (int)(sx * W); \
    float sy = h * 0.0013020834f; \
    r.m_0c = (int)(sy * 768.0f); \
    r.m_1c = x; \
    r.m_18 = y;

#define PAGE_BODY(TYPE, SCRIPT) \
{ \
    PAGE_RECT(1024.0f) \
    if (g_1071bbc0) { \
        delete g_1071bbc0; \
        g_1071bbc0 = 0; \
    } \
    c_GAM_uniPage *p = GAM_UniPage_Create(&r, TYPE); \
    p->m_f0 = a4; \
    p->m_f4 = a5; \
    int s = SCR_LoadScript(SCRIPT); \
    GAM_UniPage_Setup(s); \
    s_GAM_pgMsg m; \
    m.m_00 = p; \
    m.m_04 = 2; \
    m.m_08 = (int)w; \
    m.m_0c = (int)h; \
    SCR_ExecScript(s, &m); \
    m.m_00 = p; \
    m.m_04 = 1; \
    m.m_08 = 0; \
    m.m_0c = arg; \
    if (!SCR_ExecScript(s, &m)) { \
        COM_message("ExecScript error"); \
        return -1; \
    } \
    g_1071bbc8 = s; \
    g_1071bbc0 = p; \
    return 0; \
}

// FUNCTION: GAME 0x1001d4a0
int GAM_UniPage_Briefing(int x, int y, int arg, int a4, int a5)
{
    PAGE_RECT(1024.0f)
    if (g_1071bbc4) {
        delete g_1071bbc4;
        g_1071bbc4 = 0;
    }
    c_GAM_uniPage *q = GAM_UniPage_Create(&r, 2);
    r.m_04 = 0;
    r.m_00 = 0;
    float sx2 = w * 0.0009765625f;
    r.m_08 = (int)(sx2 * 444.0f);
    float sy2 = h * 0.0013020834f;
    r.m_0c = (int)(sy2 * 768.0f);
    if (g_1071bbc0) {
        delete g_1071bbc0;
        g_1071bbc0 = 0;
    }
    c_GAM_uniPage *p = GAM_UniPage_Create(&r, 2);
    p->m_f0 = a4;
    p->m_f4 = a5;
    int s = SCR_LoadScript("Dev\\UniPage_scripts\\briefing.scr");
    GAM_UniPage_Setup(s);
    s_GAM_pgMsg m;
    m.m_00 = p;
    m.m_04 = 2;
    m.m_08 = (int)w;
    m.m_0c = (int)h;
    SCR_ExecScript(s, &m);
    m.m_00 = q;
    m.m_04 = 1;
    m.m_08 = 1;
    m.m_0c = arg;
    if (!SCR_ExecScript(s, &m))
        goto fail;
    m.m_00 = p;
    m.m_04 = 1;
    m.m_08 = 0;
    m.m_0c = arg;
    if (!SCR_ExecScript(s, &m)) {
fail:
        COM_message("ExecScript error");
        return -1;
    }
    g_1071bbc4 = q;
    g_1071bbc8 = s;
    g_1071bbc0 = p;
    return 0;
}

// FUNCTION: GAME 0x1001d6a0
int GAM_UniPage_Team(int x, int y, int arg, int a4, int a5)
PAGE_BODY(1, "Dev\\UniPage_scripts\\team.scr")

// FUNCTION: GAME 0x1001d800
int GAM_UniPage_Diary(int x, int y, int arg, int a4, int a5)
PAGE_BODY(2, "Dev\\UniPage_scripts\\diary.scr")

// FUNCTION: GAME 0x1001da90
int GAM_UniPage_Lessons(int x, int y, int arg, int a4, int a5)
{
    PAGE_RECT(1024.0f)
    if (g_1071bbc0) {
        delete g_1071bbc0;
        g_1071bbc0 = 0;
    }
    c_GAM_uniPage *p = GAM_UniPage_Create(&r, 2);
    p->m_f0 = a4;
    p->m_f4 = a5;
    int s = SCR_LoadScript("Dev\\UniPage_scripts\\lessons.scr");
    GAM_UniPage_Setup(s);
    if (!SCR_ExecScript(s, p, 0)) {
        COM_message("ExecScript error");
        return -1;
    }
    g_1071bbc8 = s;
    g_1071bbc0 = p;
    return 0;
}

// FUNCTION: GAME 0x1001dbb0
int GAM_UniPage_Afia(int x, int y, int arg, int a4, int a5)
PAGE_BODY(2, "Dev\\UniPage_scripts\\afia.scr")

// FUNCTION: GAME 0x1001dd10
int GAM_UniPage_Weapons(int x, int y, int arg, int a4, int a5)
PAGE_BODY(1, "Dev\\UniPage_scripts\\weapons.scr")

// FUNCTION: GAME 0x1001de70
int GAM_UniPage_Debrief(int x, int y, int arg, int a4, int a5)
PAGE_BODY(2, "Dev\\UniPage_scripts\\debrief.scr")

// FUNCTION: GAME 0x1001dfd0
int GAM_UniPage_Test(int x, int y, int arg, int a4, int a5)
{
    PAGE_RECT(1024.0f)
    if (g_1071bbc0) {
        delete g_1071bbc0;
        g_1071bbc0 = 0;
    }
    c_GAM_uniPage *p = GAM_UniPage_Create(&r, 1);
    p->m_f0 = a4;
    p->m_f4 = a5;
    int s = SCR_LoadScript("Dev\\UniPage_scripts\\test.scr");
    GAM_UniPage_Setup(s);
    if (!SCR_ExecScript(s, p, 0))
        COM_message("ExecScript error");
    g_1071bbc8 = s;
    g_1071bbc0 = p;
    return 0;
}

struct s_GUI_el8 { int m_00, m_04, m_08, m_0c; int _10[4]; };
struct s_GUI_el7 { int m_00, m_04, m_08, m_0c; int _10[3]; };
struct s_GUI_rcEl { int m_00, m_04, m_08, m_0c; };
struct s_GUI_list140 { int _00[0x4e]; s_GUI_rcEl **m_138; int _13c; unsigned int m_140; };
class c_GUI_pageEl {
public:
    int AddEl8(s_GUI_el8 *e);                       // 0x10019c90
    int AddEl7(s_GUI_el7 *e);                       // 0x10019fb0
    int _00[0x3e];
    s_GUI_list140 *m_f8;
};

// STUB: GAME 0x1001e470 first fild is scheduled before the struct copy in the original
int GAM_PageAddEl8(c_GUI_pageEl *p, s_GUI_el8 *s)
{
    float d, c, w, h;
    g_1077748c->GetScreen(&d, &c, &w, &h);
    s_GUI_el8 e;
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    e = *s;
    e.m_00 = (int)(s->m_00 * sx);
    e.m_04 = (int)(s->m_04 * sy);
    e.m_08 = (int)(s->m_08 * sx);
    e.m_0c = (int)(s->m_0c * sy);
    return p->AddEl8(&e);
}

// STUB: GAME 0x1001e520 first fild is scheduled before the struct copy in the original
int GAM_PageAddEl7(c_GUI_pageEl *p, s_GUI_el7 *s)
{
    float d, c, w, h;
    g_1077748c->GetScreen(&d, &c, &w, &h);
    s_GUI_el7 e;
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    e = *s;
    e.m_00 = (int)(s->m_00 * sx);
    e.m_04 = (int)(s->m_04 * sy);
    e.m_08 = (int)(s->m_08 * sx);
    e.m_0c = (int)(s->m_0c * sy);
    return p->AddEl7(&e);
}

// FUNCTION: GAME 0x1001ee00
int GAM_PageSetRect(c_GUI_pageEl *p, unsigned int i, s_GUI_rcEl *s)
{
    float d, c, w, h;
    g_1077748c->GetScreen(&d, &c, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    s_GUI_rcEl r;
    r.m_00 = (int)(s->m_00 * sx);
    r.m_04 = (int)(s->m_04 * sy);
    r.m_08 = (int)(s->m_08 * sx);
    r.m_0c = (int)(s->m_0c * sy);
    s_GUI_list140 *l = p->m_f8;
    if (i >= l->m_140)
        return 0;
    *l->m_138[i] = r;
    return 1;
}

extern int g_10777858;
extern int g_1077846c;
extern int g_10777728;
extern int g_10779260;
void GAM_100e64c0();                                // 0x100e64c0
int GAM_100e5dd0(int id, int b, int *c, int *d);    // 0x100e5dd0

// FUNCTION: GAME 0x1001d330
int GAM_1001d330(int a, int b)
{
    if (g_10777858 == 0x11) {
        GAM_100e64c0();
        g_10777858 = g_1077846c;
        return 0;
    }
    g_1077846c = g_10777858;
    switch (a) {
    case 0: b = GAM_100e5dd0(0x13, b, &g_10779260, &g_10777728); break;
    case 1: b = GAM_100e5dd0(0x14, b, &g_10779260, &g_10777728); break;
    case 2: b = GAM_100e5dd0(0x15, b, &g_10779260, &g_10777728); break;
    case 3: b = GAM_100e5dd0(0x16, b, &g_10779260, &g_10777728); break;
    case 4: b = GAM_100e5dd0(0x17, b, &g_10779260, &g_10777728); break;
    case 5: b = GAM_100e5dd0(0x18, b, &g_10779260, &g_10777728); break;
    case 6: b = GAM_100e5dd0(0x19, b, &g_10779260, &g_10777728); break;
    case 7: b = GAM_100e5dd0(0x1a, b, &g_10779260, &g_10777728); break;
    case 8: b = GAM_100e5dd0(0x1b, b, &g_10779260, &g_10777728); break;
    }
    if (!b)
        g_10777858 = 0x11;
    return b;
}

class c_GUI_nodeM {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void SetPos(int x, int y);              // +0x10
    virtual void SetSize(int w, int h);             // +0x14
    void GetSize(int *w, int *h);                   // 0x10003010
    void Show(unsigned int f);                      // 0x100018f0
};
struct s_GUI_ctlM { int _00[2]; int m_08; c_GUI_nodeM *m_0c; };
struct s_GUI_flow { int m_00, m_04, m_08, m_0c, _10, m_14; };
struct s_GUI_cur { int m_00, m_04; unsigned int m_08; };
class c_GUI_upViewM {
public:
    int PlaceCtl(s_GUI_ctlM *e, s_GUI_flow *s);
    int CountPages();
    int Layout(s_GUI_cur *a, s_GUI_cur *b, RECT *r); // 0x1001cdc0
    int _00[0x3d];
    int m_f4;
    int m_f8;
    int m_fc;
    int _100[0xe];
    s_GUI_rcEl **m_138;
    int _13c;
    unsigned int m_140;
};

// FUNCTION: GAME 0x1001c510
int c_GUI_upViewM::PlaceCtl(s_GUI_ctlM *e, s_GUI_flow *s)
{
    int x, y, w, h;
    if (!e->m_0c)
        return 0;
    int wd = s->m_08 - s->m_00;
    e->m_0c->GetSize(&w, &h);
    switch (e->m_08) {
    case 2:
        x = s->m_00 + (wd - w) / 2;
        y = m_fc + s->m_04;
        break;
    case 1:
        x = s->m_00 - w + wd;
        y = m_fc + s->m_04;
        break;
    case 0:
        x = m_f8 + s->m_00;
        y = m_fc + s->m_04;
        break;
    }
    e->m_0c->SetPos(x, y);
    e->m_0c->Show(0x20);
    s->m_00 = x;
    s->m_04 = y;
    s->m_08 = w;
    s->m_0c = h;
    s->m_14 += h;
    return 1;
}

// FUNCTION: GAME 0x1001d100
int c_GUI_upViewM::CountPages()
{
    s_GUI_cur a, b;
    a.m_00 = 0;
    a.m_04 = 0;
    a.m_08 = 0;
    b = a;
    if (m_f4 != 2)
        return 0;
    int n = 0;
    s_GUI_rcEl e;
    do {
        for (unsigned int i = 0; i < m_140; i++) {
            if (i < m_140)
                e = *m_138[i];
            RECT r;
            r.left = e.m_00;
            r.top = e.m_04;
            r.right = e.m_08 + e.m_00;
            r.bottom = e.m_0c + e.m_04;
            if (Layout(&a, &b, &r) == -1)
                return 0;
            b.m_08 = i;
            a = b;
            if (b.m_04 == -1)
                break;
        }
        n++;
    } while (b.m_04 != -1);
    return n;
}
