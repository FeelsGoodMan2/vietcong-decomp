// New scene and editor mode change.
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
struct c_GAM_wnode {
    int _00[0x17];
    c_Vector3 *m_5c;                                // position
    int _60;
    unsigned int m_64;
};
struct s_NOD {
    s_NOD *m_0;                                     // parent
    c_GAM_wnode *m_4;
    char m_8[0x40];
    int _48[4];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    s_NOD *m_70;
    int _74[2];
    int m_7c;                                       // type
    void **m_80;                                    // data by type
    int _84[7];
};
struct s_lig_scene_lighting { c_Vector3 m_ambient, m_dir, m_diffuse; };
struct s_GAM_sectorRec {
    void *m_0;                                      // sector
    int m_4;
    c_Vector3 m_8;
    int m_14;
    c_Vector3 m_18;
    c_Vector3 m_24;
};
struct s_GAM_b5List;

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_CreateDirectory(char *s);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *s, char *dir);
__declspec(dllimport) void COM_TXT_CutFilename(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) int PTC_Release(int a);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void *SPO_GetSectorUserData(void *sector);
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);

#define VS(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();

struct s_ED_camera {
    c_Vector3 m_0;                                  // position
    int _c[6];
    c_Vector3 m_24;                                 // forward
    c_Vector3 m_30;                                 // up
};

class c_GAM_drv7 {
public:
    VS(a)
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                 // +0x4c
    virtual void V20(); virtual void V21();
    virtual int IsWindowed();                       // +0x58
    virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInstance();                // +0x64
    virtual void V26(); virtual void V27();
    virtual s_ED_camera *GetCamera();               // +0x70
    virtual void V29();
    VS(b) VS(c) VS(d) VS(e) VS(f) VS(g) VS(h) VS(i)
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113();
    virtual void SetDir(char *s);                   // +0x1c8
};

class c_GAM_mat44 {
public:
    c_GAM_mat44() {}
    void Identity();                                // 0x10029b70
    c_GAM_mat44 &operator*=(const c_GAM_mat44 &b);  // 0x10031e70
    float m[4][4];
};

// ---- undo list of the editor
struct s_ED_cmd {
    int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    int m_type;
    int m_time;
};
__int64 ED_LightSum();                               // 0x10059360
class c_ED_cmds {
public:
    void FreeChain(s_ED_cmd *p);                    // 0x1005fe20
    unsigned int m_0;
    int _4;
    __int64 m_8;
    s_ED_cmd *m_10;                                 // first
    s_ED_cmd *m_14;                                 // last
    s_ED_cmd *m_18;                                 // undone ones
};
extern c_ED_cmds g_1054eee8;
class c_ED_scene {
public:
    void Save(char *name);                          // 0x1005fed0
};

// ---- entity slots
struct s_ED_slot {
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    char *m_0;
    void *m_4;
    s_NOD *m_8;
};
struct s_ED_sel { int m_0, m_4; };
class c_ED_ent_list {
public:
    void Release();                                 // 0x1004b030
    void Detach(s_NOD *n);                          // 0x10047890
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void GrowSlots(unsigned int n);                 // 0x1004a960
    void Grow(unsigned int n);                      // 0x1004aa00
    void GrowSel(unsigned int n);                   // 0x1004aac0
    void Drop(unsigned int i)
    {
        if (m_24[i]->m_8)
            Detach(m_24[i]->m_8);
        m_24[i]->Prop(0x63, 0, 0);
        m_24[i] = 0;
    }
    int _0[8];
    s_NOD *m_20;                                    // root
    s_ED_slot **m_24;
    unsigned int m_28;                              // used
    s_ED_sel *m_2c;                                 // selection
    unsigned int m_30;
};
extern c_ED_ent_list g_1022fc70;

extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern int g_1025324c;
extern char g_1021e8fc[];                           // ""
extern char g_10778474[];                           // directory of the level
extern char g_102535dc[];
extern char g_106ab780[];
extern int g_106aa320;
extern int g_101fc400;
extern int g_106a2c28;                              // low detail mode
extern HWND g_106a1e84;
extern int g_106a1fd8;
extern s_GAM_b5List *g_106abb80;

