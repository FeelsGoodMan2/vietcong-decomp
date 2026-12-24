// Player death: leave vehicle seat, stop animations and sneaking, free collision, drop weapons.
#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_ske_skelet;
class c_ISKE { public: c_ske_skelet *m_skelet; };
struct s_COM_COL_sphdo;
struct s_COM_COL_sphdo_ex { int _00[14]; void *m_38; };

__declspec(dllimport) void ISKE_DTH_Init(c_ISKE *s, int a);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_SNEAK_Release(void *p);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *s);

extern HANDLE g_1077774c;
extern int g_10777d28;
extern class c_GAM_ply8 *g_1080d458;
void GAM_1014b640(int id, char *buf, int len, int rel, float d); // 0x1014b640

struct s_GAM_side { int _00[7]; };
extern s_GAM_side g_106ae080[];
class c_GAM_PLAY_occ { public: void RemOccHD(unsigned short v); }; // 0x100c6f80
class c_GAM_ply60 { public: void DropAll(); };      // 0x10188440
class c_GAM_misEnd { public: void Die(class c_GAM_player *p); }; // 0x101366e0

class c_GAM_anim {
public:
    void Release();                                 // 0x101b04c0
    int m_0;
    int _04[7];
};
struct s_GAM_aePl;
class c_GAM_animEnd { public: void AnimEnd(s_GAM_aePl *pl); }; // 0x101b03b0

struct s_GAM_PL_10c {
    int m_0;
    int _04[0xbf3];
    DWORD m_2fd0;
    int m_2fd4;
    DWORD m_2fd8;
};
struct s_GAM_b08 {
    int _00[0x25];
    c_Vector3 m_94;                 // +0x94
    int _a0[8];
    float m_c0;                     // +0xc0
};
struct s_GAM_netO { char _00[0xc8]; short m_c8; };
struct s_GAM_hp { int _00[2]; float m_8; int _0c; float m_10; };
struct s_GAM_occRef { int m_0, m_4; };
class c_GAM_ply8 { public: int _00[2]; int m_8, m_c; };
class c_GAM_aiS {
public:
    void UpdateOcc();                               // 0x101a4040
    c_GAM_ply8 *m_0;
    int _004[0x9a];
    s_GAM_occRef *m_26c;            // +0x26c
    int _270[0x2c6];
    int m_d88;                      // +0xd88
    int _d8c[0x24];
    int m_e1c;                      // +0xe1c
    int _e20[3];
    int m_e2c;                      // +0xe2c
    int _e30[10];
    int m_e58;                      // +0xe58
};
struct s_GAM_slot { int m_0; int m_4; int _08[2]; };

#pragma pack(push, 1)
struct s_GAM_msg7a { char id; short who; };
#pragma pack(pop)

class c_GAM_player {
public:
    void Die();                                     // 0x10188a10
    int Func_1017fad0(int a);                       // 0x1017fad0
    void Reset_1017d660();                          // 0x1017d660
    float GetSneakPitch();                          // 0x1017d890
    void UpdateWeapons();                           // 0x101883e0
    void Set_dc(float x, float y, float z);         // 0x1018b9e0
    void ResetPhase(float t);                       // 0x1018c800
    void EndAnim()
    {
        if (this) {
            for (unsigned int i = 0; i < 2; i++)
                if (m_4c0[i].m_0) {
                    ((c_GAM_animEnd *)&m_4c0[i])->AnimEnd((s_GAM_aePl *)this);
                    break;
                }
        }
    }
    void EndSph()
    {
        if (m_304) {
            COM_COL_SphDO_Remove((s_COM_COL_sphdo *)m_304);
            if (m_304->m_38)
                HeapFree(g_1077774c, 0, m_304->m_38);
            if (m_304) {
                HeapFree(g_1077774c, 0, m_304);
                m_304 = 0;
            }
        }
    }

