// game.dll - per-player AI state (s_GAM_PL_678, c_GAM_player::m_678).
#include <math.h>
#include <string.h>
#include "gam_player.h"
#include "gam_plscript.h"

// GLOBAL: GAME 0x10802e18
extern c_GAM_PlScript *g_plScripts[1];
// GLOBAL: GAME 0x1080d454
extern unsigned int g_numPlScripts;

// FUNCTION: GAME 0x101973f0
void s_GAM_PL_678::SetE94Sq(float v) { m_e94 = v * v; }

// FUNCTION: GAME 0x10197410
void s_GAM_PL_678::Func_10197410() { ResetState4(); }

// FUNCTION: GAME 0x10199c50
void s_GAM_PL_678::Func_10199c50() { ClearCC4(); }

// FUNCTION: GAME 0x1019e9e0
void s_GAM_PL_678::Func_1019e9e0(int a)
{
    m_cc4 = 0;
    m_238 = a;
}

// FUNCTION: GAME 0x101a2900
void s_GAM_PL_678::Func_101a2900(int mode, c_Vector3 *pos) { SetMode(mode, pos); }

// FUNCTION: GAME 0x101a38c0
void s_GAM_PL_678::Func_101a38c0() { ResetMove(); }

// FUNCTION: GAME 0x101a3780
void s_GAM_PL_678::Func_101a3780(c_GAM_player *p)
{
    ResetMove();
    ResetState4();
    m_cc4 = 0;
    m_238 = 1;
    m_218 = p;
}

// FUNCTION: GAME 0x101a4cc0
void s_GAM_PL_678::Set27c(int v) { m_27c = v; }

// FUNCTION: GAME 0x101a4cd0
int s_GAM_PL_678::Get27c() { return m_27c; }

// FUNCTION: GAME 0x101a4ce0
void s_GAM_PL_678::Set2b0(int v) { m_2b0 = v; }

// FUNCTION: GAME 0x101a4cf0
void s_GAM_PL_678::Set304(int v) { m_304 = v; }

// FUNCTION: GAME 0x101a4d00
void s_GAM_PL_678::Set308(int v) { m_308 = v; }

// FUNCTION: GAME 0x101a4fe0
void s_GAM_PL_678::Set314(int v) { m_314 = v; }

// FUNCTION: GAME 0x101a4ff0
void s_GAM_PL_678::Func_101a4ff0(c_Vector3 *pos)
{
    m_30c = 1;
    c_Vector3 d = *pos - m_owner->m_d0;
    m_310 = COM_hlp_SetZero2Pi((float)atan2(d.x, d.y));
}

// FUNCTION: GAME 0x101a5050
void s_GAM_PL_678::SetDac(int a, int b)
{
    m_dac = a;
    m_db0 = b;
}

inline int s_GAM_PL_678::IsCur()
{
    if (g_curPlayer && g_curPlayer->m_08 == m_owner->m_08 && g_curPlayer->m_0c == m_owner->m_0c)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101a52d0
int s_GAM_PL_678::IsCurPlayer() { return IsCur(); }

// FUNCTION: GAME 0x101a5070
void s_GAM_PL_678::Func_101a5070(int i, int id, float t, int v)
{
    if (m_slots[i].m_time > 0.0f && m_slots[i].m_time < t && m_slots[i].m_id == id)
        return;
    m_slots[i].m_id = id;
    m_slots[i].m_time = t;
    m_slots[i].m_val = v;
}

static inline float PlPhaseTime(c_GAM_player *p) { return p->m_phaseTime; }

// FUNCTION: GAME 0x101a5340
void s_GAM_PL_678::Func_101a5340(c_Vector3 *pos, int a)
{
    m_2b4 = 2;
    m_2b8 = 0;
    m_2bc = *pos;
    m_2c8 = PlPhaseTime(m_owner);
    memset(&m_2cc, 0, sizeof(m_2cc));
    m_2d8 = a;
}

// FUNCTION: GAME 0x101a5ac0
int s_GAM_PL_678::FindPt(int id, c_Vector3 *out)
{
    for (unsigned int i = 0; i < m_numPts; i++) {
        if (m_pts[i].m_id == id) {
            if (out)
                *out = m_pts[i].m_pos;
            return 1;
        }
    }
    return 0;
}

// STUB: GAME 0x101a5300 branch layout (call path placed last) not reproduced
int s_GAM_PL_678::Func_101a5300()
{
    if (IsCur())
        return g_106adef0.Func_100c5e00()->m_74c;
    return 0;
}

// FUNCTION: GAME 0x101a5330
void s_GAM_PL_678::SetC6c(int v) { m_c6c = v; }

// FUNCTION: GAME 0x101a76b0
void s_GAM_PL_678::Func_101a76b0() { m_e0c = 0; }

// FUNCTION: GAME 0x101aa470
int GAM_PlScriptsTick()
{
    int ret = 0;
    for (unsigned int i = 0; i < g_numPlScripts; i++)
        if (g_plScripts[i]->DoTick())
            ret = 1;
    return ret;
}

static inline void GAM_SetPlMode(c_GAM_player **pl, unsigned int n, int mode)
{
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_PL_678 *ai = pl[i]->m_678;
        if (ai) {
            ai->ClearCC4();
            ai->ResetState4();
            ai->SetMode(mode, NULL);
        }
    }
}

// FUNCTION: GAME 0x101abe50
void GAM_SetPlMode5(c_GAM_player **pl, unsigned int n) { GAM_SetPlMode(pl, n, 5); }

// FUNCTION: GAME 0x101abf50
void GAM_SetPlMode0(c_GAM_player **pl, unsigned int n) { GAM_SetPlMode(pl, n, 0); }

// FUNCTION: GAME 0x101abea0
void GAM_SetPlMode2(c_GAM_player **pl, unsigned int n) { GAM_SetPlMode(pl, n, 2); }

// FUNCTION: GAME 0x101abef0
void GAM_SetPlFollowCur(c_GAM_player **pl, unsigned int n)
{
    if (!g_curPlayer)
        return;
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_PL_678 *ai = pl[i]->m_678;
        if (ai)
            ai->Follow(g_curPlayer);
    }
}

// STUB: GAME 0x101abd50 register allocation (edi/esi swapped)
void GAM_ResetGroupPts(c_GAM_player *pl)
{
    c_GAM_player *buf[32];
    unsigned int n = 32;
    pl->Func_1017b720(buf, &n, 1);
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_PL_678 *ai = buf[i]->m_678;
        if (ai)
            ai->ResetPts();
    }
}

struct s_GAM_pos {
    c_Vector3 m_pos;                // +0x00

    float Dist2(c_Vector3 v);                       // 0x10193cb0
};

// FUNCTION: GAME 0x10193cb0
float s_GAM_pos::Dist2(c_Vector3 v)
{
    c_Vector3 d = m_pos - v;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

struct s_GAM_plRef {
    void SetFlag80000();                            // 0x100cdf60
    void ClrFlag80000();                            // 0x100cdf80
    c_GAM_player *Get();                            // 0x100cdfa0
    int IsOther();                                  // 0x100cdfb0
    void Func_100cdfd0();                           // 0x100cdfd0

    int m_type;                     // +0x00
    c_GAM_player *m_pl;             // +0x04
};

// FUNCTION: GAME 0x100cdf60
void s_GAM_plRef::SetFlag80000()
{
    if (m_type == 1 && m_pl != g_curPlayer) {
        m_pl->m_c8 |= 0x80000;
        Func_100cdfd0();
    }
}

// FUNCTION: GAME 0x100cdf80
void s_GAM_plRef::ClrFlag80000()
{
    if (m_type == 1 && m_pl != g_curPlayer) {
        m_pl->m_c8 &= ~0x80000;
        Func_100cdfd0();
    }
}

// FUNCTION: GAME 0x100cdfa0
c_GAM_player *s_GAM_plRef::Get()
{
    if (m_type == 1)
        return m_pl;
    return NULL;
}

// FUNCTION: GAME 0x100cdfb0
int s_GAM_plRef::IsOther()
{
    if (m_type == 1 && m_pl != g_curPlayer)
        return 1;
    return 0;
}

// GLOBAL: GAME 0x106c2bf0
void *g_106c2bf0;

// FUNCTION: GAME 0x100ce550
void GAM_100ce550()
{
    if (g_106c2bf0) {
        HeapFree(g_heap, 0, g_106c2bf0);
        g_106c2bf0 = NULL;
    }
}

// GLOBAL: GAME 0x106c2bf4
int g_106c2bf4;

// FUNCTION: GAME 0x100d1410
void GAM_100d1410() { g_106c2bf4 = 0; }

struct s_GAM_d17a0 {
    void Clear();                                   // 0x100d17a0

    int m_00;
    unsigned char _04[0x100];
    int m_104;                      // +0x104
};

// FUNCTION: GAME 0x100d17a0
void s_GAM_d17a0::Clear()
{
    m_00 = 0;
    m_104 = 0;
}

class c_GAM_nop3 {
public:
    void Func_100d17c0(int a, int b, int c);        // 0x100d17c0
};

// FUNCTION: GAME 0x100d17c0
void c_GAM_nop3::Func_100d17c0(int a, int b, int c) {}

// GLOBAL: GAME 0x106b4608
int g_106b4608[0x2ac0];
// GLOBAL: GAME 0x106c1930
int g_106c1930[0xab];

// FUNCTION: GAME 0x100d1f60
void GAM_100d1f60()
{
    memset(g_106b4608, 0, sizeof(g_106b4608));
    memset(g_106c1930, 0, sizeof(g_106c1930));
}

// GLOBAL: GAME 0x106ae1e8
int g_106ae1e8;

// FUNCTION: GAME 0x100d22d0
int GAM_100d22d0(int v)
{
    int old = g_106ae1e8;
    g_106ae1e8 = v;
    return old;
}

struct s_GAM_d2dd0 {
    void Clear0c();                                 // 0x100d2dd0

    unsigned char _00[0xc];
    int m_0c;                       // +0x0c
};

// FUNCTION: GAME 0x100d2dd0
void s_GAM_d2dd0::Clear0c() { m_0c = 0; }

// GLOBAL: GAME 0x10718570
int g_10718570[0xe0];

// FUNCTION: GAME 0x100d3eb0
void GAM_100d3eb0() { memset(g_10718570, 0, sizeof(g_10718570)); }

class c_GAM_6c7768 {
public:
    void Func_100d7780();                           // 0x100d7780
};

// GLOBAL: GAME 0x106c7768
c_GAM_6c7768 g_106c7768;
// GLOBAL: GAME 0x10718a58
int g_10718a58;

// FUNCTION: GAME 0x100d8be0
void GAM_100d8be0()
{
    g_10718a58 = 0;
    g_106c7768.Func_100d7780();
}

void GAM_100d62c0();                                // 0x100d62c0

// FUNCTION: GAME 0x100d8d40
void GAM_100d8d40() { GAM_100d62c0(); }

struct s_GAM_d9940 {
    float Get14();                                  // 0x100d9940
    float Get14Or1();                               // 0x100d9950

    unsigned char _00[0x14];
    float m_14;                     // +0x14
    unsigned char _18[0x8];
    int m_20;                       // +0x20
};

// FUNCTION: GAME 0x100d9940
float s_GAM_d9940::Get14() { return m_14; }

// FUNCTION: GAME 0x100d9950
float s_GAM_d9940::Get14Or1()
{
    if (m_20)
        return m_14;
    return 1.0f;
}

struct s_GAM_heapNod {
    void *m_mem;                    // +0x00
    s_NOD *m_nod;                   // +0x04
};

// GLOBAL: GAME 0x106c61d8
s_GAM_heapNod g_106c61d8[65];

// FUNCTION: GAME 0x100d9eb0
void GAM_100d9eb0() { memset(g_106c61d8, 0, sizeof(g_106c61d8)); }

// FUNCTION: GAME 0x100dd1a0
void GAM_Yield() { Sleep(0); }

struct s_GAM_f4a0 {
    void Reset();                                   // 0x1013f4a0

    int m_00;
};

// FUNCTION: GAME 0x1013f4a0
void s_GAM_f4a0::Reset()
{
    m_00 = 0;
    if (g_curPlayer)
        g_curPlayer->m_c8 |= 4;
}

// GLOBAL: GAME 0x106bf108
unsigned char g_106bf108[1];

// FUNCTION: GAME 0x100d1420
void GAM_100d1420()
{
    GAM_SAV_Extend(&g_106c2bf4, 4);
    if (g_106c2bf4)
        GAM_SAV_Extend(g_106bf108, g_106c2bf4 * 20);
}

// FUNCTION: GAME 0x100d1450
void GAM_100d1450(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&g_106c2bf4, buf, pos, 4);
    if (g_106c2bf4)
        GAM_SAV_Get(g_106bf108, buf, pos, g_106c2bf4 * 20);
}

// GLOBAL: GAME 0x102039a4
int g_102039a4;
// GLOBAL: GAME 0x106c2bfc
float g_106c2bfc;
// GLOBAL: GAME 0x106b4500
float g_106b4500;
// GLOBAL: GAME 0x106c2c00
float g_106c2c00;

// FUNCTION: GAME 0x100d1f80
void GAM_100d1f80()
{
    g_106ae1e8 = g_102039a4 = 0xaaaaaaaa;
    g_106c2bfc = 0.0f;
    g_106b4500 = 0.0f;
    g_106c2c00 = 0.0f;
}

// GLOBAL: GAME 0x106b4538
void *g_106b4538;
// GLOBAL: GAME 0x106ae1f4
int g_106ae1f4;

// FUNCTION: GAME 0x100cf1e0
void GAM_100cf1e0()
{
    g_106ae1f4 = 0;
    if (g_106b4538) {
        HeapFree(g_heap, 0, g_106b4538);
        g_106b4538 = NULL;
    }
}

struct s_GAM_cfb00e {
    unsigned char _00[0x10];
    int m_10;                       // +0x10
};

struct s_GAM_cfb00 {
    s_GAM_cfb00e *Find(int v);                      // 0x100cfb00

    unsigned char _00[0xc];
    unsigned int m_num;             // +0x0c
    s_GAM_cfb00e **m_items;         // +0x10
};

// FUNCTION: GAME 0x100cfb00
s_GAM_cfb00e *s_GAM_cfb00::Find(int v)
{
    for (unsigned int i = 0; i < m_num; i++)
        if (m_items[i]->m_10 == v)
            return m_items[i];
    return NULL;
}

struct s_GAM_d32c0 {
    void Func_100d32c0();                           // 0x100d32c0

    unsigned char _00[0x10];
};

struct s_GAM_d3380 {
    void Extend();                                  // 0x100d3380

    unsigned int m_num;             // +0x00
    s_GAM_d32c0 *m_items;           // +0x04
};

// FUNCTION: GAME 0x100d3380
void s_GAM_d3380::Extend()
{
    GAM_SAV_Extend(this, 4);
    for (unsigned int i = 0; i < m_num; i++)
        m_items[i].Func_100d32c0();
}

struct s_GAM_d3b70 {
    void Remove(int v);                             // 0x100d3b70

    unsigned char _00[0x84];
    unsigned int m_num;             // +0x84
    int m_ids[1];                   // +0x88
};

// FUNCTION: GAME 0x100d3b70
void s_GAM_d3b70::Remove(int v)
{
    for (unsigned int i = 0; i < m_num; i++)
        if (m_ids[i] == v)
            m_ids[i] = 0;
}

