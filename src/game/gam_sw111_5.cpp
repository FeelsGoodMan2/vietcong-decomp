// Level start: grow types, rain, player animations and the two-man animations.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;
extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_COM_GROW_type;
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_GROW_Init(char *dir);
__declspec(dllimport) ulong COM_GROW_GetTypes();
__declspec(dllimport) s_COM_GROW_type *COM_GROW_GetType(ulong i);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void *INI_read_file(const char *name, char *sec, char *fmt, ulong *cnt, int a);
__declspec(dllimport) void INI_release(void *p);
char *GAM_GetLevelSubDir();                         // 0x10139390

// ---- grow types
class c_GAM_nodSet8 { public: void Clear(); };      // 0x100d5a30
class c_GAM_GROW_type { public: void Load(char *set); }; // 0x100d4f10
class c_GAM_dlgRec { public: void Save(FILE *f, int a); }; // 0x100db530
class s_GAM_ent40c { public: int _00[16]; };
extern unsigned int g_1071ba88;
extern s_GAM_ent40c g_106c91e8[1];
unsigned int GAM_LoadGrow(char *name);              // 0x100dbbe0

inline void GAM_FreeGrow()
{
    for (unsigned int i = 0; i < g_1071ba88; i++)
        ((c_GAM_nodSet8 *)&g_106c91e8[i])->Clear();
    g_1071ba88 = 0;
}

// Grow types of the level: from grow.dat, or from the files in the folder grow (then grow.dat is written).
// FUNCTION: GAME 0x100d4b20
void GAM_100d4b20()
{
    char path[512];
    GAM_FreeGrow();
    sprintf(path, "%s\\grow.dat", GAM_GetLevelSubDir());
    if (GAM_LoadGrow(path) == 1) {
        GAM_FreeGrow();
        sprintf(path, "%s\\grow", GAM_GetLevelSubDir());
        COM_GROW_Init(path);
        g_1071ba88 = COM_GROW_GetTypes();
        srand(timeGetTime());
        for (unsigned int i = 0; i < g_1071ba88; i++)
            ((c_GAM_GROW_type *)&g_106c91e8[i])->Load((char *)COM_GROW_GetType(i));
        sprintf(path, "%s\\grow.dat", GAM_GetLevelSubDir());
        SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
        FILE *f = fopen(path, "wb");
        if (f) {
            unsigned int n = 1;                     // version
            fwrite(&n, 1, 4, f);
            fwrite(&g_1071ba88, 1, 4, f);
            for (n = 0; n < g_1071ba88; n++)
                fwrite(COM_GROW_GetType(n), 1, 0x18, f);
            for (n = 0; n < g_1071ba88; n++)
                ((c_GAM_dlgRec *)&g_106c91e8[n])->Save(f, 0);
            fclose(f);
        }
    }
}

// ---- rain
struct s_GAM_mat44 { float m[4][4]; };
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
class c_GAM_wnode {
public:
    void Init()
    {
        memset(this, 0, sizeof(*this));
        m_parent = 0;
        m_60 = 1;
        m_4 = 0;
        m_8 = 0;
        m_xf = 0;
        m_64 = 0;
        m_68 = 0;
        m_xf = (s_GAM_xform *)GALLOC(sizeof(s_GAM_xform));
        memset(m_xf, 0, sizeof(s_GAM_xform));
        m_xf->m_scale[2] = 1.0f;
        m_xf->m_scale[1] = 1.0f;
        m_xf->m_scale[0] = 1.0f;
        memset(&m_c, 0, sizeof(m_c));
        m_c.m[0][0] = 1.0f;
        m_c.m[1][1] = 1.0f;
        m_c.m[2][2] = 1.0f;
        m_c.m[3][3] = 1.0f;
        m_64 |= 0xc;
    }
    c_GAM_wnode *m_parent;
    unsigned int m_4;                               // children
    unsigned int **m_8;
    s_GAM_mat44 m_c;
    int _4c[4];
    s_GAM_xform *m_xf;                              // +0x5c
    int m_60;
    unsigned int m_64;
    s_GAM_mat44 *m_68;
};
class c_GAM_cells8 {
public:
    void Func_100d7780();                           // 0x100d7780
    int m_0;                                        // texture
    int _4[0x1a];
    c_GAM_wnode *m_6c;
};
class c_GAM_rain14 { public: int Load(); };         // 0x100d7270
class c_GAM_rainMap { public: void Save(); };       // 0x100d6fe0
extern c_GAM_cells8 g_106c7768;
extern int g_10718a58;
int GAM_100d8650();                                 // 0x100d8650
int GAM_100d7d60();                                 // 0x100d7d60

