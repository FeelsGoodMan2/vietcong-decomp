// Swarm 120, part 1: HUD pieces, menu and speech lists.
#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

struct s_INP_UniControl;
struct INP_Mouse { int _00[5]; float m_14; int _18[0x28]; int m_b8; };
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) float INP_UC_GetStatus(s_INP_UniControl *u);
__declspec(dllimport) INP_Mouse *INP_GetMouseState();

struct c_Vector3 { float x, y, z; };
struct s_GAM_vtx { float x, y, z, w; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};

class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12) VX4(16) VX4(20) VX4(24)
    virtual void *GetCamera();                      // +0x70
    virtual void V29(); virtual void V30(); virtual void V31();
    VX4(32) VX4(36) VX4(40) VX4(44)
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51();
    VX4(52) VX4(56)
    virtual float TextWA(int font, float sx, char *text); // +0xf0
    virtual void V61();
    virtual void PrintA(float x, float y, int font, float sx, float sy, unsigned long col, char *text); // +0xf8
    virtual void V63();
    virtual float TextW(int font, float sx, unsigned short *text); // +0x100
    virtual void V65();
    virtual void PrintW(float x, float y, int font, float sx, float sy, unsigned long col, unsigned short *text); // +0x108
    virtual void V67(); virtual void V68();
    virtual void SetState(int on);                  // +0x114
};
extern c_GAM_drv8 *g_1077748c;

struct s_GAM_bar120 { int _00[2]; float m_8; int _c; float m_10; };
class c_GAM_player {
public:
    c_Vector3 *Get_10c_48();                        // 0x101814f0
    int GetNextPhaseInt();                          // 0x1018c8c0
    int _00[2];
    int m_8;
    int _c;
    unsigned int m_10;
    int m_14;                       // +0x14
    int _18[(0x2d0 - 0x18) / 4];
    s_GAM_bar120 *m_2d0;            // +0x2d0
    int _2d4[(0xca4 - 0x2d4) / 4];
    unsigned int m_ca4;             // +0xca4 text id of the name, 0 = default by m_10
};
extern c_GAM_player *g_10723420;

extern float g_10770edc, g_10777484, g_10777488, g_10770d30;
extern float g_10762b00, g_107632d8, g_107414c0, g_107cfc48;
extern int g_106b455c, g_106b4514, g_106b4518, g_106b4568, g_10768754, g_1020da7c, g_10777f70, g_10768788;
extern int *g_107c0fa0;
extern int g_1075cd78;

void GAM_DrawBar(float x, float y, float v, float w, float h, unsigned long col); // 0x101136d0
void GAM_10112a30(int i);                           // 0x10112a30
int GAM_10112a50(int i, int mode);                  // 0x10112a50
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70

// STUB: GAME 0x10114b90 frame and register details
void GAM_10114b90()
{
    unsigned short text[130];
    unsigned long col;
    if (g_10723420) {
        __try {
            unsigned int id = g_10723420->m_ca4;
            if (!id)
                id = g_10723420->m_10 + 0xa8c;
            if (g_10723420->m_10 < 6)
                swprintf(text, L"%s [ %s ]", g_10723420->Get_10c_48(), WTXT_Get(id));
            else
                swprintf(text, L"%s", g_10723420->Get_10c_48());
            if (g_10770edc > 0.5f)
                col = 0xc8000000;
            else
                col = (int)(g_10770edc * 400.0f) << 24;
        } __except (1) {
            return;
        }
        g_1077748c->PrintW((g_10777488 - g_1077748c->TextW(0, 1.0f, text)) * 0.5f, g_10777484 * 0.5f + 40.0f, 0, 1.0f, 1.0f, col | 0xffffff, text);
        GAM_DrawBar((g_10777488 - 50.0f) * 0.5f, g_10777484 * 0.5f + 60.0f, g_10723420->m_2d0->m_8 / g_10723420->m_2d0->m_10, 50.0f, 3.0f, col);
    }
}

