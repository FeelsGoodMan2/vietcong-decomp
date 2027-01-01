// Swarm 82, part 1: reading the controls of the player.
#include <windows.h>
#include <string.h>

struct s_INP_UniControl { int m_0; };
struct I3D_CameraProp { int _00[15]; int m_3c; };
__declspec(dllimport) float INP_UC_GetStatus(s_INP_UniControl *u);
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *u);
__declspec(dllimport) unsigned long INP_UC_GetStatusLong(s_INP_UniControl *u);
__declspec(dllimport) unsigned long INP_UC_GetStatusShort(s_INP_UniControl *u);
__declspec(dllimport) void INP_UC_DisableMouse(int a);
__declspec(dllimport) unsigned long NSP_Client_RecordVoice(int on);
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

struct s_GAM_input {                // SIZE 0xe8
    float m_0;                      // mouse scale
    float m_4, m_8, m_c, m_10;      // moving the view
    unsigned long m_14;
    int m_18, m_1c;                 // forwards, backwards
    int m_20, m_24;                 // left, right
    unsigned long m_28;             // jump
    int _2c[2];
    int m_34, m_38;                 // long, short
    int m_3c, m_40;                 // long, short
    int m_44, m_48;
    int m_4c, m_50;                 // long, short
    int m_54, m_58;                 // aiming
    int _5c[2];
    unsigned long m_64, m_68;
    int m_6c, m_70;
    int m_74, m_78;                 // fire, fire just pressed
    int m_7c, m_80;
    int m_84, m_88;
    int _8c[2];
    unsigned long m_94;
    int _98[2];
    int m_a0, m_a4;                 // long, short
    int m_a8[11];
    int m_d4;
    int _d8[4];
};

struct s_GAM_wdef82 { int _00[0x1f]; unsigned int m_7c; float m_80; };
struct s_GAM_wpn82 { s_GAM_wdef82 *m_0; };
struct s_GAM_ai82 { int _00[0x301]; unsigned int m_c04; };
struct s_GAM_life82 { int _00[2]; float m_8; };

class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    __forceinline s_GAM_wpn82 *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    __forceinline s_GAM_wdef82 *GetWeaponDef()
    {
        s_GAM_wpn82 *w = GetWeapon();
        return w ? w->m_0 : 0;
    }
    __forceinline int HasWeapon()
    {
        s_GAM_wpn82 *w = GetWeapon();
        return w && w->m_0;
    }
    int _0;
    int m_4;
    int _8[3];
    int m_14;                       // +0x14 in a vehicle
    int _18[0x2c];
    unsigned int m_c8, m_cc;
    int _d0[0x80];
    s_GAM_life82 *m_2d0;
    int _2d4[0x5d];
    s_GAM_wpn82 *m_448;
    int _44c[0x8b];
    s_GAM_ai82 *m_678;
    int _67c[0x12f];
    float m_b38;
    int _b3c[0x59];
    int m_ca0;
};
typedef char sz_ca0[sizeof(c_GAM_player) == 0xca4 ? 1 : -1];
typedef char sz_in[sizeof(s_GAM_input) == 0xe8 ? 1 : -1];

struct s_GAM_mpInfo;
class c_GAM_3d530 {
public:
    int GetInfo(s_GAM_mpInfo *out);                 // 0x1013d530
};

int GAM_10118040();                                 // 0x10118040
int GAM_10118050();                                 // 0x10118050
void GAM_101186e0(int v);                           // 0x101186e0
void GAM_1011aa40();                                // 0x1011aa40
void GAM_DlgQPrev();                                // 0x1011eb80
void GAM_DlgQNext();                                // 0x1011ec20
void GAM_PickWeaponFromMenu();                      // 0x1011eca0
void GAM_1011ed30();                                // 0x1011ed30
int GAM_1011ed40();                                 // 0x1011ed40
void GAM_101a2650(int n);                           // 0x101a2650

extern c_GAM_player *g_1080d458;
extern c_GAM_3d530 g_107965d8;
extern int g_10794330, g_10797180, g_10803b1c, g_10803b58, g_10803b60;
extern unsigned long g_10803b5c;
extern int g_106b4564, g_106b4568, g_10777330, g_10777c90, g_10777d28, g_10779294;
extern float g_10777c88;
extern s_INP_UniControl g_10777b80, g_10777b84, g_10777b88, g_10777b8c, g_10777b90, g_10777b94, g_10777b98, g_10777b9c;
extern s_INP_UniControl g_10777ba0, g_10777ba4, g_10777ba8, g_10777bac, g_10777bb0, g_10777bb4, g_10777bb8, g_10777bbc;
extern s_INP_UniControl g_10777bc0, g_10777bc4, g_10777bc8, g_10777bcc, g_10777bd8, g_10777bdc, g_10777be0, g_10777be4;
extern s_INP_UniControl g_10777be8, g_10777bec, g_10777bf4, g_10777c00, g_10777c0c, g_10777c10, g_10777c14, g_10777c18;
extern s_INP_UniControl g_10777c24[11], g_10777c50, g_10777c70[5];

