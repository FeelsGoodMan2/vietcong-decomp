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
struct _parsed_buffer_t {
    char m_pad[0x150];
};
struct s_COM_sarea;

struct s_ED_nod31 {
    int m_00[2];
    char m_name[64];
    int m_48[4];
    unsigned int m_flags;
    float m_5c;
    int m_60[7];
    int m_type;
    void *m_80;
};

struct s_ED_slot31 {
    int m_00[2];
    s_ED_nod31 *m_node;
};

struct s_ED_sel31 {
    unsigned int m_id;
    s_ED_nod31 *m_node;
};

struct s_ED_secRef31 {
    char *m_nod;
    unsigned int m_cnt;
    s_ED_secRef31 *m_next;
};

class c_ED_besProp31 {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void GetProp(int id, void *out);
};

class c_ED_entList31 {
public:
    int GetAreaFlags(unsigned int *all, unsigned int *diff); // 0x1004ba70
};

#define VSLOT1(n) virtual void V_##n();
#define VSLOT4(n) VSLOT1(n##_0) VSLOT1(n##_1) VSLOT1(n##_2) VSLOT1(n##_3)
#define VSLOT16(n) VSLOT4(n##_0) VSLOT4(n##_1) VSLOT4(n##_2) VSLOT4(n##_3)
#define VSLOT64(n) VSLOT16(n##_0) VSLOT16(n##_1) VSLOT16(n##_2) VSLOT16(n##_3)

class c_GAM_drv31 {
public:
    VSLOT64(a) VSLOT64(b) VSLOT16(c) VSLOT16(d) VSLOT16(e) VSLOT4(f) VSLOT4(g) VSLOT4(h) VSLOT1(i) VSLOT1(j)
    virtual int LightVfn2f8(void *l);
    virtual void V2fc();
    virtual void V300();
    virtual void V304();
    virtual int LightVfn308(void *l);
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) float LIG_LIGHT_GetColorR(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorG(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorB(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetRadius(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetConstF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetLinearF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosTheta(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosPhi(s_lig_light *l);
__declspec(dllimport) unsigned long COM_WP_GetFlags(short id);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) unsigned long COM_REN_GetBackgroudFogColor();
__declspec(dllimport) void *SPO_GetSectorUserData(void *sec);
__declspec(dllimport) s_ED_nod31 *COM_SPO_GetSPOPortalNOD(void *p);
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *pb, char *path);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *pb);
__declspec(dllimport) int COM_IFB_GetError(_parsed_buffer_t *pb, int *line, int *col, char *buf, int maxLen);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *pb);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *pb, int idx, char *buf, int maxLen);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *pb, const char *grp, const char *key, int idx, char *buf, int maxLen);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

s_ED_secRef31 *ED_SecRefs(s_ED_nod31 *n, s_ED_secRef31 *list);                                   // 0x10067f50
void ED_FillGroups(void *cur, _parsed_buffer_t *p, HWND groups, HWND keys);                      // 0x10068880
int ED_LoadHelper(int a, int b, _parsed_buffer_t *p, int *c, int *d);                            // 0x100689c0
int ED_RespawnCount(int id, _parsed_buffer_t *pb, HWND h);                                       // 0x10068e20
int ED_SpecCount(int id, _parsed_buffer_t *pb, HWND h);                                          // 0x10069410

extern char g_1021e8fc[];
extern c_ED_entList31 g_1022fc70;
extern s_ED_slot31 **g_1022fc94;
extern s_ED_sel31 *g_1022fc9c;
extern unsigned int g_1022fca0;
extern char g_102531b4[256];
extern s_ED_nod31 *g_1054d33c;
extern float g_1054d340;
extern float g_1054d344;
extern float g_1054d348;
extern float g_1054d34c;
extern float g_1054d350;
extern float g_1054d354;
extern float g_1054d358;
extern float g_1054d35c;
extern int g_1054d360;
extern int g_1054d364;
extern int g_1054d368;
extern int g_1054d36c;
extern int g_1054d370;
extern int g_1054d374;
extern float g_1054d378;
extern float g_1054d37c;
extern float g_1054d380;
extern int g_1054d384;
extern float g_1054d388;
extern float g_1054d38c;
extern float g_1054d390;
extern float g_1054d394;
extern float g_1054d398;
extern float g_1054d39c;
extern int g_1054d3a0;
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
extern int g_1054d7c8;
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
extern int g_1054d7f0;
extern int g_1054d7f4;
extern float g_1054d7f8;
extern float g_1054d7fc;
extern float g_1054d800;
extern float g_1054d804;
extern float g_1054d808;
extern unsigned int g_1054d80c;
extern float g_1054d810;
extern int g_1054d814;
extern char g_1054d818;
extern char g_1054d819;
extern char g_1054d81a;
extern char g_1054d81c[64];
extern float g_1054d85c;
extern float g_1054d860[32];
extern int g_1054d8b0;
extern int g_1054d8b4;
extern int g_1054d8c4;
extern int g_1054d8c8;
extern int g_1054d8cc;
extern int g_1054d8d0;
extern float g_1054d8d4;
extern float g_1054d8d8;
extern int g_1054d8dc;
extern int g_1054d8e0;
extern int g_1054d8e4;
extern int g_1054d8e8;
extern int g_1054d8ec;
extern int g_1054d8f0;
extern int g_1054d8f4;
extern float g_1054d8f8;
extern float g_1054d8fc;
extern float g_1054d900;
extern float g_1054d904;
extern float g_1054d908;
extern int g_1054d90c;
extern int g_1054d910;
extern int g_1054d914;
extern int g_1054d918;
extern unsigned long g_1054d91c;
extern unsigned int g_1054d920;
extern int g_1054d924;
extern unsigned int g_1054d928;
extern unsigned int g_1054d92c;
extern unsigned int g_1054d930;
extern char g_1054d938[256];
extern int g_1054d978;
extern int g_1054d97c;
extern float g_1054d980;
extern float g_1054d984;
extern float g_1054d988;
extern float g_1054d98c;
extern int g_1054d990;
extern char g_10551708[256];
extern int g_106a2bf8[10];
extern int g_106a5268;
extern float g_106a5278;
extern float g_106a527c;
extern unsigned int g_106a5280;
extern c_GAM_drv31 *g_1077748c;
extern HANDLE g_1077774c;

