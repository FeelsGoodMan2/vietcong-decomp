// game.dll - players (c_GAM_player) and the player list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gam_player.h"

// The player that c_GAM_PL_LIST::RemovePlayer forgets when it is removed.
// GLOBAL: GAME 0x1080d458
c_GAM_player *g_curPlayer;

// GLOBAL: GAME 0x1080c770
c_GAM_PL_LIST g_plList;

// GLOBAL: GAME 0x1082f958
s_GAM_ammoType g_ammoTypes[GAM_PL_AMMO_TYPES];

// GLOBAL: GAME 0x106bf1cc
s_GAM_106bf1cc g_106bf1cc[1];

// GLOBAL: GAME 0x10779074
signed char g_10779074[7];

// GLOBAL: GAME 0x10803618
c_GAM_10803618 g_10803618;

// GLOBAL: GAME 0x10778120
c_GAM_10778120 g_10778120;

// GLOBAL: GAME 0x10830024
s_GAM_pickDesc *g_pickDescs[1];

// GLOBAL: GAME 0x1077774c
HANDLE g_heap;

// GLOBAL: GAME 0x10777d2c
int g_10777d2c;

// GLOBAL: GAME 0x10777d28
c_GAM_10777d28 g_10777d28;

// GLOBAL: GAME 0x10804014
s_GAM_animEntry *g_plAnims[GAM_ANIM_SETS][GAM_ANIM_IDS];

// GLOBAL: GAME 0x10210c4c
float g_healFactor[4] = {1.0f, 0.92f, 0.8f, 0.6f};

// GLOBAL: GAME 0x1080d608
unsigned int g_difficulty;

// GLOBAL: GAME 0x1020da7c
int g_1020da7c;

// GLOBAL: GAME 0x1080d464
void *g_1080d464;

// GLOBAL: GAME 0x10778334
float g_10778334;

// GLOBAL: GAME 0x106b4558
int g_106b4558;

// GLOBAL: GAME 0x10803ff0
c_Vector3 g_stanceSize[3];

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
        if (m_curWeapon)
            return m_curWeapon->m_def->m_animStyle;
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
    m_dc.x = x;
    m_dc.y = y;
    m_dc.z = z;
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
    return m_2d0->m_health <= 0.0f;
}

// FUNCTION: GAME 0x1018cca0
int c_GAM_player::Is_2d0_Inside()
{
    return m_2d0->IsBelowLimit();
}

// FUNCTION: GAME 0x1018d140
int c_GAM_player::LineCollideThru(s_ISKE_COL_info *info)
{
    if (m_iske && m_iske->m_col)
        return ISKE_COL_LineCollideThru(m_iske->m_col, info);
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

// FUNCTION: GAME 0x10187c30
void c_GAM_player::SetWeapon_f8(int id, int v)
{
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i] && m_weapons[i]->m_def->m_type == 12 && m_weapons[i]->m_c8 == id) {
            m_weapons[i]->m_f8 = v;
            return;
        }
    }
}

// FUNCTION: GAME 0x10188310
int c_GAM_player::AddAmmo(short type, int count)
{
    if (m_ammo[type] == g_ammoTypes[type].m_max)
        return 0;
    m_ammo[type] += count;
    if (m_ammo[type] > g_ammoTypes[type].m_max)
        m_ammo[type] = g_ammoTypes[type].m_max;
    return 1;
}

// FUNCTION: GAME 0x1018bcb0
c_Vector3 c_GAM_player::GetWorldNeckPos()
{
    c_Vector3 pos;
    if (!SKE_GetBoneEndLoc(m_iske->m_skelet, 11, &pos))
        COM_message("c_GAM_player::GetWorldNeckPos() failed");
    return pos;
}

// FUNCTION: GAME 0x1018c800
void c_GAM_player::ResetPhase(float t)
{
    m_phaseTime = t;
    m_30c = 0;
    m_phase = 0;
    m_314 = 0;
    m_318 = 0;
    m_31c = 0;
    m_320 = 0;
    m_324 = 0;
    if (t < 0.0f || t > 2.0f) {
        COM_message("cur_phase error 3");
        m_phaseTime = 1.0f;
    }
}

// FUNCTION: GAME 0x1018ccc0
int c_GAM_player::UpdateColObj()
{
    COL_OBJ_SetPos(m_colObj, &m_d0);
    COL_OBJ_SetSphPtr(m_colObj, Func_10187a30(0));
    return COL_OBJ_NoCollideStatic(m_colObj, 1);
}

// FUNCTION: GAME 0x1018d240
int c_GAM_player::Get_2d0Entry(char key)
{
    s_GAM_PL_stat *e = m_2d0->Find(key);
    if (e)
        return e->m_08;
    return 0;
}

// FUNCTION: GAME 0x1018d430
void c_GAM_player::ReleaseWeaponAfterTime(c_GAM_weapon *w, float time)
{
    if (m_releaseSlot) {
        COM_message("c_GAM_player::ReleaseWeaponAfterTime() error 0");
        return;
    }
    unsigned int i;
    for (i = 1; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i] == w)
            break;
    }
    if (i == GAM_PL_WEAPONS) {
        COM_message("c_GAM_player::ReleaseWeaponAfterTime() error 1");
        return;
    }
    m_releaseTime = time;
    m_releaseSlot = i;
}

// The original calls this from its only caller (0x1018ec70) instead of
// inlining it as /Ob2 otherwise would.
#pragma auto_inline(off)

// FUNCTION: GAME 0x1018d770
void c_GAM_player::Func_1018d770()
{
    if (m_640 > 0.0f) {
        int a = (int)(m_640 / m_644 * m_648);
        GAM_HUD_1011bbc0(m_64c, m_650, m_654, m_658, (a << 24) + 0xffffff);
    }
}

#pragma auto_inline(on)

// FUNCTION: GAME 0x1018eaf0
void GAM_PL_UpdateAll()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        if (g_plList.m_players[i]->m_000) {
            g_plList.m_players[i]->Func_1018a2b0(1);
            ISKE_SetTransformAttObjs(g_plList.m_players[i]->m_iske, 1);
        }
    }
}

// FUNCTION: GAME 0x101876e0
c_Vector3 *c_GAM_player::GetStanceSize(int stance)
{
    switch (stance) {
    case 0:
        g_stanceSize[0].x = 1.62f;
        g_stanceSize[0].z = 1.62f;
        g_stanceSize[0].y = 1.59f;
        break;
    case 1:
        g_stanceSize[1].x = 0.7f;
        g_stanceSize[1].y = 1.15f;
        g_stanceSize[1].z = 1.0f;
        break;
    case 2:
        g_stanceSize[2].x = 0.16f;
        g_stanceSize[2].z = 0.16f;
        g_stanceSize[2].y = 0.36f;
        break;
    }
    return &g_stanceSize[stance];
}

// FUNCTION: GAME 0x101883e0
void c_GAM_player::UpdateWeapons()
{
    for (int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i]) {
            m_weapons[i]->Func_101ca7f0();
            m_weapons[i]->Func_101c6c60();
            int r = GAM_100cd610(m_weapons[i]->m_def->m_00, 0);
            if (!r || g_106bf1cc[r].m_00 != 2)
                m_weapons[i]->Func_101c69a0();
        }
    }
}

