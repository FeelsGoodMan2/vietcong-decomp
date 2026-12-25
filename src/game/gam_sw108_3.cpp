// Opens an .sco scene.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
class c_GAM_wnode;
struct s_NOD {
    s_NOD *m_0;                                     // parent
    c_GAM_wnode *m_4;
    char m_8[0x40];
    int _48[4];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;                              // children
    s_NOD **m_6c;
    s_NOD *m_70;
    int _74[2];
    int m_7c;                                       // type
    void **m_80;                                    // data by type
    int _84[7];
};
struct s_COM_sarea { int _0; char m_4; };
struct s_lig_scene_lighting { c_Vector3 m_ambient, m_dir, m_diffuse; };

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long len);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float p);
__declspec(dllimport) void COM_LDR_UpdTxt(char *s);
__declspec(dllimport) void COM_LDR_DoRender(int a);
__declspec(dllimport) void COM_LDR_SetForceLoading(int a);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_SHM_Release();
__declspec(dllimport) void *COM_SHM_Load(char *dir);
__declspec(dllimport) int PTC_Release(int a);
__declspec(dllimport) void COM_WpsClear();
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *s, char *dir);
__declspec(dllimport) void COM_CSM_Tick(unsigned long a, unsigned long b);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long i);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void *SPO_GetSectorUserData(void *sector);
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) int BES_NOD_SetWorldSectorDefaultUserData();

extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

// ---- undo list of the editor
struct s_ED_cmd {
    int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    int m_type;
    int m_time;
};
struct s_ED_cmdName : s_ED_cmd { char m_14[4]; };
extern int g_1025324c;                              // time of the next record
__int64 ED_LightSum();                              // 0x10059360
class c_ED_cmds {
public:
    void FreeChain(s_ED_cmd *p);                    // 0x1005fe20
    __forceinline void FreeList(s_ED_cmd *p)
    {
        while (p) {
            s_ED_cmd *n = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = n;
        }
    }
    __forceinline void Clear()
    {
        m_0 = (m_0 & ~2) | 1;
        m_8 = ED_LightSum();
        FreeList(m_18);
        FreeList(m_10);
        m_10 = 0;
        m_14 = 0;
        m_18 = 0;
    }
    __forceinline void Link(s_ED_cmd *c)
    {
        if (m_18) {
            FreeList(m_18);
            m_18 = 0;
        }
        c->m_time = g_1025324c;
        if (m_10) {
            m_14->m_next = c;
            c->m_prev = m_14;
            c->m_next = 0;
            m_14 = c;
        } else {
            m_14 = c;
            m_10 = c;
            c->m_next = 0;
            c->m_prev = 0;
        }
        m_0 |= 3;
    }
    __forceinline void AddOpen(char *name)
    {
        int len = strlen(name);
        s_ED_cmdName *c = (s_ED_cmdName *)GALLOC(len + sizeof(s_ED_cmdName));
        c->m_size = sizeof(s_ED_cmdName) + len;
        c->m_type = 8;
        strcpy(c->m_14, name);
        Link(c);
    }
    __forceinline void New()
    {
        m_0 = (m_0 & ~2) | 1;
        m_8 = ED_LightSum();
        FreeChain(m_18);
        FreeChain(m_10);
        m_10 = 0;
        m_14 = 0;
        m_18 = 0;
        m_10 = (s_ED_cmd *)GALLOC(sizeof(s_ED_cmd));
        m_14 = m_10;
        m_18 = 0;
        m_10->m_prev = 0;
        m_10->m_next = 0;
        m_10->m_type = 1;
        m_10->m_size = sizeof(s_ED_cmd);
        m_0 &= ~2;
        m_8 = ED_LightSum();
    }
    __forceinline void Saved()
    {
        m_0 &= ~3;
        m_8 = ED_LightSum();
    }
    unsigned int m_0;
    int _4;
    __int64 m_8;
    s_ED_cmd *m_10;                                 // first
    s_ED_cmd *m_14;                                 // last
    s_ED_cmd *m_18;                                 // undone ones
};
extern c_ED_cmds g_1054eee8;
extern int g_1054dac4;                              // no undo records while not 0

