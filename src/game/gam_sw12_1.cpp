// Global game release, menu command dispatch, hidden install stamp, voting panel, script object save.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

struct s_NOD;
__declspec(dllimport) void LG(unsigned long lev, char *fmt, ...);
__declspec(dllimport) void COM_SndExt_ResetPlayers();
__declspec(dllimport) int SNDS_Music_StopAll();
__declspec(dllimport) void COM_SndExt_ClearEarWheeze();
__declspec(dllimport) void COM_SndExt_PlayerFade_SetAll(float v);
__declspec(dllimport) void CNS_Close(int a);
__declspec(dllimport) int PTC_Release(int a);
__declspec(dllimport) void COM_BURNLIGHT_Release();
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float c);
__declspec(dllimport) void COM_WP_Release_WPH();
__declspec(dllimport) void COM_CARS_Release();
__declspec(dllimport) int PHS_Release();
__declspec(dllimport) void COM_PtcExt_Release();
__declspec(dllimport) void COM_GRASS_Release(void *p);
__declspec(dllimport) void COM_BARANIM_Tree_Release(s_NOD *n);
__declspec(dllimport) void COM_LADDER_Tree_Release();
__declspec(dllimport) void COM_EVENTS_Tree_Release();
__declspec(dllimport) void COM_Blockers_Release();
__declspec(dllimport) void COM_SetGameMode(int a);
__declspec(dllimport) void COL_Release();
__declspec(dllimport) void WAT_Release();
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
struct s_INP_UniControl {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    int m_4;
};
__declspec(dllimport) int INP_UC_SetAsync(s_INP_UniControl *u, unsigned long b);
__declspec(dllimport) void COM_CreateDirForFile(char *n);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long *n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void GAM_SAV_Extend(void *p, unsigned long n);
__declspec(dllimport) bool SCR_SaveScriptGlobals(int h, char *buf, long *n);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_BURN_List_StopAll(int a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int e);

struct s_GAM_rel12 {
    void R_10126d30();                              // 0x10126d30
    void R_1011bbb0();                              // 0x1011bbb0
    void R_1016a2c0();                              // 0x1016a2c0
    void R_10147170();                              // 0x10147170
    void R_101493b0();                              // 0x101493b0
    void R_1013f4c0();                              // 0x1013f4c0
    void R_100888a0();                              // 0x100888a0
    void R_1011b9d0();                              // 0x1011b9d0
    void R_100d2dd0();                              // 0x100d2dd0
    void R_100d17a0();                              // 0x100d17a0
    void R_100dc470();                              // 0x100dc470
    void R_100cdbf0();                              // 0x100cdbf0
    void R_100d0230();                              // 0x100d0230
    void R_100d99e0();                              // 0x100d99e0
    void R_101ac2f0();                              // 0x101ac2f0
    void R_100d9420(int mask);                      // 0x100d9420
    void R_101917f0();                              // 0x101917f0
    void R_100c54c0();                              // 0x100c54c0
    void R_100c5230();                              // 0x100c5230
};
void SC_HUD_TextWriterRelease(int v);                           // 0x101c04b0
void GAM_ResetSpeech();                             // 0x1011a1c0
void GAM_100d1f80();                                // 0x100d1f80
void GAM_101d1330(int a);                           // 0x101d1330
void GAM_101d4460(int a);                           // 0x101d4460
void GAM_Tracks_Release();                          // 0x101cdbc0
void GAM_100dcee0(int a);                           // 0x100dcee0
void GAM_HudReset();                                // 0x10112940
void GAM_100d1410();                                // 0x100d1410
void GAM_100d1f60();                                // 0x100d1f60
int GAM_FxRelease();                                // 0x100c45f0
void GAM_100da580();                                // 0x100da580
void GAM_100d9ed0();                                // 0x100d9ed0
void GAM_CurveSnds_Release();                       // 0x101c2690
void GAM_FreePe8();                                 // 0x100cfbd0
void GAM_ITEMS_Release();                           // 0x100cc910
void GAM_10160bb0();                                // 0x10160bb0
void GAM_1008abf0();                                // 0x1008abf0
void GAM_1014c6d0(int a);                           // 0x1014c6d0
void GAM_1018e870(int a);                           // 0x1018e870
void GAM_101d0b60();                                // 0x101d0b60
void GAM_100c8e50(int a);                           // 0x100c8e50
void GAM_DeleteScripts();                           // 0x101cf270
void GAM_100d8be0();                                // 0x100d8be0
void GAM_ClearEnt40();                              // 0x100d4d10
void GAM_SndSwRelease();                            // 0x1008b9a0
void GAM_UnhideLevel();                             // 0x10079ff0
void GAM_101cf2f0();                                // 0x101cf2f0
void SC_ClearTable(int freeAll);                    // 0x101bda70
void ED_FreeAttached();                             // 0x10068750
void GAM_ReloadTexDB();                             // 0x10037200

