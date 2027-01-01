// Start-up routines the original runs before DllMain (table of 106 at 0x10202004), in its order. The entries that are
// only a `ret` are left out, so is 0x100c4a50 (2048 empty constructors).
#include <stdlib.h>

void GAM_100367c0();                                // 0x100367c0
void GAM_10037520();                                // 0x10037520
void GAM_100a7e20();                                // 0x100a7e20
void GAM_100a7e40();                                // 0x100a7e40
void ED_InitIconQuad();                             // 0x100a7e60
void GAM_InitQuadUv();                              // 0x100a7f20
void GAM_InitWingB();                               // 0x100a9850
void GAM_InitUvB();                                 // 0x100a9910
void GAM_InitWingC();                               // 0x100ab9e0
void GAM_InitColTab2();                             // 0x100abaa0
void GAM_InitWingD();                               // 0x100adb90
void GAM_InitColTab();                              // 0x100adc50
void GAM_100b1290();                                // 0x100b1290
void GAM_100b12c0();                                // 0x100b12c0
void GAM_100b4030();                                // 0x100b4030
void GAM_100b4060();                                // 0x100b4060
void GAM_100b6c40();                                // 0x100b6c40
void GAM_100b6c70();                                // 0x100b6c70
void GAM_100b99b0();                                // 0x100b99b0
void GAM_100b99e0();                                // 0x100b99e0
void GAM_100bec30();                                // 0x100bec30
void GAM_100bec50();                                // 0x100bec50
void GAM_100c4a10();                                // 0x100c4a10
void GAM_100c4a90();                                // 0x100c4a90
void GAM_100d3eb0();                                // 0x100d3eb0
void GAM_InitAxes();                                // 0x100db610
void GAM_100e6a20();                                // 0x100e6a20
void GAM_InitOptDefs();                             // 0x1010ec60
void GAM_101112a0();                                // 0x101112a0
void GAM_10112700();                                // 0x10112700
void GAM_10112730();                                // 0x10112730
void GAM_10112740();                                // 0x10112740
void GAM_1011ed70();                                // 0x1011ed70
void GAM_1011ed90();                                // 0x1011ed90
void GAM_10122e50();                                // 0x10122e50
void GAM_10128a10();                                // 0x10128a10
void GAM_InitTracerOffs();                          // 0x10128a70
void GAM_101368b0();                                // 0x101368b0
void GAM_RandomizeSlots();                          // 0x1013cbb0
void GAM_1013cc40();                                // 0x1013cc40
void GAM_1013cc50();                                // 0x1013cc50
void GAM_1013cc70();                                // 0x1013cc70
void GAM_1013cc80();                                // 0x1013cc80
void GAM_1014b070();                                // 0x1014b070
void GAM_1014b120();                                // 0x1014b120
void GAM_1014b140();                                // 0x1014b140
void GAM_1014b150();                                // 0x1014b150
void GAM_InitDirs();                                // 0x1016e8d0
void GAM_InitEdges();                               // 0x1017c500
void GAM_InitDirTab();                              // 0x101b1630
void GAM_101c2970();                                // 0x101c2970

void GAM_NodPairs_Release();                        // 0x100372e0
void GAM_100373c0();                                // 0x100373c0
void GAM_10037430();                                // 0x10037430
void GAM_10037560();                                // 0x10037560
void GAM_UnloadPlugin();                            // 0x10111250
void GAM_1012e3e0();                                // 0x1012e3e0
void GAM_FreeLinks();                               // 0x1014b0d0

class c_GAM_224320 {
public:
    c_GAM_224320();                                 // 0x10023eb0
    ~c_GAM_224320();                                // 0x10023ea0

    unsigned char _000[0x24c];
    void *m_24c;                    // +0x24c
    int m_250;                      // +0x250
    int m_254;                      // +0x254
};

class c_GAM_camDef {
public:
    c_GAM_camDef();                                 // 0x100a1540
    void Reset();                                   // 0x100a1800
};

