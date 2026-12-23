// Swarm 49: menu music, HUD text writer setup, splash screen and dialog layout.
#include <windows.h>
#include <string.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_MutexRead(void *m, int *out);               // 0x10023be0
int GAM_10023a30();                                 // 0x10023a30
unsigned int GAM_Random(unsigned int n);            // 0x10023ce0
int GAM_10023b80(void *h, int i, int *key, void *out); // 0x10023b80
int GAM_10023ba0(void *h, int key);                 // 0x10023ba0
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

struct s_GAM_orbInit {
    void *m_0;
    int m_4, m_8, m_c;
};

class c_GAM_music {
public:
    c_GAM_music(s_GAM_orbInit *a);                  // 0x10110c30
    ~c_GAM_music();                                 // 0x10110d60

    int _00[21];
};

extern int g_1071bbd0;
extern unsigned int g_1071bbd4;
extern void *g_1071bb00;
extern c_GAM_music *g_1071baac;
extern c_GAM_music *g_1071bb6c;
extern unsigned int g_1071baa8;
extern int g_1071bae4;

// FUNCTION: GAME 0x100e3cb0
void GAM_100e3cb0()
{
    if (g_1071bbd0 && !(g_1071bbd4 & 0x20)) {
        int n;
        if (!GAM_MutexRead(g_1071bb00, &n) && n) {
            if (g_1071bbd4 & 2) {
                if (g_1071baac)
                    delete g_1071baac;
                g_1071baac = g_1071bb6c;
            }
            g_1071baa8 = GAM_10023a30() + (GAM_Random(40) + 40) * 1000;
            unsigned int i = GAM_Random(n);
            if (i == (unsigned int)g_1071bae4 && ++i >= (unsigned int)n)
                i = 0;
            int key;
            void *val;
            g_1071bae4 = i;
            GAM_10023b80(g_1071bb00, i, &key, &val);
            s_GAM_orbInit s;
            GAM_ZeroMem(&s, sizeof(s));
            s.m_0 = val;
            s.m_c = 3000;
            g_1071bb6c = new c_GAM_music(&s);
            GAM_10023ba0(g_1071bb00, key);
            g_1071bbd4 |= 2;
        }
    }
}

class c_GAM_viewCfg {
public:
    c_GAM_viewCfg();                                // 0x10128210
    ~c_GAM_viewCfg();                               // 0x10128280
    void Set00(int v);                              // 0x10127b70
    void Set04(int v);                              // 0x10127b80
    void Set08(int v);                              // 0x101120e0
    void Set0c(int v);                              // 0x10127b90
    void Set10(int v);                              // 0x10127ba0
    void Set14(int v);                              // 0x100060f0
    void Set18(int v);                              // 0x10127bb0
    void Set1c(int v);                              // 0x10127bc0
    void Set20(float a, float b);                   // 0x10127bd0
    void Set38(int v);                              // 0x10127bf0
    void Set3c(int v);                              // 0x10127c00
    void Set4c(int v);                              // 0x10127c10
    void Set50(int v);                              // 0x10127c20

    int _00[21];
};

class c_GAM_drv {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Fill(int x0, int y0, int x1, int y1, int a, int b, int c); // +0x28
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual unsigned int GetW();                    // +0x3c
    virtual unsigned int GetH();                    // +0x40
};

extern c_GAM_viewCfg *g_10777378;
extern c_GAM_drv *g_1077748c;

struct s_GAM_twInit {
    int m_00[12];
};

// FUNCTION: GAME 0x101c0330
void SC_HUD_TextWriterInit(s_GAM_twInit *p)
{
    if (g_10777378)
        delete g_10777378;
    g_10777378 = new c_GAM_viewCfg;
    if (g_10777378) {
        g_10777378->Set00(p->m_00[0]);
        g_10777378->Set04(p->m_00[1]);
        g_10777378->Set08(p->m_00[2]);
        g_10777378->Set0c(p->m_00[3]);
        g_10777378->Set10(p->m_00[4]);
        g_10777378->Set14(p->m_00[5]);
        g_10777378->Set18(p->m_00[6]);
        g_10777378->Set1c(p->m_00[7]);
        g_10777378->Set38(p->m_00[10]);
        g_10777378->Set3c(p->m_00[11]);
        g_10777378->Set4c(p->m_00[8]);
        g_10777378->Set50(p->m_00[9]);
        g_10777378->Set20((float)g_1077748c->GetW(), (float)g_1077748c->GetH());
    }
}

class c_ske_stream;
struct s_NOD;
class c_POS;
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *par, c_POS *p, unsigned long f);
__declspec(dllimport) void *EQP_LoadFile(char *name);

class c_MANM_Animation {
public:
    c_MANM_Animation(char *name);                   // 0x10033530

    int _00[3];
};

struct s_GAM_animHdr {
    int _00[2];
    float m_08;
    unsigned int m_0c;
};

struct s_GAM_animStream {
    s_GAM_animHdr *m_00;
};

struct s_GAM_plbSlot {
    s_NOD *m_00;
    int m_04;
};

