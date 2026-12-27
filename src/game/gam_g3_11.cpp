// Group 11 (TODO_2): 4 largest exported functions (883 B - 2246 B), completing TODO_2.txt.
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_box {
    float minx, maxx;
    float miny, maxy;
    float minz, maxz;
};

struct s_ED_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

class c_COM_WP {
public:
    int _00[5];
    int m_14;
    int _18[8];
};

struct s_ED_cfg11 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void LG(unsigned long, char *, ...);
__declspec(dllimport) void OSI_Set(char *, ...);
__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *, char *);
__declspec(dllimport) void COM_TXT_CutFilename(char *);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *);
__declspec(dllimport) int COM_TXT_strings_same(char *, char *);
__declspec(dllimport) c_COM_WP *COM_WP_Get(short);
__declspec(dllimport) void COM_REN_SetHelpLight(int);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *);
__declspec(dllimport) unsigned long BF_FileRead(void *, void *, unsigned long);
__declspec(dllimport) void BF_FileClose(void *);
__declspec(dllimport) void COM_CreateDirForFile(char *);
__declspec(dllimport) void COM_CreateDirectory(char *);
__declspec(dllimport) void COM_CopyFolder(char *, char *, int, char **, char **);
__declspec(dllimport) int COM_CopyFile(char *, char *, unsigned long);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv11 {
public:
    V10(A)
    virtual void B0();
    virtual void SetCfg(s_ED_cfg11 *c);             // +0x2c (11)
    virtual void GetCfg(s_ED_cfg11 *c);             // +0x30 (12)
    virtual void B3(); virtual void B4(); virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8(); virtual void B9();
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8();
    virtual void SetMoveSpeed(float s);             // +0x74 (29)
    virtual float GetMoveSpeed();                   // +0x78 (30)
    virtual void D1(); virtual void D2(); virtual void D3(); virtual void D4(); virtual void D5();
    virtual void D6(); virtual void D7(); virtual void D8(); virtual void D9();
    V10(E) V10(F) V10(G) V10(H) V10(I)
    virtual void J0(); virtual void J1(); virtual void J2(); virtual void J3();
    virtual void V178(int v);                       // +0x178 (94)
    virtual void J5(); virtual void J6(); virtual void J7(); virtual void J8(); virtual void J9();
    V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3();
    virtual void SetLevelDir(char *s);              // +0x1c8 (114)
    virtual void SetSubLevel(char *s);              // +0x1cc (115)
};

class c_GAM_wnode {
public:
    int _00[3];
    s_GAM_mat44 m_0c;
    int _4c[4];
    s_ED_trs *m_5c;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
};

struct s_NOD_48 {
    int _00[3];
    s_ED_box *m_0c;
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    int _08[16];
    s_NOD_48 *m_48;
    int _4c[12];
    int m_7c;
};

struct s_ED_slot {
    char *m_0;
    s_ED_box *m_4;
    s_NOD *m_8;

    void Init();                                    // 0x100428d0
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

struct s_ED_group {
    char name[0x20];
    unsigned int count;
    s_ED_sel *items;
    int m_28;
};

struct s_ED_viewMode {
    unsigned int m_0;
    int m_4;
    char m_8[0x20];
};

class c_ED_ent_list11 {
public:
    void LinkTo(int id);                            // 0x100464a0
    void DeleteSel();                               // 0x10047b40
    void Remove(s_ED_sel *s);                       // 0x1004aea0
};

class c_ED_scene11 {
public:
    unsigned int m_flags;
    int _04;
    unsigned __int64 m_hash;