struct s_GAM_srvOpt {
    const char *m_name;
    int m_type;
    int m_min;
    int m_max;
    int m_def;
    int m_off;                      // +0x14  in the server settings
};

extern c_GAM_224320 g_10224320;
extern int g_106ab3b8;
extern int g_106ab3bc;
extern int g_106ab3c0;
extern int g_106ab3c4;
extern int g_10230270;
extern int g_10230274;
extern int g_10230278;
extern int g_1022eae8;
extern int g_1022eaec;
extern int g_1022eaf0;
extern c_GAM_camDef g_1022ceb8;
extern int g_106aa0c8;
extern s_GAM_srvOpt g_102065d0[38];
extern int g_1071d050;
extern int g_1071d054;
extern int g_1071d058;
extern int g_1071d05c;
extern int g_1071d060;
extern int *g_10778120;
extern int g_101e8fbc[];
extern int g_107778f8;
extern int g_107778fc;
extern int g_107bdcc8;
extern int g_107bdccc;
extern int g_107bdcd0;

// FUNCTION: GAME 0x10023e90
void GAM_10023e90()
{
    g_10224320.~c_GAM_224320();
}

// FUNCTION: GAME 0x10023e70
void GAM_10023e70()
{
    g_10224320.c_GAM_224320::c_GAM_224320();
    atexit(GAM_10023e90);
}

// FUNCTION: GAME 0x100372b0
void GAM_100372b0()
{
    g_106ab3b8 = 0;
    g_106ab3bc = 0;
    g_106ab3c0 = 0;
    g_106ab3c4 = 10;
    atexit(GAM_NodPairs_Release);
}

// FUNCTION: GAME 0x100373a0
void GAM_100373a0()
{
    g_10230270 = 0;
    g_10230274 = 0;
    g_10230278 = 0;
    atexit(GAM_100373c0);
}

// FUNCTION: GAME 0x10037410
void GAM_10037410()
{
    g_1022eae8 = 0;
    g_1022eaec = 0;
    g_1022eaf0 = 0;
    atexit(GAM_10037430);
}

// FUNCTION: GAME 0x100374a0
void GAM_100374a0()
{
    g_1022ceb8.Reset();
}

// FUNCTION: GAME 0x10037480
void GAM_10037480()
{
    g_1022ceb8.c_GAM_camDef::c_GAM_camDef();
    atexit(GAM_100374a0);
}

// FUNCTION: GAME 0x10037540
void GAM_10037540()
{
    g_106aa0c8 = 0;
    atexit(GAM_10037560);
}

static const s_GAM_srvOpt s_srvOpts[38] = {
    { "Friendly fire", 0, 0, 1, 1, 0x0 },
    { "Auto balanced teams", 0, 0, 1, 0, 0x8 },
    { "Maximum players", 0, 2, 64, 32, 0x2c },
    { "Enemy camera", 0, 0, 1, 0, 0x4 },
    { "Dedicated server", 0, 0, 1, 0, 0xc },
    { "Internet game", 0, 0, 1, 1, 0x10 },
    { "Hide server IP", 0, 0, 1, 0, 0x14 },
    { "Port number", 0, 2000, 32767, 5425, 0x28 },
    { "Cooperative difficulty", 0, 0, 4, 1, 0x160 },
    { "Player respawn method", 0, 0, 100, 60, 0x164 },
    { "Weapon respawn limit", 0, 0, 100, 30, 0x168 },
    { "Soldiers", 0, -1, 100, -1, 0x190 },
    { "Engineers", 0, -1, 100, -1, 0x194 },
    { "Medics", 0, -1, 100, -1, 0x198 },
    { "Snipers", 0, -1, 100, -1, 0x19c },
    { "Radiomans", 0, -1, 100, -1, 0x1a0 },
    { "MachineGunners", 0, -1, 100, -1, 0x1a4 },
    { "ATG mission time", 0, 2, 10, 5, 0x180 },
    { "TT mission time", 0, 0, 30, 0, 0x184 },
    { "TT respawn time", 0, 0, 60, 0, 0x188 },
    { "CTF respawn time", 0, 0, 60, 0, 0x18c },
    { "Immortality after respawn", 0, 2, 10, 3, 0x24 },
    { "Vietnam mode", 0, 0, 1, 0, 0x18 },
    { "Vietnam chat mode", 0, 0, 1, 0, 0x1c },
    { "Ammo boxes", 0, 0, 1, 1, 0x20 },
    { "Team kill", 1, 2, 5, 3, 0x16c },
    { "Team kill ban", 0, 0, 200, 6, 0x170 },
    { "Ping kick", 1, 50, 750, 0, 0x174 },
    { "Idle player kick", 1, 2, 20, 10, 0x178 },
    { "Team booby trap", 0, 0, 1, 1, 0x17c },
    { "Hradba enable", 0, 0, 1, 1, 0x1a8 },
    { "Hradba auto update", 0, 0, 1, 1, 0x1ac },
    { "Hradba upload limit", 0, 1, 64, 5, 0x1b0 },
    { "User-map enable", 0, 0, 1, 1, 0x1b4 },
    { "User-map upload limit", 0, 5, 256, 10, 0x1b8 },
    { "Voice chat", 0, 0, 2, 0, 0x1bc },
    { "Change map voting", 0, 0, 1, 1, 0x1c0 },
    { "Restart map voting", 0, 0, 1, 1, 0x1c4 },
};