struct s_GAM_b9d0 {
    void Free94();                                  // 0x1011b9d0

    unsigned char _00[0x94];
    void *m_94;                     // +0x94
};

// FUNCTION: GAME 0x1011b9d0
void s_GAM_b9d0::Free94()
{
    if (m_94) {
        HeapFree(g_heap, 0, m_94);
        m_94 = NULL;
    }
}

struct s_GAM_363f0 {
    void Reset();                                   // 0x101363f0

    unsigned char _00[0x24];
    int m_24;                       // +0x24
    int m_28;                       // +0x28
    void *m_2c;                     // +0x2c
    int m_30[3];                    // +0x30
};

// FUNCTION: GAME 0x101363f0
void s_GAM_363f0::Reset()
{
    if (m_2c) {
        HeapFree(g_heap, 0, m_2c);
        m_2c = NULL;
    }
    memset(&m_24, 0, 24);
}

struct s_GAM_f4c0 {
    void Reset();                                   // 0x1013f4c0

    unsigned long _00;
    int m_04, m_08;
    void *m_0c;
    int m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c;
};

// FUNCTION: GAME 0x1013f4c0
void s_GAM_f4c0::Reset()
{
    if (m_0c) {
        HeapFree(g_heap, 0, m_0c);
        m_0c = NULL;
    }
    m_04 = 0;
    m_08 = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_1c = 0;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_2c = 0;
}

class c_GAM_mwp {
public:
    void Init(int a);                               // 0x101cf310
    void Release();                                 // 0x101cf640

    unsigned char _00[0x8];
    char m_name[0x9c];              // +0x08
    int m_a4;                       // +0xa4
    unsigned char _a8[0x20];
    short m_c8;                     // +0xc8
    unsigned char _ca[0x6];
};

// GLOBAL: GAME 0x1082e494
c_GAM_mwp *g_mwp[1];
// GLOBAL: GAME 0x1083034c
unsigned int g_numMwp;

// FUNCTION: GAME 0x101d0ae0
c_GAM_mwp *GAM_MWP_Create(int a)
{
    c_GAM_mwp *p = (c_GAM_mwp *)HeapAlloc(g_heap, 0, sizeof(c_GAM_mwp));
    g_mwp[g_numMwp] = p;
    p->Init(a);
    g_numMwp++;
    return g_mwp[g_numMwp - 1];
}

// FUNCTION: GAME 0x101d0b20
c_GAM_mwp *GAM_MWP_FindC8(short v)
{
    for (unsigned int i = 0; i < g_numMwp; i++)
        if (g_mwp[i]->m_c8 == v)
            return g_mwp[i];
    return NULL;
}

// FUNCTION: GAME 0x101d0b60
void GAM_MWP_ReleaseAll()
{
    for (unsigned int i = 0; i < g_numMwp; i++)
        g_mwp[i]->Release();
    g_numMwp = 0;
}

// FUNCTION: GAME 0x101d0d80
c_GAM_mwp *GAM_MWP_FindA4(int v)
{
    for (unsigned int i = 0; i < g_numMwp; i++)
        if (g_mwp[i]->m_a4 == v)
            return g_mwp[i];
    return NULL;
}

struct s_GAM_feda4 {
    int m[4];
};

struct s_GAM_feda {
    int m[4];                       // +0x00
    int m_10;                       // +0x10
};

// GLOBAL: GAME 0x106bf108
s_GAM_feda g_feda[8];

// FUNCTION: GAME 0x100d1320
void GAM_FEDA_Add(const int *v, int x)
{
    if (g_106c2bf4 == 8) {
        COM_message("GAM_FEDA_Add() failed");
        return;
    }
    *(s_GAM_feda4 *)g_feda[g_106c2bf4].m = *(const s_GAM_feda4 *)v;
    g_feda[g_106c2bf4].m_10 = x;
    g_106c2bf4++;
}

extern char g_107781c0[];                          // 0x107781c0

struct s_GAM_HackLog {
    void MissionInit();                             // 0x100d1750

    int m_00;                       // +0x00
    char m_name[0x100];             // +0x04
    int m_104;                      // +0x104
};

// FUNCTION: GAME 0x100d1750
void s_GAM_HackLog::MissionInit()
{
    if (m_00)
        COM_message("s_GAM_HackLog::MissionInit() warning");
    m_00 = 1;
    m_104 = 0;
    strcpy(m_name, g_107781c0);
}

struct s_GAM_cp {
    int m[4];
};

class c_GAM_PLAY_group_ai {
public:
    void CP_Add(const s_GAM_cp *cp);                // 0x100c84e0

    unsigned char _00[0x324];
    s_GAM_cp m_cps[0x40];           // +0x324
    unsigned int m_numCps;          // +0x724
};

// FUNCTION: GAME 0x100c84e0
void c_GAM_PLAY_group_ai::CP_Add(const s_GAM_cp *cp)
{
    if (m_numCps < 0x40) {
        m_cps[m_numCps] = *cp;
        m_numCps++;
        return;
    }
    COM_message("c_GAM_PLAY_group_ai::CP_Add: Limit reached");
}

struct s_GAM_eqpOwner {
    unsigned char _00[0x378];
    c_ISKE *m_iske;                 // +0x378
};

struct s_GAM_eqpAtt {
    void Release();                                 // 0x100ce2e0
    void Reset();                                   // 0x100cdbf0
    void Func_100cdfd0();                           // 0x100cdfd0
    void Detach(s_GAM_eqpOwner *pl);                // 0x100cdc50
    void OnPlayer(s_GAM_eqpOwner *pl);              // 0x100cdcc0
    void Load(char *buf, unsigned int *pos);        // 0x100ce360

    int m_00;                       // +0x00
    s_GAM_eqpOwner *m_owner;        // +0x04
    int m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24;
    s_NOD *m_nod;                   // +0x28
    void *m_eqp;                    // +0x2c
};

// FUNCTION: GAME 0x100ce2e0
void s_GAM_eqpAtt::Release()
{
    if (m_nod) {
        ISKE_RemAttObjExt(m_owner->m_iske, m_nod, m_eqp);
        BES_ReleaseNOD(m_nod);
        m_nod = NULL;
        EQP_Release(m_eqp);
        m_eqp = NULL;
    }
}

// FUNCTION: GAME 0x100cdbf0
void s_GAM_eqpAtt::Reset()
{
    m_00 = 0;
    if (m_nod) {
        ISKE_RemAttObjExt(m_owner->m_iske, m_nod, m_eqp);
        BES_ReleaseNOD(m_nod);
        m_nod = NULL;
        EQP_Release(m_eqp);
        m_eqp = NULL;
    }
    m_18 = 0;
    m_owner = NULL;
    m_08 = 0;
    m_0c = 0;
    m_10 = 0;
    m_1c = 0;
    m_20 = 0;
    m_24 = 0;
}

// FUNCTION: GAME 0x100d9ed0
void GAM_100d9ed0()
{
    for (s_NOD **q = &g_106c61d8[0].m_nod; q <= &g_106c61d8[64].m_nod; q += 2) {
        if (q[-1]) {
            HeapFree(g_heap, 0, q[-1]);
            q[-1] = NULL;
        }
        if (*q) {
            XBES_Remove_Scene(*q);
            BES_ReleaseNOD(*q);
            *q = NULL;
        }
    }
}

struct s_GAM_nod12 {
    void Func_100d9f90();                           // 0x100d9f90

    s_NOD *m_nod;                   // +0x00
    int m_04;                       // +0x04
    float m_t;                      // +0x08
};

// GLOBAL: GAME 0x106c3128
s_GAM_nod12 g_106c3128[1];
// GLOBAL: GAME 0x1071ba90
unsigned int g_1071ba90;

// FUNCTION: GAME 0x100da500
void GAM_TickTimedNods(float dt)
{
    for (unsigned int i = 0; i < g_1071ba90; i++) {
        if ((g_106c3128[i].m_t -= dt) <= 0.0f) {
            BES_ReleaseNOD(g_106c3128[i].m_nod);
            g_1071ba90--;
            g_106c3128[i] = g_106c3128[g_1071ba90];
            i--;
        }
    }
}

// FUNCTION: GAME 0x100da580
void GAM_100da580()
{
    for (unsigned int i = 0; i < g_1071ba90; i++)
        BES_ReleaseNOD(g_106c3128[i].m_nod);
    g_1071ba90 = 0;
}

// FUNCTION: GAME 0x100da5d0
void GAM_100da5d0()
{
    COM_EXCP_SetProc(0, 0x49e4f7d);
    for (unsigned int i = 0; i < g_1071ba90; i++)
        g_106c3128[i].Func_100d9f90();
    COM_EXCP_SetProc(0, 0x49e4fdf);
}

struct s_GAM_txtItem {
    int m_id;                       // +0x00
    int m_04;                       // +0x04
    unsigned short *m_text;         // +0x08
};

// FUNCTION: GAME 0x100d1c00
int GAM_GetTxtItems4(s_GAM_txtItem *out, unsigned int *n)
{
    if (*n < 4) {
        *n = 4;
        return 0;
    }
    for (unsigned int i = 0; i < 4; i++) {
        out[i].m_id = i;
        out[i].m_04 = 0;
        out[i].m_text = WTXT_Get(0x88e + i);
    }
    *n = 4;
    return 1;
}

// FUNCTION: GAME 0x101d0d30
c_GAM_mwp *GAM_MWP_Find(char *name)
{
    for (unsigned int i = 0; i < g_numMwp; i++)
        if (COM_TXT_strings_same(g_mwp[i]->m_name, name))
            return g_mwp[i];
    return NULL;
}

// FUNCTION: GAME 0x101a4270
void s_GAM_PL_678::EnterHeli(c_COM_Heli *h, int a)
{
    c_Vector3 v;
    m_250 = 2;
    m_254 = h;
    m_258 = a;
    if (COM_HELI_GetWorldEntryPos(h, a, &v))
        m_e8c = (m_owner->m_d0 - v).Length() * 1.5f;
    else
        m_e8c = 30.0f;
}

// FUNCTION: GAME 0x101a41c0
void s_GAM_PL_678::EnterCar(c_COM_Car *c, int a, s_GAM_vec4 *t)
{
    m_254 = c;
    m_250 = 1;
    m_258 = a;
    if (t) {
        m_25c = *t;
    } else {
        m_25c.p = m_owner->m_d0;
        m_25c.w = 999999.0f;
    }
}

// STUB: GAME 0x101a38e0 m_owner load hoisted above the x87 block
void s_GAM_PL_678::Func_101a38e0(int a, int b)
{
    if (m_27c == 1) {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        Func_101a4040();
        m_23c = a;
        m_b40 = b;
        m_b3c = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 3.0f + 8.0f;
        m_owner->m_774 = 2;
        m_owner->m_778 = 0;
    }
}

extern c_ISKE *g_1080365c;

// STUB: GAME 0x101c6c60 register allocation in first ISKE call
void c_GAM_weapon::Func_101c6c60()
{
    if (m_def->m_type == 4 && (m_owner->m_c8 & 2))
        m_owner->Func_1011a6a0();
    if (m_5c) {
        m_5c = 0;
        ISKE_RemAttObjExt(g_1080365c, m_0c, m_def->m_154);
    }
    if (m_5d) {
        m_5d = 0;
        ISKE_RemAttObjExt(m_owner->m_iske, m_10, m_def->m_15c);
    }
    if (m_14 && m_60) {
        ISKE_RemAttObjExt(g_1080365c, m_14, m_def->m_164);
        m_60 = 0;
    }
}

struct s_GAM_mobj {
    int m_00;
    int m_04;
    unsigned char _08[0xc];
    int m_14;
};

extern unsigned int g_1082ed64;
extern s_GAM_mobj *g_1082cab8[1];
int GAM_10165570(int to, int a, int b);             // 0x10165570

// FUNCTION: GAME 0x101ca7f0
void c_GAM_weapon::Func_101ca7f0()
{
    if (m_def->m_type != 8)
        return;
    switch (m_c0) {
    case 2: {
        m_c0 = 0;
        int id = m_owner->m_10c->m_00;
        for (unsigned int i = 0; i < g_1082ed64; i++) {
            if (g_1082cab8[i]->m_14 == id && g_1082cab8[i]->m_04 == m_c8) {
                s_GAM_mobj *o = g_1082cab8[i];
                if (o && o->m_00)
                    GAM_10165570(id, o->m_00, 0);
                break;
            }
        }
        m_c8 = 0;
        break;
    }
    }
}

extern void *g_10830024[0xa0];

// STUB: GAME 0x10199bc0 register allocation (cur in ebx, sel in edi)
void s_GAM_PL_678::Func_10199bc0()
{
    c_GAM_player *o = m_owner;
    unsigned int cur = o->m_curWeaponId;
    if (cur > 0x3a || m_c04 >= 2)
        return;
    int idx = m_c6c;
    int sel = idx;
    s_GAM_weapDef *d = (s_GAM_weapDef *)g_10830024[o->m_weaponIds[idx]];
    if (d && m_b30 < d->m_24c && o->m_weapons[1])
        sel = 1;
    if (o->m_weaponIds[sel] != cur && m_e60 > 0.0f)
        return;
    o->SelectWeapon(sel);
    m_e60 = 5.0f;
}

class c_GAM_plGroup {
public:
    int AnyOther(c_GAM_player *excl, int a, int b); // 0x100c7d90

    unsigned char _00[0xc];
    unsigned int m_count;
    c_GAM_player **m_pl;
};

// FUNCTION: GAME 0x100c7d90
int c_GAM_plGroup::AnyOther(c_GAM_player *excl, int a, int b)
{
    for (unsigned int i = 0; i < m_count; i++) {
        c_GAM_player *p = m_pl[i];
        if (p != excl && p->m_678 && p->m_678->Func_101a5ac0(a, b))
            return 1;
    }
    return 0;
}

struct s_GAM_spcEnt {
    int m_00;
    c_POS *m_04;
};

struct s_GAM_spc1c {
    unsigned char _00[0x10];
    unsigned int m_count;
    unsigned long _14;
    s_GAM_spcEnt *m_ents;
};

// FUNCTION: GAME 0x100dd150
void GAM_RenderSpecials()
{
    for (unsigned int j = 0; j < 32; j++) {
        s_GAM_spc1c *g = &((s_GAM_spc1c *)g_10718570)[j];
        for (unsigned int i = 0; i < ((s_GAM_spc1c *)g_10718570)[j].m_count; i++)
            BES_RenderSpecial(((s_GAM_spc1c *)g_10718570)[j].m_ents[i].m_04, 0x16, (s_NOD *)g, i);
    }
}

class c_GAM_ent920sub {
public:
    void Func_100c8570(c_Vector3 *pos, int a);      // 0x100c8570
};

struct s_GAM_ent920 {
    unsigned char _00[0x20];
    c_GAM_ent920sub m_20;
    unsigned char _21[0x8ff];
};

struct s_GAM_teamSlot {
    unsigned int m_count;
    s_GAM_ent920 *m_ents;
    unsigned char _08[0x14];
};

class c_GAM_teamTab {
public:
    void Func_100c5d70(c_GAM_player *p);            // 0x100c5d70
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00

    unsigned char _00[0x19c];
    s_GAM_teamSlot m_slots[1];
};

