// Assorted small functions: weapon models, kill statistics, light cells, player checks.
#include <windows.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline int V_InRange(const c_Vector3 &a, c_Vector3 b, float r)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z <= r * r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

struct s_NOD;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void BES_RenderGrow(s_NOD *n, unsigned char a, float b);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

class c_GAM_drvS {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd(); // +0x60
    virtual HINSTANCE GetInst(); // +0x64
    virtual void V26();
    virtual void V27();
    virtual c_Vector3 *GetCam(); // +0x70
};
extern c_GAM_drvS *g_1077748c;

struct s_GAM_rndTrig {
    struct s_in { int _00[3]; c_Vector3 m_c; } *m_0;
    int _04[10];
    c_Vector3 m_2c;
    int _38[13];
    float m_6c;
};
extern float g_102033f0;
extern float g_102033f4;
struct s_GAM_rndOut { c_Vector3 m_0; int _0c[12]; float m_3c; };

// STUB: GAME 0x100bf040 register choice for the two arguments
int GAM_TrigNear(s_GAM_rndTrig *t, c_Vector3 *p)
{
    if (V_InRange(*p, t->m_0->m_c, t->m_6c)) {
        float hi = g_102033f4;
        float lo = g_102033f0;
        s_GAM_rndOut *o = (s_GAM_rndOut *)&t->m_2c;
        o->m_3c = (hi - lo) * ((rand() % 1001) * 0.001f) + lo;
        o->m_0 = *p;
    }
    return 0;
}

struct s_GAM_memItem { int m_0[5]; };
struct s_GAM_memList {
    void Remove(int id)
    {
        for (unsigned int i = 0; i < m_734; i++)
            if (m_738[i].m_0[0] == id) {
                m_734--;
                m_738[i] = m_738[m_734];
            }
    }
    int _00[0x1cd];
    unsigned int m_734;
    s_GAM_memItem m_738[1];
};
struct s_GAM_memEnt { int _00[8]; s_GAM_memList m_20; int _76c[0x6d]; };
struct s_GAM_memSide { unsigned int m_0; s_GAM_memEnt *m_4; int _08[5]; };
class c_GAM_memSides {
public:
    void Forget(int id);                            // 0x100c5ab0
    int _00[0x67];
    s_GAM_memSide m_19c[10];
};

// FUNCTION: GAME 0x100c5ab0
void c_GAM_memSides::Forget(int id)
{
    for (int s = 0; s < 10; s++)
        for (unsigned int i = 0; i < m_19c[s].m_0; i++)
            m_19c[s].m_4[i].m_20.Remove(id);
}

struct s_GAM_wslot { short m_0; short m_2; int _04[12]; };
struct s_GAM_wclip { int _00[4]; short m_10; };
struct s_GAM_weapS {
    int m_0;
    int m_4;
    int _08[0x28];
    s_GAM_wslot m_a8[2];
    unsigned int m_110;
    s_GAM_wclip *m_114;
};
extern s_GAM_weapS *g_10830024[0xa0];
class c_GAM_wmodel {
public:
    void Load(int a);                               // 0x100ca360
    int m_0;
    int m_4;
    char *m_8;
    s_NOD *m_c;
    s_NOD *m_10;
    int _14[3];
    int m_20;
    int m_24;
    int m_28;
};
extern c_GAM_wmodel g_106bf1a8[];
void GAM_101c0500(int h);                           // 0x101c0500

// FUNCTION: GAME 0x100ca360
void c_GAM_wmodel::Load(int a)
{
    char scr[256];
    char bes[256];
    if (m_c)
        return;
    sprintf(bes, "%s.bes", m_8);
    m_c = BES_Load(bes, 0x304, 0);
    if (m_c)
        XBES_Add_Scene(m_c);
    sprintf(bes, "%s2.bes", m_8);
    if (BF_FileExist(bes)) {
        m_10 = BES_Load(bes, 0x104, 0);
        XBES_Add_Scene(m_10);
    }
    sprintf(scr, "%s.scr", m_8);
    if (BF_FileExist(scr)) {
        m_28 = SCR_LoadScript(scr);
        GAM_101c0500(m_28);
    }
}

