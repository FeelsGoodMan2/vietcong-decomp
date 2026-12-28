// Group 29 (TODO_4): ED_PropApply (12986 B).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_lig_light;
struct s_lig_color {
    float r, g, b;
};

struct s_lig_scene_lighting {
    float ambR, ambG, ambB;                         // +0x00, +0x04, +0x08
    float dirX, dirY, dirZ;                         // +0x0c, +0x10, +0x14
    float dirR, dirG, dirB;                         // +0x18, +0x1c, +0x20
};

struct s_COM_SceneLightFog {
    int _00[5];
    float m_14;                                     // 0x106a5278
    float m_18;                                     // 0x106a527c
    unsigned int m_color;                           // 0x106a5280
};

struct s_SNDS_SoundParams {
    int m_00;
    int m_04;
    int _08[16];
};

struct _parsed_buffer_t {
    char raw[0x400];
};

struct s_BES_Portal {
    int _00[3];
    float m_0c;
    float m_10;
    float m_14;
    unsigned char m_18;
    unsigned char m_19;
    unsigned char m_1a;
    unsigned char _1b;
    unsigned int m_1c;
};

class c_ED_besProp29 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual void Prop(int id, void *val);           // +0x2c
};

struct s_ED_nod29 {
    s_ED_nod29 *m_parent;                           // +0x00
    void *m_wnode;                                  // +0x04
    char m_name[0x50];                              // +0x08
    unsigned int m_flags;                           // +0x58
    float m_5c;                                     // +0x5c
    char _60[0x1c];
    unsigned int m_type;                            // +0x7c
    void *m_80;                                     // +0x80
};

struct s_ED_slot29 {
    int m_00;
    int m_04;
    s_ED_nod29 *m_node;                             // +0x08
};

struct s_ED_sel29 {
    int m_id;
    s_ED_nod29 *m_node;
};

__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *pb, char *fname);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *pb);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COM_REN_GetBackgroudFogColor();
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void COM_REN_SetBackgroudFogColor(unsigned long c);
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) void COM_SPO_UpdatePortalDependances(s_BES_Portal *p);
__declspec(dllimport) s_lig_color *LIG_LIGHT_GetColor(s_lig_light *l);
__declspec(dllimport) void LIG_LIGHT_SetConstF(s_lig_light *l, float v);
__declspec(dllimport) void LIG_LIGHT_SetCosPhi(s_lig_light *l, float v);
__declspec(dllimport) void LIG_LIGHT_SetCosTheta(s_lig_light *l, float v);
__declspec(dllimport) void LIG_LIGHT_SetLinearF(s_lig_light *l, float v);
__declspec(dllimport) void LIG_LIGHT_SetRadius(s_lig_light *l, float v);
__declspec(dllimport) int SNDS_GetSoundInfo(unsigned long id, s_SNDS_SoundParams *out);
__declspec(dllimport) int SNDS_StopAllSounds();
__declspec(dllimport) void *SPO_GetSectorUserData(void *sec);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

int ED_LoadHelper(int a, int b, _parsed_buffer_t *p, int *c, int *d); // 0x100689c0
int ED_RespawnPick(void *pid, HWND combo, HWND h);                    // 0x10068f90
int ED_SpecPick(void *pid, HWND combo, HWND h);                       // 0x10069570
void ED_InitCtl(HWND h, int id);                                      // 0x10069770