// STUB: GAME 0x100c5d70 this kept in esi vs edx (register allocation)
void c_GAM_teamTab::Func_100c5d70(c_GAM_player *p)
{
    if (!p)
        return;
    if (p->m_0c >= m_slots[p->m_08].m_count)
        return;
    s_GAM_ent920 *e = &m_slots[p->m_08].m_ents[p->m_0c];
    e->m_20.Func_100c8570(p->GetPos(), 0);
}

// FUNCTION: GAME 0x100c5e00
s_GAM_ent920 *c_GAM_teamTab::Func_100c5e00()
{
    c_GAM_player *p = g_curPlayer;
    if (!p)
        return NULL;
    if (p->m_0c >= m_slots[p->m_08].m_count)
        return NULL;
    return &m_slots[p->m_08].m_ents[p->m_0c];
}

struct s_GAM_e920 {
    void Release();                                 // 0x100c7280
    unsigned char _00[0x920];
};

class c_GAM_e920List {
public:
    void Free();                                    // 0x100c6ea0

    int m_00;
    int m_04;
    void *m_08;
    unsigned int m_0c;
    s_GAM_e920 *m_10;
};

// FUNCTION: GAME 0x100c6ea0
void c_GAM_e920List::Free()
{
    if (m_08) {
        HeapFree(g_heap, 0, m_08);
        m_08 = NULL;
    }
    m_04 = 0;
    m_00 = 0;
    for (unsigned int i = 0; i < m_0c; i++)
        m_10[i].Release();
    if (m_10) {
        HeapFree(g_heap, 0, m_10);
        m_10 = NULL;
    }
    m_0c = 0;
}

extern int g_1020da7c;

// FUNCTION: GAME 0x100cdc50
void s_GAM_eqpAtt::Detach(s_GAM_eqpOwner *pl)
{
    if (g_1020da7c != 2)
        return;
    if (m_00 == 1 && m_owner == pl) {
        if (m_nod) {
            ISKE_RemAttObjExt(m_owner->m_iske, m_nod, m_eqp);
            BES_ReleaseNOD(m_nod);
            m_nod = NULL;
            EQP_Release(m_eqp);
            m_eqp = NULL;
        }
        m_00 = 0;
    }
    Func_100cdfd0();
}

struct s_REN_VideoOpt {
    unsigned char _00[0x1c];
    float m_1c;                     // +0x1c
    unsigned char _20[0x18];
    float m_38;                     // +0x38
};

struct s_GAM_glowEnt {
    unsigned int m_00;
    int m_04;
    int m_08;
    s_NOD *m_0c;                    // +0x0c
    unsigned char _10[0x28];
    int m_38;                       // +0x38
};

extern s_GAM_glowEnt **g_106ad2a8;
// GLOBAL: GAME 0x106aff10
unsigned int g_106aff10;

// FUNCTION: GAME 0x100cc860
void GAM_RenderGlows()
{
    REN_GetVideoOpt()->m_38 = REN_GetVideoOpt()->m_1c * REN_GetVideoOpt()->m_1c;
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_glowEnt *e = g_106ad2a8[i];
        if (!(e->m_00 & 2) && e->m_38)
            BES_RenderNOD(e->m_0c, 0xcffadc);
    }
    REN_GetVideoOpt()->m_38 = 1.0f;
}

struct s_GAM_dynamo {
    unsigned char _00[0xc];
    int m_0c;
    unsigned char _10[0x15c];
};

struct s_GAM_physEnt {
    unsigned char _00[0x18];
    c_PHS_do *m_18;
};

// FUNCTION: GAME 0x100d16e0
void GAM_StopAllPhys()
{
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_dynamo d;
        PHS_GetObjectKinetics(((s_GAM_physEnt *)g_106ad2a8[i])->m_18, (c_PHS_dynamo *)&d);
        d.m_0c = 0;
        PHS_SetObjectKinetics(((s_GAM_physEnt *)g_106ad2a8[i])->m_18, (c_PHS_dynamo *)&d);
    }
}

class c_GAM_7793b0 {
public:
    void Send(int to, void *msg, int len, int flags); // 0x10149c80
};

extern c_GAM_7793b0 g_107793b0;

class c_GAM_srvSlot {
public:
    void Leave(int id, const char *name);           // 0x100d3a20

    unsigned char _00[0x6e];
    char m_6e[0x14];                // +0x6e
    unsigned char _82[2];
    unsigned int m_84;              // +0x84
    int m_88[1];                    // +0x88
};

// FUNCTION: GAME 0x100d3a20
void c_GAM_srvSlot::Leave(int id, const char *name)
{
    unsigned int i;
    for (i = 0; i < m_84; i++) {
        if (m_88[i] == id) {
            m_88[i] = 0;
            break;
        }
    }
    for (i = 0; i < 0x14; i++)
        if (name[i] != m_6e[i])
            break;
    if (i != 0x14) {
        char m = 0x1c;
        g_107793b0.Send(id, &m, 1, 0);
    }
}

struct s_GAM_idList {
    unsigned int m_count;
    unsigned char _04[8];
    int *m_ids;

    int Find(int id)
    {
        for (unsigned int i = 0; i < m_count; i++)
            if (m_ids[i] == id)
                return i;
        return -1;
    }
};

class c_GAM_follow {
public:
    c_GAM_player *GetLeader(c_GAM_player *p);       // 0x100c81a0

    unsigned char _00[0xc];
    unsigned int m_num;             // +0x0c
    c_GAM_player **m_pl;            // +0x10
    unsigned char _14[0x890];
    s_GAM_idList m_8a4;             // +0x8a4
    unsigned char _8b4[4];
    s_GAM_idList m_8b8;             // +0x8b8
};

// FUNCTION: GAME 0x100c81a0
c_GAM_player *c_GAM_follow::GetLeader(c_GAM_player *p)
{
    s_GAM_idList *l = p->m_678->m_238 == 2 ? &m_8a4 : &m_8b8;
    int id = p->m_10;
    unsigned int idx = l->Find(id);
    if (idx && idx < l->m_count) {
        int prev = l->m_ids[idx - 1];
        for (unsigned int i = 0; i < m_num; i++)
            if (m_pl[i]->m_10 == prev)
                return m_pl[i];
    }
    return NULL;
}

struct s_GAM_wnode2 {
    unsigned char _00[0x58];
    unsigned int m_58;
    unsigned char _5c[0xc];
    unsigned int m_num;
    s_GAM_wnode2 **m_kids;
};

// FUNCTION: GAME 0x10079fb0
void GAM_10079fb0(s_GAM_wnode2 *n)
{
    n->m_58 &= ~0x8000;
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_10079fb0(n->m_kids[i]);
}

// FUNCTION: GAME 0x100cd590
s_GAM_glowEnt *GAM_GlowFind(int id)
{
    for (unsigned int i = 0; i < g_106aff10; i++)
        if (g_106ad2a8[i]->m_04 == id)
            return g_106ad2a8[i];
    return NULL;
}

// FUNCTION: GAME 0x100cd5d0
int GAM_GlowFindB(int v)
{
    for (unsigned int i = 0; i < g_106aff10; i++)
        if (g_106ad2a8[i]->m_08 == v)
            return g_106ad2a8[i]->m_04;
    return 0;
}

void GAM_100cc760(int id, int a, int b);            // 0x100cc760

// FUNCTION: GAME 0x100cc8d0
void GAM_GlowPurge()
{
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_glowEnt *e = g_106ad2a8[i];
        if (!(e->m_00 & 1)) {
            GAM_100cc760(e->m_04, 0, 0);
            i--;
        }
    }
}

// FUNCTION: GAME 0x100cdcc0
void s_GAM_eqpAtt::OnPlayer(s_GAM_eqpOwner *pl)
{
    if (g_1020da7c == 2) {
        if (m_00 == 1)
            COM_message("c_GAM_Radio::OnPlayer: reinit");
        m_00 = 1;
        m_owner = pl;
        Func_100cdfd0();
    }
}

// FUNCTION: GAME 0x100ce360
void s_GAM_eqpAtt::Load(char *buf, unsigned int *pos)
{
    m_00 = 0;
    m_0c = *(int *)(buf + *pos);
    *pos += 4;
    m_10 = *(int *)(buf + *pos);
    *pos += 4;
    m_14 = *(int *)(buf + *pos);
    *pos += 4;
}

struct s_GAM_netCl {
    unsigned char _00[4];
    int m_04;
};

struct s_GAM_netOwn {
    int m_id;
    unsigned char _04[0xf0];
    s_GAM_netCl *m_f4;
};

class c_GAM_netPing {
public:
    void Tick();                                    // 0x10169040

    s_GAM_netOwn *m_00;
    unsigned char _04[0xa0];
    char m_a4;
    unsigned char _a5[0x117];
    short m_1bc;
};

// FUNCTION: GAME 0x10169040
void c_GAM_netPing::Tick()
{
    char buf[0x14];
    if (g_10777d28.m_00 != 1)
        return;
    s_GAM_netOwn *o = m_00;
    if (!o || !o->m_f4 || o->m_f4->m_04 == 3)
        return;
    if (!m_1bc) {
        buf[1] = m_a4;
        buf[0] = 8;
        g_107793b0.Send(o->m_id, buf, 2, 0);
    } else {
        m_1bc--;
    }
}

struct s_GAM_msgLine {
    unsigned short m_txt[100];
    unsigned long _c8;
    int m_cc;
    int m_d0;
    int m_d4;
    int m_d8;
};

// GLOBAL: GAME 0x107414c8
s_GAM_msgLine g_107414c8[500];
// GLOBAL: GAME 0x10777474
unsigned int g_10777474;

unsigned int GAM_101d7632(const unsigned short *s);    // 0x101d7632
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8

// FUNCTION: GAME 0x10122ba0
int GAM_AddMsgLine(int a1, int a2, unsigned long id, int a4, int a5)
{
    if (g_10777474 + 1 < 500) {
        unsigned short *s = WTXT_Get(id);
        if (s && GAM_101d7632(s) < 100) {
            GAM_101d75d8(g_107414c8[g_10777474].m_txt, s);
            g_107414c8[g_10777474].m_cc = a4;
            g_107414c8[g_10777474].m_d4 = a1;
            g_107414c8[g_10777474].m_d8 = a2;
            g_107414c8[g_10777474].m_d0 = a5;
            g_10777474++;
            return 0;
        }
        return -2;
    }
    return -1;
}

// FUNCTION: GAME 0x10122c50
int GAM_AddMsgLineA(int a1, int a2, char *str, int a4, int a5)
{
    if (g_10777474 + 1 < 500) {
        if (str && strlen(str) < 100) {
            GAM_101d75d8(g_107414c8[g_10777474].m_txt, UNI_AnsiToUniBuf(str, 0));
            g_107414c8[g_10777474].m_cc = a4;
            g_107414c8[g_10777474].m_d4 = a1;
            g_107414c8[g_10777474].m_d8 = a2;
            g_107414c8[g_10777474].m_d0 = a5;
            g_10777474++;
            return 0;
        }
        return -2;
    }
    return -1;
}

struct s_GAM_wAmmo {
    short m_type;
    unsigned char _02[0x32];
};

struct s_GAM_wDefA {
    unsigned char _00[0xa8];
    short m_clip;
    s_GAM_wAmmo m_ammo[2];
};

struct s_GAM_ammoMax {
    short _00;
    short m_max;
};

extern s_GAM_ammoMax g_1082f958[];

struct s_GAM_invSlot {
    int _00;
    int m_id;
    int m_cnt;
    unsigned char _0c[8];
};

class c_GAM_pickup {
public:
    int *Func_100cb9e0();                           // 0x100cb9e0

    unsigned char _00[0x30];
    short *m_30;
};

class c_GAM_ammoInv {
public:
    void Reload(int slot);                          // 0x10168670
    void AddAmmo(c_GAM_pickup *w);                  // 0x10168da0

    s_GAM_netOwn *m_00;
    unsigned char _04[0x190];
    short m_ammo[32];
};

// STUB: GAME 0x10168670 min() compares need instead of a copy
void c_GAM_ammoInv::Reload(int slot)
{
    if (g_10777d28.m_00 != 1)
        return;
    if (!m_00 || !m_00->m_f4 || m_00->m_f4->m_04 == 3)
        return;
    s_GAM_invSlot *s = &((s_GAM_invSlot *)this)[slot];
    if (!s->m_id)
        return;
    s_GAM_wDefA *d = (s_GAM_wDefA *)g_10830024[s->m_id];
    if (!d)
        return;
    int need = d->m_clip;
    int type = d->m_ammo[0].m_type;
    int have = m_ammo[type];
    int take = need;
    if (take > have)
        take = have;
    int cur = s->m_cnt;
    if (cur + take > need * 2)
        take = need * 2 - cur;
    s->m_cnt = cur + take;
    m_ammo[type] -= take;
}

// FUNCTION: GAME 0x10168da0
void c_GAM_ammoInv::AddAmmo(c_GAM_pickup *w)
{
    if (g_10777d28.m_00 != 1)
        return;
    if (!m_00 || !m_00->m_f4 || m_00->m_f4->m_04 == 3)
        return;
    s_GAM_wDefA *d = (s_GAM_wDefA *)g_10830024[*w->Func_100cb9e0()];
    for (unsigned int k = 0; k < 2; k++) {
        short a = d->m_ammo[k].m_type;
        if (a) {
            m_ammo[a] += w->m_30[k];
            if (m_ammo[a] > g_1082f958[a].m_max)
                m_ammo[a] = g_1082f958[a].m_max;
        }
    }
}

struct s_GAM_aiItem {
    int _00;
    int _04;
    int m_08;
    unsigned int m_0c;
    int _10;
    int m_14;
};

class c_GAM_aiMask {
public:
    int Accepts(s_GAM_aiItem *it);                  // 0x101928c0

    int _00;
    int _04;
    unsigned int m_08;
};

// FUNCTION: GAME 0x101928c0
int c_GAM_aiMask::Accepts(s_GAM_aiItem *it)
{
    if (!it)
        return 0;
    unsigned int f = 0;
    switch (it->m_14) {
    case 1:
        f = 1;
        break;
    case 2:
        f = 4;
        break;
    case 3:
        f = 2;
        break;
    case 4:
        f = 8;
        break;
    }
    unsigned int b = 0;
    switch (it->m_08) {
    case 0:
        if (it->m_0c < 4)
            b = 0x10 << it->m_0c;
        break;
    case 1:
        if (it->m_0c < 4)
            b = 0x100 << it->m_0c;
        break;
    case 2:
        if (it->m_0c < 4)
            b = 0x1000 << it->m_0c;
        break;
    }
    return ((b | f) & m_08) != 0;
}

class c_GAM_aiCfg {
public:
    void Init(int a);                               // 0x101941a0

    float m_00, m_04, m_08, m_0c, m_10, m_14;
    int m_18;
    float m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c;
    float m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c;
    float m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c;
};

// STUB: GAME 0x101941a0 fpu ops interleaved with stores differently
void c_GAM_aiCfg::Init(int a)
{
    m_08 = 0.2f;
    m_14 = 0.2f;
    m_00 = 120.0f;
    m_04 = 2.0f;
    m_0c = 1.0f;
    m_10 = 0.5f;
    m_18 = 1;
    m_1c = 1.0f;
    m_20 = 2.5f;
    m_24 = 3.5f;
    m_28 = 1.0f;
    m_2c = 1.0f;
    m_30 = 1000.0f;
    m_34 = 10.0f;
    m_38 = 2.5f;
    m_3c = 1.0f;
    int r = rand();
    m_44 = 1.0f;
    m_48 = 1.0f;
    m_50 = 1.0f;
    m_54 = 0.5f;
    m_70 = 0.5f;
    m_74 = 0.5f;
    m_7c = 0.5f;
    m_4c = 0.0f;
    m_58 = 0.3f;
    m_5c = 0.0f;
    m_40 = (r * 6.1037019e-05f - 1.0f) * 8.0f + 20.0f;
    m_60 = 0.0f;
    m_64 = 0.0f;
    m_68 = 0.7f;
    m_6c = 0.1f;
    m_78 = 2.0f;
}