void ED_InitState();                                // 0x1004c240
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int a); // 0x1004e1c0
void GAM_Set_LoadedFilename(char *s);               // 0x10139850
char *GAM_GetAppWindowName();                       // 0x10137dc0
void GAM_FreeB5List(s_GAM_b5List *l);               // 0x100988d0
void GAM_10089ae0(void *p);                         // 0x10089ae0
void GAM_SetSubLevel(char *s);                      // 0x1012a090
void GAM_LF_Add(char *s);                           // 0x10138500
void ED_BackupSave(char *name, int n);              // 0x10065b10
void ED_SCN_Save(char *name, int old); // 0x100811a0
int ED_SCN_Open(char *name);  // 0x10065850
BOOL CALLBACK GAM_SceneWiz1Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x10064850
BOOL CALLBACK GAM_SceneWiz3Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x100643a0

struct s_ED_wizard {
    char level[0x200];
    char sub[0x64];
    char terrain[0x64];
    char sky[0x68];
};

#define PROGRESS(s) if (wnd) SendMessageA(wnd, WM_COMMAND, 0x542, (LPARAM)s)

// first world sector directly under the root
inline void **ED_FirstSector()
{
    for (unsigned int i = 1; i < g_1022fc70.m_28; i++)
        if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 && !g_1022fc70.m_24[i]->m_8->m_0->m_0 && g_1022fc70.m_24[i]->m_8->m_7c == 0xd)
            return g_1022fc70.m_24[i]->m_8->m_80;
    return 0;
}

inline void ED_ApplySectorLight()
{
    void **sector = ED_FirstSector();
    if (sector) {
        s_GAM_sectorRec *r = (s_GAM_sectorRec *)SPO_GetSectorUserData(*sector);
        s_lig_scene_lighting *l = COM_REN_GetSceneLighting();
        if (r && l) {
            l->m_ambient = r->m_8;
            l->m_diffuse = r->m_24;
            l->m_dir = r->m_18;
            COM_REN_SetSceneLighting(l);
        }
    }
}

inline void ED_TransformPoint(c_Vector3 &v, const c_GAM_mat44 &m)
{
    float w = 1.0f / (v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3]);
    c_Vector3 r;
    r.x = (v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0]) * w;
    r.y = (v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1]) * w;
    r.z = (v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]) * w;
    v = r;
}

inline void ED_SaveScene(char *name)
{
    if (g_106a2c28) {
        COM_message("Cannot save scene in LowDetail mode");
        return;
    }
    GAM_LF_Add(name);
    strcpy(g_10778474, name);
    COM_TXT_ReleativeToDir(g_10778474, g_102535dc);
    COM_TXT_CutFilename(g_10778474);
    g_1077748c->SetDir(g_10778474);
    LG(3, "New level directory set: %s", g_10778474);
    ED_BackupSave(name, 3);
    char ext[4];
    memcpy(ext, name + strlen(name) - 3, 4);
    COM_TXT_ConvertToSmallCaseString(ext);
    int kind = COM_TXT_strings_same(ext, "scn") ? 1 : COM_TXT_strings_same(ext, "sco") ? 2 : 3;
    switch (kind) {
    case 1:
        ((c_ED_scene *)&g_1054eee8)->Save(name);
        break;
    case 2:
        ED_SCN_Save(name, 0);
        break;
    case 3:
        COM_message("ED_SCN_Save: Unknown filename extension: %s", name);
        return;
    }
    if (g_106a1fd8 == 0xa)
        SendMessageA(g_106a1e84, 0x46f, 0, 0);
    OSI_Set("Scene saved ...");
}

