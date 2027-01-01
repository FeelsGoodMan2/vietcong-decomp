// The hint line under the crosshair: what the use key would do now.

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_INP_UniControl { int m_0; };
struct s_COM_Car_Entry { int _00[5]; unsigned long m_14; };
class c_COM_Car;
class c_COM_Ship;
class c_COM_Heli;
struct s_GAM_spk;

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) int INP_UC_GetNameW(s_INP_UniControl *c, unsigned long i, unsigned short *out, unsigned long n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
__declspec(dllimport) c_COM_Car *COM_CARS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
__declspec(dllimport) c_COM_Ship *COM_SHIPS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
__declspec(dllimport) c_COM_Heli *COM_HELIS_GetEntry(c_Vector3 *p, s_COM_Car_Entry **e, int a);
extern "C" int swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x101d70cd

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
class c_GAM_drv95 {
public:
    V16(A) V16(B) V16(C) V16(D)
    virtual float TextW(int font, float size, unsigned short *t);    // +0x100
    virtual int FitW(int font, float size, float w, unsigned short *t);
    virtual void PrintW(float x, float y, int font, float sx, float sy, int col, unsigned short *s); // +0x108
};

struct s_GAM_mount { int m_0; unsigned long m_4; int _08[4]; unsigned long m_18; };
struct s_GAM_vehDef { unsigned char _00[0x238]; int m_238; };

class c_GAM_player {
public:
    void CheckPickup();                             // 0x10178cf0
    int Get6b8(int *out);                           // 0x10178cd0
    void FindAimed();                               // 0x101790c0
    int InteractGet(c_GAM_player **out);            // 0x10179790
    unsigned short *GetName();                      // 0x101814f0
    c_Vector3 *GetPos();                            // 0x1018b9d0

    int _00[5];
    unsigned int m_14;              // +0x14 mount
    s_GAM_mount *m_18;              // +0x18
    s_GAM_mount *m_1c;              // +0x1c
    int _20[0x2a];
    int m_c8;                       // +0xc8 flags
    unsigned char _cc[0x678 - 0xcc];
    s_GAM_vehDef *m_678;            // +0x678
    unsigned char _67c[0x874 - 0x67c];
    c_GAM_player *m_874;            // +0x874
    unsigned char _878[0xb84 - 0x878];
    float m_b84;                    // +0xb84
};

struct s_GAM_useObj { unsigned long m_0; };
struct s_GAM_item95 { int _00[2]; int m_8; };
struct s_GAM_itemDef95 { unsigned long m_0; int _04[10]; };
struct s_GAM_ActiveDobj { int m_0, m_4; };
class c_GAM_6ad4b8 {
public:
    int SpeachCheck(s_GAM_spk *s, int a);           // 0x100c5610
};
s_GAM_useObj *GAM_FindUse(c_GAM_player *p);         // 0x101d0ba0

extern float g_10777484, g_10777488, g_10803668;
extern int g_10777d28, g_10794330, g_1077732c;
extern s_INP_UniControl g_10777be4;
extern c_GAM_drv95 *g_1077748c;
extern c_GAM_player *g_1080d458;
extern s_GAM_ActiveDobj g_106ae1f8;
extern unsigned long g_106ae200;
extern s_GAM_itemDef95 g_106bf1ac[];
extern s_GAM_item95 **g_106ad2a8;
extern c_GAM_6ad4b8 g_106ad4b8;

inline void HintDraw(float y, unsigned short *msg)
{
    g_1077748c->PrintW((g_10777488 - g_1077748c->TextW(0, 1.0f, msg)) * 0.5f, y, 0, 1.0f, 1.0f, 0xc8ffffff, msg);
}

// STUB: GAME 0x10114d80 block sharing of the tail calls
void GAM_10114d80(c_GAM_player *p)
{
    unsigned short msg[256];
    unsigned short name[128];
    int item;
    c_GAM_player *who;
    s_COM_Car_Entry *e;
    unsigned long id;
    float y = g_10777484 - 30.0f;

    g_1077732c = 1;
    if (g_10777d28 == 1 && p->m_b84 > 1.0f) {
        if (g_10794330) {
            g_1077732c = 0;
            return;
        }
        id = 0x1d2;
        goto show;
    }
    if (p->m_c8 & 3) {
        COM_EXCP_SetProc(0, 0x5262);
        if (!((p->m_c8 & 1) && g_10803668 == 1.0f) && !(p->m_c8 & 2))
            return;
        if (!(p->m_c8 & 0x800))
            return;
        if (g_10777d28 == 1)
            return;
        id = 0x83c;
    show:
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(id));
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x5263);
    switch (p->m_14) {
    case 4:
        COM_EXCP_SetProc(0, 0x5265);
        if (g_1080d458->m_c8 & 0x10) {
            g_1077732c = 0;
            return;
        }
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(p->m_18->m_4));
        HintDraw(y, msg);
        return;
    case 1:
    case 2:
    case 3:
        if (g_1080d458->m_c8 & 0x10) {
            g_1077732c = 0;
            return;
        }
        COM_EXCP_SetProc(0, 0x5264);
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(p->m_1c->m_18));
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x5266);
    if (g_106ae1f8.m_0) {
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(g_106ae200));
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x5267);
    p->CheckPickup();
    COM_EXCP_SetProc(0, 0x5268);
    int kind = p->Get6b8(&item);
    if (kind) {
        COM_EXCP_SetProc(0, 0x5269);
        switch (kind) {
        case 1:
            swprintf(msg, UNI_AnsiToUniBuf("%s: %s", 0), WTXT_Get(0x1b74),
                     WTXT_Get(g_106bf1ac[g_106ad2a8[item]->m_8].m_0));
            break;
        case 2:
            swprintf(msg, UNI_AnsiToUniBuf("%s: %s", 0), WTXT_Get(0x1b73),
                     WTXT_Get(g_106bf1ac[g_106ad2a8[item]->m_8].m_0));
            break;
        case 3:
            g_1077732c = 0;
            swprintf(msg, UNI_AnsiToUniBuf("%s", 0), WTXT_Get(g_106bf1ac[g_106ad2a8[item]->m_8].m_0));
            break;
        }
        COM_EXCP_SetProc(0, 0x526a);
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x526b);
    p->FindAimed();
    COM_EXCP_SetProc(0, 0x5258);
    if (p->m_874) {
        COM_EXCP_SetProc(0, 0x5259);
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x834), name, WTXT_Get(0x84d),
                 p->m_874->GetName());
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x525a);
    if (!(g_1080d458->m_c8 & 0x20)) {
        COM_EXCP_SetProc(0, 0x525b);
        if (COM_CARS_GetEntry(p->GetPos(), &e, 1)) {
            COM_EXCP_SetProc(0, 0x525c);
            INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
            swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(e->m_14));
            HintDraw(y, msg);
            return;
        }
        COM_EXCP_SetProc(0, 0x525d);
        if (COM_SHIPS_GetEntry(p->GetPos(), &e, 1)) {
            COM_EXCP_SetProc(0, 0x525e);
            INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
            swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(e->m_14));
            HintDraw(y, msg);
            return;
        }
        COM_EXCP_SetProc(0, 0x525f);
        c_COM_Heli *heli = COM_HELIS_GetEntry(p->GetPos(), &e, 1);
        COM_EXCP_SetProc(0, 0x5260);
        if (heli) {
            COM_EXCP_SetProc(0, 0x5261);
            INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
            swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(e->m_14));
            HintDraw(y, msg);
            return;
        }
    }
    COM_EXCP_SetProc(0, 0x524e);
    s_GAM_useObj *u = GAM_FindUse(p);
    if (u) {
        COM_EXCP_SetProc(0, 0x524f);
        INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(u->m_0));
        HintDraw(y, msg);
        return;
    }
    COM_EXCP_SetProc(0, 0x5250);
    int act = p->InteractGet(&who);
    COM_EXCP_SetProc(0, 0x5251);
    if (!act) {
        g_1077732c = 0;
        return;
    }
    COM_EXCP_SetProc(0, 0x5252);
    INP_UC_GetNameW(&g_10777be4, 0, name, 0x7f);
    COM_EXCP_SetProc(0, 0x5253);
    switch (act) {
    case 2:
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x834), name, WTXT_Get(0x835),
                 who->GetName());
        break;
    case 3:
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x834), name, WTXT_Get(0x836),
                 who->GetName());
        break;
    case 4:
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(0x837));
        break;
    case 100: {
        COM_EXCP_SetProc(0, 0x5254);
        int mode;
        if (who->m_678->m_238 == 2)
            mode = ((who->m_c8 & 0x40) != 0) + 1;
        else
            mode = 0;
        COM_EXCP_SetProc(0, 0x5255);
        unsigned int txt = g_106ad4b8.SpeachCheck((s_GAM_spk *)who, mode);
        COM_EXCP_SetProc(0, 0x5256);
        if (!txt) {
            txt = 0x843;
        } else if (txt >= 0xea60) {
            swprintf(msg, UNI_AnsiToUniBuf("Wrong text_id returned from level script", 0));
            break;
        } else if (txt <= 1) {
            msg[0] = 0;
            g_1077732c = 0;
            break;
        }
        swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(txt));
        break;
    }
    default:
        COM_EXCP_SetProc(0, 0x5257);
        if ((unsigned int)act > 0xf0000 && (unsigned int)act < 0xfffff)
            swprintf(msg, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x834), name, WTXT_Get(act - 0xf0000));
        break;
    }
    HintDraw(y, msg);
}
