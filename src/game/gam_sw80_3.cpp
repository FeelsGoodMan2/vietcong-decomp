// Saved games: write the whole game state to a .psg file.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) FILE *fopen_safe(const char *name, const char *mode);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void GAM_SAV_Begin(unsigned long block);
__declspec(dllimport) void GAM_SAV_Extend(void *p, unsigned long n);
__declspec(dllimport) void GAM_SAV_End(FILE *f);
__declspec(dllimport) void GAM_SAV_Release();
__declspec(dllimport) void COM_CARS_Save();
__declspec(dllimport) unsigned long COM_SndExt_Save(char *buf);

struct s_NOD;
__declspec(dllimport) s_NOD *BES_GetParentEntity(s_NOD *n);

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_savNod;
struct s_GAM_savLink {
    unsigned char _00[0x50];
    int m_50[2];                    // +0x50
    unsigned char _58[0x10];
    unsigned int m_68;              // +0x68
    s_GAM_savLink **m_6c;           // +0x6c
    s_GAM_savLink *m_70;            // +0x70
    unsigned char _74[0x24];
    int m_98;                       // +0x98
};
void GAM_SAV_NOD_LinksSave(s_GAM_savLink *n);       // 0x101b75d0
void GAM_SAV_NOD_ScriptsSave(s_GAM_savNod *n, int id); // 0x101b8800

struct s_SAV_head {
    int m_size;
    int m_ver;
    SYSTEMTIME m_time;
    int m_a;
    int m_b;
    int m_hard;
    int m_d;
};