class c_GAM_witem {
public:
    void Reset();                                   // 0x100cc180
    int m_0;
    int m_4;
    int m_8;
    int _0c[8];
    int m_2c;
    short *m_30;
    int _34[2];
    unsigned char m_3c[0x40];
};

// FUNCTION: GAME 0x100cc180
void c_GAM_witem::Reset()
{
    unsigned int i;
    m_0 &= ~2;
    if (!g_106bf1a8[m_8].m_20 && g_10830024[g_106bf1a8[m_8].m_0] && m_2c == 4) {
        for (i = 0; i < 2; i++)
            m_30[i] = g_10830024[g_106bf1a8[m_8].m_0]->m_a8[i].m_0;
        for (unsigned int j = 0; j < 0x40; j++)
            m_3c[j] |= 2;
    }
}

struct s_GAM_matS { float m[4][4]; };
struct s_GAM_xform { c_Vector3 m_0; float m_c, m_10, m_14, m_18, m_1c, m_20; };
class c_GAM_wnodeS {
public:
    void GetWorld(s_GAM_matS *m);                   // 0x10032ee0
    void SetPos(c_Vector3 p)
    {
        m_5c->m_0 = p;
        m_64 |= 4;
    }
    void SetRot(float x, float y, float z)
    {
        m_5c->m_c = x;
        m_5c->m_10 = y;
        m_5c->m_14 = z;
        m_64 |= 4;
    }
    void SetScale(float x, float y, float z)
    {
        m_5c->m_18 = x;
        m_5c->m_1c = y;
        m_5c->m_20 = z;
        m_64 |= 0xc;
    }
    int _00[3];
    s_GAM_matS m_c;
    int _4c[4];
    s_GAM_xform *m_5c;
    int m_60;
    int m_64;
};
inline c_Vector3 GAM_MatPosS(s_GAM_matS *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_nodS { int m_0; c_GAM_wnodeS *m_4; };
struct s_GAM_glowO { int m_0; s_GAM_nodS *m_4; };
struct s_GAM_glow { int m_0; int m_4; int _08[4]; s_GAM_glowO *m_18; };
extern s_GAM_glow **g_106ad2a8;
extern unsigned int g_106aff10;

// FUNCTION: GAME 0x100cc210
int GAM_GlowPos(int id, c_Vector3 *out)
{
    for (unsigned int i = 0; i < g_106aff10; i++)
        if (g_106ad2a8[i]->m_4 == id) {
            c_GAM_wnodeS *nd = g_106ad2a8[i]->m_18->m_4->m_4;
            s_GAM_matS m;
            nd->GetWorld(&m);
            *out = GAM_MatPosS(&nd->m_c);
            return 1;
        }
    return 0;
}

extern char g_1021e8fc[];

// FUNCTION: GAME 0x100d1040
int GAM_AskWayFile(char *name)
{
    OPENFILENAMEA o;
    memset(&o, 0, sizeof(o));
    o.lStructSize = sizeof(o);
    o.hwndOwner = g_1077748c->GetWnd();
    o.hInstance = g_1077748c->GetInst();
    o.lpstrFilter = "Ptero-Engine-II way (*.way)\0*.way\0";
    o.lpstrCustomFilter = 0;
    o.nMaxCustFilter = 0;
    o.nFilterIndex = 1;
    o.lpstrFile = name;
    o.nMaxFile = 0x104;
    o.lpstrFileTitle = 0;
    o.nMaxFileTitle = 0;
    o.lpstrInitialDir = g_1021e8fc;
    o.lpstrTitle = 0;
    o.Flags = 0x28000c;
    o.nFileOffset = 0;
    o.nFileExtension = 0;
    o.lpstrDefExt = "way";
    o.lCustData = 0;
    o.lpfnHook = 0;
    o.lpTemplateName = 0;
    int r = GetSaveFileNameA(&o);
    INP_Clear(1);
    return r;
}

struct s_GAM_area { c_Vector3 m_0; float m_c; int m_10; };
extern s_GAM_area g_106bf108[];
extern unsigned int g_106c2bf4;

// FUNCTION: GAME 0x100d1380
s_GAM_area *GAM_FindArea(c_Vector3 *p)
{
    for (unsigned int i = 0; i < g_106c2bf4; i++)
        if (V_DistSq(*p, g_106bf108[i].m_0) < g_106bf108[i].m_c * g_106bf108[i].m_c)
            return &g_106bf108[i];
    return 0;
}

#include "sc_types.h"

extern s_SC_DebriefInfo g_106b45b0;
struct s_GAM_plyId { int _00[2]; int m_8, m_c, m_10, m_14, m_18, m_1c; int _20[0x35]; s_GAM_plyId *m_f4; int _f8[0xba1]; int m_2f7c; };

// FUNCTION: GAME 0x100d17d0
void GAM_DebriefInfo_UpdateKills(s_GAM_plyId *who, s_GAM_plyId *by)
{
    switch (who->m_2f7c) {
    case 1:
        g_106b45b0.SF++;
        break;
    case 2:
        g_106b45b0.LLDB++;
        break;
    case 3:
        g_106b45b0.CIDG++;
        break;
    case 4:
        break;
    case 5:
        g_106b45b0.VC++;
        break;
    default:
        LG(2, "GAM_DebriefInfo_UpdateKills() undefined group: %d [%d / %d / %d]", who->m_2f7c, who->m_f4->m_8, who->m_f4->m_c, who->m_f4->m_10);
        break;
    }
    if (!by || by->m_14 || by->m_18 || by == who)
        return;
    if (who->m_2f7c == 5 || who->m_2f7c == 3) {
        switch (by->m_1c) {
        case 0:
            g_106b45b0.Bangs++;
            break;
        case 1:
            g_106b45b0.Nhut++;
            break;
        case 2:
            g_106b45b0.Crocker++;
            break;
        case 3:
            g_106b45b0.Bronson++;
            break;
        case 4:
            g_106b45b0.Defort++;
            break;
        case 5:
            g_106b45b0.Hornster++;
            break;
        }
    }
}

struct s_GAM_debrief { int m_0; int _04[11]; int m_30; int _34[0xbe]; };
extern s_GAM_debrief g_1082df68;
extern float g_1082e014[0xa0];
extern unsigned int g_10777d30;

// FUNCTION: GAME 0x100d1dd0
void GAM_GetDebrief(s_GAM_debrief *out)
{
    unsigned int best = 0;
    float t = 0.0f;
    for (unsigned int i = 0; i < 0xa0; i++)
        if (t < g_1082e014[i]) {
            best = i;
            t = g_1082e014[i];
        }
    if (g_10830024[best])
        g_1082df68.m_30 = g_10830024[best]->m_4;
    else
        g_1082df68.m_30 = 0;
    g_1082df68.m_0 = g_10777d30 > 1;
    *out = g_1082df68;
}

class c_GAM_cell {
public:
    void Touch(c_Vector3 *p);                       // 0x100d5be0
    int m_0;
    int _04[2];
};
struct s_GAM_scrObj;
class c_GAM_scrBase {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10();
    virtual int Msg(int a, int b);  // +0x2c
};
struct s_GAM_nodT {
    int _00[0x1a];
    unsigned int m_68;
    s_GAM_nodT **m_6c;
    int _70[3];
    int m_7c;
    c_GAM_scrBase *m_80;
};
struct s_GAM_cellDef { int _00[3]; float m_c; };
struct s_GAM_cellSet {
    s_GAM_cellDef *m_0;
    unsigned int m_4;
    s_GAM_nodT **m_8;
    int _0c[3];
    float m_18;
    int _1c;
    float m_20;
    int _24[3];
    int m_30, m_34;
    int _38;
    c_GAM_cell *m_3c;
};
extern s_GAM_cellSet g_106c91e8[];
extern unsigned int g_1071ba88;
extern int g_106c3120;
extern int g_106c4e48;
extern float g_106c2d0c;
struct s_GAM_v2 { float x, y; };
extern s_GAM_v2 g_10204bb0[9];

// FUNCTION: GAME 0x100d4d50
void GAM_TouchCells()
{
    if (g_106c3120)
        g_106c4e48 = 0;

    c_Vector3 cam = *g_1077748c->GetCam();
    for (unsigned int i = 0; i < g_1071ba88; ++i) {
        s_GAM_cellSet *set = &g_106c91e8[i];
        float *p = &g_10204bb0[0].y;
        while (p < (float *)((char *)g_10204bb0 + sizeof(g_10204bb0) + sizeof(float))) {
            s_GAM_cellDef *d = set->m_0;
            if (d->m_c != 0.0f) {
                int x = (int)((p[-1] * (d->m_c) + cam.x - set->m_18) / d->m_c);
                int y = (int)((*p * d->m_c + cam.y - set->m_20) / d->m_c);
                if (x >= 0 && x < set->m_30 && y >= 0 && y < set->m_34) {
                    int k = set->m_30 * y + x;
                    if (k >= 0 && set->m_3c[k].m_0)
                        set->m_3c[k].Touch(&cam);
                }
            }
            p += 2;
        }
    }
}

void GAM_NodeMsg(s_GAM_nodT *n);                    // 0x100d5ba0

// FUNCTION: GAME 0x100d4e50
void GAM_CellTick(float dt)
{
    for (unsigned int i = 0; i < g_1071ba88; i++)
        for (unsigned int j = 0; j < g_106c91e8[i].m_4; j++) {
            s_GAM_nodT *n = g_106c91e8[i].m_8[j];
            if (n->m_7c == 1)
                n->m_80->Msg(0x1b, 0);
            for (unsigned int k = 0; k < n->m_68; k++)
                GAM_NodeMsg(n->m_6c[k]);
        }
    g_106c2d0c -= dt;
    if (g_106c2d0c < 0.0f) {
        g_106c2d0c = 0.15f;
        g_106c3120 = 1;
    } else
        g_106c3120 = 0;
}

struct s_GAM_growIt { int _00[2]; s_GAM_nodS *m_8; c_Vector3 *m_c; int m_10; float m_14; unsigned char m_18; float m_1c; };

// FUNCTION: GAME 0x100d5da0
void GAM_DrawGrow(s_GAM_growIt *g)
{
    g->m_8->m_4->SetPos(*g->m_c);
    g->m_8->m_4->SetRot(0.0f, 0.0f, g->m_14);
    g->m_8->m_4->SetScale(1.0f, 1.0f, 1.0f);
    BES_RenderGrow((s_NOD *)g->m_8, g->m_18, g->m_1c);
}

void GAM_RegPath(char *dst, char *key);             // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940
class c_GUI_spin { public: int GetF4(); };          // 0x10017ee0
class c_GUI_list {
public:
    unsigned int GetSel();                          // 0x1000b430
    int GetData(unsigned int i);                    // 0x1000b400
};
class c_GAM_sgDlg {
public:
    int SaveReg();                                  // 0x100dedf0
    int _00[0x64];
    c_GUI_spin *m_190;
    int _194[3];
    c_GUI_spin *m_1a0;
    int _1a4[3];
    c_GUI_list *m_1b0;
    c_GUI_list *m_1b4;
};

// FUNCTION: GAME 0x100dedf0
int c_GAM_sgDlg::SaveReg()
{
    char path[260];
    GAM_RegPath(path, "SingleGame");
    HKEY k = GAM_RegCreate(path);
    if (!k)
        return 0;
    GAM_RegSetDword(k, "LevelID", m_190->GetF4());
    GAM_RegSetDword(k, "Difficulty", m_1a0->GetF4());
    unsigned int s = m_1b0->GetSel();
    GAM_RegSetDword(k, "Weapon1", s != 0xeeeeeeee ? m_1b0->GetData(s) : 0);
    s = m_1b4->GetSel();
    GAM_RegSetDword(k, "Weapon2", s != 0xeeeeeeee ? m_1b4->GetData(s) : 0);
    GAM_RegClose(k);
    return 1;
}

struct s_GAM_hpS { int _00[2]; float m_8; };
struct s_GAM_burstS { int _00[2]; float m_8; unsigned int m_c; };
class c_GAM_aiS;
class c_GAM_plyS {
public:
    c_Vector3 GetPos();                             // 0x1018b9a0
    void GetNear(c_GAM_plyS **l, unsigned int *n, int a); // 0x1017b720
    float AmmoRatio();                              // 0x101b59d0
    int _00[5];
    int m_14;
    int _18[0x2e];
    c_Vector3 m_d0;
    int _dc[8];
    float m_fc;
    int _100[0x74];
    s_GAM_hpS *m_2d0;
    int _2d4[0x4a];
    s_GAM_weapS **m_3fc[2];
    int _404[0x14];
    short m_454[0x112];
    c_GAM_aiS *m_678;
    int _67c[0xec];
    s_GAM_burstS **m_a2c;
    int _a30[14];
    int m_a68;
    int m_a6c;
    int _a70[18];
    float m_ab8;
    int _abc[0x67];
    int m_c58;
};
class c_GAM_aiS {
public:
    void Stop();                                    // 0x101a4040
    void Reset()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        Stop();
    }
    void BurstTick();                               // 0x101927f0
    int Facing(c_Vector3 *p);                       // 0x101a9f10
    c_GAM_plyS *m_0;
    int _04[7];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    int _64[0x43];
    int m_170;
    int _174[0x1a];
    int m_1dc;
    int _1e0[0x16];
    int m_238;
    int _23c[0x3b];
    int m_328;
    int _32c[0x20e];
    float m_b64;
    int _b68[14];
    float m_ba0;
    int _ba4[0x48];
    int m_cc4;
    int _cc8[0x30];
    float m_d88;
    int m_d8c;
};

