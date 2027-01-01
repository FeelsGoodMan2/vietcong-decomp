// Swarm worker 81: player recover (respawn).
#include <windows.h>
#include <math.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    void Zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};
class c_ske_skelet;
struct s_GAM_animW { int m_0, m_4; };
struct s_GAM_iskeC { int m_0, m_4; float m_8; };
class c_ISKE {
public:
    c_ske_skelet *m_skelet;
    int _4;
    int m_8;
    s_GAM_iskeC *m_c;
};
class c_SPO_Walker;
class c_weap {
public:
    void StartReload(int first);                    // 0x101c9c50
    void Init();                                    // 0x101c5eb0
};
class c_GAM_gnWpn {
public:
    int GNGetWeap(int i);                           // 0x1016da80
};
class c_GAM_mpPl {
public:
    void Init();                                    // 0x10157d40
};
class c_GAM_ctl4 {
public:
    void InitSnap();                                // 0x101635a0
};
struct s_GAM_pl10c {
    int _00[0x98];
    int m_260;                                      // +0x260
    int _264[(0x2d94 - 0x264) / 4];
    unsigned int m_2d94;                            // +0x2d94
    int _2d98[(0x2f6c - 0x2d98) / 4];
    int m_2f6c;                                     // +0x2f6c
};
class s_GAM_PL_stats {
public:
    void Func_10192080(int a);                      // 0x10192080
};
class c_GAM_aiCfg {
public:
    void Init(void *p);                             // 0x10194270
};
class c_GAM_evq {
public:
    void Push(int *e);                              // 0x10112070
};
class c_GAM_pair2 {
public:
    void Clear();                                   // 0x1011bbb0
};
class c_GAM_104 {
public:
    void Clear();                                   // 0x10126d30
};
class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
};
struct s_GAM_49c {
    int m_0;
    int _4[0x80];
    int m_204;
};
struct s_GAM_slotA {
    int m_0;
    int m_4;
    int _8[2];
};
struct s_GAM_recover {
    c_Vector3 m_0;
    float m_c;
    unsigned int m_10;
    int m_14;
};

__declspec(dllimport) void INP_ClearAllDevices();
__declspec(dllimport) void COM_SndExt_ClearEarWheeze();
__declspec(dllimport) void ISKE_DTH_Release(c_ISKE *s);
__declspec(dllimport) void ISKE_BURN_ClearAll(c_ISKE *s);
__declspec(dllimport) c_SPO_Walker *SPO_WALKER_Create();
__declspec(dllimport) void COM_SNEAK_Release(void *s);
__declspec(dllimport) void ISKE_Skelet_SetGlobalRotation(c_ske_skelet *s, unsigned long bone, float a, float x, float y, float z);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *i, float dt);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
void GAM_10115ef0();                                // 0x10115ef0

extern int g_10803660, g_10803664;
extern float g_10803668;
extern int g_1080366c, g_10803670;
extern float g_10803674, g_10803678, g_1080367c;
extern int g_10803680;
extern unsigned int g_108036cc;
extern int g_108036d0[];
extern int g_10803830;
extern int g_10803834[];
extern unsigned int g_10803994;
extern int g_10803998[];
extern c_GAM_pair2 g_108125f0;
extern c_GAM_pair2 g_10770ec8;
extern int g_10778140;
extern c_GAM_104 g_10723318;
extern c_GAM_evq g_1071d050;
extern int g_1020da7c;
extern s_GAM_animW *g_10804014[];
class c_GAM_player;
extern c_GAM_player *g_1080d458;
extern c_GAM_cam g_10778120;

class c_GAM_player {
public:
    void Recover(s_GAM_recover *r);                 // 0x10190a70
    void Eqp3pv_Remove(unsigned int slot);          // 0x1017ea80
    void SetRadioEar(int off);                      // 0x101812a0
    void Tick(float dt, int a, int b, int c);       // 0x10181510
    void SphDO_Add();                               // 0x10172480
    void Resupply(int full, int extra);             // 0x10187fe0
    void SetWeapon(int slot, int id, int arg);      // 0x1018d360
    void RemoveWeapon(c_weap *w);                   // 0x1018d4a0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    __forceinline void CheckPos(char *fmt)
    {
        if ((float)fabs(m_d0.x) > 100000.0f)
            LG(2, fmt, m_d0.x, m_d0.y, m_d0.z);
    }
    __forceinline void SelectStart()
    {
        unsigned int slot = m_10c->m_2d94;
        if (slot == 2) {
            if (m_3f8[2])
                SelectWeapon(2);
            else
                SelectWeapon(1);
        } else {
            if (m_3f8[slot])
                SelectWeapon(slot);
            else
                SelectWeapon(2);
        }
    }
    void Reset49c()
    {
        m_49c->m_0 = 0;
        m_49c->m_204 = 0;
    }

