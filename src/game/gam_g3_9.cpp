// Group 9 (TODO_2): 9 exported functions (334 B - 451 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_v4 {
    float x, y, z, w;
};

class c_COM_WP {
public:
    int _00[3];
    int m_0c;
    int _10[2];
    unsigned short m_18;
    unsigned short _1a;
    int _1c;
    int m_20[3];
};

struct s_COM_sarea {
    int m_00;
    unsigned char m_04;
    unsigned char _05[0x2f];
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) int COM_question(char *, ...);
__declspec(dllimport) void LG(unsigned long, char *, ...);
__declspec(dllimport) void OSI_Set(char *, ...);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *, char *);
__declspec(dllimport) void COM_TXT_CutFilename(char *);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *);
__declspec(dllimport) int COM_TXT_strings_same(char *, char *);
__declspec(dllimport) unsigned long COM_WP_CountNr();
__declspec(dllimport) c_COM_WP *COM_WP_Get(short);
__declspec(dllimport) int COM_REN_GetDisableSectorOptimalizatin();
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long);
__declspec(dllimport) void COM_SHM_InitPos(c_Vector3 *);
__declspec(dllimport) float COM_SHM_IsLightActive(unsigned char);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *);
__declspec(dllimport) unsigned long BF_FileRead(void *, void *, unsigned long);
__declspec(dllimport) void BF_FileClose(void *);
__declspec(dllimport) void COM_CreateDirForFile(char *);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv9 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E)
    virtual void F0();                              // +0xc8 (50) -> wait: 0xc8/4 = 50!
};

class c_GAM_drv9b {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E)
    virtual void DrawLines(s_ED_v4 *v, int n, int a, int b, int c, int d, int e, int f); // +0xc8 (50)
    virtual void F1(); virtual void F2(); virtual void F3(); virtual void F4();
    virtual void F5(); virtual void F6(); virtual void F7(); virtual void F8(); virtual void F9();
    V10(G)
    virtual void H0(); virtual void H1(); virtual void H2(); virtual void H3();
    virtual void H4(); virtual void H5();
    virtual void SetTex(int t);                     // +0x130 (76)
    virtual void H7(); virtual void H8(); virtual void H9();
    V10(I) V10(J) V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3();
    virtual void SetLevelDir(char *s);              // +0x1c8 (114)
};

class c_GAM_wnode {
public:
    int _00[3];
    s_GAM_mat44 m_0c;
    int _4c[4];
    c_Vector3 *m_5c;
    int _60;
    unsigned int m_64;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
};

struct s_ED_light28 {
    int _00[5];
    float m_14;
};

struct s_ED_light {
    int _00;
    unsigned int m_04;
    int _08[8];
    s_ED_light28 *m_28;
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    char m_08[0x50];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    union {
        s_ED_light *m_80p;
        unsigned short m_80w;
    };
};

struct s_ED_slot {
    void *m_0;
    int m_4;
    s_NOD *m_8;
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

class c_ED_scene {
public:
    void Save(char *name);                          // 0x1005fed0
};

struct s_ED_dds {
    char *name;
    int _4;
    int _8;
    s_ED_dds *next;
};

extern c_GAM_drv9b *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10778474[];
extern float g_101fddf4;
extern int g_101fc404;
extern char g_1022c90c[];
extern s_ED_dds *g_1022cb10;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern char g_102535dc[];
extern c_ED_scene g_1054eee8;
extern HWND g_106a1e7c;
extern HWND g_106a1e84;
extern char g_106a1eb8[12][20];
extern int g_106a1fa8[12];
extern int g_106a1fd8;
extern int g_106a2c28;
extern int g_106abbe0;
extern s_ED_v4 *g_106abbe4;
extern int g_106abbe8;

void ED_WriteType08(FILE *f);                       // 0x100377a0
void ED_WriteType0a(FILE *f);                       // 0x10037a70
BOOL ED_AskPipFile(int open, char *name, int flags); // 0x10038190
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
void ED_WIN_OnSelChanged(int force);                // 0x1004f110
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
void ED_BackupSave(char *name, int n);              // 0x10065b10
void ED_SCN2_Save(char *name, int flag);            // 0x100811a0
void ED_UpdateLights(s_NOD *n, int rec);            // 0x1008c620
int ED_AskWpeSave(char *name);                      // 0x1008cad0
int ED_ContourLines(float step, s_ED_v4 *out, int max, int c); // 0x1008d010
BOOL CALLBACK ED_ValueDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp); // 0x1008e490
BOOL CALLBACK ED_CbfDdsDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp); // 0x100969e0
void GAM_LF_Add(char *s);                           // 0x10138500
void GAM_GetLevelSubDir(char *out);                 // 0x10139370
int GAM_GetLevelNameForPipa(char *out);             // 0x101393c0