// STUB: GAME 0x10115700 the original reaches the second quad through an obfuscated jump into exe code (g_107774c0); GetTickCount stands in for that clock
void GAM_10115700(c_GAM_player *p)
{
    s_GAM_vtx v[12];
    s_GAM_quadW q;
    unsigned int num = 0;
    q.num = &num;
    q.buf = v;
    if (g_106b455c != 2 && !p->m_14) {
        float base = p->m_8 ? 160.0f : 0.0f;
        unsigned long col = GAM_10112a50(1, 0) + 0xffffff;
        float x = g_10762b00 + 9.0f;
        float y = g_107632d8 + g_107414c0 - 68.0f - 10.0f;
        int n = p->GetNextPhaseInt();
        if (n != g_10768754) {
            g_10768754 = n;
            GAM_10112a30(1);
        }
        q.u0 = (float)(unsigned int)(n + 1) * 64.0f;
        q.v0 = base + 36.0f;
        q.u1 = q.u0 + 64.0f;
        q.v1 = q.v0 + 60.0f;
        q.x0 = x;
        q.y0 = y;
        q.x1 = x + q.u1 - q.u0;
        q.y1 = y + q.v1 - q.v0;
        q.col = col;
        GAM_AddQuadW(&q, 1.0f / g_10770d30);
    }
    if (g_106b4514 && !g_106b4518) {
        unsigned long t = GetTickCount();
        float f = (float)(t % 1000) * 0.001f;
        unsigned long col = ((int)(((float)sin((f + f) * 3.14159274f) + 1.0f) * 0.5f * 255.0f) << 24) + 0xffffff;
        float x = g_10762b00 + 8.0f;
        float y = g_107632d8 + g_107414c0 - 150.0f - 3.0f;
        q.u0 = 223.0f;
        q.v0 = 97.0f;
        q.u1 = 256.0f;
        q.v1 = 174.0f;
        q.x0 = x;
        q.y0 = y;
        q.x1 = x + q.u1 - q.u0;
        q.y1 = y + q.v1 - q.v0;
        q.col = col;
        GAM_AddQuadW(&q, 1.0f / g_10770d30);
    }
    g_1077748c->SetState(0);
    g_1077748c->Draw(v, num / 3, 0x144, 4, g_1075cd78, 3, 1, 1);
    g_1077748c->SetState(1);
}

// STUB: GAME 0x101160b0 frame and register details
void GAM_101160b0()
{
    if (g_1020da7c != 2 && !g_10777f70 && g_107c0fa0 && g_107c0fa0[0x3d] && *(int *)g_107c0fa0[0x3d] != 1) {
        if (!(g_107cfc48 > 0.0f)) {
            if (g_107cfc48 == -10.0f) {
                float w = g_1077748c->TextW(0, 1.0f, WTXT_Get(0x1c2));
                g_1077748c->PrintW((g_10777488 - w) * 0.5f, g_10777484 - 50.0f, 0, 1.0f, 1.0f, -1, WTXT_Get(0x1c2));
            }
        } else {
            char total[16], cur[16];
            sprintf(total, "%02d:", ((unsigned int)g_107cfc48 + 1) / 60);
            float w = g_1077748c->TextWA(4, 1.0f, total);
            unsigned int s = (unsigned int)g_107cfc48 + 1;
            sprintf(cur, "%02d:%02d", s / 60, s % 60);
            g_1077748c->PrintA(g_10777488 * 0.5f - w, g_10777484 * 0.35f, 4, 1.0f, 1.0f,
                               0x64ffffff - ((int)(fmod(g_107cfc48, 1.0) * -100.0) << 24), cur);
        }
    }
}

struct s_GAM_menuItem120 { int _00[0x21]; unsigned int m_84; unsigned int m_88; int m_8c; };
extern HANDLE g_1077774c;
class c_GAM_ply8 {
public:
    int _00[0x32];
    unsigned int m_c8;
};
extern c_GAM_ply8 *g_1080d458;
extern char g_10777b88[], g_10777b8c[];
void GAM_MenuCommand(unsigned int cmd);             // 0x10118070
void GAM_10139af0(int i);                           // 0x10139af0

class c_HUD_MenuS {
public:
    void Tick(float dt);                            // 0x10117860
    void AddPos(float d) { m_1c += d; }
    int m_0, m_4;
    int _8[2];
    unsigned int m_10;
    s_GAM_menuItem120 *m_14;
    int m_18;
    float m_1c;
};