#define VF(n) virtual void V##n();
#define VF10(n) VF(n##0) VF(n##1) VF(n##2) VF(n##3) VF(n##4) VF(n##5) VF(n##6) VF(n##7) VF(n##8) VF(n##9)
class c_GAM_drv7 {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9)
    VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF10(6) VF10(7) VF10(8) VF10(9) VF(100)
    virtual int LoadTex(char *name, int a, int b);  // +0x194
};
extern c_GAM_drv7 *g_1077748c;

// FUNCTION: GAME 0x100d8a80
void GAM_100d8a80()
{
    g_10718a58 = 0;
    g_106c7768.Func_100d7780();
    COM_INFW_SetText("Init rain 1");
    if (!GAM_100d8650()) {
        COM_INFW_SetText("Init rain done1");
        return;
    }
    COM_INFW_SetText("Init rain : load");
    if (!((c_GAM_rain14 *)&g_106c7768)->Load()) {
        COM_INFW_SetText("Init rain : initdata");
        if (!GAM_100d7d60()) {
            COM_INFW_SetText("Init rain : initdata failed");
            return;
        }
        COM_INFW_SetText("Init rain : saving");
        ((c_GAM_rainMap *)&g_106c7768)->Save();
    }
    COM_INFW_SetText("Init rain : 3");
    g_106c7768.m_6c = (c_GAM_wnode *)GALLOC(sizeof(c_GAM_wnode));
    g_106c7768.m_6c->Init();
    COM_INFW_SetText("Init rain : loading textures");
    g_106c7768.m_0 = g_1077748c->LoadTex("dev\\rain.tga", 8, 0);
    COM_INFW_SetText("Init rain : done");
}

// ---- player animations
class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_GAM_animInfo {
    int _00[2];
    float m_fps;
    unsigned int m_frames;
    int _10[4];
    c_Vector3 *m_20;                                // root positions
};
class c_GAM_animSnd;
struct s_GAM_animSto {
    void Load(char *name);                          // 0x10191670
    void Init()
    {
        memset(this, 0, sizeof(*this));
    }
    s_GAM_animInfo **m_anim;
    c_GAM_animSnd *m_sto;
};
struct s_GAM_animW {
    void Init()
    {
        m_4.Init();
        m_0 = 1.0f;
    }
    float m_0;                                      // speed
    s_GAM_animSto m_4;
};
extern s_GAM_animW *g_10804014[][1005];
extern c_Vector3 g_1080d430[];
void GAM_PL_ReleaseAnims();                         // 0x101912e0