// ---- entity slots
struct s_ED_slot {
    void Init();                                    // 0x100428d0
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    char *m_0;                                      // BES file
    void *m_4;                                      // bounding box
    s_NOD *m_8;
};
class c_ED_ent_list {
public:
    void Release();                                 // 0x1004b030
    void Detach(s_NOD *n);                          // 0x10047890
    void Rebuild();                                 // 0x10049e20
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void GrowFiles(unsigned int n);                 // 0x1004aa00
    void GrowSel(unsigned int n);                   // 0x1004aac0
    void GrowSlots(unsigned int n)
    {
        s_ED_slot **p = (s_ED_slot **)GALLOC((m_0 + n) * 4);
        memset(p + m_0, 0, n * 4);
        if (m_24) {
            memcpy(p, m_24, m_0 * 4);
            if (m_24)
                HeapFree(g_1077774c, 0, m_24);
        }
        m_24 = p;
        m_0 += n;
    }
    void Drop(unsigned int i)
    {
        if (m_24[i]->m_8)
            Detach(m_24[i]->m_8);
        m_24[i]->Prop(0x63, 0, 0);
        m_24[i] = 0;
    }
    void InitSlots()
    {
        for (unsigned int i = 0; i < m_28; i++) {
            if (m_24[i]) {
                if (m_24[i]->m_8) {
                    m_24[i]->m_4 = GALLOC(0x18);
                    m_24[i]->Init();
                } else {
                    COM_message("SCO load failed: deleting entity '%s'", m_24[i]->m_0);
                    Drop(i);
                }
            }
        }
    }
    unsigned int m_0;                               // capacity
    int _04[7];
    s_NOD *m_20;                                    // root
    s_ED_slot **m_24;
    unsigned int m_28;                              // used
};
extern c_ED_ent_list g_1022fc70;

// ---- hide groups
struct s_GAM_hgrp { char m_0[0x20]; unsigned int m_20; void *m_24; int m_28; };
class c_GAM_hgrps {
public:
    void Load(char *buf, unsigned int *pos);        // 0x10088650
    void Free()
    {
        for (unsigned int i = 0; i < m_num; i++)
            GFREE(m_grps[i].m_24)
        m_num = 0;
    }
    unsigned int m_num;
    s_GAM_hgrp m_grps[1];
};
extern c_GAM_hgrps g_106a2cb0;

struct s_GAM_SCO_OPEN_info {
    HBITMAP m_0;                                    // preview picture
    SYSTEMTIME m_4, m_14;
    char m_24[0x400];
    char m_424[0x400];
    int m_824[11];
    char m_850[0x400];
    char m_c50[0x400];
};
struct s_SCO_hdr {                                  // first 0x64 bytes
    unsigned int m_ver;
    int _04[4];
    c_Vector3 m_14;                                 // camera
    float m_20, m_24;
    int m_28;
};
struct s_GAM_sectorRec {
    void *m_0;                                      // sector
    int m_4;
    c_Vector3 m_8;
    int m_14;
    c_Vector3 m_18;
    c_Vector3 m_24;
};
class c_ED_light;
struct s_GAM_b5List;

extern int g_10779274;
extern float g_10777644;
extern int g_10777fbc;
extern s_GAM_b5List *g_106abb80;
extern char g_102535dc[];
extern unsigned int g_1054eec4;                     // version of the scene file
extern c_Vector3 g_10778178;                        // camera position
extern float g_10777648, g_107781bc;
extern int g_1022fae4;
extern char g_1020db54[];
extern int g_1020db50;
extern int g_1022cb18[2][23];                       // kinds shown by the editor, and those saved in the scene
extern char g_10778474[];                           // directory of the level
extern char g_1021e8fc[];                           // ""
extern int g_10226ec0;
extern char g_106ab780[];
extern HWND g_106a1e84;