struct s_GAM_memEnt {
    c_Vector3 m_pos;
    void *m_ent;
    int _10;
    int _14;
    int m_18;
    int _1c;
};

struct s_GAM_memSrc {
    unsigned char _00[0xd0];
    c_Vector3 m_d0;
};

class c_GAM_aiMemory {
public:
    void Remove(s_GAM_memSrc *e);                   // 0x10193240

    unsigned char _00[0xc];
    unsigned int m_0c;
    unsigned char _10[8];
    s_GAM_memEnt m_e[64];
    unsigned char _818[4];
    s_GAM_memSrc *m_81c;
};

// STUB: GAME 0x10193240 original keeps zero in ebx
void c_GAM_aiMemory::Remove(s_GAM_memSrc *e)
{
    unsigned int i;
    for (i = 0; i < m_0c; i++) {
        if (m_e[i].m_ent == e) {
            m_e[i].m_ent = 0;
            m_e[i].m_18 = 0;
            break;
        }
    }
    c_Vector3 p = e->m_d0;
    for (i = 0; i < m_0c; i++) {
        s_GAM_memEnt *s = &m_e[i];
        if (!s->m_ent) {
            c_Vector3 q = s->m_pos;
            float dx = p.x - q.x;
            float dy = p.y - q.y;
            if (dy * dy + dx * dx < 2.25f)
                s->m_18 = 0;
        }
    }
    if (m_81c == e)
        m_81c = 0;
}

// FUNCTION: GAME 0x100da620
void GAM_SaveHeapNods()
{
    unsigned int i = 0x40;
    GAM_SAV_Extend(&i, 4);
    for (i = 0; i <= 0x40; i++) {
        unsigned int len;
        char *s = (char *)g_106c61d8[i].m_mem;
        if (s) {
            len = strlen(s) + 1;
            GAM_SAV_Extend(&len, 4);
            GAM_SAV_Extend(g_106c61d8[i].m_mem, len);
        } else {
            len = 0;
            GAM_SAV_Extend(&len, 4);
        }
    }
}

struct s_GAM_ldEnt {
    c_Vector3 m_pos;                // +0x00
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
};

class c_GAM_ldObj {
public:
    void Load(char *buf, unsigned long &pos);

    int m_00;                       // +0x00
    c_Vector3 m_04;                 // +0x04
    int m_10, m_14, m_18, m_1c, m_20; // +0x10
    unsigned int m_24;              // +0x24
    s_GAM_ldEnt m_28[1];            // +0x28
};

// FUNCTION: GAME 0x100d0ab0
void c_GAM_ldObj::Load(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(&m_04, buf, pos, 0xc);
    GAM_SAV_Get(&m_10, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    GAM_SAV_Get(&m_18, buf, pos, 4);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    GAM_SAV_Get(&m_24, buf, pos, 4);
    for (unsigned int i = 0; i < m_24; i++) {
        GAM_SAV_Get(&m_28[i].m_pos, buf, pos, 0xc);
        GAM_SAV_Get(&m_28[i].m_0c, buf, pos, 4);
    }
}

struct s_GAM_ldScrEnt {
    unsigned char _00[8];
    char m_name[0x70];              // +0x08
    int m_78;                       // +0x78
};

class c_GAM_entSlots {
public:
    s_GAM_ldScrEnt *FindInSlot(unsigned int idx, int a, int b); // 0x1004a1f0
};

extern c_GAM_entSlots g_1022fc70;
extern void *g_1022fc90;
void GAM_PLAY_Scene_HSCR_JustLoaded(s_GAM_ldScrEnt *s); // 0x100cfb40

// FUNCTION: GAME 0x101b88b0
void GAM_SAV_EntScriptsLoad(char *buf, unsigned long &pos)
{
    while (*(int *)(buf + pos)) {
        {
            int id;
            int v[2];
            long len;
            GAM_SAV_Get(&id, buf, pos, 4);
            GAM_SAV_Get(v, buf, pos, 8);
            GAM_SAV_Get(&len, buf, pos, 4);
            s_GAM_ldScrEnt *e;
            if (g_1022fc90 && (e = g_1022fc70.FindInSlot(id, v[0], v[1])) != NULL) {
                LG(3, "load script for: %s", e->m_name);
                if (e->m_78) {
                    long r = SCR_LoadScriptGlobals(e->m_78, buf + pos);
                    if (r != len)
                        COM_message("GAM_SAV_EntScriptsLoad()\nSCR_LoadScriptGlobals() failed [ %d / %d ]", r, len);
                    GAM_PLAY_Scene_HSCR_JustLoaded(e);
                } else
                    COM_message("GAM_SAV_EntScriptsLoad()\nEntity without script: %s", e->m_name);
            } else
                COM_message("GAM_SAV_EntScriptsLoad()\nSubentity not found: %d / %d / %d", id, v[1], v[0]);
            pos += len;
        }
    }
    pos += 4;
}

int GAM_100d9da0(unsigned int i, char *name);       // 0x100d9da0

// FUNCTION: GAME 0x100da6b0
void GAM_PLB_Load(char *buf, unsigned long &pos)
{
    char tmp[0x100];
    unsigned int len;
    unsigned int i;
    GAM_100d9ed0();
    GAM_SAV_Get(&i, buf, pos, 4);
    if (i != 0x40)
        COM_message("GAM_PLB_Load() failed");
    for (i = 0; i <= 0x40; i++) {
        GAM_SAV_Get(&len, buf, pos, 4);
        if (len) {
            GAM_SAV_Get(tmp, buf, pos, len);
            GAM_100d9da0(i, tmp);
        }
    }
}

struct s_GAM_clayItem {
    int m_00;
    int m_04;
};

struct s_GAM_clayEnt {
    unsigned long m_00;
    unsigned long m_04;
    unsigned long m_08;
    float m_0c[3];
    s_GAM_clayItem *m_18;
    unsigned long m_1c;
    unsigned long m_20;
    void Get(char *buf, unsigned long &pos);       // 0x101d46d0
};

extern unsigned int g_1082ed68;
extern s_GAM_clayEnt *g_1082ed6c[1];
void GAM_101d42c0(unsigned long a, int b, int c, int d, int e); // 0x101d42c0

// GLOBAL: GAME 0x102198e0
int g_102198e0;
// GLOBAL: GAME 0x102198e4
int g_102198e4;

// FUNCTION: GAME 0x101d45f0
void GAM_Claymores_Load(char *buf, unsigned long &pos)
{
    while (g_1082ed68 > 0)
        GAM_101d42c0(g_1082ed6c[0]->m_00, 0, 0, 0, 0);
    int ver;
    GAM_SAV_Get(&ver, buf, pos, 4);
    GAM_SAV_Get(&g_1082ed68, buf, pos, 4);
    GAM_SAV_Get(&g_102198e0, buf, pos, 4);
    GAM_SAV_Get(&g_102198e4, buf, pos, 4);
    if (g_1082ed68 > 0x100) {
        COM_message("GAM_Claymores_Load() failed");
        PostQuitMessage(0);
        return;
    }
    for (unsigned int i = 0; i < g_1082ed68; i++) {
        s_GAM_clayEnt *e = (s_GAM_clayEnt *)HeapAlloc(g_heap, 0, 0x24);
        g_1082ed6c[i] = e;
        memset(e, 0, 0x24);
        e->Get(buf, pos);
    }
}

// FUNCTION: GAME 0x101d4510
void GAM_Claymores_Save()
{
    unsigned int i = 1;
    GAM_SAV_Extend(&i, 4);
    GAM_SAV_Extend(&g_1082ed68, 4);
    GAM_SAV_Extend(&g_102198e0, 4);
    GAM_SAV_Extend(&g_102198e4, 4);
    for (i = 0; i < g_1082ed68; i++) {
        s_GAM_clayEnt *e = g_1082ed6c[i];
        int v = 1;
        GAM_SAV_Extend(&v, 4);
        GAM_SAV_Extend(&e->m_00, 4);
        GAM_SAV_Extend(&e->m_04, 4);
        GAM_SAV_Extend(&e->m_08, 4);
        GAM_SAV_Extend(e->m_0c, 0xc);
        GAM_SAV_Extend(&e->m_1c, 4);
        GAM_SAV_Extend(&e->m_20, 4);
        if (e->m_18)
            v = e->m_18->m_04;
        else
            v = -1;
        GAM_SAV_Extend(&v, 4);
    }
}

struct s_GAM_svNamed {
    unsigned char _00[8];
    char m_name[1];                 // +0x08
};

class c_GAM_svObj {
public:
    void Save();

    unsigned char m_00[0x80];
    int m_80;                       // +0x80
    int m_84, m_88, m_8c;           // +0x84
    s_GAM_svNamed *m_90;            // +0x90
    int m_94, m_98;                 // +0x94
};

// FUNCTION: GAME 0x100d0260
void c_GAM_svObj::Save()
{
    if (m_80) {
        GAM_SAV_Extend(this, 0x80);
        GAM_SAV_Extend(&m_84, 4);
        GAM_SAV_Extend(&m_88, 4);
        GAM_SAV_Extend(&m_8c, 4);
        GAM_SAV_Extend(&m_94, 4);
        GAM_SAV_Extend(&m_98, 4);
        if (m_90) {
            unsigned int len = strlen(m_90->m_name) + 1;
            GAM_SAV_Extend(&len, 4);
            GAM_SAV_Extend(m_90->m_name, len);
        } else
            GAM_SAV_Extend(&m_90, 4);
    } else
        GAM_SAV_Extend(&m_80, 4);
}

struct s_GAM_wpLink {
    int m_00;
    int m_04;
    c_Vector3 m_08;
};

struct s_GAM_wpLinks {
    int m_00;
    unsigned int m_04;
    s_GAM_wpLink *m_08;
    int *m_0c;
    int *m_10;

    void Load(char *buf, unsigned long &pos);       // 0x100c9910
    void Save()
    {
        GAM_SAV_Extend(&m_00, 4);
        GAM_SAV_Extend(&m_04, 4);
        for (unsigned int i = 0; i < m_04; i++) {
            GAM_SAV_Extend(&m_08[i].m_08, 0xc);
            GAM_SAV_Extend(&m_08[i].m_00, 4);
            GAM_SAV_Extend(&m_08[i].m_04, 4);
        }
        GAM_SAV_Extend(m_0c, m_04 * 4);
        GAM_SAV_Extend(m_10, m_04 * 4);
    }
};

struct s_GAM_wpArea {
    c_Vector3 m_00;
    unsigned int m_0c;
    void *m_10;
};

struct s_GAM_wpRef {
    unsigned char _00[0x10];
    int m_10;
};

struct s_GAM_wpTgt {
    unsigned char _00[8];
    int m_08, m_0c, m_10;
};

struct s_GAM_wpSlot {
    s_GAM_wpTgt *m_00;
    c_Vector3 m_04;
    int m_10;
};

struct s_GAM_int4 {
    int v[4];
};

struct s_GAM_wpSub {
    struct s_GAM_wpNode *m_00;
    int m_04;
    c_Vector3 m_08;
    c_Vector3 m_14;
    unsigned int m_20;
    c_Vector3 m_24[0x40];
    s_GAM_int4 m_324[0x40];
    unsigned int m_724;
    int m_728;
    int m_72c;
    int m_730;
    unsigned int m_734;
    s_GAM_wpSlot m_738[16];
    void Save();                    // 0x100c9df0
    void Load(char *buf, unsigned long &pos, struct s_GAM_wpNode *n); // 0x100c9f30
};

struct s_GAM_wpNode {
    void *m_00;                     // owner
    int m_04;
    unsigned int m_08;
    int m_0c;
    void **m_10;
    s_GAM_wpRef *m_14;
    int m_18;
    int m_1c;
    s_GAM_wpSub m_20;
    int _898;
    int m_89c;
    int m_8a0;
    s_GAM_wpLinks m_8a4;
    s_GAM_wpLinks m_8b8;
    unsigned int m_8cc;
    s_GAM_wpArea *m_8d0[20];
    void Save();
    void Load(char *buf, unsigned long &pos);
    void Release();                                 // 0x100c7280
};

class c_GAM_wpList {
public:
    void Save();
    void Load(char *buf, unsigned long &pos);
    inline void Release();

    unsigned int m_00;              // +0x00
    int m_04;                       // +0x04
    short *m_08;                    // +0x08
    unsigned int m_0c;              // +0x0c
    s_GAM_wpNode *m_10;             // +0x10
    int _14[2];
};

// FUNCTION: GAME 0x100c9760
void c_GAM_wpList::Save()
{
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_00, 4);
    if (m_00 > 0)
        GAM_SAV_Extend(m_08, m_00 * 2);
    GAM_SAV_Extend(&m_0c, 4);
    unsigned int i;
    for (i = 0; i < m_0c; i++) {
        if (m_10[i].m_00 == this) {
            GAM_SAV_Extend(&i, 4);
            m_10[i].Save();
        }
    }
    i = 0xffffffff;
    GAM_SAV_Extend(&i, 4);
}

extern int g_1080d468;
extern int g_10777330;

class c_GAM_wpGraph {
public:
    void Save();
    void Load(char *buf, unsigned long &pos);

    int m_00[10][10];               // +0x000
    c_GAM_wpList m_190[10];         // +0x190
    int m_2a8;                      // +0x2a8
};

// FUNCTION: GAME 0x100c9550
void c_GAM_wpGraph::Save()
{
    unsigned int i = 10;
    GAM_SAV_Extend(&i, 4);
    for (i = 0; i < 10; i++)
        for (unsigned int j = 0; j < 10; j++)
            GAM_SAV_Extend(&m_00[i][j], 4);
    for (i = 0; i < 10; i++) {
        if (m_190[i].m_0c > 0) {
            GAM_SAV_Extend(&i, 4);
            m_190[i].Save();
        }
    }
    i = 0xffffffff;
    GAM_SAV_Extend(&i, 4);
    GAM_SAV_Extend(&m_2a8, 4);
    GAM_SAV_Extend(&g_1080d468, 4);
    GAM_SAV_Extend(&g_10777330, 4);
}

// FUNCTION: GAME 0x100c9a90
void s_GAM_wpNode::Save()
{
    unsigned int v;
    GAM_SAV_Extend(&m_08, 4);
    GAM_SAV_Extend(&m_0c, 4);
    if (m_14)
        v = m_14->m_10;
    else
        v = 0xffffffff;
    GAM_SAV_Extend(&v, 4);
    GAM_SAV_Extend(&m_18, 4);
    GAM_SAV_Extend(&m_1c, 4);
    GAM_SAV_Extend(&m_04, 4);
    m_8a4.Save();
    m_8b8.Save();
    GAM_SAV_Extend(&m_8cc, 4);
    for (v = 0; v < m_8cc; v++) {
        GAM_SAV_Extend(&m_8d0[v]->m_0c, 4);
        if (m_8d0[v]->m_0c) {
            GAM_SAV_Extend(m_8d0[v], 0xc);
            GAM_SAV_Extend(m_8d0[v]->m_10, m_8d0[v]->m_0c * 16);
        }
    }
    m_20.Save();
}