// FUNCTION: GAME 0x101927f0
void c_GAM_aiS::BurstTick()
{
    if (m_0->m_2d0->m_8 > 0.0f && !m_328 && m_d88 <= 0.0f && !m_0->m_14 && m_ba0 > 0.0f && !m_d8c && m_0->m_a2c) {
        c_GAM_plyS *p = m_0;
        if (p->m_a68 != 1) {
            p->m_a68 = 1;
            p->m_a6c = 0;
        }
        s_GAM_burstS *b = *m_0->m_a2c;
        m_0->m_ab8 = m_d88 = (b->m_c - 1) / b->m_8;
        Reset();
    }
}

extern unsigned char g_1021108c[7][7][2];
extern unsigned int g_1080be20[7][7];

// FUNCTION: GAME 0x101a8d60
void GAM_InitRanges()
{
    unsigned int *column;
    unsigned char *src;

    memset(g_1080be20, 0, sizeof(g_1080be20));

    column = &g_1080be20[0][0];
    src = &g_1021108c[0][0][1];
    do {
        unsigned char *t = src;
        unsigned int *p = column;
        for (unsigned int j = 0; j < 7; j++, t += 2, p += 7) {
            unsigned int a = t[-1];
            if ((unsigned char)a != 0xff) {
                unsigned int b = t[0];
                unsigned int k;
                if ((unsigned char)a <= (unsigned char)b) {
                    for (k = (unsigned char)a; k <= (unsigned char)b; k++)
                        *p += 1 << k;
                } else {
                    for (k = (unsigned char)a; k <= 31; k++)
                        *p += 1 << k;
                    for (k = 0; k <= (unsigned char)b; k++)
                        *p += 1 << k;
                }
            }
        }
        column++;
        src = t;
    } while (src < &g_1021108c[0][0][1] + sizeof(g_1021108c));
}