// FUNCTION: GAME 0x1018d170
void c_GAM_player::Func_1018d170()
{
    for (unsigned int i = 0; i < m_2d0->m_numEntries; i++) {
        m_2d0->m_entries[i].UpdateLevel();
        switch (m_2d0->m_entries[i].m_key) {
        case 6:
            if (g_10779074[0] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[0] - 1;
            break;
        case 0:
            if (g_10779074[1] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[1] - 1;
            break;
        case 1:
            if (g_10779074[2] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[2] - 1;
            break;
        case 2:
            if (g_10779074[3] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[3] - 1;
            break;
        case 3:
            if (g_10779074[4] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[4] - 1;
            break;
        case 4:
            if (g_10779074[5] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[5] - 1;
            break;
        case 5:
            if (g_10779074[6] > 0)
                m_2d0->m_entries[i].m_15 = g_10779074[6] - 1;
            break;
        }
    }
}

// FUNCTION: GAME 0x1018d360
void c_GAM_player::SetWeapon(int slot, int id, int arg)
{
    if (m_weapons[slot])
        RemoveWeapon(m_weapons[slot]);
    m_weaponIds[slot] = id;
    m_weapons[slot] = GAM_WEAP_Create(this, id, arg);
    if (m_weapons[slot] && m_weapons[slot]->m_def->m_84 < 1.0f)
        m_weapons[slot]->m_def->m_84 = 2.0f;
}

// FUNCTION: GAME 0x1018d4a0
void c_GAM_player::RemoveWeapon(c_GAM_weapon *w)
{
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i] == w) {
            if (m_curWeapon == w) {
                w->Func_101ca7f0();
                w->Func_101c6c60();
                m_curWeapon = NULL;
                m_curWeaponId = 0;
            }
            if (m_weapons[i]) {
                m_weapons[i]->Release();
                m_weapons[i] = NULL;
            }
            m_weaponIds[i] = 0;
            return;
        }
    }
}

// FUNCTION: GAME 0x1018d510
c_GAM_weapon *c_GAM_player::EnsureWeapon()
{
    if (!m_curWeapon && m_04 == 3 && m_678->m_c04 < 2) {
        SelectWeapon(2);
        if (!m_curWeapon) {
            SelectWeapon(1);
            if (!m_curWeapon)
                SelectWeapon(0);
        }
    }
    return m_curWeapon;
}

// FUNCTION: GAME 0x1018d570
s_GAM_weapDef *c_GAM_player::EnsureWeaponDef()
{
    c_GAM_weapon *w = EnsureWeapon();
    if (!w)
        return NULL;
    return w->m_def;
}

// FUNCTION: GAME 0x1018dcf0
int c_GAM_player::GetLookPoints(c_Vector3 *out, unsigned char flags)
{
    int n = 0;
    if (flags & 4) {
        out[0].x = 0.0f;
        out[0].y = 0.0f;
        out[0].z = 0.5f;
        n = 1;
    }
    if (flags & 2) {
        out[n].x = 0.0f;
        out[n].y = -0.35f;
        out[n].z = 0.85f;
        n++;
        out[n].x = -0.35f;
        out[n].y = 0.25f;
        out[n].z = 0.85f;
        n++;
        out[n].x = 0.35f;
        out[n].y = 0.25f;
        out[n].z = 0.85f;
        n++;
    }
    if (flags & 1) {
        out[n].x = 0.0f;
        out[n].y = 0.0f;
        out[n].z = GetStanceSize(0)->x + 0.1f;
        n++;
    }
    return n;
}

// STUB: GAME 0x1018de00
// Matches except that the original's switch has a separate default block that
// reloads id from the stack; VC6 merges it into the shared tail here.
int c_GAM_player::GetAnimId(int id)
{
    int flag = m_324 != 0.0f;
    switch (id) {
    case 0:
        if (flag)
            id = 0x259;
        else
            id = 0x258;
        break;
    case 1:
        if (flag)
            id = 0x25b;
        else
            id = 0x25a;
        break;
    case 2:
        id = 0x25e;
        break;
    case 3:
        id = 0x25f;
        break;
    case 4:
        id = 0x25c;
        break;
    case 5:
        id = 0x25d;
        break;
    }
    if (!flag) {
        switch (m_04) {
        case 1:
            id += 20;
            break;
        case 3:
            if (m_678->m_24c || m_678->m_328 > 0)
                id += 20;
            break;
        }
    }
    return id;
}

// FUNCTION: GAME 0x1018e4d0
void c_GAM_player::SelectWeapon(unsigned int slot)
{
    if (slot < GAM_PL_NO_WEAPON && !m_weapons[slot])
        return;
    if (m_curWeapon) {
        m_lastWeaponType = m_curWeapon->m_def->m_00;
        m_curWeapon->Func_101ca7f0();
        m_curWeapon->Func_101c6c60();
    }
    if (slot < GAM_PL_NO_WEAPON) {
        m_curWeapon = m_weapons[slot];
        m_curWeaponId = m_weaponIds[slot];
        m_curWeapon->Func_101c6bf0();
        if (this == g_curPlayer)
            g_10803618.Func_101ac350(1, 0);
    } else {
        m_curWeapon = NULL;
        m_curWeaponId = 0;
    }
}

// FUNCTION: GAME 0x1018ec00
void GAM_PL_Func_1018ec00()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        if (g_plList.m_players[i]->m_000) {
            int a = 0;
            if (g_plList.m_players[i] == g_curPlayer && g_10778120.Func_10102d30() == 3
                && g_curPlayer->m_2d0->m_health > 0.0f)
                a = 1;
            g_plList.m_players[i]->Func_10189b40(a);
        }
    }
}

// FUNCTION: GAME 0x1018ec80
c_GAM_player *GAM_PL_FindByNetId(unsigned int id)
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *pl = g_plList.m_players[i];
        if ((((pl->m_08 << 8) + pl->m_0c) << 16) + pl->m_10 == id)
            return g_plList.m_players[i];
    }
    return NULL;
}

// FUNCTION: GAME 0x1018ecd0
void GAM_PL_ProximityCheck(s_sphere *s)
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *pl = g_plList.m_players[i];
        if (~pl->m_c8 & 0x2000) {
            if ((pl->m_d0 - s->pos).Length() < s->radius + 1.0f)
                pl->Func_1017e6e0(4);
        }
    }
}

// FUNCTION: GAME 0x1018ed80
void GAM_PL_Clear_24(c_GAM_PL_18 *a, s_GAM_PL_1c *b)
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *pl = g_plList.m_players[i];
        if (pl->m_14 && pl->m_18 == a && pl->m_1c == b) {
            g_plList.m_players[i]->m_24 = 0;
            return;
        }
    }
}

// FUNCTION: GAME 0x1018edd0
void GAM_PL_GetPositions(c_Vector3 *out, unsigned int *count)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        out[n++] = g_plList.m_players[i]->m_d0;
        if (n == *count)
            return;
    }
    *count = n;
}

// FUNCTION: GAME 0x10178c30
void c_GAM_player::PICK_DoAmmo(int id)
{
    s_GAM_pickItem *item = GAM_100cd590(id);
    if (item) {
        s_GAM_pickDesc *desc = g_pickDescs[*item->GetDescIndex()];
        for (int i = 0; i < 2; i++) {
            if (desc->m_ammo[i].m_type) {
                AddAmmo(desc->m_ammo[i].m_type, m_pickAmmo[i]);
                m_pickAmmo[i] = 0;
            }
        }
    } else
        COM_message("c_GAM_player::PICK_DoAmmo() error");
}

// FUNCTION: GAME 0x1017e8e0
void c_GAM_player::SetHandVariation(unsigned int hand, char var, float f)
{
    if (hand > 1) {
        COM_message("SetHandVariation, wrong hand id: %d", hand);
        return;
    }
    m_hands[hand].m_f = f;
    m_hands[hand].m_variation = var;
}

// FUNCTION: GAME 0x101711a0
void s_GAM_PL_stats::SaveGlobals(unsigned int id)
{
    SC_sgf(id, m_health);
    SC_sgf(id + 1, m_maxHealth);
}

