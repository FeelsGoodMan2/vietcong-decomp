// Swarm 106: inventory, download data and HUD menu.
#include <windows.h>
#include <stdio.h>

struct s_GAM_netCl { int _00; int m_04; };
struct s_GAM_netOwn {
    int m_id;
    unsigned char _04[0x24];
    char m_name[0xcc];                      // +0x28
    s_GAM_netCl *m_f4;
};
struct s_GAM_invSlot { int _00; int m_id; int m_cnt; unsigned char _0c[8]; };
struct s_GAM_wAmmo { short m_type; unsigned char _02[0x32]; };
struct s_GAM_wDefA { unsigned char _00[0xa8]; short m_clip; s_GAM_wAmmo m_ammo[2]; };
struct s_GAM_ammoMax { short _00; short m_max; };
struct s_GAM_invHist { int m_id; int m_4; };

extern s_GAM_ammoMax g_1082f958[];
extern void *g_10830024[0xa0];

class c_GAM_ammoInv {
public:
    void Reload(int slot);                          // 0x10168670
    void SetSlot(int slot, int id);

    void Give(short type, short n)
    {
        if (!m_00 || !m_00->m_f4 || m_00->m_f4->m_04 == 3)
            return;
        m_ammo[type] += n;
        if (m_ammo[type] > g_1082f958[type].m_max)
            m_ammo[type] = g_1082f958[type].m_max;
    }
    void RemoveHist(unsigned char idx)
    {
        --m_num;
        for (unsigned int i = idx; i < m_num; i++)
            m_hist[i] = m_hist[i + 1];
    }

    s_GAM_netOwn *m_00;
    unsigned char _04[0x190];
    short m_ammo[32];                       // +0x194
    int _1d4[3];
    unsigned int m_num;                     // +0x1e0
    s_GAM_invHist m_hist[8];                // +0x1e4
};

// FUNCTION: GAME 0x101690b0
void c_GAM_ammoInv::SetSlot(int slot, int id)
{
    char buf[0x100];

    if (!m_00 || !m_00->m_f4 || m_00->m_f4->m_04 == 3)
        return;
    int &cur = ((s_GAM_invSlot *)this)[slot].m_id;
    int old = cur;
    if (old == id)
        return;
    if (old) {
        if (m_num == 8)
            RemoveHist(0);
        m_hist[m_num].m_id = old;
        m_hist[m_num].m_4 = 0;
    }
    cur = id;
    if (!id)
        return;
    switch (id) {
    default: {
        s_GAM_wDefA *d = (s_GAM_wDefA *)g_10830024[id];
        if (d) {
            Give(d->m_ammo[0].m_type, 1000);
            Give(((s_GAM_wDefA *)g_10830024[id])->m_ammo[1].m_type, 1000);
        }
        Reload(slot);
        break;
    }
    case 0x3b:
        sprintf(buf, "%s [%d] cw_gUS %d slot: %d", m_00->m_name, m_00->m_id, 0x3b, slot);
        Give(19, 1000);
        break;
    case 0x32:
        sprintf(buf, "%s [%d] cw_gVC %d slot: %d", m_00->m_name, m_00->m_id, 0x32, slot);
        Give(23, 1000);
        break;
    }
}

extern unsigned char g_1079ca84[3];
int GAM_1014b800(int a, void *buf, int len, int b, int c);  // 0x1014b800
int GAM_1014b640(int a, void *buf, int len, int b, int c);  // 0x1014b640
__declspec(dllimport) void COM_CreateDirForFile(char *path);
__declspec(dllimport) unsigned long BF_UnloadBF(char *name);

class c_GAM_download {
public:
    int Data(unsigned char *m);
    void Cancel()
    {
        if (m_0) {
            g_1079ca84[0] = 0x80;
            g_1079ca84[1] = 3;
            g_1079ca84[2] = m_idx;
            GAM_1014b800(m_who, g_1079ca84, 3, 1, 0);
        }
        m_state = 5;
    }

    int m_0;
    int m_4;
    unsigned char m_idx;                    // +0x8
    char _09[3];
    int m_who;                              // +0xc
    int m_state;                            // +0x10
    int _14[8];
    char **m_34;                            // +0x34, file names
    unsigned int *m_38;                     // +0x38, file sizes
    unsigned int *m_3c;                     // +0x3c, bytes already on disk
    unsigned int m_40;                      // +0x40, file count
    unsigned int m_44;                      // +0x44, current file
    int _48;
    unsigned int m_4c;                      // +0x4c, bytes of the current file
    int _50;
    FILE *m_54;
    int _58;
    unsigned int m_5c;                      // +0x5c, total received
    int _60;
    unsigned int m_64;                      // +0x64, total size
    float m_68;
    float m_6c;
    int _70;
    char *m_74;                             // +0x74
};

