// Swarm worker 86: pick up an item.
#include <windows.h>
#include <stdlib.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

struct s_GAM_wpDef86 {
    char _00[0x74];
    int m_74;                                       // +0x74
    char _78[0x94 - 0x78];
    char m_94[20];                                  // +0x94
    char _a8[0x144 - 0xa8];
    int m_144;                                      // +0x144
    int m_148[2];                                   // +0x148
};
struct s_GAM_wdef86 {
    int m_0;
    char _04[0x80];
    float m_84;                                     // +0x84
};
class c_GAM_weapon {
public:
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0

    s_GAM_wdef86 *m_0;
    int _04[10];
    int m_2c;                                       // +0x2c
    int m_30;                                       // +0x30
    int _34[(0xc0 - 0x34) / 4];
    int m_c0;                                       // +0xc0
    int m_c4;                                       // +0xc4
    int _c8[(0xf8 - 0xc8) / 4];
    int m_f8;                                       // +0xf8
};
struct s_GAM_rec2c { unsigned int m_0; int _04[6]; int m_1c; int m_20; int _24[2]; };
class c_GAM_pickup {
public:
    s_GAM_rec2c *Get();                             // 0x100cb9e0

    int _00[2];
    int m_8;
    int _0c[8];
    unsigned int m_2c;
    unsigned char *m_30;
};
struct s_GAM_ammoMax { short m_max; short _02; };
struct s_GAM_spkRef;
extern s_GAM_wpDef86 *g_10830024[0xa0];
extern char g_108302a4[];
extern s_GAM_ammoMax g_1082f95a[];

class c_GAM_player;
extern c_GAM_player *g_1080d458;
c_GAM_pickup *GAM_GlowFind(int id);                 // 0x100cd590
c_GAM_weapon *GAM_101c6940(c_GAM_player *p, int id, int c); // 0x101c6940
void SC_P_Speech2(s_GAM_spkRef *pl, unsigned long id, float *time); // 0x101ba6c0
void GAM_1011ed30();                                // 0x1011ed30

class c_GAM_player {
public:
    void PICK_Do(int id);
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    __forceinline void Remove(c_GAM_weapon *w)
    {
        for (unsigned int k = 0; k < 20; k++) {
            if (m_3f8[k] == w) {
                if (m_448 == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_448 = 0;
                    m_44c = 0;
                }
                if (m_3f8[k]) {
                    m_3f8[k]->Release();
                    m_3f8[k] = 0;
                }
                m_3a8[k] = 0;
                break;
            }
        }
    }
    __forceinline void Fix(c_GAM_weapon *w)
    {
        if (w) {
            s_GAM_wdef86 *d = w->m_0;
            if (d->m_84 < 1.0f)
                d->m_84 = 2.0f;
        }
    }

    int m_0;
    int m_4;
    int _008[(0x10c - 8) / 4];
    s_GAM_spkRef *m_10c;                            // +0x10c
    int _110[(0x3a8 - 0x110) / 4];
    int m_3a8[20];                                  // +0x3a8
    c_GAM_weapon *m_3f8[20];                        // +0x3f8
    c_GAM_weapon *m_448;                            // +0x448
    int m_44c;
    int _450;
    unsigned short m_454[54];                       // +0x454
    int _4c0[(0x6c0 - 0x4c0) / 4];
    int m_6c0;                                      // +0x6c0
};

