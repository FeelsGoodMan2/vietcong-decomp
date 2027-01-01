// Swarm 82, part 5: saving the mind of a soldier.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) void GAM_SAV_Extend(void *p, unsigned long n);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct c_COM_Veh82 {
    int m_0;
    char *m_4;                      // +0x4 name
    char *m_8;                      // +0x8 places in a helicopter
    int _0c[0x6d];
    char *m_1c0;                    // +0x1c0 places in a car
};
struct s_COM_Car_Entry { int _00[0x29]; };          // SIZE 0xa4
struct s_GAM_wmode82 { int _00[6]; };               // SIZE 0x18
struct s_GAM_wpart82 {              // SIZE 0xc4
    int _00[0x2f];
    unsigned int m_bc;
    s_GAM_wmode82 *m_c0;
};
struct s_GAM_wdef82 {
    int _00[0x44];
    unsigned int m_110;
    s_GAM_wpart82 *m_114;
};
struct s_GAM_wpn82 { s_GAM_wdef82 *m_0; };
class c_GAM_grpSave {
public:
    void Save();                                    // 0x10192470
    int _00[0x20b];
};
class c_GAM_cfg32 {
public:
    void Save();                                    // 0x10193ea0
    int _00[0x20];
};
class c_GAM_player_AI;

class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int GetSaveId() { return (((m_8 << 8) + m_c) << 16) + m_10; }
    __forceinline s_GAM_wpn82 *GetWeapon();
    __forceinline s_GAM_wdef82 *GetWeaponDef()
    {
        s_GAM_wpn82 *w = GetWeapon();
        return w ? w->m_0 : 0;
    }
    int m_0;
    int m_4;                        // +0x4 kind: 1 player, 3 soldier
    int m_8, m_c, m_10;             // +0x8 side, group, number
    int _14[0x10d];
    s_GAM_wpn82 *m_448;
    int _44c[0x8b];
    c_GAM_player_AI *m_678;
    int _67c[0x190];
    char m_cbc[0x100];
};
typedef char sz_pl[sizeof(c_GAM_player) == 0xdbc ? 1 : -1];
struct s_GAM_seen82 { c_GAM_player *m_0; int m_4; };