// STUB: GAME 0x100c9df0 slot pointer biased to +0x10 instead of +0
void s_GAM_wpSub::Save()
{
    int v;
    GAM_SAV_Extend(&m_20, 4);
    for (unsigned int a = 0; a < m_20; a++)
        GAM_SAV_Extend(&m_24[a], 0xc);
    GAM_SAV_Extend(&m_724, 4);
    GAM_SAV_Extend(&m_728, 4);
    for (unsigned int b = 0; b < m_724; b++)
        GAM_SAV_Extend(&m_324[b], 0x10);
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_08, 0xc);
    GAM_SAV_Extend(&m_14, 0xc);
    GAM_SAV_Extend(&m_72c, 4);
    GAM_SAV_Extend(&m_734, 4);
    for (unsigned int c = 0; c < m_734; c++) {
        s_GAM_wpSlot *e = &m_738[c];
        s_GAM_wpTgt *t = e->m_00;
        if (t)
            v = (((t->m_08 << 8) + t->m_0c) << 16) + t->m_10;
        else
            v = -1;
        GAM_SAV_Extend(&v, 4);
        GAM_SAV_Extend(&e->m_04, 0xc);
        GAM_SAV_Extend(&e->m_10, 4);
    }
    GAM_SAV_Extend(&m_730, 4);
}

struct s_GAM_itemEnt {
    unsigned int m_00;
    int m_04;
    int m_08;
    unsigned char _0c[0xc];
    class c_PHS_do *m_18;           // +0x18
    unsigned char _1c[0x10];
    int m_2c;                       // +0x2c
    void *m_30;                     // +0x30
};

// FUNCTION: GAME 0x101b7430
void GAM_ITEMS_Save()
{
    GAM_SAV_Extend(&g_106aff10, 4);
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_itemEnt *e = (s_GAM_itemEnt *)g_106ad2a8[i];
        unsigned long len;
        int v;
        char buf[0x400];
        v = e->m_04;
        GAM_SAV_Extend(&v, 4);
        v = e->m_08;
        GAM_SAV_Extend(&v, 4);
        GAM_SAV_Extend(&e->m_2c, 4);
        if (e->m_30)
            GAM_SAV_Extend(e->m_30, e->m_2c);
        else if (e->m_2c)
            COM_message("GAM_ITEMS_Save() error");
        len = 0x400;
        e = (s_GAM_itemEnt *)e->m_18;
        if (!PHS_GetObjectNetInfo((c_PHS_do *)e, buf, &len))
            COM_message("GAM_ITEMS_Save() error 2");
        GAM_SAV_Extend(&len, 4);
        GAM_SAV_Extend(buf, len);
    }
}

class c_GAM_wpnSave {
public:
    void Save();

    unsigned char d[0x100];
};

// FUNCTION: GAME 0x101c6d80
void c_GAM_wpnSave::Save()
{
    GAM_SAV_Extend(d + 0x24, 4);
    GAM_SAV_Extend(d + 0x28, 4);
    int v = *(int *)(d + 0x2c) + 0x10000;
    GAM_SAV_Extend(&v, 4);
    GAM_SAV_Extend(d + 0x30, 4);
    GAM_SAV_Extend(d + 0x34, 4);
    GAM_SAV_Extend(d + 0x38, 4);
    GAM_SAV_Extend(d + 0x3c, 2);
    GAM_SAV_Extend(d + 0x3e, 2);
    GAM_SAV_Extend(d + 0x40, 4);
    GAM_SAV_Extend(d + 0x50, 0xc);
    GAM_SAV_Extend(d + 0xc8, 4);
    GAM_SAV_Extend(d + 0x48, 4);
    GAM_SAV_Extend(d + 0xdc, 4);
    GAM_SAV_Extend(d + 0xe0, 4);
    GAM_SAV_Extend(d + 0xe4, 4);
    GAM_SAV_Extend(d + 0xe8, 4);
    GAM_SAV_Extend(d + 0xec, 4);
    GAM_SAV_Extend(d + 0xf0, 4);
    GAM_SAV_Extend(d + 0xf4, 4);
    GAM_SAV_Extend(d + 0xf8, 4);
    GAM_SAV_Extend(d + 0xbc, 4);
    GAM_SAV_Extend(d + 0xc0, 4);
    GAM_SAV_Extend(d + 0xc4, 4);
    GAM_SAV_Extend(d + 0xc8, 4);
}

template <class T>
inline void GAM_SAV_Rd(T &v, char *buf, unsigned long &pos)
{
    v = *(T *)(buf + pos);
    pos += sizeof(T);
}

class c_GAM_wpnLoad {
public:
    void Load(char *buf, unsigned long &pos);

    unsigned char _00[0x24];
    int m_24, m_28, m_2c, m_30, m_34, m_38;
    short m_3c, m_3e;
    int m_40;
    int _44;
    int m_48;
    int _4c;
    c_Vector3 m_50;
    unsigned char _5c[0x60];
    int m_bc, m_c0, m_c4, m_c8;
    unsigned char _cc[0x10];
    int m_dc, m_e0, m_e4, m_e8, m_ec, m_f0, m_f4, m_f8;
};

// FUNCTION: GAME 0x101c6e90
void c_GAM_wpnLoad::Load(char *buf, unsigned long &pos)
{
    unsigned int v;
    GAM_SAV_Rd(m_24, buf, pos);
    GAM_SAV_Rd(m_28, buf, pos);
    GAM_SAV_Rd(v, buf, pos);
    m_2c = v & 0xff;
    GAM_SAV_Rd(m_30, buf, pos);
    GAM_SAV_Rd(m_34, buf, pos);
    GAM_SAV_Rd(m_38, buf, pos);
    GAM_SAV_Rd(m_3c, buf, pos);
    GAM_SAV_Rd(m_3e, buf, pos);
    GAM_SAV_Rd(m_40, buf, pos);
    GAM_SAV_Rd(m_50, buf, pos);
    GAM_SAV_Rd(m_c8, buf, pos);
    GAM_SAV_Rd(m_48, buf, pos);
    GAM_SAV_Get(&m_dc, buf, pos, 4);
    GAM_SAV_Get(&m_e0, buf, pos, 4);
    if ((v & 0xffff0000) >= 0x10000) {
        GAM_SAV_Get(&m_e4, buf, pos, 4);
        GAM_SAV_Get(&m_e8, buf, pos, 4);
        GAM_SAV_Get(&m_ec, buf, pos, 4);
        GAM_SAV_Get(&m_f0, buf, pos, 4);
        GAM_SAV_Get(&m_f4, buf, pos, 4);
        GAM_SAV_Get(&m_f8, buf, pos, 4);
        GAM_SAV_Get(&m_bc, buf, pos, 4);
        GAM_SAV_Get(&m_c0, buf, pos, 4);
        GAM_SAV_Get(&m_c4, buf, pos, 4);
        GAM_SAV_Get(&m_c8, buf, pos, 4);
    }
}

struct s_GAM_sndTgt {
    unsigned char _00[8];
    int m_08, m_0c, m_10;
};

class c_GAM_sndSlot {
public:
    void Save();
    void Load(char *buf, unsigned long &pos);

    unsigned int m_00;              // +0x00  line count
    unsigned short **m_04;          // +0x04  lines (UTF-16)
    int m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40;
    s_GAM_sndTgt *m_44;             // +0x44
    int m_48;
};

// FUNCTION: GAME 0x10118930
void c_GAM_sndSlot::Save()
{
    unsigned int i;
    GAM_SAV_Extend(&m_00, 4);
    for (i = 0; i < m_00; i++) {
        unsigned int len = wcslen((wchar_t *)m_04[i]) * 2 + 4;
        GAM_SAV_Extend(&len, 4);
        unsigned short bom = 0xfeff;
        GAM_SAV_Extend(&bom, 2);
        GAM_SAV_Extend(m_04[i], len - 2);
    }
    GAM_SAV_Extend(&m_08, 4);
    GAM_SAV_Extend(&m_0c, 4);
    GAM_SAV_Extend(&m_34, 4);
    GAM_SAV_Extend(&m_38, 4);
    GAM_SAV_Extend(&m_3c, 4);
    if (!m_44)
        i = 0xffffffff;
    else
        i = (((m_44->m_08 << 8) + m_44->m_0c) << 16) + m_44->m_10;
    GAM_SAV_Extend(&i, 4);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_1c, 4);
    GAM_SAV_Extend(&m_28, 4);
    GAM_SAV_Extend(&m_40, 4);
    GAM_SAV_Extend(&m_18, 4);
    GAM_SAV_Extend(&m_20, 4);
    GAM_SAV_Extend(&m_24, 4);
    GAM_SAV_Extend(&m_30, 4);
    GAM_SAV_Extend(&m_2c, 4);
}

// FUNCTION: GAME 0x10118a60
void c_GAM_sndSlot::Load(char *buf, unsigned long &pos)
{
    unsigned int i;
    unsigned int len;
    char tmp[0x400];
    GAM_SAV_Get(&m_00, buf, pos, 4);
    m_04 = (unsigned short **)HeapAlloc(g_heap, 0, m_00 * 4);
    for (i = 0; i < m_00; i++) {
        GAM_SAV_Get(&len, buf, pos, 4);
        GAM_SAV_Get(tmp, buf, pos, len);
        if (*(unsigned short *)tmp == 0xfeff) {
            m_04[i] = (unsigned short *)HeapAlloc(g_heap, 0, len - 2);
            memcpy(m_04[i], tmp + 2, len - 2);
        } else {
            m_04[i] = (unsigned short *)HeapAlloc(g_heap, 0, len * 2);
            UNI_AnsiToUni(tmp, m_04[i]);
        }
    }
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(&m_0c, buf, pos, 4);
    GAM_SAV_Get(&m_34, buf, pos, 4);
    GAM_SAV_Get(&m_38, buf, pos, 4);
    GAM_SAV_Get(&m_3c, buf, pos, 4);
    GAM_SAV_Get(&m_48, buf, pos, 4);
    m_44 = NULL;
    GAM_SAV_Get(&m_10, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_28, buf, pos, 4);
    GAM_SAV_Get(&m_40, buf, pos, 4);
    GAM_SAV_Get(&m_18, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    GAM_SAV_Get(&m_24, buf, pos, 4);
    GAM_SAV_Get(&m_30, buf, pos, 4);
    GAM_SAV_Get(&m_2c, buf, pos, 4);
}

struct s_GAM_strPair {
    char *m_00;
    char *m_04;
};

class c_GAM_stats {
public:
    void Load(char *buf, unsigned long &pos);
    void Save();
    int GNGetWeap(int i)
    {
        float f = m_2d28[i] / m_268 - m_264;
        float r = (float)fmod(f, 1.0);
        if (r < 0.2f)
            return (int)f;
        if (r > 0.8f)
            return (int)f + 1;
        COM_message("GNGetWeap() failed");
        return 0;
    }

    unsigned char _000[0x264];
    float m_264;                    // +0x264
    float m_268;                    // +0x268
    unsigned char _26c[0x2d28 - 0x26c];
    float m_2d28[20];               // +0x2d28
    unsigned char _2d78[0x14];
    unsigned int m_2d8c;            // +0x2d8c
    s_GAM_strPair *m_2d90;          // +0x2d90
    unsigned char _2d94[0x2f7c - 0x2d94];
    int m_2f7c;                     // +0x2f7c
};

// FUNCTION: GAME 0x10158b30
void c_GAM_stats::Load(char *buf, unsigned long &pos)
{
    unsigned int tmp[20];
    unsigned int len;
    GAM_SAV_Get(&m_2d8c, buf, pos, 4);
    m_2d90 = (s_GAM_strPair *)HeapAlloc(g_heap, 0, m_2d8c * 8);
    for (unsigned int i = 0; i < m_2d8c; i++) {
        GAM_SAV_Get(&len, buf, pos, 4);
        m_2d90[i].m_00 = (char *)HeapAlloc(g_heap, 0, len);
        GAM_SAV_Get(m_2d90[i].m_00, buf, pos, len);
        GAM_SAV_Get(&len, buf, pos, 4);
        m_2d90[i].m_04 = (char *)HeapAlloc(g_heap, 0, len);
        GAM_SAV_Get(m_2d90[i].m_04, buf, pos, len);
    }
    GAM_SAV_Get(tmp, buf, pos, 0x50);
    for (int j = 0; j < 20; j++)
        m_2d28[j] = (tmp[j] + m_264) * m_268;
    GAM_SAV_Get(&m_2f7c, buf, pos, 4);
}

// FUNCTION: GAME 0x10158ca0
void c_GAM_stats::Save()
{
    int tmp[20];
    unsigned int len;
    GAM_SAV_Extend(&m_2d8c, 4);
    for (unsigned int i = 0; i < m_2d8c; i++) {
        len = strlen(m_2d90[i].m_00) + 1;
        GAM_SAV_Extend(&len, 4);
        GAM_SAV_Extend(m_2d90[i].m_00, len);
        len = strlen(m_2d90[i].m_04) + 1;
        GAM_SAV_Extend(&len, 4);
        GAM_SAV_Extend(m_2d90[i].m_04, len);
    }
    for (int j = 0; j < 20; j++)
        tmp[j] = GNGetWeap(j);
    GAM_SAV_Extend(tmp, 0x50);
    GAM_SAV_Extend(&m_2f7c, 4);
}

class c_GAM_cfg32 {
public:
    void Save();
    void Load(char *buf, unsigned long &pos);

    int m[32];
};

// FUNCTION: GAME 0x10193ea0
void c_GAM_cfg32::Save()
{
    int v = 1;
    GAM_SAV_Extend(&v, 4);
    GAM_SAV_Extend(&m[0], 4);
    GAM_SAV_Extend(&m[1], 4);
    GAM_SAV_Extend(&m[2], 4);
    GAM_SAV_Extend(&m[3], 4);
    GAM_SAV_Extend(&m[4], 4);
    GAM_SAV_Extend(&m[5], 4);
    GAM_SAV_Extend(&m[6], 4);
    GAM_SAV_Extend(&m[7], 4);
    GAM_SAV_Extend(&m[8], 4);
    GAM_SAV_Extend(&m[9], 4);
    GAM_SAV_Extend(&m[10], 4);
    GAM_SAV_Extend(&m[11], 4);
    GAM_SAV_Extend(&m[12], 4);
    GAM_SAV_Extend(&m[13], 4);
    GAM_SAV_Extend(&m[14], 4);
    GAM_SAV_Extend(&m[15], 4);
    GAM_SAV_Extend(&m[16], 4);
    GAM_SAV_Extend(&m[17], 4);
    GAM_SAV_Extend(&m[18], 4);
    GAM_SAV_Extend(&m[19], 4);
    GAM_SAV_Extend(&m[20], 4);
    GAM_SAV_Extend(&m[21], 4);
    GAM_SAV_Extend(&m[22], 4);
    GAM_SAV_Extend(&m[23], 4);
    GAM_SAV_Extend(&m[24], 4);
    GAM_SAV_Extend(&m[25], 4);
    GAM_SAV_Extend(&m[26], 4);
    GAM_SAV_Extend(&m[27], 4);
    GAM_SAV_Extend(&m[28], 4);
    GAM_SAV_Extend(&m[29], 4);
    GAM_SAV_Extend(&m[30], 4);
    GAM_SAV_Extend(&m[31], 4);
}

// FUNCTION: GAME 0x10193fd0
void c_GAM_cfg32::Load(char *buf, unsigned long &pos)
{
    pos += 4;
    GAM_SAV_Rd(m[0], buf, pos);
    GAM_SAV_Rd(m[1], buf, pos);
    GAM_SAV_Rd(m[2], buf, pos);
    GAM_SAV_Rd(m[3], buf, pos);
    GAM_SAV_Rd(m[4], buf, pos);
    GAM_SAV_Rd(m[5], buf, pos);
    GAM_SAV_Rd(m[6], buf, pos);
    GAM_SAV_Rd(m[7], buf, pos);
    GAM_SAV_Rd(m[8], buf, pos);
    GAM_SAV_Rd(m[9], buf, pos);
    GAM_SAV_Rd(m[10], buf, pos);
    GAM_SAV_Rd(m[11], buf, pos);
    GAM_SAV_Rd(m[12], buf, pos);
    GAM_SAV_Rd(m[13], buf, pos);
    GAM_SAV_Rd(m[14], buf, pos);
    GAM_SAV_Rd(m[15], buf, pos);
    GAM_SAV_Rd(m[16], buf, pos);
    GAM_SAV_Rd(m[17], buf, pos);
    GAM_SAV_Rd(m[18], buf, pos);
    GAM_SAV_Get(&m[19], buf, pos, 4);
    GAM_SAV_Get(&m[20], buf, pos, 4);
    GAM_SAV_Get(&m[21], buf, pos, 4);
    GAM_SAV_Get(&m[22], buf, pos, 4);
    GAM_SAV_Get(&m[23], buf, pos, 4);
    GAM_SAV_Get(&m[24], buf, pos, 4);
    GAM_SAV_Get(&m[25], buf, pos, 4);
    GAM_SAV_Get(&m[26], buf, pos, 4);
    GAM_SAV_Get(&m[27], buf, pos, 4);
    GAM_SAV_Get(&m[28], buf, pos, 4);
    GAM_SAV_Get(&m[29], buf, pos, 4);
    GAM_SAV_Get(&m[30], buf, pos, 4);
    GAM_SAV_Get(&m[31], buf, pos, 4);
}

struct s_GAM_grpEnt {
    c_Vector3 m_00;
    s_GAM_wpTgt *m_0c;
    int m_10, m_14, m_18, m_1c;
};

class c_GAM_grpSave {
public:
    void Save();

    int m_00;
    int m_04;
    int m_08;
    unsigned int m_0c;
    int m_10;
    int m_14;
    s_GAM_grpEnt m_18[64];
    int m_818;
    s_GAM_wpTgt *m_81c;
    int m_820, m_824, m_828;
};

// FUNCTION: GAME 0x10192470
void c_GAM_grpSave::Save()
{
    unsigned int i = 1;
    GAM_SAV_Extend(&i, 4);
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_0c, 4);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_820, 4);
    GAM_SAV_Extend(&m_818, 4);
    GAM_SAV_Extend(&m_824, 4);
    GAM_SAV_Extend(&m_828, 4);
    if (m_81c)
        i = (((m_81c->m_08 << 8) + m_81c->m_0c) << 16) + m_81c->m_10;
    else
        i = 0xffffffff;
    GAM_SAV_Extend(&i, 4);
    for (i = 0; i < m_0c; i++) {
        GAM_SAV_Extend(&m_18[i].m_00, 0xc);
        GAM_SAV_Extend(&m_18[i].m_10, 4);
        GAM_SAV_Extend(&m_18[i].m_14, 4);
        GAM_SAV_Extend(&m_18[i].m_18, 4);
        GAM_SAV_Extend(&m_18[i].m_1c, 4);
        int v;
        if (m_18[i].m_0c)
            v = (((m_18[i].m_0c->m_08 << 8) + m_18[i].m_0c->m_0c) << 16) + m_18[i].m_0c->m_10;
        else
            v = -1;
        GAM_SAV_Extend(&v, 4);
    }
}