int ED_SCN2_LoadEntities(char *data, int flags);    // 0x100819e0
s_NOD *ED_SCN2_Load_Nod(char *buf, unsigned int *pos, unsigned int end, s_NOD *parent, s_NOD *bes); // 0x10082380
int ED_SCS_Load(void *f, char *p, c_ED_light *l);   // 0x10059880
void GAM_LoadSceneProps(char *buf, int *pos);       // 0x10083eb0
char *GAM_GetLevelSubDir();                         // 0x10139390
int GAM_FindProfile(char *mask, int name);          // 0x100d3dd0
s_GAM_b5List *GAM_LoadB5List(char *buf, int *pos);  // 0x10098260
void GAM_FreeB5List(s_GAM_b5List *l);               // 0x100988d0
void ED_SAREA_Load(char *buf, int *pos);            // 0x1008b780
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
void GAM_10079fb0(s_NOD *n);                        // 0x10079fb0
int GAM_SCO_OPEN_ReadInfo(char *name, s_GAM_SCO_OPEN_info *info); // 0x10080f20
void GAM_ApplySectorLight();                        // 0x100a4830

inline void ED_ClearVis(s_NOD *n)
{
    n->m_58 &= ~0x8000;
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_10079fb0(n->m_6c[i]);
}
inline void ED_AddBackground()
{
    for (unsigned int i = 1; i < g_1022fc70.m_28; i++)
        if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 && g_1022fc70.m_24[i]->m_8->m_7c == 0x11)
            break;
    if (i == g_1022fc70.m_28) {
        s_ED_slot *s = g_1022fc70.m_24[g_1022fc70.AddSlot(0)];
        s_NOD *n = (s_NOD *)GALLOC(sizeof(s_NOD));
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
}
// first world sector directly under the root
inline void **ED_FirstSector()
{
    for (unsigned int i = 1; i < g_1022fc70.m_28; i++)
        if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 && !g_1022fc70.m_24[i]->m_8->m_0->m_0 && g_1022fc70.m_24[i]->m_8->m_7c == 0xd)
            return g_1022fc70.m_24[i]->m_8->m_80;
    return 0;
}