class c_GAM_player_AI {
public:
    void Save();                                    // 0x10194520
    c_GAM_player *m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10[4];
    int m_20;
    c_Vector3 m_24;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    c_Vector3 m_40;
    int m_4c;
    int m_50;
    c_Vector3 m_54;
    int m_60;
    int m_64;
    int m_68[64];
    int m_168;
    short m_16c;
    int m_170;
    c_Vector3 m_174;
    c_Vector3 m_180;
    int m_18c;
    int m_190;
    int m_194[4];
    int m_1a4[4];
    int m_1b4;
    int m_1b8;                      // +0x1b8 a mode of the weapon
    int m_1bc;
    int m_1c0;
    int m_1c4;
    int m_1c8;
    int m_1cc;
    int m_1d0;
    int m_1d4;
    int m_1d8;
    int m_1dc;
    c_GAM_player *m_1e0;
    int m_1e4;
    int m_1e8;
    int m_1ec;
    c_GAM_player *m_1f0;
    c_Vector3 m_1f4;
    c_Vector3 m_200;
    int m_20c;
    int m_210;
    int m_214;
    c_GAM_player *m_218;
    c_Vector3 m_21c;
    int m_228;
    int m_22c;
    int m_230;
    int m_234;
    int m_238;
    int m_23c;
    int m_240;
    int m_244;
    int _248;
    int m_24c;
    int m_250;
    c_COM_Veh82 *m_254;
    int m_258;
    int m_25c[4];
    char *m_26c;
    unsigned int m_270;
    int m_274;
    void *m_278;
    int m_27c;
    c_GAM_player *m_280;
    int m_284;
    int m_288;
    int m_28c;
    int m_290;
    int m_294;
    int m_298;
    int m_29c;
    int m_2a0;
    int m_2a4;
    int m_2a8;
    int m_2ac;
    int m_2b0;
    int m_2b4;
    c_GAM_player *m_2b8;
    c_Vector3 m_2bc;
    int m_2c8;
    c_Vector3 m_2cc;
    int m_2d8;
    int m_2dc;
    int _2e0;
    int m_2e4[4];
    int m_2f4;
    c_Vector3 m_2f8;
    int m_304;
    int m_308;
    int m_30c;
    int m_310;
    int m_314;
    c_GAM_grpSave m_318;
    c_GAM_cfg32 m_b44;
    int m_bc4, m_bc8, m_bcc, m_bd0;
    int m_bd4;
    int m_bd8;
    int m_bdc;
    int m_be0;
    int m_be4;
    int m_be8;
    int _bec[4];
    int m_bfc;
    int m_c00;
    int m_c04[15];
    int m_c40[9];
    int m_c64;
    c_GAM_player *m_c68;
    int m_c6c;
    int m_c70;
    int m_c74;
    int m_c78;
    unsigned int m_c7c;
    s_GAM_seen82 m_c80[8];
    int _cc0;
    unsigned int m_cc4;
    c_Vector3 m_cc8[16];
    int m_d88;
    int m_d8c[8];
    c_GAM_player *m_dac;
    int m_db0;
    int m_db4;
    short m_db8;
    c_Vector3 m_dbc;
    int m_dc8;
    int m_dcc;
    int m_dd0;
    int m_dd4;
    int m_dd8[11];
    int m_e04;
    int m_e08;
    c_GAM_player *m_e0c;
    int m_e10;
    int m_e14;
    int m_e18;
    int m_e1c[14];
    int m_e54;
    int m_e58;
    int m_e5c;
    int m_e60;
    int m_e64;
    int m_e68;
    int m_e6c;
    int m_e70;
    int m_e74[5];
    int m_e88;
    int m_e8c;
    int m_e90;
    int m_e94;
    int m_e98;
};
typedef char sz_ai[sizeof(c_GAM_player_AI) == 0xe9c ? 1 : -1];

inline s_GAM_wpn82 *c_GAM_player::GetWeapon()
{
    if (!m_448 && m_4 == 3 && (unsigned int)m_678->m_c04[0] < 2) {
        SelectWeapon(2);
        if (!m_448) {
            SelectWeapon(1);
            if (!m_448)
                SelectWeapon(0);
        }
    }
    return m_448;
}
#define SAVE_ID(p)                                                                                                     \
    if (!(p))                                                                                                          \
        n = -1;                                                                                                        \
    else                                                                                                               \
        n = (p)->GetSaveId();                                                                                          \
    GAM_SAV_Extend(&n, 4)

static __forceinline void SaveBlock(int *p)
{
    int one = 1;
    GAM_SAV_Extend(&one, 4);
    GAM_SAV_Extend(&p[0], 4);
    GAM_SAV_Extend(&p[1], 4);
    GAM_SAV_Extend(&p[2], 4);
    GAM_SAV_Extend(&p[3], 4);
}