    void Save(char *name);                          // 0x1005fed0
};

struct s_ED_dupDlg {
    char dir[0x200];
    char srcName[0x64];
    char dstName[0x64];
};

extern unsigned int g_101fc3cc;
extern int g_101fc400;
extern unsigned int g_101fdd64;
extern OPENFILENAMEA g_10226e70;
extern c_ED_ent_list11 g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern char g_102535dc[];
extern HWND g_1039570c;
extern s_ED_viewMode g_1054cfc0[22];
extern short g_1054dac8[];
extern c_ED_scene11 g_1054eee8;
extern HWND g_106a1e84;
extern int g_106a1fd8;
extern int g_106a2c28;
extern unsigned int g_106a2cb0;
extern s_ED_group g_106a2cb4[];
extern char g_106aa2d0[];
extern unsigned int g_106ab768;
extern int g_106ab770;
extern int g_106ab774;
extern unsigned int g_106ab778;
extern int g_106abb84;
extern c_GAM_drv11 *g_1077748c;
extern float g_10777648;
extern HANDLE g_1077774c;
extern c_Vector3 g_10778178;
extern float g_107781bc;
extern char g_10778474[];
extern int g_10779298;

void GAM_100390f0(void *data);                      // 0x100390f0
void ED_DeselectRootType0d();                       // 0x1003a070
int ED_StatusMode();                                // 0x1004ce20
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_GAM_mat44 *m); // 0x1004e0f0
void ED_ChangeMode(unsigned long mode, int update); // 0x1004e910
unsigned __int64 ED_LightSum();                     // 0x10059360
void GAM_1005bb20();                                // 0x1005bb20
void ED_SCN_New(int wizard);                        // 0x10064cf0
int ED_SCN_Open(char *name);                        // 0x10065850
void ED_BackupSave(char *name, int n);              // 0x10065b10
void ED_SCN2_Save(char *name, int flag);            // 0x100811a0
int GAM_10090de0(FILE *f);                          // 0x10090de0
BOOL CALLBACK ED_ParachuteDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x10093340
BOOL CALLBACK ED_DupDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1009a260
void ED_FreeOctName(char *dir, char *name, char *out, int maxLen); // 0x1009a9c0
void GAM_1009d400(int a, void *b);                  // 0x1009d400
void GAM_GetSubLevel(char *s);                      // 0x1012a0c0
void GAM_LF_Add(char *s);                           // 0x10138500
void GAM_Get_LoadedFilename(char *s);               // 0x10139820

static inline s_ED_box *ED_GetSelBox(unsigned int idx)
{
    if (!g_1022fca0 || idx >= g_1022fca0)
        return 0;
    if (g_1022fc9c[idx].m_4)
        return g_1022fc9c[idx].m_4->m_48->m_0c;
    return g_1022fc94[g_1022fc9c[idx].m_0]->m_4;
}

static inline c_GAM_wnode *ED_GetSelWnode(unsigned int idx)
{
    if (!g_1022fca0 || idx >= g_1022fca0)
        return 0;
    s_NOD *n = g_1022fc9c[idx].m_4 ? g_1022fc9c[idx].m_4 : g_1022fc94[g_1022fc9c[idx].m_0]->m_8;
    return n->m_4;
}

static inline void ED_DeselectTypes0e0f()
{
    ED_DeselectRootType0d();
    unsigned int i;
    do {
        for (i = 0; i < g_1022fca0; i++) {
            s_NOD *n = g_1022fc9c[i].m_4;
            if (n && (n->m_7c == 0xe || n->m_7c == 0xf)) {
                s_ED_sel s = g_1022fc9c[i];
                g_1022fc70.Remove(&s);
                break;
            }
        }
    } while (i != g_1022fca0);
}

static inline int ED_ChangedFromSaveInline()
{
    if (ED_LightSum() != g_1054eee8.m_hash)
        return 1;
    return g_1054eee8.m_flags & 2;
}

static inline void ED_SaveSceneInline(char *name, int flag)
{
    if (g_106a2c28) {
        COM_message("Cannot save scene in LowDetail mode");
        return;
    }
    GAM_LF_Add(name);
    strcpy(g_10778474, name);
    COM_TXT_ReleativeToDir(g_10778474, g_102535dc);
    COM_TXT_CutFilename(g_10778474);
    g_1077748c->SetLevelDir(g_10778474);
    LG(3, "New level directory set: %s", g_10778474);
    ED_BackupSave(name, 3);
    char ext[4];
    memcpy(ext, &name[strlen(name) - 3], 4);
    COM_TXT_ConvertToSmallCaseString(ext);
    int type;
    if (COM_TXT_strings_same(ext, "scn"))
        type = 1;
    else
        type = COM_TXT_strings_same(ext, "sco") ? 2 : 3;
    switch (type) {
    case 1:
        g_1054eee8.Save(name);
        break;
    case 2:
        ED_SCN2_Save(name, flag);
        break;
    case 3:
        COM_message("ED_SCN_Save: Unknown filename extension: %s", name);
        return;
    }
    if (g_106a1fd8 == 10)
        SendMessageA(g_106a1e84, 0x46f, 0, 0);
    OSI_Set("Scene saved ...");
}

