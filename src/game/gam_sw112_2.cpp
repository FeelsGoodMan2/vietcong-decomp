// Script functions: player creation, object scripts, coordinate conversion, weapons recovery.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
#include "sc_types.h"

struct c_GAM_wnodeS {
    int _00[0x17];
    float *m_5c;
    int _60;
    unsigned int m_64;
};
struct s_NOD {
    s_NOD *m_0;
    void *m_4;
    char m_8[0x40];
    int _48[12];
    int m_78;                                       // script of the object
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) char *UNI_UniToAnsi(unsigned short *s, char *d, int len);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *root, char *name);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);

extern s_NOD *g_1022fc90;                           // root of the scene
extern unsigned int g_106c2bec;
void GAM_101c0500(int h);                           // 0x101c0500

struct s_GAM_plParW {
    int m_0;                    // flags
    int m_4;                    // team
    int m_8, m_c, m_10;         // side, group, member
    int m_14;                   // slot selected first
    char *m_18;                 // name
    unsigned short *m_1c;       // wide name
    char *m_20;                 // ini file
    char *m_24;                 // icon name
    c_GAM_wnodeS *m_28;         // where to recover
    int m_2c[20];               // weapons
    unsigned int m_7c;          // number of extra equipment
    s_SC_P_CreateEqp *m_80;
    int _84[8];
    int _a4[8];
};
struct s_GAM_plW {
    unsigned char _00[0x2f7c];
    unsigned int m_2f7c;
};
s_GAM_plW *GAM_PL_Create(s_GAM_plParW *p, int a);   // 0x1014d2e0

struct s_SC_P_CreateFull : s_SC_P_Create {
    int m_5c[8];                // valid head models
    int m_7c[8];                // valid body models
};

// STUB: GAME 0x101b9db0 scheduling of the field copies, logic complete
unsigned long SC_P_Create(s_SC_P_Create *a)
{
    s_GAM_plParW par;
    char name[256];
    switch (a->type) {
    case 1:
        par.m_4 = 1;
        break;
    case 2:
        par.m_4 = 2;
        break;
    }
    if (a->inifile)
        par.m_20 = a->inifile;
    else {
        par.m_20 = "ini\\players\\default_ai.ini";
        if (par.m_4 != 2)
            par.m_20 = "ini\\players\\default.ini";
    }
    par.m_1c = WTXT_Get(a->name_nr);
    par.m_18 = UNI_UniToAnsi(par.m_1c, name, -32);
    par.m_28 = (c_GAM_wnodeS *)a->recover_pos;
    if (par.m_28) {
        par.m_28->m_5c[5] = COM_hlp_SetZero2Pi(par.m_28->m_5c[5]);
        par.m_28->m_64 |= 4;
    }
    par.m_8 = a->side;
    par.m_c = a->group;
    par.m_10 = a->member_id;
    par.m_24 = a->icon_name;
    memset(par.m_2c, 0, sizeof(par.m_2c));
    par.m_2c[0] = a->weap_knife;
    par.m_2c[1] = a->weap_pistol;
    par.m_2c[2] = a->weap_main1;
    par.m_2c[3] = a->weap_main2;
    par.m_2c[4] = a->weap_slot1;
    par.m_2c[5] = a->weap_slot6;
    par.m_2c[6] = a->weap_slot7;
    par.m_2c[7] = a->weap_slot8;
    par.m_2c[8] = a->weap_slot9;
    par.m_2c[9] = a->weap_slot10;
    if (a->eqps > 20) {
        LG(1, "SC_P_Create: info->eqps>20 (%S)", WTXT_Get(a->name_nr));
        a->eqps = 0;
        a->eqp = 0;
    }
    par.m_80 = a->eqp;
    unsigned int flags = a->flags;
    par.m_7c = a->eqps;
    par.m_0 = 0;
    if (flags & 1)
        par.m_0 = 1;
    if (flags & 4)
        par.m_0 |= 4;
    if (flags & 8)
        par.m_0 |= 8;
    if (flags & 2)
        par.m_0 |= 0x10;
    if (flags & 0x10)
        par.m_14 = a->force_sel_slot;
    else
        par.m_14 = 2;
    memcpy(par._84, ((s_SC_P_CreateFull *)a)->m_5c, sizeof(par._84));
    memcpy(par._a4, ((s_SC_P_CreateFull *)a)->m_7c, sizeof(par._a4));
    s_GAM_plW *pl = GAM_PL_Create(&par, 0);
    pl->m_2f7c = a->debrief_group;
    return (unsigned long)pl;
}