    int m_0;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;                       // +0x14
    s_GAM_netO *m_18;               // +0x18
    int _1c[0x11];
    int m_60;                       // +0x60
    int _64[0x19];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[6];
    float m_f4;                     // +0xf4
    int m_f8;
    float m_fc, m_100, m_104;       // +0xfc
    int _108;
    s_GAM_PL_10c *m_10c;            // +0x10c
    int _110[0x70];
    s_GAM_hp *m_2d0;               // +0x2d0
    int _2d4[0xc];
    s_COM_COL_sphdo_ex *m_304;      // +0x304
    void *m_308;                    // +0x308
    int _30c[7];
    float m_328;                    // +0x328
    int _32c[0x13];
    c_ISKE *m_378;                  // +0x378
    int _37c[0x35];
    int m_450;                      // +0x450
    int _454[0x1b];
    c_GAM_anim m_4c0[2];            // +0x4c0
    int m_500;                      // +0x500
    int _504[0x4d];
    int m_638;                      // +0x638
    int _63c[0xf];
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0x16];
    int m_6d4;                      // +0x6d4
    int _6d8[0x64];
    int m_868;                      // +0x868
    int _86c[0x6c];
    s_GAM_slot m_a1c[5];            // +0xa1c
    int _a6c[4];
    int m_a7c;                      // +0xa7c
    int _a80[0x20];
    int m_b00;                      // +0xb00
    int m_b04;
    s_GAM_b08 *m_b08;               // +0xb08
    int m_b0c;                      // +0xb0c
    int _b10[5];
    float m_b24;                    // +0xb24
    int _b28[0x17];
    int m_b84;                      // +0xb84
};

// STUB: GAME 0x10188a10 register choice and store scheduling around timeGetTime
void c_GAM_player::Die()
{
    m_10c->m_2fd8 = timeGetTime();
    if (m_14 == 4) {
        m_c8 &= ~0x400;
        s_GAM_msg7a msg;
        msg.id = 0x7a;
        msg.who = m_18->m_c8;
        GAM_1014b640(m_10c->m_0, (char *)&msg, 3, 1, 0);
        Reset_1017d660();
    }
    if (m_b0c && !m_b00) {
        float a = m_b08->m_c0;
        if (Func_1017fad0(0)) {
            m_b00 = 1;
            int r = rand() % 5;
            m_104 = m_100 = m_fc = a + 3.14159274f;
            m_b04 = r * 2 + 0x366;
            m_638 = 7;
        } else {
            m_d0 = m_b08->m_94;
            if (m_678)
                m_678->m_e58 = 0;
            float h = m_b08->m_c0 + m_b24;
            m_c8 &= ~0x400;
            m_b08 = 0;
            h += 3.14159274f;
            m_b0c = 0;
            m_104 = m_100 = m_fc = h;
            m_638 = 2;
            ISKE_DTH_Init(m_378, 1);
            m_10c->m_2fd0 = timeGetTime();
            m_10c->m_2fd4 = 3;
        }
    }
    int ph;
    if (m_328 == 0.0f)
        ph = 0;
    else if (m_328 <= 1.0f)
        ph = 1;
    else
        ph = 2;
    m_a7c = ph;
    if (m_678)
        m_678->m_d88 = 0;
    for (unsigned int i = 0; i < 5; i++)
        if (i != 4 && m_a1c[i].m_0)
            m_a1c[i].m_4 = 1;
    m_a1c[4]._08[1] = -1;
    m_868 = 0;
    m_b84 = 0;
    EndAnim();
    for (int k = 0; k < 2; k++)
        m_4c0[k].Release();
    m_60 = 0;
    if (m_678 && m_678->m_e1c == 2 && m_678->m_e2c) {
        c_Vector3 v;
        if (!SKE_GetBoneEndLoc(m_378->m_skelet, 1, &v))
            COM_message("c_GAM_player::SetDeathFrom_FJ() failed");
        m_d0 = v;
        m_678->m_e1c = 0;
        m_500 = 0;
        ResetPhase(1.0f);
        Set_dc(0, 0, 0);
    }
    m_0 = 2;
    if (m_308) {
        m_f4 = GetSneakPitch() + m_f4;
        COM_SNEAK_Release(m_308);
        m_308 = 0;
    }
    if (!m_b00)
        EndSph();
    if (m_678) {
        m_678->UpdateOcc();
        if (m_678->m_26c) {
            m_678->m_26c->m_4 = 0;
            m_678->m_26c = 0;
        }
    } else if (m_6d4 != -1) {
        ((c_GAM_PLAY_occ *)&g_106ae080[m_8])->RemOccHD((unsigned short)m_6d4);
        m_6d4 = -1;
    }
    if (!(-m_2d0->m_10 < m_2d0->m_8)) {
        if (!g_10777d28 && m_678 && g_1080d458 && g_1080d458->m_8 == m_678->m_0->m_8
            && g_1080d458->m_c == m_678->m_0->m_c)
            ((c_GAM_misEnd *)&g_10777d28)->Die(this);
        UpdateWeapons();
        if (!m_450 && (m_4 == 1 || m_4 == 3)) {
            ((c_GAM_ply60 *)this)->DropAll();
            m_450 = 1;
        }
    }
}
