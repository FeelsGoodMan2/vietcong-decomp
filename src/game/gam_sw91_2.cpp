// Swarm 91, part 2: draws the heads-up display.
#include <windows.h>
#include <math.h>
#include <string.h>

struct s_INP_UniControl;
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) float INP_UC_GetStatus(s_INP_UniControl *u);

class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0)
    virtual void V04(); virtual void V05(); virtual void V06();
    virtual void TextBegin();                       // +0x1c
    virtual void TextEnd();                         // +0x20
    virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();                    // +0x3c
    virtual unsigned int GetH();                    // +0x40
    virtual void V17(); virtual void V18(); virtual void V19();
    VX4(20) VX4(24) VX4(28)
    virtual void V32();
    virtual void GetView(float *x, float *y, float *w, float *h); // +0x84
    virtual void V34(); virtual void V35();
    VX4(36) VX4(40) VX4(44)
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51();
    VX4(52) VX4(56) VX4(60)
    virtual float TextW(int font, float sx, unsigned short *text); // +0x100
    virtual void V65();
    virtual void PrintW(float x, float y, int font, float sx, float sy, unsigned long col, unsigned short *text); // +0x108
};
extern c_GAM_drv8 *g_1077748c;

struct s_GAM_vtx { float x, y, z, w; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};

struct s_GAM_mpPl { int _00[0x3d]; void *m_f4; int _f8[0xb9c]; int m_2f68; };
struct s_GAM_seat91 { int _00[0x1a]; int m_68; };
class c_GAM_player {
public:
    int IsDead();                                   // 0x1018cc80
    int UseText(unsigned short *out);               // 0x101b5a80
    int _00[5];
    int m_14;                       // +0x14 0 on foot, 1 and 2 in a seat
    int _18;
    s_GAM_seat91 *m_1c;
    int _20[0x2a];
    unsigned int m_c8;
    int _cc[0x10];
    s_GAM_mpPl *m_10c;              // +0x10c
    int _110[0x29c];
    float m_b80;
};
extern c_GAM_player *g_1080d458;

class c_GAM_flash91 {
public:
    void Draw();                                    // 0x10126e80
    int _00[4];
};
struct s_GAM_flashes { unsigned int m_num; c_GAM_flash91 m_4[1]; };
class c_HUD_MenuS {
public:
    void Draw();                                    // 0x101177b0
    unsigned int m_0;
};
class c_GAM_hudMark {
public:
    void Draw();                                    // 0x1011b1f0
    int _0;
};
class c_GAM_threatList {
public:
    int Check(s_GAM_mpPl *self, int type);          // 0x10127300
    int _0;
};
class c_GAM_radio {
public:
    int CanCall(c_GAM_player *p);                   // 0x100c5c80
    int _0;
};
class c_GAM_mapCtl {
public:
    void RenderHud();                               // 0x1014f2c0
    int _0;
};
class c_GAM_wmenu91 {
public:
    void Draw();                                    // 0x1011e990
    int m_0; int _4; float m_8;
};
class c_GAM_cursor {
public:
    unsigned int Get04();                           // 0x10102d30
    int _0[6]; float m_18;
};
class c_GAM_chatIn {
public:
    void Draw();                                    // 0x1013e650
    int _0;
};
class c_GAM_voting12 {
public:
    void Draw();                                    // 0x1013f640
    int _0;
};
class c_GAM_kickDlg {
public:
    void Draw();                                    // 0x1013f150
    int _0;
};
class c_GAM_objective {
public:
    void Draw();                                    // 0x1011e630
    int _0;
};
class c_GAM_spectator {
public:
    void Draw();                                    // 0x10147230
    int _0;
};
struct s_GAM_mpInfo { int _00[0x65]; };
class c_GAM_loadOut {
public:
    void Clear04();                                 // 0x1013b800
    int _00[0x20];
};
class c_GAM_joinMenu {
public:
    int GetInfo(s_GAM_mpInfo *out);                 // 0x1013d530
    int GetLoadOut(c_GAM_loadOut *out);             // 0x1013d5a0
    int _0;
};
struct s_GAM_text91 { float m_0, m_4, m_8, m_c; int m_10; unsigned short *m_14; unsigned long m_18; };
struct s_GAM_textArr {
    __forceinline s_GAM_text91 *Get(int i) { return i >= 0 && i < m_4 ? &m_0[i] : 0; }
    s_GAM_text91 *m_0;
    int m_4;
};
struct c_GAM_viewCfg { int _00[3]; float m_c, m_10; int _14[0xb]; s_GAM_textArr m_40; };
struct s_GAM_icon;