// FUNCTION: GAME 0x101b98a0
void SC_SetObjectScript(char *a, char *b)
{
    if (!g_1022fc90) {
        COM_message("SC_SetObjectScript() failed - scene not found");
        return;
    }
    s_NOD *n = BES_GetNod(g_1022fc90, a);
    if (!n) {
        COM_message("SC_SetObjectScript() failed - object not found [ %s ]", a);
        return;
    }
    if (!b) {
        if (n->m_78) {
            SCR_DeleteScript(n->m_78);
            SCR_MakeException(0, 0x10001, n->m_78, 0);
            n->m_78 = 0;
        } else
            COM_message("SC_SetObjectScript(), [%s] release script failed ", n->m_8);
        return;
    }
    if (g_106c2bec)
        COM_message("SC_SetObjectScript() failed - some object scripts initialized");
    if (n->m_78) {
        COM_message("SC_SetObjectScript() failed - object script already initialized [ %s ]", n->m_8);
        return;
    }
    char path[256];
    char tmp[256];
    strcpy(path, b);
    COM_TXT_CutFilenameExtension(path);
    strcpy(tmp, path);
    strcat(tmp, ".c");
    strcat(path, ".scr");
    n->m_78 = SCR_LoadScript(path);
    if (!n->m_78) {
        COM_message("SC_SetObjectScript() failed - load script failed [ %s ]", b);
        return;
    }
    GAM_101c0500(n->m_78);
    sprintf(tmp, "OBJ : %s [%s]", b, n->m_8);
    SCR_MakeException(0, 0xffff, n->m_78, (unsigned int)tmp);
}

// ---- coordinates ----------------------------------------------------------
struct s_GAM_mat44 { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat44 *m);                  // 0x10032ee0
    int _00[3];
    s_GAM_mat44 m_c;
};
struct s_SC_nodRef { int m_0; c_GAM_wnode *m_4; };
void GAM_101d00d0(float *a, int *indx, float *d);   // 0x101d00d0, LU decomposition

__forceinline void SC_LuSolve(float (*a)[4], int *indx, float *b)
{
    int ii = -1;
    int i, k;
    for (i = 0; i < 4; i++) {
        int ip = indx[i];
        float sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0)
            for (k = ii; k <= i - 1; k++)
                sum -= a[i][k] * b[k];
        else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        float sum = b[i];
        for (k = i + 1; k < 4; k++)
            sum -= a[i][k] * b[k];
        b[i] = sum / a[i][i];
    }
}

inline void SC_GetPos(c_Vector3 *p, const s_GAM_mat44 *m)
{
    if (m) {
        float w = 1.0f / m->m[3][3];
        p->x = w * m->m[3][0];
        p->y = w * m->m[3][1];
        p->z = w * m->m[3][2];
    } else {
        p->x = 0;
        p->y = 0;
        p->z = 0;
    }
}

// STUB: GAME 0x101be570 x87 order of the inlined inverse, logic complete
void SC_NOD_GetPosInOtherSpace(void *a, void *b, c_Vector3 *c)
{
    c_GAM_wnode *nb = ((s_SC_nodRef *)b)->m_4;
    s_GAM_mat44 m;
    nb->GetWorld(&m);
    c_Vector3 p;
    SC_GetPos(&p, &nb->m_c);

    c_GAM_wnode *na = ((s_SC_nodRef *)a)->m_4;
    s_GAM_mat44 inv;
    na->GetWorld(&inv);
    s_GAM_mat44 lu = na->m_c;
    int indx[4];
    float d;
    GAM_101d00d0(&lu.m[0][0], indx, &d);
    for (int j = 0; j < 4; j++) {
        float col[4];
        col[0] = 0.0f;
        col[1] = 0.0f;
        col[2] = 0.0f;
        col[3] = 0.0f;
        col[j] = 1.0f;
        SC_LuSolve(lu.m, indx, col);
        for (int i = 0; i < 4; i++)
            inv.m[i][j] = col[i];
    }
    float w = 1.0f / (p.z * inv.m[2][3] + p.y * inv.m[1][3] + p.x * inv.m[0][3] + inv.m[3][3]);
    c_Vector3 r;
    r.x = (p.z * inv.m[2][0] + p.y * inv.m[1][0] + p.x * inv.m[0][0] + inv.m[3][0]) * w;
    r.y = (p.z * inv.m[2][1] + p.y * inv.m[1][1] + p.x * inv.m[0][1] + inv.m[3][1]) * w;
    r.z = (p.x * inv.m[0][2] + p.z * inv.m[2][2] + p.y * inv.m[1][2] + inv.m[3][2]) * w;
    *c = r;
}

