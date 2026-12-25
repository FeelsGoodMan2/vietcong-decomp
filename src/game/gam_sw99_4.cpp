// Swarm worker 99: the server refills the ammunition of a player (reload at a supply point).
#include <stdio.h>

struct s_GAM_state { int m_0; int m_4; };
struct s_GAM_wdef99 {
    int _00[0x1d];
    int m_74;                                       // kind
    int _78[0xc];
    short m_a8, m_aa;                               // extra ammo, ammo class
};
struct s_GAM_mpPl {
    int m_id;
    int _04[3];
    int m_10;
    int m_14;                                       // team
    int _18[4];
    char m_name[0xcc];                              // +0x28
    s_GAM_state *m_f4;
    int _f8[0xb9c];
    unsigned int m_2f68;                            // +0x2f68 loadout
};
class c_GAM_loadout99 {
public:
    int GetWeapA(int i);                            // 0x1014aec0
    int _00[0x3d];
};
struct s_GAM_ammoMax { short m_0, m_2; };

extern int g_10777d28;
extern c_GAM_loadout99 g_1079a410[];
extern s_GAM_ammoMax g_1082f95a[];
extern s_GAM_wdef99 *g_10830024[];

class c_GAM_srvInv {
public:
    void DoReload(int slot, int b);                 // 0x10168190
    void Func_101690b0(int a, int b);               // 0x101690b0

    __forceinline bool Allowed(int i)
    {
        if (g_10777d28 == 1 && m_0->m_10 != 2) {
            if (m_0->m_2f68 >= 0x28)
                return 0;
            return g_1079a410[m_0->m_2f68].GetWeapA(i) != 0;
        }
        return 1;
    }

    s_GAM_mpPl *m_0;
    struct { int m_id; int m_4; float m_8; float m_c; int m_10; } m_slots[20];
    short m_194[0x20];                              // +0x194 ammo per class
};

// STUB: GAME 0x10168190 frame 4 bytes smaller, inline test differs
void c_GAM_srvInv::DoReload(int slot, int b)
{
    char buf[0x100];
    if (g_10777d28 == 1 && m_0 && m_0->m_f4 && m_0->m_f4->m_4 != 3) {
        if (slot) {
            if (m_0->m_14 == 0) {
                if (!m_slots[4].m_id && Allowed(4) && m_0->m_10 != 2)
                    Func_101690b0(4, 0x3b);
            } else {
                if (!m_slots[5].m_id && Allowed(5) && m_0->m_10 != 2)
                    Func_101690b0(5, 0x32);
            }
        }
        for (int i = 0; i < 20; i++) {
            if (m_slots[i].m_id) {
                s_GAM_wdef99 *d = g_10830024[m_slots[i].m_id];
                switch (d->m_74) {
                case 5:
                    if (slot && Allowed(4)) {
                        sprintf(buf, "%s [%d] US ammo set at %d", m_0->m_name, m_0->m_id, g_1082f95a[19].m_0);
                        m_194[19] = g_1082f95a[19].m_0;
                    }
                    break;
                case 11:
                    if (slot && Allowed(5)) {
                        sprintf(buf, "%s [%d] VC ammo set at %d", m_0->m_name, m_0->m_id, g_1082f95a[23].m_0);
                        m_194[23] = g_1082f95a[23].m_0;
                    }
                    break;
                case 8:
                    if (slot && b)
                        m_194[20] = g_1082f95a[20].m_0;
                    break;
                case 9:
                    if (slot)
                        m_194[22] = g_1082f95a[22].m_0;
                    break;
                default:
                    if (d->m_aa)
                        m_194[d->m_aa] = g_1082f95a[d->m_aa].m_0 + d->m_a8;
                    break;
                }
            }
        }
    }
}
