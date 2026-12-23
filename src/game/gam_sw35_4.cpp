// Swarm 35, part 4: trigger of the held weapon: medkits, grenades, booby traps, claymores and firing.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "gam_weapdef.h"

class c_Vector3 {
public:
    float x, y, z;
};
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);

class c_weap;
struct s_GAM_PL_stats {
    int IsWounded();                                // 0x10191fd0
};
class c_GAM_player {
public:
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void USE_GiveAmmo(c_GAM_player *who);           // 0x1017ab70
    int FindNearWoundedFriend(c_GAM_player **out);  // 0x1017b110
    int FindNear_1017b1c0(c_GAM_player **out);      // 0x1017b1c0
    void SetMax_6e8(unsigned int id, float v);      // 0x1017d8d0
    void SetAction(int type, int net);              // 0x1017f6b0
    int AddAmmo(short type, short count);             // 0x10188310
    void RemoveAmmo(short type, short count);         // 0x10188360
    short GetAmmo(short type);                      // 0x101883a0
    float Get_fc();                                 // 0x1018ba30
    void ReleaseWeaponAfterTime(c_weap *w, float time); // 0x1018d430
    float Get_320();                                // 0x1018d5f0
    int Get_ac0();                                  // 0x1018df50
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    int GetNetId() { return *m_10c; }
    int _00[0x43];
    int *m_10c;
    int _110[0x70];
    s_GAM_PL_stats *m_2d0;
    int _2d4[0x49];
    int m_3f8, m_3fc, m_400;
    int _404[0x9d];
    int m_678;
    int _67c[4];
    float m_68c;
    int _690[7];
    int m_6ac;
    int _6b0;
    c_weap *m_6b4;
    int _6b8[4];
    int m_6c8;
    int _6cc[0x11b];
    float m_b38;
};
class c_GAM_sndQ {
public:
    float Play(int a, int *b);                      // 0x101ac350
};
struct s_GAM_trap {
    int m_0, m_4;
    int _08[4];
    c_Vector3 m_18;
};
struct s_GAM_mobj { int m_0, m_id; int _08[3]; int m_own; };

void GAM_10115f40(int v);                           // 0x10115f40
int GAM_PlaySound5(unsigned long id);               // 0x101263f0
int GAM_10165570(int to, int a, int b);             // 0x10165570
s_GAM_trap *GAM_Btrap_ValidPins(int own, int id, c_Vector3 *pos); // 0x101d0e80
void GAM_BTRAP_Update(int a, int id, int c, int own, c_Vector3 *pos, int send); // 0x101d1010
int GAM_GetBumpPos(c_GAM_player *p, c_Vector3 *out); // 0x101d3fe0
void GAM_Claymore_Update(int a, int id, int own, c_Vector3 *pos, float ang, int send); // 0x101d4170
void GAM_MineRemove(int id, int boom, int own, int req, int send); // 0x101d42c0

extern c_GAM_sndQ g_10803618;
extern c_GAM_player *g_1080d458;
extern int g_102198d8;              // next booby trap pin
extern int g_102198e0;              // next claymore
extern unsigned int g_1082ed64;
extern s_GAM_mobj *g_1082cab8[];
extern s_WEAP_ammoType g_1082f958[];

inline s_GAM_mobj *GAM_FindMobj(int own, int id)
{
    for (unsigned int i = 0; i < g_1082ed64; i++)
        if (g_1082cab8[i]->m_own == own && g_1082cab8[i]->m_id == id)
            return g_1082cab8[i];
    return 0;
}

class c_weap {
public:
    void ToggleBayonet();                           // 0x101c99a0
    void StartReload(int first);                    // 0x101c9c50
    void Shot();                                    // 0x101ca450
    void Trigger(int fire, int alt, int click, c_Vector3 *dir);
    short GetCurBatchMagazineId()
    {
        if (m_def->m_item)
            return 0;
        if (m_curBatch >= m_def->m_batchNum) {
            LG(2, "c_weap::GetCurBatchMagazineId error");
            return 0;
        }
        return m_def->m_batches[m_curBatch].m_magazine;
    }

    s_WEAP_def *m_def;
    c_GAM_player *m_own;
    int _08[7];
    float m_24;                     // ready for the next batch at 1
    int _28;
    unsigned int m_curBatch;        // +0x2c
    unsigned int m_selBatch;        // +0x30
    int m_fire;                     // +0x34
    int m_alt;
    short m_mag[2];                 // +0x3c
    float m_reloadLeft;             // +0x40
    int _44[2];
    float m_switchLeft;             // +0x4c
    c_Vector3 m_dir;                // +0x50
    int _5c[0x18];
    float m_bc;
    int m_state;                    // +0xc0
    float m_c4;
    int m_c8;
    int _cc[4];
    float m_dc;
    int _e0[3];
    float m_stabLeft;               // +0xec
    float m_bayonetLeft;            // +0xf0
    int _f4;
    int m_mine;                     // +0xf8
};

