// Swarm 82, part 2: the "use" button of the player.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
struct s_VER_Settings { int _00[8]; int m_20; };
__declspec(dllimport) int VER_GetVersionInfo(s_VER_Settings *v);

class c_Vector3 {
public:
    float x, y, z;
};
struct s_COM_Car_Entry {
    int m_0, m_4, m_8;
    int _0c[4];
    c_Vector3 m_1c;                 // +0x1c place to get out
    int _28[8];
    float m_48, m_4c;               // +0x48 range of the heading
    float m_50, m_54;               // +0x50 range of the pitch
};
class c_GAM_nodeM {
public:
    c_Vector3 ToWorld(c_Vector3 v);                 // 0x1017a8b0
};
struct s_GAM_bes82 { int m_0; c_GAM_nodeM *m_4; };
class c_COM_Veh82 {
public:
    s_GAM_bes82 *m_0;
    int _04[0x31];
    unsigned short m_c8;
};
class c_COM_Car : public c_COM_Veh82 {};
class c_COM_Ship : public c_COM_Veh82 {};
class c_COM_Heli : public c_COM_Veh82 {};
__declspec(dllimport) c_COM_Car *COM_CARS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
__declspec(dllimport) c_COM_Ship *COM_SHIPS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
__declspec(dllimport) c_COM_Heli *COM_HELIS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
__declspec(dllimport) void COM_SNEAK_GetLookVector(void *s, c_Vector3 *v);
__declspec(dllimport) void COM_SNEAK_Release(void *s);

struct s_GAM_rec2c { int m_0; int _04[6]; int m_1c; };
class c_GAM_recIdx {
public:
    s_GAM_rec2c *Get();                             // 0x100cb9e0
    int _00;
    int m_4;
    int _08[9];
    unsigned int m_2c;              // +0x2c number of attached objects
    unsigned char *m_30;
};
struct s_GAM_ActiveDobj {
    void Used();                                    // 0x100d0d90
    int m_0, m_4;
};
class c_GAM_LevelScript {
public:
    void RadioUsed();                               // 0x100cdde0
};
class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
};
class c_GAM_wpnSt {
public:
    void Melee();                                   // 0x101c9b60
};
struct s_GAM_wdef82 {
    int m_0;
    int m_4;                        // +0x4 name
    int _08[0x23];
    char m_94[0x14];                // +0x94 slots it takes
};
struct s_GAM_ai82 { int _00[0x301]; unsigned int m_c04; };
struct s_GAM_col82 { int _00[3]; c_Vector3 m_c; };
struct s_GAM_useObj { int _00[0x32]; unsigned short m_c8; };