struct s_GAM_c3 { int a, b, c; };
extern s_GAM_rel12 g_10723318;
extern s_GAM_rel12 g_108125f0;
extern s_GAM_rel12 g_107aecc0;
extern s_GAM_rel12 g_107ae320;
extern s_GAM_rel12 g_1079dfc8;
extern s_GAM_rel12 g_1079ca30;
extern s_GAM_rel12 g_106a2cb0;
extern s_GAM_rel12 g_1071d7e8;
extern s_GAM_rel12 g_106b4570;
extern s_GAM_rel12 g_106ae208;
extern s_GAM_rel12 g_10718a60;
extern s_GAM_rel12 g_106b4508;
extern s_GAM_rel12 g_10777650;
extern s_GAM_rel12 g_106c90d8;
extern s_GAM_rel12 g_10803618;
extern s_GAM_rel12 g_10770ec8;
extern s_GAM_rel12 g_106c4e10;
extern s_GAM_rel12 g_10803b68;
extern s_GAM_rel12 g_106ad4b8;
extern float g_10779138;
extern float g_1077913c;
extern float g_10779140;
extern s_GAM_c3 g_10778064;
extern int g_10777fe4;
extern int g_10778048;
extern int g_10777fd8;
extern int g_10777fe8;
extern int g_10777fec;
extern int g_10777fbc;
extern void *g_1071ba94;
extern s_NOD *g_1022fc90;

// FUNCTION: GAME 0x1013beb0
void GAM_Release(int a, int b)
{
    LG(0xd, "GAM_Release() 1");
    COM_SndExt_ResetPlayers();
    SNDS_Music_StopAll();
    SC_HUD_TextWriterRelease(0);
    LG(0xd, "GAM_Release() 2");
    g_10723318.R_10126d30();
    GAM_ResetSpeech();
    g_108125f0.R_1011bbb0();
    COM_SndExt_ClearEarWheeze();
    COM_SndExt_PlayerFade_SetAll(0.0f);
    if (b)
        g_107aecc0.R_1016a2c0();
    g_107ae320.R_10147170();
    g_1079dfc8.R_101493b0();
    g_1079ca30.R_1013f4c0();
    g_106a2cb0.R_100888a0();
    g_1071d7e8.R_1011b9d0();
    CNS_Close(0);
    g_106b4570.R_100d2dd0();
    g_10779138 = 1.0f;
    g_1077913c = 1.0f;
    g_10779140 = 1.0f;
    GAM_100d1f80();
    g_106ae208.R_100d17a0();
    GAM_101d1330(0);
    GAM_101d4460(0);
    GAM_Tracks_Release();
    g_10777fe4 = 0;
    g_10778048 = 0;
    g_10777fd8 = 0;
    g_10777fe8 = 0;
    g_10777fec = 0;
    memset(&g_10778064, 0, sizeof(g_10778064));
    GAM_100dcee0(0);
    PTC_Release(0);
    GAM_HudReset();
    GAM_100d1410();
    GAM_100d1f60();
    g_10718a60.R_100dc470();
    g_106b4508.R_100cdbf0();
    g_10777fbc = 0;
    COM_BURNLIGHT_Release();
    GAM_FxRelease();
    GAM_100da580();
    GAM_100d9ed0();
    g_10777650.R_100d0230();
    GAM_CurveSnds_Release();
    LG(0xd, "GAM_Release() 3");
    SNDS_SetEnvironment(0, 0, 1.0f);
    GAM_FreePe8();
    COM_WP_Release_WPH();
    LG(0xd, "GAM_Release() 4");
    g_106c90d8.R_100d99e0();
    LG(0xd, "GAM_Release() 5");
    COM_CARS_Release();
    LG(0xd, "GAM_Release() 6");
    GAM_ITEMS_Release();
    LG(0xd, "GAM_Release() 7");
    GAM_10160bb0();
    LG(0xd, "GAM_Release() 8");
    GAM_1008abf0();
    LG(0xd, "GAM_Release() 9");
    PHS_Release();
    LG(0xd, "GAM_Release() 10");
    GAM_1014c6d0(a);
    LG(0xd, "GAM_Release() 11");
    GAM_1018e870(0);
    LG(0xd, "GAM_Release() 11.1");
    GAM_101d0b60();
    LG(0xd, "GAM_Release() 12");
    GAM_100c8e50(0);
    g_10803618.R_101ac2f0();
    if (a)
        GAM_DeleteScripts();
    COM_PtcExt_Release();
    g_10770ec8.R_1011bbb0();
    LG(0xd, "GAM_Release() 13");
    GAM_100d8be0();
    LG(0xd, "GAM_Release() 14");
    GAM_ClearEnt40();
    LG(0xd, "GAM_Release() 15");
    if (g_1071ba94) {
        COM_GRASS_Release(g_1071ba94);
        g_1071ba94 = 0;
    }
    GAM_SndSwRelease();
    LG(0xd, "GAM_Release() 16");
    COM_BARANIM_Tree_Release(g_1022fc90);
    LG(0xd, "GAM_Release() 17");
    COM_LADDER_Tree_Release();
    LG(0xd, "GAM_Release() 17,5");
    COM_EVENTS_Tree_Release();
    LG(0xd, "GAM_Release() 18");
    GAM_UnhideLevel();
    COM_Blockers_Release();
    LG(0xd, "GAM_Release() 19");
    g_106c4e10.R_100d9420(7);
    LG(0xd, "GAM_Release() 20");
    COM_SetGameMode(0);
    LG(0xd, "GAM_Release() 21");
    COL_Release();
    WAT_Release();
    GAM_101cf2f0();
    g_10803b68.R_101917f0();
    SC_ClearTable(1);
    ED_FreeAttached();
    GAM_ReloadTexDB();
}

