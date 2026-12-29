// swarm worker 122: player weapons, breath and cover
#include <windows.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long i, unsigned long v);
struct s_COM_sarea { int m_0; };
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long h);

class c_GAM_weapon;
struct s_GAM_wdef122 {
    int _00[0x21];
    float m_84;
    int _88[8];
    short _a8;
    short m_aa;
    int _ac[0xc];
    short _dc;
    short m_de;
};
class c_weap {
public:
    void StartReload(int first);                    // 0x101c9c50
};
class c_GAM_weapon {
public:
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0

    s_GAM_wdef122 *m_0;
};
class c_GAM_player;
c_GAM_weapon *GAM_101c6940(c_GAM_player *a, unsigned int i, int c); // 0x101c6940

struct s_GAM_ammoMax { short m_0; short m_max; };
extern s_GAM_ammoMax g_1082f958[];
extern HANDLE g_1077774c;

struct s_GAM_cov122 {
    int _000[0x85];
    unsigned int m_214;
    int _218[0x318];
    float m_e78;
    int _e7c[0x11];
    s_GAM_cov122 *m_ec0;
};
struct s_GAM_covItem122 {
    int _00[0xd];
    int m_34;
    s_GAM_cov122 *m_38;
};
struct s_GAM_covList122 {
    unsigned int m_num;
    s_GAM_covItem122 *m_items[0x81];
};

struct s_GAM_pk34;
class c_GAM_pk5 {
public:
    void Pack(s_GAM_pk34 *p, int i);                // 0x10087ff0
};
extern c_GAM_pk5 g_1054dab8;

class c_GAM_player {
public:
    void SetWeaponType(int slot, int type);         // 0x10176d70
    float GetBreathHeal();                          // 0x10176fb0
    unsigned int GetCover();                        // 0x10177670
    void RemoveWeapon(c_GAM_weapon *w);             // 0x1018d4a0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0

    void DropWeapon(c_GAM_weapon *w)
    {
        if (!w)
            return;
        for (unsigned int i = 0; i < 20; i++)
            if (m_3f8[i] == w) {
                if (m_448 == w) {
                    w->Func_101ca7f0();
                    w->Func_101c6c60();
                    m_448 = 0;
                    m_44c = 0;
                }
                if (m_3f8[i]) {
                    m_3f8[i]->Release();
                    m_3f8[i] = 0;
                }
                m_3a8[i] = 0;
                break;
            }
    }

    void AddAmmo(int t)
    {
        if (m_454[t] != g_1082f958[t].m_max) {
            m_454[t] = (unsigned short)m_454[t] + 1000;
            if (m_454[t] > g_1082f958[t].m_max)
                m_454[t] = g_1082f958[t].m_max;
        }
    }

    int m_0;
    int m_4;
    int _008[0xe8];
    int m_3a8[20];
    c_GAM_weapon *m_3f8[20];
    c_GAM_weapon *m_448;
    int m_44c;
    int m_450;
    short m_454[0x24];
    s_GAM_covList122 *m_49c;
    int _4a0[0x73];
    unsigned long m_66c;
};

// FUNCTION: GAME 0x10176d70
void c_GAM_player::SetWeaponType(int slot, int type)
{
    if (m_3a8[slot] == type)
        return;
    int same = m_448 == m_3f8[slot];
    DropWeapon(m_3f8[slot]);
    m_3a8[slot] = type;
    if (type) {
        if (m_3f8[slot])
            RemoveWeapon(m_3f8[slot]);
        m_3a8[slot] = type;
        c_GAM_weapon *w = GAM_101c6940(this, type, 0);
        m_3f8[slot] = w;
        if (w) {
            s_GAM_wdef122 *d = w->m_0;
            if (d->m_84 < 1.0f)
                d->m_84 = 2.0f;
        }
    }
    if (same)
        SelectWeapon(slot);
    if (!m_3f8[slot])
        return;
    switch (type) {
    default:
        AddAmmo(m_3f8[slot]->m_0->m_aa);
        AddAmmo(m_3f8[slot]->m_0->m_de);
        ((c_weap *)m_3f8[slot])->StartReload(0);
        break;
    case 0x3b:
        AddAmmo(19);
        break;
    case 0x32:
        AddAmmo(23);
        break;
    }
}

static __forceinline unsigned int SAreaFlag(unsigned long area)
{
    return COM_SAREA_Get(area)->m_0 & 1;
}

// The names of the locals decide their stack slots here (function with __try).
// FUNCTION: GAME 0x10176fb0
float c_GAM_player::GetBreathHeal()
{
    __try {
        if (!m_49c->m_num)
            return 0.0f;
    } __except (1) {
        m_49c = (s_GAM_covList122 *)HeapAlloc(g_1077774c, 0, 0x208);
        m_49c->m_num = 0;
        return 0.0f;
    }
    __try {
        unsigned int flag = SAreaFlag(m_66c);
        float best = 0.0f;
        s_GAM_cov122 *h;
        COM_EXCP_SetProc(1, m_49c->m_num);
        for (unsigned int i = 0; i < m_49c->m_num; i++) {
            COM_EXCP_SetProc(2, i);
            s_GAM_covItem122 *e = m_49c->m_items[i];
            if (flag && e->m_38->m_ec0)
                h = e->m_38->m_ec0;
            else
                h = e->m_38;
            if (h && best < h->m_e78)
                best = h->m_e78;
        }
        return best;
    } __except (1) {
        m_49c->m_num = 0;
    }
    return 0.0f;
}

// FUNCTION: GAME 0x10177670
unsigned int c_GAM_player::GetCover()
{
    unsigned int best = 0;
    if (m_4 == 1) {
        COM_EXCP_SetProc(0, 0x486d716);
        if (!m_49c->m_num)
            g_1054dab8.Pack(0, 1);
        else {
            COM_EXCP_SetProc(0, 0x486d717);
            COM_EXCP_SetProc(1, (unsigned long)m_49c->m_items[0]);
            COM_EXCP_SetProc(0, 0x486d718);
            COM_EXCP_SetProc(1, m_49c->m_items[0]->m_34);
            COM_EXCP_SetProc(0, 0x486d719);
            g_1054dab8.Pack((s_GAM_pk34 *)m_49c->m_items[0], 1);
        }
    }
    COM_EXCP_SetProc(0, 0x486d6e4);
    COM_EXCP_SetProc(1, m_49c->m_num);
    int idx;
    __try {
        idx = 0;
        while (idx < m_49c->m_num) {
            COM_EXCP_SetProc(2, idx);
            COM_EXCP_SetProc(0, 0x486d6e5);
            COM_EXCP_SetProc(3, (unsigned long)m_49c->m_items[idx]);
            COM_EXCP_SetProc(0, 0x486d6e6);
            COM_EXCP_SetProc(4, (unsigned long)m_49c->m_items[idx]->m_38);
            if (m_49c->m_items[idx]->m_38) {
                COM_EXCP_SetProc(0, 0x486d6e7);
                COM_EXCP_SetProc(6, m_49c->m_items[idx]->m_38->m_214);
                COM_EXCP_SetProc(0, 0x486d6e8);
                if (m_49c->m_items[idx]->m_38->m_214 > best)
                    best = m_49c->m_items[idx]->m_38->m_214;
            }
            COM_EXCP_SetProc(0, 0x486d6e9);
            idx++;
        }
    } __except (1) {
        return 0;
    }
    COM_EXCP_SetProc(0, 0x486d6ea);
    return best;
}