static inline float ComSelLightF31(float (*fn)(s_lig_light *), float sentinel)
{
    float v = sentinel;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_lig_light *l = (s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80;
        if (v < 0.0f)
            v = fn(l);
        else if (fn(l) != v)
            return sentinel;
    }
    return v;
}

static inline float ComSelSpotF31(float (*fn)(s_lig_light *))
{
    float v = 2.0f;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_lig_light *l = (s_lig_light *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80;
        if (i == 0)
            v = fn(l);
        else if (fn(l) != v)
            return 2.0f;
    }
    return v;
}

static inline int ComSelLightFlag31(int mask)
{
    int v = -1;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        int *l = (int *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80;
        if (v < 0)
            v = l[8] & mask;
        else if ((l[8] & mask) != v)
            return -1;
    }
    return v;
}

static inline unsigned int ComSelBesFlag31(unsigned int mask)
{
    unsigned int v = 2;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_node) {
            COM_message("c_ED_ent_list::ComSel_GetBES_flag() error");
        } else {
            unsigned int f = g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_flags & mask;
            if (v == 2)
                v = f;
            else if (f != v)
                return 2;
        }
    }
    return v;
}

static inline int ComSelSectorColor31(int off, float *outVal)
{
    float v = -1.0f;
    unsigned int i;
    for (i = 0; i < g_1022fca0; i++) {
        s_ED_nod31 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
        void *ud = SPO_GetSectorUserData(*(void **)nd->m_80);
        float cur = *(float *)((char *)ud + off);
        if (v == -1.0f)
            v = cur;
        else if (v != cur)
            break;
    }
    if (i == g_1022fca0) {
        *outVal = v;
        return 1;
    }
    *outVal = -1.0f;
    return 0;
}

static inline int ComSelSectorFloat31(int off, float *outVal)
{
    float v = -1e20f;
    unsigned int i;
    for (i = 0; i < g_1022fca0; i++) {
        s_ED_nod31 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
        void *ud = SPO_GetSectorUserData(*(void **)nd->m_80);
        float cur = *(float *)((char *)ud + off);
        if (v == -1e20f)
            v = cur;
        else if (v != cur)
            break;
    }
    if (i == g_1022fca0) {
        *outVal = v;
        return 1;
    }
    *outVal = -1.0f;
    return 0;
}

static inline int ComSelSectorBool31(int off)
{
    unsigned int i;
    for (i = 0; i < g_1022fca0; i++) {
        s_ED_nod31 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
        void *ud = SPO_GetSectorUserData(*(void **)nd->m_80);
        if (!*(int *)((char *)ud + off))
            break;
    }
    return (i != g_1022fca0) ? 1 : 0;
}

static inline int ComSelIntOff31(int off)
{
    int v = -1;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        int cur = *(int *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + off);
        if (v == -1)
            v = cur;
        else if (v != cur)
            return -1;
    }
    return v;
}

static inline float ComSelFloatTol31(int off)
{
    float v = -0.1f;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        float cur = *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + off);
        if (v < 0.0f)
            v = cur;
        else if ((float)fabs(v - cur) > 0.01f)
            return -0.1f;
    }
    return v;
}

static inline int ComSelAreaFloat31(int off, float *outVal)
{
    float v = -1.0f;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        float cur = *(float *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + off);
        if (v < 0.0f)
            v = cur;
        else if (cur != v)
            return 0;
    }
    *outVal = v;
    return 1;
}

static inline int ComSelSubFloat31(int off, float *outVal)
{
    float v = -1.0f;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        float cur = *(float *)((char *)g_1022fc9c[i].m_node->m_80 + off);
        if (v < 0.0f)
            v = cur;
        else if (cur != v) {
            *outVal = -1.0f;
            return 0;
        }
    }
    *outVal = v;
    return v >= 0.0f;
}

static inline int ComSelSubByte31(int off, char *outVal)
{
    char b = *((char *)g_1022fc9c[0].m_node->m_80 + off);
    for (unsigned int i = 1; i < g_1022fca0; i++) {
        if (*((char *)g_1022fc9c[i].m_node->m_80 + off) != b) {
            *outVal = 0;
            return 0;
        }
    }
    *outVal = b;
    return 1;
}

static inline unsigned long ComSelWpFlags31()
{
    unsigned long wpf;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_node) continue;
        short wid = (short)(int)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80;
        unsigned long fl = COM_WP_GetFlags(wid);
        if (i == 0) wpf = fl;
        else if (wpf != fl) return 0;
    }
    return wpf;
}