struct s_GAM_slotEnt {
    char *m_00;
    int m_04, m_08, m_0c, m_10, m_14;
    int _18[2];
};

struct s_GAM_slotRec {
    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c;
};

class c_GAM_slotSave {
public:
    void Save();
    unsigned int &Count() { return *(unsigned int *)((char *)this + 0x48); }

    int m_00;
    int m_04;
    int m_08;
    s_GAM_slotEnt m_0c[2];          // +0x0c; +0x48 (count) overlaps slot 1 padding
    s_GAM_slotRec m_4c[9];          // +0x4c
    int _16c;
    int m_170, m_174, m_178, m_17c, m_180, m_184;
};

// FUNCTION: GAME 0x101712c0
void c_GAM_slotSave::Save()
{
    unsigned int i;
    GAM_SAV_Extend(&m_04, 4);
    i = 0;
    GAM_SAV_Extend(&i, 4);
    GAM_SAV_Extend(&Count(), 4);
    for (i = 0; i < Count(); i++) {
        GAM_SAV_Extend(&m_4c[i].m_08, 4);
        GAM_SAV_Extend(&m_4c[i].m_0c, 4);
        GAM_SAV_Extend(&m_4c[i].m_00, 4);
        GAM_SAV_Extend(&m_4c[i].m_18, 4);
        GAM_SAV_Extend(&m_4c[i].m_10, 4);
        GAM_SAV_Extend(&m_4c[i].m_1c, 4);
        GAM_SAV_Extend(&m_4c[i].m_04, 4);
        GAM_SAV_Extend(&m_4c[i].m_14, 4);
    }
    GAM_SAV_Extend(&m_170, 4);
    GAM_SAV_Extend(&m_174, 4);
    GAM_SAV_Extend(&m_178, 4);
    GAM_SAV_Extend(&m_17c, 4);
    GAM_SAV_Extend(&m_180, 4);
    GAM_SAV_Extend(&m_184, 4);
    for (i = 0; i < 2; i++) {
        unsigned int len;
        if (m_0c[i].m_00) {
            len = strlen(m_0c[i].m_00) + 1;
            GAM_SAV_Extend(&len, 4);
            GAM_SAV_Extend(m_0c[i].m_00, len);
            GAM_SAV_Extend(&m_0c[i].m_04, 4);
            GAM_SAV_Extend(&m_0c[i].m_08, 4);
            GAM_SAV_Extend(&m_0c[i].m_0c, 4);
            GAM_SAV_Extend(&m_0c[i].m_10, 4);
            GAM_SAV_Extend(&m_0c[i].m_14, 4);
        } else {
            len = 0;
            GAM_SAV_Extend(&len, 4);
        }
    }
}

// FUNCTION: GAME 0x100c9c60
void s_GAM_wpNode::Load(char *buf, unsigned long &pos)
{
    GAM_SAV_Rd(m_08, buf, pos);
    m_10 = (void **)HeapAlloc(g_heap, 0, m_08 * 4);
    memset(m_10, 0, m_08 * 4);
    GAM_SAV_Rd(m_89c, buf, pos);
    GAM_SAV_Rd(m_8a0, buf, pos);
    GAM_SAV_Rd(m_18, buf, pos);
    GAM_SAV_Rd(m_1c, buf, pos);
    GAM_SAV_Rd(m_04, buf, pos);
    m_8a4.Load(buf, pos);
    m_8b8.Load(buf, pos);
    GAM_SAV_Get(&m_8cc, buf, pos, 4);
    for (unsigned int i = 0; i < m_8cc; i++) {
        s_GAM_wpArea *a = (s_GAM_wpArea *)HeapAlloc(g_heap, 0, 0x14);
        m_8d0[i] = a;
        memset(a, 0, 0x14);
        GAM_SAV_Get(&m_8d0[i]->m_0c, buf, pos, 4);
        if (m_8d0[i]->m_0c) {
            GAM_SAV_Get(m_8d0[i], buf, pos, 0xc);
            m_8d0[i]->m_10 = HeapAlloc(g_heap, 0, m_8d0[i]->m_0c * 16);
            GAM_SAV_Get(m_8d0[i]->m_10, buf, pos, m_8d0[i]->m_0c * 16);
        }
    }
    m_20.Load(buf, pos, this);
}

#define GAM_HFREE3(x) if (x) { HeapFree(g_heap, 0, x); x = NULL; }

// FUNCTION: GAME 0x100c9910
void s_GAM_wpLinks::Load(char *buf, unsigned long &pos)
{
    GAM_HFREE3(m_08);
    GAM_HFREE3(m_0c);
    GAM_HFREE3(m_10);
    m_00 = 0;
    GAM_SAV_Rd(m_00, buf, pos);
    GAM_SAV_Rd(m_04, buf, pos);
    m_08 = (s_GAM_wpLink *)HeapAlloc(g_heap, 0, m_04 * 20);
    m_0c = (int *)HeapAlloc(g_heap, 0, m_04 * 4);
    m_10 = (int *)HeapAlloc(g_heap, 0, m_04 * 4);
    for (unsigned int i = 0; i < m_04; i++) {
        GAM_SAV_Rd(m_08[i].m_08, buf, pos);
        GAM_SAV_Rd(m_08[i].m_00, buf, pos);
        GAM_SAV_Rd(m_08[i].m_04, buf, pos);
    }
    memcpy(m_0c, buf + pos, m_04 * 4);
    pos += m_04 * 4;
    memcpy(m_10, buf + pos, m_04 * 4);
    pos += m_04 * 4;
}

// FUNCTION: GAME 0x100c9f30
void s_GAM_wpSub::Load(char *buf, unsigned long &pos, s_GAM_wpNode *n)
{
    unsigned int i;
    m_00 = n;
    GAM_SAV_Rd(m_20, buf, pos);
    for (i = 0; i < m_20; i++)
        GAM_SAV_Rd(m_24[i], buf, pos);
    GAM_SAV_Rd(m_724, buf, pos);
    GAM_SAV_Rd(m_728, buf, pos);
    for (i = 0; i < m_724; i++)
        GAM_SAV_Rd(m_324[i], buf, pos);
    GAM_SAV_Rd(m_04, buf, pos);
    GAM_SAV_Rd(m_08, buf, pos);
    GAM_SAV_Rd(m_14, buf, pos);
    GAM_SAV_Rd(m_72c, buf, pos);
    GAM_SAV_Rd(m_734, buf, pos);
    for (i = 0; i < m_734; i++) {
        unsigned int id;
        GAM_SAV_Rd(id, buf, pos);
        m_738[i].m_00 = (s_GAM_wpTgt *)GAM_PL_FindByNetId(id);
        GAM_SAV_Rd(m_738[i].m_04, buf, pos);
        GAM_SAV_Rd(m_738[i].m_10, buf, pos);
    }
    GAM_SAV_Get(&m_730, buf, pos, 4);
}

// FUNCTION: GAME 0x100c9810
void c_GAM_wpList::Load(char *buf, unsigned long &pos)
{
    GAM_SAV_Rd(m_04, buf, pos);
    GAM_SAV_Rd(m_00, buf, pos);
    m_08 = (short *)HeapAlloc(g_heap, 0, m_04 * 2);
    if (m_00 > 0) {
        memcpy(m_08, buf + pos, m_00 * 2);
        pos += m_00 * 2;
    }
    GAM_SAV_Rd(m_0c, buf, pos);
    m_10 = (s_GAM_wpNode *)HeapAlloc(g_heap, 0, m_0c * sizeof(s_GAM_wpNode));
    memset(m_10, 0, m_0c * sizeof(s_GAM_wpNode));
    unsigned int i;
    GAM_SAV_Rd(i, buf, pos);
    while (i < m_0c) {
        m_10[i].Load(buf, pos);
        m_10[i].m_00 = this;
        GAM_SAV_Rd(i, buf, pos);
    }
}

inline void c_GAM_wpList::Release()
{
    GAM_HFREE3(m_08);
    m_04 = 0;
    m_00 = 0;
    for (unsigned int i = 0; i < m_0c; i++)
        m_10[i].Release();
    GAM_HFREE3(m_10);
    m_0c = 0;
}

// FUNCTION: GAME 0x100c9620
void c_GAM_wpGraph::Load(char *buf, unsigned long &pos)
{
    for (int k = 0; k < 10; k++)
        m_190[k].Release();
    unsigned int n;
    GAM_SAV_Rd(n, buf, pos);
    for (unsigned int r = 0; r < n; r++)
        for (unsigned int c = 0; c < n; c++)
            GAM_SAV_Rd(m_00[r][c], buf, pos);
    unsigned int i;
    GAM_SAV_Rd(i, buf, pos);
    while (i < n) {
        m_190[i].Load(buf, pos);
        GAM_SAV_Rd(i, buf, pos);
    }
    GAM_SAV_Get(&m_2a8, buf, pos, 4);
    GAM_SAV_Get(&g_1080d468, buf, pos, 4);
    GAM_SAV_Get(&g_10777330, buf, pos, 4);
}

struct s_GAM_aePl {
    unsigned char _00[0x10c];
    unsigned long m_10c;            // +0x10c
};

struct s_GAM_aeMsg {
    int m_00;
    int _04[2];
    unsigned long m_0c;
    float m_10;
    int m_14;
    int m_18;
};

static inline void GAM_PlScript_DoAnimEnd(c_GAM_PlScript *s)
{
    if (!s->m_disabled) {
        s_GAM_aeMsg m;
        m.m_00 = 3;
        m.m_0c = s->m_param3;
        m.m_10 = s->m_elapsed;
        m.m_14 = 0;
        m.m_18 = 0;
        COM_EXCP_SetProc(0, 0x63d6e2);
        COM_EXCP_SetProc(7, 0x63d6e2);
        void *r = SCR_ExecScript(s->m_script, &m);
        COM_EXCP_SetProc(0, 0x63d6e3);
        COM_EXCP_SetProc(7, 0x63d6e3);
        if (!r)
            COM_message("c_GAM_PlScript::DoAnimEnd: %s", SCR_GetExecError(s->m_script));
    }
}

class c_GAM_animEnd {
public:
    void AnimEnd(s_GAM_aePl *pl);

    unsigned char _00[0x10];
    float m_10;                     // +0x10
    int _14;
    int m_18;                       // +0x18
};

// FUNCTION: GAME 0x101b03b0
void c_GAM_animEnd::AnimEnd(s_GAM_aePl *pl)
{
    m_10 = -m_10;
    if (m_10 == -1.0f)
        m_10 = -2.0f;
    if (pl && m_18) {
        for (unsigned int i = 0; i < g_numPlScripts; i++) {
            if (g_plScripts[i]->m_param3 == pl->m_10c) {
                GAM_PlScript_DoAnimEnd(g_plScripts[i]);
                return;
            }
        }
    }
}

class c_GAM_ttObj {
public:
    void Func_1016ff10(void *a, int *out);         // 0x1016ff10
    int m_00;
};

struct s_GAM_ttPl {
    unsigned char _00[0xf4];
    c_GAM_ttObj *m_f4;              // +0xf4
    unsigned char _f8[0x168];
    void *m_260;                    // +0x260
};

struct s_GAM_ttMsg {
    int m_00;
    int _04[2];
    s_GAM_ttPl *m_0c;
    float m_10;
    float m_14;
    float m_18;
};

#define GAM_TTPL ((s_GAM_ttPl *)m_param3)

