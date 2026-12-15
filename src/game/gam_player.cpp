// game.dll - players (c_GAM_player) and the player list.
#include "gam_player.h"

// The player that c_GAM_PL_LIST::RemovePlayer forgets when it is removed.
// GLOBAL: GAME 0x1080d458
c_GAM_player *g_curPlayer;

// FUNCTION: GAME 0x10188360
void c_GAM_player::RemoveAmmo(short type, int count)
{
    short *ammo = &m_ammo[type];
    if ((short)count > *ammo) {
        COM_message("c_GAM_player::RemoveAmmo, failed");
        *ammo = 0;
        return;
    }
    *ammo -= count;
}

// FUNCTION: GAME 0x101883b0
void c_GAM_player::SetAmmo(unsigned int type, int count)
{
    if (type >= GAM_PL_AMMO_TYPES) {
        COM_message("c_GAM_player::SetAmmo(%d,%d) - ammo_type out of range", type, count);
        return;
    }
    m_ammo[type] = count;
}

// FUNCTION: GAME 0x1018c8c0
int c_GAM_player::GetNextPhaseInt()
{
    switch (m_phase) {
    case 0:
        return (int)m_phaseTime;
    case 1:
    case 6:
        return 1;
    case 3:
    case 5:
        return 2;
    case 2:
    case 4:
        return 0;
    default:
        COM_message("c_GAM_player::GetNextPhaseInt() failed: %d", m_phase);
        return 0;
    }
}

// FUNCTION: GAME 0x1018ddb0
int c_GAM_player::GetAnimStyle(int from)
{
    if (from == -1) {
        if (m_animRef)
            return m_animRef->m_anims->m_animStyle;
        return 1;
    }
    if (from)
        return from == 6;
    LG(2, "c_GAM_player::GetAnimStyle: from 0");
    return 0;
}

// FUNCTION: GAME 0x10191750
void c_GAM_PL_LIST::AddPlayer(c_GAM_player *pl)
{
    LG(3, "c_GAM_PL_LIST::AddPlayer( %x )  , added as: %d", pl, m_count);
    m_players[m_count] = pl;
    m_count++;
}

// FUNCTION: GAME 0x10191780
void c_GAM_PL_LIST::RemovePlayer(c_GAM_player *pl)
{
    for (unsigned int i = 0; i < m_count; i++) {
        if (m_players[i] == pl) {
            LG(3, "c_GAM_PL_LIST::RemovePlayer( %x ) , removed", pl);
            if (m_players[i] == g_curPlayer)
                g_curPlayer = NULL;
            m_count--;
            m_players[i] = m_players[m_count];
            return;
        }
    }
    LG(1, "c_GAM_PL_LIST::RemovePlayer( %x ) , not found", pl);
}

// FUNCTION: GAME 0x101883a0
short c_GAM_player::GetAmmo(short type)
{
    return m_ammo[type];
}

// FUNCTION: GAME 0x1018b980
void c_GAM_player::Set_d0(float x, float y, float z)
{
    // The three parameters are adjacent on the stack and copied as one vector.
    m_d0 = *(c_Vector3 *)&x;
}

// FUNCTION: GAME 0x1018b9a0
c_Vector3 c_GAM_player::Get_d0()
{
    return m_d0;
}

// FUNCTION: GAME 0x1018b9e0
void c_GAM_player::Set_dc(float x, float y, float z)
{
    m_dc = x;
    m_e0 = y;
    m_e4 = z;
}

// FUNCTION: GAME 0x1018ba10
void c_GAM_player::Set_fc(float v)
{
    m_fc = v;
    m_100 = v;
    m_104 = v;
}

// FUNCTION: GAME 0x1018ba50
void c_GAM_player::Set_34c(const c_Vector3 *v)
{
    m_34c = v->x;
    m_350 = v->y;
    m_35c = m_358 = m_354 = 0.0f;
    m_360 = v->z;
}

// FUNCTION: GAME 0x1018c7c0
float c_GAM_player::Get_364()
{
    return m_364 + m_368 * 0.4f;
}

// FUNCTION: GAME 0x1018c7e0
void c_GAM_player::Add_364(float v)
{
    m_364 += v;
}

// FUNCTION: GAME 0x1018c890
int c_GAM_player::Get_328State()
{
    if (m_phaseTime == 2.0f)
        return 2;
    if (m_phaseTime >= 1.0f)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x1018cc80
int c_GAM_player::Is_2d0_08_NotPositive()
{
    return m_2d0->m_08 <= 0.0f;
}

// FUNCTION: GAME 0x1018cca0
int c_GAM_player::Is_2d0_Inside()
{
    return -m_2d0->m_10 >= m_2d0->m_08;
}

// FUNCTION: GAME 0x1018d140
int c_GAM_player::LineCollideThru(s_ISKE_COL_info *info)
{
    if (m_col && m_col->m_iskeCol)
        return ISKE_COL_LineCollideThru(m_col->m_iskeCol, info);
    return 0;
}

// FUNCTION: GAME 0x1018ec70
void GAM_PL_CurPlayer_1018d770()
{
    if (g_curPlayer)
        g_curPlayer->Func_1018d770();
}

// FUNCTION: GAME 0x10190a50
void c_GAM_player::Reset_49c()
{
    m_49c->m_000 = 0;
    m_49c->m_204 = 0;
}

// FUNCTION: GAME 0x101912c0
void c_GAM_player::Max_b34(float v)
{
    if (v > m_b34)
        m_b34 = v;
}