// ---- weapons recovery -----------------------------------------------------
class c_PHS_do;
class c_PHS_dynamo;
struct s_SC_dynamo { int _00[3]; int m_0c; int _10[0x57]; };
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);

struct s_GAM_adbf0 {
    unsigned int *m_00;
    float m_04;
};
class c_GAM_itemA {
public:
    void Func_100cb820();                           // 0x100cb820
    unsigned int m_0;
    int m_4;
    int _08[4];
    c_PHS_do *m_18;
};
extern unsigned int g_106adbf0;
extern s_GAM_adbf0 *g_106ad6cc;
extern int g_106ae1ec;
extern c_GAM_itemA **g_106ad2a8;
extern unsigned int g_106aff10;
extern float g_106c2bf8;
extern HANDLE g_1077774c;
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800

inline void SC_ResetRecovery()
{
    for (unsigned int i = 0; i < g_106adbf0; i++)
        *g_106ad6cc[i].m_00 &= ~3;
    g_106adbf0 = 0;
    if (g_106ad6cc) {
        HeapFree(g_1077774c, 0, g_106ad6cc);
        g_106ad6cc = 0;
    }
}

// STUB: GAME 0x100d1490 block layout, logic complete
void SC_MP_SRV_InitWeaponsRecovery(float a)
{
    SC_ResetRecovery();
    g_106c2bf8 = a;
    if (!g_106aff10)
        return;
    if (a < 0.0f) {
        SC_ResetRecovery();
        for (unsigned int i = 0; i < g_106aff10; i++) {
            if (g_106ad2a8[i]) {
                g_106ad2a8[i]->Func_100cb820();
                g_106ad2a8[i] = 0;
            }
        }
        if (g_106ad2a8) {
            HeapFree(g_1077774c, 0, g_106ad2a8);
            g_106ad2a8 = 0;
        }
        g_106ae1ec = 0;
        g_106aff10 = 0;
        return;
    }
    g_106adbf0 = g_106aff10;
    g_106ad6cc = (s_GAM_adbf0 *)HeapAlloc(g_1077774c, 0, g_106aff10 * sizeof(s_GAM_adbf0));
    unsigned char *msg = (unsigned char *)HeapAlloc(g_1077774c, 0, g_106aff10 * 2 + 4);
    msg[0] = 0x5c;
    *(unsigned short *)(msg + 2) = (unsigned short)g_106aff10;
    unsigned short *ids = (unsigned short *)(msg + 4);
    for (unsigned int i = 0; i < g_106adbf0; i++) {
        ids[i] = (unsigned short)g_106ad2a8[i]->m_4;
        g_106ad6cc[i].m_00 = &g_106ad2a8[i]->m_0;
        g_106ad6cc[i].m_04 = g_106c2bf8;
        *g_106ad6cc[i].m_00 |= 1;
        *g_106ad6cc[i].m_00 &= ~2;
        s_SC_dynamo dyn;
        PHS_GetObjectKinetics(g_106ad2a8[i]->m_18, (c_PHS_dynamo *)&dyn);
        dyn.m_0c = 0;
        PHS_SetObjectKinetics(g_106ad2a8[i]->m_18, (c_PHS_dynamo *)&dyn);
    }
    GAM_1014b800(2, msg, g_106aff10 * 2 + 4, 1, 0);
}
