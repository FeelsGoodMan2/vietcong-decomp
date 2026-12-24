#include <logs.h>
#include <string.h>

// game.dll - loading a player from a save game.

extern HANDLE g_1077774c;

struct s_GAM_PL_stats {
    void Load(char *buf, unsigned long &pos);       // 0x10171210

    unsigned char _0[0x8];
    float m_08;                             // +0x8
    unsigned char _c[0x4];
    float m_10;                             // +0x10
};

struct s_GAM_weapDef {
    int m_00;                               // +0x0
    unsigned char _4[0x80];
    float m_84;                             // +0x84
};

class c_GAM_weapon {
public:
    void Func_101c69a0();                           // 0x101c69a0
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Load(char *buf, unsigned long &pos);       // 0x101c6e90
    void Func_101ca7f0();                           // 0x101ca7f0

    s_GAM_weapDef *m_def;                   // +0x0
};

struct c_GAM_wanmSet {
    void Load(char *buf, unsigned long &pos);       // 0x101714a0
    int m_00;
};

struct s_GAM_player_ladder {
    void Load(char *buf, unsigned long &pos);       // 0x10172350
    int m_00;
};

struct s_GAM_PL_678 {
    void Load(char *buf, unsigned long &pos);       // 0x10194fd0
    int m_00;
};

// Mounted weapon.
struct s_GAM_mwp {
    void Activate(int v);                           // 0x101cf700
    int m_00;
};

// Seat of a vehicle (SIZE 0xa4).
struct s_GAM_seat {
    int m_used;                             // +0x0
    unsigned char _4[0x4];
    int m_08;                               // +0x8
    unsigned char _c[0x94];
    s_GAM_mwp *m_mwp;                       // +0xa0
};

class c_COM_Car {
public:
    s_GAM_seat *Seat(unsigned long i) 
    {
        if (i >= m_numSeats)
            return NULL;
        return &m_seats[i];
    }
    unsigned char _0[0x1c0];
    s_GAM_seat *m_seats;                    // +0x1c0
    unsigned long m_numSeats;               // +0x1c4
};

class c_COM_Ship {
public:
    s_GAM_seat *Seat(unsigned long i) 
    {
        if (i >= m_numSeats)
            return NULL;
        return &m_seats[i];
    }
    unsigned char _0[0x48];
    s_GAM_seat *m_seats;                    // +0x48
    unsigned long m_numSeats;               // +0x4c
};

class c_COM_Heli {
public:
    s_GAM_seat *Seat(unsigned long i) 
    {
        if (i >= m_numSeats)
            return NULL;
        return &m_seats[i];
    }
    unsigned char _0[0x8];
    s_GAM_seat *m_seats;                    // +0x8
    unsigned long m_numSeats;               // +0xc
};

inline void GAM_SeatActivate(c_COM_Heli *c, unsigned long i, int v)
{
    c->Seat(i)->m_mwp->Activate(v);
}

// Body found by its three-part net id.
struct s_GAM_plyBody {
    unsigned char _0[0x8];
    int m_08;                               // +0x8
    int m_0c;                               // +0xc
    int m_10;                               // +0x10
};

struct s_GAM_sphdo {
    unsigned char _0[0x38];
    void *m_38;                             // +0x38
};

struct s_GAM_PL_10c {
    int m_00;
};

struct s_GAM_eqpSlot {
    unsigned char _0[0x4];
    void *m_obj;                            // +0x4
    int m_release;                          // +0x8
    int m_0c;                               // +0xc
};

struct s_GAM_eqp3pv {
    void SetSlot(unsigned int slot, char *name);    // 0x1017ec30

    s_GAM_eqpSlot m_slots[5];
};

template <int N> struct s_GAM_block {
    int m[N / 4];
};

struct s_GAM_PL_b74 {
    int m_00;
    int m_04;
    int m_08;
};

