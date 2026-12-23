// Swarm 55: single game dialog notify handler.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void SNDS_DoTick();
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
extern HANDLE g_1077774c;

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

struct s_GAM_drillInfo {
    int m_id;
    unsigned short *m_name;
    int m_text;
    char *m_thumb;
};

class c_GAM_ctl {
public:
    int GetF4();                                    // 0x10017ee0
    int Func_1000ede0(int i);                       // 0x1000ede0
    int Get108();                                   // 0x1000b430
    int Func_1000b400(int a);                       // 0x1000b400
    void SetTextW(const unsigned short *s);         // 0x10002c40
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};

struct s_GAM_sgSel {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
};

class c_GAM_sgDlg {
public:
    int SaveReg();                                  // 0x100dedf0
    int Notify(int a, int msg, int c, int d);

    int _00[0x13];
    int m_4c;                       // +0x4c
    int _50[0x50];
    c_GAM_ctl *m_190;               // +0x190
    c_GAM_ctl *m_194;               // +0x194
    int _198;
    c_GAM_ctl *m_19c;               // +0x19c
    c_GAM_ctl *m_1a0;               // +0x1a0
    c_GAM_ctl *m_1a4;               // +0x1a4
    int _1a8[2];
    c_GAM_ctl *m_1b0;               // +0x1b0
    c_GAM_ctl *m_1b4;               // +0x1b4
    int *m_1b8;                     // +0x1b8
    s_GAM_sgSel **m_1bc;            // +0x1bc
    s_GAM_drillInfo *m_1c0;         // +0x1c0
    s_GAM_sgSel *m_1c4;             // +0x1c4
};

#define GAM_SG_WEAPON(list, fld, flag)                  \
    {                                                   \
        int has = 0;                                    \
        int s = list->Get108();                         \
        if (s != 0xeeeeeeee) {                          \
            r = list->Func_1000b400(s);                 \
            if (r != 0xabcdef00 && r >= 1000) {         \
                r -= 1000;                              \
                has = 1;                                \
            }                                           \
            m_1c4->fld = r;                             \
            m_1c4->flag = has;                          \
        } else {                                        \
            m_1c4->fld = 0xabcdef00;                    \
            m_1c4->flag = 0;                            \
        }                                               \
    }

// FUNCTION: GAME 0x100deed0
int c_GAM_sgDlg::Notify(int a, int msg, int c, int d)
{
    int r = 1;
    switch (msg) {
    case 0x503:
        if (a == (int)m_190) {
            int i = m_190->Func_1000ede0(m_190->GetF4());
            if (i != -1) {
                SaveReg();
                m_1c4 = (s_GAM_sgSel *)operator new(sizeof(s_GAM_sgSel));
                m_1c4->m_00 = m_1c0[i].m_id;
                m_1c4->m_04 = m_1a0->Func_1000ede0(m_1a0->GetF4());
                GAM_SG_WEAPON(m_1b0, m_0c, m_08)
                GAM_SG_WEAPON(m_1b4, m_14, m_10)
                *m_1bc = m_1c4;
                *m_1b8 = 0xc;
            }
        }
        break;
    case 0x501:
        if (a == (int)m_190) {
            SNDS_DoTick();
            int i = m_190->Func_1000ede0(c);
            if (i != -1) {
                m_19c->SetTextW(WTXT_Get(m_1c0[i].m_text));
                c_GAM_bitmap *bmp = new c_GAM_bitmap(m_1c0[i].m_thumb);
                if (!bmp)
                    return 0;
                s_GUI_bmpSet t;
                t.m_00 = m_4c;
                t.m_04 = bmp;
                t.m_08 = 4;
                m_194->SetBitmap(&t);
                bmp->Release();
            }
        }
        break;
    case 0x101:
        if (a == (int)m_1a4) {
            int i = m_190->Func_1000ede0(m_190->GetF4());
            if (i != 0xeeeeeeee) {
                SaveReg();
                m_1c4 = (s_GAM_sgSel *)operator new(sizeof(s_GAM_sgSel));
                m_1c4->m_00 = m_1c0[i].m_id;
                m_1c4->m_04 = m_1a0->Func_1000ede0(m_1a0->GetF4());
                GAM_SG_WEAPON(m_1b0, m_0c, m_08)
                GAM_SG_WEAPON(m_1b4, m_14, m_10)
                *m_1bc = m_1c4;
                *m_1b8 = 0xc;
            }
        }
        break;
    default:
        return 0;
    }
    return r;
}
