// logs.dll: small exported getters and setters.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_ISKE_obj_list {
public:
    int _00[2];
    int m_refs;                 // +0x08
};
class c_ISKE {
public:
    void M_1006aa20(); // 0x1006aa20
    void M_1006cb10(); // 0x1006cb10
};
class c_ske_stream {
public:
    void M_10107e40(); // 0x10107e40
};
struct s_lig_color;
struct s_lig_light {
    float m_r, m_g, m_b;        // +0x00
    float m_radius;             // +0x0c
    float m_cosTheta;           // +0x10
    float m_cosPhi;             // +0x14
    float m_constF;             // +0x18
    float m_linearF;            // +0x1c
    int _20[8];
    ulong *m_40;                // +0x40
};
struct s_BES_LM_calc;
struct s_BES_RenderStat;
struct s_lig_scene_lighting;
struct s_REN_VideoOpt;
struct I3D_CameraProp;
struct INP_Mouse;
struct s_COM_SceneLightFog { int _00; };
struct c_COM_BURN_obj {
    ulong m_flags;
};
struct s_IMG_desc;
class s_IMG_layers {
public:
    void M_10084040(unsigned char *buf, int pitch, int flags); // 0x10084040
};
struct s_LDT {
    int _00[2];
    unsigned __int64 m_8;       // +0x08 (ids of the two light maps at +0x00, +0x04)
};
struct s_LDTobj {
    ulong m_0;                  // +0x00
    ulong m_4;                  // +0x04
    unsigned __int64 m_8;       // +0x08
    int _10;
    int m_14;                   // +0x14 references
    ulong m_18;                 // +0x18 width
    ulong m_1c;                 // +0x1c height
    void *m_eng;                // +0x20
};
struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
};

extern int g_1018c998;
extern float g_1018cee0;
extern float g_10249fdc;
extern ulong g_103682e8;
struct s_COM_GROW_type {
public:
    int _00[6];
};
extern s_COM_GROW_type g_103698e0[];
struct s_COM_ColMat_MissileGroup {
    int _00[11];
};
class c_COM_ColMat {
public:
    s_COM_ColMat_MissileGroup m_groups[1];
};
class c_COM_FaceOctTree {
public:
    void Release(); // 0x1003cab0
};
extern c_COM_FaceOctTree g_10269948;
extern s_IMG_desc *g_10372918;
extern s_LMG_app *g_10372924;
extern float g_10efcefc;
extern char g_10efcf00[];
extern int g_10ff34b0;
extern int g_10ff34a8;
extern class c_LIG g_10fa6300;
#define g_10fa66fc (*(s_lig_scene_lighting *)((char *)&g_10fa6300 + 0x3fc))
extern s_COM_SceneLightFog g_10fa6a18;
extern ulong g_10fa6a10;
extern int g_10fa62d4;
extern int g_10fa694c;
extern float g_10fa6954;
extern ulong g_10fa6948;
extern void *g_10fa62f8;
extern I3D_CameraProp g_10ff0a10;
extern s_REN_VideoOpt g_10fe6d88;
extern int g_10ff784c;
class c_SPO {
public:
    int _00;
};
extern c_SPO g_10ff76e8;
extern unsigned short *g_11034184[60000];
extern unsigned short g_1106eb0c[];
extern int g_110a5138;
extern unsigned int g_110c9ba8;
extern INP_Mouse g_110c9cc0;
extern int g_110cb370;
extern float g_110cb8e4;
extern int g_110cbaec;

char *NET_ErrorName(uint r); // 0x10098f70
void LOG_1007dff0(s_BES_LM_calc *c); // 0x1007dff0
int LOG_100809c0(s_BES_LM_calc *c, int a, int b, int d); // 0x100809c0

// FUNCTION: LOGS 0x10005470
void ISKE_Obj_list_AddRef(c_ISKE_obj_list *l)
{
    l->m_refs++;
}

// FUNCTION: LOGS 0x10011a80
void BES_DEV_Set_DSTRtest(float f)
{
    g_1018cee0 = f;
}

// FUNCTION: LOGS 0x10018c70
s_BES_RenderStat *BES_RenderStat_Get()
{
    return (s_BES_RenderStat *)&g_1018c998;
}

// FUNCTION: LOGS 0x10026080
int COM_BURNOBJ_IsBurning(c_COM_BURN_obj *o)
{
    return o->m_flags & 1;
}

// FUNCTION: LOGS 0x10026eb0
void COM_BURNLIGHT_Init()
{
    g_10249fdc = 0;
}

// FUNCTION: LOGS 0x10026ec0
void COM_BURNLIGHT_Recompute()
{
    g_10249fdc = 0;
}

// FUNCTION: LOGS 0x10039830
void WAT_Release()
{
    g_10269948.Release();
}

