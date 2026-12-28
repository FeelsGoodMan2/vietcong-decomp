#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
};
struct s_BF_FindFile { int _00[4]; };
struct c_PHS_do {
    int _00[4];
    unsigned int m_10;
};
struct I3D_CameraProp {
    c_Vector3 m_pos;
    float m_0c;
    int _10[12];
};

__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) char *BF_FindFirstFile(char *pat, int mode, s_BF_FindFile *ff);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *ff);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned long BF_FileRead(void *h, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *h);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int SCR_IsScriptCompiled(const char *name);
__declspec(dllimport) char *SCR_CompileScript(const char *a, const char *b, const char *c, const char *d, const char *e);
__declspec(dllimport) int SNDS_ReloadSoundDatabase();
__declspec(dllimport) void COM_Mat_Reindex_Init();
__declspec(dllimport) void COM_ColMat_Release();
__declspec(dllimport) void COM_ColMat_Init();
__declspec(dllimport) void PHS_ReloadSndTables();
__declspec(dllimport) void COL_OCT_Fill_ColMats();
__declspec(dllimport) void PHS_DO_ReIndexMaterials(c_PHS_do *d);
__declspec(dllimport) void COM_Mat_Reindex_Release();
__declspec(dllimport) unsigned long BES_CAM_GetNumber();
__declspec(dllimport) void BES_CAM_SetI3D_cam(unsigned long i, I3D_CameraProp *p);
__declspec(dllimport) char *BES_CAM_GetName(unsigned long i);
__declspec(dllimport) void OSI_Set(char *fmt, ...);

#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();

class c_GAM_drv7 {
public:
    VD(0)
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                                     // +0x4c
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual void Flip();                                                // +0x5c
    virtual HWND GetWnd();                                              // +0x60
    virtual HINSTANCE GetInst();                                        // +0x64
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern int g_10777858;
extern char g_10778340[];

int GAM_FClose(void *f);                                                // 0x101d5cc2
FILE *GAM_FOpen(const char *name, const char *mode);                    // 0x101d5e87
unsigned int ED_fwrite(const void *p, unsigned int size, unsigned int n, FILE *f);  // 0x101d6b24
void GAM_PL_ReleaseAllWeapons();                                        // 0x1018f7e0
void GAM_PL_ResetWeapons();                                             // 0x1018f850
void GAM_WEAP_Init();                                                   // 0x101c4f30
void ED_BES_ReloadAllScripts();                                         // 0x1008c380
BOOL CALLBACK GAM_ReloadDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);   // 0x10138ff0
BOOL CALLBACK GAM_StepDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);  // 0x100d0e30
int ED_SCN_Open(char *name);                                            // 0x10065850
void GAM_ZeroMem(void *p, unsigned int n);                              // 0x10023180
int GAM_RegSetDword(HKEY k, const char *name, DWORD v);                 // 0x10023820
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len);      // 0x100238a0
HKEY GAM_RegCreate(const char *key);                                    // 0x100238e0
HKEY GAM_RegOpen(const char *key);                                      // 0x10023910
LONG GAM_RegClose(HKEY h);                                              // 0x10023940
void GAM_GetRegistryPath(char *dst, char *sub);                         // 0x10128c10
void GAM_OptDefaults(char *o);                                          // 0x1010ee80
HMODULE GAM_LoadDriver(char *name);                                     // 0x10128370

