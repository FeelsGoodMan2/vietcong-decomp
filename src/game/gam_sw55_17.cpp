// Swarm 55: options panel constructor (vtable 101e8948).
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_100ffc30(int a, void *w, int msg, int v);   // 0x100ffc30
extern HANDLE g_1077774c;
extern int g_10206bb0[];

struct s_GAM_optDef {
    int m_00;
    int m_04;
    int m_08;
    int _0c[3];
};
extern s_GAM_optDef g_10206c00[];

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
    int SetSlot3(unsigned int i, int v);            // 0x10002b70

    int _04[5];
    int _18[2];
    void *m_20;                     // +0x20
    int _24[0x12];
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

    int _f0[9];
};

class c_GAM_w8140 : public c_GAM_wnd {
public:
    c_GAM_w8140(s_GAM_rcInit *p);                   // 0x1000aa10

    int _f0[8];
};

class c_GAM_w827c : public c_GAM_wnd {
public:
    c_GAM_w827c(s_GAM_rcInit *p);                   // 0x10013230

    int _f0[9];
};

class c_GAM_optPanel : public c_GAM_wnd {
public:
    c_GAM_optPanel(s_GAM_rcInit *p, int a);
    virtual ~c_GAM_optPanel();
    void Layout();                                  // 0x10100310
    void Refresh();                                 // 0x101004a0

    c_GAM_w80ac *m_f0;              // +0xf0
    c_GAM_w80ac *m_f4;              // +0xf4
    s_GAM_box m_f8;                 // +0xf8
    s_GAM_box m_108;                // +0x108
    unsigned int m_118;             // +0x118
    c_GAM_wnd **m_11c;              // +0x11c
    s_GAM_box *m_120;               // +0x120
    s_GAM_optDef *m_124;            // +0x124
    unsigned int m_128;             // +0x128
    c_GAM_wnd **m_12c;              // +0x12c
    s_GAM_box *m_130;               // +0x130
    int *m_134;                     // +0x134
    int m_138;                      // +0x138
    int m_13c;                      // +0x13c
};

#define GAM_OPT_CREATE(k)                                   \
    switch (m_124[k].m_08) {                                \
    case 1:                                                 \
        m_11c[k] = new c_GAM_w8140(&s);                     \
        break;                                              \
    case 2:                                                 \
        m_11c[k] = new c_GAM_w827c(&s);                     \
        break;                                              \
    case 5:                                                 \
        m_11c[k] = new c_GAM_w80ac(&s);                     \
        break;                                              \
    }

// STUB: GAME 0x100ffc50 loop induction variables
c_GAM_optPanel::c_GAM_optPanel(s_GAM_rcInit *p, int a) : c_GAM_wnd(p)
{
    m_138 = 0xc;
    m_128 = 0x13;
    m_118 = 0xd;
    m_134 = g_10206bb0;
    m_124 = g_10206c00;
    m_12c = (c_GAM_wnd **)HeapAlloc(g_1077774c, 0, 0x4c);
    m_130 = (s_GAM_box *)HeapAlloc(g_1077774c, 0, m_128 * 16);
    m_120 = (s_GAM_box *)HeapAlloc(g_1077774c, 0, m_118 * 16);
    m_11c = (c_GAM_wnd **)HeapAlloc(g_1077774c, 0, m_118 * 4);
    m_13c = a;
    Layout();
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_10 = 0;
    s.m_24 = this;
    s.m_20 = (void *)GAM_100ffc30;
    s.m_1c = m_20;
    s.m_18 = this;
    unsigned int i;
    int k = 0;
    for (i = 0; i < m_128; i++) {
        s.m_rc = m_130[i];
        m_12c[i] = new c_GAM_w8360(&s);
        if (m_134[i]) {
            m_12c[i]->SetSlot3(0, -1);
            m_12c[i]->SetTextW(WTXT_Get(m_134[i]));
        } else {
            m_12c[i]->SetTextW(WTXT_Get(m_124[k].m_00));
            m_12c[i]->SetSlot3(0, m_6c);
            s.m_rc = m_120[k];
            GAM_OPT_CREATE(k)
            if (m_124[k].m_04)
                m_12c[i]->SetCaption(WTXT_Get(m_124[k].m_04));
            k++;
        }
    }
    for (i = 0; i < m_118; i++) {
        s.m_rc = m_120[i];
        GAM_OPT_CREATE(i)
        if (m_124[i].m_04)
            m_11c[i]->SetCaption(WTXT_Get(m_124[i].m_04));
    }
    s.m_rc = m_f8;
    m_f0 = new c_GAM_w80ac(&s);
    s.m_rc = m_108;
    m_f4 = new c_GAM_w80ac(&s);
    Refresh();
}
