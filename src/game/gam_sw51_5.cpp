// Swarm 51: main menu window switching (top level pages and the multiplayer page).
#include <windows.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_1013ac30(unsigned int i, int a);           // 0x1013ac30
int GAM_100ee1d0(int a, void *b, int c, int d, int e); // 0x100ee1d0

extern int g_1071baa0;
extern int g_1071bad8;
extern int g_1071bb54;
extern int g_1071bb90;
extern int g_1071bb58;
extern int g_10206580;

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20, m_24;
};

struct s_GAM_pos {
    int m_00, m_04;
};

class c_GAM_wnd {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    int AddPair(int a, int b);                      // 0x10002750
};

class c_GAM_w8b : public c_GAM_wnd {
public:
    c_GAM_w8b(s_GAM_rcInit *p);                     // 0x1010bad0
    int _00[243];
};

class c_GAM_w8f : public c_GAM_wnd {
public:
    c_GAM_w8f(s_GAM_rcInit *p);                     // 0x1010f070
    int _00[99];
};

class c_GAM_w8fb : public c_GAM_wnd {
public:
    c_GAM_w8fb(s_GAM_rcInit *p);                    // 0x1010fbb0
    int _00[101];
};

class c_GAM_w86b : public c_GAM_wnd {
public:
    c_GAM_w86b(s_GAM_rcInit *p, s_GAM_pos *q);      // 0x10106bc0
    void Refresh(int a);                            // 0x101081d0
    int _00[209];
};

class c_GAM_w835 : public c_GAM_wnd {
public:
    c_GAM_w835(s_GAM_rcInit *p, s_GAM_pos *q);      // 0x100e3570
    int _00[94];
};

class c_GAM_menuTop {
public:
    int Open(int id);

    int m_00;                       // +0x00
    int m_04, m_08, m_0c, m_10;
    int _14[4];
    c_GAM_w86b *m_24;               // +0x24
    c_GAM_w8b *m_28;                // +0x28
    c_GAM_w8f *m_2c;                // +0x2c
    c_GAM_w8fb *m_30;               // +0x30
    c_GAM_w835 *m_34;               // +0x34
};

// STUB: GAME 0x10105300 store order of the rect globals
int c_GAM_menuTop::Open(int id)
{
    if (m_28 && id != 3)
        m_28->ClrFlagBits(0x20);
    if (m_2c && id != 1)
        m_2c->ClrFlagBits(0x20);
    if (m_24 && id != 4)
        m_24->ClrFlagBits(0x20);
    if (m_30 && id != 2)
        m_30->ClrFlagBits(0x20);
    if (m_34 && id != 5)
        m_34->ClrFlagBits(0x20);
    s_GAM_rcInit s;
    switch (id) {
    case 1:
        if (m_2c)
            m_2c->SetFlagBits(0x20);
        else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = g_1071bb54;
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.h = g_1071baa0;
            s.m_1c = m_04;
            s.m_18 = m_08;
            s.m_10 = 0;
            m_2c = new c_GAM_w8f(&s);
        }
        break;
    case 2:
        if (m_30)
            m_30->SetFlagBits(0x20);
        else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = g_1071bb54;
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.h = g_1071baa0;
            s.m_1c = m_04;
            s.m_18 = m_08;
            s.m_10 = 0;
            m_30 = new c_GAM_w8fb(&s);
        }
        break;
    case 3:
        if (m_28)
            m_28->SetFlagBits(0x20);
        else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = g_1071bb54;
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.h = g_1071baa0;
            s.m_1c = m_04;
            s.m_18 = m_08;
            s.m_10 = 0;
            m_28 = new c_GAM_w8b(&s);
        }
        break;
    case 4:
        if (m_24) {
            m_24->SetFlagBits(0x20);
            m_24->Refresh(1);
        } else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = g_1071bb54;
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.h = g_1071baa0;
            s.m_1c = m_04;
            s.m_18 = m_08;
            s.m_10 = 0;
            s_GAM_pos q;
            q.m_00 = m_0c;
            q.m_04 = m_10;
            m_24 = new c_GAM_w86b(&s, &q);
            m_00 = id;
        }
        break;
    case 5:
        if (m_34)
            m_34->SetFlagBits(0x20);
        else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.w = g_1071bb54;
            s.m_rc.x = g_1071bb90;
            s.m_rc.y = g_1071bad8;
            s.m_rc.h = g_1071baa0;
            s.m_1c = m_04;
            s.m_18 = m_08;
            s.m_10 = 0;
            s_GAM_pos q;
            q.m_00 = m_0c;
            q.m_04 = m_10;
            m_34 = new c_GAM_w835(&s, &q);
            m_00 = id;
        }
        break;
    }
    return 0;
}

struct s_GAM_snd {
    int _00[100];
    int m_190;                      // +0x190
    unsigned int m_194;             // +0x194
};

