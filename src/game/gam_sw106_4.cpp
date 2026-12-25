// Swarm 106: map BF loading and player list release.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) unsigned long BF_UnloadBF(char *name);
__declspec(dllimport) unsigned long BF_LoadBF(char *name, unsigned long f);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode, int a);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_CSM_Release();
__declspec(dllimport) void COM_CSM_Init();
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c);
__declspec(dllimport) void COM_SDW_Release();
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void COM_MSHDEF_XDataRelease(void *p);

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual int Windowed();                             // +0x58
    virtual void V23();
    virtual HWND GetWnd();                              // +0x60
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76();
    virtual void V77(); virtual void V78(); virtual void V79(); virtual void V80();
    virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88();
    virtual void V89(); virtual void V90(); virtual void V91(); virtual void V92();
    virtual void V93(); virtual void V94(); virtual void V95(); virtual void V96();
    virtual void V97(); virtual void V98(); virtual void V99(); virtual void V100();
    virtual void V101(); virtual void V102();
    virtual void FreeTex(int t);                        // +0x19c
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126();
    virtual void LoadTexDB(char *name);                 // +0x1fc
    virtual void ClearTexDB();                          // +0x200
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10225518[];

inline void GAM_LoadTexAll()
{
    s_BF_FindFile ff;
    g_1077748c->ClearTexDB();
    g_1077748c->LoadTexDB("dev\\TexDB.dat");
    char *n = BF_FindFirstFile("dev\\texdb_*.dat", 0, &ff);
    while (n) {
        g_1077748c->LoadTexDB(n);
        n = BF_FindNextFile(&ff);
    }
    COM_CSM_Release();
    COM_CSM_Init();
}
inline void GAM_UnloadMapBF()
{
    if (g_10225518[0]) {
        int r = BF_UnloadBF(g_10225518);
        if (r)
            COM_message("BF_UnloadBF(%s) error %d", g_10225518, r);
        g_10225518[0] = 0;
        GAM_LoadTexAll();
    }
}

// STUB: GAME 0x10036f80 second unload copy laid out differently; emutest OK 29/30
int GAM_10036f80(char *map, char *build)
{
    GAM_UnloadMapBF();
    sprintf(g_10225518, "maps\\%s", map);
    int r = BF_LoadBF(g_10225518, 2);
    if (r) {
        COM_message("BF_LoadBF(%s) error %d", g_10225518, r);
        g_10225518[0] = 0;
        return 0;
    }
    if (build) {
        void *f = BF_FileOpen("dev\\build.dat", 0, 0);
        if (f) {
            char buf[0x100];
            buf[0] = 0;
            unsigned long size = (unsigned long)BF_FileSize(f);
            if (size <= 0xff) {
                BF_FileRead(f, buf, size);
                BF_FileClose(f);
                if (COM_TXT_strings_same(build, buf))
                    goto ok;
            }
        }
    }
    GAM_UnloadMapBF();
    return 0;
ok:
    GAM_LoadTexAll();
    return 1;
}

class c_GAM_player {
public:
    void Release();                                     // 0x1016fc10
    int _00[2];
    int m_8, m_c, m_10;
    int _14[(0xdbc - 0x14) / 4];
    int m_dbc;
};
class c_GAM_sroot { public: void Remove(void *child); };     // 0x10042730
class c_GAM_eqpSet { public: void Release(); int m_0; };      // 0x1016ead0
struct s_GAM_plScr {
    int m_0;
    void *m_4;
    c_GAM_sroot *m_8;
    int m_c;
    void Free()
    {
        if (m_c) {
            SCR_DeleteScript(m_c);
            SCR_MakeException(0, 0x10001, m_c, 0);
            m_c = 0;
        }
        if (m_8) {
            m_8->Remove(0);
            m_8 = 0;
        }
        if (m_4) {
            HeapFree(g_1077774c, 0, m_4);
            m_4 = 0;
        }
        s_GAM_plScr *t = this;
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
};
struct s_GAM_loaded {
    int _00[0x41];
    s_NOD *m_104;
    int _108[2];
    void *m_110;
};
struct s_GAM_loader {
    unsigned int m_num;
    s_GAM_loaded *m_ent[64];
};

extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern unsigned int g_1080d454;
extern s_GAM_plScr *g_10802e18[];
extern c_GAM_eqpSet g_1080c758;
extern s_GAM_loader g_10803b68;
extern void *g_108029e0;
extern int g_1080bdb8, g_1080bdbc;

// STUB: GAME 0x1018e870 player list copy loop and flag reuse; emutest OK 33/44 with counts set by --set
void GAM_1018e870(int all)
{
    unsigned int i;

    LG(3, "c_GAM_PL_LIST::ReleasePlayers()");
    {
        c_GAM_player *tmp[64];
        unsigned int n = g_1080c770;
        if (n) {
            for (i = 0; i < n; i++)
                tmp[i] = g_1080c774[i];
            for (i = 0; i < n; i++)
                tmp[i]->Release();
        }
    }
    if (g_1080c770) {
        char buf[0x100];
        sprintf(buf, "%d", g_1080c770);
        if (g_1077748c->Windowed())
            MessageBoxA(g_1077748c->GetWnd(), buf, "Unreleased players", 0);
        for (i = 0; i < g_1080c770; i++) {
            c_GAM_player *p = g_1080c774[i];
            sprintf(buf, "%d: snd refcount: %d  [ %d/%d/%d]", i, p->m_dbc, p->m_8, p->m_c, p->m_10);
            MessageBoxA(g_1077748c->GetWnd(), buf, "Unreleased players", 0);
        }
    }
    for (i = 0; i < g_1080d454; i++) {
        s_GAM_plScr *s = g_10802e18[i];
        if (s) {
            s->Free();
            g_10802e18[i] = 0;
        }
    }
    g_1080d454 = 0;
    if (all) {
        COM_SDW_Release();
        g_1080c758.Release();
        for (i = 0; i < g_10803b68.m_num; i++) {
            XBES_Remove_Scene(g_10803b68.m_ent[i]->m_104);
            BES_ReleaseNOD(g_10803b68.m_ent[i]->m_104);
            if (g_10803b68.m_ent[i]->m_110)
                COM_MSHDEF_XDataRelease(g_10803b68.m_ent[i]->m_110);
            if (g_10803b68.m_ent[i]) {
                HeapFree(g_1077774c, 0, g_10803b68.m_ent[i]);
                g_10803b68.m_ent[i] = 0;
            }
        }
        g_10803b68.m_num = 0;
        if (g_108029e0) {
            HeapFree(g_1077774c, 0, g_108029e0);
            g_108029e0 = 0;
        }
        if (g_1080bdb8)
            g_1077748c->FreeTex(g_1080bdb8);
        if (g_1080bdbc)
            g_1077748c->FreeTex(g_1080bdbc);
        g_1080bdb8 = 0;
        g_1080bdbc = 0;
    }
}
