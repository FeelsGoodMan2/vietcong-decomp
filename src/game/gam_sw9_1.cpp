// Multiplayer: replay message filter, per-player equipment and link state, chat sending, end of round.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NetConnectionInfo { unsigned int m_recv; int _04; unsigned int m_lost; int _0c[2]; unsigned int m_ping; int _18[2]; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void CNS_AddTxt(char *s);
__declspec(dllimport) void COM_CreateDirForFile(char *s);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
__declspec(dllimport) unsigned int NET_GetConnectionInfo(void *net, unsigned int id, s_NetConnectionInfo *info);

extern HANDLE g_1077774c;
#define GAM_FREE(p) HeapFree(g_1077774c, 0, (p))

class c_GNET_replay {
public:
    int IsMsgForSave(char *m, int kind);            // 0x1016a4f0
    void Free();                                    // 0x1016a2c0
    struct s_buf {
        void Free()
        {
            if (m_0) {
                GAM_FREE(m_0);
                m_0 = 0;
            }
            m_4 = 0;
            m_8 = 0;
        }
        void *m_0; int m_4; int m_8;
    };
    int m_0;
    int m_4;
    int _08;
    s_buf *m_c;
    s_buf *m_10;
    int _14[2];
    s_buf *m_1c;
    s_buf *m_20;
    int m_24;
    void *m_28;
    int m_2c;
    void *m_30;
    int _34[13];
    int m_68;
    int m_6c;
    void *m_70;
};

// FUNCTION: GAME 0x1016a2c0
void c_GNET_replay::Free()
{
    m_4 = 0;
    if (m_c) {
        m_c->Free();
        if (m_c) {
            GAM_FREE(m_c);
            m_c = 0;
        }
    }
    if (m_10) {
        m_10->Free();
        if (m_10) {
            GAM_FREE(m_10);
            m_10 = 0;
        }
    }
    if (m_1c) {
        m_1c->Free();
        if (m_1c) {
            GAM_FREE(m_1c);
            m_1c = 0;
        }
    }
    if (m_20) {
        m_20->Free();
        if (m_20) {
            GAM_FREE(m_20);
            m_20 = 0;
        }
    }
    if (m_28) {
        GAM_FREE(m_28);
        m_28 = 0;
    }
    m_24 = 0;
    if (m_30) {
        GAM_FREE(m_30);
        m_30 = 0;
    }
    m_2c = 0;
    if (m_70) {
        GAM_FREE(m_70);
        m_70 = 0;
    }
    m_6c = 0;
    m_68 = 0;
    m_0 = 0;
}

// FUNCTION: GAME 0x1016a4f0
int c_GNET_replay::IsMsgForSave(char *m, int kind)
{
    if (kind != 4) {
        switch ((unsigned char)*m) {
        case 0x2: case 0x4: case 0x5: case 0x6: case 0x8: case 0x9: case 0xa: case 0xc:
        case 0xd: case 0xe: case 0x10: case 0x11: case 0x13: case 0x15: case 0x16: case 0x18:
        case 0x1a: case 0x1c: case 0x1d: case 0x20: case 0x21: case 0x23: case 0x25: case 0x26:
        case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2e: case 0x30: case 0x31: case 0x33:
        case 0x34: case 0x36: case 0x37: case 0x39: case 0x3a: case 0x3b: case 0x3d: case 0x3f:
        case 0x40: case 0x43: case 0x44: case 0x45: case 0x47: case 0x4c: case 0x50: case 0x51:
        case 0x54: case 0x55: case 0x57: case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x61:
        case 0x6d: case 0x79: case 0x7b: case 0x7d: case 0x7f: case 0x89: case 0x8a: case 0x8b:
        case 0x8c:
            break;
        case 0x27: case 0x41: case 0x49: case 0x4d: case 0x5e: case 0x5f: case 0x63: case 0x64:
        case 0x66: case 0x67: case 0x69: case 0x6b: case 0x6e: case 0x6f: case 0x70: case 0x80:
        case 0x82: case 0x83: case 0x86: case 0x88:
            return 0;
        default:
            COM_message("c_GNET_replay::IsMsgForSave() : unknown message: %d", *m);
            break;
        }
    }
    LG(3, "save: %d", *m);
    return 1;
}

class c_GAM_wpnCls {
public:
    int GetWeapA(int i);                            // 0x1014aec0
    int GetWeapB(int i);                            // 0x1014af30
    int _00[36];
    unsigned int m_90;
    int _94[16];
    char m_d4[0x20];
};
extern c_GAM_wpnCls g_10797df0[2][40];