// STUB: GAME 0x10066c30 frame 4B smaller (0x70 vs 0x74) and x87/register allocation (21.9%)
void ED_LocateSelected(unsigned long mode)
{
    if (g_1022fca0 < 1)
        return;
    g_101fdd64++;
    g_101fdd64 %= g_1022fca0;
    s_ED_box *box = ED_GetSelBox(g_101fdd64);
    if (!box)
        return;
    c_GAM_wnode *w = ED_GetSelWnode(g_101fdd64);
    if (!w)
        return;
    c_Vector3 localCenter;
    localCenter.x = (box->maxx + box->minx) * 0.5f;
    localCenter.y = (box->maxy + box->miny) * 0.5f;
    localCenter.z = (box->minz + box->maxz) * 0.5f;
    w->GetWorld();
    c_Vector3 center = ED_TransformPoint(&localCenter, &w->m_0c);
    if (mode == 1 || mode == 2) {
        c_Vector3 cam = g_10778178;
        c_Vector3 diff;
        diff.x = center.x - cam.x;
        diff.y = center.y - cam.y;
        diff.z = center.z - cam.z;
        g_107781bc = (float)atan2(-diff.x, diff.y);
        g_10777648 = -(float)atan2(diff.z, sqrt(diff.x * diff.x + diff.y * diff.y));
        if (mode == 2) {
            c_Vector3 dir = diff;
            float len = (float)sqrt(diff.z * diff.z + diff.y * diff.y + diff.x * diff.x);
            if (len > 0.0f) {
                float inv = 1.0f / len;
                dir.x = diff.x * inv;
                dir.y *= inv;
                dir.z *= inv;
            }
            s_ED_trs *t = w->m_5c;
            c_Vector3 ext;
            ext.x = (box->maxx - box->minx) * t->scale.x;
            ext.y = (box->maxy - box->miny) * t->scale.y;
            ext.z = (box->maxz - box->minz) * t->scale.z;
            float dist = (float)sqrt(ext.z * ext.z + ext.y * ext.y + ext.x * ext.x);
            dir.x *= dist;
            dir.y *= dist;
            dir.z *= dist;
            g_10778178.x = center.x - dir.x;
            g_10778178.y = center.y - dir.y;
            g_10778178.z = center.z - dir.z;
        }
    } else if (mode == 3) {
        s_ED_trs *t = w->m_5c;
        c_Vector3 ext;
        ext.x = (box->maxx - box->minx) * t->scale.x;
        ext.y = (box->maxy - box->miny) * t->scale.y;
        ext.z = (box->maxz - box->minz) * t->scale.z;
        g_10778178 = center;
        g_107781bc = 0.0f;
        g_10777648 = 1.5f;
        g_10778178.x += 0.001f;
        g_10778178.y += 0.001f;
        g_10778178.z += (float)sqrt(ext.y * ext.y + ext.z * ext.z + ext.x * ext.x);
    }
}

