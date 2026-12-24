// Swarm 82, part 3: creating a player or soldier.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COL_obj;
struct s_COL_obj_init_info { int m_0; int m_4; s_sphere *m_8; };
class c_ske_skelet;
struct s_GAM_skeState { void *m_0; float m_4; float m_8; };
class c_ISKE {
public:
    c_ske_skelet *m_0;
    int m_4;
    int m_8;
    s_GAM_skeState *m_c;
};
struct s_NOD;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) void ISKE_InitAreas(c_ISKE *s, char **names);
__declspec(dllimport) void ISKE_InitAreasVariation(c_ISKE *s, char **names);
__declspec(dllimport) void ISKE_Skelet_SetGlobalRotation(c_ske_skelet *s, unsigned long bone, float a, float x, float y, float z);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *s, float t);
__declspec(dllimport) void COM_MSHDEF_ApplyTEH(c_ISKE *s);

class c_GAM_player;
struct s_GAM_area {                 // SIZE 0x1c, part of the body
    char m_id;
    char _01[0x14];
    char m_15;                      // +0x15 area
    char m_16;                      // +0x16 variation
    char _17[5];
};
struct s_GAM_PL_stats {
    void Func_10192080(int a);                      // 0x10192080
    c_GAM_player *m_0;
    int _04[5];
    unsigned int m_18;              // +0x18 number of areas
    s_GAM_area *m_1c;
};
class c_GAM_gn {
public:
    int GNGetWeap(int i);                           // 0x1016da80
    void Set(int i, unsigned int v);                // 0x1016daf0
    int _00[4];
    int m_10;
    unsigned int m_14;              // +0x14 nation
    unsigned int m_18;              // +0x18 kind of soldier
    int m_1c;
    int _20[0x90];
    int m_260;
    int _264[0xacc];
    int m_2d94;                     // +0x2d94 slot to start with
};
typedef char sz_gn[sizeof(c_GAM_gn) == 0x2d98 ? 1 : -1];
struct s_GAM_plCfg {
    int m_0;
    c_GAM_gn *m_4;
    int m_8;
    char m_0c[0x20];                // directory
    char m_2c[0x40];                // model
    c_Vector3 m_6c;
    float m_78;                     // heading
    float m_7c;                     // pitch
    c_Vector3 m_80[3];
    c_Vector3 m_a4[3];
    float m_c8[4];                  // lod distances
    s_sphere m_d8[4][3];
    int m_198[8];
    int m_1b8[6];
    int m_1d0[12];
    int m_200, m_204, m_208, m_20c;
    s_GAM_PL_stats *m_210;
    int m_214, m_218;
    int m_21c;
};
typedef char sz_cfg[sizeof(s_GAM_plCfg) == 0x220 ? 1 : -1];

struct s_GAM_wdef82 { int _00[0x21]; float m_84; };
class c_GAM_weapon {
public:
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0
    s_GAM_wdef82 *m_0;
};
c_GAM_weapon *GAM_101c6940(c_GAM_player *p, int id, int c); // 0x101c6940
class c_GAM_aiCfg {
public:
    void Init(void *p);                             // 0x10194270
    int _00[0x3a7];
};
class c_GAM_PlayerLoader {
public:
    s_NOD *LoadBES(char *name, c_ISKE **ske, float *lods, void **xd); // 0x10191ab0
    unsigned long m_0;
};
class c_GAM_c5860 {
public:
    void Func_101c5860(int a, int b);               // 0x101c5860
};
struct s_GAM_49c { int m_0; int _04[0x80]; int m_204; };
struct s_GAM_a18 { int m_0, m_4; int m_8; int _0c; };

class c_GAM_player {
public:
    void Load(s_GAM_plCfg *c);                      // 0x1016f070
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    void Resupply(int full, int extra);             // 0x10187fe0
    void UpdateSpheres();                           // 0x1018d290
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    __forceinline void SetPitch(float f)
    {
        float lo, hi;
        if (m_328 <= 1.0f) {
            lo = -1.55f;
            hi = 1.55f;
        } else {
            float u = 2.0f - m_328;
            float t = m_320;
            float v = 1.0f - u;
            float w = 1.0f - m_320;
            lo = (w * -0.25f + t * -0.45f) * v - u * 1.55f;
            hi = (t * 0.6f + w * 0.15f) * v + u * 1.55f;
        }
        if (f > hi)
            f = hi;
        else if (f < lo)
            f = lo;
        m_f4 = f;
    }
    __forceinline void RemoveWeapon(c_GAM_weapon *w)
    {
        unsigned int j;
        if (!w)
            return;
        for (j = 0; j < 0x14; j++) {
            if (m_3f8[j] == w) {
                if (m_448 == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_448 = 0;
                    m_44c = 0;
                }
                if (m_3f8[j]) {
                    m_3f8[j]->Release();
                    m_3f8[j] = 0;
                }
                m_3a8[j] = 0;
                break;
            }
        }
    }