class c_GAM_player {
public:
    void USE_Do(int a);                             // 0x10179d90
    void EnterCar(c_COM_Car *c, s_COM_Car_Entry *e); // 0x1017cc80
    void EnterHeli(c_COM_Heli *h, s_COM_Car_Entry *e, int a); // 0x1017d1d0
    int LeaveSeatTo(c_Vector3 *pos);                // 0x1017d070
    int LeaveHeli(int now, c_Vector3 *pos);         // 0x1017d320
    void Reset_1017d660();                          // 0x1017d660
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    void SphDO_Add();                               // 0x10172480
    void ReleaseSphDO();                            // 0x10172560
    int InteractGet(c_GAM_player **out);            // 0x10179790
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void USE_GiveAmmo(c_GAM_player *who);           // 0x1017ab70
    void Func_1017ada0();                           // 0x1017ada0
    __forceinline c_GAM_wpnSt *GetWeapon()
    {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    __forceinline void EnterShip(c_COM_Ship *s, s_COM_Car_Entry *e)
    {
        m_18 = s;
        m_14 = 2;
        m_1c = e;
        m_2c = (e->m_4c + e->m_48) * 0.5f;
        m_30 = (e->m_54 + e->m_50) * 0.5f;
        m_5c = FLT_MAX;
        m_58 = FLT_MAX;
        m_f4 = 0;
        m_f8 = 0;
        m_100 = m_fc;
        m_104 = m_fc;
        if (m_308) {
            c_Vector3 v;
            COM_SNEAK_GetLookVector(m_308, &v);
            m_f4 += -(float)atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
            COM_SNEAK_Release(m_308);
            m_308 = 0;
        }
        ReleaseSphDO();
        e->m_0 = 1;
        e->m_8 = m_4 == 3;
    }

    int m_0;
    int m_4;                        // +0x4 kind: 1 player, 3 soldier
    int _08[3];
    unsigned int m_14;              // +0x14 1 car, 2 ship, 3 helicopter, 4 mounted gun
    c_COM_Veh82 *m_18;
    s_COM_Car_Entry *m_1c;
    int _20[3];
    float m_2c, m_30;
    int _34[9];
    float m_58, m_5c;
    int _60[0x1a];
    unsigned int m_c8, m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[3];
    float m_f4, m_f8, m_fc, m_100, m_104;
    int m_108;
    int *m_10c;
    int _110[0x7e];
    void *m_308;                    // +0x308 sneaking
    int m_30c;
    float m_310;
    int _314[5];
    float m_328;
    int _32c[0x1f];
    int m_3a8[0x14];                // +0x3a8 what is in the slots
    int _3f8;
    int m_3fc, m_400;
    int _404[0x11];
    c_GAM_wpnSt *m_448;
    int _44c[0x13];
    s_GAM_col82 *m_498;
    int _49c[0x77];
    s_GAM_ai82 *m_678;
    int _67c[0xf];
    unsigned int m_6b8;             // +0x6b8 object in reach, its kind
    int m_6bc;
    int m_6c0;
    unsigned short m_6c4, m_6c6;
    int m_6c8;
    int _6cc[0x6a];
    c_GAM_player *m_874;
    int _878[0xc2];
    float m_b80, m_b84;
};
typedef char sz_pl[sizeof(c_GAM_player) == 0xb88 ? 1 : -1];

struct s_GAM_scrMsg82 { int m_0; int _04[2]; c_GAM_player *m_c; int m_10; int m_14, m_18; int _1c; };
class c_GAM_plScr {
public:
    int m_0, m_4;
    int m_8;
    int m_c;                        // +0xc script
    int _10[2];
    int *m_18;                      // +0x18
};

int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_10161860(int to, int i);                    // 0x10161860
int GAM_10161a90(int to, int i);                    // 0x10161a90
int GAM_10163130(c_GAM_player *to, c_GAM_player *who); // 0x10163130
s_GAM_useObj *GAM_FindUse(c_GAM_player *p);         // 0x101d0ba0
void GAM_1011a6a0();                                // 0x1011a6a0
void GAM_10115f10(const unsigned short *s);         // 0x10115f10
void GAM_10115f40(int v);                           // 0x10115f40

extern c_GAM_player *g_1080d458;
extern int g_10794330, g_10777d28, g_106b456c;
extern float g_10803668;
extern c_GAM_cam g_10778120;
extern s_GAM_ActiveDobj g_106ae1f8;
extern c_GAM_recIdx **g_106ad2a8;
extern unsigned int g_106aff10;
extern c_GAM_LevelScript g_106b4508;
extern unsigned int g_1080d454;
extern c_GAM_plScr *g_10802e18[];
extern s_GAM_wdef82 *g_10830024[0xa0];

#define PROC(n) COM_EXCP_SetProc(0, n)

// STUB: GAME 0x10179d90 complete, register and block order differ
void c_GAM_player::USE_Do(int a)
{
    char buf[4];
    s_COM_Car_Entry *e;
    c_GAM_player *who;
    unsigned int i;

    PROC(0x70e73e);
    if (m_4 == 1 && g_10794330)
        return;
    if (g_10777d28 == 1 && m_b84 > 1.0f) {
        GAM_1011a6a0();
        m_b84 = 0;
        m_b80 = 0;
        m_c8 &= 0xbfbfffff;
        if (m_400)
            SelectSlot(2, 0, 0);
        else if (m_3fc)
            SelectSlot(1, 0, 0);
        else
            SelectSlot(9, 0, 0);
        return;
    }
    if (m_c8 & 3) {
        if (((m_c8 & 1) && g_10803668 == 1.0f || (m_c8 & 2)) && (m_c8 & 0x800)) {
            PROC(0x70e73f);
            GAM_1011a6a0();
        }
        PROC(0x70e740);
        return;
    }
    if (a)
        return;

    PROC(0x70e741);
    if (m_14) {
        // getting out
        PROC(0x70e742);
        if (!(m_c8 & 0x10)) {
            m_c8 &= ~0x400;
            switch (m_14) {
            case 1: {
                if (m_4 == 1)
                    g_10778120.SetMode(3);
                c_Vector3 v = m_18->m_0->m_4->ToWorld(m_1c->m_1c);
                m_14 = 0;
                m_d0 = v;
                m_dc.x = 0;
                m_dc.y = 0;
                m_dc.z = 0;
                m_dc.z = -1.0f;
                m_498->m_c = v;
                m_310 = 0;
                m_328 = 0;
                SphDO_Add();
                m_1c->m_0 = 0;
                break;
            }
            case 2:
                LeaveSeatTo(0);
                break;
            case 3:
                LeaveHeli(0, 0);
                break;
            case 4:
                buf[0] = 'z';
                *(unsigned short *)&buf[1] = m_18->m_c8;
                GAM_CliSend(*m_10c, buf, 3, 1, 0);
                Reset_1017d660();
                break;
            }
        }
        PROC(0x70e743);
        return;
    }

    PROC(0x70e744);
    if (g_106ae1f8.m_0) {
        g_106ae1f8.Used();
        PROC(0x70e745);
        return;
    }
    PROC(0x70e746);
    if (!m_6c0) {
        switch (m_6bc) {
        case 1:
            PROC(0x70e747);
            COM_EXCP_SetProc(1, m_6b8);
            COM_EXCP_SetProc(2, g_106aff10);
            PROC(0x46908c7);
            COM_EXCP_SetProc(3, (unsigned long)g_106ad2a8[m_6b8]);
            PROC(0x46908c8);
            if (m_6b8 < g_106aff10 && g_106ad2a8[m_6b8]) {
                PROC(0x46908c9);
                m_6c0 = g_106ad2a8[m_6b8]->m_4;
                PROC(0x70e748);
                GAM_10161860(*m_10c, m_6b8);
            }
            PROC(0x70e749);
            return;
        case 2:
            PROC(0x70e74a);
            if (g_106ad2a8[m_6b8]->m_30 && g_106ad2a8[m_6b8]->m_2c >= 2) {
                PROC(0x46908e5);
                m_6c4 = g_106ad2a8[m_6b8]->m_30[0];
                PROC(0x70e74b);
                m_6c6 = g_106ad2a8[m_6b8]->m_30[1];
                PROC(0x70e74c);
                GAM_10161a90(*m_10c, m_6b8);
            }
            PROC(0x70e74d);
            return;
        }
    }
    PROC(0x70e74e);
    if (m_874) {
        GAM_10163130(this, m_874);
        return;
    }

    PROC(0x70e74f);
    if (!(g_1080d458->m_c8 & 0x20)) {
        c_COM_Car *car = COM_CARS_GetEntry(&m_d0, &e, 1);
        if (car) {
            EnterCar(car, e);
            return;
        }
        c_COM_Ship *ship = COM_SHIPS_GetEntry(&m_d0, &e, 1);
        if (ship) {
            EnterShip(ship, e);
            return;
        }
        c_COM_Heli *heli = COM_HELIS_GetEntry(&m_d0, &e, 1);
        if (heli) {
            EnterHeli(heli, e, 0);
            return;
        }
    }
    s_GAM_useObj *u = GAM_FindUse(this);
    if (u) {
        buf[0] = 'x';
        *(unsigned short *)&buf[1] = u->m_c8;
        GAM_CliSend(*m_10c, buf, 3, 1, 0);
        return;
    }

    int kind = InteractGet(&who);
    switch (kind) {
    case 0:
        break;
    case 2:
        who->USE_DoHeal(this, 2);
        return;
    case 3:
        who->USE_GiveAmmo(this);
        return;
    case 4:
        g_106b4508.RadioUsed();
        return;
    case 100:
        who->Func_1017ada0();
        return;
    default:
        if ((unsigned int)kind > 0xf0000 && (unsigned int)kind < 0xfffff) {
            // somebody with a script
            for (i = 0; i < g_1080d454; i++) {
                if (g_10802e18[i]->m_18 == who->m_10c) {
                    c_GAM_plScr *s = g_10802e18[i];
                    s_GAM_scrMsg82 msg;
                    if (s->m_0)
                        return;
                    msg.m_c = (c_GAM_player *)s->m_18;
                    msg.m_10 = s->m_8;
                    msg.m_0 = 5;
                    msg.m_14 = 0;
                    msg.m_18 = 0;
                    PROC(0x63d6e8);
                    COM_EXCP_SetProc(7, 0x63d6e8);
                    void *ok = SCR_ExecScript(s->m_c, &msg);
                    PROC(0x63d6e9);
                    COM_EXCP_SetProc(7, 0x63d6e9);
                    if (!ok)
                        COM_message("c_GAM_PlScript::InteractDo: %s", SCR_GetExecError(s->m_c));
                    return;
                }
            }
        }
        break;
    }

    PROC(0x70e750);
    if (m_6bc == 3) {
        // a weapon on the ground
        if (g_106ad2a8[m_6b8]->Get()->m_1c) {
            PROC(0x70e751);
            GAM_10115f40(0x69);
            return;
        }
        PROC(0x70e752);
        int id = g_106ad2a8[m_6b8]->Get()->m_0;
        PROC(0x70e753);
        if (!g_10830024[id])
            return;
        for (i = 0; i < 0x14; i++) {
            if (g_10830024[id]->m_94[i] && g_10830024[m_3a8[i]]) {
                s_VER_Settings ver;
                wchar_t text[0x80];
                PROC(0x70e754);
                VER_GetVersionInfo(&ver);
                if (ver.m_20 != 10) {
                    if (m_3a8[i] == id)
                        swprintf(text, (wchar_t *)UNI_AnsiToUniBuf("%s %s", 0), WTXT_Get(0x6c), WTXT_Get(g_10830024[id]->m_4));
                    else
                        swprintf(text, (wchar_t *)UNI_AnsiToUniBuf("%s %s %s %s", 0), WTXT_Get(0x6a), WTXT_Get(g_10830024[m_3a8[i]]->m_4),
                                 WTXT_Get(0x6b), WTXT_Get(g_10830024[id]->m_4));
                } else {
                    if (m_3a8[i] == id)
                        swprintf(text, L"%s %s", WTXT_Get(g_10830024[id]->m_4), WTXT_Get(0x6c));
                    else
                        swprintf(text, (wchar_t *)UNI_AnsiToUniBuf("%s %s %s %s", 0), WTXT_Get(g_10830024[m_3a8[i]]->m_4), WTXT_Get(0x6b),
                                 WTXT_Get(g_10830024[id]->m_4), WTXT_Get(0x6a));
                }
                PROC(0x70e755);
                GAM_10115f10((unsigned short *)text);
                PROC(0x70e756);
                return;
            }
        }
        return;
    }
    if (GetWeapon() && !g_106b456c && !m_6c8)
        GetWeapon()->Melee();
    PROC(0x70e757);
}
