// Swarm worker 99: answer of the server to a dropped weapon or ammo; getting out of an overturned car.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_ISKE;
class c_PHS_do;
class c_PHS_dynamo {
public:
    int _00[4];
    c_Vector3 m_10;
    int m_n;
    float m_20[20];
    c_Vector3 m_70[20];
    int _160[3];
};
struct s_ED_mat { float m[16]; };
struct s_GAM_matrix { float m[16]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _0[3];
    s_ED_mat m_c;                                   // +0xc
};
struct s_GAM_carObj { int m_0; c_GAM_wnode *m_4; int _8[0x21]; c_PHS_do *m_8c; };
struct s_GAM_veh99 { s_GAM_carObj *m_0; };
struct s_GAM_seat99 { int m_0; int _4[6]; c_Vector3 m_1c; };
struct s_COL_obj { int _0[3]; c_Vector3 m_c; };

struct s_GAM_aeMsg {
    int m_00;
    int _04[2];
    unsigned long m_0c;
    float m_10;
    int m_14;
    int m_18;
};
struct c_GAM_plScr {
    int m_0;                                        // disabled
    int _4;
    float m_8;
    int m_c;                                        // script
    int _10[2];
    unsigned long m_18;                             // player
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void ISKE_DTH_Init(c_ISKE *s, int a);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

class c_GAM_player;
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0

class c_GAM_sndQ {
public:
    float Play(int a, int *b);                      // 0x101ac350
};

struct s_GAM_wpnDef { int _00[0x1d]; int m_74; };
class c_weap {
public:
    void Release();                                 // 0x101c69f0
    void Func_101c6c60();                           // 0x101c6c60
    void Func_101ca7f0();                           // 0x101ca7f0
    s_GAM_wpnDef *m_0;
    int _4[0x2e];
    int m_bc, m_c0, m_c4, m_c8;                     // +0xbc
    int _cc[4];
    float m_dc;                                     // +0xdc
};

struct s_GAM_life { int _0[2]; float m_8; };
struct s_GAM_net10c {
    int _0[0xbf4];
    unsigned long m_2fd0;
    int m_2fd4;
};

extern c_GAM_plScr *g_10802e18[];
extern unsigned int g_1080d454;
extern c_GAM_player *g_1080d458;
extern c_GAM_sndQ g_10803618;

class c_GAM_player {
public:
    void Func_10178070(int a);                      // 0x10178070
    void CarFlipped();                              // 0x1017c840
    int GetFreePosAround(c_Vector3 *pos, c_Vector3 *out); // 0x1017c600
    void SphDO_Add();                               // 0x10172480

    int _00[5];
    int m_14;                                       // +0x14 link type
    s_GAM_veh99 *m_18;
    s_GAM_seat99 *m_1c;
    int _20[0x2c];
    c_Vector3 m_d0;                                 // +0xd0
    c_Vector3 m_dc;                                 // +0xdc
    int _e8[3];
    float m_f4, m_f8, m_fc, m_100, m_104;           // +0xf4
    int _108;
    s_GAM_net10c *m_10c;
    int _110[0x70];
    s_GAM_life *m_2d0;                              // +0x2d0
    int _2d4[0xf];
    int m_310;                                      // +0x310
    int _314[5];
    int m_328;                                      // +0x328
    int _32c[0x13];
    c_ISKE *m_378;                                  // +0x378
    int _37c[0xb];
    int m_3a8[0x14];                                // +0x3a8
    c_weap *m_3f8[0x14];                            // +0x3f8
    c_weap *m_448;                                  // +0x448
    int m_44c;
    int _450[0xa];
    unsigned short _478;
    short m_47a;                                    // +0x47a grenades
    int _47c;
    unsigned short _480;
    short m_482;                                    // +0x482
    int _484[5];
    s_COL_obj *m_498;                               // +0x498
    int _49c[0x84];
    int m_6ac;                                      // +0x6ac
    int _6b0;
    c_weap *m_6b4;                                  // +0x6b4