// STUB: GAME 0x10069770 frame 0x3e8 vs 0x318 and switch/register allocation
void ED_InitCtl(HWND h, int id)
{
    char buf[128];

    switch (id) {
    case 0x442:
        {
            HWND lb = GetDlgItem(h, 0x442);
            SendMessageA(lb, LB_RESETCONTENT, 0, 0);
            if (g_1054d33c->m_type == 0x12) {
                int *lod = (int *)g_1054d33c->m_80;
                unsigned int cnt = lod[1];
                float *vals = (float *)lod[2];
                for (unsigned int i = 0; i < cnt; i++) {
                    if (vals[i] > 0.0f)
                        sprintf(buf, "%d: %2.2f", i, (double)vals[i]);
                    else
                        sprintf(buf, "%d: infinity", i);
                    SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
                    g_1054d860[i] = vals[i];
                }
            } else {
                int *lod = *(int **)((char *)g_1054d33c->m_80 + 0x18);
                unsigned int cnt = lod[1];
                float *vals = (float *)lod[2];
                for (unsigned int i = 0; i < cnt; i++) {
                    if (vals[i] < 3.4028234663852886e+38f)
                        sprintf(buf, "%d: %2.2f", i, sqrt(vals[i]));
                    else
                        sprintf(buf, "%d: infinity", i);
                    SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
                    g_1054d860[i] = vals[i];
                }
            }
            SendMessageA(lb, LB_SETCURSEL, 0, 0);
        }
        break;

    case 0x419:
        CheckDlgButton(h, 0x419, g_1054d8b0);
        break;

    case 0x440:
        SetDlgItemTextA(h, id, g_1054d33c->m_name);
        strcpy(g_1054d81c, g_1054d33c->m_name);
        break;

    case 0x42f:
        {
            float c2;
            int mixed = 0;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod31 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                if (i == 0) c2 = nd->m_5c;
                else if (c2 != nd->m_5c) { mixed = 1; break; }
            }
            float cd = mixed ? -1.0f : (float)sqrt(c2);
            g_1054d85c = cd;
            if (cd < 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%4.2f", (double)cd);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x41c:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetColorR, -1.0f);
            g_1054d340 = v;
            if (v < 0.0f)
                SetDlgItemTextA(h, id, g_1021e8fc);
            else
                SetDlgItemInt(h, id, (int)(v * 255.0f), TRUE);
        }
        break;

    case 0x41d:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetColorG, -1.0f);
            g_1054d344 = v;
            if (v < 0.0f)
                SetDlgItemTextA(h, id, g_1021e8fc);
            else
                SetDlgItemInt(h, id, (int)(v * 255.0f), TRUE);
        }
        break;

    case 0x41e:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetColorB, -1.0f);
            g_1054d348 = v;
            if (v < 0.0f)
                SetDlgItemTextA(h, id, g_1021e8fc);
            else
                SetDlgItemInt(h, id, (int)(v * 255.0f), TRUE);
        }
        break;

    case 0x41f:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetRadius, -1.0f);
            g_1054d34c = v;
            if (v < 0.0f) {
                SetDlgItemTextA(h, id, g_1021e8fc);
            } else {
                sprintf(buf, "%2.2f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x420:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetConstF, -1e20f);
            g_1054d350 = v;
            if (v == -1e20f) {
                SetDlgItemTextA(h, id, g_1021e8fc);
            } else {
                sprintf(buf, "%2.2f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x421:
        {
            float v = ComSelLightF31(LIG_LIGHT_GetLinearF, -1e20f);
            g_1054d354 = v;
            if (v == -1e20f) {
                SetDlgItemTextA(h, id, g_1021e8fc);
            } else {
                sprintf(buf, "%2.2f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x422:
        {
            float v = ComSelSpotF31(LIG_LIGHT_GetCosTheta);
            g_1054d358 = v;
            if (v < 2.0f) {
                sprintf(buf, "%2.2f", acos(v) * 114.59156036376953);
                SetDlgItemTextA(h, id, buf);
            } else {
                SetDlgItemTextA(h, id, g_1021e8fc);
            }
        }
        break;

    case 0x423:
        {
            float v = ComSelSpotF31(LIG_LIGHT_GetCosPhi);
            g_1054d35c = v;
            if (v < 2.0f) {
                sprintf(buf, "%2.2f", acos(v) * 114.59156036376953);
                SetDlgItemTextA(h, id, buf);
            } else {
                SetDlgItemTextA(h, id, g_1021e8fc);
            }
        }
        break;

    case 0x477:
        if (ComSelSectorColor31(0x08, &g_1054d378))
            SetDlgItemInt(h, id, (int)(g_1054d378 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x479:
        if (ComSelSectorColor31(0x0c, &g_1054d37c))
            SetDlgItemInt(h, id, (int)(g_1054d37c * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x47b:
        if (ComSelSectorColor31(0x10, &g_1054d380))
            SetDlgItemInt(h, id, (int)(g_1054d380 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x47c:
        if (ComSelSectorColor31(0x24, &g_1054d388))
            SetDlgItemInt(h, 0x47c, (int)(g_1054d388 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, 0x47c, g_1021e8fc);
        break;

    case 0x449:
        g_1054d8c8 = ComSelIntOff31(0);
        if (g_1054d8c8 == -1) {
            buf[0] = 0;
            SetDlgItemTextA(h, id, buf);
        } else {
            sprintf(buf, "%d", g_1054d8c8);
            SetDlgItemTextA(h, id, buf);
        }
        break;

    case 0x44b:
        g_1054d8cc = ComSelIntOff31(4);
        if (g_1054d8cc == -1) {
            buf[0] = 0;
            SetDlgItemTextA(h, id, buf);
        } else {
            sprintf(buf, "%d", g_1054d8cc);
            SetDlgItemTextA(h, id, buf);
        }
        break;

    case 0x44d:
        g_1054d8d0 = ComSelIntOff31(8);
        if (g_1054d8d0 == -1) {
            buf[0] = 0;
            SetDlgItemTextA(h, id, buf);
        } else {
            sprintf(buf, "%d", g_1054d8d0);
            SetDlgItemTextA(h, id, buf);
        }
        break;

    case 0x42b:
        {
            int v = ComSelIntOff31(0x10);
            int rb;
            switch (v) {
            case 0: rb = 0x42b; break;
            case 1: rb = 0x42c; break;
            case 2: rb = 0x42d; break;
            }
            g_1054d8c4 = v;
            CheckRadioButton(h, 0x42b, 0x42d, rb);
        }
        break;

    case 0x44f:
        g_1054d8d4 = ComSelFloatTol31(0x14);
        if (g_1054d8d4 < 0.0f) {
            buf[0] = 0;
            SetDlgItemTextA(h, id, buf);
        } else {
            sprintf(buf, "%2.2f", (double)g_1054d8d4);
            SetDlgItemTextA(h, id, buf);
        }
        break;

    case 0x452:
        g_1054d8d8 = ComSelFloatTol31(0x18);
        if (g_1054d8d8 < 0.0f) {
            buf[0] = 0;
            SetDlgItemTextA(h, id, buf);
        } else {
            sprintf(buf, "%2.2f", (double)g_1054d8d8);
            SetDlgItemTextA(h, id, buf);
        }
        break;

    case 0x424:
        g_1054d8dc = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 1) & 1;
        CheckDlgButton(h, id, g_1054d8dc);
        break;

    case 0x45b:
        g_1054d8e0 = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 8) & 1;
        CheckDlgButton(h, id, g_1054d8e0);
        break;

    case 0x425:
        g_1054d8e4 = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 2) & 1;
        CheckDlgButton(h, id, g_1054d8e4);
        break;

    case 0x466:
        g_1054d8e8 = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 7) & 1;
        CheckDlgButton(h, id, g_1054d8e8);
        break;

    case 0x470:
        g_1054d8ec = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 10) & 1;
        CheckDlgButton(h, id, g_1054d8ec);
        break;

    case 0x428:
        g_1054d8f0 = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 3) & 1;
        CheckDlgButton(h, id, g_1054d8f0);
        break;

    case 0x467:
        g_1054d8f4 = (*(unsigned int *)((char *)g_1054d33c->m_80 + 4) >> 9) & 1;
        CheckDlgButton(h, id, g_1054d8f4);
        break;

    case 0x434:
        {
            float v;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                float val;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(0x10, &val);
                if (i == 0) v = val;
                else if (v != val) { v = -0.1f; break; }
            }
            g_1054d8f8 = v;
            if (v < 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%d", (int)(v + 0.5f));
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x463:
        {
            float v;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                c_ED_besProp31 *bp = (c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80;
                if (!bp) continue;
                float val;
                bp->GetProp(0x1e, &val);
                if (i == 0) v = val;
                else if (v != val) { v = -0.1f; break; }
            }
            g_1054d8fc = v;
            if (v < 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%d", (int)(v + 0.5f));
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x45e:
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                int val;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(0x12, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = -1; break; }
            }
            g_1054d910 = iv;
            HWND cb = GetDlgItem(h, id);
            if (SendMessageA(cb, CB_GETCOUNT, 0, 0) != 4) {
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Disabled");
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Level");
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Bottom");
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Reflection");
            }
            SendMessageA(cb, CB_SETCURSEL, g_1054d910, 0);
        }
        break;

    case 0x461:
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                int val;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(0x16, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = -1; break; }
            }
            g_1054d918 = iv;
            HWND cb = GetDlgItem(h, id);
            if (SendMessageA(cb, CB_GETCOUNT, 0, 0) != 3) {
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"None");
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Particled");
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"Boxed");
            }
            SendMessageA(cb, CB_SETCURSEL, g_1054d918, 0);
        }
        break;

    case 0x45f:
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                int val;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(0x14, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = -1; break; }
            }
            g_1054d914 = iv;
            if (iv == -1)
                SetDlgItemTextA(h, id, g_1021e8fc);
            else
                SetDlgItemInt(h, id, iv, FALSE);
        }
        break;

    case 0x42e:
        {
            float v;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                c_Vector3 vec;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(6, &vec);
                if (i == 0) v = vec.x;
                else if (fabs(v - vec.x) > 0.01) { v = 0.0f; break; }
            }
            g_1054d900 = v;
            if (v == 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%2.3f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x431:
        {
            float v;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                c_Vector3 vec;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(6, &vec);
                if (i == 0) v = vec.y;
                else if (fabs(v - vec.y) > 0.01) { v = 0.0f; break; }
            }
            g_1054d904 = v;
            if (v == 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%2.3f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x432:
        {
            float v;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                c_Vector3 vec;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(6, &vec);
                if (i == 0) v = vec.z;
                else if (fabs(v - vec.z) > 0.01) { v = 0.0f; break; }
            }
            g_1054d908 = v;
            if (v == 0.0f) {
                buf[0] = 0;
                SetDlgItemTextA(h, id, buf);
            } else {
                sprintf(buf, "%2.3f", (double)v);
                SetDlgItemTextA(h, id, buf);
            }
        }
        break;

    case 0x430:
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_node) continue;
                int val;
                ((c_ED_besProp31 *)g_1022fc9c[i].m_node->m_80)->GetProp(0xb, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = 0; break; }
            }
            g_1054d90c = iv;
            if (iv == 0)
                SetDlgItemTextA(h, id, g_1021e8fc);
            else
                SetDlgItemInt(h, id, iv, FALSE);
        }
        break;

    case 0x426:
        g_1054d360 = ComSelLightFlag31(0x10);
        CheckDlgButton(h, id, g_1054d360 < 0 ? 0 : g_1054d360);
        break;

    case 0x427:
        g_1054d364 = ComSelLightFlag31(0x20);
        CheckDlgButton(h, id, g_1054d364 < 0 ? 0 : g_1054d364);
        break;

    case 0x465:
        g_1054d368 = ComSelLightFlag31(0x40);
        CheckDlgButton(h, id, g_1054d368 < 0 ? 0 : g_1054d368);
        break;

    case 0x429:
        g_1054d91c = ComSelWpFlags31();
        CheckDlgButton(h, id, g_1054d91c & 1);
        break;

    case 0x462:
        g_1054d91c = ComSelWpFlags31();
        CheckDlgButton(h, id, g_1054d91c & 2);
        break;

    case 0x42a:
        g_1054d920 = ComSelBesFlag31(0x200);
        CheckDlgButton(h, id, g_1054d920);
        break;

    case 0x471:
        g_1054d924 = (ComSelBesFlag31(0x8000000) != 0);
        CheckDlgButton(h, id, g_1054d924);
        break;

    case 0x433:
        g_1054d928 = ComSelBesFlag31(0x400);
        CheckDlgButton(h, id, g_1054d928);
        break;

    case 0x46f:
        g_1054d92c = ComSelBesFlag31(0x800);
        CheckDlgButton(h, id, g_1054d92c);
        break;

    case 0x476:
        g_1054d930 = ComSelBesFlag31(0x100000);
        CheckDlgButton(h, id, g_1054d930);
        break;

    case 0x40e:
        strcpy(g_1054d938, (char *)g_1054d33c->m_80 + 4);
        sprintf(buf, "Script: %s", g_1054d938);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x469:
        {
            unsigned long sa = g_1022fca0 ? ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[4] : 0;
            g_1054d978 = sa;
            SetDlgItemTextA(h, id, (char *)COM_SAREA_Get(sa) + 4);
        }
        break;

    case 0x46b:
        {
            unsigned long sa = g_1022fca0 ? ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[5] : 0;
            g_1054d97c = sa;
            SetDlgItemTextA(h, id, (char *)COM_SAREA_Get(sa) + 4);
        }
        break;

    case 0x46e:
        g_1054d980 = *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 8);
        sprintf(buf, "%2.2f", (double)g_1054d980);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x473:
        g_1054d988 = *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0x18);
        sprintf(buf, "%2.2f", (double)g_1054d988);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x474:
        g_1054d98c = *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0x1c);
        sprintf(buf, "%2.2f", (double)g_1054d98c);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x475:
        g_1054d990 = ((int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[1];
        CheckDlgButton(h, id, g_1054d990 & 1);
        break;

    case 0x48c:
        g_1054d3b8 = *(float *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
        sprintf(buf, "%2.2f", (double)g_1054d3b8);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x47d:
        if (ComSelSectorColor31(0x28, &g_1054d38c))
            SetDlgItemInt(h, id, (int)(g_1054d38c * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x47e:
        if (ComSelSectorColor31(0x2c, &g_1054d390))
            SetDlgItemInt(h, id, (int)(g_1054d390 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x481:
        if (ComSelSectorFloat31(0x18, &g_1054d394)) {
            sprintf(buf, "%.2f", (double)g_1054d394);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x480:
        if (ComSelSectorFloat31(0x1c, &g_1054d398)) {
            sprintf(buf, "%.2f", (double)g_1054d398);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x47f:
        if (ComSelSectorFloat31(0x20, &g_1054d39c)) {
            sprintf(buf, "%.2f", (double)g_1054d39c);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x485:
        if (ComSelSectorColor31(0x34, &g_1054d3a4))
            SetDlgItemInt(h, id, (int)(g_1054d3a4 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x486:
        if (ComSelSectorColor31(0x38, &g_1054d3a8))
            SetDlgItemInt(h, id, (int)(g_1054d3a8 * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x487:
        if (ComSelSectorColor31(0x3c, &g_1054d3ac))
            SetDlgItemInt(h, id, (int)(g_1054d3ac * 255.0f), TRUE);
        else
            SetDlgItemTextA(h, id, g_1021e8fc);
        break;

    case 0x488:
        if (ComSelSectorFloat31(0x40, &g_1054d3b0)) {
            sprintf(buf, "%.2f", (double)g_1054d3b0);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x489:
        if (ComSelSectorFloat31(0x44, &g_1054d3b4)) {
            sprintf(buf, "%.2f", (double)g_1054d3b4);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x490:
        g_1054d7bc = (float)((g_106a5280 >> 16) & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7bc * 255.0f), TRUE);
        break;

    case 0x491:
        g_1054d7c0 = (float)((g_106a5280 >> 8) & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7c0 * 255.0f), TRUE);
        break;

    case 0x492:
        g_1054d7c4 = (float)(g_106a5280 & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7c4 * 255.0f), TRUE);
        break;

    case 0x495:
        g_1054d7cc = (float)((COM_REN_GetBackgroudFogColor() >> 16) & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7cc * 255.0f), TRUE);
        break;

    case 0x496:
        g_1054d7d0 = (float)((COM_REN_GetBackgroudFogColor() >> 8) & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7d0 * 255.0f), TRUE);
        break;

    case 0x497:
        g_1054d7d4 = (float)(COM_REN_GetBackgroudFogColor() & 0xff) * (1.0f / 255.0f);
        SetDlgItemInt(h, id, (int)(g_1054d7d4 * 255.0f), TRUE);
        break;

    case 0x498:
        g_1054d7d8 = g_106a5278;
        sprintf(buf, "%.2f", (double)g_1054d7d8);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x499:
        g_1054d7dc = g_106a527c;
        sprintf(buf, "%.2f", (double)g_1054d7dc);
        SetDlgItemTextA(h, id, buf);
        break;

    case 0x4c0:
        {
            SendDlgItemMessageA(h, 0x4c0, LB_RESETCONTENT, 0, 0);
            if (g_1022fca0) {
                s_ED_secRef31 *list = 0;
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    if (g_1022fc9c[i].m_node)
                        list = ED_SecRefs(g_1022fc9c[i].m_node, list);
                    else if (g_1022fc9c[i].m_id)
                        list = ED_SecRefs(g_1022fc94[g_1022fc9c[i].m_id]->m_node, list);
                }
                if (list) {
                    for (s_ED_secRef31 *p = list; p; p = p->m_next) {
                        const char *str;
                        if (p->m_cnt == g_1022fca0) {
                            str = p->m_nod + 8;
                        } else {
                            sprintf(buf, "*%s*", p->m_nod + 8);
                            str = buf;
                        }
                        SendDlgItemMessageA(h, 0x4c0, LB_ADDSTRING, 0, (LPARAM)str);
                    }
                    while (list) {
                        s_ED_secRef31 *cur = list;
                        list = list->m_next;
                        if (cur)
                            HeapFree(g_1077774c, 0, cur);
                    }
                }
            }
        }
        break;

    case 0x4ab:
        {
            SendDlgItemMessageA(h, 0x4ab, LB_RESETCONTENT, 0, 0);
            unsigned int diff;
            if (g_1022fc70.GetAreaFlags(&g_1054d80c, &diff)) {
                if (g_1054d80c & 0x001) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Butterfly");
                if (g_1054d80c & 0x002) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Dragonfly");
                if (g_1054d80c & 0x004) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Wasp");
                if (g_1054d80c & 0x008) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Fly");
                if (g_1054d80c & 0x010) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Frog");
                if (g_1054d80c & 0x020) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Parrot");
                if (g_1054d80c & 0x040) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Dove");
                if (g_1054d80c & 0x080) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Rat");
                if (g_1054d80c & 0x100) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Duck");
                if (g_1054d80c & 0x200) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Hen");
                if (g_1054d80c & 0x400) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"Buffalo");

                if (diff & 0x001) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Butterfly*");
                if (diff & 0x002) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Dragonfly*");
                if (diff & 0x004) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Wasp*");
                if (diff & 0x008) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Fly*");
                if (diff & 0x010) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Frog*");
                if (diff & 0x020) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Parrot*");
                if (diff & 0x040) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Dove*");
                if (diff & 0x080) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Rat*");
                if (diff & 0x100) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Duck*");
                if (diff & 0x200) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Hen*");
                if (diff & 0x400) SendDlgItemMessageA(h, 0x4ab, LB_ADDSTRING, 0, (LPARAM)"*Buffalo*");

                unsigned int af = g_1054d80c;
                unsigned int mask = 0xffffffff;
                if (af & 0x001) mask &= 0xffffff8e;
                if (af & 0x002) mask &= 0xffffff0e;
                if (af & 0x004) mask &= 0xffffff0e;
                if (af & 0x008) mask &= 0xffffff0e;
                if (af & 0x010) mask &= 0xffffffd0;
                if (af & 0x020) mask &= 0xfffffcd8;
                if (af & 0x040) mask &= 0xfffffcd8;
                if (af & 0x080) mask &= 0xffffffd0;
                if (af & 0x100) mask &= 0xffffffd0;
                if (af & 0x200) mask &= 0xffffffd0;
                if (af & 0x400) mask &= 0xffffffd0;
                unsigned int en = ~mask;
                EnableWindow(GetDlgItem(h, 0x4ac), (en >> 0) & 1);
                EnableWindow(GetDlgItem(h, 0x4ad), (en >> 5) & 1);
                EnableWindow(GetDlgItem(h, 0x235a), (en >> 6) & 1);
                EnableWindow(GetDlgItem(h, 0x4b0), (en >> 7) & 1);
                EnableWindow(GetDlgItem(h, 0x4d0), (en >> 4) & 1);
                EnableWindow(GetDlgItem(h, 0x4c3), (en >> 1) & 1);
                EnableWindow(GetDlgItem(h, 0x4c5), (en >> 2) & 1);
                EnableWindow(GetDlgItem(h, 0x4b1), (en >> 3) & 1);
                EnableWindow(GetDlgItem(h, 0x4c7), (en >> 8) & 1);
                EnableWindow(GetDlgItem(h, 0x4cf), (en >> 9) & 1);
            }
        }
        break;

    case 0x4ac:
        if (ComSelAreaFloat31(0x04, &g_1054d810)) {
            sprintf(buf, "%f", (double)g_1054d810);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4ad:
        {
            int v = -1;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                int cur = *(int *)((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 8);
                if (v < 0) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) {
                g_1054d814 = v;
                sprintf(buf, "%d", v);
                SetDlgItemTextA(h, id, buf);
            } else {
                SetDlgItemTextA(h, id, g_1021e8fc);
            }
        }
        break;

    case 0x4b0:
        {
            char b;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                char cur = *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0xc);
                if (i == 0) b = cur;
                else if (cur != b) { same = 0; break; }
            }
            if (same) {
                g_1054d819 = b;
                CheckDlgButton(h, id, (unsigned char)b);
            } else {
                CheckDlgButton(h, id, 0);
            }
        }
        break;

    case 0x4d0:
        if (ComSelAreaFloat31(0x10, &g_1054d7f8)) {
            sprintf(buf, "%f", (double)g_1054d7f8);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4c3:
        if (ComSelAreaFloat31(0x14, &g_1054d7fc)) {
            sprintf(buf, "%f", (double)g_1054d7fc);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4c5:
        if (ComSelAreaFloat31(0x18, &g_1054d800)) {
            sprintf(buf, "%f", (double)g_1054d800);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b1:
        if (ComSelAreaFloat31(0x1c, &g_1054d804)) {
            sprintf(buf, "%f", (double)g_1054d804);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4c7:
        if (ComSelAreaFloat31(0x20, &g_1054d808)) {
            sprintf(buf, "%f", (double)g_1054d808);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4cf:
        {
            char b;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                char cur = *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0x24);
                if (i == 0) b = cur;
                else if (cur != b) { same = 0; break; }
            }
            if (same) {
                g_1054d81a = b;
                CheckDlgButton(h, id, (unsigned char)b);
            } else {
                CheckDlgButton(h, id, 0);
            }
        }
        break;

    case 0x4be:
        {
            int b = (~(*(int *)((char *)g_1022fc9c[0].m_node->m_80 + 0x1c))) & 1;
            int same = 1;
            for (unsigned int i = 1; i < g_1022fca0; i++) {
                if (((~(*(int *)((char *)g_1022fc9c[i].m_node->m_80 + 0x1c))) & 1) != b) {
                    same = 0;
                    break;
                }
            }
            if (same) {
                g_1054d7f0 = b;
                CheckDlgButton(h, id, g_1054d7f0);
            } else {
                g_1054d7f0 = 0;
                CheckDlgButton(h, id, 0);
            }
        }
        break;

    case 0x4b8:
        if (ComSelSubFloat31(0x0c, &g_1054d7e0)) {
            sprintf(buf, "%2.2f", (double)g_1054d7e0);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b9:
        if (ComSelSubFloat31(0x10, &g_1054d7e4)) {
            sprintf(buf, "%2.2f", (double)g_1054d7e4);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4ba:
        if (ComSelSubFloat31(0x14, &g_1054d7e8)) {
            sprintf(buf, "%2.2f", (double)g_1054d7e8);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b4:
        if (ComSelSubByte31(0x18, &g_1054d7ec)) {
            sprintf(buf, "%d", (unsigned char)g_1054d7ec);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b5:
        if (ComSelSubByte31(0x19, &g_1054d7ed)) {
            sprintf(buf, "%d", (unsigned char)g_1054d7ed);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b6:
        if (ComSelSubByte31(0x1a, &g_1054d7ee)) {
            sprintf(buf, "%d", (unsigned char)g_1054d7ee);
            SetDlgItemTextA(h, id, buf);
        } else {
            SetDlgItemTextA(h, id, g_1021e8fc);
        }
        break;

    case 0x4b3:
        if (g_1022fca0 == 1) {
            sprintf(g_102531b4, "Portal - %s", g_1054d33c->m_name);
            SetDlgItemTextA(h, id, g_102531b4);
        } else {
            SetDlgItemTextA(h, id, "Portal - multiselection");
        }
        break;

    case 0x4c9:
        if (g_1022fca0 == 1) {
            void **d = ((void ***)g_1054d33c->m_80)[1];
            if (d)
                sprintf(g_10551708, "Portal - %s", COM_SPO_GetSPOPortalNOD(*d)->m_name);
            else
                sprintf(g_10551708, "Portal - no doubler found", g_1054d33c->m_name);
            SetDlgItemTextA(h, id, g_10551708);
        } else {
            SetDlgItemTextA(h, id, "Portal - multiselection");
        }
        break;

    case 0x523:
        if (g_1022fca0 == 1) {
            _parsed_buffer_t pb;
            if (COM_IFB_Init(&pb, "dev\\editor\\mp_helpers.ini") == 1) {
                int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
                ED_FillGroups(o, &pb, GetDlgItem(h, 0x523), GetDlgItem(h, 0x522));
                int a, b;
                ED_LoadHelper(o[0] - 1, o[1] - 1, &pb, &a, &b);
                if (a >= 0 && b >= 0)
                    sprintf(buf, "MP helper (%d / %d)", a, b);
                else
                    sprintf(buf, "MP helper");
                SetDlgItemTextA(h, 0x52a, buf);
                COM_IFB_Release(&pb);
            }
        }
        break;

    case 0x533:
        {
            int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            SetDlgItemInt(h, 0x533, o[1], FALSE);
            unsigned short *ws = WTXT_Get(o[1]);
            if (ws)
                SetDlgItemTextW(h, 0x531, ws);
            else
                SetDlgItemTextA(h, 0x531, g_1021e8fc);
        }
        break;

    case 0x52f:
        {
            _parsed_buffer_t pb;
            if (!COM_IFB_Init(&pb, "dev\\editor\\spec_camera.ini")) {
                int line, col;
                COM_IFB_GetError(&pb, &line, &col, buf, 0x7f);
                COM_message("ERROR('%s') - [%d][%d]: %s\n", "dev\\editor\\spec_camera.ini", line, col, buf);
            }
            int *o = (int *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            HWND cb = GetDlgItem(h, 0x52f);
            int curId = o[0];
            char selName[128];
            selName[0] = 0;
            SendMessageA(cb, CB_RESETCONTENT, 0, 0);
            int nGrp = COM_IFB_GetNumGroups(&pb);
            int broken = 0;
            for (int i = 0; i < nGrp; i++) {
                char grp[128];
                char val[52];
                COM_IFB_GetNthGroup(&pb, i, grp, 0x7f);
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)grp);
                if (!COM_IFB_GetGroupKeyNthParam(&pb, grp, "char", 0, val, 0x31)) {
                    broken = 1;
                    break;
                }
                if (curId == (int)val[0])
                    strcpy(selName, grp);
            }
            if (!broken)
                SendMessageA(cb, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)selName);
            ED_SpecCount(o[0], &pb, GetDlgItem(h, 0x530));
            COM_IFB_Release(&pb);
        }
        break;

    case 0x524:
        {
            _parsed_buffer_t pb;
            if (!COM_IFB_Init(&pb, "dev\\editor\\respawn_points.ini")) {
                int line, col;
                COM_IFB_GetError(&pb, &line, &col, buf, 0x7f);
                COM_message("ERROR('Ini\\recovery_point.ini') - [%d][%d]: %s\n", line, col, buf);
            }
            int curId = (int)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80;
            HWND cb = GetDlgItem(h, 0x524);
            char selName[128];
            selName[0] = 0;
            SendMessageA(cb, CB_RESETCONTENT, 0, 0);
            int nGrp = COM_IFB_GetNumGroups(&pb);
            int broken = 0;
            for (int i = 0; i < nGrp; i++) {
                char grp[128];
                char val[52];
                COM_IFB_GetNthGroup(&pb, i, grp, 0x7f);
                SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)grp);
                if (!COM_IFB_GetGroupKeyNthParam(&pb, grp, "ID", 0, val, 0x31)) {
                    broken = 1;
                    break;
                }
                if (curId == atoi(val))
                    strcpy(selName, grp);
            }
            if (!broken)
                SendMessageA(cb, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)selName);
            ED_RespawnCount(curId, &pb, GetDlgItem(h, 0x52c));
            COM_IFB_Release(&pb);
        }
        break;

    case 0x543:
        {
            char *s = ((char **)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80)[1];
            if (s)
                strcpy(g_1054d3bc, s);
            else
                g_1054d3bc[0] = 0;
            SetDlgItemTextA(h, 0x543, g_1054d3bc);
        }
        break;

    case 0x162e:
        {
            s_ED_nod31 *nd = 0;
            if (g_1022fca0)
                nd = g_1022fc9c[0].m_node ? g_1022fc9c[0].m_node : g_1022fc94[g_1022fc9c[0].m_id]->m_node;
            if (g_1054d33c->m_type == 0x12)
                g_1054d8b4 = ((int *)nd->m_80)[4];
            else
                g_1054d8b4 = (*(int **)((char *)nd->m_80 + 0x18))[0] & 1;
            CheckDlgButton(h, 0x162e, g_1054d8b4);
        }
        break;

    case 0x6c5:
        g_1054d984 = *(float *)((char *)g_1022fc94[g_1022fc9c[0].m_id]->m_node->m_80 + 0xc);
        sprintf(buf, "%2.2f", (double)g_1054d984);
        SetDlgItemTextA(h, 0x6c5, buf);
        break;

    case 0x5e5:
        {
            int b = ((~(*(int *)((char *)g_1022fc9c[0].m_node->m_80 + 0x1c))) >> 1) & 1;
            int same = 1;
            for (unsigned int i = 1; i < g_1022fca0; i++) {
                if ((((~(*(int *)((char *)g_1022fc9c[i].m_node->m_80 + 0x1c))) >> 1) & 1) != b) {
                    same = 0;
                    break;
                }
            }
            if (same) {
                g_1054d7f4 = b;
                CheckDlgButton(h, 0x5e5, g_1054d7f4);
            } else {
                g_1054d7f4 = 0;
                CheckDlgButton(h, 0x5e5, 0);
            }
        }
        break;

    case 0x1f72:
        {
            int v;
            for (unsigned int i = 0; i < g_1022fca0; i++)
                v = g_1077748c->LightVfn2f8(g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80);
            g_1054d36c = v;
            CheckDlgButton(h, 0x1f72, g_1054d36c);
        }
        break;

    case 0x1f73:
        {
            int v;
            for (unsigned int i = 0; i < g_1022fca0; i++)
                v = g_1077748c->LightVfn308(g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80);
            g_1054d370 = v;
            CheckDlgButton(h, id, g_1054d370);
        }
        break;

    case 0x1f74:
        g_1054d374 = ComSelSectorBool31(0x04);
        CheckDlgButton(h, id, !g_1054d374);
        break;

    case 0x1f75:
        g_1054d384 = ComSelSectorBool31(0x14);
        CheckDlgButton(h, id, !g_1054d384);
        break;

    case 0x1f76:
        g_1054d3a0 = ComSelSectorBool31(0x30);
        CheckDlgButton(h, id, !g_1054d3a0);
        break;

    case 0x1f78:
        g_1054d7c8 = g_106a5268;
        CheckDlgButton(h, id, g_1054d7c8);
        break;

    case 0x235a:
        {
            char b;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                char cur = *((char *)g_1022fc94[g_1022fc9c[i].m_id]->m_node->m_80 + 0xd);
                if (i == 0) b = cur;
                else if (cur != b) { same = 0; break; }
            }
            if (same) {
                g_1054d818 = b;
                CheckDlgButton(h, 0x235a, (unsigned char)b);
            } else {
                CheckDlgButton(h, 0x235a, 0);
            }
        }
        break;
    }

    unsigned int ri;
    for (ri = 0; ri < g_1022fca0; ri++) {
        s_ED_slot31 *sl = g_1022fc94[g_1022fc9c[ri].m_id];
        if (!sl || !sl->m_node)
            continue;
        unsigned int rights;
        switch (sl->m_node->m_type) {
        case 0:
        case 1:
        case 7:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x11:
        case 0x102:
            rights = 1;
            break;
        case 6:
            rights = 0xb;
            break;
        case 8:
            rights = 5;
            break;
        case 9:
        case 0x13:
        case 0x101:
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x106:
            rights = 0xa;
            break;
        case 0xa:
            rights = 4;
            break;
        case 0x10:
            rights = 8;
            break;
        default:
            LG(1, "ED_GetNodeTypeRights() - unknown node type: %d", sl->m_node->m_type);
            rights = 0;
            break;
        }
        if ((rights & 1) && g_106a2bf8[0]) continue;
        if ((rights & 2) && g_106a2bf8[1]) continue;
        if ((rights & 4) && g_106a2bf8[2]) continue;
        if ((rights & 8) && g_106a2bf8[3]) continue;
        break;
    }
    if (ri < g_1022fca0)
        EnableWindow(GetDlgItem(h, id), FALSE);
}