static inline HMENU ED_MenuOwner(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (id == GetMenuItemID(m, i))
            return m;
        HMENU s = GetSubMenu(m, i);
        if (s) {
            HMENU r = GAM_MenuOwnerR(s, id);
            if (r)
                return r;
        }
    }
    return 0;
}

static inline c_Vector3 ED_MatPos(const s_GAM_mat44 *m)
{
    c_Vector3 v;
    if (!m) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        return v;
    }
    float inv = 1.0f / m->m[15];
    v.x = m->m[12] * inv;
    v.y = m->m[13] * inv;
    v.z = m->m[14] * inv;
    return v;
}

// FUNCTION: GAME 0x10065d00
void ED_SCN_Save(char *name, int flag)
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

// FUNCTION: GAME 0x10065e90
void ED_WIN_TAB_ShowHide(unsigned long id)
{
    int mode;
    switch (id) {
    case 0x9d87: mode = 1; break;
    case 0x9d89: mode = 2; break;
    case 0x9d8a: mode = 3; break;
    case 0x9d8b: mode = 4; break;
    case 0x9d88: mode = 5; break;
    case 0x9d9a: mode = 6; break;
    case 0x9da7: mode = 7; break;
    case 0x9dfb: mode = 8; break;
    case 0x9e03: mode = 9; break;
    case 0x9e05: mode = 10; break;
    case 0x9e1e: mode = 11; break;
    default: return;
    }
    for (unsigned int i = 0; i < 12; i++) {
        if (g_106a1fa8[i] == mode) {
            unsigned int idx;
            for (idx = 0; idx < 12; idx++)
                if (g_106a1fa8[idx] == mode)
                    break;
            if (idx == 12) {
                COM_message("ED_TAB_RemoveTab: failed 001");
                return;
            }
            for (unsigned int j = idx; j < 11; j++)
                g_106a1fa8[j] = g_106a1fa8[j + 1];
            SendMessageA(g_106a1e7c, TCM_DELETEITEM, idx, 0);
            ED_WIN_OnSelChanged(g_106a1fa8[0]);
            return;
        }
    }
    unsigned int idx;
    for (idx = 0; idx < 12; idx++)
        if (!g_106a1fa8[idx])
            break;
    if (idx == 12) {
        COM_message("ED_WIN_AddTab: failed 001");
        return;
    }
    g_106a1fa8[idx] = mode;
    TCITEMA ti;
    ti.mask = TCIF_TEXT | TCIF_IMAGE;
    ti.iImage = -1;
    ti.pszText = g_106a1eb8[mode];
    SendMessageA(g_106a1e7c, TCM_INSERTITEMA, idx, (LPARAM)&ti);
    ED_WIN_OnSelChanged(g_106a1fa8[idx]);
}

// FUNCTION: GAME 0x1008e5c0
int GAM_ED_MAP_ContourLinesManager(int action)
{
    if (!g_106abbe0) {
        if (action == 1) {
            if (DialogBoxParamA(GetModuleHandleA(0), MAKEINTRESOURCEA(0xb1), g_1077748c->GetWnd(), ED_ValueDlgProc, 0) == 1) {
                g_106abbe4 = (s_ED_v4 *)malloc(0xc3500);
                if (!g_106abbe4) {
                    COM_message("ERROR: out of memory !");
                    return -1;
                }
                g_106abbe8 = ED_ContourLines(g_101fddf4, g_106abbe4, 25000, -1);
                for (int i = 0; i < g_106abbe8; i += 2) {
                    g_106abbe4[g_106abbe8 + i] = g_106abbe4[i + 1];
                    g_106abbe4[g_106abbe8 + i + 1] = g_106abbe4[i];
                }
                g_106abbe0 = 1;
            }
        }
        return 0;
    }
    if (action == 1) {
        g_106abbe0 = 0;
        if (g_106abbe4) {
            free(g_106abbe4);
            g_106abbe4 = 0;
        }
        return 0;
    }
    if (g_106abbe8 > 1) {
        g_1077748c->SetTex(0);
        g_1077748c->DrawLines(g_106abbe4, g_106abbe8, 0x42, 2, 0, 1, 0, 1);
        return 0;
    }
    g_106abbe0 = 0;
    if (g_106abbe4) {
        free(g_106abbe4);
        g_106abbe4 = 0;
    }
    return 0;
}

