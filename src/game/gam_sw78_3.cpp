// Swarm 78: server settings page, filling the controls from the settings record.
#include <windows.h>

int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370

struct s_GAM_rangeCfg { int m_0, m_4, m_8, m_c, m_10, m_14; };

class c_GAM_rangeCtl {
public:
    void GetCfg(s_GAM_rangeCfg *p);                 // 0x10015100
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090
};
class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
};
class c_GAM_editA {
public:
    int SetTextA(const char *s);                    // 0x1000c2e0
};
class c_GAM_nodeEx {
public:
    void SetMode(unsigned int v);                   // 0x1000a700
};
class c_GUI_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};

struct s_GAM_idVal { int m_0, m_4; };
class c_GAM_optPage {
public:
    void SetOpt(unsigned int i, s_GAM_idVal *v, unsigned int n, unsigned int cur); // 0x100fd200
    void SetNames(unsigned int i, s_GAM_idVal *v, unsigned int n, int cur); // 0x100fd0a0
};
class c_GAM_keyDlg {
public:
    void OnCheck(int i, int on);                    // 0x100fcfb0
};

class c_GAM_optDef {
public:
    int _00[2];
    int _08[3];                 // +8: two name/value pairs
    int m_off;                  // +0x14
};
extern c_GAM_optDef g_102065d0[];

struct s_GAM_setDef {
    int m_00;
    int m_04;
    int m_08;                   // kind of control
    int m_0c;
    unsigned int m_10;
    s_GAM_idVal *m_14;
};

struct s_GAM_srvOpt {
    int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20;
    int m_24, m_28, m_2c;
    char m_30[0x15];
    char m_45[0x15];
    char m_5a[0x15];
    char _6f[0x16c - 0x6f];
    int m_16c;
    int m_170;
    int m_174;
    int m_178;
    int m_17c;
};

extern int g_102067d0;
extern int g_102067d4;
extern int g_10206608;
extern int g_1020660c;
extern int g_10206830;
extern int g_10206834;
extern int g_10206848;
extern int g_1020684c;
extern int g_10206860;
extern int g_10206864;
extern int g_10206878;
extern int g_1020687c;

class c_GAM_w88f0 {
public:
    int _000[0x3f];
    c_GAM_nodeEx *m_fc, *m_100, *m_104, *m_108, *m_10c, *m_110, *m_114, *m_118; // +0xfc
    c_GAM_nodeEx *m_11c, *m_120, *m_124, *m_128, *m_12c; // +0x11c
    c_GAM_wndText *m_130, *m_134, *m_138; // +0x130
    c_GAM_rangeCtl *m_13c;          // +0x13c
    c_GAM_rangeCtl *m_140, *m_144, *m_148, *m_14c, *m_150;
    c_GAM_wndText *m_154, *m_158, *m_15c, *m_160, *m_164, *m_168; // +0x154
    int _16c[4];
    c_GAM_editA *m_17c, *m_180, *m_184, *m_188; // +0x17c
    int _18c[0x9b];
    s_GAM_srvOpt *m_3f8;            // +0x3f8
    int m_3fc;                      // +0x3fc
    unsigned int m_400;             // +0x400
    s_GAM_setDef *m_404;            // +0x404

    void InitPass();                                // 0x100fbff0
};

#define GAM_SETRANGE_HL(c, lo, hi, val, step) \
    c->GetCfg(&cfg); \
    cfg.m_8 = hi; \
    cfg.m_4 = lo; \
    cfg.m_10 = 1; \
    cfg.m_14 = step; \
    cfg.m_c = val; \
    c->SetCfg(&cfg);

#define GAM_SETRANGE(c, lo, hi, val, step) \
    c->GetCfg(&cfg); \
    cfg.m_4 = lo; \
    cfg.m_8 = hi; \
    cfg.m_10 = 1; \
    cfg.m_14 = step; \
    cfg.m_c = val; \
    c->SetCfg(&cfg);