// FUNCTION: GAME 0x101aab20
void c_GAM_PlScript::TimeTick(float dt)
{
    if (GAM_TTPL && GAM_TTPL->m_260 && GAM_TTPL->m_f4 && GAM_TTPL->m_f4->m_00 == 1) {
        int z = 0;
        GAM_TTPL->m_f4->Func_1016ff10(GAM_TTPL->m_260, &z);
        if (GAM_TTPL->m_260) {
            HeapFree(g_heap, 0, GAM_TTPL->m_260);
            GAM_TTPL->m_260 = NULL;
        }
    }
    m_14 -= dt;
    if (GAM_TTPL && GAM_TTPL->m_f4 && !GAM_TTPL->m_260)
        DoTick();
    if (m_14 < 0.0f) {
        s_GAM_ttMsg m;
        m.m_14 = m_nextExe - m_14;
        m.m_00 = 0;
        m.m_0c = (s_GAM_ttPl *)m_param3;
        m.m_10 = m_elapsed;
        m.m_18 = m_nextExe;
        m_disabled = 1;
        COM_EXCP_SetProc(0, 0x63d6ec);
        COM_EXCP_SetProc(7, 0x63d6ec);
        void *r = SCR_ExecScript(m_script, &m);
        COM_EXCP_SetProc(0, 0x63d6ed);
        COM_EXCP_SetProc(7, 0x63d6ed);
        m_disabled = 0;
        if (!r)
            COM_message("c_GAM_PlScript::DoTick: SC_P_MES_TIME: %s", SCR_GetExecError(m_script));
        m_param3 = (unsigned long)m.m_0c;
        m_nextExe = m.m_18;
        m_14 = m.m_18;
    }
}

struct s_GAM_psSnd {
    unsigned char _00[0xc];
    unsigned long m_0c;
    unsigned long m_10;
    unsigned char _14[0x90];
};

struct s_GAM_psSet {
    unsigned char _00[0x14];
    unsigned long m_14;
    unsigned char _18[0x9c];
    unsigned int m_b4;
    s_GAM_psSnd *m_b8;
    unsigned char _bc[8];
};

class c_GAM_psOwner {
public:
    void PreloadSounds(int all);

    int m_00;
    unsigned char _04[0x10c];
    unsigned int m_110;
    s_GAM_psSet *m_114;
};

// FUNCTION: GAME 0x101c58b0
void c_GAM_psOwner::PreloadSounds(int all)
{
    COM_EXCP_SetProc(0, 0x2d3cb16c);
    COM_EXCP_SetProc(1, m_110);
    COM_EXCP_SetProc(2, m_00);
    COM_EXCP_SetProc(0, 0x2d3cb16d);
    for (unsigned int i = 0; i < m_110; i++) {
        COM_EXCP_SetProc(0, 0x2d3cb16e);
        COM_EXCP_SetProc(3, i);
        SNDS_PreloadSound(m_114[i].m_14, 1);
        COM_EXCP_SetProc(0, 0x2d3cb16f);
        for (unsigned int j = 0; j < m_114[i].m_b4; j++) {
            SNDS_PreloadSound(m_114[i].m_b8[j].m_0c, 1);
            if (all)
                SNDS_PreloadSound(m_114[i].m_b8[j].m_10, 0);
        }
        COM_EXCP_SetProc(0, 0x2d3cb170);
    }
}

class c_tweap {
public:
    void ChangeFpvModel(char *name);

    unsigned char _00[0x20];
    char *m_20;                     // +0x20
    unsigned char _24[0x12c];
    s_NOD *m_150;                   // +0x150
};

// FUNCTION: GAME 0x101c5790
void c_tweap::ChangeFpvModel(char *name)
{
    if (!BF_FileExist(name)) {
        COM_message("c_tweap::ChangeFpvModel('%s') failed", name);
        return;
    }
    if (m_150) {
        BES_ReleaseNOD(m_150);
        XBES_Remove_Scene(m_150);
        m_150 = BES_Load(name, 0, 0);
        XBES_Add_Scene(m_150);
    }
    if (m_20) {
        HeapFree(g_heap, 0, m_20);
        m_20 = NULL;
    }
    m_20 = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
    strcpy(m_20, name);
}

struct s_GAM_rzA {
    unsigned char _00[0xc];
    float m_0c;
    float m_10;
    unsigned long m_14;
    unsigned short *m_18;
    float m_1c;
};

struct s_GAM_rzB {
    int _00;
    float m_04;
    float m_08;
    int _0c;
    int m_10;
    float m_14;
    float m_18;
    float m_1c;
    unsigned long m_20;
    float m_24;
};

struct s_GAM_rzC {
    float m_00;
    float m_04;
    float m_08;
    int _0c[2];
};

class c_GAM_ctrlRot {
public:
    void CtrlRotateZ(float v);
    void CtrlZoom(float v);
    void UpdateRenderData();
    void CtrlRotateX(float v);
    void CtrlRotateLimited(float v);

    int m_00;
    int _04[2];
    int m_0c;
    int m_10;
    s_GAM_rzA *m_14;
    int m_18;
    int m_1c;
    s_GAM_rzB *m_20;
    int m_24;
    int m_28;
    int _2c;
    unsigned short *m_30;
    s_GAM_rzC m_34[1];
    unsigned char _48[0x500];
    unsigned short *m_548;
    int m_54c;
    int *m_550;
    unsigned short *m_554[1];
};

// FUNCTION: GAME 0x10148420
void c_GAM_ctrlRot::CtrlRotateZ(float v)
{
    v *= -0.01f;
    switch (m_00) {
    case 0:
        if (m_0c)
            m_14[m_10].m_10 += v / m_14[m_10].m_1c;
        break;
    case 1:
        if (m_18)
            m_20[m_1c].m_1c += v / m_20[m_1c].m_24;
        break;
    case 2:
        if (m_24)
            m_34[m_28].m_04 -= v;
        break;
    case 3:
        break;
    default:
        COM_message("CtrlRotateZ() failed");
    }
}

// FUNCTION: GAME 0x101484c0
void c_GAM_ctrlRot::CtrlZoom(float v)
{
    switch (m_00) {
    case 0:
        if (m_0c) {
            m_14[m_10].m_1c *= v;
            if (m_14[m_10].m_1c < 1.0f)
                m_14[m_10].m_1c = 1.0f;
            else if (m_14[m_10].m_1c > 20.0f)
                m_14[m_10].m_1c = 20.0f;
        }
        break;
    case 1:
        if (m_18) {
            m_20[m_1c].m_24 *= v;
            if (m_20[m_1c].m_24 < 1.0f)
                m_20[m_1c].m_24 = 1.0f;
            else if (m_20[m_1c].m_24 > 20.0f)
                m_20[m_1c].m_24 = 20.0f;
        }
        break;
    case 2:
        if (m_24) {
            m_34[m_28].m_08 /= v;
            if (m_34[m_28].m_08 < 2.0f)
                m_34[m_28].m_08 = 2.0f;
            if (m_34[m_28].m_08 > 6.0f)
                m_34[m_28].m_08 = 6.0f;
        }
        break;
    case 3:
        break;
    default:
        COM_message("CtrlZoom() failed");
    }
}

// FUNCTION: GAME 0x10148600
void c_GAM_ctrlRot::CtrlRotateLimited(float v)
{
    switch (m_00) {
    case 1:
        if (m_18) {
            m_20[m_1c].m_14 += v;
            if (!m_20[m_1c].m_10) {
                while (m_20[m_1c].m_14 < m_20[m_1c].m_04)
                    m_20[m_1c].m_14 = m_20[m_1c].m_04 + 0.001f;
                while (m_20[m_1c].m_14 > m_20[m_1c].m_08)
                    m_20[m_1c].m_14 = m_20[m_1c].m_08 - 0.0001f;
            }
        }
        break;
    }
}

// FUNCTION: GAME 0x10148280
void c_GAM_ctrlRot::CtrlRotateX(float v)
{
    v *= 0.01f;
    switch (m_00) {
    case 0:
        if (m_0c) {
            m_14[m_10].m_0c += v / m_14[m_10].m_1c;
            m_14[m_10].m_0c = m_14[m_10].m_0c < 1.5f ? m_14[m_10].m_0c : 1.5f;
            m_14[m_10].m_0c = m_14[m_10].m_0c > -1.5f ? m_14[m_10].m_0c : -1.5f;
        }
        break;
    case 1:
        if (m_18) {
            m_20[m_1c].m_18 += v / m_20[m_1c].m_24;
            m_20[m_1c].m_18 = m_20[m_1c].m_18 < 1.5f ? m_20[m_1c].m_18 : 1.5f;
            m_20[m_1c].m_18 = m_20[m_1c].m_18 > -1.5f ? m_20[m_1c].m_18 : -1.5f;
        }
        break;
    case 2:
        if (m_24) {
            m_34[m_28].m_00 += v;
            m_34[m_28].m_00 = m_34[m_28].m_00 < 1.3f ? m_34[m_28].m_00 : 1.3f;
            m_34[m_28].m_00 = m_34[m_28].m_00 > -0.5f ? m_34[m_28].m_00 : -0.5f;
        }
        break;
    case 3:
        break;
    default:
        COM_message("CtrlRotateX() failed");
    }
}

// FUNCTION: GAME 0x10148100
void c_GAM_ctrlRot::UpdateRenderData()
{
    unsigned int i;
    m_54c = 0;
    switch (m_00) {
    case 0:
        for (i = 0; i < (unsigned int)m_0c; i++) {
            if (m_14[i].m_14 > 0xfffffff)
                m_554[i] = m_14[i].m_18;
            else
                m_554[i] = WTXT_Get(m_14[i].m_14);
        }
        m_54c = m_0c;
        m_550 = &m_10;
        m_548 = WTXT_Get(0x1c8);
        break;
    case 1:
        for (i = 0; i < (unsigned int)m_18; i++)
            m_554[i] = WTXT_Get(m_20[i].m_20);
        m_54c = m_18;
        m_550 = &m_1c;
        m_548 = WTXT_Get(0x1c9);
        break;
    case 2:
        for (i = 0; i < (unsigned int)m_24; i++)
            m_554[i] = *(unsigned short **)((char *)&m_34[i] - 4);
        m_54c = m_24;
        m_550 = &m_28;
        m_548 = WTXT_Get(0x1ca);
        break;
    case 3:
        m_550 = 0;
        m_548 = WTXT_Get(0x1d1);
        break;
    default:
        COM_message("c_GNET_SpectatorCtrl::UpdateRenderData() failed");
    }
}

struct s_QF_enemy {
    int m_00;
    char *m_04;
    unsigned char _08[0x34];
};

struct s_QF_group {
    unsigned char _00[8];
    int m_08;
    s_QF_enemy m_0c[6];
    unsigned char _174[0x70];
};

class s_QF_Side {
public:
    void AddEnemyToGroup(char *name, int val);

    unsigned char _00[0x49c];
    int m_49c;
    s_QF_group m_4a0[1];
};

// FUNCTION: GAME 0x101d27a0
void s_QF_Side::AddEnemyToGroup(char *name, int val)
{
    int gi = m_49c - 1;
    int n = m_4a0[gi].m_08;
    if (n == 6) {
        COM_message("s_QF_Side::AddEnemyToGroup() limit");
        return;
    }
    m_4a0[gi].m_08 = n + 1;
    m_4a0[gi].m_0c[n].m_04 = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
    strcpy(m_4a0[gi].m_0c[n].m_04, name);
    m_4a0[gi].m_0c[n].m_00 = val;
}

struct s_GAM_heliSlot {
    unsigned char _00[0xa0];
    int m_a0;
};

struct s_GAM_heliView {
    unsigned char _00[8];
    s_GAM_heliSlot *m_08;
    unsigned int m_0c;

    s_GAM_heliSlot *Slot(unsigned int i) { return i >= m_0c ? 0 : &m_08[i]; }
};

class c_GAM_mwpRel {
public:
    void Release();

    unsigned char _00[0xa8];
    c_GAM_weapon *m_a8;
    int _ac;
    int m_b0;
    s_GAM_heliView *m_b4;
    unsigned int m_b8;
    c_ske_stream *m_bc[3];
};

// FUNCTION: GAME 0x101cf640
void c_GAM_mwpRel::Release()
{
    switch (m_b0) {
    case 0:
        break;
    case 1:
        m_b4->Slot(m_b8)->m_a0 = 0;
        COM_HELI_Release((c_COM_Heli *)m_b4);
        break;
    default:
        COM_message("c_GAM_mwpRel::Init(), unsupported link %d", m_b0);
    }
    for (int i = 0; i < 3; i++) {
        if (m_bc[i]) {
            ISKE_Release_c_AnimData(m_bc[i]);
            m_bc[i] = 0;
        }
    }
    if (m_a8) {
        m_a8->Release();
        m_a8 = 0;
    }
    if (this)
        HeapFree(g_heap, 0, this);
}

class c_ED_lmObj {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void SetParam(int id, void *v);

    unsigned long m_04;
};

struct s_ED_lmEnt {
    unsigned char _00[0x7c];
    int m_7c;
    c_ED_lmObj *m_80;
};

struct s_ED_lmSel {
    int _00;
    s_ED_lmEnt *m_04;
};

class c_ED_ent_list {
public:
    void ComSel_ChangeLMDensity(float *v);
    void ComSel_ChangeObjProp(unsigned char *src);

    unsigned char _00[0x2c];
    s_ED_lmSel *m_2c;
    unsigned int m_30;
};

// FUNCTION: GAME 0x100475d0
void c_ED_ent_list::ComSel_ChangeLMDensity(float *v)
{
    for (unsigned int i = 0; i < m_30; i++) {
        if (m_2c[i].m_04) {
            if (m_2c[i].m_04->m_7c == 1) {
                m_2c[i].m_04->m_80->SetParam(7, v);
                m_2c[i].m_04->m_80->SetParam(8, v + 1);
                m_2c[i].m_04->m_80->SetParam(9, v + 2);
            } else
                COM_message("c_ED_ent_list::ComSel_ChangeLMDensity() failed");
        }
    }
}

#define ED_SETBIT(cond, bit) \
    if (cond) o->m_04 |= (bit); else o->m_04 &= ~(bit)

// FUNCTION: GAME 0x10047660
void c_ED_ent_list::ComSel_ChangeObjProp(unsigned char *src)
{
    if (!m_30)
        return;
    for (unsigned int i = 0; i < m_30; i++) {
        if (!m_2c[i].m_04) {
            COM_message("c_ED_ent_list::ComSel_ChangeObjProp failed");
            continue;
        }
        c_ED_lmObj *o = m_2c[i].m_04->m_80;
        ED_SETBIT(src[0x14] & 1, 2);
        ED_SETBIT(src[0x14] & 2, 4);
        ED_SETBIT(src[0x14] & 4, 8);
        if (src[0x14] & 0x10)
            o->SetParam(0xf, (void *)1);
        else
            o->SetParam(0xf, 0);
        ED_SETBIT(src[0x14] & 0x20, 0x80);
        ED_SETBIT(src[0x14] & 0x40, 0x200);
        ED_SETBIT(src[0x14] & 0x80, 0x400);
    }
}

struct s_GAM_hent;
extern unsigned int g_1022fca0;
extern s_GAM_hent *g_1022fc9c;

struct s_ED_objPropSub {
    unsigned char _00[0x10];
    int m_10;
    int m_14;
    int m_18;
};