    int m_0;
    int m_4;                        // +0x4 kind: 1 player, 3 soldier
    unsigned int m_8;               // +0x8 nation
    unsigned int m_c;
    int m_10;
    int m_14;                       // +0x14 in a vehicle
    int _18[0x2c];
    unsigned int m_c8, m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    c_Vector3 m_e8;
    float m_f4, m_f8, m_fc, m_100, m_104;
    int m_108;
    c_GAM_gn *m_10c;
    c_Vector3 m_110[3];
    c_Vector3 m_134[3];
    s_sphere m_158[4][3];           // +0x158 spheres: standing, crouching, lying, ...
    int _218[0xc];
    float m_248[4];
    int m_258[8];
    int m_278[6];
    int m_290[12];
    int m_2c0, m_2c4, m_2c8, m_2cc;
    s_GAM_PL_stats *m_2d0;
    int _2d4[0x13];
    float m_320;
    int m_324;
    float m_328;
    int _32c[2];
    int m_334;
    int _338[0xd];
    s_NOD *m_36c, *m_370, *m_374;
    c_ISKE *m_378;
    int _37c[0xb];
    int m_3a8[0x14];                // +0x3a8 what is in the slots
    c_GAM_weapon *m_3f8[0x14];
    c_GAM_weapon *m_448;
    int m_44c, m_450;
    int _454[0x11];
    s_COL_obj *m_498;
    s_GAM_49c *m_49c;
    c_Vector3 m_4a0, m_4ac;
    char m_4b8[0x188];
    int _640[0xd];
    int m_674;
    c_GAM_aiCfg *m_678;
    int _67c[0xa];
    int m_6a4, m_6a8, m_6ac, m_6b0;
    int _6b4[8];
    int m_6d4, m_6d8;
    float m_6dc;
    char m_6e0, m_6e1;
    int m_6e4;
    float m_6e8;
    int m_6ec;
    c_Vector3 m_6f0[10];
    int _768[3];
    int m_774;
    int _778[2];
    int m_780;
    int _784[6];
    void *m_79c;
    int _7a0[0x76];
    float m_978;
    int m_97c;
    int m_980[9];
    int _9a4[7];
    int m_9c0;
    int _9c4[0x15];
    s_GAM_a18 m_a18[5];
    int m_a68, m_a6c;
    int m_a70, m_a74, m_a78, m_a7c, m_a80, m_a84;
    int m_a88[12];
    int m_ab8, m_abc, m_ac0, m_ac4, m_ac8;
    c_GAM_player *m_acc[10];
    int _af4[2];
    int m_afc, m_b00;
    int _b04[0xa];
    int m_b2c, m_b30, m_b34, m_b38;
    int m_b3c[12];
    int _b6c[0x34];
    int m_c3c, m_c40;
    float m_c44;
    int m_c48, m_c4c;
    c_Vector3 m_c50;
    int m_c5c;
    int _c60[0x11];
    int m_ca4, m_ca8;
    int _cac[0x45];
};
typedef char sz_pl[sizeof(c_GAM_player) == 0xdc0 ? 1 : -1];

struct s_GAM_str79 { void *m_0; };
struct s_GAM_animW { int m_0; s_GAM_str79 *m_4; };
extern s_GAM_animW *g_10804014[];
struct s_GAM_mapWpn { unsigned int m_0; int m_4; };
struct s_GAM_mapInfo {              // SIZE 0x13c4
    s_GAM_mapWpn m_0[20];
    s_GAM_mapWpn m_a0[20];
    int _140[0x4a1];
};
typedef char sz_map[sizeof(s_GAM_mapInfo) == 0x13c4 ? 1 : -1];
extern s_GAM_mapInfo g_10826e14[];
struct s_GAM_nat82 { unsigned int m_0; int _04[6]; };
extern s_GAM_nat82 g_106ae08c[];
extern float g_106adef0[10][10];
extern HANDLE g_1077774c;
extern int g_10777d2c, g_10777fd4;
extern int g_10778088, g_1077808c, g_10778090, g_10778094;
extern c_GAM_PlayerLoader g_10803b68;
extern c_GAM_c5860 *g_10830114;

#define PROC(n) COM_EXCP_SetProc(0, n)
#define NONE ((int)0xabcdef00)