// STUB: GAME 0x10064cf0 written from the disassembly, block layout and frame not matched; logic complete
void ED_SCN_New(int wizard)
{
    COM_INFW_Create();
    COM_INFW_SetText("Releasing scene");
    ED_InitState();
    g_1054eee8.m_0 = (g_1054eee8.m_0 & ~2) | 1;
    g_1054eee8.m_8 = ED_LightSum();
    g_1054eee8.FreeChain(g_1054eee8.m_18);
    g_1054eee8.FreeChain(g_1054eee8.m_10);
    g_1054eee8.m_10 = 0;
    g_1054eee8.m_14 = 0;
    g_1054eee8.m_18 = 0;
    g_1054eee8.m_10 = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmd));
    g_1054eee8.m_14 = g_1054eee8.m_10;
    g_1054eee8.m_18 = 0;
    g_1054eee8.m_10->m_prev = 0;
    g_1054eee8.m_10->m_next = 0;
    g_1054eee8.m_10->m_type = 1;
    g_1054eee8.m_10->m_size = sizeof(s_ED_cmd);
    g_1054eee8.m_0 &= ~2;
    g_1054eee8.m_8 = ED_LightSum();
    strcpy(g_10778474, g_1021e8fc);
    g_1025324c = 0;

    g_1022fc70.Release();
    g_1022fc70.GrowSlots(1000);
    g_1022fc70.Grow(100);
    g_1022fc70.GrowSel(100);
    g_1022fc70.m_20 = (s_NOD *)HeapAlloc(g_1077774c, 0, sizeof(s_NOD));
    memset(g_1022fc70.m_20, 0, sizeof(s_NOD));
    strcpy(g_1022fc70.m_20->m_8, "PT2_Root_Nod");
    ED_NewEntity(9, 0, 0);
    PTC_Release(0);
    g_106aa320 = 0;
    GAM_Set_LoadedFilename(g_1021e8fc);
    g_1077748c->SetTitle(GAM_GetAppWindowName());

    {
        s_ED_slot *s = g_1022fc70.m_24[g_1022fc70.AddSlot(0)];
        s_NOD *n = (s_NOD *)HeapAlloc(g_1077774c, 0, sizeof(s_NOD));
        memset(n, 0, sizeof(s_NOD));
        strcpy(n->m_8, "Background");
        n->m_70 = n;
        n->m_58 = 8;
        n->m_7c = 0x11;
        n->m_4 = 0;
        BES_NOD_SetParent(n, g_1022fc70.m_20);
        s->m_8 = n;
        n->m_58 |= 8;
        s->m_4 = 0;
    }
    strcpy(g_106ab780, g_1021e8fc);
    if (g_106a1e84)
        SendMessageA(g_106a1e84, 0x46f, 0, 0);
    COM_INFW_Release();

    ED_ApplySectorLight();
    if (g_106abb80) {
        GAM_FreeB5List(g_106abb80);
        g_106abb80 = 0;
    }

    if (wizard != 1)
        return;
    s_ED_wizard wiz;
    if (DialogBoxParamA(g_1077748c->GetInstance(), MAKEINTRESOURCE(0xd7), g_1077748c->GetWnd(), (DLGPROC)GAM_SceneWiz1Proc, (LPARAM)&wiz) != 1)
        return;
    HWND wnd = CreateDialogParamA(g_1077748c->GetInstance(), MAKEINTRESOURCE(0xd9), g_1077748c->GetWnd(), (DLGPROC)GAM_SceneWiz3Proc, 0);
    if (wnd) {
        ShowWindow(wnd, 10);
        SendMessageA(wnd, WM_COMMAND, 0x542, (LPARAM)"Loading terain ...");
    }

    char path[512];
    sprintf(path, "Levels\\%s\\%s", wiz.level, wiz.terrain);
    unsigned long idx = ED_OBJ_Insert(path, 0, 1);
    PROGRESS("Updating terain position ...");
    s_NOD *n = g_1022fc70.m_24[idx]->m_8;
    n->m_4->m_5c->x = 0;
    n->m_4->m_5c->y = 0;
    n->m_4->m_5c->z = 0;
    n->m_4->m_64 |= 4;
    PROGRESS("Updating camera position ...");

    s_ED_camera *cam = g_1077748c->GetCamera();
    float box[6];                                   // min/max pairs per axis
    GAM_10089ae0(box);
    cam->m_0.x = (box[1] - box[0]) * 0.5f + box[0];
    cam->m_0.y = (box[3] - box[2]) * 0.5f + box[2];
    cam->m_0.z = box[5];
    cam->m_30.x = 0;
    cam->m_24.y = 0;
    cam->m_24.z = 0;
    cam->m_30.y = 0;
    cam->m_24.x = 1.0f;
    cam->m_30.z = 1.0f;

    c_GAM_mat44 a, b, c;
    memset(&a, 0, sizeof(a));
    memset(&b, 0, sizeof(b));
    a.m[0][0] = a.m[1][1] = a.m[2][2] = a.m[3][3] = 1.0f;
    b.m[0][0] = b.m[1][1] = b.m[2][2] = b.m[3][3] = 1.0f;
    {
        float cs = (float)cos(-0.7853981852531433);
        float sn = (float)sin(-0.7853981852531433);
        b.Identity();
        b.m[0][0] = cs;
        b.m[2][0] = -sn;
        b.m[2][2] = cs;
        b.m[0][2] = sn;
        a *= b;
    }
    memset(&c, 0, sizeof(c));
    memset(&b, 0, sizeof(b));
    c.m[0][0] = c.m[1][1] = c.m[2][2] = c.m[3][3] = 1.0f;
    b.m[0][0] = b.m[1][1] = b.m[2][2] = b.m[3][3] = 1.0f;
    {
        float cs = (float)cos(0.7853981852531433);
        float sn = (float)sin(0.7853981852531433);
        b.Identity();
        b.m[0][0] = cs;
        b.m[0][1] = -sn;
        b.m[1][0] = sn;
        b.m[1][1] = cs;
        c *= b;
    }
    memset(&b, 0, sizeof(b));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                b.m[i][j] += a.m[i][k] * c.m[k][j];
    ED_TransformPoint(cam->m_24, b);
    ED_TransformPoint(cam->m_30, b);

    PROGRESS("Loading sky ...");
    sprintf(path, "Levels\\%s\\%s", wiz.level, wiz.sky);
    idx = ED_OBJ_Insert(path, 0, 1);
    PROGRESS("Setting sky as background object ...");
    g_1022fc70.m_24[idx]->m_8->m_58 |= 0x200;
    PROGRESS("Clearing selection ...");
    while (g_1022fc70.m_30 > 0) {
        s_ED_sel sel = *g_1022fc70.m_2c;
        g_1022fc70.Remove(&sel);
    }
    g_101fc400 = 1;
    PROGRESS("Creating sublevel directory ...");
    sprintf(path, "Levels\\%s\\data\\%s", wiz.level, wiz.sub);
    COM_CreateDirectory(path);
    GAM_SetSubLevel(wiz.sub);
    PROGRESS("Saving the scene ...");
    sprintf(path, "Levels\\%s\\%s.sco", wiz.level, wiz.sub);
    ED_SaveScene(path);
    PROGRESS("Releasing entity list ...");
    PROGRESS("Rebuilding texture database ...");
    SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9de4, 0);
    PROGRESS("Openning the scene ...");
    ED_SCN_Open(path);
    if (wnd)
        DestroyWindow(wnd);
}

