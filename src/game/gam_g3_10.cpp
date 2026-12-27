// Group 10 (TODO_2): 6 exported functions (563 B - 656 B).
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) int COM_question(char *, ...);
__declspec(dllimport) void LG(unsigned long, char *, ...);
__declspec(dllimport) void OSI_Set(char *, ...);
__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *, char *);
__declspec(dllimport) void COM_TXT_CutFilename(char *);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *);
__declspec(dllimport) int COM_TXT_strings_same(char *, char *);
__declspec(dllimport) void *INI_read_file(const char *, char *, char *, unsigned long *, int);
__declspec(dllimport) int BF_FileExist(char *);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *);

struct s_ED_cfg10 {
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

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv10 {
public:
    V10(A)
    virtual void B0(); virtual void B1();
    virtual void GetCfg(s_ED_cfg10 *c);             // +0x30 (12)
    virtual void B3(); virtual void B4(); virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8(); virtual void B9();
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E) V10(F) V10(G) V10(H) V10(I) V10(J) V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3();
    virtual void SetLevelDir(char *s);              // +0x1c8 (114)
};

struct s_ED_objInfo {
    char _00[0x100];
    unsigned int id;
    unsigned int insts;
    unsigned int faces;
    unsigned int verts;
};

class c_ED_obj {
public:
    V10(A)
    virtual void B0();
    virtual void GetInfo(int type, s_ED_objInfo *out); // +0x2c (11)
};

struct s_NOD {
    s_NOD *m_0;
    void *m_4;
    char m_08[0x50];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    c_ED_obj *m_80;
};

struct s_ED_slot {
    char *m_0;
    int m_4;
    s_NOD *m_8;
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

struct s_ED_besCache {
    char *name;
    s_NOD *nod;
};

struct s_ED_sceneInfo {
    char name[0x40];
    unsigned int id;
    unsigned int faces;
    unsigned int verts;
    unsigned int insts;
};

struct s_ED_viewMode {
    unsigned int m_0;
    int m_4;
    char m_8[0x20];
};

struct s_ED_cmd {
    unsigned int m_0;
    s_ED_cmd *m_4;
    s_ED_cmd *m_8;
    unsigned int m_c;
    int m_10;
    unsigned int m_14;
    char m_18[4];
};

class c_ED_ent_list10 {
public:
    void ChangeBES_File(unsigned int id, char *name, int noLm, int keepName); // 0x1004a390
};

class c_ED_scene10 {
public:
    unsigned int m_flags;
    int _04;
    unsigned __int64 m_hash;
    s_ED_cmd *m_head;
    s_ED_cmd *m_tail;
    s_ED_cmd *m_redo;

