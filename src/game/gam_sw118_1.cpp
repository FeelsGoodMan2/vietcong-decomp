#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
class c_PHS_do;
class c_ISKE;
struct s_NOD;

struct s_GAM_mat44 { float m[4][4]; };

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0

    int _00[3];
    float m_c[16];                                  // +0x0c
};

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *i, s_NOD *n, void *eqp);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void EQP_Release(void *e);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *a, c_Vector3 *b, int c, c_PHS_do *d, int e);

struct s_PHS_colliding_info {
    int m_0;
    int m_4;
    c_PHS_do *m_do;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    float m_14;
    float m_t;
    void *m_mat;
    c_Vector3 m_normal;
    int m_item;
};
__declspec(dllimport) int PHS_Object_GetCollision(s_PHS_colliding_info *i);

extern HANDLE g_1077774c;

struct s_GAM_grpDesc {
    int m_00;
    int m_04;
    int m_08;
    float m_0c;
    float m_10;
};

class c_GAM_PLAY_groupI {
public:
    void Init(int id, s_GAM_grpDesc *d);            // 0x100c71c0
    void Release();                                 // 0x100c7280
    unsigned char _00[0x920];
};

class c_GAM_e920List {
public:
    void Free();                                    // 0x100c6ea0

    inline void Alloc(int n, unsigned int groups)
    {
        m_04 = n;
        m_00 = 0;
        m_08 = HeapAlloc(g_1077774c, 0, m_04 * 2);
        m_0c = groups;
        m_10 = (c_GAM_PLAY_groupI *)HeapAlloc(g_1077774c, 0, m_0c * sizeof(c_GAM_PLAY_groupI));
        memset(m_10, 0, m_0c * sizeof(c_GAM_PLAY_groupI));
    }
    inline void Clear()
    {
        if (m_08) {
            HeapFree(g_1077774c, 0, m_08);
            m_08 = 0;
        }
        m_04 = 0;
        m_00 = 0;
        for (unsigned int i = 0; i < m_0c; i++)
            m_10[i].Release();
        if (m_10) {
            HeapFree(g_1077774c, 0, m_10);
            m_10 = 0;
        }
        m_0c = 0;
    }

    int m_00;
    int m_04;
    void *m_08;
    unsigned int m_0c;
    c_GAM_PLAY_groupI *m_10;
    int _14[2];
};

class c_GAM_groups14 {
public:
    void Init();                                    // 0x100c56e0

    inline void AddGroup(s_GAM_grpDesc *d)
    {
        m_190[d->m_00].m_10[d->m_04].Init((int)&m_190[d->m_00], d);
    }

    float m_0[10][10];
    c_GAM_e920List m_190[10];
    int m_2a8;
};

// STUB: GAME 0x100c56e0 store scheduling and lea order
void c_GAM_groups14::Init()
{
    int i;
    for (i = 0; i < 10; i++)
        m_190[i].Free();
    memset(m_0, 0, sizeof(m_0));
    memset(m_190, 0, sizeof(m_190));
    for (i = 0; i < 10; i++)
        m_0[i][i] = 1.0f;
    m_0[0][1] = -1.0f;
    m_0[1][0] = -1.0f;
    m_2a8 = 1;
    m_190[0].Free();
    m_190[0].Alloc(0x20, 1);
    s_GAM_grpDesc d;
    d.m_10 = 10.0f;
    d.m_04 = 0;
    d.m_08 = 0x20;
    d.m_0c = 100.0f;
    d.m_00 = 0;
    AddGroup(&d);
    m_190[1].Clear();
    m_190[1].Alloc(0x20, 1);
    d.m_00 = 1;
    AddGroup(&d);
}