// FUNCTION: GAME 0x100fbff0
void c_GAM_w88f0::InitPass()
{
    s_GAM_rangeCfg cfg;
    char buf[16];
    GAM_SETRANGE_HL(m_13c, g_102067d0, g_102067d4, m_3f8->m_24, 1);
    GAM_sprintf(buf, "%d", m_3f8->m_24);
    m_134->SetTextA(buf);
    m_150->GetCfg(&cfg);
    cfg.m_10 = 1;
    cfg.m_8 = g_1020660c;
    cfg.m_4 = g_10206608;
    cfg.m_14 = 1;
    cfg.m_c = m_3f8->m_2c;
    m_150->SetCfg(&cfg);
    GAM_sprintf(buf, "%d", m_3f8->m_2c);
    m_164->SetTextA(buf);
    if (m_3fc == 0 || m_3fc == 1) {
        m_17c->SetTextA(m_3f8->m_30);
        m_180->SetTextA(m_3f8->m_45);
        m_188->SetTextA(m_3f8->m_5a);
    }
    GAM_sprintf(buf, "%d", m_3f8->m_28);
    m_184->SetTextA(buf);
    GAM_SETRANGE(m_140, g_10206830, g_10206834, m_3f8->m_16c, 1);
    GAM_sprintf(buf, "%d", m_3f8->m_16c);
    m_154->SetTextA(buf);
    GAM_SETRANGE(m_144, g_10206848, g_1020684c, m_3f8->m_170, 5);
    GAM_sprintf(buf, "%d", m_3f8->m_170);
    m_158->SetTextA(buf);
    GAM_SETRANGE(m_148, g_10206860, g_10206864, m_3f8->m_174, 10);
    GAM_sprintf(buf, "%d", m_3f8->m_174);
    m_15c->SetTextA(buf);
    GAM_SETRANGE(m_14c, g_10206878, g_1020687c, m_3f8->m_178, 1);
    GAM_sprintf(buf, "%d", m_3f8->m_178);
    m_160->SetTextA(buf);

    m_fc->SetMode(m_3f8->m_18 != 0);
    m_100->SetMode(m_3f8->m_1c != 0);
    m_104->SetMode(m_3f8->m_20 != 0);
    m_108->SetMode(m_3f8->m_0 != 0);
    m_10c->SetMode(m_3f8->m_8 != 0);
    m_110->SetMode(m_3f8->m_4 != 0);
    m_120->SetMode(m_3f8->m_16c != 0);
    m_124->SetMode(m_3f8->m_174 != 0);
    m_128->SetMode(m_3f8->m_178 != 0);
    m_11c->SetMode(m_3f8->m_14 != 0);
    m_12c->SetMode(m_3f8->m_17c != 0);
    if (m_3fc == 1)
        m_118->SetMode(m_3f8->m_10 != 0);
    else
        m_114->SetMode(m_3f8->m_c != 0);

    for (unsigned int i = 0; i < m_400; i++) {
        c_GAM_optDef *d = &g_102065d0[m_404[i].m_0c];
        s_GAM_setDef *e = &m_404[i];
        int val = *(int *)((char *)m_3f8 + d->m_off);
        switch (e->m_08) {
        case 1:
            ((c_GAM_optPage *)this)->SetNames(i, e->m_14, e->m_10, val);
            ((c_GAM_keyDlg *)this)->OnCheck(i, val);
            break;
        case 2:
            ((c_GAM_optPage *)this)->SetOpt(i, (s_GAM_idVal *)d->_08, 2, val);
            ((c_GAM_keyDlg *)this)->OnCheck(i, val);
            break;
        }
    }

    if (m_3fc == 0 || m_3fc == 1) {
        ((c_GUI_hnode *)m_154)->SetHidden(m_3f8->m_16c);
        ((c_GUI_hnode *)m_158)->SetHidden(m_3f8->m_16c);
        ((c_GUI_hnode *)m_15c)->SetHidden(m_3f8->m_174);
        ((c_GUI_hnode *)m_160)->SetHidden(m_3f8->m_178);
        ((c_GUI_hnode *)m_140)->SetHidden(m_3f8->m_16c != 0);
        ((c_GUI_hnode *)m_144)->SetHidden(m_3f8->m_16c != 0);
        ((c_GUI_hnode *)m_148)->SetHidden(m_3f8->m_174 != 0);
        ((c_GUI_hnode *)m_14c)->SetHidden(m_3f8->m_178 != 0);
    }
}