extern s_GAM_plbSlot g_106c61dc[];

class c_GAM_10803618 {
public:
    float Func_101ad300(char *name, unsigned int plb, char *eqp, char *anm);
    void Func_101ad280();                           // 0x101ad280

    int _00[21];
    int m_54;                       // +0x54
    int m_58;                       // +0x58
    int m_5c;                       // +0x5c
    float m_60;                     // +0x60
    int _64[284];
    s_GAM_animStream *m_4d4;        // +0x4d4
    int _4d8;
    s_NOD *m_4dc;                   // +0x4dc
    void *m_4e0;                    // +0x4e0
    c_MANM_Animation *m_4e4;        // +0x4e4
};

// FUNCTION: GAME 0x101ad300
float c_GAM_10803618::Func_101ad300(char *name, unsigned int plb, char *eqp, char *anm)
{
    if (!BF_FileExist(name)) {
        COM_message("s_GAM_FPV::DoForceAnim('%s') : file not found", name);
        return 0.0f;
    }
    if (plb > 0x40) {
        COM_message("s_GAM_FPV::DoForceAnim() : plb_id (%d) out of range (max is %d)", plb, 0x40);
        return 0.0f;
    }
    Func_101ad280();
    m_4d4 = (s_GAM_animStream *)SKE_LoadAnimData(name);
    if (!m_4d4)
        return 0.0f;
    if (!m_54) {
        m_54 = 1;
        m_5c = 0;
        m_60 = 0.2f;
        m_58 = 5;
    }
    if (g_106c61dc[plb].m_00 && eqp) {
        m_4dc = BES_NOD_Duplicate(g_106c61dc[plb].m_00, 0, 0, 0);
        m_4e0 = EQP_LoadFile(eqp);
    }
    if (anm)
        m_4e4 = new c_MANM_Animation(anm);
    s_GAM_animStream *s = m_4d4;
    return (s->m_00->m_0c - 1) / s->m_00->m_08;
}

class c_GAM_bitmap {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(char *name);                       // 0x100055c0
    c_GAM_bitmap(c_GAM_bitmap *src);                // 0x10005630
    void Release();                                 // 0x100054f0
    void Set14(int v);                              // 0x100060f0
    void GetRange(int *a, int *b);                  // 0x10006500
    void Func_10005b00(int a, int b, int c, int d); // 0x10005b00
    void MulAlpha(int x0, int y0, int x1, int y1, unsigned char al); // 0x10005ea0

    int _00[8];
};

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    void *m_18;                     // +0x18
    int m_1c;                       // +0x1c
    void *m_20;                     // +0x20
    void *m_24;                     // +0x24
};

class c_GAM_wndB {
public:
    virtual void v0();
    virtual void SetText(const unsigned short *s);  // +0x04
    virtual void v2();
    virtual void v3();
    virtual void Move(int x, int y);                // +0x10
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void Func_100028c0();                           // 0x100028c0
    void SetTextW(const unsigned short *s);         // 0x10002c40
};

class c_GAM_w8198 : public c_GAM_wndB {
public:
    c_GAM_w8198(s_GAM_rcInit *p);                   // 0x1000c0b0
    void Resize(unsigned int n);                    // 0x1000c240
    void SetTextA(const char *s);                   // 0x1000c2e0
    void SetChar(char c);                           // 0x1000c4a0

    int _04[64];
    int m_104;                      // +0x104
    int _108[9];
};

class c_GAM_w80e8 : public c_GAM_wndB {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0

    int _04[81];
};

extern char g_1071c57c[];
extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;
void GAM_10103990();                                // 0x10103990

class c_GAM_joinDlg {
public:
    void Layout();
    void Done(int a, int b);

    int _00[5];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    int _1c;
    void *m_20;                     // +0x20
    int _24[51];
    c_GAM_wndB *m_f0;               // +0xf0
    c_GAM_w80e8 *m_f4;              // +0xf4
    int _f8[2];
    c_GAM_w8198 *m_100;             // +0x100
    s_GAM_box m_104;                // +0x104
    s_GAM_box m_114;                // +0x114
    s_GAM_box m_124;                // +0x124
    s_GAM_box m_134;                // +0x134
    s_GAM_box m_144;                // +0x144
    c_GAM_bitmap *m_154;            // +0x154
};

// FUNCTION: GAME 0x101044a0
void c_GAM_joinDlg::Layout()
{
    if (!m_154)
        m_154 = new c_GAM_bitmap("G\\Textures\\GUI\\gamespy_logo.tga");
    m_104.x = (int)(m_14 - g_1071bac0) / 2;
    m_104.y = m_18 - (g_1071bb50 * 2 + 2) - g_1071bafc;
    m_104.w = g_1071bac0;
    m_104.h = g_1071bafc;
    m_114 = m_104;
    m_114.x = m_14 - g_1071bb50 * 2 - m_114.w + 2;
    int w, h;
    m_154->GetRange(&w, &h);
    m_124.x = g_1071bb50;
    m_124.y = m_18 - g_1071bb50 - h;
    m_124.w = w;
    m_124.h = h;
    m_134.x = g_1071bb50;
    m_134.y = g_1071bb50;
    m_134.w = m_14 - g_1071bb50 * 2;
    m_134.h = m_104.y - g_1071bb50 * 2;
    m_144 = m_104;
    m_144.x = m_124.x + g_1071bb50 + w + 1;
    m_144.w = g_1071bac0 * 2;
}