// FUNCTION: GAME 0x101711d0
void s_GAM_PL_stats::LoadGlobals(unsigned int id)
{
    float v = SC_ggf(id);
    if (v > 0.0f) {
        m_health = v;
        m_maxHealth = SC_ggf(id + 1);
    }
}

// FUNCTION: GAME 0x10171210
void s_GAM_PL_stats::Load(char *buf, int *pos)
{
    *(int *)&m_health = *(int *)(buf + *pos);
    *pos += 8;
    *(int *)&m_10 = *(int *)(buf + *pos);
    *pos += 4;
    m_14 = *(int *)(buf + *pos);
    *pos += 4;
    *(int *)&m_maxHealth = *(int *)(buf + *pos);
    *pos += 4;
    unsigned int count = *(unsigned int *)(buf + *pos);
    *pos += 4;
    for (unsigned int i = 0; i < count; i++) {
        char key = buf[*pos];
        *pos += 1;
        float v = *(float *)(buf + *pos);
        *pos += 4;
        for (unsigned int j = 0; j < m_numEntries; j++) {
            if (m_entries[j].m_key == key) {
                m_entries[j].m_value = v;
                m_entries[j].UpdateLevel();
                break;
            }
        }
    }
}

// FUNCTION: GAME 0x10172430
void c_GAM_player::AttachObj(const char *bes, const char *eqp)
{
    GAM_1016ee70(m_iske, bes, eqp, 0, 0, 0, 0);
}

// FUNCTION: GAME 0x10172460
void c_GAM_player::ReleaseAttObjs()
{
    ISKE_ReleaseAttObjs(m_iske, 0);
}

// FUNCTION: GAME 0x10172560
void c_GAM_player::ReleaseSphDO()
{
    if (m_sphdo) {
        COM_COL_SphDO_Remove((s_COM_COL_sphdo *)m_sphdo);
        if (m_sphdo->m_38)
            HeapFree(g_heap, 0, m_sphdo->m_38);
        if (m_sphdo) {
            HeapFree(g_heap, 0, m_sphdo);
            m_sphdo = NULL;
        }
    }
}

// FUNCTION: GAME 0x10172ca0
void c_GAM_player::AddAnim(s_GAM_anim *anim)
{
    if (m_numAnims == 4)
        return;
    s_GAM_PL_anim *a = &m_anims[m_numAnims++];
    a->m_time = 0.0f;
    a->m_speed = 1.0f;
    a->m_anim = anim;
    a->m_length = (float)(anim->m_data->m_frames - 1) / anim->m_data->m_fps;
}