class c_GAM_addons12 {
public:
    void Select(int i);                             // 0x10036d70
};
struct s_GAM_ldReq { int m[8]; };
extern int g_10779274;
extern float g_10777644;
extern int g_1080d608;
extern s_GAM_ldReq g_10777f90;
void GAM_PreReset();                                // 0x101b8b90

class c_GAM_loader12 {
public:
    void F_10135f00();                              // 0x10135f00
    void F_10136010(int *p);                        // 0x10136010
    void F_101361b0(int *p);                        // 0x101361b0
    void Start(int a, int b, int c, int d, int e);  // 0x10135e30
    void Start6(int v)
    {
        g_10779274 = 1;
        g_10777644 = -0.3f;
        COM_LDR_Start(0, 0);
        m_14 = 0;
        m_00 = 0;
        m_08 = 0;
        m_1c = v;
        m_04 = 6;
    }
    void Start7(s_GAM_ldReq *r)
    {
        g_10779274 = 1;
        g_10777644 = -0.3f;
        COM_LDR_Start(0, 0);
        GAM_PreReset();
        m_00 = 0;
        m_14 = 0;
        m_08 = 0;
        m_04 = 7;
        g_10777f90 = *r;
    }
    int m_00;
    int m_04;
    int m_08;
    int _0c[2];
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
};
struct s_GAM_plOpt { int m[11]; };
struct s_GAM_c8 { int _00[0x32]; int m_c8; };
void GAM_1010ef40(s_GAM_plOpt *o);                         // 0x1010ef40
int GAM_100ceb50();                                 // 0x100ceb50
void GAM_10129ec0();                                // 0x10129ec0
void GAM_OpenVoteMenu2();                           // 0x1011abb0
void GAM_100e64c0();                                // 0x100e64c0
void GAM_ApplyVideoOpt();                           // 0x1013c9c0
extern int g_10779260;
extern int g_1077925c;
extern int *g_10777728;
extern int g_10777fdc;
extern int g_10777858;
extern int g_10777f54;
extern c_GAM_addons12 g_10225408;
extern c_GAM_loader12 g_10777d28;
extern int g_106b4548;
extern int g_106b454c;
extern int g_106b4550;
extern int g_106b4554;
extern int g_106b4558;
extern int g_106b455c;
extern int g_106b4560;
extern int g_106b4564;
extern int g_106b4568;
extern int g_106b456c;
extern s_GAM_c8 *g_1080d458;
extern int g_10778450;
extern float g_10778458;