// STUB: GAME 0x10139eb0 frame 8 bytes short
void GAM_RecompileAllScripts()
{
    char name[256];
    char pat[256];
    char text[256];
    s_BF_FindFile ff;
    unsigned int total, cur, start;
    unsigned int pass;
    COM_INFW_Create();
    for (pass = 0; pass < 2; pass++) {
        cur = 0;
        if (pass == 1)
            start = timeGetTime();
        for (unsigned int k = 0; k < 4; k++) {
            switch (k) {
            case 0:
                sprintf(pat, "levels\\*.c");
                break;
            case 1:
                sprintf(pat, "g\\*.c");
                break;
            case 2:
                sprintf(pat, "dev\\UniPage_Scripts\\*.c");
                break;
            case 3:
                sprintf(pat, "ini\\*.c");
                break;
            }
            char *file = BF_FindFirstFile(pat, 1, &ff);
            while (file && *file) {
                cur++;
                if (pass == 1) {
                    strcpy(name, file);
                    name[strlen(name) - 1] = 0;
                    strcat(name, "scr");
                    COM_INFW_SetText(file);
                    LG(3, "Compiling %s => %s", file, name);
                    if (!SCR_IsScriptCompiled(name)) {
                        char *err = SCR_CompileScript("dev\\compiler", file, name, 0, 0);
                        if (err) {
                            LG(2, "Compiling failed");
                            COM_message(err);
                        }
                    }
                    float el = (float)((timeGetTime() - start) / 1000);
                    float est = (float)total * el / (int)cur;
                    sprintf(text, "compiling: %d / %d  [ %02d:%02d  -  %02d:%02d ]", cur, total,
                            (int)(el * (1.0f / 60.0f)), (int)fmod(el, 60.0),
                            (int)(est * (1.0f / 60.0f)), (int)fmod(est, 60.0));
                } else
                    sprintf(text, "counting: %d", cur);
                g_1077748c->SetTitle(text);
                file = BF_FindNextFile(&ff);
            }
        }
        total = cur;
    }
    COM_INFW_Release();
}

struct s_GAM_reload { int m_snd, m_weap, m_mat, m_scr; };
extern s_GAM_reload g_10777718;
extern HINSTANCE g_10778170;

struct s_GAM_obj74 { int _00[0x23]; c_PHS_do *m_8c; };
struct s_GAM_tree6;
struct s_GAM_tree;
struct s_GAM_scene { int _00[0x1a]; unsigned int m_68; s_GAM_tree **m_6c; int _70; s_GAM_obj74 *m_74; };
extern s_GAM_scene *g_1022fc90;
void GAM_101394c0(s_GAM_tree6 *p);                                      // 0x101394c0
void GAM_TreeReIndexMaterials(s_GAM_tree *t);                           // 0x10139460

// STUB: GAME 0x10139620 register choice
void GAM_ReloadFiles()
{
    g_1077748c->Flip();
    g_10777718.m_snd = 0;
    g_10777718.m_weap = 0;
    g_10777718.m_mat = 0;
    g_10777718.m_scr = 0;
    if (BF_FileExist("cfg\\dev_reload.cfg")) {
        void *h = BF_FileOpen("cfg\\dev_reload.cfg", 0);
        BF_FileRead(h, &g_10777718, 0x10);
        BF_FileClose(h);
    }
    if (DialogBoxParamA(g_10778170, "IDD_RELOAD_WIZARD", g_1077748c->GetWnd(), GAM_ReloadDlgProc, 0)) {
        SetFileAttributesA("cfg\\dev_reload.cfg", 0x80);
        FILE *f = GAM_FOpen("cfg\\dev_reload.cfg", "wb");
        if (!f) {
            LG(1, "GAM_Save_GAM_ReloadProps");
        } else {
            ED_fwrite(&g_10777718, 0x10, 1, f);
            GAM_FClose(f);
        }
        if (g_10777718.m_snd)
            SNDS_ReloadSoundDatabase();
        if (g_10777718.m_weap) {
            GAM_PL_ReleaseAllWeapons();
            GAM_WEAP_Init();
            GAM_PL_ResetWeapons();
        }
        if (g_10777718.m_mat) {
            COM_Mat_Reindex_Init();
            COM_ColMat_Release();
            COM_ColMat_Init();
            PHS_ReloadSndTables();
            COL_OCT_Fill_ColMats();
            s_GAM_scene *t = g_1022fc90;
            if (t->m_74 && t->m_74->m_8c)
                t->m_74->m_8c->m_10 |= 0x20;
            unsigned int i;
            for (i = 0; i < t->m_68; i++)
                GAM_101394c0((s_GAM_tree6 *)t->m_6c[i]);
            t = g_1022fc90;
            if (t->m_74 && t->m_74->m_8c && (t->m_74->m_8c->m_10 & 0x20)) {
                PHS_DO_ReIndexMaterials(t->m_74->m_8c);
                t->m_74->m_8c->m_10 &= ~0x20;
            }
            for (i = 0; i < t->m_68; i++)
                GAM_TreeReIndexMaterials(t->m_6c[i]);
            COM_Mat_Reindex_Release();
        }
        if (g_10777718.m_scr) {
            if (g_10777858 == 1)
                ED_BES_ReloadAllScripts();
            else
                COM_message("Reload objects scripts - valid in editor only");
        }
    }
}