// STUB: GAME 0x10091080 1-insn scheduling of g_106a2cb0 load vs strcat (98.4%)
int GAM_ED_SCN2_Import()
{
    char path[0x200];
    GAM_Get_LoadedFilename(path);
    unsigned int len = strlen(path);
    while (len) {
        if (path[len] == '.') {
            path[len + 1] = 's';
            path[len + 2] = 'c';
            path[len + 3] = 'e';
            path[len + 4] = 0;
            break;
        }
        len--;
    }
    memset(&g_10226e70, 0, sizeof(OPENFILENAMEA));
    g_10226e70.lStructSize = sizeof(OPENFILENAMEA);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II SCE (*.sce)\0*.sce\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = path;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = "Levels";
    g_10226e70.lpstrTitle = 0;
    g_10226e70.Flags = 0x28000c;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "sce";
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = 0;
    g_10226e70.lpTemplateName = 0;
    if (!GetOpenFileNameA(&g_10226e70)) {
        INP_Clear(1);
        return 1;
    }
    INP_Clear(1);
    FILE *f = fopen(path, "rb");
    if (!f) {
        COM_message("ERROR: GAM_ED_SCN2_Import() - cannot open file '%s'", path);
        return 0;
    }
    if (fread(&len, 1, 4, f) < 4) {
        fclose(f);
        return 0;
    }
    switch (len) {
    case 1:
        break;
    default:
        fclose(f);
        COM_message("ERROR: file '%s' is corrupt.", path);
        return 0;
    }
    fseek(f, 0, 4);
    while (g_1022fca0 > 0) {
        s_ED_sel s = g_1022fc9c[0];
        g_1022fc70.Remove(&s);
    }
    g_101fc400 = 1;
    c_COM_WP *wps = COM_WP_Get(0);
    short wpCnt = 0;
    for (short w = 1; w < 2500; w++) {
        if (!wps[w].m_14) {
            g_1054dac8[wpCnt] = w;
            wpCnt++;
        }
    }
    g_106abb84 = 1;
    int err = !GAM_10090de0(f);
    g_106abb84 = 0;
    fclose(f);
    if (!err) {
        if (MessageBoxA(g_1077748c->GetWnd(), "Do you want to remap sector affiliations\nof objects in scene?\n", "Serions question!", MB_YESNO | MB_ICONQUESTION) == IDYES) {
            for (len = 1; len < g_1022fc98; len++) {
                if (g_1022fc94[len] && g_1022fc94[len]->m_8->m_7c != 0x11)
                    g_1022fc94[len]->Init();
            }
        }
        int dot = 1;
        len = strlen(path);
        while (len) {
            if (path[len] == '.' && dot == 1) {
                dot = 0;
                path[len] = 0;
            }
            if (path[len] == '\\') {
                len++;
                break;
            }
            len--;
        }
        char *base = &path[len];
        strcat(base, " import group");
        s_ED_group *grp = &g_106a2cb4[g_106a2cb0++];
        if (strlen(base) >= 0x20)
            base[0x1f] = 0;
        strcpy(grp->name, base);
        grp->count = g_1022fca0;
        grp->items = (s_ED_sel *)HeapAlloc(g_1077774c, 0, grp->count * 8);
        memcpy(grp->items, g_1022fc9c, grp->count * 8);
        grp->m_28 = 10;
        COM_message("Scene import successfull.");
    } else {
        COM_message("ERROR: file '%s' is corrupt.", path);
    }
    return err;
}