#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
#define V64(n) V8(n##0) V8(n##1) V8(n##2) V8(n##3) V8(n##4) V8(n##5) V8(n##6) V8(n##7)
class c_GAM_drv7 {
public:
    V64(1) V64(2) V64(3) V8(a)
    virtual void Z0(); virtual void Z1(); virtual void Z2();
    virtual void GetShot(int w, int h, void *buf);  // +0x32c
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_cursor80 {
    int _00;
    unsigned int m_04;
    unsigned int Get04() { return m_04; }
};
class c_GAM_LevelScript {
public:
    void Save();                                    // 0x100d0b70
    int m_00;
};
class c_GAM_saveObj {
public:
    void Save();                                    // 0x10136490
};
class c_GAM_wpGraph {
public:
    void Save();                                    // 0x100c9550
};
struct s_GAM_sav7 {
    void Extend();                                  // 0x1016ea00
};
struct s_GAM_sav3 {
    void Extend();                                  // 0x100ce330
};
struct s_SAV_100d0a30 {
    void Extend();                                  // 0x100d0a30
};
class c_GAM_svObj {
public:
    void Save();                                    // 0x100d0260
};
struct s_GAM_sav8 {
    void Extend();                                  // 0x101c2910
};
struct s_GAM_e770 {
    void Extend();                                  // 0x1011e770
};
class c_GAM_sav58 {
public:
    void Save();                                    // 0x100dc4c0
};
struct s_SC_save {
    void Extend();                                  // 0x100d2d60
};
struct s_SC_save2 {
    void Extend();                                  // 0x100d2f70
};
struct s_GAM_d3380 {
    void Extend();                                  // 0x100d3380
};
class c_GAM_x171790 {
public:
    void Save();                                    // 0x10171790
};
class c_GAM_stats {
public:
    void Save();                                    // 0x10158ca0
    int _00[0x3d];
    c_GAM_x171790 *m_f4;            // +0xf4
};
class c_GAM_PlScript12 {
public:
    void Save();                                    // 0x101aac90
    int _00[6];
    c_GAM_stats *m_18;              // +0x18
};
struct s_GAM_wpnW {
    int _00[8];
    char *m_20;                     // +0x20
};

void GAM_10160250();                                // 0x10160250
char *GAM_GetSaveDir();                             // 0x100ce580
void GNET_NDO_FillStatus(char *buf, unsigned int *num, unsigned int *size, int full); // 0x10160c50
void GAM_Speech_Save();                             // 0x10118760
void GAM_ITEMS_Save();                              // 0x101b7430
void GAM_SaveHeapNods();                            // 0x100da620
void GAM_100d1420();                                // 0x100d1420
void GAM_1011df20();                                // 0x1011df20
void GAM_SaveScriptState();                         // 0x10125e50
void GAM_Tracks_Extend();                           // 0x101cdd40
void GAM_Claymores_Save();                          // 0x101d4510

extern char g_1080d488[256];
extern char *g_1080d5dc;
extern int g_1080d5e0[0x1000];
extern int g_1080d608;
extern int g_10777d2c;
extern HANDLE g_1077774c;
extern s_GAM_cursor80 g_10778120;
extern int g_1077812c;
extern c_Vector3 g_10778178;
extern float g_107781bc;
extern float g_10777648;
extern int g_106ad6c8;
extern c_GAM_LevelScript g_106ad4b8;
extern s_GAM_wpnW *g_1083010c;
extern c_GAM_saveObj g_10777d28;
extern float g_106adef0[10][10];
extern s_GAM_sav7 g_108029e8;
extern s_GAM_sav3 g_106b4508;
extern unsigned int g_1080d454;
extern c_GAM_PlScript12 *g_10802e18[];
extern s_GAM_savLink *g_1022fc90;
extern s_SAV_100d0a30 g_106c1930;
extern c_GAM_svObj g_10777650;
extern int g_1082f940;
extern unsigned int g_1072341c;
extern int g_107632f0[];
extern int g_1082df44;
extern s_GAM_sav8 g_108125f0;
extern s_GAM_e770 g_10770e58;
extern c_GAM_sav58 g_10718a60;
extern int g_106b45b0;
extern s_SC_save g_106b0320;
extern s_SC_save2 g_106b4570;
extern s_GAM_d3380 g_106b4540;
extern float g_10779138;
extern float g_1077913c;
extern float g_10779140;

// STUB: GAME 0x101b7660 ebp pushed early, zero kept in register, stack slots
int GAM_SAV_Save(char *name, int *info)
{
    if (!g_1080d488[0])
        return 0;
    GAM_10160250();
    char path[768];
    int k;
    if (!name) {
        k = 0;
        do {
            sprintf(path, "%s\\save%d.psg", GAM_GetSaveDir(), k);
            k++;
        } while (BF_FileExist(path));
        name = path;
    }
    int def[3];
    if (!info) {
        def[0] = 0;
        def[1] = 0;
        def[2] = 0;
        info = def;
    }
    SetFileAttributesA(name, 0x80);
    FILE *f = fopen_safe(name, "wb");
    if (!f) {
        COM_message("GAM_SAV_Save [ %s ] failed", name);
        return 0;
    }
    s_SAV_head h;
    memset(&h, 0, sizeof(h));
    h.m_a = info[0];
    h.m_b = info[1];
    h.m_hard = g_10777d2c == 3;
    h.m_d = g_1080d608;
    h.m_ver = 0x20;
    h.m_size = 0x28;
    GetLocalTime(&h.m_time);
    fwrite_safe(&h, 1, 0x28, f);
    void *shot = HeapAlloc(g_1077774c, 0, 0x2ee00);
    g_1077748c->GetShot(320, 200, shot);
    fwrite_safe(shot, 1, 0x2ee00, f);
    if (shot)
        HeapFree(g_1077774c, 0, shot);
    g_1080d5dc = (char *)HeapAlloc(g_1077774c, 0, 0x1e8480);

    GAM_SAV_Begin(1);
    GAM_SAV_Extend(g_1080d488, strlen(g_1080d488));
    GAM_SAV_End(f);

    unsigned int n;
    GAM_SAV_Begin(7);
    n = 0x4000;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(g_1080d5e0, n);
    GAM_SAV_End(f);

    GAM_SAV_Begin(8);
    n = g_10778120.Get04();
    GAM_SAV_Extend(&n, 4);
    n = g_1077812c;
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(&g_10778178, 12);
    GAM_SAV_Extend(&g_107781bc, 4);
    GAM_SAV_Extend(&g_10777648, 4);
    GAM_SAV_Extend(&g_106ad6c8, 4);
    GAM_SAV_End(f);

    if (g_106ad4b8.m_00) {
        GAM_SAV_Begin(3);
        g_106ad4b8.Save();
        GAM_SAV_End(f);
    }

    GAM_SAV_Begin(0x13);
    unsigned int m;
    if (g_1083010c && g_1083010c->m_20)
        m = strlen(g_1083010c->m_20) + 1;
    else
        m = 0;
    GAM_SAV_Extend(&m, 4);
    if (m)
        GAM_SAV_Extend(g_1083010c->m_20, m);
    GAM_SAV_End(f);

    GAM_SAV_Begin(0xe);
    g_10777d28.Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(2);
    ((c_GAM_wpGraph *)g_106adef0)->Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0xa);
    g_108029e8.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0xc);
    g_106b4508.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(9);
    GAM_Speech_Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(4);
    GAM_SAV_Extend(&g_1080d454, 4);
    GAM_SAV_End(f);
    for (n = 0; n < g_1080d454; n++) {
        GAM_SAV_Begin(5);
        g_10802e18[n]->Save();
        GAM_SAV_End(f);
        if (g_10802e18[n]->m_18 && g_10802e18[n]->m_18->m_f4) {
            GAM_SAV_Begin(0x15);
            g_10802e18[n]->m_18->Save();
            GAM_SAV_End(f);
            GAM_SAV_Begin(6);
            g_10802e18[n]->m_18->m_f4->Save();
            GAM_SAV_End(f);
        }
    }

    GAM_SAV_Begin(0x25);
    s_GAM_savLink *root = g_1022fc90;
    if (root->m_70 != root) {
        m = ((s_GAM_savLink *)BES_GetParentEntity((s_NOD *)root))->m_98;
        GAM_SAV_Extend(&m, 4);
        GAM_SAV_Extend(root->m_50, 8);
        if (root->m_70)
            GAM_SAV_Extend(root->m_70->m_50, 8);
        else {
            int z[2];
            z[0] = 0;
            z[1] = 0;
            GAM_SAV_Extend(z, 8);
        }
    }
    for (m = 0; m < root->m_68; m++)
        GAM_SAV_NOD_LinksSave(root->m_6c[m]);
    k = -1;
    GAM_SAV_Extend(&k, 4);
    GAM_SAV_End(f);

    GAM_SAV_Begin(0xb);
    GNET_NDO_FillStatus(g_1080d5dc, (unsigned int *)&def[0], &n, 1);
    if (n > 0x1e8480)
        COM_message("GAM_SAV_Save() failed");
    GAM_SAV_Extend(&def[0], 4);
    GAM_SAV_Extend(g_1080d5dc, n);
    GAM_SAV_End(f);

    GAM_SAV_Begin(0xd);
    GAM_ITEMS_Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0xf);
    g_106c1930.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x10);
    g_10777650.Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x11);
    COM_CARS_Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x12);
    if (g_1022fc90)
        GAM_SAV_NOD_ScriptsSave((s_GAM_savNod *)g_1022fc90, 0);
    k = 0;
    GAM_SAV_Extend(&k, 4);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x14);
    GAM_SaveHeapNods();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x16);
    GAM_SAV_Extend(&g_1082f940, 0x14);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x17);
    GAM_SAV_Extend(&g_1072341c, 4);
    GAM_SAV_Extend(g_107632f0, 0x78);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x18);
    GAM_SAV_Extend(&g_1082df44, 0x20);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x19);
    GAM_100d1420();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1a);
    g_108125f0.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1b);
    GAM_1011df20();
    g_10770e58.Extend();
    GAM_SaveScriptState();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1c);
    n = COM_SndExt_Save(g_1080d5dc);
    GAM_SAV_Extend(g_1080d5dc, n);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1d);
    g_10718a60.Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1e);
    GAM_SAV_Extend(&g_106b45b0, 0x54);
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x1f);
    g_106b0320.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x20);
    g_106b4570.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x21);
    GAM_Tracks_Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x22);
    GAM_Claymores_Save();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x23);
    g_106b4540.Extend();
    GAM_SAV_End(f);
    GAM_SAV_Begin(0x24);
    GAM_SAV_Extend(&g_10779138, 4);
    GAM_SAV_Extend(&g_1077913c, 4);
    GAM_SAV_Extend(&g_10779140, 4);
    GAM_SAV_End(f);
    fclose_safe(f);
    GAM_SAV_Release();
    if (g_1080d5dc) {
        HeapFree(g_1077774c, 0, g_1080d5dc);
        g_1080d5dc = 0;
    }
    return 1;
}