extern int g_101fc400;
extern char g_1021e8fc[];
extern s_ED_slot29 **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel29 *g_1022fc9c;
extern unsigned int g_1022fca0;
extern s_ED_nod29 *g_1054d33c;
extern float g_1054d340;
extern float g_1054d344;
extern float g_1054d348;
extern float g_1054d34c;
extern float g_1054d350;
extern float g_1054d354;
extern float g_1054d358;
extern float g_1054d35c;
extern float g_1054d378;
extern float g_1054d37c;
extern float g_1054d380;
extern float g_1054d388;
extern float g_1054d38c;
extern float g_1054d390;
extern float g_1054d394;
extern float g_1054d398;
extern float g_1054d39c;
extern float g_1054d3a4;
extern float g_1054d3a8;
extern float g_1054d3ac;
extern float g_1054d3b0;
extern float g_1054d3b4;
extern float g_1054d3b8;
extern char g_1054d3bc[1024];
extern float g_1054d7bc;
extern float g_1054d7c0;
extern float g_1054d7c4;
extern float g_1054d7cc;
extern float g_1054d7d0;
extern float g_1054d7d4;
extern float g_1054d7d8;
extern float g_1054d7dc;
extern float g_1054d7e0;
extern float g_1054d7e4;
extern float g_1054d7e8;
extern char g_1054d7ec;
extern char g_1054d7ed;
extern char g_1054d7ee;
extern float g_1054d85c;
extern int g_1054d8c8;
extern int g_1054d8cc;
extern int g_1054d8d0;
extern float g_1054d8d4;
extern float g_1054d8d8;
extern float g_1054d8f8;
extern float g_1054d8fc;
extern float g_1054d900;
extern float g_1054d904;
extern float g_1054d908;
extern int g_1054d90c;
extern int g_1054d914;
extern s_COM_SceneLightFog g_106a5264;
extern int g_106abbd8;
extern HANDLE g_1077774c;

static inline void **FindDefaultSector29()
{
    for (unsigned int i = 1; i < g_1022fc98; i++) {
        s_ED_slot29 *sl = g_1022fc94[i];
        if (sl && sl->m_node && !sl->m_node->m_parent->m_parent && sl->m_node->m_type == 0xd)
            return (void **)sl->m_node->m_80;
    }
    return 0;
}

static inline void **GetSelObjPtr29(unsigned int i)
{
    s_ED_nod29 *nd = g_1022fc9c[i].m_node;
    if (!nd)
        nd = g_1022fc94[g_1022fc9c[i].m_id]->m_node;
    return (void **)nd->m_80;
}

static inline void SetSectorLightColor29(HWND h, int id, int udOff, int slOff, float &cache)
{
    char buf[64];
    GetDlgItemTextA(h, id, buf, 0x3f);
    if (!buf[0]) return;
    BOOL ok;
    unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
    double dv = (double)v;
    if (!ok) return;
    float fv = (float)(dv * (1.0f / 255.0f));
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        void **sec = GetSelObjPtr29(i);
        char *ud = (char *)SPO_GetSectorUserData(*sec);
        *(float *)(ud + udOff) = fv;
        void **defSec = FindDefaultSector29();
        if (*sec == *defSec) {
            char *sl = (char *)COM_REN_GetSceneLighting();
            *(float *)(sl + slOff) = fv;
            COM_REN_SetSceneLighting((s_lig_scene_lighting *)sl);
        }
    }
    cache = fv;
}

static inline void SetSectorLightDir29(HWND h, int id, int udOff, int slOff, float &cache)
{
    char buf[64];
    GetDlgItemTextA(h, id, buf, 0x3f);
    if (!buf[0]) return;
    float fv = (float)atof(buf);
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        void **sec = GetSelObjPtr29(i);
        char *ud = (char *)SPO_GetSectorUserData(*sec);
        *(float *)(ud + udOff) = fv;
        void **defSec = FindDefaultSector29();
        if (*sec == *defSec) {
            char *sl = (char *)COM_REN_GetSceneLighting();
            *(float *)(sl + slOff) = fv;
            COM_REN_SetSceneLighting((s_lig_scene_lighting *)sl);
        }
    }
    cache = fv;
}

static inline void SetSectorFogColor29(HWND h, int id, int udOff, float &cache)
{
    char buf[64];
    GetDlgItemTextA(h, id, buf, 0x3f);
    if (!buf[0]) return;
    BOOL ok;
    unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
    double dv = (double)v;
    if (!ok) return;
    float fv = (float)(dv * (1.0f / 255.0f));
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        void **sec = GetSelObjPtr29(i);
        char *ud = (char *)SPO_GetSectorUserData(*sec);
        *(float *)(ud + udOff) = fv;
    }
    cache = fv;
}