// FUNCTION: GAME 0x10194520
void c_GAM_player_AI::Save()
{
    int n, k;
    unsigned int i, j;

    n = 2;
    GAM_SAV_Extend(&n, 4);
    // m_194 is saved twice in the original
    GAM_SAV_Extend(&m_4, sizeof(m_4));
    GAM_SAV_Extend(&m_8, sizeof(m_8));
    GAM_SAV_Extend(&m_c, sizeof(m_c));
    GAM_SAV_Extend(&m_10, sizeof(m_10));
    GAM_SAV_Extend(&m_20, sizeof(m_20));
    GAM_SAV_Extend(&m_24, sizeof(m_24));
    GAM_SAV_Extend(&m_30, sizeof(m_30));
    GAM_SAV_Extend(&m_34, sizeof(m_34));
    GAM_SAV_Extend(&m_38, sizeof(m_38));
    GAM_SAV_Extend(&m_3c, sizeof(m_3c));
    GAM_SAV_Extend(&m_40, sizeof(m_40));
    GAM_SAV_Extend(&m_4c, sizeof(m_4c));
    GAM_SAV_Extend(&m_50, sizeof(m_50));
    GAM_SAV_Extend(&m_54, sizeof(m_54));
    GAM_SAV_Extend(&m_60, sizeof(m_60));
    GAM_SAV_Extend(&m_64, sizeof(m_64));
    GAM_SAV_Extend(&m_68, sizeof(m_68));
    GAM_SAV_Extend(&m_168, sizeof(m_168));
    GAM_SAV_Extend(&m_16c, sizeof(m_16c));
    GAM_SAV_Extend(&m_170, sizeof(m_170));
    GAM_SAV_Extend(&m_174, sizeof(m_174));
    GAM_SAV_Extend(&m_180, sizeof(m_180));
    GAM_SAV_Extend(&m_18c, sizeof(m_18c));
    GAM_SAV_Extend(&m_190, sizeof(m_190));
    GAM_SAV_Extend(&m_194, sizeof(m_194));
    GAM_SAV_Extend(&m_1a4, sizeof(m_1a4));
    GAM_SAV_Extend(&m_194, sizeof(m_194));
    GAM_SAV_Extend(&m_1b4, sizeof(m_1b4));
    if (m_1b8) {
        s_GAM_wdef82 *d = m_0->GetWeaponDef();
        if (d) {
            for (i = 0; i < d->m_110; i++) {
                for (j = 0; j < d->m_114[i].m_bc; j++) {
                    if (&d->m_114[i].m_c0[j] == (s_GAM_wmode82 *)m_1b8) {
                        n = i;
                        k = j;
                        goto found;
                    }
                }
            }
        }
    }
    n = -1;
    k = -1;
found:
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&k, 4);
    GAM_SAV_Extend(&m_1bc, sizeof(m_1bc));
    GAM_SAV_Extend(&m_1c0, sizeof(m_1c0));
    GAM_SAV_Extend(&m_1c4, sizeof(m_1c4));
    GAM_SAV_Extend(&m_1c8, sizeof(m_1c8));
    GAM_SAV_Extend(&m_1d8, sizeof(m_1d8));
    GAM_SAV_Extend(&m_1dc, sizeof(m_1dc));
    SAVE_ID(m_1e0);
    GAM_SAV_Extend(&m_1e4, sizeof(m_1e4));
    GAM_SAV_Extend(&m_1e8, sizeof(m_1e8));
    GAM_SAV_Extend(&m_1ec, sizeof(m_1ec));
    GAM_SAV_Extend(&m_200, sizeof(m_200));
    GAM_SAV_Extend(&m_1f4, sizeof(m_1f4));
    SAVE_ID(m_1f0);
    GAM_SAV_Extend(&m_20c, sizeof(m_20c));
    GAM_SAV_Extend(&m_210, sizeof(m_210));
    GAM_SAV_Extend(&m_214, sizeof(m_214));
    SAVE_ID(m_218);
    GAM_SAV_Extend(&m_21c, sizeof(m_21c));
    GAM_SAV_Extend(&m_238, sizeof(m_238));
    GAM_SAV_Extend(&m_23c, sizeof(m_23c));
    GAM_SAV_Extend(&m_240, sizeof(m_240));
    GAM_SAV_Extend(&m_27c, sizeof(m_27c));
    SAVE_ID(m_280);
    GAM_SAV_Extend(&m_284, sizeof(m_284));
    GAM_SAV_Extend(&m_288, sizeof(m_288));
    GAM_SAV_Extend(&m_294, sizeof(m_294));
    GAM_SAV_Extend(&m_298, sizeof(m_298));
    GAM_SAV_Extend(&m_29c, sizeof(m_29c));
    GAM_SAV_Extend(&m_2a0, sizeof(m_2a0));
    GAM_SAV_Extend(&m_2a4, sizeof(m_2a4));
    GAM_SAV_Extend(&m_2a8, sizeof(m_2a8));
    GAM_SAV_Extend(&m_2ac, sizeof(m_2ac));
    GAM_SAV_Extend(&m_2b0, sizeof(m_2b0));
    GAM_SAV_Extend(&m_2b4, sizeof(m_2b4));
    switch (m_2b4) {
    case 0:
        break;
    case 1:
        if (m_2b8)
            n = m_2b8->GetSaveId();
        else
            n = -1;
        GAM_SAV_Extend(&n, 4);
        break;
    case 2:
        GAM_SAV_Extend(&m_2d8, 4);
        break;
    default:
        COM_message("c_GAM_player_AI::Save: unknown SHOOT_at_type [ %d ]", m_2b4);
        n = 0;
        break;
    }
    GAM_SAV_Extend(&m_2bc, sizeof(m_2bc));
    GAM_SAV_Extend(&m_2c8, sizeof(m_2c8));
    GAM_SAV_Extend(&m_2cc, sizeof(m_2cc));
    GAM_SAV_Extend(&m_2e4, sizeof(m_2e4));
    GAM_SAV_Extend(&m_2f4, sizeof(m_2f4));
    GAM_SAV_Extend(&m_2f8, sizeof(m_2f8));
    GAM_SAV_Extend(&m_304, sizeof(m_304));
    GAM_SAV_Extend(&m_308, sizeof(m_308));
    GAM_SAV_Extend(&m_30c, sizeof(m_30c));
    GAM_SAV_Extend(&m_310, sizeof(m_310));
    GAM_SAV_Extend(&m_314, sizeof(m_314));
    GAM_SAV_Extend(&m_bd4, sizeof(m_bd4));
    GAM_SAV_Extend(&m_bd8, sizeof(m_bd8));
    m_318.Save();
    m_b44.Save();
    SaveBlock((int *)&m_bc4);
    GAM_SAV_Extend(&m_228, sizeof(m_228));
    GAM_SAV_Extend(&m_230, sizeof(m_230));
    GAM_SAV_Extend(&m_22c, sizeof(m_22c));
    GAM_SAV_Extend(&m_234, sizeof(m_234));
    GAM_SAV_Extend(&m_290, sizeof(m_290));
    GAM_SAV_Extend(&m_bdc, sizeof(m_bdc));
    GAM_SAV_Extend(&m_be0, sizeof(m_be0));
    GAM_SAV_Extend(&m_be4, sizeof(m_be4));
    GAM_SAV_Extend(&m_c00, sizeof(m_c00));
    GAM_SAV_Extend(&m_bfc, sizeof(m_bfc));
    GAM_SAV_Extend(&m_be8, sizeof(m_be8));
    GAM_SAV_Extend(&m_c04, sizeof(m_c04));
    GAM_SAV_Extend(&m_c40, sizeof(m_c40));
    GAM_SAV_Extend(&m_c64, sizeof(m_c64));
    if (m_c64) {
        if (m_c68)
            n = m_c68->GetSaveId();
        else
            n = -1;
        GAM_SAV_Extend(&n, 4);
    }
    GAM_SAV_Extend(&m_c6c, sizeof(m_c6c));
    GAM_SAV_Extend(&m_c70, sizeof(m_c70));
    GAM_SAV_Extend(&m_c74, sizeof(m_c74));
    GAM_SAV_Extend(m_0->m_cbc, sizeof(m_0->m_cbc));
    GAM_SAV_Extend(&m_250, sizeof(m_250));
    switch (m_250) {
    case 1:
        n = strlen(m_254->m_4) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_254->m_4, n);
        GAM_SAV_Extend(&m_258, sizeof(m_258));
        GAM_SAV_Extend(&m_25c, sizeof(m_25c));
        if (m_26c)
            n = (s_COM_Car_Entry *)m_26c - (s_COM_Car_Entry *)m_254->m_1c0;
        else
            n = -1;
        GAM_SAV_Extend(&n, 4);
        break;
    case 2:
        n = strlen(m_254->m_4) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_254->m_4, n);
        GAM_SAV_Extend(&m_258, sizeof(m_258));
        if (m_26c)
            n = (s_COM_Car_Entry *)m_26c - (s_COM_Car_Entry *)m_254->m_8;
        else
            n = -1;
        GAM_SAV_Extend(&n, 4);
        break;
    case 3:
        GAM_SAV_Extend(&m_270, sizeof(m_270));
        GAM_SAV_Extend(&m_274, sizeof(m_274));
        GAM_SAV_Extend(m_278, m_270 * 8);
        break;
    case 4:
        GAM_SAV_Extend(&m_254, sizeof(m_254));
        GAM_SAV_Extend(&m_258, sizeof(m_258));
        break;
    }
    GAM_SAV_Extend(&m_c78, sizeof(m_c78));
    GAM_SAV_Extend(&m_c7c, sizeof(m_c7c));
    for (n = 0; n < m_c7c; n++) {
        if (m_c80[n].m_0)
            k = m_c80[n].m_0->GetSaveId();
        else
            k = -1;
        GAM_SAV_Extend(&k, 4);
        GAM_SAV_Extend(&m_c80[n].m_4, 4);
    }
    GAM_SAV_Extend(&m_244, sizeof(m_244));
    GAM_SAV_Extend(&m_24c, sizeof(m_24c));
    GAM_SAV_Extend(&m_cc4, sizeof(m_cc4));
    if (m_cc4)
        GAM_SAV_Extend(m_cc8, m_cc4 * sizeof(c_Vector3));
    GAM_SAV_Extend(&m_d88, sizeof(m_d88));
    GAM_SAV_Extend(&m_d8c, sizeof(m_d8c));
    if (m_dac)
        n = m_dac->GetSaveId();
    else
        n = -1;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&m_db0, sizeof(m_db0));
    GAM_SAV_Extend(&m_db4, sizeof(m_db4));
    GAM_SAV_Extend(&m_db8, sizeof(m_db8));
    GAM_SAV_Extend(&m_dbc, sizeof(m_dbc));
    GAM_SAV_Extend(&m_dc8, sizeof(m_dc8));
    GAM_SAV_Extend(&m_1cc, sizeof(m_1cc));
    GAM_SAV_Extend(&m_1d0, sizeof(m_1d0));
    GAM_SAV_Extend(&m_1d4, sizeof(m_1d4));
    GAM_SAV_Extend(&m_dcc, sizeof(m_dcc));
    GAM_SAV_Extend(&m_dd0, sizeof(m_dd0));
    GAM_SAV_Extend(&m_dd4, sizeof(m_dd4));
    GAM_SAV_Extend(&m_dd8, sizeof(m_dd8));
    GAM_SAV_Extend(&m_e04, sizeof(m_e04));
    GAM_SAV_Extend(&m_e08, sizeof(m_e08));
    GAM_SAV_Extend(&m_28c, sizeof(m_28c));
    GAM_SAV_Extend(&m_2dc, sizeof(m_2dc));
    if (m_e0c)
        n = m_e0c->GetSaveId();
    else
        n = -1;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&m_e10, sizeof(m_e10));
    GAM_SAV_Extend(&m_e14, sizeof(m_e14));
    GAM_SAV_Extend(&m_e18, sizeof(m_e18));
    GAM_SAV_Extend(&m_e1c, sizeof(m_e1c));
    GAM_SAV_Extend(&m_e54, sizeof(m_e54));
    GAM_SAV_Extend(&m_e58, sizeof(m_e58));
    GAM_SAV_Extend(&m_e5c, sizeof(m_e5c));
    GAM_SAV_Extend(&m_e60, sizeof(m_e60));
    GAM_SAV_Extend(&m_e64, sizeof(m_e64));
    GAM_SAV_Extend(&m_e68, sizeof(m_e68));
    GAM_SAV_Extend(&m_e6c, sizeof(m_e6c));
    GAM_SAV_Extend(&m_e70, sizeof(m_e70));
    GAM_SAV_Extend(&m_e74, sizeof(m_e74));
    GAM_SAV_Extend(&m_e88, sizeof(m_e88));
    GAM_SAV_Extend(&m_e8c, sizeof(m_e8c));
    GAM_SAV_Extend(&m_e90, sizeof(m_e90));
    GAM_SAV_Extend(&m_e94, sizeof(m_e94));
    GAM_SAV_Extend(&m_e98, sizeof(m_e98));
}
