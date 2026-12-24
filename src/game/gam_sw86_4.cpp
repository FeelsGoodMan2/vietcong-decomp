// Swarm worker 86: debug overlay with the state of a player and its AI.
struct c_Vector3 {
    float x, y, z;
};
struct s_GAM_86hp4 {
    int _00[2];
    float m_8;
    int _0c;
    float m_10;
};
struct s_GAM_86isk4 {
    char _00[0xa0];
    int m_a0;
};
class c_GAM_player;
struct s_GAM_86ai4 {
    char _00[0x20];
    int m_20;                                       // +0x20
    char _24[0x38 - 0x24];
    float m_38;                                     // +0x38
    char _3c[0x50 - 0x3c];
    int m_50;                                       // +0x50
    char _54[0x170 - 0x54];
    int m_170;                                      // +0x170
    char _174[0x18c - 0x174];
    int m_18c;                                      // +0x18c
    float m_190;
    char _194[0x1b4 - 0x194];
    int m_1b4;                                      // +0x1b4
    char _1b8[0x1cc - 0x1b8];
    float m_1cc;                                    // +0x1cc
    char _1d0[0x1d8 - 0x1d0];
    float m_1d8;                                    // +0x1d8
    char _1dc[0x20c - 0x1dc];
    int m_20c;                                      // +0x20c
    float m_210;
    char _214[0x238 - 0x214];
    int m_238;                                      // +0x238
    float m_23c;
    char _240[0x280 - 0x240];
    c_GAM_player *m_280;                            // +0x280
    float m_284;
    char _288[0x324 - 0x288];
    int m_324;                                      // +0x324
    int m_328;
    char _32c[0xb38 - 0x32c];
    float m_b38;                                    // +0xb38
};
class c_GAM_player {
public:
    float GetPhaseTime();                           // 0x1018c880
    c_Vector3 *Get_10c_28();                        // 0x10181500
    c_Vector3 Get_d0();                             // 0x1018b9a0
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40

    int _00[2];
    int m_8;
    int m_c;
    int m_10;
    int _14[(0xf8 - 0x14) / 4];
    float m_f8;                                     // +0xf8
    int _fc;
    float m_100;
    float m_104;
    int _108[(0x378 - 0x108) / 4];
    s_GAM_86isk4 *m_378;                            // +0x378
    int _37c[(0x500 - 0x37c) / 4];
    int m_500;                                      // +0x500
    int _504[2];
    int m_50c;
    int _510[3];
    float m_51c;
    int _520[3];
    int m_52c;
    int _530[3];
    float m_53c;
    int _540[3];
    int m_54c;
    int _550[3];
    float m_55c;
    int _560[3];
    int m_56c;
    int _570[3];
    float m_57c;
    int _580[(0x678 - 0x580) / 4];
    s_GAM_86ai4 *m_678;                             // +0x678
    int _67c[(0x2d0 + 0x1000 - 0x67c) / 4];
    s_GAM_86hp4 *&Hp() { return *(s_GAM_86hp4 **)&_14[(0x2d0 - 0x14) / 4]; }
    float &NoSph() { return *(float *)&_67c[(0xc74 - 0x67c) / 4]; }
};
#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); \
    virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_86drv4 {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void X56(); virtual void X57(); virtual void X58();
    virtual unsigned int LineH(int font);           // +0xec
    virtual void X60(); virtual void X61(); virtual void X62();
    virtual void __cdecl Print(float x, float y, int a, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_86drv4 *g_1077748c;
extern float g_107774b8;
extern int g_10778f4c, g_10778f50;
extern float g_10778f54;
extern char g_10209fbc[][0x20];
extern char g_1080c158[];
extern char g_1080c2e8[];
extern char g_1080c3b0[];
extern char g_1080c478[];

#define ROW g_1077748c->Print(10.0f, g_107774b8, 1, 1.0f, 1.0f
#define NEXT g_107774b8 += g_1077748c->LineH(g_10778f4c) * g_10778f54

// STUB: GAME 0x1012b1d0 value caching and frame differ (emutest OK)
void GAM_1012b1d0(c_GAM_player *p)
{
    if (!p)
        return;
    ROW, g_10778f50, "side/group/memid : %d/%d/%d   [ %s ]  hp: %2.2f/%2.2f ph: %2.2f", p->m_8, p->m_c, p->m_10,
        p->Get_10c_28(), p->Hp()->m_8, p->Hp()->m_10, p->GetPhaseTime());
    NEXT;
    ROW, g_10778f50, "rz: %2.2f %2.2f %2.2f  rx: %2.2f %2.2f dth:%08x", p->Get_fc(), p->m_100, p->m_104,
        p->Get_f4(), p->m_f8, p->m_378->m_a0);
    NEXT;
    ROW, g_10778f50, "x:%2.2f y:%2.2f z:%2.2f  nosphdo: %2.2f", p->Get_d0().x, p->Get_d0().y, p->Get_d0().z,
        p->NoSph());
    NEXT;
    ROW, g_10778f50, "mbufs: %d   %d/%2.2f  %d/%2.2f  %d/%2.2f  %d/%2.2f", p->m_500, p->m_50c, p->m_51c,
        p->m_52c, p->m_53c, p->m_54c, p->m_55c, p->m_56c, p->m_57c);
    NEXT;
    s_GAM_86ai4 *ai = p->m_678;
    if (!ai)
        return;
    ROW, g_10778f50, "HID_status: %s  HID_timer: %2.2f  OccHD: %d  CoverTimer: %2.2f", g_10209fbc[ai->m_18c],
        ai->m_190, ai->m_1b4, ai->m_1d8);
    NEXT;
    ROW, -1, "battlemode: %d   battletimer: %2.2f  respondtimer: %2.2f  FAT_nexttest_time: %2.2f", ai->m_20c,
        ai->m_210, ai->m_1cc, ai->m_284);
    NEXT;
    ROW, g_10778f50, "peacemode: %d   peacetimer: %2.2f", ai->m_238, ai->m_23c);
    NEXT;
    if (ai->m_280) {
        ROW, g_10778f50, "Get_FAT_target: %s [ %d, %d, %d ]", ai->m_280->Get_10c_28(), ai->m_280->m_8,
            ai->m_280->m_c, ai->m_280->m_10);
        NEXT;
    }
    ROW, g_10778f50, "L0_task: %d  exdist: %2.2f", ai->m_20, ai->m_38);
    NEXT;
    ROW, g_10778f50, "L1_task: %d", ai->m_50);
    NEXT;
    ROW, g_10778f50, "L2_task: %d", ai->m_170);
    NEXT;
    ROW, g_10778f50, "situation, all: %d ens: %d  danger: %2.2f", ai->m_324, ai->m_328, ai->m_b38);
    NEXT;
    ROW, g_10778f50, "L0 : %s", g_1080c158);
    NEXT;
    ROW, g_10778f50, "L2 : %s", g_1080c2e8);
    NEXT;
    ROW, g_10778f50, "Pose : %s", g_1080c3b0);
    NEXT;
    ROW, g_10778f50, "Last respond : %s", g_1080c478);
    NEXT;
}