// STUB: GAME 0x101782f0 frame 4 bytes smaller, tail merging differs (emutest OK)
void c_GAM_player::PICK_Do(int id)
{
    m_6c0 = 0;
    COM_EXCP_SetProc(0, 0x132271);
    c_GAM_pickup *p = GAM_GlowFind(id);
    COM_EXCP_SetProc(0, 0x132272);
    if (p) {
        COM_EXCP_SetProc(0, 0x132273);
        COM_EXCP_SetProc(1, p->m_8);
        COM_EXCP_SetProc(0, 0x132274);
        if (p->Get()->m_0 >= 0xa0)
            return;
        s_GAM_wpDef86 *w = g_10830024[p->Get()->m_0];
        if (!w)
            return;
        COM_EXCP_SetProc(0, 0x132275);
        SNDS_PlaySound(0, 0x2af3, COM_SndCtrl_Create(0, 0xe, 0), 0xe, 0, 0xc0002000, 0, 0);
        COM_EXCP_SetProc(0, 0x132276);
        if (m_4 == 1) {
            unsigned int idx = p->Get()->m_0;
            COM_EXCP_SetProc(0, 0x132277);
            if (idx < 0xa0) {
                s_GAM_wpDef86 *w2 = g_10830024[idx];
                if (w2) {
                    int spk;
                    if (g_108302a4[idx])
                        spk = w2->m_148[rand() % 2];
                    else {
                        g_108302a4[idx] = 1;
                        spk = w2->m_144;
                    }
                    COM_EXCP_SetProc(0, 0x132278);
                    if (spk) {
                        float t = 1.6f;
                        SC_P_Speech2(g_1080d458->m_10c, spk, &t);
                    }
                }
            }
        }
        COM_EXCP_SetProc(0, 0x132279);
        switch (w->m_74) {
        default: {
            COM_EXCP_SetProc(0, 0xbf58a6);
            if (!p->Get()->m_1c) {
                COM_EXCP_SetProc(0, 0x13227a);
                unsigned int slot;
                if (w->m_74 == 7) {
                    for (slot = 10; slot < 20; slot++)
                        if (!m_3f8[slot])
                            break;
                } else {
                    for (slot = 0; slot < 20; slot++)
                        if (w->m_94[slot] && !m_3f8[slot])
                            break;
                }
                COM_EXCP_SetProc(0, 0xbf58a7);
                COM_EXCP_SetProc(0, 0x13227b);
                if (slot >= 20) {
                    COM_message("c_GAM_player::PICK_Do() error 001");
                    break;
                }
                COM_EXCP_SetProc(0, 0xbf58cf);
                if (this == g_1080d458)
                    GAM_1011ed30();
                COM_EXCP_SetProc(0, 0xbf58d0);
                COM_EXCP_SetProc(1, (unsigned long)p->m_30);
                COM_EXCP_SetProc(2, p->m_2c);
                COM_EXCP_SetProc(3, p->m_8);
                unsigned short ammo[2];
                if (p->m_30 && p->m_2c >= 2) {
                    ammo[0] = p->m_30[0];
                    ammo[1] = p->m_30[1];
                } else
                    *(int *)ammo = 0;
                COM_EXCP_SetProc(0, 0x13227c);
                int idn = p->Get()->m_0;
                c_GAM_weapon *old = m_3f8[slot];
                if (old)
                    Remove(old);
                m_3a8[slot] = idn;
                c_GAM_weapon *nw = GAM_101c6940(this, idn, (int)ammo);
                m_3f8[slot] = nw;
                Fix(nw);
                COM_EXCP_SetProc(0, 0x13227d);
                if (p->m_30 && p->m_2c > 2) {
                    m_3f8[slot]->m_2c = p->m_30[2];
                    m_3f8[slot]->m_30 = m_3f8[slot]->m_2c;
                } else {
                    m_3f8[slot]->m_2c = 0;
                    m_3f8[slot]->m_30 = 0;
                }
                COM_EXCP_SetProc(0, 0x13227e);
                SelectSlot(slot, 0, 0);
                COM_EXCP_SetProc(0, 0x13227f);
                return;
            } else {
                COM_EXCP_SetProc(0, 0x132280);
                int k = p->Get()->m_1c;
                COM_EXCP_SetProc(0, 0x132281);
                m_454[k] += (unsigned short)p->Get()->m_20;
                if ((short)m_454[k] > g_1082f95a[k].m_max)
                    m_454[k] = g_1082f95a[k].m_max;
                COM_EXCP_SetProc(0, 0x132282);
                return;
            }
        }
        case 12: {
            unsigned int slot;
            for (slot = 0; slot < 20; slot++)
                if (w->m_94[slot] && !m_3f8[slot])
                    break;
            if (slot >= 20)
                break;
            if (this == g_1080d458)
                GAM_1011ed30();
            int idn = p->Get()->m_0;
            c_GAM_weapon *old = m_3f8[slot];
            if (old)
                Remove(old);
            m_3a8[slot] = idn;
            c_GAM_weapon *nw = GAM_101c6940(this, idn, 0);
            m_3f8[slot] = nw;
            Fix(nw);
            m_3f8[slot]->m_f8 = *(int *)p->m_30;
            m_3f8[slot]->m_c0 = 2;
            SelectSlot(slot, 0, 0);
            return;
        }
        case 11:
            COM_EXCP_SetProc(0, 0xbf58b0);
            if ((short)m_454[23] >= g_1082f95a[23].m_max)
                break;
            COM_EXCP_SetProc(0, 0xbf58b1);
            if (m_3f8[5] && m_3f8[5]->m_0->m_0 == 0x32) {
                m_454[23]++;
            } else {
                COM_EXCP_SetProc(0, 0xbf58b2);
                int idn = p->Get()->m_0;
                c_GAM_weapon *old = m_3f8[5];
                if (old)
                    Remove(old);
                m_3a8[5] = idn;
                c_GAM_weapon *nw = GAM_101c6940(this, idn, 0);
                m_3f8[5] = nw;
                Fix(nw);
                COM_EXCP_SetProc(0, 0xbf58b3);
                SelectWeapon(5);
                COM_EXCP_SetProc(0, 0xbf58b4);
                m_454[23] = 1;
                COM_EXCP_SetProc(0, 0xbf58b5);
            }
            COM_EXCP_SetProc(0, 0xbf58b6);
            if (p->m_30 && p->m_2c >= 4) {
                m_3f8[5]->m_c4 = *(int *)p->m_30;
                COM_EXCP_SetProc(0, 0xbf58b7);
            } else {
                m_3f8[5]->m_c4 = 0;
                COM_EXCP_SetProc(0, 0xbf58b7);
            }
            break;
        case 5:
            COM_EXCP_SetProc(0, 0xbf58ba);
            if ((short)m_454[19] >= g_1082f95a[19].m_max)
                break;
            COM_EXCP_SetProc(0, 0xbf58bb);
            if (m_3f8[4] && m_3f8[4]->m_0->m_0 == 0x3b) {
                m_454[19]++;
            } else {
                COM_EXCP_SetProc(0, 0xbf58bc);
                int idn = p->Get()->m_0;
                c_GAM_weapon *old = m_3f8[4];
                if (old)
                    Remove(old);
                m_3a8[4] = idn;
                c_GAM_weapon *nw = GAM_101c6940(this, idn, 0);
                m_3f8[4] = nw;
                Fix(nw);
                COM_EXCP_SetProc(0, 0xbf58bd);
                SelectWeapon(4);
                COM_EXCP_SetProc(0, 0xbf58be);
                m_454[19] = 1;
                COM_EXCP_SetProc(0, 0xbf58bf);
            }
            COM_EXCP_SetProc(0, 0xbf58c0);
            COM_EXCP_SetProc(1, (unsigned long)p);
            COM_EXCP_SetProc(0, 0x7797780);
            COM_EXCP_SetProc(2, (unsigned long)p->m_30);
            COM_EXCP_SetProc(3, p->m_2c);
            COM_EXCP_SetProc(4, (unsigned long)m_3f8[4]);
            COM_EXCP_SetProc(0, 0x7797781);
            if (p->m_30 && p->m_2c >= 4) {
                m_3f8[4]->m_c4 = *(int *)p->m_30;
                COM_EXCP_SetProc(0, 0xbf58c1);
            } else {
                m_3f8[4]->m_c4 = 0;
                COM_EXCP_SetProc(0, 0xbf58c1);
            }
            break;
        }
    } else {
        COM_message("c_GAM_player::PICK_Do() error");
    }
    COM_EXCP_SetProc(0, 0x132283);
}