inline void GAM_SelAddon(int i)
{
    g_10225408.Select(i);
    g_10777fdc = 1;
}

// STUB: GAME 0x1013b830 original caches constant 1 in ebx for the whole switch
int GAM_MenuCommand()
{
    s_INP_UniControl u;
    int mode;
    switch (g_10779260) {
    case 42:
        GAM_SelAddon((int)g_10777728);
        return 0;
    case 40:
        g_10777d28.F_10135f00();
        return 0;
    case 4:
        g_10777d28.F_10136010(g_10777728);
        return 0;
    case 7:
        g_10777d28.Start(*g_10777728 - 0x10000000, 0, 0xabcdef00, 0, 0xabcdef00);
        return 0;
    case 41:
        g_10777d28.Start6(GAM_100ceb50());
        return 0;
    case 6:
    case 36:
        mode = 0;
        goto start;
    case 37:
        mode = 1;
        goto start;
    case 38:
        mode = 2;
        goto start;
    case 39:
        mode = 3;
    start:
        g_10779274 = 1;
        g_10777644 = -0.3f;
        COM_LDR_Start(0, 0);
        GAM_PreReset();
        g_10777d28.m_00 = 0;
        g_10777d28.m_18 = 0;
        g_10777d28.m_20 = 0;
        g_1080d608 = mode;
        g_10777d28.m_04 = 3;
        return 0;
    case 5:
        g_10777d28.F_101361b0(g_10777728);
        return 0;
    case 13:
        g_10777d28.Start7((s_GAM_ldReq *)g_10777728);
        return 0;
    case 24:
        g_10777858 = 0x12;
        GAM_10129ec0();
        PostQuitMessage(0);
        return 1;
    case 29:
        g_10777858 = 2;
        g_10777f54 = 0;
        GAM_OpenVoteMenu2();
        GAM_100e64c0();
        return 1;
    case 30:
        g_10777858 = 2;
        return 1;
    case 8:
        g_10777d28.Start6(*g_10777728);
        return 0;
    case 12:
        g_10777d28.Start(g_10777728[0], g_10777728[2], g_10777728[3], g_10777728[4], g_10777728[5]);
        g_1080d608 = g_10777728[1];
        return 0;
    case 34: {
        s_GAM_plOpt o;
        GAM_1010ef40(&o);
        g_106b4548 = o.m[0];
        g_106b454c = o.m[1];
        g_106b4550 = o.m[5];
        g_106b4554 = o.m[6];
        g_106b4558 = o.m[7];
        g_106b455c = o.m[8];
        g_106b4560 = o.m[2];
        g_106b4564 = o.m[3];
        g_106b4568 = o.m[4];
        g_106b456c = o.m[10];
        g_10779260 = 1;
        return 1;
    }
    case 35:
        GAM_ApplyVideoOpt();
        g_10779260 = 1;
        return 1;
    case 33:
        switch (g_1077925c) {
        case 0:
            if (INP_UC_SetAsync(&u, 0))
                break;
            g_1077925c = 1;
        case 1:
            if (INP_UC_SetAsync(&u, 0)) {
                g_10777728[1] = u.m_0;
                g_10777728[2] = u.m_2;
                g_10777728[0] = 1;
                g_10779260 = 1;
                g_1077925c = 0;
            }
            break;
        }
        return 1;
    case 0:
    case 1:
    case 25:
        return 1;
    case 3:
        if (g_1080d458)
            g_1080d458->m_c8 |= 4;
        SNDS_SetEnvironment(g_10778450, g_10778450, g_10778458);
        return 0;
    }
    return 0;
}

HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_RegSetBin(HKEY k, const char *name, const BYTE *data, DWORD len); // 0x10023860
struct s_GAM_stamp {
    __int64 m_time;
    int m_tick;
    int m_0c;
};
extern s_GAM_stamp g_1079ca60;