static __forceinline void SetOpt(int i, const char *name, int type, int mn, int mx, int def, int off)
{
    g_102065d0[i].m_name = name;
    g_102065d0[i].m_type = type;
    g_102065d0[i].m_min = mn;
    g_102065d0[i].m_max = mx;
    g_102065d0[i].m_def = def;
    g_102065d0[i].m_off = off;
}

// FUNCTION: GAME 0x100f8430
void GAM_InitSrvOpts()
{
    g_102065d0[0].m_off = 0x0;
    SetOpt(1, "Auto balanced teams", 0, 0, 1, 0, 0x8);
    SetOpt(2, "Maximum players", 0, 2, 64, 32, 0x2c);
    SetOpt(3, "Enemy camera", 0, 0, 1, 0, 0x4);
    SetOpt(4, "Dedicated server", 0, 0, 1, 0, 0xc);
    SetOpt(5, "Internet game", 0, 0, 1, 1, 0x10);
    SetOpt(6, "Hide server IP", 0, 0, 1, 0, 0x14);
    SetOpt(7, "Port number", 0, 2000, 32767, 5425, 0x28);
    SetOpt(8, "Cooperative difficulty", 0, 0, 4, 1, 0x160);
    SetOpt(9, "Player respawn method", 0, 0, 100, 60, 0x164);
    SetOpt(10, "Weapon respawn limit", 0, 0, 100, 30, 0x168);
    SetOpt(11, "Soldiers", 0, -1, 100, -1, 0x190);
    SetOpt(12, "Engineers", 0, -1, 100, -1, 0x194);
    SetOpt(13, "Medics", 0, -1, 100, -1, 0x198);
    SetOpt(14, "Snipers", 0, -1, 100, -1, 0x19c);
    SetOpt(15, "Radiomans", 0, -1, 100, -1, 0x1a0);
    SetOpt(16, "MachineGunners", 0, -1, 100, -1, 0x1a4);
    SetOpt(17, "ATG mission time", 0, 2, 10, 5, 0x180);
    SetOpt(18, "TT mission time", 0, 0, 30, 0, 0x184);
    SetOpt(19, "TT respawn time", 0, 0, 60, 0, 0x188);
    SetOpt(20, "CTF respawn time", 0, 0, 60, 0, 0x18c);
    SetOpt(21, "Immortality after respawn", 0, 2, 10, 3, 0x24);
    SetOpt(22, "Vietnam mode", 0, 0, 1, 0, 0x18);
    SetOpt(23, "Vietnam chat mode", 0, 0, 1, 0, 0x1c);
    SetOpt(24, "Ammo boxes", 0, 0, 1, 1, 0x20);
    SetOpt(25, "Team kill", 1, 2, 5, 3, 0x16c);
    SetOpt(26, "Team kill ban", 0, 0, 200, 6, 0x170);
    SetOpt(27, "Ping kick", 1, 50, 750, 0, 0x174);
    SetOpt(28, "Idle player kick", 1, 2, 20, 10, 0x178);
    SetOpt(29, "Team booby trap", 0, 0, 1, 1, 0x17c);
    SetOpt(30, "Hradba enable", 0, 0, 1, 1, 0x1a8);
    SetOpt(31, "Hradba auto update", 0, 0, 1, 1, 0x1ac);
    SetOpt(32, "Hradba upload limit", 0, 1, 64, 5, 0x1b0);
    SetOpt(33, "User-map enable", 0, 0, 1, 1, 0x1b4);
    SetOpt(34, "User-map upload limit", 0, 5, 256, 10, 0x1b8);
    SetOpt(35, "Voice chat", 0, 0, 2, 0, 0x1bc);
    SetOpt(36, "Change map voting", 0, 0, 1, 1, 0x1c0);
    SetOpt(37, "Restart map voting", 0, 0, 1, 1, 0x1c4);
}