// STUB: GAME 0x101a9f10 order of the position copy
int c_GAM_aiS::Facing(c_Vector3 *p)
{
    c_Vector3 pos = m_0->m_d0;
    float cur = m_0->m_fc;
    float a = COM_hlp_SetZero2Pi((float)atan2(p->x - pos.x, p->y - pos.y));
    cur = COM_hlp_SetZero2Pi(cur);
    float d = (float)fabs(COM_hlp_GetAnglesDiff(cur, a));
    if (d < m_b64 * 0.5f)
        return 1;
    return 0;
}

class c_GAM_sidesS {
public:
    void Changed(c_GAM_plyS *p);                    // 0x100c5d70
};
extern c_GAM_sidesS g_106adef0;

// FUNCTION: GAME 0x101abca0
void GAM_CallNear(c_GAM_plyS *p)
{
    unsigned int n = 0x20;
    c_GAM_plyS *l[0x20];
    g_106adef0.Changed(p);
    p->GetNear(l, &n, 1);
    for (unsigned int i = 0; i < n; i++) {
        c_GAM_aiS *a = l[i]->m_678;
        if (a) {
            a->Reset();
            if (a->m_1dc == 4)
                a->m_1dc = 0;
            a->m_cc4 = 0;
            a->m_238 = 2;
            a->m_0->m_c58 = 0;
        }
    }
}

