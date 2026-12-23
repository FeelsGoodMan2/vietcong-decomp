// Swarm 35, part 2: held weapon: bayonet on / off, start of reloading, sound of a fast firing gun.
#include <windows.h>
#include <string.h>
#include "gam_weapdef.h"

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);

class c_weap;
class c_GAM_aimSt {
public:
    float GetDelay(c_weap *w);                      // 0x101aa100
    int _00[0x330];
    float m_cc0;
};
class c_GAM_player {
public:
    void AddAnim(s_GAM_anim *anim);                 // 0x10172ca0
    short GetAmmo(short type);                      // 0x101883a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Get_328State();                             // 0x1018c890
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    void SetAb8(float f) { m_ab8 = f; }
    int _00[0x43];
    int *m_10c;
    int _110[0x7e];
    int m_308;
    int _30c[0xdb];
    c_GAM_aimSt *m_678;
    int _67c[0x13];
    int m_6c8;
    int _6cc[0xe9];
    float m_a70;
    int _a74[0x11];
    float m_ab8;
};
class c_GAM_sndQ {
public:
    float Play(int a, int *b);                      // 0x101ac350
};
struct s_GAM_camState {
    unsigned int Get04();                           // 0x10102d30
};
struct s_GAM_mpPl { int _00[0x3d]; c_GAM_player *m_f4; };
struct s_GAM_wpObj { int _00[0x29]; int m_a4; };
s_GAM_mpPl *GAM_MP_FindPlayer(int id);              // 0x1014b590
int GAM_101655e0(int to, float f, int c);           // 0x101655e0
void GAM_AiSay(c_GAM_player *p, int what, int a, int b, int c); // 0x101c1fa0
int GAM_100c4490(c_Vector3 *p);                     // 0x100c4490

extern c_GAM_sndQ g_10803618;
extern c_GAM_player *g_1080d458;
extern s_GAM_camState g_10778120;
extern float g_10208990;
extern c_Vector3 g_10800a38;

class c_weap {
public:
    void Scr3pv_SetBayonet(c_GAM_player *who);      // 0x101c66d0
    void Scr3pv_Reload(c_GAM_player *who);          // 0x101c67d0
    void Reload(unsigned int n);                    // 0x101c9920
    void ToggleBayonet();
    void StartReload(int first);
    void MountedGunSound();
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
    void AnimBayonet()
    {
        int on = m_bayonet;
        int i;
        switch (m_own->Get_328State()) {
        case 0:
            i = 10;
            break;
        case 1:
            i = 12;
            break;
        case 2:
            i = 14;
            break;
        default:
            return;
        }
        if (!on)
            i++;
        if (m_def->m_anim3pv[i])
            m_own->AddAnim(m_def->m_anim3pv[i]);
    }

    s_WEAP_def *m_def;
    c_GAM_player *m_own;
    s_GAM_wpObj *m_8;               // mounted weapon
    int _0c[6];
    float m_24;                     // ready for the next batch at 1
    int _28;
    unsigned int m_curBatch;        // +0x2c
    int _30[3];
    short m_mag[2];                 // +0x3c
    float m_reloadLeft;             // +0x40
    int m_44;
    float m_hearLeft;               // +0x48, time to the reload signal
    int _4c[0x26];
    int m_bayonet;                  // +0xe4
    int _e8;
    float m_stabLeft;               // +0xec
    float m_bayonetLeft;            // +0xf0
    float m_f4;
};

// FUNCTION: GAME 0x101c99a0
void c_weap::ToggleBayonet()
{
    if (m_def->m_item == 12) {
        m_bayonet = !m_bayonet;
        Scr3pv_SetBayonet(m_own);
        AnimBayonet();
        return;
    }
    if (!m_def->m_bayonet || m_reloadLeft > 0.0f || m_24 < 1.0f || m_stabLeft > 0.0f || m_bayonetLeft > 0.0f)
        return;
    m_bayonet = !m_bayonet;
    if (m_bayonet) {
        m_bayonetLeft = m_def->m_bayonet->m_setTime;
        if (m_own == g_1080d458)
            g_10803618.Play(13, 0);
    } else {
        m_bayonetLeft = m_def->m_bayonet->m_removeTime;
        if (m_own == g_1080d458)
            g_10803618.Play(14, 0);
    }
    AnimBayonet();
    if (m_bayonet)
        m_f4 = m_def->m_bayonet->m_showTime;
    else
        m_f4 = m_def->m_bayonet->m_hideTime;
    if (m_own->m_308)
        m_own->SetAb8(m_bayonetLeft);
}