// FUNCTION: LOGS 0x1003fd20
s_COM_ColMat_MissileGroup *COM_ColMat_Get_MissileGroup(ulong i, c_COM_ColMat *mat)
{
    if (mat)
        return &mat->m_groups[i];
    return 0;
}

// FUNCTION: LOGS 0x1003ffd0
ulong COM_GROW_GetTypes()
{
    return g_103682e8;
}

// FUNCTION: LOGS 0x1003ffe0
s_COM_GROW_type *COM_GROW_GetType(ulong i)
{
    return &g_103698e0[i];
}

// FUNCTION: LOGS 0x1006b680
void ISKE_Release(c_ISKE *p)
{
    p->M_1006aa20();
}

// FUNCTION: LOGS 0x1006b6a0
void ISKE_Release_c_AnimData(c_ske_stream *p)
{
    p->M_10107e40();
}

// FUNCTION: LOGS 0x1006cae0
void ISKE_FlyOff_AttHead(c_ISKE *p)
{
    p->M_1006cb10();
}

// FUNCTION: LOGS 0x1006eb10
s_lig_color *LIG_LIGHT_GetColor(s_lig_light *l)
{
    return (s_lig_color *)l;
}

// FUNCTION: LOGS 0x1006eb20
float LIG_LIGHT_GetColorR(s_lig_light *l)
{
    return l->m_r;
}

// FUNCTION: LOGS 0x1006eb30
float LIG_LIGHT_GetColorG(s_lig_light *l)
{
    return l->m_g;
}

// FUNCTION: LOGS 0x1006eb40
float LIG_LIGHT_GetColorB(s_lig_light *l)
{
    return l->m_b;
}

// FUNCTION: LOGS 0x1006eb50
float LIG_LIGHT_GetRadius(s_lig_light *l)
{
    return l->m_radius;
}

// FUNCTION: LOGS 0x1006eb60
float LIG_LIGHT_GetCosTheta(s_lig_light *l)
{
    return l->m_cosTheta;
}

// FUNCTION: LOGS 0x1006eb70
float LIG_LIGHT_GetCosPhi(s_lig_light *l)
{
    return l->m_cosPhi;
}

// FUNCTION: LOGS 0x1006eb80
float LIG_LIGHT_GetConstF(s_lig_light *l)
{
    return l->m_constF;
}

// FUNCTION: LOGS 0x1006eb90
float LIG_LIGHT_GetLinearF(s_lig_light *l)
{
    return l->m_linearF;
}

// FUNCTION: LOGS 0x1007e4c0
void LMG_SaveObsBlocks(s_BES_LM_calc *c)
{
    LOG_1007dff0(c);
}

// dialog procedure
// FUNCTION: LOGS 0x1007ebd0
BOOL CALLBACK LOG_1007ebd0(HWND, UINT msg, WPARAM, LPARAM)
{
    if (msg != WM_CLOSE)
        return 0;
    g_10372924->m_flags &= 0xfeffffff;
    return 1;
}

// FUNCTION: LOGS 0x100823c0
int LMG_Initialize(s_BES_LM_calc *c)
{
    return LOG_100809c0(c, 0, 0, 0);
}

// FUNCTION: LOGS 0x10083040
void *LDT_GetEngData(ulong id)
{
    return ((s_LDTobj *)id)->m_eng;
}

// FUNCTION: LOGS 0x10083050
void LDT_GetLMapIDs(ulong id, ulong *a, ulong *b, unsigned __int64 *c)
{
    s_LDTobj *t = (s_LDTobj *)id;
    *a = t->m_0;
    *b = t->m_4;
    *c = t->m_8;
}

// FUNCTION: LOGS 0x100838f0
void LDT_AddRef(ulong id)
{
    ((s_LDTobj *)id)->m_14++;
}

// FUNCTION: LOGS 0x10083900
void LDT_GetMetrics(ulong id, ulong *w, ulong *h)
{
    s_LDTobj *t = (s_LDTobj *)id;
    *w = t->m_18;
    *h = t->m_1c;
}

// FUNCTION: LOGS 0x10083920
void LDT_Render(ulong id, void *buf, ulong pitch, ulong flags, s_lig_scene_lighting *l)
{
    g_10372918 = (s_IMG_desc *)l;
    ((s_IMG_layers *)id)->M_10084040((unsigned char *)buf, pitch, flags | 2);
}

// FUNCTION: LOGS 0x1009f070
char *NET_GetErrorString(uint r)
{
    return NET_ErrorName(r);
}

// FUNCTION: LOGS 0x100a1d50
void OSI_Release()
{
    g_10efcf00[0] = 0;
    g_10efcefc = 0;
}

// FUNCTION: LOGS 0x100a1d70
void OSI_DoTick(float dt)
{
    g_10efcefc -= dt;
    if (g_10efcefc < 0.0f)
        g_10efcefc = 0;
}