static inline void SetSectorFogFloat29(HWND h, int id, int udOff, float &cache)
{
    char buf[64];
    GetDlgItemTextA(h, id, buf, 0x3f);
    if (!buf[0]) return;
    float fv = (float)atof(buf);
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        void **sec = GetSelObjPtr29(i);
        char *ud = (char *)SPO_GetSectorUserData(*sec);
        *(float *)(ud + udOff) = fv;
    }
    cache = fv;
}

// STUB: GAME 0x1006d910 frame 0x468 vs 0x4a0 and switch range/table split
void ED_PropApply(HWND h, int id)
{
    char buf[64];

    switch (id) {
    case 0x41c:
    case 0x41d:
    case 0x41e:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            double dv = (double)v;
            if (!ok) return;
            float fv = (float)(dv * (1.0f / 255.0f));
            int comp = id - 0x41c;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_lig_color *col = LIG_LIGHT_GetColor((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80);
                if (comp == 0) col->r = fv;
                else if (comp == 1) col->g = fv;
                else col->b = fv;
            }
            if (comp == 0) g_1054d340 = fv;
            else if (comp == 1) g_1054d344 = fv;
            else g_1054d348 = fv;
        }
        break;

    case 0x41f:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                LIG_LIGHT_SetRadius((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80, fv);
            g_1054d34c = fv;
        }
        break;

    case 0x420:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                LIG_LIGHT_SetConstF((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80, fv);
            g_1054d350 = fv;
        }
        break;

    case 0x421:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                LIG_LIGHT_SetLinearF((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80, fv);
            g_1054d354 = fv;
        }
        break;

    case 0x422:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)cos(atof(buf) * 0.0174532924f * 0.5f);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                LIG_LIGHT_SetCosTheta((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80, fv);
            g_1054d358 = fv;
        }
        break;

    case 0x423:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)cos(atof(buf) * 0.0174532924f * 0.5f);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                LIG_LIGHT_SetCosPhi((s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80, fv);
            g_1054d35c = fv;
        }
        break;

    case 0x42e:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (g_1022fc9c[i].m_node)
                    ((c_ED_besProp29 *)g_1022fc9c[i].m_node->m_80)->Prop(7, &fv);
            }
            float res = fv;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(6, &v);
                if (j == 0) res = v.x;
                else if (fabs(res - v.x) > 0.01) { g_1054d900 = 0.0f; return; }
            }
            g_1054d900 = res;
        }
        break;

    case 0x42f:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            double d = atof(buf);
            float v2 = (d < 0.0f) ? 0.0f : (float)(d * d);
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod29 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                nd->m_5c = v2;
            }
            g_1054d85c = (float)atof(buf);
        }
        break;

    case 0x430:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            unsigned int v = (unsigned int)atoi(buf);
            if (v > 100) v = 100;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod29 *nd = g_1022fc9c[i].m_node;
                if (!nd) continue;
                if (nd->m_type == 1)
                    ((c_ED_besProp29 *)nd->m_80)->Prop(0xc, &v);
                else
                    COM_message("c_ED_ent_list::ComSel_SetObjLM_CastIntensity() failed");
            }
            int res = v;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(0xb, &v);
                if (j == 0) res = v;
                else if (res != (int)v) { g_1054d90c = 0; return; }
            }
            g_1054d90c = res;
        }
        break;

    case 0x431:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            double d = atof(buf);
            float fv;
            if (d < g_1054d900) {
                fv = g_1054d900;
                sprintf(buf, "%.2f", (double)fv);
                SetDlgItemTextA(h, id, buf);
            } else {
                fv = (float)d;
            }
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (g_1022fc9c[i].m_node)
                    ((c_ED_besProp29 *)g_1022fc9c[i].m_node->m_80)->Prop(8, &fv);
            }
            float res = fv;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(6, &v);
                if (j == 0) res = v.y;
                else if (fabs(res - v.y) > 0.01) { g_1054d904 = 0.0f; return; }
            }
            g_1054d904 = res;
        }
        break;

    case 0x432:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            double d = atof(buf);
            float fv;
            if (d < g_1054d904) {
                fv = g_1054d904;
                sprintf(buf, "%.2f", (double)fv);
                SetDlgItemTextA(h, id, buf);
            } else {
                fv = (float)d;
            }
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (g_1022fc9c[i].m_node)
                    ((c_ED_besProp29 *)g_1022fc9c[i].m_node->m_80)->Prop(9, &fv);
            }
            float res = fv;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(6, &v);
                if (j == 0) res = v.z;
                else if (fabs(res - v.z) > 0.01) { g_1054d908 = 0.0f; return; }
            }
            g_1054d908 = res;
        }
        break;

    case 0x434:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod29 *nd = g_1022fc9c[i].m_node;
                if (!nd) continue;
                if (nd->m_type == 1)
                    ((c_ED_besProp29 *)nd->m_80)->Prop(0x11, &fv);
                else
                    COM_message("c_ED_ent_list::ComSel_SetObj_DirMult() failed");
            }
            float res = fv;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(0x10, &fv);
                if (j == 0) res = fv;
                else if (res != fv) { g_1054d8f8 = -0.1f; return; }
            }
            g_1054d8f8 = res;
        }
        break;

    case 0x440:
        GetDlgItemTextA(h, id, buf, 0x3f);
        if (!buf[0]) return;
        strcpy(g_1054d33c->m_name, buf);
        SetDlgItemTextA(h, id, g_1054d33c->m_name);
        break;

    case 0x449:
        {
            if (!GetDlgItemTextA(h, 0x449, buf, 0x3f)) return;
            int sid = atoi(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                *(int *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 = sid;
            if (g_1054d8c8 == atoi(buf)) return;
            g_1054d8c8 = atoi(buf);
            s_SNDS_SoundParams sp;
            if (SNDS_GetSoundInfo(g_1054d8c8, &sp) == 1 && sp.m_04 == 1) {
                SNDS_StopAllSounds();
                for (unsigned int j = 0; j < g_1022fca0; j++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[j].m_id]->m_node->m_80 + 0x14) = 0.01f;
                ED_InitCtl(h, 0x44f);
                for (unsigned int k = 0; k < g_1022fca0; k++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[k].m_id]->m_node->m_80 + 0x18) = 0.0f;
                ED_InitCtl(h, 0x452);
                for (unsigned int l = 0; l < g_1022fca0; l++)
                    *(int *)((char *)g_1022fc94[g_1022fc9c[l].m_id]->m_node->m_80 + 0x10) = 2;
                ED_InitCtl(h, 0x42b);
            } else {
                if (!IsDlgButtonChecked(h, 0x42d) || (SNDS_GetSoundInfo(g_106abbd8, &sp) == 1 && sp.m_04 == 1)) {
                    for (unsigned int j = 0; j < g_1022fca0; j++)
                        *(float *)((char *)g_1022fc94[g_1022fc9c[j].m_id]->m_node->m_80 + 0x14) = 5.0f;
                    ED_InitCtl(h, 0x44f);
                    for (unsigned int k = 0; k < g_1022fca0; k++)
                        *(float *)((char *)g_1022fc94[g_1022fc9c[k].m_id]->m_node->m_80 + 0x18) = 10.0f;
                    ED_InitCtl(h, 0x452);
                    for (unsigned int l = 0; l < g_1022fca0; l++)
                        *(int *)((char *)g_1022fc94[g_1022fc9c[l].m_id]->m_node->m_80 + 0x10) = 2;
                    ED_InitCtl(h, 0x42b);
                }
            }
            g_106abbd8 = g_1054d8c8;
        }
        break;

    case 0x44b:
        {
            if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
            int v = atoi(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                *(int *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 4) = v;
            g_1054d8cc = atoi(buf);
        }
        break;

    case 0x44d:
        {
            if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
            int v = atoi(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                *(int *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 8) = v;
            g_1054d8d0 = atoi(buf);
        }
        break;

    case 0x44f:
        {
            if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x14) = fv;
            g_1054d8d4 = (float)atof(buf);
        }
        break;

    case 0x452:
        {
            if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++)
                *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x18) = fv;
            g_1054d8d8 = (float)atof(buf);
        }
        break;

    case 0x45f:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            int v = atoi(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod29 *nd = g_1022fc9c[i].m_node;
                if (!nd) continue;
                if (nd->m_type == 1)
                    ((c_ED_besProp29 *)nd->m_80)->Prop(0x15, &v);
                else
                    COM_message("c_ED_ent_list::ComSel_SetObj_ReflID() failed");
            }
            int res = v;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                ((c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80)->Prop(0x14, &v);
                if (j == 0) res = v;
                else if (res != v) { g_1054d914 = -1; return; }
            }
            g_1054d914 = res;
        }
        break;

    case 0x463:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod29 *nd = g_1022fc9c[i].m_node;
                if (!nd) continue;
                if (nd->m_type == 1)
                    ((c_ED_besProp29 *)nd->m_80)->Prop(0x1f, &fv);
                else
                    COM_message("c_ED_ent_list::ComSel_SetObj_AmbMult() failed");
            }
            float res = fv;
            for (unsigned int j = 0; j < g_1022fca0; j++) {
                if (!g_1022fc9c[j].m_node) continue;
                c_ED_besProp29 *bp = (c_ED_besProp29 *)g_1022fc9c[j].m_node->m_80;
                if (!bp) continue;
                bp->Prop(0x1e, &fv);
                if (j == 0) res = fv;
                else if (res != fv) { g_1054d8fc = -0.1f; return; }
            }
            g_1054d8fc = res;
        }
        break;

    case 0x46e:
        if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
        *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 8) = (float)atof(buf);
        break;

    case 0x473:
        if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
        *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0x18) = (float)atof(buf);
        break;

    case 0x474:
        if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
        *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0x1c) = (float)atof(buf);
        break;

    case 0x477: SetSectorLightColor29(h, id, 0x08, 0x00, g_1054d378); break;
    case 0x479: SetSectorLightColor29(h, id, 0x0c, 0x04, g_1054d37c); break;
    case 0x47b: SetSectorLightColor29(h, id, 0x10, 0x08, g_1054d380); break;
    case 0x47c: SetSectorLightColor29(h, id, 0x24, 0x18, g_1054d388); break;
    case 0x47d: SetSectorLightColor29(h, id, 0x28, 0x1c, g_1054d38c); break;
    case 0x47e: SetSectorLightColor29(h, id, 0x2c, 0x20, g_1054d390); break;
    case 0x47f: SetSectorLightDir29(h, id, 0x20, 0x14, g_1054d39c); break;
    case 0x480: SetSectorLightDir29(h, id, 0x1c, 0x10, g_1054d398); break;
    case 0x481: SetSectorLightDir29(h, id, 0x18, 0x0c, g_1054d394); break;
    case 0x485: SetSectorFogColor29(h, id, 0x34, g_1054d3a4); break;
    case 0x486: SetSectorFogColor29(h, id, 0x38, g_1054d3a8); break;
    case 0x487: SetSectorFogColor29(h, id, 0x3c, g_1054d3ac); break;
    case 0x488: SetSectorFogFloat29(h, id, 0x40, g_1054d3b0); break;
    case 0x489: SetSectorFogFloat29(h, id, 0x44, g_1054d3b4); break;

    case 0x48c:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            g_1054d3b8 = fv;
            *(float *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 = fv;
        }
        break;

    case 0x490:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            if (!ok) return;
            unsigned int b = v & 0xff;
            g_1054d7bc = (float)((double)b * (1.0f / 255.0f));
            g_106a5264.m_color = (g_106a5264.m_color & 0xff00ffff) | (b << 16);
            COM_REN_SetSceneLightFog(&g_106a5264);
            InvalidateRect(GetDlgItem(h, 0x7a7), 0, 0);
        }
        break;

    case 0x491:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            if (!ok) return;
            unsigned int b = v & 0xff;
            g_1054d7c0 = (float)((double)b * (1.0f / 255.0f));
            g_106a5264.m_color = (g_106a5264.m_color & 0xffff00ff) | (b << 8);
            COM_REN_SetSceneLightFog(&g_106a5264);
            InvalidateRect(GetDlgItem(h, 0x7a7), 0, 0);
        }
        break;

    case 0x492:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, 0x492, &ok, TRUE);
            if (!ok) return;
            g_1054d7c4 = (float)((double)v * (1.0f / 255.0f));
            g_106a5264.m_color = (g_106a5264.m_color & 0xffffff00) | (v & 0xff);
            COM_REN_SetSceneLightFog(&g_106a5264);
            InvalidateRect(GetDlgItem(h, 0x7a7), 0, 0);
        }
        break;

    case 0x495:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            if (!ok) return;
            unsigned int b = v & 0xff;
            g_1054d7cc = (float)((double)b * (1.0f / 255.0f));
            unsigned long col = (COM_REN_GetBackgroudFogColor() & 0xff00ffff) | (b << 16);
            COM_REN_SetBackgroudFogColor(col);
            InvalidateRect(GetDlgItem(h, 0x41b), 0, 0);
        }
        break;

    case 0x496:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            if (!ok) return;
            unsigned int b = v & 0xff;
            g_1054d7d0 = (float)((double)b * (1.0f / 255.0f));
            unsigned long col = (COM_REN_GetBackgroudFogColor() & 0xffff00ff) | (b << 8);
            COM_REN_SetBackgroudFogColor(col);
            InvalidateRect(GetDlgItem(h, 0x41b), 0, 0);
        }
        break;

    case 0x497:
        {
            BOOL ok;
            unsigned int v = GetDlgItemInt(h, id, &ok, TRUE);
            if (!ok) return;
            unsigned int b = v & 0xff;
            g_1054d7d4 = (float)((double)b * (1.0f / 255.0f));
            unsigned long col = (COM_REN_GetBackgroudFogColor() & 0xffffff00) | b;
            COM_REN_SetBackgroudFogColor(col);
            InvalidateRect(GetDlgItem(h, 0x41b), 0, 0);
        }
        break;

    case 0x498:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            g_106a5264.m_14 = fv;
            g_1054d7d8 = fv;
            COM_REN_SetSceneLightFog(&g_106a5264);
        }
        break;

    case 0x499:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (!buf[0]) return;
            float fv = (float)atof(buf);
            g_106a5264.m_18 = fv;
            g_1054d7dc = fv;
            COM_REN_SetSceneLightFog(&g_106a5264);
        }
        break;

    case 0x4ac:
        {
            GetDlgItemTextA(h, 0x4ac, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv > 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 4) = fv;
            }
        }
        break;

    case 0x4ad:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            int v = atoi(buf);
            if (v > 0) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(int *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 8) = v;
            }
        }
        break;

    case 0x4b1:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x1c) = fv;
            }
        }
        break;

    case 0x4b4:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                unsigned char v = (unsigned char)atoi(buf);
                g_1054d7ec = v;
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_18 = v;
                    COM_SPO_UpdatePortalDependances(p);
                }
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4b5:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                unsigned char v = (unsigned char)atoi(buf);
                g_1054d7ed = v;
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_19 = v;
                    COM_SPO_UpdatePortalDependances(p);
                }
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4b6:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                unsigned char v = (unsigned char)atoi(buf);
                g_1054d7ee = v;
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_1a = v;
                    COM_SPO_UpdatePortalDependances(p);
                }
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4b8:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                float fv = (float)atof(buf);
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_0c = fv;
                    COM_SPO_UpdatePortalDependances(p);
                }
                g_1054d7e0 = fv;
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4b9:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                float fv = (float)atof(buf);
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_10 = (fv < p->m_0c) ? fv : p->m_0c;
                    COM_SPO_UpdatePortalDependances(p);
                }
                g_1054d7e4 = fv;
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4ba:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            if (buf[0]) {
                float fv = (float)atof(buf);
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_BES_Portal *p = (s_BES_Portal *)g_1022fc9c[i].m_node->m_80;
                    p->m_14 = (fv < p->m_0c) ? fv : p->m_0c;
                    COM_SPO_UpdatePortalDependances(p);
                }
                g_1054d7e8 = fv;
            }
            g_101fc400 = 0;
        }
        break;

    case 0x4c3:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv > 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x14) = fv;
            }
        }
        break;

    case 0x4c5:
        {
            GetDlgItemTextA(h, 0x4c5, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv > 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x18) = fv;
            }
        }
        break;

    case 0x4c7:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x20) = fv;
            }
        }
        break;

    case 0x4d0:
        {
            GetDlgItemTextA(h, id, buf, 0x3f);
            float fv = (float)atof(buf);
            if (fv >= 0.0f) {
                for (unsigned int i = 0; i < g_1022fca0; i++)
                    *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x10) = fv;
            }
        }
        break;

    case 0x522:
        {
            int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            o[1] = SendMessageA(GetDlgItem(h, 0x522), CB_GETCURSEL, 0, 0) + 1;
            o[2] = -1;
            int outC, outD;
            int ok = 0;
            _parsed_buffer_t pb;
            if (COM_IFB_Init(&pb, "dev\\editor\\mp_helpers.ini") == 1) {
                int *o2 = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
                ok = ED_LoadHelper(o2[0] - 1, o2[1] - 1, &pb, &outC, &outD);
                COM_IFB_Release(&pb);
            }
            if (!ok) {
                o[1] = -1;
                SendMessageA(GetDlgItem(h, 0x522), CB_SETCURSEL, (WPARAM)-1, -1);
                outC--;
            }
            if (outC >= 0 && outD >= 0)
                sprintf(buf, "MP helper (%d / %d)", outC, outD);
            else
                sprintf(buf, "MP helper");
            SetDlgItemTextA(h, 0x52a, buf);
        }
        break;

    case 0x523:
        if (g_1022fca0 == 1) {
            int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            int old = o[0];
            int nv = SendMessageA(GetDlgItem(h, 0x523), CB_GETCURSEL, 0, 0) + 1;
            o[0] = nv;
            if (nv != old) {
                o[1] = 1;
                o[2] = -1;
                int ok = 0;
                _parsed_buffer_t pb;
                if (COM_IFB_Init(&pb, "dev\\editor\\mp_helpers.ini") == 1) {
                    int *o2 = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
                    ok = ED_LoadHelper(o2[0] - 1, o2[1] - 1, &pb, 0, 0);
                    COM_IFB_Release(&pb);
                }
                if (!ok) {
                    o[1] = -1;
                    SendMessageA(GetDlgItem(h, 0x522), CB_SETCURSEL, (WPARAM)-1, -1);
                }
                ED_InitCtl(h, 0x523);
            }
        }
        break;

    case 0x524:
        {
            void *p80 = &g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            if (!ED_RespawnPick(p80, GetDlgItem(h, 0x524), GetDlgItem(h, 0x52c))) {
                ED_InitCtl(h, 0x524);
                COM_message("ERROR: recover point count overflow.\nDisgarding changes.");
            }
        }
        break;

    case 0x52f:
        {
            void *p80 = g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            if (!ED_SpecPick(p80, GetDlgItem(h, 0x52f), GetDlgItem(h, 0x530))) {
                ED_InitCtl(h, 0x52f);
                COM_message("ERROR: level camera count overflow.\nDisgarding changes.");
            }
        }
        break;

    case 0x533:
        {
            int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            unsigned int val = GetDlgItemInt(h, 0x533, 0, FALSE);
            o[1] = val;
            unsigned short *ws = WTXT_Get(val);
            if (ws)
                SetDlgItemTextW(h, 0x531, ws);
            else
                SetDlgItemTextA(h, 0x531, g_1021e8fc);
        }
        break;

    case 0x543:
        {
            char bigBuf[1024];
            GetDlgItemTextA(h, 0x543, bigBuf, 0x3ff);
            if (!bigBuf[0]) return;
            char **o = (char **)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            if (o[1]) {
                if (strcmp(bigBuf, o[1]) == 0)
                    return;
                HeapFree(g_1077774c, 0, o[1]);
                o[1] = 0;
            }
            o[1] = (char *)HeapAlloc(g_1077774c, 0, strlen(bigBuf) + 1);
            strcpy(g_1054d3bc, bigBuf);
            strcpy(o[1], bigBuf);
        }
        break;

    case 0x6c5:
        if (!GetDlgItemTextA(h, id, buf, 0x3f)) return;
        *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0xc) = (float)atof(buf);
        break;
    }
}