// Order given to a player (SIZE 0x68).
struct s_GAM_PL_60 {
    int m_00;                               // +0x0
    int m_04;                               // +0x4
    unsigned char _8[0x2c];
    int m_34;                               // +0x34
    unsigned char _38[0x18];
    c_Vector3 m_50;                         // +0x50
    unsigned char _5c[0xc];
};

struct s_GAM_106bf1cc {
    int m_00;
    unsigned char _04[0x28];
};

extern s_GAM_106bf1cc g_106bf1cc[1];
extern unsigned int g_1080c770;
extern s_GAM_plyBody *g_1080c774[];

int GAM_100cd610(int a, int b);                     // 0x100cd610
s_GAM_mwp *GAM_MWP_Find(char *name);                // 0x101d0d30

inline s_GAM_plyBody *GAM_FindByNetId(int id)
{
    for (unsigned int i = 0; i < g_1080c770; i++) {
        s_GAM_plyBody *b = g_1080c774[i];
        if ((b->m_08 * 256 + b->m_0c) * 65536 + b->m_10 == id)
            return g_1080c774[i];
    }
    return NULL;
}

class c_GAM_player {
public:
    void Load(char *buf, unsigned long &pos);
    void SphDO_Add();                               // 0x10172480
    void Eqp3pv_Add(unsigned int slot, unsigned int len, char *eqp); // 0x1017e920
    void Func_1018a2b0(int a);                      // 0x1018a2b0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    void ShowRecoil(int on);                        // 0x101b63c0

    void RemoveWeapon(c_GAM_weapon *w)
    {
        for (unsigned int i = 0; i < 20; i++) {
            if (m_weapons[i] == w) {
                if (m_curWeapon == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_curWeapon = NULL;
                    m_curWeaponId = 0;
                }
                if (m_weapons[i]) {
                    m_weapons[i]->Release();
                    m_weapons[i] = NULL;
                }
                m_weaponIds[i] = 0;
                return;
            }
        }
    }
    void SetWeapon(int slot, int id, int arg);
    void ReleaseWeapons()
    {
        for (int i = 0; i < 20; i++) {
            if (m_weapons[i]) {
                m_weapons[i]->Func_101ca7f0();
                m_weapons[i]->Func_101c6c60();
                int t = GAM_100cd610(m_weapons[i]->m_def->m_00, 0);
                if (!t || g_106bf1cc[t].m_00 != 2)
                    m_weapons[i]->Func_101c69a0();
            }
        }
    }
    void ReleaseSphDO()
    {
        if (m_304) {
            COM_COL_SphDO_Remove((s_COM_COL_sphdo *)m_304);
            if (m_304->m_38)
                HeapFree(g_1077774c, 0, m_304->m_38);
            if (m_304) {
                HeapFree(g_1077774c, 0, m_304);
                m_304 = NULL;
            }
        }
    }