// STUB: GAME 0x1016f070 complete, register and stack order differ
void c_GAM_player::Load(s_GAM_plCfg *c)
{
    char buf[0x100];
    char *areas[10];
    s_COL_obj_init_info ci;
    unsigned int i;

    memset(this, 0, sizeof(*this));
    if (g_10777d2c == 2 && c->m_4->m_10 == 1) {
        if (c->m_4->GNGetWeap(1) && g_1077808c != NONE)
            c->m_4->Set(1, g_10826e14[g_10778088].m_0[g_1077808c].m_0);
        if (c->m_4->GNGetWeap(2) && g_10778094 != NONE)
            c->m_4->Set(2, g_10826e14[g_10778090].m_a0[g_10778094].m_0);
        g_1077808c = NONE;
        g_10778094 = NONE;
    }
    PROC(0x353ce8);
    m_0 = c->m_21c;
    m_4 = c->m_0;
    m_10c = c->m_4;
    if (m_10c->m_14 >= 10)
        m_10c->m_14 = 0;
    m_8 = m_10c->m_14;
    if (m_10c->m_18 >= g_106ae08c[m_10c->m_14].m_0)
        m_10c->m_18 = 0;
    m_c = m_10c->m_18;
    m_10 = m_10c->m_1c;
    PROC(0x353ce9);
    m_334 = 1;
    m_d0 = c->m_6c;
    m_fc = c->m_78;
    m_100 = m_fc;
    m_104 = m_fc;
    SetPitch(c->m_7c);
    for (i = 0; i < 3; i++)
        m_110[i] = c->m_80[i];
    for (i = 0; i < 3; i++)
        m_134[i] = c->m_a4[i];
    for (i = 0; i < 4; i++)
        m_248[i] = c->m_c8[i];
    for (i = 0; i < 8; i++)
        m_258[i] = c->m_198[i];
    memcpy(m_158, c->m_d8, sizeof(m_158));
    m_158[1][0] = m_158[0][0];
    m_158[2][0] = m_158[0][0];
    memcpy(m_158[3], m_158[2], sizeof(m_158[3]));
    memcpy(m_278, c->m_1b8, sizeof(m_278));
    memcpy(m_290, c->m_1d0, sizeof(m_290));
    m_2c0 = c->m_200;
    m_2c4 = c->m_204;
    m_2c8 = c->m_208;
    m_2cc = c->m_20c;
    m_2d0 = c->m_210;
    m_2d0->m_0 = this;
    m_2d0->Func_10192080(1);
    UpdateSpheres();

    ci.m_4 = 3;
    ci.m_8 = GetBaseSpheres(0);
    ci.m_0 = 0;
    PROC(0x353ceb);
    m_498 = COL_OBJ_Create(&ci);
    PROC(0x353cec);
    sprintf(buf, "%s\\%s\\%s.bes", "G\\Characters", c->m_0c, c->m_2c);
    PROC(0x353ced);
    m_36c = g_10803b68.LoadBES(buf, &m_378, m_248, &m_79c);
    PROC(0x353cee);
    sprintf(buf, "%s\\%s\\%s_L0.bes", "G\\Characters", c->m_0c, c->m_0c);
    PROC(0x353cef);
    if (BF_FileExist(buf)) {
        PROC(0x353cf0);
        COM_EXCP_SetTxtProc(0, buf);
        PROC(0x2146161);
        COM_EXCP_SetProc(1, g_10803b68.m_0);
        m_370 = g_10803b68.LoadBES(buf, 0, 0, 0);
    }
    PROC(0x353cf1);
    sprintf(buf, "%s\\%s\\%s_L1.bes", "G\\Characters", c->m_0c, c->m_0c);
    PROC(0x353cf2);
    if (BF_FileExist(buf)) {
        PROC(0x353cf3);
        m_374 = g_10803b68.LoadBES(buf, 0, 0, 0);
    }
    PROC(0x353cf4);
    LG(3, "Create iske: 0x%x", m_378);
    memset(areas, 0, sizeof(areas));
    for (i = 0; i < m_2d0->m_18; i++)
        areas[m_2d0->m_1c[i].m_id] = &m_2d0->m_1c[i].m_15;
    ISKE_InitAreas(m_378, areas);
    PROC(0x353cf5);
    for (i = 0; i < m_2d0->m_18; i++)
        areas[m_2d0->m_1c[i].m_id] = &m_2d0->m_1c[i].m_16;
    ISKE_InitAreasVariation(m_378, areas);
    PROC(0x353cf6);
    memset(m_4b8, 0, sizeof(m_4b8));
    if (!m_10c->m_260) {
        for (i = 0; i < 0x14; i++) {
            int id = m_10c->GNGetWeap(i);
            RemoveWeapon(m_3f8[i]);
            m_3a8[i] = id;
            c_GAM_weapon *w = GAM_101c6940(this, id, 0);
            m_3f8[i] = w;
            if (w && w->m_0->m_84 < 1.0f)
                w->m_0->m_84 = 2.0f;
        }
        Resupply(1, 1);
        i = m_10c->m_2d94;
        switch (i) {
        case 2:
            if (m_3f8[2])
                SelectWeapon(2);
            else
                SelectWeapon(1);
            break;
        default:
            if (m_3f8[i])
                SelectWeapon(i);
            else
                SelectWeapon(2);
        }
    }
    PROC(0x353cf7);
    g_10830114->Func_101c5860(1, 0);
    PROC(0x353cf8);
    m_49c = (s_GAM_49c *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_49c));
    m_49c->m_0 = 0;
    m_49c->m_204 = 0;
    PROC(0x353cf9);
    if (m_4 != 3) {
        m_678 = 0;
    } else {
        m_678 = (c_GAM_aiCfg *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_aiCfg));
        memset(m_678, 0, sizeof(c_GAM_aiCfg));
        m_678->Init(this);
    }
    PROC(0x353cfa);
    m_674 = 0;
    m_6a4 = 0;
    m_6b0 = 1;
    m_6ac = 0;
    m_14 = 0;
    m_4a0.x = 0;
    m_4a0.y = 0;
    m_4a0.z = 1.0f;
    m_4ac = m_4a0;
    m_6d4 = -1;
    m_6d8 = 0;
    m_6dc = 20.0f;
    m_c8 = 0;
    PROC(0x353cfb);
    if (g_10777fd4)
        m_cc = 2;
    else
        m_cc = 0;
    m_6e0 = 0;
    m_6e1 = 0;
    m_450 = 0;
    m_6e4 = rand() % 3 + 1;
    m_6e8 = (rand() * 6.103701889514923e-05f - 1.0f) * 3.0f + 10.0f;
    m_6ec = 0;
    for (i = 0; i < 10; i++)
        m_6f0[i] = m_d0;
    m_780 = 0;
    m_774 = 0;
    PROC(0x353cfc);
    COL_OBJ_SetPos(m_498, &m_d0);
    COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(0));
    if (!COL_OBJ_NoCollideStatic(m_498, 1))
        m_328 = 1.0f;
    PROC(0x353cfd);
    m_978 = 24.0f;
    m_97c = 0;
    memset(m_980, 0, sizeof(m_980));
    m_9c0 = 0;
    for (i = 0; i < 5; i++)
        if (m_a18[i].m_4)
            m_a18[i].m_8 = 1;
    m_a68 = -1;
    m_a70 = 0;
    PROC(0x353cfe);
    if (g_106adef0[m_8][0] < 0.0f || (!m_8 && !m_c))
        m_a74 = 0xfe000000;
    else
        m_a74 = 0xff000000;
    if (m_4 == 1 || m_8)
        m_c8 |= 0x8000;
    m_a78 = 0;
    m_a80 = 0;
    m_a84 = 0;
    memset(m_a88, 0, sizeof(m_a88));
    m_ab8 = 0;
    m_abc = 0;
    m_ac0 = 0;
    m_afc = 0;
    m_ac4 = 0;
    m_ac8 = 0;
    m_b00 = 0;
    memset(m_acc, 0, sizeof(m_acc));
    m_acc[0] = this;
    PROC(0x353cff);
    m_b2c = 0;
    m_b30 = 0;
    m_b34 = 0;
    ISKE_Skelet_SetGlobalRotation(m_378->m_0, 0xb, 0, 0, 0, 1.0f);
    m_378->m_8 = 1;
    m_378->m_c->m_0 = g_10804014[0]->m_4;
    m_378->m_c->m_4 = 0;
    m_378->m_c->m_8 = 1.0f;
    ISKE_Skelet_Set(m_378, 0);
    memset(m_b3c, 0, sizeof(m_b3c));
    m_c3c = 0;
    m_c44 = 1.0f;
    m_c4c = 0;
    memset(&m_c50, 0, sizeof(m_c50));
    m_c5c = 0;
    memset(&m_e8, 0, sizeof(m_e8));
    m_ca4 = 0;
    m_ca8 = 0;
    PROC(0x353d00);
    if (m_4 == 1)
        COM_MSHDEF_ApplyTEH(m_378);
    PROC(0x353d4b);
}