struct s_ED_objPropObj {
    void *vtbl;
    unsigned long m_04;
    unsigned char _08[0x20];
    s_ED_objPropSub *m_28;
};

struct s_ED_objPropDlg {
    int m_00;
    unsigned char m_04[6];
    unsigned char _0a[2];
    unsigned char m_0c[0xc];
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    unsigned int m_28;
    int m_2c;
};

// GLOBAL: GAME 0x106a520c
s_ED_objPropDlg g_106a520c;

// FUNCTION: GAME 0x10050990
void ED_ObjProps_Read()
{
    if (g_1022fca0 != 1) {
        COM_message("Only for single selection");
        return;
    }
    s_ED_lmEnt *e = ((s_ED_lmSel *)g_1022fc9c)->m_04;
    if (!e || e->m_7c != 1) {
        COM_message("Object (subentity) must be selected");
        return;
    }
    c_ED_lmObj *o = e->m_80;
    g_106a520c.m_00 = 1;
    g_106a520c.m_04[0] = (unsigned char)(o->m_04 >> 1) & 1;
    g_106a520c.m_04[1] = (unsigned char)(o->m_04 >> 8) & 1;
    g_106a520c.m_04[2] = (unsigned char)(o->m_04 >> 2) & 1;
    g_106a520c.m_04[3] = (unsigned char)(o->m_04 >> 7) & 1;
    g_106a520c.m_04[4] = (unsigned char)(o->m_04 >> 3) & 1;
    g_106a520c.m_04[5] = (unsigned char)(o->m_04 >> 9) & 1;
    o->SetParam(6, g_106a520c.m_0c);
    s_ED_objPropObj *po = (s_ED_objPropObj *)o;
    g_106a520c.m_18 = po->m_28->m_14;
    g_106a520c.m_1c = po->m_28->m_18;
    g_106a520c.m_20 = po->m_28->m_10;
    g_106a520c.m_24 = (o->m_04 >> 0x18) & 0xf;
    g_106a520c.m_28 = o->m_04 >> 0x1c;
    g_106a520c.m_2c = (o->m_04 >> 0x16) & 3;
}

struct s_QF_map {
    int m_00;
    int m_04;
    int m_08;
    char *m_0c;
    char *m_10;
    unsigned char _14[0x100];
};

class s_QF {
public:
    void AddMap(int a, int b, int c, char *name, char *thumb);

    unsigned char _00[0x2790];
    int m_2790;
    s_QF_map m_2794[0x20];
};

inline char *GAM_StrDup(char *s)
{
    char *d = (char *)HeapAlloc(g_heap, 0, strlen(s) + 1);
    strcpy(d, s);
    return d;
}

// FUNCTION: GAME 0x101d2190
void s_QF::AddMap(int a, int b, int c, char *name, char *thumb)
{
    char buf[0x100];
    if (m_2790 == 0x20)
        COM_message("s_QF::AddMap() - limit reached");
    s_QF_map *m = &m_2794[m_2790++];
    m->m_00 = a;
    m->m_04 = b;
    m->m_08 = c;
    m->m_0c = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
    strcpy(m->m_0c, name);
    sprintf(buf, "g\\textures\\thumbs\\%s.bmp", thumb);
    m->m_10 = (char *)HeapAlloc(g_heap, 0, strlen(buf) + 1);
    strcpy(m->m_10, buf);
}

struct s_QF_eqp {
    char *m_00;
    char *m_04;
};

struct s_QF_ally {
    char *m_00;
    char *m_04;
    int m_08;
    unsigned char _0c[0x28];
    int m_34;
    s_QF_eqp m_38[8];
};

class s_QF_SideA {
public:
    void AddAlly(unsigned int id, int a, char *ini, char *name);
    void AddAllyEqp(char *a, char *b);

    unsigned char _00[0x1cc];
    s_QF_ally m_1cc[6];
    unsigned char _49c[0xf24];
    int m_13c0;
};

// FUNCTION: GAME 0x101d2570
void s_QF_SideA::AddAlly(unsigned int id, int a, char *ini, char *name)
{
    char buf[0x100];
    if (id < 1 || id >= 6) {
        COM_message("s_QF_Side::AddAlly() - id [%d] out of range <1,%d>", id, 5);
        return;
    }
    m_1cc[id].m_08 = a;
    sprintf(buf, "ini\\players\\%s", ini);
    m_1cc[id].m_00 = (char *)HeapAlloc(g_heap, 0, strlen(buf) + 1);
    strcpy(m_1cc[id].m_00, buf);
    m_1cc[id].m_04 = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
    strcpy(m_1cc[id].m_04, name);
    m_13c0 = id;
}

// FUNCTION: GAME 0x101d2690
void s_QF_SideA::AddAllyEqp(char *a, char *b)
{
    int n = m_1cc[m_13c0].m_34;
    if (n == 8) {
        COM_message("s_QF_Side::AddAllyEqp() - limit");
        return;
    }
    m_1cc[m_13c0].m_34 = n + 1;
    m_1cc[m_13c0].m_38[n].m_00 = (char *)HeapAlloc(g_heap, 0, strlen(a) + 1);
    strcpy(m_1cc[m_13c0].m_38[n].m_00, a);
    m_1cc[m_13c0].m_38[n].m_04 = (char *)HeapAlloc(g_heap, 0, strlen(b) + 1);
    strcpy(m_1cc[m_13c0].m_38[n].m_04, b);
}

struct s_QF_enemyEx {
    int m_00;
    char *m_04;
    int m_08;
    s_QF_eqp m_0c[6];
};

struct s_QF_groupEx {
    unsigned char _00[8];
    int m_08;
    s_QF_enemyEx m_0c[6];
    unsigned char _174[0x70];
};

class s_QF_SideE {
public:
    void AddEnemyToGroupEqp(char *a, char *b);

    unsigned char _00[0x49c];
    int m_49c;
    s_QF_groupEx m_4a0[1];
};

// FUNCTION: GAME 0x101d2860
void s_QF_SideE::AddEnemyToGroupEqp(char *a, char *b)
{
    int gi = m_49c - 1;
    int ei = m_4a0[gi].m_08;
    int n = m_4a0[gi].m_0c[ei].m_08;
    if (n == 6) {
        COM_message("s_QF_Side::AddEnemyToGroupEqp() limit");
        return;
    }
    m_4a0[gi].m_0c[ei].m_08 = n + 1;
    m_4a0[gi].m_0c[ei].m_0c[n].m_00 = (char *)HeapAlloc(g_heap, 0, strlen(a) + 1);
    strcpy(m_4a0[gi].m_0c[ei].m_0c[n].m_00, a);
    m_4a0[gi].m_0c[ei].m_0c[n].m_04 = (char *)HeapAlloc(g_heap, 0, strlen(b) + 1);
    strcpy(m_4a0[gi].m_0c[ei].m_0c[n].m_04, b);
}

class c_GAM_clayUpd {
public:
    void Func_101d4770(int a, int b, int c, c_Vector3 *pos, int d); // 0x101d4770
};

#pragma pack(push, 1)
struct s_GAM_clayMsg {
    unsigned char m_type;
    int m_01;
    int m_05;
    int m_09;
    c_Vector3 m_0d;
    int m_19;
};
#pragma pack(pop)

extern int g_1020da78[0x47];
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

// STUB: GAME 0x101d4170 original keeps b in ebp and a in edi; ours reloads b
void GAM_Claymore_Update(int a, int b, int c, c_Vector3 *pos, int d, int send)
{
    s_GAM_clayEnt *e;
    unsigned int i;
    for (i = 0; i < g_1082ed68; i++)
        if (g_1082ed6c[i]->m_08 == (unsigned long)c && g_1082ed6c[i]->m_04 == (unsigned long)b)
            break;
    if (i == g_1082ed68) {
        if (g_1082ed68 == 0x100) {
            COM_message("GAM_Claymore_Update() - limit reached");
            return;
        }
        e = (s_GAM_clayEnt *)HeapAlloc(g_heap, 0, 0x24);
        g_1082ed6c[g_1082ed68] = e;
        g_1082ed68++;
        memset(e, 0, 0x24);
    } else
        e = g_1082ed6c[i];
    s_GAM_clayMsg m;
    ((c_GAM_clayUpd *)e)->Func_101d4770(a, b, c, pos, d);
    if (send) {
        m.m_type = 0x7c;
        m.m_01 = a;
        m.m_05 = b;
        m.m_09 = c;
        m.m_0d = *pos;
        m.m_19 = d;
        GAM_1014b640(c, &m, 0x1d, 1, 0);
    } else if (g_1020da78[0]) {
        m.m_type = 0x7d;
        m.m_01 = a;
        m.m_05 = b;
        m.m_09 = c;
        m.m_0d = *pos;
        m.m_19 = d;
        GAM_1014b800(2, &m, 0x1d, 1, 0);
    }
}

struct s_GAM_bomb {
    float m_00;
    c_Vector3 m_04;
    float m_10;
    int m_14;
    int _18;
    float m_1c;
    float m_20;
    int m_24;
    unsigned char _28[0x280];
    int m_2a8;
};

struct s_GAM_mpPl;
s_GAM_mpPl *GAM_MpPl_1014b590(int id);              // 0x1014b590

struct s_GAM_bombPl {
    unsigned char _00[0x14];
    int m_14;
    unsigned char _18[0x2fec];
    float m_3004;
};

#define GAM_BOMBS ((s_GAM_bomb *)g_106b4608)

// FUNCTION: GAME 0x100d1e50
void GAM_BombingMP_Init(int id, float *pos)
{
    unsigned int i;
    for (i = 0; i < 64; i++)
        if (!GAM_BOMBS[i].m_14)
            break;
    if (i == 64) {
        COM_message("GAM_BombingMP_Init() failed");
        return;
    }
    s_GAM_bombPl *p = (s_GAM_bombPl *)GAM_MpPl_1014b590(id);
    if (!p || p->m_3004 > 0.0f)
        return;
    p->m_3004 = 110.0f;
    float t = p->m_14 == 0 ? 10.0f : 20.0f;
    c_Vector3 v;
    GAM_BOMBS[i].m_2a8 = id;
    v.x = pos[0];
    v.y = pos[1];
    GAM_BOMBS[i].m_00 = t;
    v.z = 0.0f;
    GAM_BOMBS[i].m_04 = v;
    GAM_BOMBS[i].m_10 = 14.0f;
    GAM_BOMBS[i].m_14 = 0x18;
    GAM_BOMBS[i].m_24 = 0;
    GAM_BOMBS[i].m_1c = 0.4f;
    GAM_BOMBS[i].m_20 = 0.9f;
}

// FUNCTION: GAME 0x100d9da0
void GAM_PLB_Do(unsigned int id, char *name)
{
    if (id && id <= 0x40) {
        if (g_106c61d8[id].m_mem) {
            if (!COM_TXT_strings_same((char *)g_106c61d8[id].m_mem, name))
                COM_message("GAM_PLB_Do(%d,%s) already initialized (%s)", id, name, g_106c61d8[id].m_mem);
            return;
        }
        if (!BF_FileExist(name)) {
            COM_message("GAM_PLB_Do(%d,%s) file not found", id, name);
            return;
        }
        g_106c61d8[id].m_nod = BES_Load(name, 0, 0);
        if (g_106c61d8[id].m_nod) {
            XBES_Add_Scene(g_106c61d8[id].m_nod);
            g_106c61d8[id].m_mem = HeapAlloc(g_heap, 0, strlen(name) + 1);
            strcpy((char *)g_106c61d8[id].m_mem, name);
        } else
            COM_message("GAM_PLB_Do(%d,%s) init failed", id, name);
    } else
        COM_message("GAM_PLB_Do(%d,%s) : id out of range [1,%d]", id, name, 0x40);
}

struct s_GAM_singleGame {
    unsigned int m_00;
    unsigned long m_04;
    int m_08;
    int m_0c;
    unsigned char _10[0x44];
};

struct s_GAM_gameEnum {
    int m_00;
    unsigned short *m_04;
    int m_08;
    char *m_0c;
};

extern unsigned int g_1082ba9c;
// GLOBAL: GAME 0x106c1bdc
char g_106c1bdc[0x80][0x20];

#define GAM_SGAMES ((s_GAM_singleGame *)g_106b4538)

// FUNCTION: GAME 0x100ceda0
int GAM_PLAY_EnumSingleGames(s_GAM_gameEnum *out, unsigned int *count)
{
    unsigned int n = 0;
    unsigned int i;
    for (i = 0; i < (unsigned int)g_106ae1f4; i++)
        if (GAM_SGAMES[i].m_0c)
            n++;
    int ok = *count >= n;
    if (out && ok) {
        n = 0;
        for (i = 0; i < (unsigned int)g_106ae1f4; i++) {
            if (GAM_SGAMES[i].m_0c && GAM_SGAMES[i].m_00 <= g_1082ba9c) {
                if (n == 0x80) {
                    COM_message("GAM_PLAY_EnumSingleGames() error");
                    break;
                }
                out[n].m_00 = i;
                out[n].m_08 = GAM_SGAMES[i].m_08;
                out[n].m_04 = WTXT_Get(GAM_SGAMES[i].m_04);
                sprintf(g_106c1bdc[n], "g\\textures\\thumbs\\thumb%d.bmp", GAM_SGAMES[i].m_00);
                if (!BF_FileExist(g_106c1bdc[n]))
                    out[n].m_0c = "g\\textures\\thumbs\\default.bmp";
                else
                    out[n].m_0c = g_106c1bdc[n];
                n++;
            }
        }
    }
    *count = n;
    return ok;
}

struct s_GAM_eqp3Slot {
    char *m_00;
    unsigned int m_04;
    void *m_08;
    s_NOD *m_0c;
};

class c_GAM_eqp3pv {
public:
    void Eqp3pv_Add(unsigned int slot, unsigned int plb, char *eqp);

    unsigned char _00[0x378];
    c_ISKE *m_378;
    unsigned char _37c[0x65c];
    s_GAM_eqp3Slot m_9d8[4];
};

// FUNCTION: GAME 0x1017e920
void c_GAM_eqp3pv::Eqp3pv_Add(unsigned int slot, unsigned int plb, char *eqp)
{
    if (slot >= 4) {
        COM_message("Eqp3pv_Add() - slot_id (%d) out of range", slot);
        return;
    }
    if (plb > 0x40) {
        COM_message("Eqp3pv_Add() - plb_id (%d) out of range", plb);
        return;
    }
    if (!g_106c61d8[plb].m_nod) {
        COM_message("Eqp3pv_Add() - plb_id (%d) not loaded", plb);
        return;
    }
    if (m_9d8[slot].m_04) {
        COM_message("Eqp3pv_Add() - slot (%d) already used", slot);
        return;
    }
    if (!BF_FileExist(eqp)) {
        COM_message("Eqp3pv_Add() - eqp file (%s) not found", eqp);
        return;
    }
    m_9d8[slot].m_04 = plb;
    m_9d8[slot].m_00 = (char *)HeapAlloc(g_heap, 0, strlen(eqp) + 1);
    strcpy(m_9d8[slot].m_00, eqp);
    m_9d8[slot].m_0c = BES_NOD_Duplicate(g_106c61d8[plb].m_nod, 0, 0, 0);
    m_9d8[slot].m_08 = EQP_LoadFile(eqp);
    ISKE_AddAttObjExt(m_378, m_9d8[slot].m_0c, m_9d8[slot].m_08, 0);
}