    int m_00;                               // +0x0
    int m_04;                               // +0x4
    int m_08;                               // +0x8
    int m_0c;                               // +0xc
    int m_10;                               // +0x10
    int m_14;                               // +0x14
    void *m_18;                             // +0x18
    s_GAM_seat *m_1c;                       // +0x1c
    int m_20;                               // +0x20
    int m_24;                               // +0x24
    int m_28;                               // +0x28
    int m_2c;                               // +0x2c
    int m_30;                               // +0x30
    c_Vector3 m_34;                         // +0x34
    c_Vector3 m_40;                         // +0x40
    c_Vector3 m_4c;                         // +0x4c
    int m_58;                               // +0x58
    int m_5c;                               // +0x5c
    s_GAM_PL_60 m_60;                       // +0x60
    unsigned long m_c8;                     // +0xc8
    unsigned long m_cc;                     // +0xcc
    c_Vector3 m_d0;                         // +0xd0
    c_Vector3 m_dc;                         // +0xdc
    unsigned char _e8[0xc];
    float m_f4;                             // +0xf4
    float m_f8;                             // +0xf8
    float m_fc;                             // +0xfc
    float m_100;                            // +0x100
    float m_104;                            // +0x104
    float m_108;                            // +0x108
    s_GAM_PL_10c *m_10c;                    // +0x10c
    unsigned char _110[0xd8];
    s_sphere m_1e8[3];                      // +0x1e8
    unsigned char _218[0xb8];
    s_GAM_PL_stats *m_2d0;                  // +0x2d0
    s_sphere m_2d4[3];                      // +0x2d4
    s_GAM_sphdo *m_304;                     // +0x304
    void *m_308;                            // +0x308
    int m_30c;                              // +0x30c
    int m_310;                              // +0x310
    int m_314;                              // +0x314
    int m_318;                              // +0x318
    char m_31c;                             // +0x31c
    unsigned char _31d[0x3];
    float m_320;                            // +0x320
    float m_324;                            // +0x324
    float m_328;                            // +0x328
    float m_32c;                            // +0x32c
    int m_330;                              // +0x330
    unsigned char _334[0x4];
    float m_338;                            // +0x338
    float m_33c;                            // +0x33c
    float m_340;                            // +0x340
    float m_344;                            // +0x344
    float m_348;                            // +0x348
    float m_34c;                            // +0x34c
    float m_350;                            // +0x350
    float m_354;                            // +0x354
    float m_358;                            // +0x358
    float m_35c;                            // +0x35c
    float m_360;                            // +0x360
    float m_364;                            // +0x364
    unsigned char _368[0x10];
    c_ISKE *m_378;                          // +0x378
    unsigned char _37c[0x2c];
    int m_weaponIds[20];                    // +0x3a8
    c_GAM_weapon *m_weapons[20];            // +0x3f8
    c_GAM_weapon *m_curWeapon;              // +0x448
    int m_curWeaponId;                      // +0x44c
    int m_450;                              // +0x450
    short m_ammo[32];                       // +0x454
    unsigned char _494[0xc];
    c_Vector3 m_4a0;                        // +0x4a0
    c_Vector3 m_4ac;                        // +0x4ac
    c_GAM_wanmSet m_4b8;                    // +0x4b8
    unsigned char _4bc[0x184];
    int m_640;                              // +0x640
    int m_644;                              // +0x644
    int m_648;                              // +0x648
    unsigned char _64c[0x10];
    int m_65c;                              // +0x65c
    int m_660;                              // +0x660
    int m_664;                              // +0x664
    int m_668;                              // +0x668
    int m_66c;                              // +0x66c
    int m_670;                              // +0x670
    int m_674;                              // +0x674
    s_GAM_PL_678 *m_678;                    // +0x678
    int m_67c;                              // +0x67c
    int m_680;                              // +0x680
    int m_684;                              // +0x684
    int m_688;                              // +0x688
    int m_68c;                              // +0x68c
    int m_690;                              // +0x690
    s_GAM_plyBody *m_694;                   // +0x694
    unsigned char _698[0x10];
    int m_6a8;                              // +0x6a8
    unsigned char _6ac[0x4];
    int m_6b0;                              // +0x6b0
    unsigned char _6b4[0x14];
    int m_6c8;                              // +0x6c8
    int m_6cc;                              // +0x6cc
    int m_6d0;                              // +0x6d0
    unsigned char _6d4[0x8];
    int m_6dc;                              // +0x6dc
    char m_6e0;                             // +0x6e0
    char m_6e1;                             // +0x6e1
    unsigned char _6e2[0x2];
    int m_6e4;                              // +0x6e4
    int m_6e8;                              // +0x6e8
    s_GAM_block<0xa4> m_6ec;                // +0x6ec
    unsigned char _790[0xd4];
    int m_864;                              // +0x864
    int m_868;                              // +0x868
    int m_86c;                              // +0x86c
    int m_870;                              // +0x870
    unsigned char _874[0x4];
    unsigned long m_878;                    // +0x878
    c_Vector3 m_87c[20];                    // +0x87c
    c_Vector3 m_96c;                        // +0x96c
    int m_978;                              // +0x978
    int m_97c;                              // +0x97c
    int m_980[2];                           // +0x980
    float m_burn[7];                        // +0x988
    unsigned char _9a4[0xc];
    int m_9b0;                              // +0x9b0
    int m_9b4;                              // +0x9b4
    int m_9b8;                              // +0x9b8
    int m_9bc;                              // +0x9bc
    int m_9c0;                              // +0x9c0
    int m_9c4;                              // +0x9c4
    int m_9c8[4];                           // +0x9c8
    unsigned char _9d8[0x40];
    s_GAM_eqp3pv m_a18;                     // +0xa18
    int m_a68;                              // +0xa68
    int m_a6c;                              // +0xa6c
    int m_a70;                              // +0xa70
    int m_a74;                              // +0xa74
    int m_a78;                              // +0xa78
    int m_a7c;                              // +0xa7c
    int m_a80;                              // +0xa80
    int m_a84;                              // +0xa84
    int m_a88[12];                          // +0xa88
    int m_ab8;                              // +0xab8
    int m_abc;                              // +0xabc
    int m_ac0;                              // +0xac0
    int m_ac4;                              // +0xac4
    int m_ac8;                              // +0xac8
    c_GAM_player *m_acc;                    // +0xacc
    unsigned char _ad0[0x24];
    int m_af4;                              // +0xaf4
    int m_af8;                              // +0xaf8
    int m_afc;                              // +0xafc
    int m_b00;                              // +0xb00
    int m_b04;                              // +0xb04
    s_GAM_player_ladder m_b08;              // +0xb08
    unsigned char _b0c[0x20];
    int m_b2c;                              // +0xb2c
    int m_b30;                              // +0xb30
    int m_b34;                              // +0xb34
    int m_b38;                              // +0xb38
    int m_b3c[12];                          // +0xb3c
    unsigned char _b6c[0x4];
    int m_b70;                              // +0xb70
    s_GAM_PL_b74 m_b74;                     // +0xb74
    unsigned char _b80[0x14];
    int m_b94[42];                          // +0xb94
    int m_c3c;                              // +0xc3c
    int m_c40;                              // +0xc40
    int m_c44;                              // +0xc44
    int m_c48;                              // +0xc48
    int m_c4c;                              // +0xc4c
    c_Vector3 m_c50;                        // +0xc50
    unsigned char _c5c[0x44];
    int m_ca0;                              // +0xca0
    int m_ca4;                              // +0xca4
};

