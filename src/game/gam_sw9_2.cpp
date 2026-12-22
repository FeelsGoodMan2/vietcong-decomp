// Multiplayer: per-player link state, chat sending, end of round.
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
    int NeedFull()
    {
        if (m_fc < 0.0f) {
            m_fc = 5.0f;
            return 1;
        }
        return 0;
    }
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

extern float g_1020dc14;
extern c_GAM_mpPl *g_107c0fa0;
extern float g_107cfc48;

extern int g_1020da78;
extern void *g_1020da80;
extern int g_10777f70;
extern unsigned int g_10778098;
extern unsigned short g_107c0f44;
extern int g_1080d458;
extern c_GAM_mpPl *g_107ae9c8[64];
extern float g_107bf20c;
extern unsigned char g_107c104c[];
extern unsigned char g_107ae99c;
extern int g_107bddf4;
extern char g_107ad6e0[];
extern char g_107cfc5c[200064];
class c_GAM_chatOut {
public:
    void Print(int id, char *name, char *text, int kind, int sys); // 0x1013e510
};
extern c_GAM_chatOut g_10794330;
int GAM_OpenResult(char *file);                     // 0x10169370
int GAM_StrLen(const char *s);                      // 0x10023340
unsigned int GAM_PackBits(unsigned char *dst, unsigned int *pos, unsigned char *src, unsigned int num); // 0x1014b160
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
void GAM_SrvChat(int a, void *m);                   // 0x10163990
void GAM_10162860();                                // 0x10162860
inline unsigned int GAM_Bytes(unsigned int bits) { return (bits & 7) ? (bits >> 3) + 1 : bits >> 3; }

// FUNCTION: GAME 0x10157d40
void c_GAM_mpPl::Init()
{
    memset(m_120, 0, sizeof(m_120));
    memset(m_1c0, 0, sizeof(m_1c0));
    memset(m_26c, 0, sizeof(m_26c));
    m_2f68 = m_2f6c;
    if (g_1020dc14 < 2.0f)
        m_2f20 = 2.0f;
    else
        m_2f20 = g_1020dc14;
    if (this == g_107c0fa0)
        g_107cfc48 = 0;
    m_2f24 = 0;
    m_2fec = 0;
    m_2ff0 = -3.0f;
    m_3000 = 0;
    m_3008 = 0;
    m_300c = 0;
    m_3010 = 0;
    m_3014 = 0;
    m_301c = -2.0f;
    m_3020 = 0;
    m_302c = 3.402823466e+38f;
    m_3028 = -3.0f;
    m_3004 = 58.0f;
    LoadEquip();
    if (m_ply) {
        if (m_32e0)
            m_ply->Set_830(3);
        else
            m_ply->Set_830(0);
    }
    m_3034.Reset();
}

// FUNCTION: GAME 0x10159ad0
void c_GAM_mpPl::Tick(float dt)
{
    if (!g_1020da78)
        m_link.Tick(dt);
    m_108 += dt;
    m_f8 -= dt;
    m_fc -= dt;
    m_100 -= dt;
    if (m_ply && m_ply->Is_2d0_Inside())
        return;
    if (m_f8 < 0.0f) {
        if ((unsigned int)g_1020da78 > 0 && (unsigned int)g_1020da78 <= 2) {
            m_f8 = 0.05f;
            SendState();
            return;
        }
        m_f8 = 1.0f / (15.0f - m_link.m_c * 6.0f);
        int a = m_fc < 0.0f ? 1 : 0;
        if (a)
            m_fc = 5.0f;
        SendInput(a, m_100 < 0.0f ? 1 : 0);
        if (m_100 < 0.0f)
            m_100 = 0.5f;
    }
}