struct s_GAM_fiBody { int m_0; struct s_GAM_fiLink *m_4; };
struct s_GAM_fiLink { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_fiItem {
    unsigned char m_0;
    unsigned char _01[7];
    int m_8;
    int _0c[3];
    s_GAM_fiBody *m_18;
};
struct s_GAM_itemDef95 { unsigned long m_0; int _04[10]; };

extern s_GAM_fiItem **g_106ad2a8;
extern unsigned int g_106aff10;
extern s_GAM_itemDef95 g_106bf1ac[];

inline c_Vector3 GAM_NodePos(c_GAM_wnode *n)
{
    c_Vector3 v;
    float *m = n->m_c;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float f = 1.0f / m[15];
    v.x = f * m[12];
    v.y = f * m[13];
    v.z = f * m[14];
    return v;
}

inline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

// FUNCTION: GAME 0x100cd760
int GAM_FindItem(c_Vector3 *p, c_Vector3 *d, unsigned int *idx)
{
    s_PHS_colliding_info ci;
    ci.m_from = p;
    ci.m_dir = d;
    ci.m_0 = 1;
    ci.m_4 = 0;
    ci.m_14 = 0.03f;
    float best = 3.40282347e+38f;
    unsigned int found;
    float len = d->x * d->x + d->y * d->y + d->z * d->z;
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_fiItem *e = g_106ad2a8[i];
        if (e->m_0 & 2)
            continue;
        if (!g_106bf1ac[g_106ad2a8[i]->m_8].m_0)
            continue;
        c_GAM_wnode *n = g_106ad2a8[i]->m_18->m_4->m_4;
        n->GetWorld();
        c_Vector3 pos = GAM_NodePos(n);
        float x = p->x - pos.x;
        float y = p->y - pos.y;
        float z = p->z - pos.z;
        if (x * x + y * y + z * z < len) {
            ci.m_item = -1;
            ci.m_do = (c_PHS_do *)g_106ad2a8[i]->m_18;
            if (PHS_Object_GetCollision(&ci) && best > ci.m_t) {
                float t = ci.m_t - 0.01f;
                c_Vector3 v = V_Mul(*d, t);
                if (!COL_GetLineCollision(p, &v, 1, 0, 0)) {
                    best = ci.m_t;
                    found = i;
                }
            }
        }
    }
    if (best < 3.40282347e+38f) {
        *idx = found;
        return 1;
    }
    return 0;
}

int GAM_AddAttObj(c_ISKE *iske, char *bes, char *eqp, int load, s_NOD **outNod, void **outEqp, int x); // 0x1016ee70

struct s_GAM_leadOwner { unsigned char _00[0x378]; c_ISKE *m_378; };

class c_GAM_leadList {
public:
    void Tick(float dt);                            // 0x100ce090

    inline void Drop()
    {
        if (m_28) {
            ISKE_RemAttObjExt(m_4->m_378, m_28, m_2c);
            BES_ReleaseNOD(m_28);
            m_28 = 0;
            EQP_Release(m_2c);
            m_2c = 0;
        }
    }

    int m_0;
    s_GAM_leadOwner *m_4;
    int _08[4];
    int m_18;
    float m_1c;
    float m_20;
    float m_24;
    s_NOD *m_28;
    void *m_2c;
};

#define EXCP(n) COM_EXCP_SetProc(0, n)

// FUNCTION: GAME 0x100ce090
void c_GAM_leadList::Tick(float dt)
{
    EXCP(0x2595e64);
    if (m_1c > 0.0f) {
        EXCP(0x2595e65);
        m_1c -= dt;
        if (m_1c <= 0.0f) {
            EXCP(0x2595e66);
            Drop();
            EXCP(0x2595e67);
            if (m_18) {
                EXCP(0x2595e68);
                char *eqp = m_18 == 1 ? "G\\EQUIPMENT\\US\\eqp\\CUP_defort\\ear_on_chest.eqp"
                                      : "G\\EQUIPMENT\\US\\eqp\\CUP_defort\\ear_in_hand.eqp";
                EXCP(0x2595e69);
                GAM_AddAttObj(m_4->m_378, "G\\EQUIPMENT\\US\\bes\\EOP_e_radioear01.BES", eqp, 1,
                              &m_28, &m_2c, 1);
            }
        }
    }
    EXCP(0x2595e6a);
    if (m_20 > 0.0f) {
        m_20 -= dt;
        EXCP(0x2595e6b);
        if (m_20 < 0.0f)
            Drop();
    }
    EXCP(0x2595e6c);
    if (m_24 > 0.0f) {
        m_24 -= dt;
        EXCP(0x2595e6d);
        if (m_24 < 0.0f) {
            EXCP(0x2595e6e);
            Drop();
            EXCP(0x2595e6f);
            EXCP(0x2595e70);
            GAM_AddAttObj(m_4->m_378, "G\\EQUIPMENT\\US\\bes\\EOP_e_radioear01.BES",
                          "G\\EQUIPMENT\\US\\eqp\\CUP_defort\\ear_in_hand.eqp", 1, &m_28, &m_2c, 1);
        }
    }
    EXCP(0x2595e71);
}