// FUNCTION: GAME 0x10140d70
int GAM_InitStamp()
{
    char key[1024];
    char path[256];
    SYSTEMTIME st;
    s_GAM_stamp d;
    HKEY k;
    FILE *f;
    strcpy(key, "so1xwyle\\puyiw qfn");
    key[3] = 't';
    key[14] = 's';
    key[5] = 'a';
    key[2] = 'f';
    key[12] = 'r';
    key[13] = 'o';
    key[6] = 'r';
    key[15] = 'o';
    key[11] = 'c';
    key[9] = 'm';
    key[17] = 't';
    key[10] = 'i';
    k = GAM_RegCreate(key);
    if (k) {
        if (!GAM_RegQuery(k, "Set", (BYTE *)&d, sizeof(d))) {
            GAM_RegClose(k);
            goto done;
        }
        GAM_RegClose(k);
    }
    strcpy(path, "cfg");
    strcat(path, "\\");
    strcat(path, "pt");
    strcat(path, ".");
    strcat(path, "dat");
    f = fopen(path, "rb");
    if (f) {
        int n = fread(&d, 1, sizeof(d), f);
        fclose(f);
        if (n == sizeof(d))
            goto done;
    }
    d.m_time = 0;
    d.m_tick = timeGetTime();
    GetLocalTime(&st);
    d.m_time = ((((((__int64)st.wYear * 12 + st.wMonth) * 31 + st.wDay) * 24 + st.wHour) * 60 + st.wMinute) * 60
        + st.wSecond) * 1000 + st.wMilliseconds;
    COM_CreateDirForFile(path);
    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    f = fopen(path, "wb");
    fwrite(&d, 1, sizeof(d), f);
    fclose(f);
    k = GAM_RegCreate(key);
    if (k) {
        GAM_RegSetBin(k, "Set", (BYTE *)&d, sizeof(d));
        GAM_RegClose(k);
    }
done:
    g_1079ca60 = d;
    return 1;
}

class c_GAM_drv12 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();                    // +0x3c
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual float TextW(int font, float size, unsigned short *s); // +0x100
    virtual void V65();
    virtual void Print(float x, float y, int font, float sx, float sy, int color, unsigned short *s); // +0x108
};
extern c_GAM_drv12 *g_1077748c;
struct s_GAM_mpPl {
    unsigned char _00[0x28];
    char m_name[0x20];
};
s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590

class c_GAM_voting12 {
public:
    void Draw();                                    // 0x1013f640

    int _00;
    int m_no;
    int _08;
    unsigned char *m_data;
    unsigned int m_size;
    int m_14;
    int m_18;
    int m_who;
    int m_20;
    int m_24;
    int m_28;
    float m_time;
};

// FUNCTION: GAME 0x1013f640
void c_GAM_voting12::Draw()
{
    unsigned short buf[256], buf2[256];
    unsigned short *s;
    float x;
    switch (m_no) {
    case 0:
        return;
    case 1: {
        s_GAM_mpPl *p = GAM_MpPl(*(int *)m_data);
        if (!p)
            return;
        swprintf(buf, UNI_AnsiToUniBuf("%s %S %s", 0), WTXT_Get(0x402), p->m_name, WTXT_Get(0x403));
        break;
    }
    case 2:
        swprintf(buf, UNI_AnsiToUniBuf("%s", 0), WTXT_Get(0x1c6));
        break;
    case 3: {
        unsigned char *d = m_data;
        int id;
        switch (d[0]) {
        case 2:
            id = 0x179a;
            break;
        case 1:
            id = 0x1799;
            break;
        case 0:
            id = 0x1798;
            break;
        }
        swprintf(buf, UNI_AnsiToUniBuf("%s %S - %s - %d", 0), WTXT_Get(0x1c7), d + 5, WTXT_Get(id), *(int *)(d + 1));
        break;
    }
    }
    if (m_18) {
        swprintf(buf2, UNI_AnsiToUniBuf("%s %s", 0), WTXT_Get(0x405), WTXT_Get(m_14 + 0x406));
        s = buf2;
    } else
        s = WTXT_Get(0x404);
    x = ((float)g_1077748c->GetW() - g_1077748c->TextW(0, 1.0f, buf)) * 0.5f;
    g_1077748c->Print(x, 50.0f, 0, 1.0f, 1.0f, -1, buf);
    swprintf(buf, UNI_AnsiToUniBuf("%s: %d  %s: %d  %s: %d  ( %d )", 0), WTXT_Get(0x407), m_20, WTXT_Get(0x406), m_24,
        WTXT_Get(0x1c5), m_28, (int)(m_time + 0.99f));
    x = ((float)g_1077748c->GetW() - g_1077748c->TextW(0, 1.0f, buf)) * 0.5f;
    g_1077748c->Print(x, 75.0f, 0, 1.0f, 1.0f, -1, buf);
    if (s) {
        x = ((float)g_1077748c->GetW() - g_1077748c->TextW(0, 1.0f, s)) * 0.5f;
        g_1077748c->Print(x, 100.0f, 0, 1.0f, 1.0f, -1, s);
    }
}