#define IS_ON(u) (INP_UC_GetStatus(&(u)) == 1.0f ? 1 : 0)
#define IS_JUST(u) ((float)INP_UC_GetStatusJustPressed(&(u)) == 1.0f ? 1 : 0)
#define IS_LONG(u) ((float)INP_UC_GetStatusLong(&(u)) == 1.0f ? 1 : 0)
#define IS_SHORT(u) ((float)INP_UC_GetStatusShort(&(u)) == 1.0f ? 1 : 0)

static __forceinline s_GAM_wdef82 *WDef(c_GAM_player *p)
{
    s_GAM_wpn82 *w = p->GetWeapon();
    return !w ? 0 : w->m_0;
}

// FUNCTION: GAME 0x10175ef0
void GAM_GetInput(s_GAM_input *in, float dt)
{
    unsigned int i;
    int zoomOnly;

    memset(in, 0, sizeof(*in));
    if (!g_1080d458 || (g_1080d458->m_c8 & 0x4000) || g_1080d458->m_b38 > 0.0f || !(g_1080d458->m_2d0->m_8 > 0.0f))
        return;
    if (g_10794330) {
        if (!g_10803b58) {
            g_10803b58 = 1;
            g_10803b5c = INP_UC_GetStatusLong(&g_10777bb8);
            g_10803b60 = IS_LONG(g_10777bbc);
        }
        in->m_34 = g_10803b5c;
        in->m_3c = g_10803b60;
        return;
    }
    g_10803b58 = 0;
    if (g_10803b1c)
        return;
    if (g_107965d8.GetInfo(0))
        INP_UC_DisableMouse(1);
    if (g_10797180)
        INP_UC_DisableMouse(1);

    in->m_4 = INP_UC_GetStatus(&g_10777b90) * g_10777c88;
    in->m_8 = INP_UC_GetStatus(&g_10777b94) * g_10777c88;
    in->m_c = INP_UC_GetStatus(&g_10777b98) * g_10777c88;
    in->m_10 = INP_UC_GetStatus(&g_10777b9c) * g_10777c88;
    in->m_14 = INP_UC_GetStatusJustPressed(&g_10777ba0);
    if (g_10777c90) {
        in->m_4 = INP_UC_GetStatus(&g_10777b80) + in->m_4;
        in->m_8 = INP_UC_GetStatus(&g_10777b84) + in->m_8;
    }
    in->m_18 = IS_ON(g_10777ba4);
    in->m_1c = IS_ON(g_10777ba8);
    if (g_1080d458->m_cc & 0x800)
        in->m_1c = 1;
    in->m_20 = IS_ON(g_10777bac);
    in->m_24 = IS_ON(g_10777bb0);
    if (in->m_18 && in->m_1c) {
        in->m_1c = 0;
        in->m_18 = 0;
    }
    if (in->m_20 && in->m_24) {
        in->m_24 = 0;
        in->m_20 = 0;
    }
    if (!g_10779294 && (float)INP_UC_GetStatusJustPressed(&g_10777bf4) == 1.0f) {
        if (GAM_10118040())
            GAM_1011aa40();
        GAM_101186e0((int)g_1080d458);
    }
    in->m_38 = IS_SHORT(g_10777bb8);
    in->m_34 = IS_LONG(g_10777bb8);
    if (!(g_1080d458->m_c8 & 0x100000)) {
        in->m_40 = IS_SHORT(g_10777bbc);
        in->m_3c = IS_LONG(g_10777bbc);
    }
    if (!(g_1080d458->m_cc & 0x40))
        in->m_28 = INP_UC_GetStatusJustPressed(&g_10777bb4);
    if (!in->m_18 && !in->m_1c && !in->m_20 && !in->m_24) {
        in->m_44 = IS_ON(g_10777bc0);
        in->m_48 = IS_ON(g_10777bc4);
    }
    in->m_50 = IS_SHORT(g_10777bc8);
    in->m_4c = IS_LONG(g_10777bc8);
    in->m_7c = IS_ON(g_10777bdc);
    in->m_80 = IS_JUST(g_10777bdc);
    in->m_84 = IS_JUST(g_10777be0);
    in->m_88 = IS_JUST(g_10777bec);

    if ((g_1080d458->m_c8 & 3) || g_10779294) {
        if (GAM_10118050())
            GAM_101186e0((int)g_1080d458);
        if (GAM_1011ed40())
            GAM_1011ed30();
    }

    zoomOnly = 0;
    if (GAM_10118050() || g_107965d8.GetInfo(0) || g_10797180) {
        if (INP_UC_GetStatus(&g_10777bcc) != 0.0f && GAM_10118050() && g_106b4568 != 2) {
            GAM_101186e0(0);
            g_1080d458->m_cc |= 0x20;
        }
        INP_UC_DisableMouse(0);
        if (!GAM_10118050())
            return;
        switch (g_106b4568) {
        case 1:
            if (g_10777c90) {
                in->m_c = INP_UC_GetStatus(&g_10777b88) + in->m_c;
                in->m_10 = INP_UC_GetStatus(&g_10777b8c) + in->m_10;
            }
            in->m_0 = 1.0f;
            if (g_1080d458->m_ca0 && g_1080d458->HasWeapon())
                in->m_0 = WDef(g_1080d458)->m_80;
            return;
        case 2:
            zoomOnly = 1;
            break;
        default:
            return;
        }
    }

    if (g_10777c90) {
        in->m_c = INP_UC_GetStatus(&g_10777b88) + in->m_c;
        in->m_10 = INP_UC_GetStatus(&g_10777b8c) + in->m_10;
    }
    if (g_1080d458->m_c8 & 4) {
        // the button has to be let go first
        if (INP_UC_GetStatus(&g_10777bd8) == 0.0f)
            g_1080d458->m_c8 &= ~4;
    } else {
        in->m_74 = IS_ON(g_10777bd8);
        in->m_78 = IS_JUST(g_10777bd8);
    }
    if (g_1080d458->m_cc & 0x20) {
        if (INP_UC_GetStatus(&g_10777bcc) == 0.0f)
            g_1080d458->m_cc &= ~0x20;
        in->m_58 = 0;
    } else if (g_106b4564) {
        in->m_54 = IS_LONG(g_10777bcc);
        in->m_58 = IS_SHORT(g_10777bcc);
    } else {
        in->m_54 = IS_ON(g_10777bcc);
        in->m_58 = 0;
    }
    in->m_0 = 1.0f;
    if ((in->m_54 || g_1080d458->m_ca0) && g_1080d458->HasWeapon())
        in->m_0 = WDef(g_1080d458)->m_80;
    in->m_94 = INP_UC_GetStatusJustPressed(&g_10777c14);
    in->m_64 = INP_UC_GetStatusJustPressed(&g_10777be4);
    in->m_68 = INP_UC_GetStatusJustPressed(&g_10777be8);
    if (zoomOnly)
        return;

    in->m_a4 = IS_SHORT(g_10777c18);
    in->m_a0 = IS_LONG(g_10777c18);
    switch (g_10777d28) {
    case 0:
        in->m_70 = 0;
        in->m_6c = 0;
        break;
    case 1:
        in->m_70 = 0;
        in->m_6c = 0;
        break;
    }
    if (!(g_1080d458->m_c8 & 3) && !(g_1080d458->m_c8 & 0x40000000) && !g_10779294 && g_1080d458->m_14 != 3 && !in->m_54) {
        if (INP_UC_GetStatusJustPressed(&g_10777c0c))
            GAM_DlgQPrev();
        if (INP_UC_GetStatusJustPressed(&g_10777c10))
            GAM_DlgQNext();
    }
    if (GAM_1011ed40()) {
        // choosing a weapon from the list
        if (in->m_78)
            GAM_PickWeaponFromMenu();
        if (in->m_54)
            GAM_1011ed30();
        in->m_78 = 0;
        in->m_74 = 0;
        in->m_54 = 0;
        INP_UC_DisableMouse(0);
        return;
    }
    for (i = 0; i < 11; i++)
        in->m_a8[i] = IS_JUST(g_10777c24[i]);
    in->m_d4 = IS_JUST(g_10777c50);
    if (!g_10777330) {
        for (i = 0; i < 5; i++)
            if ((float)INP_UC_GetStatusJustPressed(&g_10777c70[i]) == 1.0f)
                GAM_101a2650(i + 1);
    }
    if (INP_UC_GetStatusJustPressed(&g_10777c00))
        NSP_Client_RecordVoice(1);
    else if (INP_UC_GetStatus(&g_10777c00) == 0.0f)
        NSP_Client_RecordVoice(0);

    if (!REN_Get_REN_camera()->m_3c)
        return;
    if (g_1080d458->HasWeapon() && (WDef(g_1080d458)->m_7c & 2)) {
        // this one does not fire under water
        if (in->m_78)
            SNDS_PlaySound(COM_SndExt_GetPlayer(4), 0xb06, COM_SndCtrl_Create(0, 0xe, 0), 0xe, 0, 0x80002000, 0, 0);
        in->m_78 = 0;
        in->m_74 = 0;
    }
}