// Loads the animations <A-H><3 digits>.stg of a folder and their speeds from anims.ini.
// FUNCTION: GAME 0x101913c0
void GAM_101913c0(char *dir)
{
    char mask[256], name[256], ini[256];
    s_BF_FindFile ff;
    ulong n;
    GAM_PL_ReleaseAnims();
    sprintf(mask, "%s\\*.stg", dir);
    char *f = BF_FindFirstFile(mask, 0, &ff);
    while (f) {
        strcpy(name, f);
        COM_TXT_leave_filename(name);
        if (name[0] >= 'A' && name[0] < 'I') {
            int set = name[0] - 'A';
            if (name[1] >= '0' && name[1] <= '9' && name[2] >= '0' && name[2] <= '9' && name[3] >= '0' && name[3] <= '9') {
                char num[4];
                memcpy(num, name + 1, 3);
                num[3] = 0;
                int id = atoi(num);
                if (!g_10804014[set][id]) {
                    g_10804014[set][id] = (s_GAM_animW *)GALLOC(sizeof(s_GAM_animW));
                    g_10804014[set][id]->Init();
                }
                s_GAM_animW *w = g_10804014[set][id];
                if (!w->m_4.m_anim)
                    w->m_4.Load(f);
            }
        }
        f = BF_FindNextFile(&ff);
    }
    sprintf(ini, "%s\\anims.ini", dir);
    char *data = (char *)INI_read_file(ini, "ANM_SPEED", "sif", &n, 0);
    int k = 0;
    for (unsigned int i = 0; i < n; i++) {
        unsigned int set = data[k] - 'A';
        k += 0x40;
        if (set < 8) {
            unsigned int id = *(unsigned int *)(data + k);
            k += 4;
            if (id < 1000 && g_10804014[set][id])
                g_10804014[set][id]->m_0 = *(float *)(data + k) * 0.01f;
            k += 4;
        } else
            k += 8;
    }
    INI_release(data);
    g_1080d430[0] = *(*g_10804014[0][0]->m_4.m_anim)->m_20;     // standing, crouching, lying
    g_1080d430[1] = *(*g_10804014[0][200]->m_4.m_anim)->m_20;
    g_1080d430[2] = *(*g_10804014[0][400]->m_4.m_anim)->m_20;
    for (unsigned int j = 1000; j < 1005; j++) {
        g_10804014[0][j] = (s_GAM_animW *)GALLOC(sizeof(s_GAM_animW));
        g_10804014[0][j]->Init();
    }
}

// ---- animations of two men
struct s_GAM_barAnim {
    char *m_0;                                      // file name
    void *m_4;
    void *m_8;
    int m_c;
    int m_10;
    unsigned int m_14;
};
class c_GAM_animPair {
public:
    void Release();                                 // 0x101b1310
};
struct s_GAM_barSet {
    unsigned int m_num[2];
    s_GAM_barAnim *m_list[2];
};
extern s_GAM_barSet g_10802a18[];

// FUNCTION: GAME 0x101b13f0
void GAM_101b13f0()
{
    char path[256];
    ulong n;
    unsigned int i;
    for (i = 0; i < 64; i++)
        ((c_GAM_animPair *)&g_10802a18[i])->Release();
    int *data = (int *)INI_read_file("ini\\baranim.txt", "BARANIM", "iisiii", &n, 0);
    int k = 0;
    for (i = 0; i < n; i++) {
        unsigned int id = data[k++];
        unsigned int speed = data[k++];
        char *name = (char *)&data[k];
        k += 16;
        int a = data[k++];
        int b = data[k++];
        int c = data[k++];
        if (id > 64) {
            COM_message("GAM_BARANIM_Init: wrong anim id");
            continue;
        }
        if (speed > 1) {
            COM_message("GAM_BARANIM_Init: wrong speed index");
            continue;
        }
        sprintf(path, "g\\characters\\anims\\baranim\\%s.stg", name);
        if (!BF_FileExist(path)) {
            COM_message("GAM_BARANIM_Init: file not found: %s", path);
            continue;
        }
        g_10802a18[id].m_num[speed]++;
        unsigned int num = g_10802a18[id].m_num[speed];
        unsigned int last = num - 1;
        s_GAM_barAnim *p = (s_GAM_barAnim *)GALLOC(num * sizeof(s_GAM_barAnim));
        if (last > 0) {
            memcpy(p, g_10802a18[id].m_list[speed], last * sizeof(s_GAM_barAnim));
            GFREE(g_10802a18[id].m_list[speed]);
        }
        p[last].m_0 = (char *)GALLOC(strlen(name) + 1);
        strcpy(p[last].m_0, name);
        p[last].m_4 = 0;
        p[last].m_8 = 0;
        p[last].m_10 = a;
        p[last].m_14 = b;
        p[last].m_c = c;
        g_10802a18[id].m_list[speed] = p;
    }
    INI_release(data);
}