    void Save(char *name);                          // 0x1005fed0
};

extern char g_101fbd7c[];
extern OPENFILENAMEA g_10226e70;
extern unsigned int g_1022f6dc;
extern c_ED_ent_list10 g_1022fc70;
extern s_ED_besCache *g_1022fc74;
extern unsigned int g_1022fc7c;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1025324c;
extern char g_102535dc[];
extern s_ED_sceneInfo g_10253758[];
extern s_ED_viewMode g_1054c340[15];
extern s_ED_viewMode g_1054cfc0[22];
extern c_ED_scene10 g_1054eee8;
extern HWND g_106a1e84;
extern int g_106a1fd8;
extern int g_106a2c28;
extern int g_106abb84;
extern c_GAM_drv10 *g_1077748c;
extern HANDLE g_1077774c;
extern int g_10777858;
extern char g_10778474[];

void GAM_ED_SCN2_Inport_Pip(int ask, int merge, int quiet); // 0x10038430
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
unsigned __int64 ED_LightSum();                     // 0x10059360
int ED_AskBesFile(HWND w, int flags, char *out);    // 0x10060110
void ED_SCN_New(int wizard);                        // 0x10064cf0
int ED_SCN_Open(char *name);                        // 0x10065850
void ED_BackupSave(char *name, int n);              // 0x10065b10
void ED_UpdateViewMenu();                           // 0x100660e0
void ED_SCN2_Save(char *name, int flag);            // 0x100811a0
void ED_CmdChangeAll(char *file, int keep);         // 0x10087200
c_ED_obj *ED_FindType1(s_NOD *e);                   // 0x10088040
void ED_UpdateUndoMenu();                           // 0x10088900
void ED_CollectType9();                             // 0x1008e7c0
int GAM_1008f6b0(FILE *f);                          // 0x1008f6b0
void GAM_LF_Add(char *s);                           // 0x10138500
void GAM_Get_LoadedFilename(char *s);               // 0x10139820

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

static inline c_ED_obj *ED_FindType1Inline(s_NOD *n)
{
    if (n->m_7c == 1)
        return n->m_80;
    for (unsigned int j = 0; j < n->m_68; j++) {
        if (!(n->m_6c[j]->m_58 & 8)) {
            c_ED_obj *f = ED_FindType1(n->m_6c[j]);
            if (f)
                return f;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10088090
void ED_LogSceneInfo()
{
    unsigned int multiinst = 0;
    unsigned int singleinst = 0;
    unsigned int objs = 0;
    g_1022f6dc = 0;
    for (unsigned int i = 0; i < g_1022fc98; i++) {
        if (!g_1022fc94[i] || !g_1022fc94[i]->m_0)
            continue;
        objs++;
        c_ED_obj *obj = ED_FindType1Inline(g_1022fc94[i]->m_8);
        s_ED_objInfo info;
        obj->GetInfo(0x32, &info);
        unsigned int k;
        for (k = 0; k < g_1022f6dc; k++) {
            if (g_10253758[k].id == info.id)
                break;
        }
        info.insts--;
        if (k == g_1022f6dc) {
            g_10253758[k].id = info.id;
            strcpy(g_10253758[k].name, g_1022fc94[i]->m_0);
            g_10253758[k].insts = info.insts;
            g_10253758[k].verts = info.verts;
            g_10253758[k].faces = info.faces;
            g_1022f6dc++;
        }
        if (info.insts > 1)
            multiinst++;
        else
            singleinst++;
    }
    LG(3, "objs: %d    singleinst: %d   multiinst: %d", objs, singleinst, multiinst);
    for (unsigned int a = 0; a < g_1022f6dc; a++) {
        for (unsigned int b = 0; b < g_1022f6dc - 1; b++) {
            if (g_10253758[b].faces < g_10253758[b + 1].faces) {
                s_ED_sceneInfo tmp = g_10253758[b];
                g_10253758[b] = g_10253758[b + 1];
                g_10253758[b + 1] = tmp;
            }
        }
    }
    for (unsigned int c = 0; c < g_1022f6dc; c++) {
        LG(3, " insts: %d   faces: %d   vertices: %d  [%s]",
            g_10253758[c].insts, g_10253758[c].faces, g_10253758[c].verts, g_10253758[c].name);
    }
}

// FUNCTION: GAME 0x1008fbd0
int GAM_ED_SCN2_Export()
{
    if (!g_1022fca0) {
        COM_message("ERROR: GAM_ED_SCN2_Export() - no scene item selected.");
        return 0;
    }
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
    if (!GetSaveFileNameA(&g_10226e70)) {
        INP_Clear(1);
        return 1;
    }
    INP_Clear(1);
    FILE *chk = fopen(path, "rb");
    if (chk) {
        fclose(chk);
        if (MessageBoxA(g_1077748c->GetWnd(), "File already exists. Overwrite?", "?", MB_OKCANCEL | MB_ICONQUESTION) == IDCANCEL)
            return 1;
    }
    FILE *f = fopen(path, "wb");
    if (!f) {
        COM_message("ERROR: GAM_ED_SCN2_Export() - cannot open file '%s'", path);
        return 0;
    }
    len = 1;
    if (fwrite(&len, 1, 4, f) < 4) {
        COM_message("ERROR: GAM_ED_SCN2_Export() - cannot open file '%s'", path);
        return 0;
    }
    ED_CollectType9();
    g_106abb84 = 1;
    int err = !GAM_1008f6b0(f);
    g_106abb84 = 0;
    fclose(f);
    if (!err)
        COM_message("Selection was exported.");
    else
        COM_message("ERROR: Selection was NOT successfully exported.");
    return err;
}

// STUB: GAME 0x10089250 1-insn scheduling swap (sete cl vs mov ebx,[esp+0x58]) (98.9%)
void ED_EnterMenu()
{
    ED_UpdateUndoMenu();
    ED_UpdateViewMenu();
    HMENU m = GetMenu(g_1077748c->GetWnd());
    HMENU m0 = GetSubMenu(m, 0);
    MENUITEMINFOA mi;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    mi.fState = g_10777858 == 1 ? MFS_CHECKED : 0;
    SetMenuItemInfoA(m0, 0x9d8c, FALSE, &mi);
    s_ED_cfg10 cfg;
    g_1077748c->GetCfg(&cfg);
    g_1054cfc0[0].m_4 = cfg.m_04;
    g_1054cfc0[4].m_4 = !cfg.m_10;
    g_1054cfc0[1].m_4 = !cfg.m_0c;
    g_1054cfc0[5].m_4 = !cfg.m_14;
    g_1054cfc0[6].m_4 = !cfg.m_18;
    g_1054cfc0[14].m_4 = !cfg.m_1c;
    g_1054cfc0[7].m_4 = !cfg.m_20;
    g_1054cfc0[8].m_4 = !cfg.m_24;
    g_1054cfc0[3].m_4 = !cfg.m_28;
    HMENU menu = GetMenu(g_1077748c->GetWnd());
    for (unsigned int i = 0; i < 22; i++) {
        mi.cbSize = sizeof(mi);
        mi.fMask = MIIM_STATE;
        mi.fState = g_1054cfc0[i].m_4 ? MFS_CHECKED : 0;
        SetMenuItemInfoA(ED_MenuOwner(menu, g_1054cfc0[i].m_0), g_1054cfc0[i].m_0, FALSE, &mi);
    }
    g_1077748c->GetCfg(&cfg);
    g_1054c340[1].m_4 = cfg.m_00;
    menu = GetMenu(g_1077748c->GetWnd());
    for (unsigned int j = 0; j < 15; j++) {
        mi.cbSize = sizeof(mi);
        mi.fMask = MIIM_STATE;
        mi.fState = g_1054c340[j].m_4 ? MFS_CHECKED : 0;
        SetMenuItemInfoA(ED_MenuOwner(menu, g_1054c340[j].m_0), g_1054c340[j].m_0, FALSE, &mi);
    }
}

static inline int ED_ChangedFromSaveInline()
{
    if (ED_LightSum() != g_1054eee8.m_hash)
        return 1;
    return g_1054eee8.m_flags & 2;
}

// FUNCTION: GAME 0x100387b0
void GAM_ED_SCN2_Inport_All_Pips()
{
    unsigned long cnt;
    char (*list)[0x40] = (char (*)[0x40])INI_read_file("collist.txt", "COMP", g_101fbd7c, &cnt, 0);
    if (!COM_question("Run event's importer for %d scenes?", cnt))
        return;
    int chg = ED_ChangedFromSaveInline();
    if (chg) {
        COM_message("Scene has been changed from last save. Process terminated!");
        return;
    }
    ED_SCN_New(0);
    for (unsigned int i = 0; i < cnt; i++) {
        if (!BF_FileExist(list[i])) {
            LG(1, "GAM_ED_SCN2_Inport_All_Pips(): file not found: '%s'", list[i]);
            continue;
        }
        LG(3, "GAM_ED_SCN2_Inport_All_Pips(): Opening scene: '%s'", list[i]);
        ED_SCN_Open(list[i]);
        LG(3, "GAM_ED_SCN2_Inport_All_Pips(): Importing events...");
        GAM_ED_SCN2_Inport_Pip(0, 0, 1);
        LG(3, "GAM_ED_SCN2_Inport_All_Pips(): Saving scene.");
        ED_SaveSceneInline(list[i], 0);
    }
    ED_SCN_New(0);
    LG(3, "GAM_ED_SCN2_Inport_All_Pips(): Job is done.");
    COM_message("Job is done.");
}

static inline int ED_GetScnTypeInline(char *name)
{
    char ext[4];
    memcpy(ext, &name[strlen(name) - 3], 4);
    COM_TXT_ConvertToSmallCaseString(ext);
    if (COM_TXT_strings_same(ext, "scn"))
        return 1;
    if (COM_TXT_strings_same(ext, "sco"))
        return 2;
    return 3;
}

// FUNCTION: GAME 0x10087700
void ED_SelectBESesReplace(int all, char *file)
{
    char buf[0x200];
    GAM_Get_LoadedFilename(buf);
    if (ED_GetScnTypeInline(buf) != 2) {
        COM_message("Current scene must be save as *.sco\nto activate BES replaceator.");
        return;
    }
    buf[0] = 0;
    if (!file) {
        if (!ED_AskBesFile(g_1077748c->GetWnd(), 0, buf))
            return;
    } else {
        strcpy(buf, file);
    }
    int keepName = MessageBoxA(g_1077748c->GetWnd(), "To change the entity names?", "That is a serious question!", MB_YESNO | MB_ICONQUESTION) != IDYES;
    COM_TXT_ReleativeToDir(buf, g_102535dc);
    if (all) {
        ED_CmdChangeAll(buf, keepName);
        return;
    }
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_4)
            continue;
        s_ED_slot *sl = g_1022fc94[g_1022fc9c[i].m_0];
        if (sl->m_8->m_7c != 0)
            continue;
        int slen = strlen(sl->m_0);
        int sz = slen + 0x1c;
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sz);
        c->m_0 = sz;
        c->m_c = 0x6c;
        c->m_14 = g_1022fc9c[i].m_0;
        memcpy(c->m_18, g_1022fc94[g_1022fc9c[i].m_0]->m_0, slen + 1);
        if (g_1054eee8.m_redo) {
            s_ED_cmd *p = g_1054eee8.m_redo;
            while (p) {
                s_ED_cmd *next = p->m_4;
                if (p)
                    HeapFree(g_1077774c, 0, p);
                p = next;
            }
            g_1054eee8.m_redo = 0;
        }
        c->m_10 = g_1025324c;
        if (g_1054eee8.m_head) {
            g_1054eee8.m_tail->m_4 = c;
            c->m_8 = g_1054eee8.m_tail;
            c->m_4 = 0;
            g_1054eee8.m_tail = c;
        } else {
            g_1054eee8.m_tail = c;
            g_1054eee8.m_head = c;
            c->m_4 = 0;
            c->m_8 = 0;
        }
        g_1054eee8.m_flags |= 3;
        g_1022fc70.ChangeBES_File(g_1022fc9c[i].m_0, buf, 1, keepName);
    }
}

// STUB: GAME 0x10087470 register allocation (edi vs ecx for n, ecx vs edx in Pass 1) (35.8%)
void ED_SelectBESTypesReload(int noLm)
{
    unsigned int n = 0;
    char *names[0x400];
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_4)
            continue;
        if (g_1022fc94[g_1022fc9c[i].m_0]->m_8->m_7c != 0)
            continue;
        unsigned int j;
        for (j = 0; j < n; j++) {
            if (COM_TXT_strings_same(names[j], g_1022fc94[g_1022fc9c[i].m_0]->m_0))
                break;
        }
        if (j == n) {
            int len = strlen(g_1022fc94[g_1022fc9c[i].m_0]->m_0) + 1;
            names[j] = (char *)HeapAlloc(g_1077774c, 0, len);
            memcpy(names[j], g_1022fc94[g_1022fc9c[i].m_0]->m_0, len);
            n++;
        }
    }
    char tmp[0x100];
    for (unsigned int k = 0; k < n; k++) {
        strcpy(tmp, names[k]);
        COM_TXT_ConvertToSmallCaseString(tmp);
        for (unsigned int m = 0; m < g_1022fc7c; m++) {
            if (COM_TXT_strings_same(tmp, g_1022fc74[m].name)) {
                if (g_1022fc74[m].name) {
                    HeapFree(g_1077774c, 0, g_1022fc74[m].name);
                    g_1022fc74[m].name = 0;
                }
                XBES_Remove_Scene(g_1022fc74[m].nod);
                BES_ReleaseNOD(g_1022fc74[m].nod);
                g_1022fc74[m].name = 0;
                g_1022fc74[m].nod = 0;
                g_1022fc7c--;
                g_1022fc74[m] = g_1022fc74[g_1022fc7c];
                break;
            }
        }
    }
    for (unsigned int s = 1; s < g_1022fc98; s++) {
        if (!g_1022fc94[s] || !g_1022fc94[s]->m_0)
            continue;
        for (unsigned int j = 0; j < n; j++) {
            if (COM_TXT_strings_same(g_1022fc94[s]->m_0, names[j])) {
                g_1022fc70.ChangeBES_File(s, names[j], noLm, 1);
                break;
            }
        }
    }
}