// FUNCTION: GAME 0x10139d70
void GAM_DeleteAll_SCC_MAX_PSD_C_SDB()
{
    char pats[8][6] = { "*.scc", "*.lcp", "*.max", "*.psd", "*.c", "*.inc", "*.cmp", "*.sdb" };
    COM_INFW_Create();
    for (int i = 0; i < 8; i++) {
        s_BF_FindFile ff;
        char *name = BF_FindFirstFile(pats[i], 1, &ff);
        while (name && *name) {
            COM_INFW_SetText(name);
            SetFileAttributesA(name, 0x80);
            DeleteFileA(name);
            name = BF_FindNextFile(&ff);
        }
    }
    COM_INFW_Release();
}

// ---- option pages -------------------------------------------------------
struct s_GUI_OPT_GRAPHICS_Settings { float m_0, m_4, m_8; int m_c; float m_10; };
extern int g_1071d028;
extern s_GUI_OPT_GRAPHICS_Settings g_1071cdc8;
extern char g_1071cf04[];

// FUNCTION: GAME 0x1010fa90
int GUI_OPT_GRAPHICS_GetSettings(s_GUI_OPT_GRAPHICS_Settings *s)
{
    if (!g_1071d028) {
        GAM_ZeroMem(&g_1071cdc8, sizeof(g_1071cdc8));
        g_1071cdc8.m_0 = 1.0f;
        g_1071cdc8.m_4 = 1.0f;
        g_1071cdc8.m_8 = 0.5f;
        g_1071cdc8.m_c = 1;
        g_1071cdc8.m_10 = 0.5f;
        GAM_GetRegistryPath(g_1071cf04, "Graphics settings");
        HKEY k = GAM_RegOpen(g_1071cf04);
        if (k) {
            GAM_RegQuery(k, "Effect details", (BYTE *)&g_1071cdc8.m_0, 4);
            GAM_RegQuery(k, "Player details", (BYTE *)&g_1071cdc8.m_4, 4);
            GAM_RegQuery(k, "Graphics details", (BYTE *)&g_1071cdc8.m_8, 4);
            GAM_RegQuery(k, "Grass grow", (BYTE *)&g_1071cdc8.m_c, 4);
            GAM_RegQuery(k, "Gamma correction", (BYTE *)&g_1071cdc8.m_10, 4);
            GAM_RegClose(k);
            g_1071d028 = 1;
        }
    }
    *s = g_1071cdc8;
    return 1;
}

struct s_GUI_OPT_GENERAL_Settings { int m[11]; };
struct s_GAM_genDef {
    char *m_name;
    int _04;
    unsigned int m_max;
    int _0c;
    unsigned int m_def;
    int m_ofs;
};
extern int g_1071d024;
extern s_GUI_OPT_GENERAL_Settings g_1071cc20;
extern char g_1071cc4c[];
extern s_GAM_genDef g_10208aa0[11];

// FUNCTION: GAME 0x1010ef40
int GUI_OPT_GENERAL_GetSettings(s_GUI_OPT_GENERAL_Settings *s)
{
    if (!g_1071d024) {
        GAM_OptDefaults((char *)&g_1071cc20);
        GAM_GetRegistryPath(g_1071cc4c, "General settings");
        HKEY k = GAM_RegOpen(g_1071cc4c);
        if (k) {
            for (unsigned int i = 0; i < 11; i++) {
                unsigned int *v = (unsigned int *)((char *)&g_1071cc20 + g_10208aa0[i].m_ofs);
                GAM_RegQuery(k, g_10208aa0[i].m_name, (BYTE *)v, 4);
                if (*v >= g_10208aa0[i].m_max)
                    *v = g_10208aa0[i].m_def;
            }
            GAM_RegClose(k);
            g_1071d024 = 1;
        }
    }
    *s = g_1071cc20;
    return 1;
}

extern char g_1071cddc[];