extern float g_10762b00, g_107632d8, g_10723310, g_107414c0; // view: x, y, width, height
extern int g_10777d28, g_10777d2c, g_107776d0, g_10779290, g_10777324, g_1077732c, g_10777344, g_10777858, g_10777f70, g_10777d94;
extern unsigned int g_10777d30;
extern s_GAM_flashes g_10723318;
extern unsigned char g_107c0f44;
extern int g_107c0f58;
extern s_GAM_mpPl *g_107c0fa0;
extern c_HUD_MenuS g_1071dad0, g_10768790;
extern c_GAM_hudMark g_1071d7e8;
extern int g_106b4548, g_106b455c, g_1020da7c;
extern c_GAM_threatList g_107620f8;
extern c_GAM_wmenu91 g_1075cda0;
extern float g_10777484, g_10777488;
extern c_GAM_radio g_106adef0;
extern float g_10777334, g_1075c278, g_10777438, g_10777348, g_1077734c;
extern int g_1071d880[];
extern int g_10762afc;
extern float g_1077735c[6];
extern c_GAM_mapCtl g_107bdcd4;
extern c_GAM_cursor g_10778120;
extern int g_107967f0, g_107967fc;
extern c_GAM_chatIn g_10794330;
extern c_GAM_voting12 g_1079ca30;
extern c_GAM_kickDlg g_10797180;
extern unsigned int g_107632ec;
extern s_GAM_icon g_10776470;
extern c_GAM_objective g_10770e58;
extern s_INP_UniControl g_10777bf0;
extern c_GAM_joinMenu g_107965d8;
extern int g_1075cd8c;
extern c_GAM_viewCfg *g_10777378;
extern c_GAM_spectator g_107ae320;

int GAM_CreditsDraw();                              // 0x100361a0
void GAM_DrawFade(float dt);                        // 0x101162a0
void GAM_1011a360(int a);                           // 0x1011a360
void GAM_DrawFadeText();                            // 0x10115f60
void GAM_HudCrosshair(c_GAM_player *p, int hide);   // 0x10112f80
void GAM_10114830(c_GAM_player *p, float a);        // 0x10114830
void GAM_MapMarks(c_GAM_player *me, float a, int only); // 0x10114530
void GAM_10114b90();                                // 0x10114b90
void GAM_10114d80(c_GAM_player *p);                 // 0x10114d80
void GAM_101269f0(float a, int b);                  // 0x101269f0
void GAM_DrawStance(c_GAM_player *p, int up);       // 0x10126be0
void GAM_HudAmmo(c_GAM_player *p, int big);         // 0x10113890
void GAM_HudHealth(c_GAM_player *p, float dt);      // 0x10113580
void GAM_10115700(c_GAM_player *p);                 // 0x10115700
void GAM_TipObjectives(float x, float y, float w, float alpha); // 0x1011d500
void GAM_1011d8e0(float x, float y, float w, float alpha, int *ids, int num); // 0x1011d8e0
void GAM_DrawGroup(c_GAM_player *p);                // 0x1011ad10
int GAM_10125fc0(s_GAM_icon *list, unsigned int num); // 0x10125fc0
int GAM_ShowScore();                                // 0x10125ac0
void GAM_1011fec0(s_GAM_mpInfo *p);                 // 0x1011fec0
void GAM_101264c0(float dt, c_GAM_loadOut *p);      // 0x101264c0
void GAM_101160b0();                                // 0x101160b0
void GAM_1011e260(int a);                           // 0x1011e260
void GAM_DrawCorner(float a);                       // 0x10126700
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70
void GAM_HudState();                                // 0x10115aa0