// FUNCTION: GAME 0x10117860
void c_HUD_MenuS::Tick(float dt)
{
    if (!m_10)
        return;
    if (!g_1080d458 && m_0 != 0x64) {
        if (m_14) {
            HeapFree(g_1077774c, 0, m_14);
            m_14 = 0;
        }
        m_10 = 0;
        m_4 = 0;
        m_0 = 0;
        return;
    }
    for (unsigned int i = 0; i < m_10; i++) {
        unsigned int key = m_14[i].m_88;
        if (key && INP_GetKeyJustPressed(key)) {
            GAM_MenuCommand(m_14[i].m_84);
            break;
        }
    }
    if (!g_106b4568)
        m_1c += (INP_UC_GetStatus((s_INP_UniControl *)g_10777b8c) - INP_UC_GetStatus((s_INP_UniControl *)g_10777b88)) * 0.2f;
    INP_Mouse *mouse = INP_GetMouseState();
    if (g_106b4568 != 2) {
        if (mouse->m_14 != 0.0f)
            AddPos(mouse->m_14 * -0.0416666679f);
        if (m_1c < 0.5f)
            m_1c = 0.5f;
        float top = (float)(unsigned int)(m_10 - 1) * 5.0f + 0.5f;
        if (top < m_1c)
            m_1c = top;
        int sel = (int)((m_1c + 0.5f) * 0.2f);
        if (sel != m_18) {
            m_18 = sel;
            SNDS_PlaySound(0, 0x1d8, COM_SndCtrl_Create(g_1077748c->GetCamera(), 1, 0), 1, 0, 0xc0002000, 0x32, 0);
            switch (m_14[sel].m_84) {
            case 0x3f2: GAM_10139af0(1); break;
            case 0x3f3: GAM_10139af0(2); break;
            case 0x3f4: GAM_10139af0(3); break;
            case 0x3f5: GAM_10139af0(4); break;
            case 0x3f6: GAM_10139af0(5); break;
            case 0x3f7: GAM_10139af0(6); break;
            }
        }
        if (mouse->m_b8) {
            if (g_1080d458)
                g_1080d458->m_c8 |= 4;
            GAM_MenuCommand(m_14[m_18].m_84);
        }
    }
}

struct c_GAM_plyS;
class c_GAM_radioS {
public:
    void ClrBusy();                                 // 0x100cdf20
};
extern c_GAM_radioS g_106b4508;
class c_GAM_speechS {
public:
    void Stop(int a, int b);                        // 0x10118c30
    int _00[5];
    int m_14;
    int _18[11];
    void *m_44;
    int m_48;
};
extern c_GAM_speechS g_1071d078[], g_10775d00[];
extern unsigned int g_1071d06c, g_10770d54;

// STUB: GAME 0x1011a6a0 register allocation
void GAM_1011a6a0()
{
    int id = g_10768788;
    g_106b4508.ClrBusy();
    int first = 1;
    unsigned int i;
    for (i = 0; i < g_1071d06c; i++) {
        c_GAM_speechS *e = &g_1071d078[i];
        if (e->m_14 != id)
            continue;
        if (first) {
            if (e->m_44)
                SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28ac, COM_SndCtrl_Create(e->m_44, 7, 0), 7, 0, 0x80007000, 0, 0);
            else
                SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28ad, COM_SndCtrl_Create(0, 0x11, 0), 0x11, 0, 0x3007000, 0, 0);
            first = 0;
        }
        e->Stop(1, 1);
        g_1071d06c--;
        for (unsigned int j = i; j < g_1071d06c; j++)
            g_1071d078[j] = g_1071d078[j + 1];
        i--;
    }
    for (i = 0; i < g_10770d54; i++) {
        if (g_10775d00[i].m_14 != id)
            continue;
        g_10775d00[i].Stop(1, 1);
        g_10770d54--;
        for (unsigned int j = i; j < g_10770d54; j++)
            g_10775d00[j] = g_10775d00[j + 1];
        i--;
    }
}
