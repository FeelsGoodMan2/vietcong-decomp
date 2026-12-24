// Swarm 82, part 4: saving a player or soldier.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct c_ISKE { int _00[0x28]; void *m_dth; };      // +0xa0 dying
__declspec(dllimport) void GAM_SAV_Extend(void *p, unsigned long n);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_SNEAK_GetData(void *s, char *buf, unsigned long *n);
__declspec(dllimport) int SKE_DTH_Save(unsigned char *buf, unsigned long *n, void *d);

struct s_GAM_area {                 // SIZE 0x1c, part of the body
    char m_id;
    int m_04[3];
    float m_10;                     // +0x10 health
    int _14[2];
};
struct s_GAM_PL_stats {
    int _00[2];
    float m_8, m_c, m_10, m_14;
    unsigned int m_18;              // +0x18 number of areas
    s_GAM_area *m_1c;
};
struct c_COM_Veh82 {
    int m_0;
    char *m_4;                      // +0x4 name
    char *m_8;                      // +0x8 places in a helicopter; the name itself for a mounted gun
    int _0c[0xf];
    char *m_48;                     // +0x48 places in a ship
    int _4c[0x5d];
    char *m_1c0;                    // +0x1c0 places in a car
};
struct s_COM_Car_Entry { int _00[0x29]; };          // SIZE 0xa4
struct s_GAM_gn82 {
    int _00[2];
    int m_8, m_c, m_10;             // +0x8 side, group, number
    int GetSaveId() { return (((m_8 << 8) + m_c) << 16) + m_10; }
};
class c_GAM_wpnSave {
public:
    void Save();                                    // 0x101c6d80
};
class c_GAM_slotSave {
public:
    void Save();                                    // 0x101712c0
    int _00[0x62];
};
class s_GAM_player_ladder {
public:
    void Save();                                    // 0x101722a0
    int _00[9];
};
class c_GAM_player_AI {
public:
    void Save();                                    // 0x10194520
};
struct s_GAM_named82 { char *m_0; int m_4; int _8[2]; };
struct s_GAM_a18 {
    s_GAM_named82 m_0[5];
    int m_50, m_54;
};