c_GAM_weapon *GAM_WEAP_Create(c_GAM_player *pl, int id, int arg); // 0x101c6940

inline void c_GAM_player::SetWeapon(int slot, int id, int arg)
{
    if (m_weapons[slot])
        RemoveWeapon(m_weapons[slot]);
    m_weaponIds[slot] = id;
    m_weapons[slot] = GAM_WEAP_Create(this, id, arg);
    if (m_weapons[slot] && m_weapons[slot]->m_def->m_84 < 1.0f)
        m_weapons[slot]->m_def->m_84 = 2.0f;
}

// Direct read of a value from the save buffer.
#define RD(T, x) (x) = *(T *)(buf + pos); pos += sizeof(T)

// STUB: GAME 0x1016ff10 the 2 of the last weapon type compare sits in a register instead of the compare
void c_GAM_player::Load(char *buf, unsigned long &pos)
{
    unsigned long n;
    unsigned long j;
    unsigned long len;
    int ver;
    char name[256];
    char anim[256];

    m_cc &= ~2;
    if (m_04 == 1)
        LG(3, "5 pos.x: %2.2f", m_d0.x);
    RD(int, ver);
    RD(int, m_00);
    RD(int, m_04);
    RD(int, m_08);
    RD(int, m_0c);
    RD(int, m_10);
    RD(unsigned long, n);
    pos += n;
    RD(c_Vector3, m_d0);
    RD(c_Vector3, m_dc);
    RD(float, m_f4);
    RD(float, m_f8);
    RD(float, m_fc);
    RD(float, m_100);
    RD(float, m_104);
    RD(float, m_108);
    for (n = 0; n < 3; n++) {
        RD(s_sphere, m_1e8[n]);
    }
    m_2d0->Load(buf, pos);
    for (n = 0; n < 3; n++) {
        RD(s_sphere, m_2d4[n]);
    }
    RD(int, m_30c);
    RD(int, m_310);
    RD(int, m_314);
    RD(int, m_318);
    RD(char, m_31c);
    RD(float, m_320);
    m_324 = m_320;
    RD(float, m_328);
    RD(float, m_32c);
    RD(float, m_338);
    RD(float, m_33c);
    RD(float, m_340);
    RD(float, m_344);
    RD(float, m_348);
    RD(float, m_34c);
    RD(float, m_354);
    RD(float, m_350);
    RD(float, m_358);
    RD(float, m_35c);
    RD(float, m_360);
    RD(float, m_364);
    for (n = 0; n < 20; n++) {
        RD(int, m_weaponIds[n]);
    }
    for (n = 0; n < 20; n++) {
        SetWeapon(n, m_weaponIds[n], 0);
        if (m_weapons[n])
            m_weapons[n]->Load(buf, pos);
    }
    RD(unsigned long, n);
    SelectWeapon(n);
    for (n = 0; n < 32; n++) {
        RD(short, m_ammo[n]);
    }
    m_4b8.Load(buf, pos);
    RD(int, m_648);
    RD(int, m_644);
    RD(int, m_640);
    RD(int, m_664);
    RD(int, m_668);
    RD(int, m_660);
    RD(int, m_65c);
    RD(int, m_66c);
    RD(int, m_670);
    RD(int, m_674);
    RD(int, m_67c);
    RD(int, m_680);
    RD(int, m_684);
    RD(int, m_688);
    RD(int, m_68c);
    RD(int, m_690);
    RD(unsigned long, n);
    if (n == -1)
        m_694 = NULL;
    else
        m_694 = GAM_FindByNetId(n);
    RD(int, m_6a8);
    if (m_678)
        m_678->Load(buf, pos);
    RD(unsigned long, n);
    if (n) {
        int obj;
        c_Vector3 v;
        RD(int, obj);
        RD(c_Vector3, v);
        memset(&m_60, 0, sizeof(m_60));
        m_60.m_00 = 1;
        m_60.m_04 = 2;
        m_60.m_34 = obj;
        m_60.m_50 = v;
    }
    RD(unsigned long, m_c8);
    RD(void *, m_308);
    if (m_308) {
        m_308 = COM_SNEAK_Create(buf + pos, &n, m_304);
        pos += n;
    }
    RD(float, m_324);
    RD(int, m_330);
    RD(int, m_450);
    RD(c_Vector3, m_4a0);
    RD(c_Vector3, m_4ac);
    RD(int, m_6b0);
    RD(int, m_6c8);
    RD(int, m_6cc);
    RD(int, m_6d0);
    RD(int, m_6dc);
    RD(char, m_6e0);
    RD(char, m_6e1);
    RD(int, m_6e4);
    RD(int, m_6e8);
    RD(s_GAM_block<0xa4>, m_6ec);
    GAM_SAV_Get(&m_868, buf, pos, 4);
    GAM_SAV_Get(&m_86c, buf, pos, 4);
    GAM_SAV_Get(&m_870, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    if (m_14) {
        GAM_SAV_Get(&m_20, buf, pos, 4);
        GAM_SAV_Get(&m_24, buf, pos, 4);
        GAM_SAV_Get(&m_28, buf, pos, 4);
        GAM_SAV_Get(&m_2c, buf, pos, 4);
        GAM_SAV_Get(&m_30, buf, pos, 4);
        GAM_SAV_Get(&m_34, buf, pos, 0xc);
        GAM_SAV_Get(&m_40, buf, pos, 0xc);
        GAM_SAV_Get(&m_4c, buf, pos, 0xc);
        GAM_SAV_Get(&m_58, buf, pos, 0xc); // overlaps the next one, as in the original
        GAM_SAV_Get(&m_5c, buf, pos, 0xc);
    }
    switch (m_14) {
    case 1: {
        GAM_SAV_Get(&n, buf, pos, 4);
        c_COM_Car *c = COM_CAR_Get(buf + pos);
        if (!c) {
            COM_message("c_GAM_player::Load(), car not found: %s", buf + pos);
            return;
        }
        pos += n;
        m_18 = c;
        GAM_SAV_Get(&n, buf, pos, 4);
        m_1c = c->Seat(n);
        c->Seat(n)->m_used = 1;
        c->Seat(n)->m_08 = m_04 == 3;
        break;
    }
    case 2: {
        GAM_SAV_Get(&n, buf, pos, 4);
        c_COM_Ship *c = COM_SHIP_Get(buf + pos);
        if (!c) {
            COM_message("c_GAM_player::Load(), ship not found: %s", buf + pos);
            return;
        }
        pos += n;
        m_18 = c;
        GAM_SAV_Get(&n, buf, pos, 4);
        m_1c = c->Seat(n);
        c->Seat(n)->m_used = 1;
        c->Seat(n)->m_08 = m_04 == 3;
        break;
    }
    case 3: {
        GAM_SAV_Get(&n, buf, pos, 4);
        c_COM_Heli *c = COM_HELI_Get(buf + pos);
        if (!c) {
            COM_message("c_GAM_player::Load(), heli not found: %s", buf + pos);
            return;
        }
        pos += n;
        m_18 = c;
        GAM_SAV_Get(&n, buf, pos, 4);
        m_1c = c->Seat(n);
        c->Seat(n)->m_used = 1;
        c->Seat(n)->m_08 = m_04 == 3;
        if (c->Seat(n)->m_mwp)
            GAM_SeatActivate(c, n, m_10c->m_00);
        break;
    }
    case 4: {
        GAM_SAV_Get(&n, buf, pos, 4);
        s_GAM_mwp *w = GAM_MWP_Find(buf + pos);
        if (!w) {
            COM_message("c_GAM_player::Load(), mwp not found: %s", buf + pos);
            return;
        }
        pos += n;
        m_18 = w;
        m_1c = NULL;
        w->Activate(m_10c->m_00);
        break;
    }
    }
    GAM_SAV_Get(&n, buf, pos, 4);
    if (n) {
        SKE_DTH_Load(buf + pos, n, m_378);
        pos += n;
    }
    GAM_SAV_Get(&m_878, buf, pos, 4);
    for (n = 0; n < m_878; n++)
        GAM_SAV_Get(&m_87c[n], buf, pos, 0xc);
    GAM_SAV_Get(&m_96c, buf, pos, 0xc);
    GAM_SAV_Get(&m_978, buf, pos, 4);
    GAM_SAV_Get(&m_97c, buf, pos, 4);
    GAM_SAV_Get(&n, buf, pos, 4);
    if (n) {
        ShowRecoil(1);
        GAM_SAV_Get(&m_9b0, buf, pos, 4);
        GAM_SAV_Get(&m_9b4, buf, pos, 4);
    } else
        ShowRecoil(0);
    GAM_SAV_Get(m_980, buf, pos, 0x24);
    GAM_SAV_Get(&m_9b8, buf, pos, 4);
    GAM_SAV_Get(&m_9bc, buf, pos, 4);
    GAM_SAV_Get(&m_9c0, buf, pos, 4);
    GAM_SAV_Get(&m_9c4, buf, pos, 4);
    GAM_SAV_Get(m_9c8, buf, pos, 0x10);
    for (n = 0; n < 4; n++) {
        GAM_SAV_Get(&len, buf, pos, 4);
        if (len) {
            GAM_SAV_Get(name, buf, pos, len);
            GAM_SAV_Get(&len, buf, pos, 4);
            Eqp3pv_Add(n, len, name);
        }
    }
    {
        for (int i = 0; i < 5; i++) {
            if (m_a18.m_slots[i].m_obj)
                m_a18.m_slots[i].m_release = 1;
        }
    }
    m_a68 = -1;
    GAM_SAV_Get(&m_a68, buf, pos, 4);
    GAM_SAV_Get(&m_a6c, buf, pos, 4);
    for (j = 0; j < 5; j++) {
        unsigned long l;
        GAM_SAV_Get(&l, buf, pos, 4);
        if (l) {
            GAM_SAV_Get(anim, buf, pos, l);
            m_a18.SetSlot(j, anim);
        }
    }
    GAM_SAV_Get(&m_a70, buf, pos, 4);
    GAM_SAV_Get(&m_a74, buf, pos, 4);
    GAM_SAV_Get(&m_a78, buf, pos, 4);
    GAM_SAV_Get(&m_a7c, buf, pos, 4);
    GAM_SAV_Get(&m_a80, buf, pos, 4);
    GAM_SAV_Get(&m_a84, buf, pos, 4);
    GAM_SAV_Get(m_a88, buf, pos, 0x30);
    GAM_SAV_Get(&m_ab8, buf, pos, 4);
    GAM_SAV_Get(&m_abc, buf, pos, 4);
    GAM_SAV_Get(&m_ac0, buf, pos, 4);
    GAM_SAV_Get(&m_ac4, buf, pos, 4);
    GAM_SAV_Get(&m_ac8, buf, pos, 4);
    GAM_SAV_Get(&m_acc, buf, pos, 0x28);
    m_acc = this;
    GAM_SAV_Get(&m_af4, buf, pos, 4);
    GAM_SAV_Get(&m_af8, buf, pos, 4);
    GAM_SAV_Get(&m_afc, buf, pos, 4);
    GAM_SAV_Get(&m_b00, buf, pos, 4);
    GAM_SAV_Get(&m_b04, buf, pos, 4);
    GAM_SAV_Get(&m_b2c, buf, pos, 4);
    m_b08.Load(buf, pos);
    GAM_SAV_Get(&m_b30, buf, pos, 4);
    GAM_SAV_Get(&m_b34, buf, pos, 4);
    GAM_SAV_Get(&m_b38, buf, pos, 4);
    GAM_SAV_Get(m_b3c, buf, pos, 0x30);
    GAM_SAV_Get(&m_b70, buf, pos, 4);
    memset(&m_b74, 0, sizeof(m_b74));
    GAM_SAV_Get(m_b94, buf, pos, 0xa8);
    GAM_SAV_Get(&m_c3c, buf, pos, 4);
    GAM_SAV_Get(&m_c40, buf, pos, 4);
    GAM_SAV_Get(&m_c44, buf, pos, 4);
    GAM_SAV_Get(&m_c48, buf, pos, 4);
    GAM_SAV_Get(&m_c4c, buf, pos, 4);
    GAM_SAV_Get(&m_c50, buf, pos, 0xc);
    GAM_SAV_Get(&m_864, buf, pos, 4);
    switch (ver) {
    default:
        m_ca0 = 0;
        m_ca4 = 0;
        break;
    case 3:
        GAM_SAV_Get(&m_ca0, buf, pos, 4);
        GAM_SAV_Get(&m_ca4, buf, pos, 4);
        GAM_SAV_Get(&m_cc, buf, pos, 4);
        break;
    case 2:
        GAM_SAV_Get(&m_ca0, buf, pos, 4);
        GAM_SAV_Get(&m_ca4, buf, pos, 4);
        break;
    }
    if (m_c8 & 0x100) {
        for (unsigned long k = 0; k < 6; k++) {
            float b = m_burn[k];
            if (b > 0.0f)
                ISKE_BURN_InitArea(m_378, k, b);
        }
    }
    if (!m_14 && m_2d0->m_08 > -m_2d0->m_10)
        SphDO_Add();
    else {
        ReleaseSphDO();
        if (!(m_2d0->m_08 > -m_2d0->m_10)) {
            ReleaseWeapons();
        }
    }
    if (m_04 == 1)
        LG(3, "6 pos.x: %2.2f", m_d0.x);
    Func_1018a2b0(1);
}