// ---- editor mode ----------------------------------------------------------
struct s_ED_glob { float m_0; };
extern s_ED_glob g_1022cbdc;
extern int g_1022db38[];                            // entities still being placed
extern unsigned long g_1022fae0;
extern int g_103952c0;
extern HWND g_1039570c;                             // toolbar
extern int g_1054dac4;
extern int g_106a1e70;
extern HWND g_106a1e78, g_106a1e7c;
extern char g_106a1ef4[], g_106a1f44[];
extern int g_106a1fa8[12];                          // modes of the tabs
extern unsigned int g_106ab768;                     // mode
extern int g_106ab76c, g_106ab770, g_106ab77c;
extern HCURSOR g_1077928c;
extern int g_101fc3d4;

void ED_CheckMenu(int on);                          // 0x1005d030
void ED_WIN_OnSelChanged(int mode);                 // 0x1004f110
void GAM_1005bb20();                                // 0x1005bb20
int ED_StatusMode();                                // 0x1004ce20
void GAM_ShowCursor(int on);                        // 0x10129e70
BOOL CALLBACK GAM_1005b220(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1005b220

inline void ED_OpenMainDialog()
{
    if (!g_106a1e78) {
        if (g_1077748c->IsWindowed()) {
            CreateDialogParamA(g_1077748c->GetInstance(), "IDD_ED_MAIN", g_1077748c->GetWnd(), (DLGPROC)GAM_1005b220, 0);
            ShowWindow(g_106a1e78, SW_SHOW);
            SetFocus(g_1077748c->GetWnd());
        }
        ED_CheckMenu(1);
    }
}

#define ED_SETCURSOR(name)                                                                  \
    if (g_1077928c)                                                                         \
        DestroyCursor(g_1077928c);                                                          \
    if (g_101fc3d4 == 1)                                                                    \
        g_1077928c = (HCURSOR)LoadImageA(0, name, IMAGE_CURSOR, 32, 32, 0x90);              \
    else                                                                                    \
        g_1077928c = LoadCursorA(0, IDC_ARROW)

#define ED_CHECK(id)                                                                        \
    if (g_1039570c)                                                                         \
        SendMessageA(g_1039570c, TB_CHECKBUTTON, id, 1)

static __forceinline int ED_HasTab(int mode)
{
    for (unsigned int i = 0; i < 12; i++)
        if (g_106a1fa8[i] == mode)
            return 1;
    return 0;
}

static __forceinline void ED_WIN_AddTab(int mode, char *text)
{
    if (!ED_HasTab(mode)) {
        unsigned int i;
        for (i = 0; i < 12; i++)
            if (!g_106a1fa8[i])
                break;
        if (i == 12) {
            COM_message("ED_WIN_AddTab: failed 001");
            return;
        }
        g_106a1fa8[i] = mode;
        TCITEMA item;
        item.mask = TCIF_TEXT | TCIF_IMAGE;
        item.iImage = -1;
        item.pszText = text;
        SendMessageA(g_106a1e7c, TCM_INSERTITEMA, i, (LPARAM)&item);
        ED_WIN_OnSelChanged(g_106a1fa8[i]);
    } else if (g_106a1fd8 != mode) {
        ED_WIN_OnSelChanged(mode);
    }
}

// FUNCTION: GAME 0x1004e910
void ED_ChangeMode(unsigned long mode, int update)
{
    if (g_106ab76c > 0)
        return;
    if (g_106ab77c) {
        g_1054dac4++;
        for (unsigned int i = 0; i < (unsigned int)g_106a1e70; i++)
            g_1022fc70.Drop(g_1022db38[i]);
        g_1054dac4--;
        g_106a1e70 = 0;
        g_106ab77c = 0;
        ED_ChangeMode(g_1022fae0, 0);
    }
    g_103952c0 = 0;
    g_1022cbdc.m_0 = 3.402823466e+38f;
    g_106ab768 = mode;
    if (g_106ab770 == 1) {
        if (g_106ab768 == 1)
            g_106ab768 = 0xb;
    } else {
        if (g_106ab768 == 0xb)
            g_106ab768 = 1;
    }
    switch (g_106ab768) {
    case 0:
        OSI_Set("Mode: Select");
        break;
    case 1:
        OSI_Set("Mode: Move");
        break;
    case 6:
        OSI_Set("Mode: Duplicate");
        break;
    case 2:
        OSI_Set("Mode: Rotate");
        break;
    case 3:
        OSI_Set("Mode: Scale");
        break;
    case 4:
        OSI_Set("Mode: SetParent");
        break;
    case 8:
        OSI_Set("Mode: SelectSector");
        break;
    case 7:
        OSI_Set("Mode: Ruler");
        ED_OpenMainDialog();
        ED_WIN_AddTab(7, g_106a1f44);
        break;
    case 5:
        OSI_Set("Mode: Placeator");
        ED_OpenMainDialog();
        ED_WIN_AddTab(3, g_106a1ef4);
        break;
    case 9:
        OSI_Set("Mode: Pipeta");
        break;
    case 10:
        OSI_Set("Mode: Align");
        break;
    case 11:
        OSI_Set("Mode: Snap");
        break;
    default:
        OSI_Set("Mode: UNKNOWN");
        break;
    }
    if (update) {
        switch (g_106ab768) {
        case 0: ED_CHECK(0x9d0a); break;
        case 1: ED_CHECK(0x9d0b); break;
        case 6: ED_CHECK(0x9d0e); break;
        case 8: ED_CHECK(0x9d11); break;
        case 2: ED_CHECK(0x9d0c); break;
        case 3: ED_CHECK(0x9d0d); break;
        case 4: ED_CHECK(0x9d12); break;
        case 5: ED_CHECK(0x9d0f); break;
        case 7: ED_CHECK(0x9d10); break;
        case 10: ED_CHECK(0x9d15); break;
        case 11:
            ED_CHECK(0x9d0b);
            ED_CHECK(0x9d17);
            break;
        }
    }
    GAM_1005bb20();
    switch (g_106ab768) {
    case 0: ED_SETCURSOR("dev\\editor\\select.cur"); break;
    case 1: ED_SETCURSOR("dev\\editor\\move.cur"); break;
    case 6: ED_SETCURSOR("dev\\editor\\copy.cur"); break;
    case 2: ED_SETCURSOR("dev\\editor\\rotate.cur"); break;
    case 3: ED_SETCURSOR("dev\\editor\\scale.cur"); break;
    case 4: ED_SETCURSOR("dev\\editor\\link.cur"); break;
    case 8: ED_SETCURSOR("dev\\editor\\associate.cur"); break;
    case 7: ED_SETCURSOR("dev\\editor\\ruler.cur"); break;
    case 5: ED_SETCURSOR("dev\\editor\\placeator.cur"); break;
    case 9: ED_SETCURSOR("dev\\editor\\pipeta.cur"); break;
    case 10: ED_SETCURSOR("dev\\editor\\align.cur"); break;
    case 11: ED_SETCURSOR("dev\\editor\\move_snap.cur"); break;
    }
    ED_StatusMode();
    if (g_1077928c)
        GAM_ShowCursor(1);
}