// FUNCTION: GAME 0x1008ccd0
void ED_WPS_Import()
{
    if (COM_WP_CountNr()) {
        COM_message("Delete all Waypoints before import");
        return;
    }
    char name[0x100];
    name[0] = 0;
    if (!ED_AskWpeSave(name))
        return;
    FILE *f = fopen(name, "rb");
    if (!f) {
        COM_message("ED_WPS_Import() failed: file '%s' not found", name);
        return;
    }
    unsigned int ver;
    fread(&ver, 1, 4, f);
    if (ver != 1) {
        COM_message("ED_WPS_Import() failed: old version of data");
        fclose(f);
        return;
    }
    unsigned int cnt;
    fread(&cnt, 1, 4, f);
    LG(3, "Importing %d waypoints", cnt - 1);
    for (ver = 1; ver < cnt; ver++) {
        int slot = ED_NewEntity(4, 0, 0);
        s_NOD *n = g_1022fc94[slot]->m_8;
        c_COM_WP *wp = COM_WP_Get(n->m_80w);
        fread(&wp->m_0c, 1, 4, f);
        fread(n->m_08, 1, 0x40, f);
        fread(n->m_4->m_5c, 1, 0x24, f);
        n->m_4->m_64 |= 4;
        fread(&wp->m_18, 1, 2, f);
        fread(&wp->m_20, 1, 0xc, f);
    }
    fclose(f);
}

// FUNCTION: GAME 0x1009c5d0
void GAM_ED_InitEditorMenuItemStates(HMENU menu)
{
    if (COM_REN_GetDisableSectorOptimalizatin() == 1)
        CheckMenuItem(ED_MenuOwner(menu, 0x9e3f), 0x9e3f, MF_CHECKED);
    else
        CheckMenuItem(ED_MenuOwner(menu, 0x9e3f), 0x9e3f, MF_UNCHECKED);
    if (!g_101fc404)
        CheckMenuItem(ED_MenuOwner(menu, 0x9e41), 0x9e41, MF_CHECKED);
    else
        CheckMenuItem(ED_MenuOwner(menu, 0x9e41), 0x9e41, MF_UNCHECKED);
}

// FUNCTION: GAME 0x10038280
void GAM_ED_SCN2_Export_Pip()
{
    char name[0x304];
    name[0] = 0;
    if (!GAM_GetLevelNameForPipa(name)) {
        sprintf(name, "%s", "_");
    } else {
        int len = strlen(name);
        for (int k = len; k >= 0; k--) {
            if (name[k] == '\\') {
                int j;
                for (j = k + 1; j < len; j++)
                    name[j - k - 1] = name[j];
                name[j - k - 1] = 0;
                break;
            }
        }
    }
    strcat(name, ".pip");
    if (!ED_AskPipFile(0, name, 0x28000c))
        return;
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(name, "wb");
    if (f) {
        unsigned char ver = 1;
        fwrite(&ver, 1, 1, f);
        ED_WriteType08(f);
        ED_WriteType0a(f);
        unsigned int i;
        for (i = 1; i < 0x40; i++) {
            if (COM_SAREA_Get(i)->m_04) {
                fwrite(&i, 1, 4, f);
                fwrite(COM_SAREA_Get(i), 1, 0x34, f);
            }
        }
        i = 0xffffffff;
        fwrite(&i, 1, 4, f);
        fclose(f);
    } else {
        LG(1, "GAM_ED_SCN2_Export_Pip(): Cannot open output file '%s'", name);
    }
}

static __forceinline c_Vector3 ED_MatPosZ(const s_GAM_mat44 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof v);
        return v;
    }
    float inv = 1.0f / m->m[15];
    v.x = inv * m->m[12];
    v.y = inv * m->m[13];
    v.z = inv * m->m[14];
    return v;
}