// FUNCTION: GAME 0x1010b210
int OPT_AUDIO_SaveCompatibilitySettings()
{
    GAM_GetRegistryPath(g_1071cddc, "Audio settings");
    HKEY k = GAM_RegCreate(g_1071cddc);
    if (!k)
        return 0;
    DWORD q;
    if (GAM_RegQuery(k, "Quality", (BYTE *)&q, 4) || q > 4)
        q = 4;
    GAM_RegSetDword(k, "Quality", q);
    GAM_RegSetDword(k, "Disable EAX", 1);
    GAM_RegSetDword(k, "Software buffers", 1);
    GAM_RegClose(k);
    return 1;
}

// ---- car / ship path ----------------------------------------------------
struct s_GAM_seat { int _00[4]; int m_10; };
struct c_GAM_ply8 {
    int _00[5];
    unsigned int m_14;
    int _18;
    s_GAM_seat *m_1c;
};
extern c_GAM_ply8 *g_1080d458;
extern int g_106ad6d8;
extern float g_106ad6dc;
extern int g_106ad6e0, g_106ad6e4;
extern void *g_106ad6e8;

// STUB: GAME 0x100d0f50 zero register hoisted
void GAM_CarShipPathSave()
{
    if (!g_1080d458) {
        COM_message("Player character not found");
        return;
    }
    if (g_1080d458->m_14 > 0 && g_1080d458->m_14 <= 2) {
        if (g_1080d458->m_1c->m_10 != 1) {
            COM_message("player is not sitting on driver possition");
            return;
        }
        g_106ad6d8 = 0;
        g_106ad6dc = 0;
        g_106ad6e0 = 0;
        g_106ad6e4 = 0;
        g_106ad6e8 = 0;
        g_106ad6dc = 2.0f;
        if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_SAVEPATH", g_1077748c->GetWnd(), GAM_StepDlgProc, 0)) {
            g_106ad6e4 = 10000;
            g_106ad6e8 = HeapAlloc(g_1077774c, 0, 0x13880);
            g_106ad6e0 = 0;
            g_106ad6d8 = 1;
        }
    } else
        COM_message("Player character is not in a car or in a ship");
}

// ---- last files ---------------------------------------------------------
struct s_GAM_lfName { char s[250]; };
extern s_GAM_lfName g_10778678[9];
extern char g_107781c0[];

// FUNCTION: GAME 0x101386f0
void GAM_LF_LoadScene(unsigned long i)
{
    char name[512];
    strcpy(name, g_10778678[i].s);
    ED_SCN_Open(name);
    strcpy(g_107781c0, name);
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

// ---- I3D driver ---------------------------------------------------------
extern float g_10777488, g_10777484;
extern HMODULE g_10777490;
extern c_GAM_drv7 *(*g_10777478)();

// FUNCTION: GAME 0x101282b0
int GAM_InitI3D(char *name, unsigned long w, unsigned long h)
{
    LG(0xd, "GAM_InitI3D : %s", name);
    g_10777488 = (float)w;
    g_10777484 = (float)h;
    g_10777490 = GAM_LoadDriver(name);
    if (!g_10777490)
        return 0;
    g_1077748c = g_10777478();
    LG(0xd, "GAM_InitI3D done");
    return 1;
}

extern float g_1077832c;
extern int g_10778318;
extern int g_10778320;
extern unsigned int g_10778324;
extern int g_10778328;
extern char g_10778330;

// FUNCTION: GAME 0x10138970
void GAM_InitParticleEditor()
{
    if (g_10777858 == 3) {
        g_10777858 = 1;
    } else {
        g_10777858 = 3;
        if (g_1077832c == 0.0f) {
            g_10778318 = 0;
            g_10778320 = 1;
            g_10778324 = 0;
            g_10778328 = 0;
            g_1077832c = 1.0f;
            g_10778330 = 0;
        }
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

extern float g_10778fa0;
extern c_Vector3 g_10778178;

// STUB: GAME 0x10138420 scheduling: push of i lands before the fstp
void GAM_SetUserCamera(unsigned long i)
{
    if (!(BES_CAM_GetNumber() > i)) {
        COM_message("GAM_SetUserCamera() failed %d / %d", i, BES_CAM_GetNumber());
        return;
    }
    I3D_CameraProp prop;
    BES_CAM_SetI3D_cam(i, &prop);
    g_10778fa0 = prop.m_0c * 57.295776f;
    g_10778178 = prop.m_pos;
    OSI_Set("Camera set : %s", BES_CAM_GetName(i));
}
