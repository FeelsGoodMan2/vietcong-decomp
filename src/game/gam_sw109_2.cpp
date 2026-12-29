#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
};
struct INP_Mouse {
    int _00[3];
    float m_0c;
    float m_10;
    int _14[11];
    int m_40;
    int m_44;
    int _48[28];
    int m_b8;
};

__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) int INP_GetKey(unsigned long key);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void *INI_read_file(const char *file, char *sect, char *fmt, unsigned long *count, int flags);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) int COM_question(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_fpu_set();

#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();

class c_GAM_drv7 {
public:
    VD(0) VD(1)
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();                                              // +0x60
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCamPos();                                     // +0x70
    virtual void V29();
    VD(3) VD(4)
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    VD(6)
    virtual void V70();
    virtual void SetMode(int m);                                        // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    VD(8) VD(9)
    virtual void V100();
    virtual void V101();
    virtual int LoadTex(char *name, int fmt);                           // +0x198
    virtual void FreeTex(int tex);                                      // +0x19c
};
class c_GAM_drvDraw {
public:
    VD(0) VD(1) VD(2) VD(3) VD(4)
    virtual void Draw(void *verts, int prims, int fvf, int type, int tex, int a, int b, int c);    // +0xc8
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;

// ---- logo screens -------------------------------------------------------
struct GAM_LGS_init_info { float m_0, m_4, m_8, m_c; };
struct s_GAM_lgsTex { char *m_name; int m_tex; };
struct s_GAM_lgs {
    int m_tex;
    float m_w, m_h;
    float m_t0;
    float m_x0, m_y0;
    float m_a0;
    float m_t1;
    float m_x1, m_y1;
    float m_a1;
    float m_t2;
    float m_t3;
    float m_x2, m_y2;
    float m_a2;
    float m_k1, m_k2, m_k3;
};
extern s_GAM_lgsTex g_10209c78[5];
extern s_GAM_lgs g_10209ca0[8];
extern float g_10777494;
extern int g_10777498;
extern float g_1077749c;
extern float g_107774a0, g_107774a4, g_107774a8, g_107774ac, g_107774b0;

struct s_GAM_lgsVert {
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};

// FUNCTION: GAME 0x10128450
int GAM_LGS_Init(GAM_LGS_init_info *info)
{
    if (!info)
        return -1;
    g_10777494 = 0.0f;
    int i;
    for (i = 0; i < 5; i++) {
        g_10209c78[i].m_tex = g_1077748c->LoadTex(g_10209c78[i].m_name, 0);
        if (!g_10209c78[i].m_tex) {
            for (i--; i >= 0; i--) {
                g_1077748c->FreeTex(g_10209c78[i].m_tex);
                g_10209c78[i].m_tex = 0;
            }
            return -2;
        }
    }
    for (i = 0; i < 8; i++) {
        s_GAM_lgs *e = &g_10209ca0[i];
        float *k1 = &e->m_k1;
        *k1 = (e->m_a2 - e->m_a0) * 0.5f - (e->m_a1 - e->m_a0);
        float *k2 = &e->m_k2;
        *k2 = (e->m_a1 - e->m_a0) * 2.0f - (e->m_a2 - e->m_a0) * 0.5f;
        e->m_k3 = e->m_a0;
    }
    g_107774a8 = info->m_0;
    g_107774a4 = info->m_4;
    g_107774a0 = info->m_8;
    g_107774ac = info->m_c;
    g_10777498 = 0;
    return 0;
}

// FUNCTION: GAME 0x10128610
int GAM_LGS_Render()
{
    g_1077748c->SetMode(1);
    for (int i = 0; i < 8; i++) {
        s_GAM_lgs *e = &g_10209ca0[i];
        float x, y, a, u;
        if (g_10777494 < e->m_t0)
            continue;
        if (g_10777494 > e->m_t3)
            continue;
        if (!(g_10777494 > e->m_t1)) {
            u = !(e->m_t1 > e->m_t0) ? 1.0f : (g_10777494 - e->m_t0) / (e->m_t1 - e->m_t0);
            x = (e->m_x1 - e->m_x0) * u + e->m_x0;
            y = (e->m_y1 - e->m_y0) * u + e->m_y0;
            a = (u * e->m_k1 + e->m_k2) * u + e->m_k3;
        } else if (!(g_10777494 > e->m_t2)) {
            x = e->m_x1;
            y = e->m_y1;
            a = e->m_a1;
        } else {
            u = !(e->m_t3 > e->m_t2) ? 1.0f : (g_10777494 - e->m_t2) / (e->m_t3 - e->m_t2);
            x = (e->m_x2 - e->m_x1) * u + e->m_x1;
            y = (e->m_y2 - e->m_y1) * u + e->m_y1;
            u += 1.0f;
            a = (u * e->m_k1 + e->m_k2) * u + e->m_k3;
        }
        if (a < 0.0f)
            a = 0.0f;
        else if (a > 1.0f)
            a = 1.0f;
        if (g_10777498 == 1)
            a *= 1.0f - g_107774b0 / g_1077749c;
        float cx = g_107774a0 * e->m_w + g_107774a8;
        float cy = g_107774ac * e->m_h + g_107774a4;
        x = g_107774a0 * x * 0.5f;
        y = g_107774ac * y * 0.5f;
        unsigned int col = ((int)(a * 255.0f) << 24) | 0xffffff;
        s_GAM_lgsVert v[4];
        v[0].x = cx - x;
        v[0].y = cy - y;
        v[0].z = 0.0f;
        v[0].rhw = 1.0f;
        v[0].u = 0.0f;
        v[0].v = 0.0f;
        v[0].color = col;
        v[1].x = cx - x;
        v[1].y = cy + y;
        v[1].z = 0.0f;
        v[1].rhw = 1.0f;
        v[1].u = 0.0f;
        v[1].v = 1.0f;
        v[1].color = col;
        v[2].x = cx + x;
        v[2].y = cy + y;
        v[2].z = 0.0f;
        v[2].rhw = 1.0f;
        v[2].u = 1.0f;
        v[2].v = 1.0f;
        v[2].color = col;
        v[3].x = cx + x;
        v[3].y = cy - y;
        v[3].z = 0.0f;
        v[3].rhw = 1.0f;
        v[3].u = 1.0f;
        v[3].v = 0.0f;
        v[3].color = col;
        ((c_GAM_drvDraw *)g_1077748c)->Draw(v, 2, 0x144, 6, g_10209c78[e->m_tex].m_tex, 6, 0, 1);
    }
    return 0;
}

// ---- collision calculator -----------------------------------------------
struct s_GAM_edCfg { int m_00[11]; int m_2c; int m_30; int m_34; int m_38[7]; };
extern s_GAM_edCfg g_106a2bf8;
extern char g_101fbd7c[];
extern int g_10777858;
int ED_SCN_Open(char *name);                        // 0x10065850
void ED_SCN_New(int a);                             // 0x10064cf0
void GAM_ChangeEditor_Game(int a, int b, int c, int d);     // 0x1013c240
void GAM_EditorRelease();                           // 0x1004d790

// FUNCTION: GAME 0x1013a170
void GAM_CollisionsCalculator()
{
    char text[256];
    s_GAM_edCfg save;
    unsigned long count;
    LG(3, "GAM_CollisionsCalculator Start");
    char *list = (char *)INI_read_file("collist.txt", "COMP", g_101fbd7c, &count, 0);
    if (COM_question("Run Collisions Calculator for %d scenes?", count)) {
        save = g_106a2bf8;
        g_106a2bf8.m_34 = 0;
        g_106a2bf8.m_2c = 0;
        for (unsigned int i = 0; i < count; i++) {
            char *name = list + i * 0x40;
            if (!BF_FileExist(name)) {
                LG(1, "CC; file not found: %s", name);
            } else {
                LG(3, "CC; computing: %s", name);
                sprintf(text, "ColCalc [ %d / %d ] %s", i + 1, count, name);
                SetWindowTextA(g_1077748c->GetWnd(), text);
                g_106a2bf8.m_30 = 0;
                COM_fpu_set();
                ED_SCN_Open(name);
                g_10777858 = 1;
                GAM_ChangeEditor_Game(0, 0, 1, 0);
                sprintf(text, "ColCalc release:[ %d / %d ] %s", i + 1, count, name);
                SetWindowTextA(g_1077748c->GetWnd(), text);
                GAM_ChangeEditor_Game(0, 0, 0, 0);
                GAM_EditorRelease();
            }
        }
    }
    sprintf(text, "ColCalc done [ %d ]", count);
    SetWindowTextA(g_1077748c->GetWnd(), text);
    INI_release(list);
    g_106a2bf8 = save;
    ED_SCN_New(0);
    LG(3, "GAM_CollisionsCalculator End");
}