// FUNCTION: GAME 0x101ca890
void c_weap::Trigger(int fire, int alt, int click, c_Vector3 *dir)
{
    c_Vector3 q;
    c_Vector3 p;
    c_GAM_player *w;
    if (m_own && m_own->m_6c8) {
        alt = 0;
        fire = 0;
    }
    if (m_stabLeft > 0.0f || m_bayonetLeft > 0.0f) {
        alt = 0;
        fire = 0;
    }
    if (m_own && m_own->m_6ac && m_own->m_6b4 == this) {
        alt = 0;
        fire = 0;
    }
    if (m_dc > 0.0f) {
        alt = 0;
        fire = 0;
    }
    if (m_def->m_item) {
        if (m_own->m_68c == 0.0f && fire == 1) {
            switch (m_def->m_item) {
            case 1:
                // medkit
                if (m_own->FindNearWoundedFriend(&w)) {
                    m_own->USE_DoHeal(w, 1);
                    m_own->ReleaseWeaponAfterTime(this, 2.3f);
                    return;
                }
                if (m_own->m_2d0->IsWounded()) {
                    m_own->USE_DoHeal(m_own, 1);
                    m_own->ReleaseWeaponAfterTime(this, 1.0f);
                    return;
                }
                break;
            case 2:
                // medbag
                if (m_own->m_2d0->IsWounded())
                    m_own->USE_DoHeal(m_own, 2);
                else if (m_own->FindNearWoundedFriend(&w))
                    m_own->USE_DoHeal(w, 2);
                break;
            case 3:
                // ammobag
                if (m_own->FindNear_1017b1c0(&w))
                    m_own->USE_GiveAmmo(w);
                else
                    m_own->USE_GiveAmmo(m_own);
                break;
            case 7:
                // intel
                if (m_own->m_400)
                    m_own->SelectSlot(2, 0, 0);
                else if (m_own->m_3fc)
                    m_own->SelectSlot(1, 0, 0);
                else if (m_own->m_3f8)
                    m_own->SelectSlot(0, 0, 0);
                break;
            }
        }
        switch (m_def->m_item) {
        case 5:
            // grenades
        case 11:
            if (m_c4 == 0.0f && !m_state) {
                if (fire == 1) {
                    m_c4 = 0.01f;
                    if (m_own == g_1080d458)
                        g_10803618.Play(3, 0);
                    m_own->SetAction(1, 1);
                }
                return;
            }
            if (!fire && !click) {
                switch (m_state) {
                case 2:
                    m_state = 3;
                    break;
                case 0:
                    if (m_c4 != 0.0f)
                        m_state = 1;
                    break;
                }
            }
            else if (m_state == 1) {
                m_state = 2;
                if (fire) {
                    m_c8 = 1;
                    m_own->SetAction(2, 1);
                }
                else {
                    m_c8 = 2;
                    m_own->SetAction(4, 1);
                }
                if (m_own == g_1080d458)
                    g_10803618.Play(4, 0);
            }
            break;
        case 8:
            // booby trap
            if (fire == 1) {
                switch (m_state) {
                case 2:
                    if (GAM_GetBumpPos(m_own, &p)) {
                        s_GAM_trap *t = GAM_Btrap_ValidPins(m_own->GetNetId(), m_c8, &p);
                        if (t) {
                            q = t->m_18;
                            GAM_BTRAP_Update(t->m_0, t->m_4, 2, m_own->GetNetId(), &q, 1);
                            m_state = 3;
                            m_bc = 1.0f;
                            if (m_own == g_1080d458) {
                                m_own->m_b38 = 1.0f;
                                m_c8 = 1;
                                g_10803618.Play(5, 0);
                                SNDS_PlaySound(0, 0x28ab, COM_SndCtrl_Create(&q, 1, 0), 1, 0, 0x80002000, 0, 0);
                            }
                        }
                    }
                    break;
                case 0:
                    if (GAM_GetBumpPos(m_own, &q)) {
                        if (m_own == g_1080d458) {
                            m_own->m_b38 = 1.0f;
                            m_c8 = 1;
                            g_10803618.Play(4, 0);
                            SNDS_PlaySound(0, 0x28ab, COM_SndCtrl_Create(&q, 1, 0), 1, 0, 0x80002000, 0, 0);
                        }
                        m_c8 = g_102198d8;
                        GAM_BTRAP_Update(0, g_102198d8, 1, m_own->GetNetId(), &q, 1);
                        g_102198d8++;
                        m_bc = 1.0f;
                        m_state = 1;
                    }
                    else
                        COM_message("Cannot place pin_A");
                    break;
                }
            }
            else if (click) {
                if (m_def->m_item == 8) {
                    switch (m_state) {
                    case 2:
                        {
                            m_state = 0;
                            int own = m_own->GetNetId();
                            s_GAM_mobj *o = GAM_FindMobj(own, m_c8);
                            if (o && o->m_0) {
                                GAM_10165570(own, o->m_0, 0);
                            }
                            m_c8 = 0;
                            break;
                        }
                    }
                }
            }
            break;
        case 9:
            // lightstick
            if (m_bc == 0.0f && fire == 1 && m_own == g_1080d458) {
                g_10803618.Play(2, 0);
                m_own->RemoveAmmo(0x16, 1);
                m_bc = 1.0f;
                if (!m_own->GetAmmo(0x16))
                    m_dc = 1.0f;
            }
            break;
        case 12:
            // claymore
            if (fire == 1) {
                switch (m_state) {
                case 2:
                    if (m_mine) {
                        GAM_MineRemove(m_mine, 1, m_own->GetNetId(), 1, 1);
                        m_c8 = 1;
                        g_10803618.Play(5, 0);
                        m_mine = 0;
                        m_dc = 0.65f;
                    }
                    break;
                case 0:
                    if (GAM_GetBumpPos(m_own, &q)) {
                        if (m_own == g_1080d458) {
                            m_own->m_b38 = 1.0f;
                            m_c8 = 1;
                            g_10803618.Play(4, 0);
                            SNDS_PlaySound(0, 0x2820, COM_SndCtrl_Create(&q, 1, 0), 1, 0, 0x80002000, 0, 0);
                        }
                        m_c8 = g_102198e0;
                        m_mine = 0;
                        GAM_Claymore_Update(0, g_102198e0, m_own->GetNetId(), &q, m_own->Get_fc(), 1);
                        g_102198e0++;
                        m_state = 1;
                        m_bc = 1.0f;
                        ToggleBayonet();
                    }
                    else
                        COM_message("Cannot place mine");
                    break;
                }
            }
            break;
        }
        return;
    }
    if (m_reloadLeft > 0.0f || m_switchLeft > 0.0f)
        return;
    if (m_own) {
        if (m_own->Get_320() > 0.0f && m_own->Get_320() < 1.0f)
            return;
        if (m_own == g_1080d458 && g_1080d458->Get_ac0())
            fire = 0;
    }
    m_fire = fire & 3;
    m_alt = alt & 3;
    if (dir)
        m_dir = *dir;
    if (m_def->m_flags & 1) {
        if ((alt & 1) && m_def->m_batchNum > 1) {
            m_selBatch++;
            if (m_selBatch >= m_def->m_batchNum)
                m_selBatch = 0;
            GAM_10115f40(m_def->m_batches[m_selBatch].m_descId);
            if (m_own == g_1080d458 && g_1080d458->Get_ac0())
                m_switchLeft = 0.1f;
            else
                m_switchLeft = g_10803618.Play(8, 0);
        }
        if (m_24 < 1.0f)
            return;
        m_curBatch = m_selBatch;
        if (!(fire & 1)) {
            if (!(fire & 2))
                return;
            s_WEAP_batch *b = &m_def->m_batches[m_curBatch];
            unsigned int v = b->m_flags;
            if (!(v & WEAP_BF_CONTFIRE))
                return;
        }
        short id = GetCurBatchMagazineId();
        float k2 = m_def->m_batches[m_curBatch].m_ammos;
        short need = k2;
        if (m_own) {
            m_own->SetMax_6e8(0, GAM_Rnd1() * 4.0f + 8.0f);
            if (m_def->m_mag[id].m_size > 0) {
                if (m_mag[id] >= need) {
                    Shot();
                    m_mag[id] -= need;
                }
                else if (m_own->GetAmmo(m_def->m_mag[id].m_ammoType) > 0)
                    StartReload(1);
                else if (m_own->m_678)
                    m_own->AddAmmo(m_def->m_mag[id].m_ammoType, m_def->m_mag[id].m_size);
                else
                    GAM_PlaySound5(500);
                return;
            }
            if (m_own->GetAmmo(m_def->m_mag[id].m_ammoType) >= need) {
                Shot();
                m_own->RemoveAmmo(m_def->m_mag[id].m_ammoType, need);
                return;
            }
            if (g_1082f958[m_def->m_mag[id].m_ammoType].m_max)
                return;
        }
        Shot();
        return;
    }
    if (m_24 < 1.0f)
        return;
    if ((fire & 1) || ((fire & 2) && (m_def->m_batches[0].m_flags & WEAP_BF_CONTFIRE))) {
        m_curBatch = 0;
        m_24 = 0;
    }
    else if ((alt & 1) || ((alt & 2) && (m_def->m_batches[1].m_flags & WEAP_BF_CONTFIRE))) {
        m_24 = 0;
        m_curBatch = 1;
    }
}
