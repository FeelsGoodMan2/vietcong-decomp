// option dialog with key-bound checkboxes: message handler

int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370

struct s_GAM_rangeCfg_s52 {
    int m_00[6];
};
class c_GAM_rangeCtl_s52 {
public:
    void GetCfg(s_GAM_rangeCfg_s52 *p);             // 0x10015100
};
class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
};
class c_GUI_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};
class c_GAM_outer {
public:
    int Func_1000b400(int a);                       // 0x1000b400
};
struct s_GAM_keyEnt {
    int _00[3];
    int m_key;
    int _10[2];
};
struct s_GAM_keyDef {
    int m_off;
    int _04[5];
};
extern s_GAM_keyDef g_102065e4[];

struct s_GAM_keyOpt {
    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24;
    int m_28, m_2c;
    int _30[0x4f];
    int m_16c, m_170, m_174, m_178, m_17c;
};

class c_GAM_keyDlg {
public:
    int OnMsg(void *ctl, unsigned int msg, int a, int b);   // 0x100fb8b0
    void OnCheck(int i, int on);                    // 0x100fcfb0
    int _00[0x3f];
    void *m_fc;                     // +0xfc
    void *m_100;
    void *m_104;
    void *m_108;
    void *m_10c;
    void *m_110;
    void *m_114;
    void *m_118;
    void *m_11c;
    void *m_120;
    void *m_124;
    void *m_128;
    void *m_12c;
    int _130;
    c_GAM_wndText *m_134;           // +0x134
    int _138;
    void *m_13c;
    c_GAM_rangeCtl_s52 *m_140;      // +0x140
    c_GAM_rangeCtl_s52 *m_144;
    c_GAM_rangeCtl_s52 *m_148;
    c_GAM_rangeCtl_s52 *m_14c;
    void *m_150;
    c_GAM_wndText *m_154;           // +0x154
    c_GAM_wndText *m_158;
    c_GAM_wndText *m_15c;
    c_GAM_wndText *m_160;
    c_GAM_wndText *m_164;
    int _168[9];
    void **m_wnd;                   // +0x18c
    int _190[0x9a];
    s_GAM_keyOpt *m_3f8;            // +0x3f8
    int _3fc;
    unsigned int m_num;             // +0x400
    s_GAM_keyEnt *m_ent;
};

// FUNCTION: GAME 0x100fb8b0
int c_GAM_keyDlg::OnMsg(void *ctl, unsigned int msg, int a, int b)
{
    int res = 0;
    char buf[16];
    s_GAM_rangeCfg_s52 cfg;
    switch (msg) {
    case 0x701: {
        for (unsigned int i = 0; i < m_num; i++) {
            if (m_wnd[i] == ctl) {
                int *p = (int *)((char *)m_3f8 + g_102065e4[m_ent[i].m_key].m_off);
                *p = ((c_GAM_outer *)ctl)->Func_1000b400(a);
                OnCheck(i, *p);
                return 1;
            }
        }
        break;
    }
    case 0x201:
        if (ctl == m_fc) {
            m_3f8->m_18 = a == 1;
            res = 1;
        }
        if (ctl == m_100) {
            m_3f8->m_1c = a == 1;
            res = 1;
        }
        if (ctl == m_104) {
            m_3f8->m_20 = a == 1;
            res = 1;
        }
        if (ctl == m_110) {
            m_3f8->m_04 = a == 1;
            res = 1;
        }
        if (ctl == m_108) {
            m_3f8->m_00 = a == 1;
            res = 1;
        }
        if (ctl == m_10c) {
            m_3f8->m_08 = a == 1;
            res = 1;
        }
        if (ctl == m_12c) {
            m_3f8->m_17c = a == 1;
            res = 1;
        }
        if (ctl == m_114) {
            m_3f8->m_0c = a == 1;
            res = 1;
        }
        if (ctl == m_118) {
            m_3f8->m_10 = a == 1;
            res = 1;
        }
        if (ctl == m_11c) {
            m_3f8->m_14 = a == 1;
            res = 1;
        }
        if (ctl == m_120) {
            int on = a == 1;
            ((c_GUI_hnode *)m_140)->SetHidden(on);
            ((c_GUI_hnode *)m_154)->SetHidden(on);
            ((c_GUI_hnode *)m_144)->SetHidden(on);
            ((c_GUI_hnode *)m_158)->SetHidden(on);
            if (a == 1) {
                m_140->GetCfg(&cfg);
                GAM_sprintf(buf, "%d", cfg.m_00[3]);
                m_154->SetTextA(buf);
                m_3f8->m_16c = cfg.m_00[3];
                m_144->GetCfg(&cfg);
                GAM_sprintf(buf, "%d", cfg.m_00[3]);
                m_158->SetTextA(buf);
                m_3f8->m_170 = cfg.m_00[3];
            } else {
                m_3f8->m_16c = 0;
                m_3f8->m_170 = 0;
            }
            res = 1;
        }
        if (ctl == m_124) {
            int on = a == 1;
            ((c_GUI_hnode *)m_148)->SetHidden(on);
            ((c_GUI_hnode *)m_15c)->SetHidden(on);
            if (a == 1) {
                m_148->GetCfg(&cfg);
                GAM_sprintf(buf, "%d", cfg.m_00[3]);
                m_15c->SetTextA(buf);
                m_3f8->m_174 = cfg.m_00[3];
            } else
                m_3f8->m_174 = 0;
            res = 1;
        }
        if (ctl == m_128) {
            int on = a == 1;
            ((c_GUI_hnode *)m_14c)->SetHidden(on);
            ((c_GUI_hnode *)m_160)->SetHidden(on);
            if (a == 1) {
                m_14c->GetCfg(&cfg);
                GAM_sprintf(buf, "%d", cfg.m_00[3]);
                m_160->SetTextA(buf);
                m_3f8->m_178 = cfg.m_00[3];
            } else
                m_3f8->m_178 = 0;
            res = 1;
        }
        break;
    case 0xa01:
    case 0xa02:
        if (ctl == m_150) {
            GAM_sprintf(buf, "%d", a);
            m_164->SetTextA(buf);
            m_3f8->m_2c = a;
            res = 1;
        }
        if (ctl == m_13c) {
            GAM_sprintf(buf, "%d", a);
            m_134->SetTextA(buf);
            m_3f8->m_24 = a;
            res = 1;
        }
        if (ctl == m_140) {
            GAM_sprintf(buf, "%d", a);
            m_154->SetTextA(buf);
            m_3f8->m_16c = a;
            res = 1;
        }
        if (ctl == m_144) {
            GAM_sprintf(buf, "%d", a);
            m_158->SetTextA(buf);
            m_3f8->m_170 = a;
            res = 1;
        }
        if (ctl == m_148) {
            GAM_sprintf(buf, "%d", a);
            m_15c->SetTextA(buf);
            m_3f8->m_174 = a;
            res = 1;
        }
        if (ctl == m_14c) {
            GAM_sprintf(buf, "%d", a);
            m_160->SetTextA(buf);
            m_3f8->m_178 = a;
            res = 1;
        }
        break;
    case 0xd01: {
        for (unsigned int i = 0; i < m_num; i++) {
            if (m_wnd[i] == ctl) {
                int *p = (int *)((char *)m_3f8 + g_102065e4[m_ent[i].m_key].m_off);
                *p = a;
                OnCheck(i, *p);
                return 1;
            }
        }
        break;
    }
    }
    return res;
}