class c_GAM_f7f30 {
public:
    void Func_100f7f30();                           // 0x100f7f30
};

class c_GAM_w17c : public c_GAM_wnd {
public:
    c_GAM_w17c(s_GAM_rcInit *p);                    // 0x100f6cd0

    int _00[93];
    s_GAM_snd *m_174;               // +0x174
    s_GAM_snd *m_178;               // +0x178
};

class c_GAM_w194 : public c_GAM_wnd {
public:
    c_GAM_w194(s_GAM_rcInit *p);                    // 0x10102ea0
    int _00[101];
};

class c_GAM_w580 : public c_GAM_wnd {
public:
    c_GAM_w580(s_GAM_rcInit *p, int kind);          // 0x100eeb50
    int _00[352];
};

class c_GAM_slotWnd8 {
public:
    void Highlight(int on);                         // 0x100ea0f0
};

class c_GAM_mmMain {
public:
    void ActiveWindow(int id);

    int m_00, m_04;
    c_GAM_w580 *m_08;               // +0x08
    c_GAM_w580 *m_0c;               // +0x0c
    c_GAM_w194 *m_10;               // +0x10
    c_GAM_wnd *m_14;                // +0x14
    c_GAM_w17c *m_18;               // +0x18
    int m_1c, m_20, m_24, m_28;
    int _2c[2];
    int m_34;                       // +0x34
    c_GAM_slotWnd8 *m_38;           // +0x38
};

inline void GAM_StopSnd(s_GAM_snd *s)
{
    if (!s->m_190)
        GAM_1013ac30(s->m_194, 0);
    s->m_190 = 1;
}

// FUNCTION: GAME 0x100ee630
void c_GAM_mmMain::ActiveWindow(int id)
{
    if (id != 1) {
        if (m_08)
            m_08->ClrFlagBits(0x20);
        if (m_14)
            m_14->ClrFlagBits(0x20);
    }
    if (id != 2) {
        if (m_0c)
            m_0c->ClrFlagBits(0x20);
        if (m_14)
            m_14->ClrFlagBits(0x20);
    }
    if (id != 3) {
        c_GAM_w17c *x = m_18;
        if (x) {
            GAM_StopSnd(x->m_174);
            GAM_StopSnd(x->m_178);
            m_18->ClrFlagBits(0x20);
        }
    }
    if (id != 4 && m_10)
        m_10->ClrFlagBits(0x20);
    s_GAM_rcInit s;
    switch (id) {
    case 1:
    case 2:
        if (id == 1) {
            g_10206580 = 3;
            LG(3, "c_MM_Main::ActiveWindow: DPlay8");
        } else {
            g_10206580 = 4;
            LG(3, "c_MM_Main::ActiveWindow: GameSpy");
        }
        if (m_14)
            m_14->ClrFlagBits(0x20);
        if (m_0c && id == 2) {
            m_0c->SetFlagBits(0x20);
            m_38->Highlight(0);
        } else if (m_08 && id == 1) {
            m_08->SetFlagBits(0x20);
            m_38->Highlight(0);
        } else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = m_20;
            s.m_rc.y = m_20;
            s.m_rc.w = g_1071bb58 - m_20 * 2;
            s.m_rc.h = m_28;
            s.m_18 = m_04;
            s.m_1c = m_00;
            s.m_10 = 0;
            c_GAM_w580 *w = new c_GAM_w580(&s, g_10206580);
            w->AddPair((int)GAM_100ee1d0, (int)this);
            if (id == 1) {
                m_08 = w;
                m_38->Highlight(0);
            } else {
                m_0c = w;
                m_38->Highlight(0);
            }
        }
        break;
    case 4:
        if (m_10)
            m_10->SetFlagBits(0x20);
        else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = m_1c;
            s.m_rc.y = m_20;
            s.m_rc.w = m_24;
            s.m_rc.h = m_28;
            s.m_18 = m_04;
            s.m_1c = m_00;
            s.m_10 = 0;
            m_10 = new c_GAM_w194(&s);
        }
        break;
    case 3:
        if (m_18) {
            c_GAM_w17c *y = m_18;
            ((c_GAM_f7f30 *)y->m_174)->Func_100f7f30();
            ((c_GAM_f7f30 *)y->m_178)->Func_100f7f30();
            m_18->SetFlagBits(0x20);
        } else {
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = m_1c;
            s.m_rc.y = m_20;
            s.m_rc.w = m_24;
            s.m_rc.h = m_28;
            s.m_18 = m_04;
            s.m_1c = m_00;
            s.m_10 = 0;
            m_18 = new c_GAM_w17c(&s);
            m_18->AddPair((int)GAM_100ee1d0, (int)this);
        }
        break;
    case 0:
        m_38->Highlight(1);
        break;
    default:
        LG(3, "!c_MM_Main::ActiveWindow: Unknown ID of window");
        break;
    }
    m_34 = id;
}