int GAM_UsesAmmo(int id);                           // 0x101d0e50
struct s_GAM_ammoMax { short m_0; short m_2; };
extern s_GAM_ammoMax g_1082f958[];

// STUB: GAME 0x101b59d0 order of two integer loads
float c_GAM_plyS::AmmoRatio()
{
    float r = 1.0f;
    for (int i = 0; i < 2; i++) {
        if (m_3fc[i] && (*m_3fc[i])->m_110 > 0 && GAM_UsesAmmo((*m_3fc[i])->m_0)) {
            int t = (*m_3fc[i])->m_a8[(*m_3fc[i])->m_114->m_10].m_2;
            short cap = g_1082f958[t].m_2;
            if (cap > 0) {
                float f = (float)m_454[t] / (int)cap;
                if (f < r)
                    r = f;
            }
        }
    }
    return r;
}

extern int g_1020da7c;
extern int g_10777d2c;
extern float g_106b457c;
extern c_GAM_plyS *g_1080d458;
void *SC_P_GetBySideGroupMember(int a, int b, int c);             // 0x101badf0
void SC_P_GetPos(void *o, c_Vector3 *p);             // 0x101ba150
class c_GAM_radio {
public:
    int CanCall(int a);                             // 0x100c5c80
    int _00[0xaa];
    int m_2a8;
};

// FUNCTION: GAME 0x100c5c80
int c_GAM_radio::CanCall(int a)
{
    if (g_1020da7c != 2 || !m_2a8 || g_10777d2c == 7 || g_106b457c > 0.0f || !g_1080d458)
        return 0;
    void *o = SC_P_GetBySideGroupMember(0, 0, 4);
    if (!o)
        return 0;
    c_Vector3 p;
    SC_P_GetPos(o, &p);
    return V_Dist(p, g_1080d458->GetPos()) > 15.0f ? 1 : 2;
}

int GAM_10022d90(int a, int b, int c);              // 0x10022d90

// FUNCTION: GAME 0x10023cb0
int GAM_10023cb0(int a, int b, int c) { return GAM_10022d90(a, b, c); }