// FUNCTION: GAME 0x10173210
int GAM_IsAnimId_10173210(unsigned int id)
{
    switch (id) {
    case 0:
    case 1:
    case 50:
    case 130:
    case 131:
    case 132:
    case 133:
    case 160:
    case 161:
    case 162:
    case 163:
    case 200:
    case 201:
    case 203:
    case 250:
    case 330:
    case 331:
    case 332:
    case 333:
    case 360:
    case 361:
    case 362:
    case 363:
    case 400:
    case 450:
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10191e40
int s_GAM_PL_stat::AddValue(float *add, int *out)
{
    m_value += *add;
    int idx = -1;
    unsigned int i;
    for (i = 0; i < m_numLevels; i++) {
        if (m_levels[i].m_08 <= *add)
            idx = i;
    }
    if (idx != -1) {
        if (m_value < m_levels[idx].m_threshold)
            m_value = m_levels[idx].m_threshold;
    }
    int ret = UpdateLevel();
    for (i = 0; i < m_numLevels; i++) {
        if (m_levels[i].m_level == m_level)
            break;
    }
    *out = 0;
    if (i < m_numLevels && m_levels[i].m_14 == 3)
        *out = 1;
    return ret;
}

// FUNCTION: GAME 0x10191f00
int s_GAM_PL_stat::UpdateLevel()
{
    int changed = 0;
    int level;
    if (m_numLevels > 0) {
        for (int i = m_numLevels - 1; i >= 0; i--) {
            if (m_value >= m_levels[i].m_threshold) {
                level = m_levels[i].m_level;
                goto found;
            }
        }
    }
    level = 0;
found:
    if (m_level < level)
        changed = 1;
    m_level = level;
    if (g_106b4558 == 2)
        m_15 = level;
    else
        m_15 = 0;
    return changed;
}

// FUNCTION: GAME 0x10191f80
int s_GAM_PL_stats::IsBelowLimit()
{
    return -m_10 >= m_health;
}

// FUNCTION: GAME 0x10191fa0
void s_GAM_PL_stats::Func_10191fa0()
{
    m_health = 0.0f;
    m_owner->Func_10188e70(-m_10, 0, 0, -1.0f, 0);
}

// FUNCTION: GAME 0x10191fd0
int s_GAM_PL_stats::IsWounded()
{
    return m_health > 0.0f && m_health < m_maxHealth;
}

// FUNCTION: GAME 0x10192000
void s_GAM_PL_stats::Func_10192000()
{
    if (-m_10 < m_health) {
        if (m_health <= 0.0f)
            m_owner->m_a78 = -5.0f;
        Func_10192080(0);
    }
}

// FUNCTION: GAME 0x10192040
s_GAM_PL_stat *s_GAM_PL_stats::Find(char key)
{
    for (unsigned int i = 0; i < m_numEntries; i++) {
        if (m_entries[i].m_key == key)
            return &m_entries[i];
    }
    return NULL;
}

// FUNCTION: GAME 0x10177ce0
// Same code except that VC6 schedules "add esp, 8" one instruction earlier.
float c_GAM_player::GetSAreaValue()
{
    if (m_sareaBlend == 1.0f)
        return COM_SAREA_Get(m_sarea)->m_30 * 0.01f;
    return (COM_SAREA_Get(m_sarea)->m_30 * m_sareaBlend + (COM_SAREA_Get(m_sarea2)->m_30 * (1.0f - m_sareaBlend))) * 0.01f;
}

// FUNCTION: GAME 0x10179710
int c_GAM_player::GetWeaponClass()
{
    if (m_10 == 1 && m_678 && g_curPlayer && g_curPlayer->m_08 == m_678->m_owner->m_08
        && g_curPlayer->m_0c == m_678->m_owner->m_0c)
        return g_10777d2c != 7 ? 100 : 0;
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i]) {
            switch (m_weapons[i]->m_def->m_type) {
            case 2:
                return 2;
            case 3:
                return 3;
            }
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1017b110
int c_GAM_player::FindNearWoundedFriend(c_GAM_player **out)
{
    unsigned int count;
    c_GAM_player *list[20];
    count = 20;
    FindNear(list, &count, 1.8f, GAM_PI * 0.6f);
    for (unsigned int i = 0; i < count; i++) {
        if ((list[i]->m_2d0->IsWounded() || list[i]->m_2d0->m_health <= 0.0f)
            && list[i]->m_08 == m_08) {
            *out = list[i];
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1017b1c0
int c_GAM_player::FindNear_1017b1c0(c_GAM_player **out)
{
    unsigned int count;
    c_GAM_player *list[20];
    count = 20;
    FindNear(list, &count, 1.8f, GAM_PI * 0.6f);
    if (g_10777d28.m_00 == 1) {
        if (count) {
            *out = list[0];
            return 1;
        }
        return 0;
    }
    for (unsigned int i = 0; i < count; i++) {
        if (list[i]->m_678 && list[i]->Func_101b59d0() < 0.9f) {
            *out = list[i];
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1017b5a0
// Same logic; VC6 hoists the load of dt above the m_duration test.
void s_GAM_fade::Update(float dt)
{
    if (m_value == 0.0f && m_duration == 0.0f)
        return;
    if (m_duration > 0.0f) {
        m_time = m_time + dt;
        if (m_time >= m_duration) {
            m_duration = 0.0f;
            m_time = 0.0f;
            m_value = m_target;
            return;
        }
        float k = m_time / m_duration;
        m_value = (1.0f - k) * m_from + k * m_target;
        return;
    }
    if (m_value > 0.0f) {
        m_value -= (dt * m_decay);
        if (m_value < 0.0f)
            m_value = 0.0f;
    }
    else {
        m_value += (dt * m_decay);
        if (m_value > 0.0f)
            m_value = 0.0f;
    }
}

// FUNCTION: GAME 0x1017b670
void c_GAM_player::StartWobble(int a)
{
    if (-m_2d0->m_10 < m_2d0->m_health) {
        m_b94 = 0x21;
        m_b9c = 0.3f - GAM_SRAND() * 0.6f;
        if (m_b9c < 0.1f)
            m_b9c *= 3.0f;
        m_ba0 = m_b98;
        m_ba4 = 0.0f;
        m_bac = 2.0f;
        m_ba8 = (float)fabs(m_b98 - m_b9c) * 0.2f;
    }
}

// FUNCTION: GAME 0x1017b720
// Same logic; the original assigns the counters and output pointer to
// different registers.
void c_GAM_player::GetGroupMembers(c_GAM_player **out, unsigned int *count, int excludeSelf)
{
    int side = m_08;
    int group = m_0c;
    if (!g_106adef0.IsGroupValid(side, group)) {
        *count = 0;
        return;
    }
    unsigned int num = g_106adef0.m_sides[side].m_groups[group].m_numMembers;
    unsigned int n = 0;
    c_GAM_player **p = out;
    for (unsigned int i = 0; i < num; i++) {
        out[n] = g_106adef0.m_sides[side].m_groups[group].m_members[i];
        if (!excludeSelf || out[n] != this) {
            n++;
            p++;
            if (n == *count)
                return;
        }
    }
    *count = n;
    if (n > 0) {
        for (unsigned int k = n; k; k--) {
            for (unsigned int j = 0; j < n - 1; j++) {
                if (out[j]->m_10 > out[j + 1]->m_10) {
                    c_GAM_player *tmp = out[j];
                    out[j] = out[j + 1];
                    out[j + 1] = tmp;
                }
            }
        }
    }
}

// FUNCTION: GAME 0x1017bd00
void c_GAM_player::Set_830(int v)
{
    m_830 = v;
    m_838 = 0;
}

// STUB: GAME 0x1017bf10
// The original compares m_320 with the preloaded 0.0 result (fcomp st(1));
// VC6 folds that here.
float c_GAM_player::GetWeapon_a0()
{
    float r = 0.0f;
    if (m_320 != r && !(m_c8 & 0x20000) && m_curWeapon) {
        float k;
        if (m_curWeapon->m_def->m_130 > 0.01f)
            k = m_curWeapon->m_fc / m_curWeapon->m_def->m_130;
        else
            k = 1.0f;
        r = k * m_curWeapon->m_a0;
    }
    return r;
}

// STUB: GAME 0x1017bf80
// Same as GetWeapon_a0.
float c_GAM_player::GetWeapon_a4()
{
    float r = 0.0f;
    if (m_320 != r && !(m_c8 & 0x20000) && m_curWeapon) {
        float k;
        if (m_curWeapon->m_def->m_130 > 0.01f)
            k = m_curWeapon->m_fc / m_curWeapon->m_def->m_130;
        else
            k = 1.0f;
        r = k * m_curWeapon->m_a4;
    }
    return r;
}

// FUNCTION: GAME 0x1017d660
void c_GAM_player::Reset_1017d660()
{
    m_14 = 0;
    m_phaseTime = 0.0f;
    SphDO_Add();
    m_18->Func_101cf730();
}

// FUNCTION: GAME 0x1017d820
void c_GAM_player::ReleaseSneak(int keep)
{
    if (m_sneak) {
        if (!keep)
            m_f4 += GetSneakPitch();
        COM_SNEAK_Release(m_sneak);
        m_sneak = NULL;
    }
}

// FUNCTION: GAME 0x1017d890
float c_GAM_player::GetSneakPitch()
{
    c_Vector3 v;
    COM_SNEAK_GetLookVector(m_sneak, &v);
    return (float)-atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
}

// FUNCTION: GAME 0x1017d8d0
void c_GAM_player::SetMax_6e8(unsigned int id, float v)
{
    if (m_6e4 == id)
        m_6e8 = m_6e8 > v ? m_6e8 : v;
    else {
        m_6e4 = id;
        m_6e8 = v;
    }
}

// FUNCTION: GAME 0x1017d920
int c_GAM_player::Is_6e4_Valid()
{
    return m_6e4 > 0 && m_6e4 < 100;
}

// FUNCTION: GAME 0x1017dc40
void s_GAM_blink::Update(float dt)
{
    m_timer -= dt;
    switch (m_state) {
    case 0:
        m_lid = 0.0f;
        if (m_timer > 0.0f)
            return;
        m_state = 1;
        m_timer = 0.12f;
    case 1:
        if (m_timer > 0.0f) {
            m_lid = 1.0f - m_timer * (1.0f / 0.12f);
            return;
        }
        m_state = 2;
        m_timer = 0.18f;
    case 2:
        if (m_timer > 0.0f) {
            m_lid = m_timer * (1.0f / 0.18f);
            return;
        }
        m_lid = 0.0f;
        m_state = 0;
        m_timer = (GAM_FRAND() * 0.3f + 1.0f) * 4.0f;
    }
}

// FUNCTION: GAME 0x1017e6e0
void c_GAM_player::Burn(int count)
{
    do {
        int i = rand() % 6;
        int start = i;
        if (m_burn[i] > 0.0f) {
            do {
                i++;
                if (i == 6)
                    i = 0;
            } while (i != start && m_burn[i] > 0.0f);
        }
        if (m_burn[i] > 0.0f)
            return;
        m_burn[i] = GAM_SRAND() * 3.0f + 13.0f;
        ISKE_BURN_InitArea(m_iske, i, m_burn[i]);
        m_c8 |= 0x100;
    } while (--count);
}

// FUNCTION: GAME 0x1017eb50
void c_GAM_player::ClearAmmo()
{
    memset(m_ammo, 0, sizeof(m_ammo));
    for (int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i])
            memset(&m_weapons[i]->m_3c, 0, sizeof(m_weapons[i]->m_3c));
    }
}

// FUNCTION: GAME 0x1017eb90
void c_GAM_player::SetCollide(int on)
{
    if (on) {
        m_c8 &= ~0x2000;
        if (m_000 == 1)
            SphDO_Add();
    } else {
        m_c8 |= 0x2000;
        ReleaseSphDO();
    }
}

// FUNCTION: GAME 0x1017edb0
void s_GAM_eqp3pv::Set(void **objs)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (m_slots[i].m_obj)
            m_slots[i].m_release = 1;
    }
    m_50 = -1;
    for (unsigned int j = 0; j < 5; j++) {
        if (objs[j])
            SetSlot(j, objs[j]);
    }
}

// FUNCTION: GAME 0x1017f1d0
void s_GAM_1017f1d0::Set(c_Vector3 *v, float a)
{
    m_08 = *v;
    m_00 = m_04 = a;
}

// FUNCTION: GAME 0x1017f200
void s_GAM_1017f1d0::Set2(c_Vector3 *v, float a, int b)
{
    m_24 = *v;
    m_14 = m_18 = a;
    m_20 = b;
    m_1c = 0;
}

// FUNCTION: GAME 0x1017f240
int s_GAM_timedVec::Get(c_Vector3 *out)
{
    if (m_time <= 0.0f) {
        memset(out, 0, sizeof(*out));
        return 0;
    }
    *out = m_vec * (m_time / m_duration);
    return 1;
}

// FUNCTION: GAME 0x1017ea80
void c_GAM_player::Eqp3pv_Remove(unsigned int slot)
{
    if (slot >= 4) {
        COM_message("Eqp3pv_Remove() - slot_id (%d) out of range", slot);
        return;
    }
    if (m_eqp[slot].m_nod)
        ISKE_RemAttObjExt(m_iske, m_eqp[slot].m_nod, m_eqp[slot].m_eqp);
    if (m_eqp[slot].m_nod) {
        BES_ReleaseNOD(m_eqp[slot].m_nod);
        m_eqp[slot].m_nod = NULL;
    }
    if (m_eqp[slot].m_mem) {
        HeapFree(g_heap, 0, m_eqp[slot].m_mem);
        m_eqp[slot].m_mem = NULL;
    }
    if (m_eqp[slot].m_eqp) {
        EQP_Release(m_eqp[slot].m_eqp);
        m_eqp[slot].m_eqp = NULL;
    }
    m_eqp[slot].m_04 = 0;
}

// FUNCTION: GAME 0x1017f040
void s_GAM_1017f040::Release()
{
    if (m_mem) {
        HeapFree(g_heap, 0, m_mem);
        m_mem = NULL;
    }
    if (m_anim) {
        ISKE_Release_c_AnimData(m_anim);
        m_anim = NULL;
    }
    if (m_obj) {
        m_obj->Destroy(1);
        m_obj = NULL;
    }
    m_08 = 0;
}

// FUNCTION: GAME 0x1017f7e0
// Same code; the original holds type in eax and 0.1f in edx, VC6 swaps them.
void s_GAM_1017f7e0::Set(int type)
{
    s_GAM_animEntry *v;
    m_1c = 0.1f;
    m_type = type;
    m_20 = 0.1f;
    m_14 = 0;
    m_24 = 0;
    m_18 = 0;
    m_10 = 1.0f;
    switch (type) {
    case 1:
        m_id = 0x3ac;
        break;
    case 2:
        m_id = 0x3ad;
        m_24 = 1;
        m_20 = 0.0f;
        break;
    case 4:
        m_id = 0x3af;
        m_24 = 1;
        m_20 = 0.0f;
        break;
    case 3:
        m_id = 0x3ae;
        m_1c = 0.0f;
        m_20 = 0.2f;
        break;
    case 5:
        m_id = 0x3b0;
        m_1c = 0.0f;
        m_20 = 0.2f;
        break;
    case 6:
        m_id = 0x3bb;
        break;
    case 7:
        m_id = 0x3be;
        break;
    default:
        m_id = type;
        break;
    }
    v = g_plAnims[0][m_id];
    if (!v)
        m_type = 0;
    else
        Func_1017f8c0(0);
}

// FUNCTION: GAME 0x10180a70
int c_GAM_player::Func_10180a70(float *out)
{
    float vol = 1.0f;
    if (m_678) {
        *out = 6.51027f;
        return 1;
    }
    if (m_b2c >= 4.0f && m_04 == 1) {
        SNDS_PlaySound(0, 0x28dd, COM_SndCtrl_Create(&vol, 0x12, 0), 0x12, 0, 0x2002000, 0, 0);
        return 0;
    }
    m_b2c += 2.0f;
    if (m_b2c > 4.5f)
        SNDS_PlaySound(0, 0x28dc, COM_SndCtrl_Create(&vol, 0x12, 0), 0x12, 0, 0x2002000, 0, 0);
    *out = 6.51027f;
    m_cac = 0.001f;
    m_cb0 = m_d0;
    return 1;
}

// FUNCTION: GAME 0x10180b80
void c_GAM_player::CurWeapon_101c98c0()
{
    if (m_curWeapon)
        m_curWeapon->Func_101c98c0();
}

// FUNCTION: GAME 0x10180dc0
void c_GAM_player::ReleaseSpeech(int id)
{
    if (id == m_b74 || !id) {
        if (m_b78) {
            COM_MSHDEF_XReleaseSpeech(m_b78);
            m_b78 = NULL;
        }
        m_b74 = 0;
    }
}

// Corrupts a random field of the player; reached when the copy protection
// check fails.
// FUNCTION: GAME 0x10181340
void c_GAM_player::Sabotage()
{
    switch (rand() % 9) {
    case 1:
        m_10c = (s_GAM_PL_10c *)this;
        return;
    case 2:
        m_2d0 = NULL;
        return;
    case 3:
        m_sphdo = NULL;
        return;
    case 4:
        m_36c = (s_NOD *)this;
        return;
    case 5:
        m_iske = (c_ISKE *)m_36c;
        return;
    case 6:
        m_curWeapon = (c_GAM_weapon *)((unsigned long)m_curWeapon >> 2);
    case 7:
        m_678 = NULL;
        return;
    case 8:
        m_79c = this;
        return;
    case 0:
        m_c60 = (c_SPO_Walker *)m_iske;
    }
}

// FUNCTION: GAME 0x101812a0
void c_GAM_player::SetRadioEar(int off)
{
    int type;
    if (off) {
        type = 0;
    } else {
        switch (m_62c) {
        case 0x38c:
            type = 3;
            break;
        case 0x38d:
            type = 1;
            break;
        case 0x38e:
            type = 2;
            break;
        default:
            type = 0;
            break;
        }
    }
    if (type != m_b88) {
        if (m_b88)
            Eqp3pv_Remove(3);
        m_b88 = type;
        Func_100d9da0(0x3f, "G\\EQUIPMENT\\US\\bes\\EOP_e_radioear01.BES");
        switch (m_b88) {
        case 3:
            Eqp3pv_Add(3, 0x3f, "G\\EQUIPMENT\\US\\EOE_radioear_MP.eqp");
            break;
        case 1:
            Eqp3pv_Add(3, 0x3f, "G\\EQUIPMENT\\US\\EOE_radioear_MP.eqp");
            break;
        case 2:
            Eqp3pv_Add(3, 0x3f, "G\\EQUIPMENT\\US\\eqp\\CUP_defort\\ear_in_hand.eqp");
            break;
        }
    }
}

// FUNCTION: GAME 0x101813f0
void c_GAM_player::UpdateWalker(int teleport)
{
    c_Vector3 hips;
    if (!m_c60)
        return;
    if (!SKE_GetBoneEndLoc(m_iske->m_skelet, 0, &hips)) {
        COM_message("c_GAM_player::B_HIPS failed");
        return;
    }
    if (teleport) {
        SPO_WALKER_Teleport(m_c60, &hips, 1.0f);
    } else {
        hips -= m_c60->m_pos;
        SPO_WALKER_Move(m_c60, &hips);
    }
    SPO_UpdateNodSPOWalker(m_36c, m_c60);
    COM_EXCP_SetProc(0, 0x156d2b1c);
    ISKE_SetWalkerAttObjs(m_iske, m_c60);
}

// FUNCTION: GAME 0x10187c80
int c_GAM_player::GetSneakNormals(char *out)
{
    s_sphere sph;
    c_Vector3 p[3];
    if (m_sneak) {
    for (unsigned int i = 0; i < 3; i++) {
        COM_SNEAK_GetSphere(m_sneak, i, &sph);
        p[i] = sph.pos;
    }
    p[0].x -= p[1].x;
    p[0].y -= p[1].y;
    p[0].z -= p[1].z;
    p[2].x -= p[1].x;
    p[2].y -= p[1].y;
    p[2].z -= p[1].z;
    COM_NormalcVec3toChar3(&p[0], out);
    COM_NormalcVec3toChar3(&p[2], out + 3);
    COM_NormalcVec3toChar3(&m_4ac, out + 6);
    return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1018bba0
c_Vector3 c_GAM_player::GetViewPos(int a)
{
    if (m_14)
        return m_34;
    c_Vector3 p = m_d0;
    if (a)
        p += GetViewOffset(0, 0);
    else {
        float t = m_phaseTime;
        p += GetViewOffset(t, 1);
    }
    return p;
}

// FUNCTION: GAME 0x101814f0
c_Vector3 *c_GAM_player::Get_10c_48()
{
    return &m_10c->m_48;
}

// FUNCTION: GAME 0x10181500
c_Vector3 *c_GAM_player::Get_10c_28()
{
    return &m_10c->m_28;
}

// FUNCTION: GAME 0x101874f0
void *c_GAM_player::Get_85c()
{
    return m_85c;
}

// FUNCTION: GAME 0x10187500
int c_GAM_player::GetType()
{
    return m_000;
}

// FUNCTION: GAME 0x1018b9d0
c_Vector3 *c_GAM_player::GetPos()
{
    return &m_d0;
}

// FUNCTION: GAME 0x1018ba30
float c_GAM_player::Get_fc()
{
    return m_fc;
}

// FUNCTION: GAME 0x1018ba40
float c_GAM_player::Get_f4()
{
    return m_f4;
}

// FUNCTION: GAME 0x1018c880
float c_GAM_player::GetPhaseTime()
{
    return m_phaseTime;
}

// FUNCTION: GAME 0x1018c920
float c_GAM_player::Get_2ec()
{
    return m_2d4[1].pos.z;
}

// FUNCTION: GAME 0x1018d5e0
float c_GAM_player::Get_324()
{
    return m_324;
}

// FUNCTION: GAME 0x1018d5f0
float c_GAM_player::Get_320()
{
    return m_320;
}

// FUNCTION: GAME 0x1018df50
int c_GAM_player::Get_ac0()
{
    return m_ac0;
}

// FUNCTION: GAME 0x101722a0
void s_GAM_player_ladder::Save()
{
    unsigned long len;
    if (!m_04) {
        len = 0;
        GAM_SAV_Extend(&len, 4);
        return;
    }
    len = strlen(m_ladder->m_data->m_info->m_name) + 1;
    GAM_SAV_Extend(&len, 4);
    GAM_SAV_Extend(m_ladder->m_data->m_info->m_name, len);
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_08, 4);
    GAM_SAV_Extend(&m_0c, 4);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_18, 4);
    GAM_SAV_Extend(&m_1c, 4);
    GAM_SAV_Extend(&m_20, 4);
}

// FUNCTION: GAME 0x10172350
void s_GAM_player_ladder::Load(char *buf, unsigned long &pos)
{
    unsigned long len;
    GAM_SAV_Get(&len, buf, pos, 4);
    if (!len) {
        m_04 = 0;
        m_ladder = NULL;
        return;
    }
    m_ladder = COM_FindLadder(buf + pos);
    if (!m_ladder)
        COM_message("s_GAM_player_ladder::Load() failed - ladder [%s] not found", buf + pos);
    pos += len;
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(&m_0c, buf, pos, 4);
    GAM_SAV_Get(&m_10, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    GAM_SAV_Get(&m_18, buf, pos, 4);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    if (!m_ladder)
        m_04 = 0;
}

// FUNCTION: GAME 0x10172480
void c_GAM_player::SphDO_Add()
{
    if (!m_sphdo && (~m_c8 & 0x2000)) {
        s_COM_COL_sphdo_ex *p;
        m_sphdo = p = (s_COM_COL_sphdo_ex *)HeapAlloc(g_heap, 0, sizeof(s_COM_COL_sphdo_ex));
        p->m_04 = 0;
        p->m_08 = 0;
        p->m_0c = 0;
        m_sphdo->m_owner = this;
        m_sphdo->m_34 = 3;
        m_sphdo->m_38 = HeapAlloc(g_heap, 0, 3 * sizeof(s_sphere));
        m_sphdo->m_10 = 80.0f;
        memset(&m_sphdo->m_14, 0, sizeof(m_sphdo->m_14));
        for (unsigned int i = 0; i < 3; i++)
            Calculate_BSphere_spheres(GetBaseSpheres(i), 3, 0xb, &m_218[i]);
        Func_101725c0();
        COM_COL_SphDO_Add((s_COM_COL_sphdo *)m_sphdo);
    }
}

// FUNCTION: GAME 0x1018d290
void c_GAM_player::UpdateSpheres()
{
    unsigned int i;
    if (m_phaseTime < 1.0f) {
        for (i = 0; i < 3; i++)
            m_2d4[i] = *GetSphere(0, i);
    } else if (m_phaseTime > 1.0f) {
        for (i = 0; i < 3; i++)
            m_2d4[i] = *GetSphere(2, i);
    } else {
        for (i = 0; i < 3; i++)
            m_2d4[i] = *GetSphere(1, i);
    }
}

// STUB: GAME 0x1018dec0
// Same logic; VC6 here tail-merges the two blend expressions and loads t
// before m_84, the original keeps both copies.
float c_GAM_player::GetWeaponFactor()
{
    c_GAM_PL_18 *o;
    switch (m_14) {
    case 4:
        o = m_18;
        break;
    case 3:
        o = m_1c->m_a0;
        if (o)
            break;
    default:
        if (m_c8 & 0x20000)
            return 0.1f;
        if (!m_curWeapon)
            return 1.0f;
        return m_curWeapon->m_def->Blend84(g_curPlayer->m_320);
    }
    return o->m_a8->m_def->Blend84(g_curPlayer->m_324);
}

// Collision sphere with a (trivial) destructor; the static tables below
// register it with atexit.
struct s_GAM_PL_sphere {
    c_Vector3 pos;
    float radius;

    ~s_GAM_PL_sphere() {}
    void Set(float x, float y, float z, float r)
    {
        pos.x = x;
        pos.y = y;
        pos.z = z;
        radius = r;
    }
};

// FUNCTION: GAME 0x10187780
s_sphere *c_GAM_player::GetSphere(unsigned int set, unsigned int i)
{
    static s_GAM_PL_sphere spheres[3][3];
    if (set < 3) {
        switch (set) {
        case 0:
            switch (i) {
            case 0:
                spheres[0][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
                break;
            case 1:
                spheres[0][1].Set(0.0f, 0.0f, 0.93f, 0.32f);
                break;
            case 2:
                spheres[0][2].Set(0.0f, 0.0f, 1.5f, 0.3f);
                break;
            }
            break;
        case 1:
            switch (i) {
            case 0:
                spheres[1][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
                break;
            case 1:
                spheres[1][1].Set(0.0f, 0.0f, 0.33f, 0.01f);
                break;
            case 2:
                spheres[1][2].Set(0.0f, 0.0f, 0.6f, 0.32f);
                break;
            }
            break;
        case 2:
            switch (i) {
            case 0:
                spheres[2][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
                break;
            case 1:
                spheres[2][1].Set(0.0f, -0.65f, 0.4f, 0.2f);
                break;
            case 2:
                spheres[2][2].Set(0.0f, 0.55f, 0.33f, 0.25f);
                break;
            }
            break;
        }
        return (s_sphere *)&spheres[set][i];
    }
    return &m_1e8[i];
}

// FUNCTION: GAME 0x10187a30
s_sphere *c_GAM_player::GetBaseSpheres(unsigned int set)
{
    static s_GAM_PL_sphere spheres[3][3];
    if (set < 3) {
        switch (set) {
        case 0:
            spheres[0][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
            spheres[0][1].Set(0.0f, 0.0f, 0.93f, 0.32f);
            spheres[0][2].Set(0.0f, 0.0f, 1.5f, 0.3f);
            break;
        case 1:
            spheres[1][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
            spheres[1][1].Set(0.0f, 0.0f, 0.33f, 0.01f);
            spheres[1][2].Set(0.0f, 0.0f, 0.6f, 0.32f);
            break;
        case 2:
            spheres[2][0].Set(0.0f, 0.0f, 0.33f, 0.33f);
            spheres[2][1].Set(0.0f, -0.65f, 0.4f, 0.2f);
            spheres[2][2].Set(0.0f, 0.55f, 0.33f, 0.25f);
            break;
        }
        return (s_sphere *)spheres[set];
    }
    return m_1e8;
}

// FUNCTION: GAME 0x1018e2e0
void c_GAM_player::UpdateWeaponSwitch(float dt)
{
    switch (m_6c8) {
    case 2:
        m_6d0 -= dt;
        if (m_6d0 < 0.0f)
            m_6c8 = 0;
        break;
    case 1:
        m_6d0 -= dt;
        if (m_6d0 < 0.0f) {
            SelectWeapon(m_6cc);
            if (m_curWeapon) {
                if (this == g_curPlayer)
                    g_10803618.Func_101ac350(7, 0);
                m_6c8 = 2;
                m_6d0 = (m_curWeapon->m_def->m_19c->m_data->m_frames - 1) / m_curWeapon->m_def->m_19c->m_data->m_fps;
            } else {
                m_6c8 = 0;
            }
        }
        break;
    }
}

// FUNCTION: GAME 0x1018eb40
void GAM_PL_UpdateTransforms(int a)
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        if (!g_plList.m_players[i]->m_000)
            continue;
        int flags = 0;
        if (g_plList.m_players[i] == g_curPlayer && g_10778120.Func_10102d30() == 3 && g_10778120.m_0c
            && g_curPlayer->m_2d0->m_health > 0.0f)
            flags = 1;
        if (a)
            flags |= 2;
        g_plList.m_players[i]->Func_1018a2b0(flags);
        if (!a && (flags & 1) && g_curPlayer->m_curWeaponId == 0x1b)
            ISKE_SetTransformAttObjs(g_plList.m_players[i]->m_iske, 1);
    }
}

// FUNCTION: GAME 0x1018efb0
void GAM_PL_PutOnCannibalMasks()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *pl = g_plList.m_players[i];
        if (pl->m_08 == 1 && !(pl->m_cc & 0x400)) {
            pl->m_cc |= 0x400;
            if (pl->m_iske->m_numAttHeads < 8) {
                ISKE_FlyOff_AttHead(pl->m_iske);
                GAM_1016ee70(pl->m_iske,
                             rand() % 2 ? "G\\EQUIPMENT\\VC\\bes\\EOP_cannibalmask01.BES"
                                        : "G\\EQUIPMENT\\VC\\bes\\EOP_cannibalmask02.BES",
                             "G\\EQUIPMENT\\VC\\eqp\\EOP_cannibalmask.eqp", 1, 0, 0, 0);
            }
        }
    }
}

// FUNCTION: GAME 0x1018f7e0
void GAM_PL_ReleaseAllWeapons()
{
    for (unsigned int i = 0; i < g_plList.m_count; i++) {
        c_GAM_player *pl = g_plList.m_players[i];
        for (int j = 0; j < GAM_PL_WEAPONS; j++) {
            if (pl->m_weapons[j]) {
                pl->m_weapons[j]->Release();
                pl->m_weapons[j] = NULL;
            }
        }
        pl->m_curWeapon = NULL;
        pl->m_curWeaponId = 0;
    }
}

// FUNCTION: GAME 0x10180cc0
void c_GAM_player::LoadSpeech(int id)
{
    s_SNDS_SpeechInfo info;
    char path[256];
    if (m_b78) {
        COM_MSHDEF_XReleaseSpeech(m_b78);
        m_b78 = NULL;
    }
    m_b74 = 0;
    SNDS_GetSpeechInfo(id, &info);
    if (info.m_lang)
        sprintf(path, "ini\\xtl\\%c%d.xtl", (char)info.m_lang, id);
    else
        sprintf(path, "ini\\xtl\\%d.xtl", id);
    if (BF_FileExist(path)) {
        m_b78 = COM_MSHDEF_XLoadSpeech(g_1080d464, path);
        m_b74 = id;
        if (g_10778334 < 0.2f)
            m_b7c = g_10778334 * 3.0f;
        else
            m_b7c = 0.0f;
    }
}

static inline void GAM_FreeAnim(s_GAM_animEntry *&ref)
{
    s_GAM_animEntry *e = ref;
    if (e) {
        if (e->m_anim) {
            ISKE_Release_c_AnimData(e->m_anim);
            e->m_anim = NULL;
        }
        if (e->m_obj) {
            e->m_obj->Destroy(1);
            e->m_obj = NULL;
        }
        if (e)
            HeapFree(g_heap, 0, e);
        ref = NULL;
    }
}

static __forceinline void GAM_FreeAnimSlot(s_GAM_animEntry *&ref)
{
    if (ref) {
        s_GAM_animEntry *e = ref;
        if (e->m_anim) {
            ISKE_Release_c_AnimData(e->m_anim);
            e->m_anim = NULL;
        }
        if (e->m_obj) {
            e->m_obj->Destroy(1);
            e->m_obj = NULL;
        }
        if (e)
            HeapFree(g_heap, 0, e);
        ref = NULL;
    }
}

// FUNCTION: GAME 0x101912e0
void GAM_PL_ReleaseAnims()
{
    unsigned int i, j;
    for (i = 0; i < GAM_ANIM_SETS; i++) {
        for (j = 0; j < 1000; j++)
            GAM_FreeAnimSlot(g_plAnims[i][j]);
    }
    for (j = 1000; j < GAM_ANIM_IDS; j++) {
        s_GAM_animEntry *e = g_plAnims[0][j];
        if (e) {
            e->m_anim = NULL;
            e->m_obj = NULL;
            GAM_FreeAnimSlot(g_plAnims[0][j]);
        }
    }
}

// FUNCTION: GAME 0x101917f0
void s_GAM_eqpModels::Release()
{
    for (unsigned int i = 0; i < m_count; i++) {
        XBES_Remove_Scene(m_items[i]->m_nod);
        BES_ReleaseNOD(m_items[i]->m_nod);
        if (m_items[i]->m_xdata)
            COM_MSHDEF_XDataRelease(m_items[i]->m_xdata);
        if (m_items[i]) {
            HeapFree(g_heap, 0, m_items[i]);
            m_items[i] = NULL;
        }
    }
    m_count = 0;
}

// FUNCTION: GAME 0x10192120
void s_GAM_PL_stats::Free()
{
    for (unsigned int i = 0; i < m_numEntries; i++)
        m_entries[i].FreeLevels();
    if (m_entries) {
        HeapFree(g_heap, 0, m_entries);
        m_entries = NULL;
    }
    if (this)
        HeapFree(g_heap, 0, this);
}

// FUNCTION: GAME 0x10191670
void s_GAM_animSto::Load(char *name)
{
    char path[256];
    m_anim = SKE_LoadAnimData(name);
    strcpy(path, name);
    COM_TXT_CutFilenameExtension(path);
    strcat(path, ".sto");
    if (BF_FileExist(path)) {
        m_sto = (c_GAM_1017f040_obj *)HeapAlloc(g_heap, 0, sizeof(c_GAM_1017f040_obj));
        memset(m_sto, 0, sizeof(c_GAM_1017f040_obj));
        m_sto->Load(path);
        m_sto->Func_10085fc0();
    } else {
        m_sto = NULL;
    }
}

// FUNCTION: GAME 0x10192080
void s_GAM_PL_stats::Func_10192080(int a)
{
    switch (m_owner->m_04) {
    case 1:
    case 4:
        if (a) {
            m_maxHealth = m_10;
        } else {
            float d = m_maxHealth - m_health;
            m_maxHealth = (g_1020da7c == 2 ? g_healFactor[g_difficulty > 3 ? 3 : g_difficulty] : 0.75f) * d
                          + m_health;
        }
        break;
    default:
        m_maxHealth = m_10;
        break;
    }
    m_health = m_maxHealth;
    for (unsigned int i = 0; i < m_numEntries; i++) {
        m_entries[i].Reset();
    }
}

void SC_sgi(unsigned int id, int v);                // 0x101b8bc0
int SC_ggi(unsigned int id);                        // 0x101b8c00

// FUNCTION: GAME 0x101ae850
void c_GAM_player::SaveAmmo(unsigned int id, unsigned int last)
{
    SC_sgi(id, 12345);
    id++;
    for (int i = 0; i < GAM_PL_AMMO_TYPES; i++, id++) {
        if (id <= last)
            SC_sgi(id, m_ammo[i]);
    }
}

// FUNCTION: GAME 0x101ae8a0
void c_GAM_player::LoadAmmo(unsigned int id, unsigned int last)
{
    if (12345 == SC_ggi(id)) {
        id++;
        for (int i = 0; i < GAM_PL_AMMO_TYPES;) {
            if (id <= last)
                m_ammo[i] = SC_ggi(id);
            i++;
            id++;
        }
    }
}


struct s_GAM_hitQ5 {
    unsigned char _00[4];
    int m_04;
    unsigned char _08[0xc];
};

struct s_GAM_hitEnt {
    int m_id;
    unsigned long _04;
    float m_t;
    int m_10;
    unsigned long _14;
};

struct s_GAM_hitOwn {
    unsigned char _00[0xf4];
    s_GAM_hitQ5 *m_f4;
};

class c_GAM_hitList {
public:
    void Remove(unsigned int i);                    // 0x10168670
    void Touch(float t, int id);                    // 0x10168600
    void Reset();                                   // 0x101685c0

    s_GAM_hitOwn *m_00;
    s_GAM_hitEnt m_ents[20];        // +0x04
};

// FUNCTION: GAME 0x10168600
void c_GAM_hitList::Touch(float t, int id)
{
    if (g_10777d28.m_00 == 1 && m_00 && m_00->m_f4 && m_00->m_f4->m_04 != 3) {
        for (unsigned int i = 0; i < 20; i++) {
            s_GAM_hitEnt *e = &m_ents[i];
            if (m_ents[i].m_id == id) {
                m_ents[i].m_10 = 0;
                m_ents[i].m_t = t - 0.5f;
                if (m_ents[i].m_t <= 0.0f) {
                    Remove(i);
                    return;
                }
            }
        }
    }
}

// FUNCTION: GAME 0x101685c0
void c_GAM_hitList::Reset()
{
    if (g_10777d28.m_00 == 1 && m_00 && m_00->m_f4 && m_00->m_f4->m_04 != 3) {
        for (unsigned int i = 0; i < 20; i++) {
            if (m_ents[i].m_id) {
                m_ents[i].m_t = 2.0f;
                m_ents[i].m_10 = 0;
            }
        }
    }
}

class c_GAM_c5710 {
public:
    int Has(int id);                                // 0x101c5710
};

// FUNCTION: GAME 0x101ae8f0
int c_GAM_player::FindWeaponDef(int id)
{
    if (m_curWeapon && ((c_GAM_c5710 *)m_curWeapon->m_def)->Has(id))
        return m_curWeapon->m_def->m_00;
    for (unsigned int i = 0; i < GAM_PL_WEAPONS; i++) {
        if (m_weapons[i] && ((c_GAM_c5710 *)m_weapons[i]->m_def)->Has(id))
            return m_weapons[i]->m_def->m_00;
    }
    return 0;
}

class c_GNET_SpectatorCtrl {
public:
    int IsModeValid(unsigned int mode);             // 0x10148060

    unsigned char _00[0xc];
    unsigned int m_0c;
    unsigned char _10[8];
    unsigned int m_18;
    unsigned char _1c[8];
    unsigned int m_24;
};

// FUNCTION: GAME 0x10148060
int c_GNET_SpectatorCtrl::IsModeValid(unsigned int mode)
{
    switch (mode) {
    case 0:
        if (SC_ggi(0x1f3) == 7)
            break;
        return m_0c > 0;
    case 1:
        if (SC_ggi(0x1f3) == 7)
            break;
        return m_18 > 0;
    case 2:
        return m_24 > 0;
    case 3:
        return 1;
    default:
        COM_message("c_GNET_SpectatorCtrl::IsModeValid() failed");
        break;
    }
    return 0;
}

extern int g_1020da78[0x47];
void GAM_100cc2c0(int a, int id, int c, int d, int e, int f, int g, int h, int i, int j,
                  int k, int l, int m, int n); // 0x100cc2c0

#pragma pack(push, 1)
struct s_GAM_msgPick {
    unsigned char m_00;
    int m_01;
    int m_05;
    int m_09;
    int m_0d;
};
#pragma pack(pop)

// FUNCTION: GAME 0x101617d0
void GAM_MsgPickup(s_GAM_msgPick *m)
{
    if (m->m_09 && g_curPlayer && g_curPlayer->m_10c->m_00 == m->m_0d)
        g_curPlayer->Func_10178070(m->m_09);
    if (g_1020da78[0])
        return;
    int s = m->m_01;
    int f;
    if (s == -1) {
        s = 0x3b;
        f = 1;
    } else if (s == -2) {
        s = 0x32;
        f = 1;
    } else {
        f = 0;
    }
    if (GAM_100cd590(m->m_05))
        return;
    GAM_100cc2c0(s, m->m_05, 0, 0, 0, 0, 0, 0, 0, 0, f, 0, 0, 0);
}

static inline s_GAM_group *GAM_GroupOf(c_GAM_player *pl)
{
    unsigned int cnt = *(unsigned int *)((char *)&g_106adef0.m_sides[pl->m_08] - 4);
    s_GAM_group *gs = g_106adef0.m_sides[pl->m_08].m_groups;
    return (unsigned int)pl->m_0c >= cnt ? 0 : &gs[pl->m_0c];
}

// one side's entry in the team table; the entries are 0x1c bytes apart
struct s_GAM_sideTab {
    unsigned char _000[0x19c];
    unsigned int m_numGroups;       // +0x19c
    s_GAM_group *m_groups;          // +0x1a0

    __forceinline s_GAM_group *Get(unsigned int i)
    {
        if (i >= m_numGroups)
            return 0;
        return &m_groups[i];
    }
};

static __forceinline s_GAM_group *GAM_CurGroup()
{
    c_GAM_player *pl = g_curPlayer;
    if (!pl)
        return 0;
    s_GAM_sideTab *side = (s_GAM_sideTab *)((char *)&g_106adef0 + pl->m_08 * 0x1c);
    return side->Get(pl->m_0c);
}

// FUNCTION: GAME 0x100ce4c0
void GAM_GetCurGroupAI(c_GAM_player **out, unsigned int *count)
{
    s_GAM_group *g = GAM_CurGroup();
    if (!g) {
        *count = 0;
        return;
    }
    unsigned int n = 0;
    for (unsigned int i = 0; i < g->m_numMembers; i++) {
        c_GAM_player *p = g->m_members[i];
        if (p->m_678) {
            *out = p;
            n++;
            out++;
            if (n == *count)
                return;
        }
    }
    *count = n;
}