// STUB: GAME 0x10083f80 buffer offsets added in another register, length of the undo record kept, logic complete
int ED_SCN2_Open(char *name)
{
    unsigned int pos, size;
    int ok;
    char path[256];
    char mask[256];
    char ldt[512];
    s_GAM_SCO_OPEN_info info;
    unsigned int i;

    if (!BF_FileExist(name))
        return 0;
    COM_EXCP_SetTxtProc(3, name);
    COM_EXCP_SetProc(0, 0x8adb08);
    COM_LDR_IncRefCount();
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(0.0f);
    COM_LDR_UpdTxt("Loading scene ...");
    COM_LDR_DoRender(1);
    g_10779274 = 1;
    g_10777644 = -0.3f;
    g_10777fbc = 4;
    COM_LDR_SetForceLoading(1);
    COM_INFW_Create();
    COM_SHM_Release();
    g_1022fc70.Release();
    PTC_Release(0);
    COM_WpsClear();
    COM_EXCP_SetProc(0, 0x8adb09);
    if (!g_1054dac4) {
        g_1054eee8.Clear();
        g_1054eee8.AddOpen(name);
    }
    if (g_106abb80) {
        GAM_FreeB5List(g_106abb80);
        g_106abb80 = 0;
    }

    void *f = BF_FileOpen(name, 0);
    size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)GALLOC(size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    strcpy(path, name);
    COM_TXT_ReleativeToDir(path, g_102535dc);
    COM_CSM_Tick((unsigned long)path, (unsigned long)buf);

    s_SCO_hdr *h = (s_SCO_hdr *)buf;
    g_1054eec4 = h->m_ver;
    g_10778178 = h->m_14;
    g_10777648 = h->m_24;
    g_107781bc = h->m_20;
    pos = 100;
    COM_EXCP_SetProc(0, 0x8adb0a);
    unsigned int n = ED_SCN2_LoadEntities(buf + pos, h->m_28);
    COM_EXCP_SetProc(0, 0x8adb0b);
    COM_LDR_UpdPerc(6.0f);
    COM_LDR_DoRender(1);
    if (n > 0) {
        pos = pos + n;
        COM_EXCP_SetProc(0, 0x8adb0c);
        g_1022fae4 = 0;
        g_1022fc70.m_20 = ED_SCN2_Load_Nod(buf, &pos, size, 0, 0);
        COM_EXCP_SetProc(0, 0x8adb0d);
        COM_LDR_UpdPerc(8.0f);
        COM_LDR_DoRender(1);
        pos += ED_SCS_Load(0, buf + pos, 0);
        GAM_LoadSceneProps(buf, (int *)&pos);
        sprintf(mask, "%s\\ldt\\*.ldt", GAM_GetLevelSubDir());
        if (!GAM_FindProfile(mask, (int)g_1020db54)) {
            g_1020db50 = 1;
            return 0;
        }
        unsigned int kinds = *(unsigned int *)(buf + pos);
        pos += 4;
        for (i = 0; i < 23; i++)
            g_1022cb18[1][i] = g_1022cb18[0][i] = kinds & (1 << i);
        COM_EXCP_SetProc(0, 0x8adb0e);
        if (g_1054eec4 > 0xff000002)
            g_106a2cb0.Load(buf, &pos);
        else
            g_106a2cb0.Free();
        g_106abb80 = GAM_LoadB5List(buf, (int *)&pos);
        if (g_1054eec4 > 0xff000004)
            ED_SAREA_Load(buf, (int *)&pos);
        else
            for (i = 1; i < 64; i++)
                COM_SAREA_Get(i)->m_4 = 0;
        COM_EXCP_SetProc(0, 0x8adb0f);
        g_1022fc70.InitSlots();
        COM_LDR_UpdPerc(9.0f);
        COM_LDR_DoRender(1);
        COM_EXCP_SetProc(0, 0x8adb10);
        g_1022fc70.Rebuild();
        COM_EXCP_SetProc(0, 0x8adb11);
        sprintf(ldt, "%s\\ldt", GAM_GetLevelSubDir());
        COM_SHM_Load(ldt);
        if (!g_106abb80 && pos < size)
            g_106abb80 = GAM_LoadB5List(buf, (int *)&pos);
        ok = 1;
    } else {
        ok = 0;
        g_1022fc70.Release();
        g_1022fc70.GrowSlots(1000);
        g_1022fc70.GrowFiles(100);
        g_1022fc70.GrowSel(100);
        g_1022fc70.m_20 = (s_NOD *)GALLOC(sizeof(s_NOD));
        memset(g_1022fc70.m_20, 0, sizeof(s_NOD));
        strcpy(g_1022fc70.m_20->m_8, "PT2_Root_Nod");
        ED_NewEntity(9, 0, 0);
        g_1054eee8.New();
        strcpy(g_10778474, g_1021e8fc);
        g_1025324c = 0;
    }
    COM_EXCP_SetProc(0, 0x8adb12);
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    g_1054eee8.Saved();
    COM_EXCP_SetProc(0, 0x8adb13);
    g_10226ec0 = 1;
    COM_INFW_Release();
    ED_ClearVis(g_1022fc70.m_20);
    COM_EXCP_SetProc(0, 0x8adb14);
    COM_LDR_DecRefCount();
    COM_EXCP_SetProc(0, 0x8adb15);
    ED_AddBackground();

    if (GAM_SCO_OPEN_ReadInfo(name, &info) == 1)
        strcpy(g_106ab780, info.m_850);
    else
        strcpy(g_106ab780, g_1021e8fc);
    if (info.m_0)                                   // not set when the info block is missing, as in the original
        DeleteObject(info.m_0);
    SendMessageA(g_106a1e84, 0x46f, 0, 0);

    void **sec = ED_FirstSector();
    if (sec) {
        s_GAM_sectorRec *r = (s_GAM_sectorRec *)SPO_GetSectorUserData(*sec);
        s_lig_scene_lighting *l = COM_REN_GetSceneLighting();
        if (r && l) {
            l->m_ambient.x = r->m_8.x;
            l->m_ambient.y = r->m_8.y;
            l->m_ambient.z = r->m_8.z;
            l->m_diffuse.x = r->m_24.x;
            l->m_diffuse.y = r->m_24.y;
            l->m_diffuse.z = r->m_24.z;
            l->m_dir.x = r->m_18.x;
            l->m_dir.y = r->m_18.y;
            l->m_dir.z = r->m_18.z;
            COM_REN_SetSceneLighting(l);
        }
    }
    sec = ED_FirstSector();
    if (sec && !SPO_GetSectorUserData(*sec))
        BES_NOD_SetWorldSectorDefaultUserData();
    GAM_ApplySectorLight();
    g_1054eee8.Saved();
    return ok;
}