// FUNCTION: GAME 0x101c9c50
void c_weap::StartReload(int first)
{
    if (m_def->m_item || !m_def->m_batches || m_reloadLeft > 0.0f || m_bayonetLeft > 0.0f || m_stabLeft > 0.0f)
        return;
    if (m_own && (m_own->m_6c8 || m_own->Is_2d0_08_NotPositive()))
        return;
    if (first && m_24 < 1.0f)
        return;
    int id = m_def->m_batches[m_curBatch].m_magazine;
    float t;
    int snd;
    if (m_8) {
        m_mag[id] = m_def->m_mag[id].m_size;
        return;
    }
    if (first && m_def->m_noReloadInMiddle && m_mag[id] > 0)
        return;
    if (!m_own->GetAmmo(m_def->m_mag[id].m_ammoType))
        return;
    if (m_mag[id] >= m_def->m_mag[id].m_size)
        return;
    if (first) {
        t = 0;
        snd = 0;
        if (m_own) {
            if (m_own == g_1080d458)
                t = g_10803618.Play(3, &snd);
            else
                GAM_AiSay(m_own, 14, 0, 0, 0);
            if (snd)
                GAM_101655e0(*m_own->m_10c, t, m_def->m_id);
            else
                GAM_101655e0(*m_own->m_10c, m_def->m_mag[id].m_reloadTime, m_def->m_id);
            if (m_def->m_anim3pv[m_own->Get_328State()])
                m_own->AddAnim(m_def->m_anim3pv[m_own->Get_328State()]);
            if (g_1080d458 != m_own || g_10778120.Get04() != 3)
                Scr3pv_Reload(m_own);
        }
        if (snd)
            m_reloadLeft = t;
        else
            m_reloadLeft = m_def->m_mag[id].m_reloadTime;
        m_44 = 0;
        if (m_def->m_reloadHearDist > 0.0f)
            m_hearLeft = m_def->m_reloadHearTime;
    } else
        Reload(0);
}

inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_DistSq(const c_Vector3 &a, const c_Vector3 &b) { return V_LenSq(a.x - b.x, a.y - b.y, a.z - b.z); }

// STUB: GAME 0x101ca450 order of the squares in the distance test
void c_weap::MountedGunSound()
{
    c_GAM_player *p = m_own;
    m_24 = 0;
    if (p) {
        if (p->m_308)
            p->m_a70 = 0.5f;
    } else {
        if (!m_8->m_a4)
            return;
        s_GAM_mpPl *mp = GAM_MP_FindPlayer(m_8->m_a4);
        if (!mp)
            return;
        p = mp->m_f4;
        if (!p)
            return;
    }
    GAM_100c4490(p->GetPos());
    if (!p->m_678)
        return;
    s_WEAP_batch *b = &m_def->m_batches[m_curBatch];
    int snd = b->m_snd;
    if (!snd)
        return;
    c_Vector3 *pos = p->GetPos();
    float r = g_10208990 * 10.0f + 5.0f;
    if (V_DistSq(*pos, g_10800a38) < r * r)
        return;
    if (p->m_678->m_cc0 > 0.0f)
        return;
    float d = p->m_678->GetDelay(this);
    if (d <= 0.0f)
        return;
    b = &m_def->m_batches[m_curBatch];
    float rate = b->m_perSec;
    float n = rate * d;
    if (n > 15.0f)
        n = 15.0f;
    short id = GetCurBatchMagazineId();
    float left;
    if (m_def->m_mag[id].m_size > 0)
        left = m_mag[id];
    else
        left = p->GetAmmo(m_def->m_mag[id].m_ammoType);
    if (n > left)
        n = left;
    p->m_678->m_cc0 = n / rate;
    SNDS_PlaySound(0, snd, COM_SndCtrl_Create(p->GetPos(), 1, 0), 1, (unsigned long)this, 0x80000d00, 0, (int)n);
}