// FUNCTION: GAME 0x1008c700
void ED_FillDirMultFromSHM()
{
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_NOD *n = g_1022fc9c[i].m_4;
        if (n) {
            if (n->m_7c == 1) {
                c_GAM_wnode *w = n->m_4;
                w->GetWorld();
                c_Vector3 pos;
                pos = ED_MatPosZ(&w->m_0c);
                COM_SHM_InitPos(&pos);
                n->m_80p->m_28->m_14 = COM_SHM_IsLightActive(0xff);
                n->m_80p->m_04 &= ~0x400;
            }
        } else {
            n = g_1022fc94[g_1022fc9c[i].m_0]->m_8;
            if (n->m_7c == 1) {
                c_GAM_wnode *w = n->m_4;
                w->GetWorld();
                c_Vector3 pos;
                pos = ED_MatPosZ(&w->m_0c);
                COM_SHM_InitPos(&pos);
                n->m_80p->m_28->m_14 = COM_SHM_IsLightActive(0xff);
                n->m_80p->m_04 &= ~0x400;
            }
            for (unsigned int j = 0; j < n->m_68; j++) {
                s_NOD *c = n->m_6c[j];
                if (!(c->m_58 & 8))
                    ED_UpdateLights(c, 1);
            }
        }
    }
}

static inline c_GAM_wnode *ED_GetSelWnode(unsigned int i)
{
    if (i >= g_1022fca0)
        return 0;
    s_NOD *n = g_1022fc9c[i].m_4 ? g_1022fc9c[i].m_4 : g_1022fc94[g_1022fc9c[i].m_0]->m_8;
    return n->m_4;
}

// STUB: GAME 0x1008c450 eax/ecx/edx register rotation after COM_question (44.6%)
void ED_SceneCentrator()
{
    c_GAM_wnode *w = 0;
    if (g_1022fca0)
        w = ED_GetSelWnode(0);
    if (!w) {
        COM_message("Please select something first");
        return;
    }
    if (!COM_question("Run Scene Centrator?\nAle bacha, undo na to nefunguje"))
        return;
    c_Vector3 pos = *w->m_5c;
    if (!COM_question("Move in Z axe too?"))
        pos.z = 0.0f;
    for (unsigned int i = 0; i < g_1022fc90->m_68; i++) {
        c_GAM_wnode *cw = g_1022fc90->m_6c[i]->m_4;
        if (cw) {
            c_Vector3 p = *cw->m_5c;
            p.x -= pos.x;
            p.y -= pos.y;
            p.z -= pos.z;
            *cw->m_5c = p;
            cw->m_64 |= 4;
        }
    }
    char path[0x100];
    GAM_GetLevelSubDir(path);
    strcat(path, "\\scenemove.txt");
    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(path, "wt");
    fprintf(f, "Scene moved by:\n%2.2f\n%2.2f\n%2.2f", -pos.x, -pos.y, -pos.z);
    fclose(f);
    COM_message("move info written into %s", path);
}

// FUNCTION: GAME 0x10097470
void GAM_ED_CBFDDS_Export()
{
    if (DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xd1), g_1077748c->GetWnd(), ED_CbfDdsDlgProc, (LPARAM)&g_1022cb10) != 1)
        return;
    void *buf = HeapAlloc(g_1077774c, 0, 0xffff);
    if (buf) {
        for (s_ED_dds *it = g_1022cb10; it; it = it->next) {
            void *bf = BF_FileOpen(it->name, 0x80000000);
            if (bf) {
                sprintf(g_1022c90c, "%s\\%s", "ddsfromcbf", it->name);
                COM_CreateDirForFile(g_1022c90c);
                FILE *f = fopen(g_1022c90c, "wb");
                if (f) {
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
                    fclose(f);
                }
                BF_FileClose(bf);
            }
        }
        HeapFree(g_1077774c, 0, buf);
    }
    while (g_1022cb10) {
        s_ED_dds *it = g_1022cb10;
        g_1022cb10 = g_1022cb10->next;
        if (it->name) {
            HeapFree(g_1077774c, 0, it->name);
            it->name = 0;
        }
        if (it)
            HeapFree(g_1077774c, 0, it);
    }
}