    __forceinline void RemoveWeapon(c_weap *w)
    {
        for (unsigned int i = 0; i < 20; i++) {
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
    }
    __forceinline void RemoveAmmo(short &n)
    {
        if (n < 1) {
            COM_message("c_GAM_player::RemoveAmmo, failed");
            n = 0;
        } else
            n--;
        if (m_448) {
            m_448->m_c4 = 0;
            m_448->m_c0 = 0;
            m_448->m_bc = 0;
            m_448->m_c8 = 0;
        }
    }
};

// FUNCTION: GAME 0x10178070
void c_GAM_player::Func_10178070(int a)
{
    if (m_6ac == a) {
        c_weap *w = m_6b4;
        m_6ac = 0;
        unsigned int i;
        for (i = 0; i < 20; i++)
            if (m_3f8[i] == w)
                goto found;
        COM_message("c_GAM_player::DropAnswer() failed 1");
        return;
    found:
        SNDS_PlaySound(0, 0x2aed, COM_SndCtrl_Create(0, 0xe, 0), 0xe, 0, 0xc0002000, 0, 0);
        switch (m_6b4->m_0->m_74) {
        default:
            RemoveWeapon(m_3f8[i]);
            m_6b4 = 0;
            break;
        case 0xb:
            if (this == g_1080d458)
                g_10803618.Play(0xc, 0);
            RemoveAmmo(m_482);
            if (m_482 == 0) {
                m_3f8[i]->m_dc = 0.5f;
                m_6b4 = 0;
            }
            break;
        case 5:
            if (this == g_1080d458)
                g_10803618.Play(0xc, 0);
            RemoveAmmo(m_47a);
            if (m_47a == 0) {
                m_3f8[i]->m_dc = 0.5f;
                m_6b4 = 0;
            }
            break;
        }
    } else
        m_6ac = 0;
}

static inline void GAM_PlScript_DoDropOutCar(c_GAM_plScr *s)
{
    if (!s->m_0) {
        s_GAM_aeMsg m;
        m.m_00 = 6;
        m.m_0c = s->m_18;
        m.m_10 = s->m_8;
        m.m_14 = 0;
        m.m_18 = 0;
        COM_EXCP_SetProc(0, 0x63d6e4);
        COM_EXCP_SetProc(7, 0x63d6e4);
        void *r = SCR_ExecScript(s->m_c, &m);
        COM_EXCP_SetProc(0, 0x63d6e5);
        COM_EXCP_SetProc(7, 0x63d6e5);
        if (!r)
            COM_message("c_GAM_PlScript::DoDropOutCar: %s", SCR_GetExecError(s->m_c));
    }
}

// STUB: GAME 0x1017c840 register allocation and stack slots
void c_GAM_player::CarFlipped()
{
    switch (m_14) {
    case 1:
        break;
    default:
        COM_message("c_GAM_player::Link_DropOut() - not defined for link.type %d", m_14);
        return;
    }
    c_Vector3 pos = m_1c->m_1c;
    s_GAM_veh99 *veh = m_18;
    c_GAM_wnode *n = veh->m_0->m_4;
    s_GAM_matrix t;
    n->GetWorld(&t);
    c_Vector3 from;
    from = ED_TransformPoint(&pos, &n->m_c);
    from.z += 1.5f;
    c_Vector3 out;
    if (!GetFreePosAround(&from, &out))
        return;
    m_d0 = out;
    m_14 = 0;
    m_328 = 0;
    c_PHS_dynamo dyn;
    PHS_GetObjectKinetics(veh->m_0->m_8c, &dyn);
    m_dc = dyn.m_10;
    m_f8 = 0;
    m_f4 = 0;
    m_fc = m_100 = m_104 = (rand() * 6.10370189e-05f - 1.0f) * 3.14159274f;
    m_498->m_c = out;
    m_310 = 0;
    m_328 = 0;
    GAM_AiSay(this, 8, 0.5f, 0.2f, 0);
    if (m_2d0->m_8 <= 0.0f) {
        ISKE_DTH_Init(m_378, 1);
        s_GAM_net10c *p = m_10c;
        p->m_2fd0 = timeGetTime();
        m_10c->m_2fd4 = 2;
    } else
        SphDO_Add();
    m_1c->m_0 = 0;
    for (unsigned int i = 0; i < g_1080d454; i++) {
        if (g_10802e18[i]->m_18 == (unsigned long)m_10c) {
            GAM_PlScript_DoDropOutCar(g_10802e18[i]);
            break;
        }
    }
}