// FUNCTION: GAME 0x10104200
void c_GAM_joinDlg::Done(int a, int b)
{
    if (b) {
        s_GAM_rcInit s;
        GAM_ZeroMem(&s, sizeof(s));
        s.m_1c = (int)m_20;
        s.m_10 = 0;
        s.m_18 = this;
        s.m_20 = (void *)GAM_10103990;
        s.m_24 = this;
        if (!m_100) {
            s.m_rc = m_144;
            m_100 = new c_GAM_w8198(&s);
            m_100->SetText(WTXT_Get(0x1832));
            m_100->Resize(0x14);
            m_100->SetTextA(g_1071c57c);
            m_100->SetChar(0x2a);
        } else
            m_100->SetFlagBits(0x20);
        m_100->Func_100028c0();
        if (!m_f4) {
            s.m_rc = m_114;
            m_f4 = new c_GAM_w80e8(&s);
            m_f4->SetTextW(WTXT_Get(0x181b));
        } else
            m_f4->SetFlagBits(0x20);
        m_f0->Move(m_114.x - g_1071bb50 - g_1071bac0 - 1, m_114.y);
        if (a) {
            m_f0->SetFlagBits(0x20);
            if (!m_100->m_104)
                m_f0->SetFlagBits(0x40);
            else
                m_f0->ClrFlagBits(0x40);
        } else
            m_f0->ClrFlagBits(0x20);
    } else {
        if (m_100)
            m_100->ClrFlagBits(0x20);
        if (m_f4)
            m_f4->ClrFlagBits(0x20);
        Layout();
        m_f0->Move(m_104.x, m_104.y);
        m_f0->ClrFlagBits(0x40);
        if (a)
            m_f0->SetFlagBits(0x20);
        else
            m_f0->ClrFlagBits(0x20);
    }
}

class c_GAM_pair {
public:
    void GetPos(int *a, int *b);                    // 0x10003030
    int Func_100110c0();                            // 0x100110c0
};

class c_GAM_resNode {
public:
    int SetRes(c_GAM_bitmap *r, unsigned int i);    // 0x1000a000
};

extern int g_1071bab0;
extern int g_1071bb94[6];
extern int g_1071bb0c[6];
extern c_GAM_bitmap *g_1071bb38[6];
extern c_GAM_resNode *g_1071bb70[6];
extern int g_1071baf0;
extern c_GAM_pair *g_1071bad4;
extern int g_1071bb30;
extern unsigned long g_1071bb64;
extern int g_1071badc;
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long p);
int GAM_MusicTick();                                // 0x100e3e50

// STUB: GAME 0x100e55d0 second load of the reused y when the window size is not used
int GG_SPLASH_DoTick()
{
    unsigned int t = GAM_10023a30();
    if (g_1071bab0 == 1) {
        for (unsigned int i = 0; i < 6; i++) {
            if ((unsigned int)g_1071bb94[i] > t)
                g_1071bb0c[i] = -1;
            else
                g_1071bb0c[i] = (t - g_1071bb94[i]) / 5;
            if (g_1071bb0c[i] > 0 && g_1071bb0c[i] < 0x10b) {
                c_GAM_bitmap *b = new c_GAM_bitmap(g_1071bb38[i]);
                g_1071bb0c[i]++;
                int w, h;
                g_1071bb38[i]->GetRange(&w, &h);
                w = w / 16 + 1;
                h = h / 16 + 1;
                for (unsigned int x = 0; x < 16; x++) {
                    for (unsigned int y = 0; y < 16; y++) {
                        int a = g_1071bb0c[i] + y * 2 + x * 3 - 75;
                        if (a < 0)
                            a = 0;
                        else if (a > 0xc0)
                            a = 0xc0;
                        b->MulAlpha(x * w, y * h, (x + 1) * w, (y + 1) * h, a);
                    }
                }
                g_1071bb70[i]->SetRes(b, 0);
                b->Release();
            }
        }
    }
    if (g_1071baf0) {
        int x, y;
        g_1071bad4->GetPos(&x, &y);
        int w, h;
        if (x) {
            w = g_1077748c->GetW();
            h = g_1077748c->GetH();
        } else {
            w = y;
            h = y;
        }
        g_1077748c->Fill(0, 0, x, h, 1, 0, 0);
        if (x + g_1071bb30 < w)
            g_1077748c->Fill(x + g_1071bb30, 0, w, h, 1, 0, 0);
        g_1071baf0--;
    }
    g_1071bad4->Func_100110c0();
    if (g_1071bb64 != -1)
        SNDS_Player_RenderFrame(g_1071bb64);
    GAM_MusicTick();
    return g_1071badc;
}