// STUB: GAME 0x1016cd40 total counter kept in another register; emutest OK 24/24
int c_GAM_download::Data(unsigned char *m)
{
    int len = *(int *)(m + 3);

    if (!m_54) {
        if (m_3c[m_44] == m_38[m_44]) {
            m_54 = 0;
            m_44++;
            m_4c = 0;
            if (m_44 == m_40) {
                m_state = 5;
                goto ack;
            }
        }
        SetFileAttributesA(m_34[m_44], 0x80);
        COM_CreateDirForFile(m_34[m_44]);
        BF_UnloadBF(m_34[m_44]);
        if (!m_3c[m_44]) {
            m_54 = fopen(m_34[m_44], "wb");
            m_4c = 0;
        } else {
            m_54 = fopen(m_34[m_44], "r+b");
            if (fseek(m_54, m_3c[m_44], 0)) {
                Cancel();
                return len + 7;
            }
            m_4c = m_3c[m_44];
        }
        if (!m_54) {
            Cancel();
            return 0;
        }
        m_74 = m_34[m_44];
    }
    fwrite(m + 7, 1, len, m_54);
    m_5c += len;
    m_4c += len;
    m_6c = m_68 / ((float)m_5c / m_64);
    if (m_4c == m_38[m_44]) {
        fclose(m_54);
        m_54 = 0;
        m_44++;
        m_4c = 0;
        if (m_44 == m_40)
            m_state = 5;
    } else if (m_4c > m_38[m_44]) {
        Cancel();
    }
ack:
    g_1079ca84[0] = 0x81;
    g_1079ca84[1] = 2;
    g_1079ca84[2] = m_idx;
    GAM_1014b640(m_who, g_1079ca84, 3, 1, 0);
    return len + 7;
}

__declspec(dllimport) unsigned short *WTXT_Get(int id);

struct s_GAM_vtxC { float x, y, z, rhw; unsigned long col; };
struct s_GAM_menuT {
    int m_0;
    unsigned short m_4[0x40];
    float m_84;
    unsigned long m_88;
    unsigned long m_8c;
};

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, int n, int fmt, int type, int a, int b, int c, int d);   // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int Get(int what);                                                 // +0xec
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65();
    virtual void Text(float x, float y, int flags, float sx, float sy,
                      unsigned long col, unsigned short *s);                            // +0x108
    virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70();
    virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75();
    virtual void SetTexture(int t);                                                     // +0x130
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_hudTxtR { int m_0; unsigned short *m_4; int m_8; unsigned long m_c; float m_10; float m_14; };
extern float g_10723310, g_10762b00;
extern float g_10209660, g_10209664, g_10209668;
extern float g_107414b8, g_107414bc, g_107414c0;
extern float g_1020966c, g_10209670, g_10209680;
extern float g_107633ec, g_107633f4, g_1071d070;
extern s_GAM_menuT *g_107620f0;
extern unsigned long g_10776d18, g_107703c0;
extern int g_1077743c, g_10777440, g_10777444, g_10777448;
extern s_GAM_vtxC g_107633f8[];
extern s_GAM_vtxC g_1076b5a0[];
extern s_GAM_hudTxtR g_1071db90[];

void GAM_HudMenuBuild();                            // 0x1011f4d0

// FUNCTION: GAME 0x1011fec0
void GAM_1011fec0(s_GAM_menuT *p)
{
    if (!p)
        return;
    unsigned int w = (unsigned int)g_10723310;
    if (w <= 640) {
        g_107414b8 = g_10762b00 + g_10209660;
        g_1020966c = (float)w - g_10209660 * 2.0f;
    } else if (w <= 1024) {
        g_107414b8 = g_10762b00 + g_10209664;
        g_1020966c = (float)w - g_10209664 * 2.0f;
    } else {
        g_107414b8 = g_10762b00 + g_10209668;
        g_1020966c = (float)w - g_10209668 * 2.0f;
    }
    g_107414bc = (g_107414c0 - g_10209670) * 0.5f;
    g_107633ec = (float)g_1077748c->Get(0);
    g_107633f4 = (float)g_1077748c->Get(4);
    g_107620f0 = p;
    g_1071d070 = (g_10209680 - g_107633ec) * 0.5f;
    g_10776d18 = (p->m_88 & 0xffffff) - ((int)(p->m_84 * -255.0f) << 24);
    unsigned long col = p->m_8c;
    g_107703c0 = ((int)((float)(col >> 24) * p->m_84) << 24) + (col & 0xffffff);
    g_1077743c = 0;
    g_10777440 = 0;
    g_10777444 = 0;
    g_10777448 = 0;
    GAM_HudMenuBuild();
    g_1077748c->SetTexture(0);
    if (g_1077743c > 1)
        g_1077748c->Draw(g_1076b5a0, g_1077743c / 2, 0x44, 2, 0, 3, 0, 1);
    if (g_10777440 > 2)
        g_1077748c->Draw(g_107633f8, g_10777440 / 3, 0x44, 4, 0, 3, 0, 1);
    for (g_10777444--; g_10777444 >= 0; g_10777444--) {
        g_1077748c->Text(g_1071db90[g_10777444].m_10, g_1071db90[g_10777444].m_14,
                         g_1071db90[g_10777444].m_8, 1.0f, 1.0f, g_1071db90[g_10777444].m_c,
                         g_1071db90[g_10777444].m_4);
    }
}