// FUNCTION: GAME 0x10150780
int GAM_CheckWeap(unsigned int cls, unsigned int slot, unsigned int id, unsigned int *out, int team)
{
    int t = team != 0;
    *out = 0;
    if (cls >= 40 || slot >= 20)
        return 0;
    if (slot == 2) {
        for (unsigned int i = 0; i < g_10797df0[t][cls].m_90; i++) {
            if (g_10797df0[t][cls].GetWeapB(i) == id) {
                *out = id;
                return 1;
            }
        }
        *out = g_10797df0[t][cls].GetWeapB(0);
        return 0;
    }
    if (slot == 0 && id >= 0x1d && (id <= 0x1e || id == 0x21)) {
        *out = id;
        return 1;
    }
    if (id == g_10797df0[t][cls].GetWeapA(slot)) {
        *out = id;
        return 1;
    }
    *out = g_10797df0[t][cls].GetWeapA(slot);
    return 0;
}

class c_GAM_player {
public:
    void AttachObj(const char *bes, const char *eqp); // 0x10172430
    void ReleaseAttObjs();                          // 0x10172460
    void Set_830(int v);                            // 0x1017bd00
    int Is_2d0_Inside();                            // 0x1018cca0
    void Reset_49c();                               // 0x10190a50
    int m_0;
};
struct s_GAM_eqpFile { char *m_bes; char *m_eqp; };
class c_GAM_link {
public:
    void Tick(float dt);                            // 0x10164d10
    int _00;
    void *m_net;
    unsigned int m_id;
    float m_c;
    float m_10;
    int m_14;
    float m_18;
    int _1c;
    unsigned int m_20;
    unsigned int m_24;
    float m_28;
    unsigned int m_2c;
    unsigned int m_30;
    unsigned int m_34;
    unsigned int m_38;
};
class c_GAM_mp3034 {
public:
    void Reset();                                   // 0x10168450
    int _00[0xab];
};
class c_GAM_mpPl {
public:
    void LoadEquip();                               // 0x10157950
    void Init();                                    // 0x10157d40
    void Tick(float dt);                            // 0x10159ad0
    void SendState();                               // 0x10152400
    void SendInput(int a, int b);                   // 0x10159c10
    int m_id;
    int _04[2];
    int m_c;
    int m_10;
    unsigned int m_team;
    int _18[2];
    unsigned int m_20;
    int _24;
    char m_name[0x20];              // +0x28
    int _48[16];
    char m_ini[0x40];               // +0x88
    int m_c8;
    int m_cc;
    int _d0[9];
    c_GAM_player *m_ply;            // +0xf4
    float m_f8;
    float m_fc;
    float m_100;
    int _104;
    float m_108;
    int _10c[5];
    int m_120[40];
    int m_1c0[40];
    int _260[3];
    int m_26c[0xaaf];
    int _2d28[25];
    unsigned int m_2d8c;
    s_GAM_eqpFile *m_2d90;
    int _2d94[99];
    float m_2f20;
    int m_2f24;
    int _2f28[16];
    int m_2f68;
    int m_2f6c;
    int _2f70[4];
    unsigned int m_2f80;
    int _2f84[2];
    c_GAM_link m_link;              // +0x2f8c
    int _2fc8[9];
    int m_2fec;
    float m_2ff0;
    int _2ff4[3];
    int m_3000;
    float m_3004;
    int m_3008;
    int m_300c;
    int m_3010;
    int m_3014;
    int _3018;
    float m_301c;
    int m_3020;
    int _3024;
    float m_3028;
    float m_302c;
    int _3030;
    c_GAM_mp3034 m_3034;
    int m_32e0;
};
int GAM_FindEquip(int team, char *ini, char *cls, s_GAM_eqpFile *out, unsigned int *num, int noX); // 0x1013ece0

// FUNCTION: GAME 0x10157950
void c_GAM_mpPl::LoadEquip()
{
    s_GAM_eqpFile f[8];
    unsigned int n;
    m_ply->ReleaseAttObjs();
    if (m_c8 == -1) {
        for (unsigned int i = 0; i < m_2d8c; i++)
            m_ply->AttachObj(m_2d90[i].m_bes, m_2d90[i].m_eqp);
    }
    m_cc = m_2f6c;
    n = 8;
    if (m_team < 2 && GAM_FindEquip(m_team, m_ini, g_10797df0[1][m_2f6c].m_d4, f, &n, 1)) {
        for (unsigned int k = 0; k < n; k++) {
            m_ply->AttachObj(f[k].m_bes, f[k].m_eqp);
            if (f[k].m_bes) {
                GAM_FREE(f[k].m_bes);
                f[k].m_bes = 0;
            }
            if (f[k].m_eqp) {
                GAM_FREE(f[k].m_eqp);
                f[k].m_eqp = 0;
            }
        }
    }
}
