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