// STUB: GAME 0x1005b4e0 stack offset of case-21 cfg struct ([esp+0x10] vs [esp+0x24]) (98.8%)
void ED_TB_IconPressed(unsigned long i)
{
    switch (i) {
    case 2:
        ED_ChangeMode(0, 0);
        break;
    case 3:
        ED_ChangeMode(1, 0);
        break;
    case 6:
        ED_ChangeMode(6, 0);
        break;
    case 4:
        ED_ChangeMode(2, 0);
        break;
    case 5:
        ED_ChangeMode(3, 0);
        break;
    case 7:
        ED_ChangeMode(5, 0);
        break;
    case 12:
        ED_DeselectTypes0e0f();
        if (g_1022fca0 > 0) {
            char dlgData[0x4c];
            if (DialogBoxParamA(GetModuleHandleA(0), MAKEINTRESOURCEA(0xc4), g_1077748c->GetWnd(), ED_ParachuteDlgProc, (LPARAM)dlgData) == 1)
                GAM_100390f0(dlgData);
        } else {
            OSI_Set("ERROR: PARACHUTE - No item selected.");
        }
        break;
    case 8:
        ED_ChangeMode(7, 0);
        break;
    case 9:
        ED_ChangeMode(8, 0);
        break;
    case 13:
        ED_DeselectTypes0e0f();
        GAM_1009d400(1, 0);
        break;
    case 15:
        g_106ab770 = g_106ab770 != 1;
        switch (g_106ab768) {
        case 1:
            if (g_106ab770 == 1)
                ED_ChangeMode(11, 1);
            break;
        case 11:
            if (!g_106ab770)
                ED_ChangeMode(1, 1);
            break;
        }
        break;
    case 10:
        ED_ChangeMode(4, 0);
        break;
    case 14:
        if (!g_106ab774) {
            g_106ab774 = 1;
            OSI_Set("Sel_mode: SUBENTITY");
        } else {
            g_106ab774 = 0;
            OSI_Set("Sel_mode: ENTITY");
        }
        ED_StatusMode();
        ED_ChangeMode(0, 1);
        break;
    case 16:
        switch (g_106ab768) {
        case 2:
            g_101fc3cc = 0;
            OSI_Set("RotAxe: X");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 3:
            g_106ab778 = 1;
            OSI_Set("Scale mode: X");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        }
        break;
    case 17:
        switch (g_106ab768) {
        case 2:
            g_101fc3cc = 1;
            OSI_Set("RotAxe: Y");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 3:
            g_106ab778 = 2;
            OSI_Set("Scale mode: Y");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        }
        break;
    case 18:
        switch (g_106ab768) {
        case 2:
            g_101fc3cc = 2;
            OSI_Set("RotAxe: Z");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        case 3:
            g_106ab778 = 3;
            OSI_Set("Scale mode: Z");
            ED_StatusMode();
            GAM_1005bb20();
            break;
        }
        break;
    case 19:
        if (g_106ab768 == 3) {
            g_106ab778 = 0;
            OSI_Set("Scale mode: Uniform");
            ED_StatusMode();
            GAM_1005bb20();
        }
        break;
    case 20:
        g_10779298 = !g_10779298;
        COM_REN_SetHelpLight(g_10779298);
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1c, g_10779298);
        break;
    case 21:
        g_1054cfc0[4].m_4 = !g_1054cfc0[4].m_4;
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1d, !g_1054cfc0[4].m_4);
        {
            s_ED_cfg11 cfg;
            g_1077748c->GetCfg(&cfg);
            cfg.m_04 = g_1054cfc0[0].m_4;
            cfg.m_10 = !g_1054cfc0[4].m_4;
            cfg.m_0c = !g_1054cfc0[1].m_4;
            cfg.m_14 = !g_1054cfc0[5].m_4;
            cfg.m_18 = !g_1054cfc0[6].m_4;
            cfg.m_1c = !g_1054cfc0[14].m_4;
            cfg.m_20 = !g_1054cfc0[7].m_4;
            cfg.m_24 = !g_1054cfc0[8].m_4;
            cfg.m_28 = !g_1054cfc0[3].m_4;
            g_1077748c->SetCfg(&cfg);
            g_1077748c->V178(g_1054cfc0[2].m_4);
        }
        break;
    case 22:
        if (g_1077748c->GetMoveSpeed() != 1.0f) {
            g_1077748c->SetMoveSpeed(1.0f);
            if (g_1039570c)
                SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1e, 0);
        } else {
            g_1077748c->SetMoveSpeed(10.0f);
            if (g_1039570c)
                SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1e, 1);
        }
        break;
    case 0:
        SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9c46, 0);
        break;
    case 1:
        SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9d71, 0);
        break;
    case 11:
        g_1022fc70.LinkTo(-1);
        break;
    case 23:
        g_1022fc70.DeleteSel();
        break;
    case 24:
        SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9d80, 0);
        break;
    case 25:
        SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9d84, 0);
        break;
    }
}