// FUNCTION: GAME 0x10162bd0
void GAM_DedicatedMsg()
{
    g_107ae99c = 0x5b;
    GAM_NetSend(2, &g_107ae99c, 1, 1, 0);
    if (!g_107bddf4)
        return;
    sprintf(g_107ad6e0, "Dedicated =>");
    if (strlen(g_107cfc5c) <= 0x30958) {
        SYSTEMTIME st;
        char tmp[0x20];
        GetLocalTime(&st);
        sprintf(tmp, "%02d:%02d:%02d.%03d: ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        strcat(g_107cfc5c, tmp);
        strcat(g_107cfc5c, g_107ad6e0);
        strcat(g_107cfc5c, "\n");
    }
    GAM_10162860();
}

// FUNCTION: GAME 0x10163850
void GAM_SendChat(int kind, char *txt)
{
    char name[0x100];
    unsigned int pos;
    g_107c104c[0] = 0x22;
    pos = 8;
    GAM_PackBits(g_107c104c, &pos, (unsigned char *)&kind, 1);
    unsigned int n = GAM_StrLen(txt);
    for (unsigned int i = 0; i < n + 1; i++)
        GAM_PackBits(g_107c104c, &pos, (unsigned char *)&txt[i], 7);
    if (g_107c0fa0) {
        if (g_107c0fa0->m_c & 0x20) {
            CNS_AddTxt("chat is not available for Spectators");
            return;
        }
        GAM_CliSend(g_107c0fa0->m_id, g_107c104c, GAM_Bytes(pos), 1, 0);
        name[0] = 0;
        strcat(name, g_107c0fa0->m_name);
        g_10794330.Print(g_107c0fa0->m_id, name, txt, kind, 0);
    } else if (g_1020da80)
        GAM_SrvChat(1, g_107c104c);
}

// FUNCTION: GAME 0x10164110
int GAM_EndResults()
{
    SYSTEMTIME st;
    char path[0x100];
    GetLocalTime(&st);
    sprintf(path, "mpresults\\%s-%d-%02d-%02d_%02d-%02d-%02d.txt", "endresults", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    COM_CreateDirForFile(path);
    GAM_OpenResult(path);
    SNDS_PlaySound(0, 0x28ba, COM_SndCtrl_Create(0, 5, 0), 5, 0, 0x7000, 0, 0);
    g_10777f70 = 1;
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            if (g_107ae9c8[i]->m_20 > 3)
                g_107ae9c8[i]->m_20 = 3;
            memset(g_107ae9c8[i]->m_120, 0, 0xa0);
            memset(g_107ae9c8[i]->m_1c0, 0, 0xa0);
            if (g_107ae9c8[i]->m_ply) {
                g_107ae9c8[i]->m_ply->m_0 = 0;
                g_107ae9c8[i]->m_ply->Reset_49c();
            }
        }
    }
    g_107c0f44 &= ~0x300;
    g_10778098 &= ~0x300;
    g_1080d458 = 0;
    return 1;
}

// FUNCTION: GAME 0x10164260
void GAM_SendPings(float dt)
{
    g_107bf20c -= dt;
    if (g_107bf20c <= 0.0f) {
        unsigned int pos;
        int v;
        s_NetConnectionInfo info;
        g_107bf20c = 6.0f;
        pos = 0;
        v = 14;
        GAM_PackBits(g_107c104c, &pos, (unsigned char *)&v, 8);
        for (unsigned int i = 0; i < 64; i++) {
            if (g_107ae9c8[i] && g_107ae9c8[i]->m_id && (g_107ae9c8[i]->m_10 == 4 || g_107ae9c8[i]->m_10 == 1)) {
                v = g_107ae9c8[i]->m_id;
                GAM_PackBits(g_107c104c, &pos, (unsigned char *)&v, 13);
                NET_GetConnectionInfo(g_1020da80, v, &info);
                info.m_ping = info.m_ping > 2000 ? 2000 : info.m_ping;
                g_107ae9c8[i]->m_2f80 = info.m_ping;
                GAM_PackBits(g_107c104c, &pos, (unsigned char *)&info.m_ping, 11);
            }
        }
        v = 0;
        GAM_PackBits(g_107c104c, &pos, (unsigned char *)&v, 13);
        GAM_NetSend(2, g_107c104c, GAM_Bytes(pos), 0, 0);
    }
}

// FUNCTION: GAME 0x10164d10
void c_GAM_link::Tick(float dt)
{
    s_NetConnectionInfo info;
    m_28 -= dt;
    if (m_28 <= 0.0f) {
        m_28 = 5.0f;
        NET_GetConnectionInfo(m_net, m_id, &info);
        m_30 = (info.m_recv - m_2c) / 5;
        m_2c = info.m_recv;
        m_38 = (info.m_lost - m_34) / 5;
        m_34 = info.m_lost;
    }
    m_10 += dt;
    if (m_10 > 0.6f) {
        NET_GetConnectionInfo(m_net, m_id, &info);
        unsigned int lost = info.m_lost - m_24;
        if (lost) {
            m_14 = 0;
            m_c += (float)lost / (float)(info.m_recv - m_20 + lost) * 0.2f;
            if (m_c > 1.0f)
                m_c = 1.0f;
        } else {
            m_c -= 0.2f;
            if (m_c < m_18)
                m_c = m_18;
        }
        m_24 = info.m_lost;
        m_20 = info.m_recv;
        m_10 = 0;
    }
}