    int m_0;
    int m_4;
    int _008[3];
    int m_14;
    int _018[0x12];
    int m_60;
    int _064[0x19];
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    c_Vector3 m_e8;
    float m_f4;
    int _f8;
    float m_fc, m_100, m_104;
    int m_108;
    s_GAM_pl10c *m_10c;
    int _110[(0x2d0 - 0x110) / 4];
    s_GAM_PL_stats *m_2d0;
    int _2d4[(0x308 - 0x2d4) / 4];
    void *m_308;
    int m_30c, m_310, m_314, m_318;
    char m_31c;
    float m_320;
    int m_324;
    float m_328;
    int m_32c;
    int _330[2];
    int m_338;
    int _33c;
    int m_340;
    int _344[6];
    int m_35c;
    int _360[6];
    c_ISKE *m_378;
    int _37c[(0x3a8 - 0x37c) / 4];
    int m_3a8[20];
    c_weap *m_3f8[20];
    int _448[2];
    int m_450;
    int m_454[16];
    int _494[2];
    s_GAM_49c *m_49c;
    int _4a0[6];
    int m_4b8[0x60];
    int m_638;
    int _63c;
    int m_640[7];
    int m_65c[4];
    int _66c[2];
    int m_674;
    c_GAM_aiCfg *m_678;
    int _67c[3];
    int m_688;
    int _68c[7];
    int m_6a8;
    int m_6ac;
    int _6b0;
    int m_6b4;
    int m_6b8, m_6bc, m_6c0;
    int _6c4;
    int m_6c8;
    int _6cc[2];
    int m_6d4;
    int _6d8[2];
    char m_6e0;
    char m_6e1;
    int m_6e4;
    int _6e8;
    int m_6ec;
    c_Vector3 m_6f0[10];
    int _768[3];
    int m_774;
    int _778[2];
    int m_780;
    int _784[(0x844 - 0x784) / 4];
    int m_844[6];
    int _85c[(0x978 - 0x85c) / 4];
    float m_978;
    int _97c;
    int m_980[9];
    int _9a4[(0xa1c - 0x9a4) / 4];
    s_GAM_slotA m_a1c[5];
    int _a6c[7];
    int m_a88[12];
    int _ab8[5];
    void *m_acc[10];
    int _af4[3];
    int m_b00;
    int _b04;
    int m_b08[9];
    int m_b2c, m_b30, m_b34;
    int _b38;
    int m_b3c[12];
    int _b6c[5];
    float m_b80;
    int m_b84;
    int _b88[(0xc4c - 0xb88) / 4];
    int m_c4c;
    c_Vector3 m_c50;
    int m_c5c;
    c_SPO_Walker *m_c60;
    int m_c64, m_c68, m_c6c;
    int _c70;
    int m_c74;
    int _c78[10];
    int m_ca0;
    int _ca4;
    int m_ca8;
};