// FUNCTION: LOGS 0x100a1da0
char *OSI_Get()
{
    if (g_10efcefc > 0.0f)
        return g_10efcf00;
    return 0;
}

// FUNCTION: LOGS 0x100a1dc0
float OSI_GetTime()
{
    return g_10efcefc;
}

// FUNCTION: LOGS 0x100e6a10
void COM_REN_DisableSectorOptimalizatin(int b)
{
    g_10ff34b0 = b;
}

// FUNCTION: LOGS 0x100e6a20
int COM_REN_GetDisableSectorOptimalizatin()
{
    return g_10ff34b0;
}

// FUNCTION: LOGS 0x100e9420
ulong COM_REN_GetLightIndex(s_lig_light *l)
{
    return *l->m_40;
}

// FUNCTION: LOGS 0x100e95f0
int COM_REN_GetHelpLightState()
{
    return g_10ff34a8;
}

// FUNCTION: LOGS 0x100e9620
s_lig_scene_lighting *COM_REN_GetSceneLightingTrue()
{
    return &g_10fa66fc;
}

// FUNCTION: LOGS 0x100e9f80
s_COM_SceneLightFog *COM_REN_GetSceneLightFog()
{
    return &g_10fa6a18;
}

// FUNCTION: LOGS 0x100e9f90
ulong COM_REN_GetBackgroudFogColor()
{
    return g_10fa6a10;
}

// FUNCTION: LOGS 0x100e9fa0
void COM_REN_SetBackgroudFogColor(ulong c)
{
    g_10fa6a10 = c;
}

// FUNCTION: LOGS 0x100e9fb0
ulong *COM_REN_GetBackgroudFogColorPtr()
{
    return &g_10fa6a10;
}

// FUNCTION: LOGS 0x100e9fc0
void COM_REN_SetCameraLocked(int b)
{
    g_10fa62d4 = b;
}

// FUNCTION: LOGS 0x100e9fd0
int COM_REN_GetCameraLocked()
{
    return g_10fa62d4;
}

// FUNCTION: LOGS 0x100ea7b0
void COM_LDR_SetForceLoading(int b)
{
    g_10fa694c = b;
}

// FUNCTION: LOGS 0x100ea7c0
void COM_LDR_UpdPerc(float p)
{
    g_10fa6954 = p;
}

// FUNCTION: LOGS 0x100ea7d0
void COM_LDR_UpdAlpha(ulong a)
{
    g_10fa6948 = a;
}

// FUNCTION: LOGS 0x100eacd0
void COM_REN_Xset_Set(void *p)
{
    g_10fa62f8 = p;
}

// FUNCTION: LOGS 0x100eadb0
I3D_CameraProp *REN_Get_REN_camera()
{
    return &g_10ff0a10;
}

// FUNCTION: LOGS 0x100eadc0
s_REN_VideoOpt *REN_GetVideoOpt()
{
    return &g_10fe6d88;
}

// FUNCTION: LOGS 0x100ff8e0
c_SPO *LOG_100ff8e0()
{
    return &g_10ff76e8;
}

// FUNCTION: LOGS 0x10103830
int LOG_10103830()
{
    return g_10ff784c;
}

// FUNCTION: LOGS 0x101082b0
void EQP_AddRef(void *p)
{
    ++*(int *)p;
}

class c_COM_sndsw {
public:
    void M_101085f0(); // 0x101085f0
};

// FUNCTION: LOGS 0x10108e20
void COM_SndSw_RenderRads(c_COM_sndsw *s)
{
    s->M_101085f0();
}

// FUNCTION: LOGS 0x10127f20
char *UTXT_Get(ulong)
{
    return "UTXT_Get";
}

// FUNCTION: LOGS 0x10127f30
unsigned short *WTXT_Get(ulong id)
{
    unsigned short *s = g_11034184[id];
    if (!s)
        s = g_1106eb0c;
    return s;
}

// FUNCTION: LOGS 0x101330e0
ulong COM_WP_GetNr()
{
    return g_110a5138;
}

// FUNCTION: LOGS 0x101351a0
ulong COM_BarAnim_GetNr()
{
    return g_110c9ba8;
}

// FUNCTION: LOGS 0x10136a50
INP_Mouse *INP_GetMouseState()
{
    return &g_110c9cc0;
}

// FUNCTION: LOGS 0x101377a0
int INP_GetMouseExclusive()
{
    return g_110cb370;
}

// FUNCTION: LOGS 0x10137f80
float LOG_F_GetCurTime()
{
    return g_110cb8e4;
}

// FUNCTION: LOGS 0x101395c0
void COM_SetGameMode(int mode)
{
    g_110cbaec = mode;
}

// FUNCTION: LOGS 0x1013a190
int SNDS_ReloadSoundDatabase()
{
    return 1;
}