struct s_GAM_matrix { float m[4][4]; };
struct s_GAM_v3 { float x, y, z; };
struct s_GAM_trs {
    s_GAM_v3 m_pos;
    float m_0c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
};
class c_GAM_node12 {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    s_GAM_matrix *World()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return &m_0c;
    }
    s_GAM_v3 GetPos() { return m_4c; }
    float GetRad() { return m_58; }
    int _00[3];
    s_GAM_matrix m_0c;
    s_GAM_v3 m_4c;
    float m_58;
    s_GAM_trs *m_5c;
    int _60;
    int m_64;
};
class c_GAM_gn12 {
public:
    int GetWeap(int i);                             // 0x1016da80
    int _00[3];
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int _24[9];
    wchar_t m_48[32];
    char m_88[0x48];
    char m_d0[0x40];
};
inline void GAM_SAV_AddI(int v) { GAM_SAV_Extend(&v, 4); }
class c_GAM_PlScript12 {
public:
    void Save();                                    // 0x101aac90
    int _00;
    char *m_name;
    c_GAM_node12 *m_node;
    int m_scr;
    int m_10;
    int m_14;
    c_GAM_gn12 *m_gn;
    unsigned int m_num;
    int m_20[16];
    int m_60[16];
};
extern char *g_1080d5dc;

// FUNCTION: GAME 0x101aac90
void c_GAM_PlScript12::Save()
{
    unsigned int n, k;
    long size;
    n = strlen(m_name);
    GAM_SAV_Extend(&n, 4);
    GAM_SAV_Extend(m_name, n);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_pos, 12);
    GAM_SAV_Extend(&m_node->m_5c->m_0c, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_10, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_14, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_18, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_1c, 4);
    GAM_SAV_Extend(&m_node->m_5c->m_20, 4);
    GAM_SAV_Extend(m_node->World(), 0x40);
    {
        s_GAM_v3 p = m_node->GetPos();
        GAM_SAV_Extend(&p, 12);
        p.x = m_node->GetRad();
        GAM_SAV_Extend(&p.x, 4);
    }
    n = m_node->m_64;
    GAM_SAV_Extend(&n, 4);
    size = 0x4000;
    if (!SCR_SaveScriptGlobals(m_scr, g_1080d5dc, &size)) {
        COM_message("c_GAM_PlScript::Save failed 001");
        size = 0;
    } else if (size) {
        GAM_SAV_Extend(&size, 4);
        GAM_SAV_Extend(g_1080d5dc, size);
    }
    GAM_SAV_Extend(&m_num, 4);
    for (n = 0; n < m_num; n++) {
        GAM_SAV_Extend(&m_20[n], 4);
        GAM_SAV_Extend(&m_60[n], 4);
    }
    n = m_gn != 0;
    GAM_SAV_Extend(&n, 4);
    if (m_gn) {
        GAM_SAV_Extend(&m_gn->m_0c, 4);
        GAM_SAV_Extend(&m_gn->m_10, 4);
        GAM_SAV_Extend(&m_gn->m_14, 4);
        GAM_SAV_Extend(&m_gn->m_18, 4);
        GAM_SAV_Extend(&m_gn->m_1c, 4);
        n = wcslen(m_gn->m_48);
        GAM_SAV_Extend(&n, 4);
        k = 0xfeff;
        GAM_SAV_Extend(&k, 2);
        GAM_SAV_Extend(m_gn->m_48, n * 2);
        n = strlen(m_gn->m_88);
        GAM_SAV_Extend(&n, 4);
        GAM_SAV_Extend(m_gn->m_88, n);
        n = strlen(m_gn->m_d0);
        GAM_SAV_Extend(&n, 4);
        if (n)
            GAM_SAV_Extend(m_gn->m_d0, n);
        n = 20;
        GAM_SAV_Extend(&n, 4);
        for (k = 0; k < n; k++) {
            GAM_SAV_AddI(m_gn->GetWeap(k));
        }
        GAM_SAV_Extend(&m_gn->m_20, 4);
    }
}