// STUB: GAME 0x10190a70 order of the global resets and inline vector clears, logic complete (79 % aligned)
void c_GAM_player::Recover(s_GAM_recover *r)
{
    int i;
    if (m_4 == 1) {
        INP_ClearAllDevices();
        g_10803660 = 0;
        g_10803664 = 0;
        g_10803668 = 0.0f;
        g_1080366c = 0;
        g_10803670 = 0;
        g_10803674 = 0.0f;
        g_10803678 = 0.0f;
        g_1080367c = 0.0f;
        g_10803680 = 0;
        g_108036cc = 0;
        memset(g_108036d0, 0, 0x160);
        g_10803830 = 0;
        memset(g_10803834, 0, 0x160);
        g_10803994 = 0;
        memset(g_10803998, 0, 0x140);
        g_108125f0.Clear();
        COM_SndExt_ClearEarWheeze();
        GAM_10115ef0();
        m_674 = 0;
        g_10770ec8.Clear();
        g_10778140 = 2;
        g_10723318.Clear();
        int ev[2];
        ev[0] = 0xd0;
        g_1071d050.Push(ev);
    }
    Reset49c();
    CheckPos("pl pos error 3 : %2.2f %2.2f %2.2f");
    SetRadioEar(1);
    ISKE_DTH_Release(m_378);
    ISKE_BURN_ClearAll(m_378);
    m_14 = 0;
    m_6ac = 0;
    m_6b4 = 0;
    memset(m_b08, 0, sizeof(m_b08));
    Reset49c();
    if (m_c6c) {
        Eqp3pv_Remove(3);
        m_c6c = 0;
        m_c68 = 0;
        m_c64 = 0;
    }
    if (!m_c60)
        m_c60 = SPO_WALKER_Create();
    m_60 = 0;
    m_cc &= 2;
    m_c8 = (m_c8 & 0x8004) | 0x800;
    if (g_1020da7c != 2 && (m_10c->m_2f6c == 6 || m_10c->m_2f6c == 0x1a)) {
        m_b80 = 60.0f;
        m_c8 |= 0x20000000;
    } else
        m_c8 &= ~0x20000000;
    m_b84 = 0;
    m_dc.Zero();
    m_e8.Zero();
    m_108 = 0;
    if (m_308) {
        COM_SNEAK_Release(m_308);
        m_308 = 0;
    }
    m_30c = 0;
    m_310 = 0;
    m_314 = 0;
    m_318 = 0;
    m_31c = 0;
    m_320 = 0.0f;
    m_324 = 0;
    m_328 = (float)r->m_10;
    m_340 = 0;
    m_35c = 0;
    m_450 = 0;
    m_ca0 = 0;
    m_32c = 0;
    m_338 = 4;
    memset(m_4b8, 0, 0x188);
    memset(m_640, 0, sizeof(m_640));
    m_65c[0] = 0;
    m_65c[1] = 0;
    m_65c[2] = 0;
    m_65c[3] = 0;
    m_320 = 0.0f;
    m_324 = 0;
    m_688 = 0;
    m_6a8 = 0;
    m_6b8 = 0;
    m_6bc = 0;
    m_6c0 = 0;
    m_6c8 = 0;
    m_6d4 = -1;
    m_6e0 = 0;
    m_6e1 = 0;
    m_6e4 = 1;
    m_c74 = 0;
    memset(m_acc, 0, sizeof(m_acc));
    m_acc[0] = this;
    m_b00 = 0;
    m_c4c = 0;
    m_978 = 24.0f;
    memset(m_b3c, 0, sizeof(m_b3c));
    memset(m_a88, 0, sizeof(m_a88));
    memset(m_844, 0, sizeof(m_844));
    m_c50.Zero();
    m_c5c = 0;
    CheckPos("pl pos error 5 : %2.2f %2.2f %2.2f");
    m_d0 = r->m_0;
    m_104 = m_100 = m_fc = r->m_c;
    float f = 0.0f;
    if (m_328 > 1.0f) {
        float a = 2.0f - m_328;
        float t = m_320;
        float b = 1.0f - a;
        float c = 1.0f - m_320;
        float v1 = (c * -0.25f + t * -0.449999988f) * b - a * 1.54999995f;
        float v2 = (c * 0.150000006f + t * 0.600000024f) * b + a * 1.54999995f;
        if (v2 < 0.0f)
            f = v2;
        else if (v1 > 0.0f)
            f = v1;
    }
    m_f4 = f;
    m_2d0->Func_10192080(1);
    for (i = 0; (unsigned int)i < 4; i++)
        Eqp3pv_Remove(i);
    for (i = 0; i < 5; i++)
        if (m_a1c[i].m_0)
            m_a1c[i].m_4 = 1;
    m_a1c[4]._8[1] = -1;
    m_0 = 1;
    if (!m_10c->m_260)
        SphDO_Add();
    ((c_GAM_mpPl *)m_10c)->Init();
    CheckPos("pl pos error 8 : %2.2f %2.2f %2.2f");
    for (i = 0; (unsigned int)i < 20; i++) {
        if (m_3f8[i])
            RemoveWeapon(m_3f8[i]);
        int w = ((c_GAM_gnWpn *)m_10c)->GNGetWeap(i);
        m_3a8[i] = w;
        if (w)
            SetWeapon(i, w, 0);
        if (m_3f8[i])
            m_3f8[i]->StartReload(0);
    }
    memset(m_454, 0, sizeof(m_454));
    Resupply(1, 1);
    for (i = 0; i < 20; i++)
        if (m_3f8[i])
            m_3f8[i]->Init();
    memset(m_980, 0, sizeof(m_980));
    ISKE_Skelet_SetGlobalRotation(m_378->m_skelet, 0xb, 0.0f, 0.0f, 0.0f, 1.0f);
    m_378->m_8 = 1;
    m_378->m_c->m_0 = g_10804014[0]->m_4;
    m_378->m_c->m_4 = 0;
    m_378->m_c->m_8 = 1.0f;
    ISKE_Skelet_Set(m_378, 0.0f);
    Reset49c();
    switch (m_4) {
    case 1:
    case 3: {
        unsigned int n = r->m_10;
        for (i = 0; i < 20; i++)
            Tick(0.1f, 0, 1, n);
        break;
    }
    case 2:
    case 4:
        ((c_GAM_ctl4 *)m_10c)->InitSnap();
        break;
    }
    Reset49c();
    if (m_678)
        m_678->Init(this);
    m_c8 |= 4;
    m_638 = 0;
    if (r->m_14) {
        if (g_1080d458)
            COM_message("player::recover failed 001");
        g_1080d458 = this;
        SelectStart();
        g_10778120.SetMode(3);
    } else
        SelectStart();
    m_6ec = 0;
    for (i = 0; i < 10; i++)
        m_6f0[i] = m_d0;
    m_780 = 0;
    m_774 = 0;
    m_b2c = 0;
    m_b30 = 0;
    m_b34 = 0;
    m_ca8 = 0;
}