class c_GAM_player {
public:
    void Save();                                    // 0x10171790
    int _0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;                       // +0x14 in a vehicle: 1 car, 2 ship, 3 helicopter, 4 mounted gun
    c_COM_Veh82 *m_18;
    char *m_1c;                     // +0x1c place in the vehicle
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    c_Vector3 m_34;
    c_Vector3 m_40;
    c_Vector3 m_4c;
    float m_58;
    float m_5c;
    int m_60;
    int _64[12];
    int m_94;
    int _98[6];
    c_Vector3 m_b0;
    int _bc[3];
    unsigned int m_c8;
    int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[3];
    int m_f4;
    int m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108;
    int _10c[55];
    s_sphere m_1e8[3];
    int _218[46];
    s_GAM_PL_stats *m_2d0;
    s_sphere m_2d4[3];
    int _304;
    void *m_308;                    // +0x308 sneaking
    int m_30c;
    int m_310;
    int m_314;
    int m_318;
    char m_31c;
    int m_320;
    int m_324;
    int m_328;
    int m_32c;
    int m_330;
    int _334;
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    int m_348;
    int m_34c;
    int m_350;
    int m_354;
    int m_358;
    int m_35c;
    int m_360;
    int m_364;
    int _368[4];
    c_ISKE *m_378;
    int _37c[11];
    int m_3a8[0x14];                // +0x3a8 what is in the slots
    c_GAM_wpnSave *m_3f8[0x14];
    c_GAM_wpnSave *m_448;
    int _44c;
    int m_450;
    short m_454[0x20];              // +0x454 ammunition
    int _494[3];
    c_Vector3 m_4a0;
    c_Vector3 m_4ac;
    c_GAM_slotSave m_4b8;
    int m_640;
    int m_644;
    int m_648;
    int _64c[4];
    int m_65c;
    int m_660;
    int m_664;
    int m_668;
    int m_66c;
    int m_670;
    int m_674;
    c_GAM_player_AI *m_678;
    int m_67c;
    int m_680;
    int m_684;
    int m_688;
    int m_68c;
    int m_690;
    s_GAM_gn82 *m_694;
    int _698[4];
    int m_6a8;
    int m_6ac;
    int m_6b0;
    int _6b4[3];
    int m_6c0;
    int _6c4;
    int m_6c8;
    int m_6cc;
    int m_6d0;
    int _6d4[2];
    int m_6dc;
    char m_6e0;
    char m_6e1;
    int m_6e4;
    int m_6e8;
    int m_6ec[41];
    int _790[53];
    int m_864;
    int m_868;
    int m_86c;
    int m_870;
    int _874;
    unsigned int m_878;
    c_Vector3 m_87c[20];
    c_Vector3 m_96c;
    int m_978;
    int m_97c;
    int m_980[9];
    int _9a4[3];
    int m_9b0;
    int m_9b4;
    int m_9b8;
    int m_9bc;
    int m_9c0;
    int m_9c4;
    int m_9c8[4];
    s_GAM_named82 m_9d8[4];
    s_GAM_a18 m_a18;
    int m_a70;
    int m_a74;
    int m_a78;
    int m_a7c;
    int m_a80;
    int m_a84;
    int m_a88[12];
    int m_ab8;
    int m_abc;
    int m_ac0;
    int m_ac4;
    int m_ac8;
    int m_acc[10];
    int m_af4;
    int m_af8;
    int m_afc;
    int m_b00;
    int m_b04;
    s_GAM_player_ladder m_b08;
    int m_b2c;
    int m_b30;
    int m_b34;
    int m_b38;
    int m_b3c[12];
    int _b6c;
    int m_b70;
    int _b74[8];
    int m_b94[42];
    int m_c3c;
    int m_c40;
    int m_c44;
    int m_c48;
    int m_c4c;
    c_Vector3 m_c50;
    int _c5c[17];
    int m_ca0;
    int m_ca4;
    int _ca8[70];
};
typedef char sz_pl[sizeof(c_GAM_player) == 0xdc0 ? 1 : -1];
extern unsigned char *g_1080d5dc;