// FUNCTION: GAME 0x1009aab0
void GAM_DuplicateScene()
{
    s_ED_dupDlg dlg;
    if (DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xda), g_1077748c->GetWnd(), ED_DupDlgProc, (LPARAM)&dlg) != 1)
        return;
    if (ED_ChangedFromSaveInline()) {
        switch (MessageBoxA(g_1077748c->GetWnd(), "Save changes before begin scene duplication process?", "Serious question!", MB_YESNOCANCEL | MB_ICONQUESTION)) {
        case IDYES:
            SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9d71, 0);
            break;
        case IDNO:
            break;
        default:
            return;
        }
    }
    char dstPath[0x400];
    strcpy(dstPath, dlg.dir);
    strcat(dstPath, "\\");
    strcat(dstPath, dlg.dstName);
    strcat(dstPath, ".sco");
    COM_CreateDirForFile(dstPath);
    DeleteFileA(dstPath);
    char srcPath[0x400];
    strcpy(srcPath, dlg.dir);
    strcat(srcPath, "\\");
    strcat(srcPath, dlg.srcName);
    strcat(srcPath, ".sco");
    void *bf = BF_FileOpen(srcPath, 0x80000000);
    if (!bf) {
        MessageBoxA(g_1077748c->GetWnd(), "Cannot open source file.", "FAILED", MB_ICONHAND);
        return;
    }
    FILE *f = fopen(dstPath, "wb");
    if (!f) {
        BF_FileClose(bf);
        MessageBoxA(g_1077748c->GetWnd(), "Cannot open destination file.", "FAILED", MB_ICONHAND);
        return;
    }
    void *buf = HeapAlloc(g_1077774c, 0, 0xffff);
    if (!buf) {
        fclose(f);
        BF_FileClose(bf);
        MessageBoxA(g_1077748c->GetWnd(), "Out of memory.", "FAILED", MB_ICONHAND);
        return;
    }
    int rem = (int)BF_FileSize(bf);
    while (rem > 0) {
        if (rem > 0xffff) {
            if (BF_FileRead(bf, buf, 0xffff) < 0xffff)
                break;
            if (fwrite(buf, 1, 0xffff, f) < 0xffff)
                break;
            rem -= 0xffff;
        } else {
            if ((unsigned int)rem > BF_FileRead(bf, buf, rem))
                break;
            fwrite(buf, 1, rem, f);
            rem = 0;
        }
    }
    HeapFree(g_1077774c, 0, buf);
    fclose(f);
    BF_FileClose(bf);
    char newSub[0x64];
    ED_FreeOctName(dlg.dir, dlg.dstName, newSub, 0x64);
    ED_SCN_New(0);
    ED_SCN_Open(srcPath);
    char oldSub[0x64];
    GAM_GetSubLevel(oldSub);
    ED_SCN_New(0);
    char tmpPath[0x400];
    sprintf(srcPath, "%s\\data\\%s\\grow", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\grow", dlg.dir, newSub);
    COM_CopyFolder(srcPath, tmpPath, 1, 0, 0);
    sprintf(srcPath, "%s\\data\\%s\\grass", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\grass", dlg.dir, newSub);
    COM_CopyFolder(srcPath, tmpPath, 1, 0, 0);
    sprintf(srcPath, "%s\\data\\%s\\ldt", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\ldt", dlg.dir, newSub);
    COM_CopyFolder(srcPath, tmpPath, 1, 0, 0);
    sprintf(srcPath, "%s\\data\\%s\\mapfpv", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\mapfpv", dlg.dir, newSub);
    COM_CopyFolder(srcPath, tmpPath, 1, 0, 0);
    sprintf(srcPath, "%s\\data\\%s\\level.ini", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\level.ini", dlg.dir, newSub);
    COM_CopyFile(srcPath, tmpPath, 0);
    sprintf(srcPath, "%s\\data\\%s\\level.tga", dlg.dir, oldSub);
    sprintf(tmpPath, "%s\\data\\%s\\level.tga", dlg.dir, newSub);
    COM_CopyFile(srcPath, tmpPath, 0);
    ED_SCN_New(0);
    ED_SCN_Open(dstPath);
    strcpy(g_106aa2d0, newSub);
    g_1077748c->SetSubLevel(newSub);
    ED_SaveSceneInline(dstPath, 0);
    ED_SCN_New(0);
    ED_SCN_Open(dstPath);
    if (_stricmp(srcPath, dstPath)) {
        strcpy(dstPath, dlg.dir);
        strcat(dstPath, "\\data\\");
        strcat(dstPath, dlg.dstName);
        COM_CreateDirectory(dstPath);
    }
}