// STUB: GAME 0x10116400 frame layout; emutest OK 155/164 branches
void GAM_10116400(c_GAM_player *p, float dt)
{
    unsigned short text[256];
    s_GAM_vtx v[6];
    s_GAM_quadW q;
    unsigned int i;
    int hide, r, type, ammo;
    float a;
    g_1077748c->GetView(&g_10762b00, &g_107632d8, &g_10723310, &g_107414c0);
    if (g_10777d2c == 8)
        GAM_CreditsDraw();
    if (p) {
        for (i = 0; i < g_10723318.m_num; i++)
            g_10723318.m_4[i].Draw();
    }
    if (g_10777d28 == 1 && (g_107c0f44 & 8) && g_107c0fa0 && g_107c0fa0->m_f4)
        GAM_DrawFade(dt);
    if (p && (p->m_c8 & 0x20000) && !g_10777d30) {
        g_1071dad0.Draw();
        return;
    }
    hide = g_10777d28 == 1 && (g_107c0f44 & 4) ? 1 : 0;
    if (g_106b4548 || g_10777d28 == 1)
        GAM_1011a360(0);
    COM_EXCP_SetProc(0, 0x836);
    GAM_DrawFadeText();
    if (!g_107776d0) {
        COM_EXCP_SetProc(0, 0x837);
        if (p) {
            if (!p->IsDead()) {
                COM_EXCP_SetProc(0, 0x838);
                GAM_HudCrosshair(p, hide);
                COM_EXCP_SetProc(0, 0x839);
                if (!p->m_14) {
                    if (!hide && !g_106b455c) {
                        r = 0;
                        goto map;
                    }
                    if (g_1020da7c != 2) {
                        switch (p->m_10c->m_2f68) {
                        case 4:
                        case 0x18:
                            type = 2;
                            break;
                        case 5:
                        case 0x19:
                            type = 3;
                            break;
                        default:
                            goto nomap;
                        }
                        r = g_107620f8.Check(p->m_10c, type);
                        if (r) {
                        map:
                            if (!g_1075cda0.m_0)
                                a = 1.0f;
                            else
                                a = 1.0f - g_1075cda0.m_8;
                            COM_EXCP_SetProc(0, 0x83a);
                            GAM_10114830(p, a);
                            COM_EXCP_SetProc(0, 0x83b);
                            GAM_MapMarks(p, a, r);
                        }
                    }
                }
            nomap:
                COM_EXCP_SetProc(0, 0x83c);
                GAM_10114b90();
                COM_EXCP_SetProc(0, 0x83d);
                GAM_10114d80(p);
                COM_EXCP_SetProc(0, 0x83e);
                if (!g_1077732c && p->UseText(text))
                    g_1077748c->PrintW((g_10777488 - g_1077748c->TextW(0, 1.0f, text)) * 0.5f, g_10777484 - 30.0f, 0, 1.0f, 1.0f, 0xc8ffffff, text);
                if (g_1020da7c == 2) {
                    r = g_106adef0.CanCall(p);
                    if (r)
                        GAM_101269f0(0, r);
                    if (p->m_c8 & 0x10000)
                        GAM_DrawStance(p, r);
                } else if (p->m_c8 & 0x20000000)
                    GAM_101269f0(p->m_b80, 0);
            }
            COM_EXCP_SetProc(0, 0x83f);
            switch (p->m_14) {
            case 0:
                ammo = 1;
                break;
            case 3:
            case 4:
                ammo = 0;
                break;
            case 1:
            case 2:
                ammo = p->m_1c->m_68;
                break;
            default:
                ammo = hide;
                break;
            }
            if (g_106b455c != 2 && !hide) {
                if (ammo)
                    GAM_HudAmmo(p, 0);
                COM_EXCP_SetProc(0, 0x840);
                GAM_HudHealth(p, dt);
            } else if (ammo)
                GAM_HudAmmo(p, 1);
            COM_EXCP_SetProc(0, 0x841);
            if (!hide)
                GAM_10115700(p);
        }
        COM_EXCP_SetProc(0, 0x842);
        if (g_10777334 > 0.0f)
            GAM_TipObjectives(g_10762b00 + 30.0f, g_107632d8 + 30.0f, 600.0f, g_10777334);
        COM_EXCP_SetProc(0, 0x844);
        if (g_1075c278 > 0.0f && !g_10777d30)
            GAM_1011d8e0((g_10723310 - 480.0f) * 0.5f + g_10762b00, g_107414c0 * 0.2f + g_107632d8, 480.0f, g_1075c278, g_1071d880, g_10762afc);
        COM_EXCP_SetProc(0, 0x845);
        COM_EXCP_SetProc(0, 0x846);
        g_1071dad0.Draw();
        COM_EXCP_SetProc(0, 0x847);
        g_10768790.Draw();
        COM_EXCP_SetProc(0, 0x848);
        g_1071d7e8.Draw();
        COM_EXCP_SetProc(0, 0x849);
        if (g_1080d458) {
            if (g_1071dad0.m_0 > 0 && g_1071dad0.m_0 <= 5)
                GAM_DrawGroup(g_1080d458);
            else {
                for (i = 0; i < 6; i++) {
                    if (g_1077735c[i] > 0.0f) {
                        GAM_DrawGroup(g_1080d458);
                        break;
                    }
                }
            }
        }
        COM_EXCP_SetProc(0, 0x84a);
        g_107bdcd4.RenderHud();
        COM_EXCP_SetProc(0, 0x84b);
        g_1075cda0.Draw();
        COM_EXCP_SetProc(0, 0x84c);
        if (g_10778120.Get04() == 4 && !(g_10778120.m_18 > 0.0f) && g_107967f0 && !(g_107c0f44 & 8))
            g_1077748c->PrintW((g_10777488 - g_1077748c->TextW(0, 1.0f, WTXT_Get(0x43d))) * 0.5f, g_10777484 - 30.0f, 0, 1.0f, 1.0f, 0xc8ffffff, WTXT_Get(0x43d));
        COM_EXCP_SetProc(0, 0x84d);
        g_10794330.Draw();
        g_1079ca30.Draw();
        g_10797180.Draw();
        COM_EXCP_SetProc(0, 0x84e);
        if (g_107632ec)
            GAM_10125fc0(&g_10776470, g_107632ec);
        COM_EXCP_SetProc(0, 0x84f);
    }
    COM_EXCP_SetProc(0, 0x843);
    g_10770e58.Draw();
    COM_EXCP_SetProc(0, 0x850);
    if (g_10777d28 == 1 && (INP_UC_GetStatus(&g_10777bf0) != 0.0f || g_10777f70 || (g_10777d28 == 1 && g_10777d94)))
        g_107967fc = GAM_ShowScore();
    else
        g_107967fc = 0;
    COM_EXCP_SetProc(0, 0x851);
    s_GAM_mpInfo info;
    if (g_107965d8.GetInfo(&info)) {
        GAM_1011fec0(&info);
        COM_EXCP_SetProc(0, 0x852);
        c_GAM_loadOut lo;
        memset(&lo, 0, sizeof lo);
        if (g_107965d8.GetLoadOut(&lo))
            GAM_101264c0(dt, &lo);
        COM_EXCP_SetProc(0, 0x82a67a);
        lo.Clear04();
    }
    COM_EXCP_SetProc(0, 0x853);
    GAM_101160b0();
    if ((g_10777858 == 2 || g_10777858 == 1) && !g_10777324)
        GAM_1011e260(g_107776d0 || g_10779290 ? 1 : 0);
    g_1077734c -= dt;
    switch (g_10777344) {
    case 0:
        if (!(g_1077734c > 0.0f))
            goto nocorner;
        a = g_1077734c < 1.0f ? g_1077734c : 1.0f;
        break;
    case 1:
        a = 1.0f - (float)fmod(g_10777348, 1.0) * 0.5f;
        break;
    case 2:
        a = 1.0f - (float)fmod(g_10777348, 0.5) * 2.0f * 0.8f;
        break;
    }
    g_10777348 += dt;
    GAM_DrawCorner(a);
nocorner:
    if (g_10777324 && g_10777858 == 2) {
        unsigned int n;
        q.num = &n;
        n = 0;
        q.buf = v;
        q.u0 = 0;
        q.v0 = 0;
        q.u1 = 1.0f;
        q.v1 = 1.0f;
        q.x0 = -1.0f;
        q.y0 = -1.0f;
        q.x1 = (float)g_1077748c->GetW() + 1.0f;
        q.y1 = (float)g_1077748c->GetH() + 1.0f;
        q.col = 0xffffffff;
        GAM_AddQuadW(&q, 1.0f);
        g_1077748c->Draw(v, n / 3, 0x144, 4, g_1075cd8c, 3, 1, 1);
    }
    if (g_106b4548 || g_10777d28 == 1)
        GAM_1011a360(1);
    c_GAM_viewCfg *cfg = g_10777378;
    if (cfg && cfg->m_10 < cfg->m_c) {
        for (int k = 0; k < cfg->m_40.m_4; k++) {
            s_GAM_text91 *t = cfg->m_40.Get(k);
            g_1077748c->TextBegin();
            g_1077748c->PrintW(t->m_0, t->m_4, t->m_10, t->m_8, t->m_c, t->m_18, t->m_14);
            g_1077748c->TextEnd();
        }
    }
    if (g_10777438 != 0.0f) {
        unsigned int n;
        q.num = &n;
        n = 0;
        q.buf = v;
        q.u0 = 0;
        q.v0 = 0;
        q.u1 = 1.0f;
        q.v1 = 1.0f;
        q.x0 = 0;
        q.y0 = 0;
        q.x1 = (float)g_1077748c->GetW();
        q.y1 = (float)g_1077748c->GetH();
        q.col = (int)(g_10777438 * 255.0f) << 24;
        GAM_AddQuadW(&q, 1.0f);
        g_1077748c->Draw(v, n / 3, 0x144, 4, 0, 3, 1, 1);
    }
    GAM_HudState();
    if (g_107c0f58 == 10)
        g_107ae320.Draw();
}