// STUB: GAME 0x10171790 complete, stack order differs
void c_GAM_player::Save()
{
    unsigned long n;
    unsigned int k, cur, len, i;
    char buf[0x100];

    n = 3;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(this, 4);
    GAM_SAV_Extend(&m_4, sizeof(m_4));
    GAM_SAV_Extend(&m_8, sizeof(m_8));
    GAM_SAV_Extend(&m_c, sizeof(m_c));
    GAM_SAV_Extend(&m_10, sizeof(m_10));
    n = 0;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&m_d0, sizeof(m_d0));
    GAM_SAV_Extend(&m_dc, sizeof(m_dc));
    GAM_SAV_Extend(&m_f4, sizeof(m_f4));
    GAM_SAV_Extend(&m_f8, sizeof(m_f8));
    GAM_SAV_Extend(&m_fc, sizeof(m_fc));
    GAM_SAV_Extend(&m_100, sizeof(m_100));
    GAM_SAV_Extend(&m_104, sizeof(m_104));
    GAM_SAV_Extend(&m_108, sizeof(m_108));
    for (n = 0; n < 3; n++)
        GAM_SAV_Extend(&m_1e8[n], sizeof(m_1e8[n]));
    s_GAM_PL_stats *st = m_2d0;
    GAM_SAV_Extend(&st->m_8, 4);
    GAM_SAV_Extend(&st->m_8, 4);
    GAM_SAV_Extend(&st->m_10, 4);
    GAM_SAV_Extend(&st->m_14, 4);
    GAM_SAV_Extend(&st->m_c, 4);
    GAM_SAV_Extend(&st->m_18, 4);
    for (k = 0; k < st->m_18; k++) {
        GAM_SAV_Extend(&st->m_1c[k].m_id, 1);
        GAM_SAV_Extend(&st->m_1c[k].m_10, 4);
    }
    for (n = 0; n < 3; n++)
        GAM_SAV_Extend(&m_2d4[n], sizeof(m_2d4[n]));
    GAM_SAV_Extend(&m_30c, sizeof(m_30c));
    GAM_SAV_Extend(&m_310, sizeof(m_310));
    GAM_SAV_Extend(&m_314, sizeof(m_314));
    GAM_SAV_Extend(&m_318, sizeof(m_318));
    GAM_SAV_Extend(&m_31c, sizeof(m_31c));
    GAM_SAV_Extend(&m_320, sizeof(m_320));
    GAM_SAV_Extend(&m_328, sizeof(m_328));
    GAM_SAV_Extend(&m_32c, sizeof(m_32c));
    GAM_SAV_Extend(&m_338, sizeof(m_338));
    GAM_SAV_Extend(&m_33c, sizeof(m_33c));
    GAM_SAV_Extend(&m_340, sizeof(m_340));
    GAM_SAV_Extend(&m_344, sizeof(m_344));
    GAM_SAV_Extend(&m_348, sizeof(m_348));
    GAM_SAV_Extend(&m_34c, sizeof(m_34c));
    GAM_SAV_Extend(&m_354, sizeof(m_354));
    GAM_SAV_Extend(&m_350, sizeof(m_350));
    GAM_SAV_Extend(&m_358, sizeof(m_358));
    GAM_SAV_Extend(&m_35c, sizeof(m_35c));
    GAM_SAV_Extend(&m_360, sizeof(m_360));
    GAM_SAV_Extend(&m_364, sizeof(m_364));
    for (n = 0; n < 0x14; n++)
        GAM_SAV_Extend(&m_3a8[n], 4);
    cur = 0;
    for (n = 0; n < 0x14; n++) {
        if (m_3f8[n])
            m_3f8[n]->Save();
        if (m_3f8[n] == m_448)
            cur = n;
    }
    GAM_SAV_Extend(&cur, 4);
    for (n = 0; n < 0x20; n++)
        GAM_SAV_Extend(&m_454[n], 2);
    m_4b8.Save();
    GAM_SAV_Extend(&m_648, sizeof(m_648));
    GAM_SAV_Extend(&m_644, sizeof(m_644));
    GAM_SAV_Extend(&m_640, sizeof(m_640));
    GAM_SAV_Extend(&m_664, sizeof(m_664));
    GAM_SAV_Extend(&m_668, sizeof(m_668));
    GAM_SAV_Extend(&m_660, sizeof(m_660));
    GAM_SAV_Extend(&m_65c, sizeof(m_65c));
    GAM_SAV_Extend(&m_66c, sizeof(m_66c));
    GAM_SAV_Extend(&m_670, sizeof(m_670));
    GAM_SAV_Extend(&m_674, sizeof(m_674));
    GAM_SAV_Extend(&m_67c, sizeof(m_67c));
    GAM_SAV_Extend(&m_680, sizeof(m_680));
    GAM_SAV_Extend(&m_684, sizeof(m_684));
    GAM_SAV_Extend(&m_688, sizeof(m_688));
    GAM_SAV_Extend(&m_68c, sizeof(m_68c));
    GAM_SAV_Extend(&m_690, sizeof(m_690));
    if (m_694)
        n = m_694->GetSaveId();
    else
        n = -1;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&m_6a8, sizeof(m_6a8));
    if (m_678)
        m_678->Save();
    if (m_60) {
        n = 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(&m_94, sizeof(m_94));
        GAM_SAV_Extend(&m_b0, sizeof(m_b0));
    } else {
        GAM_SAV_Extend(&m_60, sizeof(m_60));
    }
    GAM_SAV_Extend(&m_c8, sizeof(m_c8));
    GAM_SAV_Extend(&m_308, sizeof(m_308));
    if (m_308) {
        COM_SNEAK_GetData(m_308, buf, &n);
        GAM_SAV_Extend(buf, n);
    }
    GAM_SAV_Extend(&m_324, sizeof(m_324));
    GAM_SAV_Extend(&m_330, sizeof(m_330));
    GAM_SAV_Extend(&m_450, sizeof(m_450));
    GAM_SAV_Extend(&m_4a0, sizeof(m_4a0));
    GAM_SAV_Extend(&m_4ac, sizeof(m_4ac));
    GAM_SAV_Extend(&m_6b0, sizeof(m_6b0));
    if (m_6ac)
        COM_message("c_GAM_player::Save() : this->drop_id!=0");
    if (m_6c0)
        COM_message("c_GAM_player::Save() : this->PICKUP_request_send!=0");
    GAM_SAV_Extend(&m_6c8, sizeof(m_6c8));
    GAM_SAV_Extend(&m_6cc, sizeof(m_6cc));
    GAM_SAV_Extend(&m_6d0, sizeof(m_6d0));
    GAM_SAV_Extend(&m_6dc, sizeof(m_6dc));
    GAM_SAV_Extend(&m_6e0, sizeof(m_6e0));
    GAM_SAV_Extend(&m_6e1, sizeof(m_6e1));
    GAM_SAV_Extend(&m_6e4, sizeof(m_6e4));
    GAM_SAV_Extend(&m_6e8, sizeof(m_6e8));
    GAM_SAV_Extend(&m_6ec, sizeof(m_6ec));
    GAM_SAV_Extend(&m_868, sizeof(m_868));
    GAM_SAV_Extend(&m_86c, sizeof(m_86c));
    GAM_SAV_Extend(&m_870, sizeof(m_870));
    GAM_SAV_Extend(&m_14, sizeof(m_14));
    if (m_14) {
        GAM_SAV_Extend(&m_20, sizeof(m_20));
        GAM_SAV_Extend(&m_24, sizeof(m_24));
        GAM_SAV_Extend(&m_28, sizeof(m_28));
        GAM_SAV_Extend(&m_2c, sizeof(m_2c));
        GAM_SAV_Extend(&m_30, sizeof(m_30));
        GAM_SAV_Extend(&m_34, sizeof(m_34));
        GAM_SAV_Extend(&m_40, sizeof(m_40));
        GAM_SAV_Extend(&m_4c, sizeof(m_4c));
        // the original saves three words from both, although they are single ones
        GAM_SAV_Extend(&m_58, 0xc);
        GAM_SAV_Extend(&m_5c, 0xc);
    }
    switch (m_14) {
    case 1:
        n = strlen(m_18->m_4) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_18->m_4, n);
        n = (s_COM_Car_Entry *)m_1c - (s_COM_Car_Entry *)m_18->m_1c0;
        GAM_SAV_Extend(&n, 4);
        break;
    case 2:
        n = strlen(m_18->m_4) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_18->m_4, n);
        n = (s_COM_Car_Entry *)m_1c - (s_COM_Car_Entry *)m_18->m_48;
        GAM_SAV_Extend(&n, 4);
        break;
    case 3:
        n = strlen(m_18->m_4) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_18->m_4, n);
        n = (s_COM_Car_Entry *)m_1c - (s_COM_Car_Entry *)m_18->m_8;
        GAM_SAV_Extend(&n, 4);
        break;
    case 4:
        n = strlen((char *)&m_18->m_8) + 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(&m_18->m_8, n);
        break;
    }
    if (m_378->m_dth) {
        n = 2000000;
        if (SKE_DTH_Save(g_1080d5dc, &n, m_378->m_dth)) {
            GAM_SAV_Extend(&n, 4);
            GAM_SAV_Extend(g_1080d5dc, n);
        }
    } else {
        n = 0;
        GAM_SAV_Extend(&n, 4);
    }
    GAM_SAV_Extend(&m_878, sizeof(m_878));
    for (n = 0; n < m_878; n++)
        GAM_SAV_Extend(&m_87c[n], sizeof(m_87c[n]));
    GAM_SAV_Extend(&m_96c, sizeof(m_96c));
    GAM_SAV_Extend(&m_978, sizeof(m_978));
    GAM_SAV_Extend(&m_97c, sizeof(m_97c));
    if (m_c8 & 0x200) {
        n = 1;
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(&m_9b0, sizeof(m_9b0));
        GAM_SAV_Extend(&m_9b4, sizeof(m_9b4));
    } else {
        n = 0;
        GAM_SAV_Extend(&n, 4);
    }
    GAM_SAV_Extend(&m_980, sizeof(m_980));
    GAM_SAV_Extend(&m_9b8, sizeof(m_9b8));
    GAM_SAV_Extend(&m_9bc, sizeof(m_9bc));
    GAM_SAV_Extend(&m_9c0, sizeof(m_9c0));
    GAM_SAV_Extend(&m_9c4, sizeof(m_9c4));
    GAM_SAV_Extend(&m_9c8, sizeof(m_9c8));
    for (n = 0; n < 4; n++) {
        if (m_9d8[n].m_0) {
            len = strlen(m_9d8[n].m_0) + 1;
            GAM_SAV_Extend(&len, 4);
            GAM_SAV_Extend(m_9d8[n].m_0, len);
            GAM_SAV_Extend(&m_9d8[n].m_4, 4);
        } else {
            len = 0;
            GAM_SAV_Extend(&len, 4);
        }
    }
    GAM_SAV_Extend(&m_a18.m_50, 4);
    GAM_SAV_Extend(&m_a18.m_54, 4);
    for (i = 0; i < 5; i++) {
        if (m_a18.m_0[i].m_4) {
            k = strlen(m_a18.m_0[i].m_0) + 1;
            GAM_SAV_Extend(&k, 4);
            GAM_SAV_Extend(m_a18.m_0[i].m_0, k);
        } else {
            k = 0;
            GAM_SAV_Extend(&k, 4);
        }
    }
    GAM_SAV_Extend(&m_a70, sizeof(m_a70));
    GAM_SAV_Extend(&m_a74, sizeof(m_a74));
    GAM_SAV_Extend(&m_a78, sizeof(m_a78));
    GAM_SAV_Extend(&m_a7c, sizeof(m_a7c));
    GAM_SAV_Extend(&m_a80, sizeof(m_a80));
    GAM_SAV_Extend(&m_a84, sizeof(m_a84));
    GAM_SAV_Extend(&m_a88, sizeof(m_a88));
    GAM_SAV_Extend(&m_ab8, sizeof(m_ab8));
    GAM_SAV_Extend(&m_abc, sizeof(m_abc));
    GAM_SAV_Extend(&m_ac0, sizeof(m_ac0));
    GAM_SAV_Extend(&m_ac4, sizeof(m_ac4));
    GAM_SAV_Extend(&m_ac8, sizeof(m_ac8));
    GAM_SAV_Extend(&m_acc, sizeof(m_acc));
    GAM_SAV_Extend(&m_af4, sizeof(m_af4));
    GAM_SAV_Extend(&m_af8, sizeof(m_af8));
    GAM_SAV_Extend(&m_afc, sizeof(m_afc));
    GAM_SAV_Extend(&m_b00, sizeof(m_b00));
    GAM_SAV_Extend(&m_b04, sizeof(m_b04));
    GAM_SAV_Extend(&m_b2c, sizeof(m_b2c));
    m_b08.Save();
    GAM_SAV_Extend(&m_b30, sizeof(m_b30));
    GAM_SAV_Extend(&m_b34, sizeof(m_b34));
    GAM_SAV_Extend(&m_b38, sizeof(m_b38));
    GAM_SAV_Extend(&m_b3c, sizeof(m_b3c));
    GAM_SAV_Extend(&m_b70, sizeof(m_b70));
    GAM_SAV_Extend(&m_b94, sizeof(m_b94));
    GAM_SAV_Extend(&m_c3c, sizeof(m_c3c));
    GAM_SAV_Extend(&m_c40, sizeof(m_c40));
    GAM_SAV_Extend(&m_c44, sizeof(m_c44));
    GAM_SAV_Extend(&m_c48, sizeof(m_c48));
    GAM_SAV_Extend(&m_c4c, sizeof(m_c4c));
    GAM_SAV_Extend(&m_c50, sizeof(m_c50));
    GAM_SAV_Extend(&m_864, sizeof(m_864));
    GAM_SAV_Extend(&m_ca0, sizeof(m_ca0));
    GAM_SAV_Extend(&m_ca4, sizeof(m_ca4));
    GAM_SAV_Extend(&m_cc, sizeof(m_cc));
}