extern "C" void *__cdecl memset(void *dst, int c, unsigned int n);

// FUNCTION: GAME 0x10111220
void GAM_10111220()
{
    memset(&g_1071d050, 0, 5 * sizeof(int));
    atexit(GAM_UnloadPlugin);
}

// FUNCTION: GAME 0x101289d0
void GAM_101289d0()
{
    g_10778120 = g_101e8fbc;
}

// FUNCTION: GAME 0x1012e3c0
void GAM_1012e3c0()
{
    g_107778f8 = 2;
    g_107778fc = 0;
    atexit(GAM_1012e3e0);
}

// FUNCTION: GAME 0x1014b0b0
void GAM_1014b0b0()
{
    g_107bdcc8 = 0;
    g_107bdccc = 0;
    g_107bdcd0 = 0;
    atexit(GAM_FreeLinks);
}

static struct s_GameInit {
    s_GameInit()
    {
        GAM_10023e70();
        GAM_100367c0();
        GAM_100372b0();
        GAM_100373a0();
        GAM_10037410();
        GAM_10037480();
        GAM_10037520();
        GAM_10037540();
        GAM_100a7e20();
        GAM_100a7e40();
        ED_InitIconQuad();
        GAM_InitQuadUv();
        GAM_InitWingB();
        GAM_InitUvB();
        GAM_InitWingC();
        GAM_InitColTab2();
        GAM_InitWingD();
        GAM_InitColTab();
        GAM_100b1290();
        GAM_100b12c0();
        GAM_100b4030();
        GAM_100b4060();
        GAM_100b6c40();
        GAM_100b6c70();
        GAM_100b99b0();
        GAM_100b99e0();
        GAM_100bec30();
        GAM_100bec50();
        GAM_100c4a10();
        GAM_100c4a90();
        GAM_100d3eb0();
        GAM_InitAxes();
        GAM_100e6a20();
        GAM_InitSrvOpts();
        GAM_InitOptDefs();
        GAM_10111220();
        GAM_101112a0();
        GAM_10112700();
        GAM_10112730();
        GAM_10112740();
        GAM_1011ed70();
        GAM_1011ed90();
        GAM_10122e50();
        GAM_101289d0();
        GAM_10128a10();
        GAM_InitTracerOffs();
        GAM_1012e3c0();
        GAM_101368b0();
        GAM_RandomizeSlots();
        GAM_1013cc40();
        GAM_1013cc50();
        GAM_1013cc70();
        GAM_1013cc80();
        GAM_1014b070();
        GAM_1014b0b0();
        GAM_1014b120();
        GAM_1014b140();
        GAM_1014b150();
        GAM_InitDirs();
        GAM_InitEdges();
        GAM_InitDirTab();
        GAM_101c2970();
    }
} s_init;
